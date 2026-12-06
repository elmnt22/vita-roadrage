// Port entry point: brings up the platform layer, then runs the game's own main()
// (game/GameLoopInfo.cpp, renamed RoadRageMain by port/compat.h).
#include <SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <tlhelp32.h>

int RoadRageMain(int argc, char** argv);
extern "C" void port_heap_describe(const char* what, uintptr_t value); // memory.cpp

// Crash report: the faulting address and the frame-pointer chain (the debug build keeps frame
// pointers), for `addr2line -f -e roadrage.exe <addresses>`.
// Addresses in the exe are printed as linked (it may be loaded elsewhere), so addr2line takes
// them as-is; addresses in DLLs as module+offset.
static void PrintAddress(unsigned long addr) {
    HMODULE module = 0;
    if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (LPCSTR)(size_t)addr, &module) || !module) {
        // Not in a module: show the allocation it is in.
        MEMORY_BASIC_INFORMATION mbi;
        if (VirtualQuery((LPCVOID)(size_t)addr, &mbi, sizeof(mbi))) {
            fprintf(stderr, " 0x%08lX[alloc 0x%08lX prot 0x%lX type 0x%lX]", addr,
                    (unsigned long)(size_t)mbi.AllocationBase, mbi.Protect, mbi.Type);
        } else {
            fprintf(stderr, " 0x%08lX[?]", addr);
        }
        return;
    }
    const unsigned char* base = (const unsigned char*)module;
    if (module == GetModuleHandleA(NULL)) {
        // The loader writes the load address into the in-memory header, so rebase onto the
        // linker's default i686 image base.
        fprintf(stderr, " 0x%08lX", addr - (unsigned long)(size_t)base + 0x400000);
        return;
    }
    char path[MAX_PATH];
    GetModuleFileNameA(module, path, sizeof(path));
    const char* name = strrchr(path, '\\');
    fprintf(stderr, " %s+0x%lX", name ? name + 1 : path, addr - (unsigned long)(size_t)base);
}

// The frame-pointer chain from a thread context.
static void PrintStack(const CONTEXT* ctx) {
    fprintf(stderr, "[port] stack:");
    PrintAddress((unsigned long)ctx->Eip);
    const DWORD* frame = (const DWORD*)ctx->Ebp;
    for (int i = 0; i < 160 && frame; i++) {
        MEMORY_BASIC_INFORMATION mbi;
        if (!VirtualQuery(frame, &mbi, sizeof(mbi)) || mbi.State != MEM_COMMIT ||
            (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD))) {
            break;
        }
        PrintAddress(frame[1]);
        const DWORD* next = (const DWORD*)frame[0];
        if (next <= frame) {
            break;
        }
        frame = next;
    }
    fprintf(stderr, "\n");
    fflush(stderr);
}

static LONG WINAPI CrashHandler(EXCEPTION_POINTERS* info) {
    const EXCEPTION_RECORD* rec = info->ExceptionRecord;
    fprintf(stderr, "[port] crash: exception 0x%08lX at", rec->ExceptionCode);
    PrintAddress((unsigned long)(size_t)rec->ExceptionAddress);
    if (rec->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && rec->NumberParameters >= 2) {
        fprintf(stderr, " (%s 0x%08lX)", rec->ExceptionInformation[0] ? "writing" : "reading",
                (unsigned long)rec->ExceptionInformation[1]);
    }
    fprintf(stderr, "\n");
    PrintStack(info->ContextRecord);
    const CONTEXT* c = info->ContextRecord;
    // A call through a bad pointer faults before the callee sets up its frame, so the chain
    // above skips its caller; the return address is still the top word of the stack.
    {
        MEMORY_BASIC_INFORMATION mbi;
        const DWORD* sp = (const DWORD*)c->Esp;
        if (VirtualQuery(sp, &mbi, sizeof(mbi)) && mbi.State == MEM_COMMIT) {
            fprintf(stderr, "[port] top of stack:");
            PrintAddress(sp[0]);
            fprintf(stderr, "\n");
        }
    }
    if (rec->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && rec->NumberParameters >= 2) {
        port_heap_describe("fault address", (uintptr_t)rec->ExceptionInformation[1]);
    }
    port_heap_describe("eax", c->Eax);
    port_heap_describe("ebx", c->Ebx);
    port_heap_describe("ecx", c->Ecx);
    port_heap_describe("edx", c->Edx);
    port_heap_describe("esi", c->Esi);
    port_heap_describe("edi", c->Edi);
    return EXCEPTION_CONTINUE_SEARCH;
}

// PORT_DUMP_AFTER=<seconds>: print every thread's stack once, that long after start (to see
// where a hang sits without a debugger).
static void DumpThreadStack(DWORD id) {
    HANDLE thread = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, id);
    if (!thread) {
        return;
    }
    if (SuspendThread(thread) == (DWORD)-1) {
        CloseHandle(thread);
        return;
    }
    CONTEXT ctx;
    memset(&ctx, 0, sizeof(ctx));
    ctx.ContextFlags = CONTEXT_CONTROL;
    if (GetThreadContext(thread, &ctx)) {
        fprintf(stderr, "[port] thread %lu:\n", (unsigned long)id);
        PrintStack(&ctx);
        // System DLLs have no frame pointers: also list the exe code addresses on the stack
        // (return addresses, plus some stale values).
        const unsigned char* base = (const unsigned char*)GetModuleHandleA(NULL);
        const IMAGE_NT_HEADERS* nt =
            (const IMAGE_NT_HEADERS*)(base + ((const IMAGE_DOS_HEADER*)base)->e_lfanew);
        unsigned long lo = (unsigned long)(size_t)base + nt->OptionalHeader.BaseOfCode;
        unsigned long hi = lo + nt->OptionalHeader.SizeOfCode;
        fprintf(stderr, "[port] stack scan:");
        const DWORD* sp = (const DWORD*)ctx.Esp;
        MEMORY_BASIC_INFORMATION mbi;
        if (VirtualQuery(sp, &mbi, sizeof(mbi)) && mbi.State == MEM_COMMIT) {
            const DWORD* top = (const DWORD*)((const char*)mbi.BaseAddress + mbi.RegionSize);
            for (int found = 0; sp < top && found < 24; sp++) {
                if (*sp >= lo && *sp < hi) {
                    PrintAddress(*sp);
                    found++;
                }
            }
        }
        fprintf(stderr, "\n");
        fflush(stderr);
    }
    ResumeThread(thread);
    CloseHandle(thread);
}

static DWORD WINAPI DumpThread(LPVOID param) {
    Sleep((DWORD)(size_t)param * 1000);
    fprintf(stderr, "[port] threads after %u s:\n", (unsigned)(size_t)param);
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    THREADENTRY32 te;
    te.dwSize = sizeof(te);
    for (BOOL ok = Thread32First(snap, &te); ok; ok = Thread32Next(snap, &te)) {
        if (te.th32OwnerProcessID == GetCurrentProcessId() &&
            te.th32ThreadID != GetCurrentThreadId()) {
            DumpThreadStack(te.th32ThreadID);
        }
    }
    CloseHandle(snap);
    return 0;
}

// Debugging aid: port_watch_write(addr) arms a hardware watchpoint (DR0, 4-byte writes) on every
// thread that exists now; each write to addr prints the writer's stack (up to 64 hits).
static void* s_watchAddr;
static volatile LONG s_watchHits;

static LONG WINAPI WatchHandler(EXCEPTION_POINTERS* info) {
    if (info->ExceptionRecord->ExceptionCode != EXCEPTION_SINGLE_STEP || !(info->ContextRecord->Dr6 & 1)) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    info->ContextRecord->Dr6 = 0;
    if (InterlockedIncrement(&s_watchHits) <= 64) {
        fprintf(stderr, "[port] watch: %p = 0x%08lX, thread %lu\n", s_watchAddr,
                *(unsigned long*)s_watchAddr, (unsigned long)GetCurrentThreadId());
        PrintStack(info->ContextRecord);
    }
    return EXCEPTION_CONTINUE_EXECUTION;
}

static DWORD WINAPI WatchArmThread(LPVOID) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    THREADENTRY32 te;
    te.dwSize = sizeof(te);
    for (BOOL ok = Thread32First(snap, &te); ok; ok = Thread32Next(snap, &te)) {
        if (te.th32OwnerProcessID != GetCurrentProcessId() || te.th32ThreadID == GetCurrentThreadId()) {
            continue;
        }
        HANDLE t = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_SET_CONTEXT, FALSE,
                              te.th32ThreadID);
        if (!t) {
            continue;
        }
        if (SuspendThread(t) != (DWORD)-1) {
            CONTEXT ctx;
            memset(&ctx, 0, sizeof(ctx));
            ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
            if (GetThreadContext(t, &ctx)) {
                ctx.Dr0 = (DWORD)(size_t)s_watchAddr;
                ctx.Dr7 = (ctx.Dr7 & ~0x000F0003u) | 1u | (1u << 16) | (3u << 18); // L0, write, 4 bytes
                SetThreadContext(t, &ctx);
            }
            ResumeThread(t);
        }
        CloseHandle(t);
    }
    CloseHandle(snap);
    return 0;
}

extern "C" void port_watch_write(void* addr) {
    static bool installed;
    if (!installed) {
        AddVectoredExceptionHandler(1, WatchHandler);
        installed = true;
    }
    s_watchAddr = addr;
    fprintf(stderr, "[port] watching writes to %p\n", addr);
    HANDLE t = CreateThread(NULL, 0, WatchArmThread, NULL, 0, NULL);
    WaitForSingleObject(t, INFINITE);
    CloseHandle(t);
}

// Development aid: PORT_PROFILE=<start s>,<seconds> samples the main thread's instruction pointer
// about every millisecond over that window and writes "address count" lines to profile.txt
// (symbolised offline against the exe's symbol table).
static HANDLE s_profMain;
static DWORD WINAPI ProfileThread(LPVOID arg) {
    const char* spec = (const char*)arg;
    int start = atoi(spec), secs = 10;
    if (const char* c = strchr(spec, ',')) {
        secs = atoi(c + 1);
    }
    Sleep((DWORD)start * 1000);
    // (Sleep(1) granularity is whatever the SDL timer subsystem set: about 1 ms)
    const int cap = 1 << 20;
    DWORD* pcs = (DWORD*)malloc(sizeof(DWORD) * cap);
    int n = 0;
    DWORD end = GetTickCount() + (DWORD)secs * 1000;
    while (GetTickCount() < end && n < cap) {
        Sleep(1);
        if (SuspendThread(s_profMain) == (DWORD)-1) {
            continue;
        }
        CONTEXT ctx;
        memset(&ctx, 0, sizeof(ctx));
        ctx.ContextFlags = CONTEXT_CONTROL;
        if (GetThreadContext(s_profMain, &ctx)) {
            // rebased to the exe's link address, like the crash report (the exe loads anywhere)
            DWORD base = (DWORD)(uintptr_t)GetModuleHandleA(NULL);
            DWORD size = 0x01000000;
            pcs[n++] = ctx.Eip - base < size ? ctx.Eip - base + 0x00400000 : ctx.Eip;
        }
        ResumeThread(s_profMain);
    }
    FILE* f = fopen("profile.txt", "w");
    if (f) {
        for (int i = 0; i < n; i++) {
            fprintf(f, "%08lx\n", (unsigned long)pcs[i]);
        }
        fclose(f);
    }
    fprintf(stderr, "[port] profile: %d samples in profile.txt\n", n);
    free(pcs);
    return 0;
}

int main(int argc, char** argv) {
    SetUnhandledExceptionFilter(CrashHandler);
    if (const char* prof = getenv("PORT_PROFILE")) {
        DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &s_profMain, 0, FALSE,
                        DUPLICATE_SAME_ACCESS);
        CreateThread(NULL, 0, ProfileThread, (LPVOID)prof, 0, NULL);
    }
    const char* dumpAfter = getenv("PORT_DUMP_AFTER");
    if (dumpAfter && atoi(dumpAfter) > 0) {
        CreateThread(NULL, 0, DumpThread, (LPVOID)(size_t)atoi(dumpAfter), 0, NULL);
    }
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER | SDL_INIT_TIMER) != 0) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }
    int result = RoadRageMain(argc, argv);
    SDL_Quit();
    return result;
}
