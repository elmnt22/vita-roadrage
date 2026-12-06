// The global operator new / delete for the port.
//
// Memory comes back zero-filled. On the GameCube, new goes through the game's dlmalloc
// (fn_80014BE4) on an arena that starts out zeroed, and some of the original code relies on that
// without knowing it: constructors that leave members unset which destructors then use
// (tVertexOffsetExpressionMixer::m_offsets, freed with delete[] when the loader drops a mixer
// whose target is missing). Zeroed memory turns those into the null pointers the console saw.
//
// Development aid: PORT_HEAPCHECK=1 keeps freed blocks out of circulation (poisoned with 0xFD and
// held in a quarantine) and records where each was freed. A crash then reports the block its
// registers point into and who freed it, and a write past the end of a block or a double delete
// is reported when it is freed.
#include <new>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

extern "C" void port_heap_describe(const char* what, uintptr_t value);

namespace {

const uint32_t kLive = 0xA110C8ED;
const uint32_t kFreed = 0xF4EEDB10;
const int kStackDepth = 7;
const size_t kTail = 8; // guard bytes after each block
const unsigned char kTailByte = 0xAB;
const size_t kQuarantineBytes = 384u << 20;

struct Header {
    uint32_t magic;
    uint32_t size;
    uintptr_t allocStack[kStackDepth];
    uintptr_t freeStack[kStackDepth];
    uint32_t pad; // keeps the payload 8-byte aligned
};

int s_check = -1;
CRITICAL_SECTION s_lock;
Header** s_ring;    // quarantined blocks, oldest first from s_ringHead
size_t s_ringCap, s_ringHead, s_ringCount, s_ringBytes;

bool Checking() {
    if (s_check < 0) {
        const char* env = getenv("PORT_HEAPCHECK");
        InitializeCriticalSection(&s_lock);
        s_check = env && env[0] == '1';
    }
    return s_check == 1;
}

// The return addresses on the frame-pointer chain (the debug build keeps frame pointers),
// rebased to the exe's link address like the crash report.
void CaptureStack(uintptr_t* out) {
    uintptr_t base = (uintptr_t)GetModuleHandleA(NULL);
    const uintptr_t* frame = (const uintptr_t*)__builtin_frame_address(0);
    int n = 0;
    for (int i = 0; i < 16 && frame && n < kStackDepth; i++) {
        uintptr_t ret = frame[1];
        if (i >= 2) { // skip the allocator's own frames
            out[n++] = ret - base + 0x400000;
        }
        const uintptr_t* next = (const uintptr_t*)frame[0];
        if (next <= frame || (uintptr_t)next - (uintptr_t)frame > (1u << 20)) {
            break;
        }
        frame = next;
    }
    while (n < kStackDepth) {
        out[n++] = 0;
    }
}

void PrintStack(const char* label, const uintptr_t* stack) {
    fprintf(stderr, "[heap]   %s:", label);
    for (int i = 0; i < kStackDepth && stack[i]; i++) {
        fprintf(stderr, " 0x%08lX", (unsigned long)stack[i]);
    }
    fprintf(stderr, "\n");
}

void* CheckedAlloc(size_t size) {
    Header* h = (Header*)calloc(1, sizeof(Header) + size + kTail);
    if (!h) {
        return 0;
    }
    h->magic = kLive;
    h->size = (uint32_t)size;
    CaptureStack(h->allocStack);
    unsigned char* payload = (unsigned char*)(h + 1);
    memset(payload + size, kTailByte, kTail);
    return payload;
}

void CheckedFree(void* p) {
    Header* h = (Header*)p - 1;
    if (h->magic != kLive) {
        uintptr_t stack[kStackDepth];
        CaptureStack(stack);
        fprintf(stderr, "[heap] delete of %p, which is %s\n", p,
                h->magic == kFreed ? "already deleted" : "not a live block");
        PrintStack("deleted here", stack);
        if (h->magic == kFreed) {
            PrintStack("first deleted", h->freeStack);
            PrintStack("allocated", h->allocStack);
        }
        fflush(stderr);
        return;
    }
    unsigned char* payload = (unsigned char*)p;
    for (size_t i = 0; i < kTail; i++) {
        if (payload[h->size + i] != kTailByte) {
            uintptr_t stack[kStackDepth];
            CaptureStack(stack);
            fprintf(stderr, "[heap] block %p (%u bytes) was written past its end\n", p,
                    (unsigned)h->size);
            PrintStack("allocated", h->allocStack);
            PrintStack("deleted here", stack);
            fflush(stderr);
            break;
        }
    }
    h->magic = kFreed;
    CaptureStack(h->freeStack);
    memset(payload, 0xFD, h->size);

    EnterCriticalSection(&s_lock);
    if (s_ringCount == s_ringCap) {
        size_t cap = s_ringCap ? s_ringCap * 2 : 65536;
        Header** ring = (Header**)malloc(cap * sizeof(Header*));
        for (size_t i = 0; i < s_ringCount; i++) {
            ring[i] = s_ring[(s_ringHead + i) % s_ringCap];
        }
        free(s_ring);
        s_ring = ring;
        s_ringCap = cap;
        s_ringHead = 0;
    }
    s_ring[(s_ringHead + s_ringCount) % s_ringCap] = h;
    s_ringCount++;
    s_ringBytes += h->size;
    while (s_ringBytes > kQuarantineBytes && s_ringCount) {
        Header* old = s_ring[s_ringHead];
        s_ringHead = (s_ringHead + 1) % s_ringCap;
        s_ringCount--;
        s_ringBytes -= old->size;
        free(old);
    }
    LeaveCriticalSection(&s_lock);
}

void* Allocate(size_t size) {
    void* p = Checking() ? CheckedAlloc(size) : calloc(1, size ? size : 1);
    if (!p) {
        fprintf(stderr, "[port] fatal: out of memory allocating %u bytes\n", (unsigned)size);
        abort();
    }
    return p;
}

void Free(void* p) {
    if (!p) {
        return;
    }
    if (Checking()) {
        CheckedFree(p);
    } else {
        free(p);
    }
}

} // namespace

// Called by the crash handler for each register: reports a quarantined block `value` points
// into (the usual sign of a use after delete).
extern "C" void port_heap_describe(const char* what, uintptr_t value) {
    if (s_check != 1 || !s_ringCount) {
        return;
    }
    for (size_t i = 0; i < s_ringCount; i++) {
        Header* h = s_ring[(s_ringHead + i) % s_ringCap];
        uintptr_t start = (uintptr_t)(h + 1);
        if (value >= start && value < start + h->size + kTail) {
            fprintf(stderr, "[heap] %s = 0x%08lX is %u bytes into deleted block %p (%u bytes)\n",
                    what, (unsigned long)value, (unsigned)(value - start), (void*)start,
                    (unsigned)h->size);
            PrintStack("allocated", h->allocStack);
            PrintStack("deleted", h->freeStack);
            fflush(stderr);
            return;
        }
    }
}

void* operator new(size_t size) {
    return Allocate(size);
}

void* operator new[](size_t size) {
    return Allocate(size);
}

void* operator new(size_t size, const std::nothrow_t&) noexcept {
    return Checking() ? CheckedAlloc(size) : calloc(1, size ? size : 1);
}

void* operator new[](size_t size, const std::nothrow_t&) noexcept {
    return Checking() ? CheckedAlloc(size) : calloc(1, size ? size : 1);
}

void operator delete(void* p) noexcept {
    Free(p);
}

void operator delete[](void* p) noexcept {
    Free(p);
}

void operator delete(void* p, size_t) noexcept {
    Free(p);
}

void operator delete[](void* p, size_t) noexcept {
    Free(p);
}
