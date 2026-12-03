// PC implementation of port/platform.h on SDL2 (built with the toolchain's default ABI).
#include "port/platform.h"

#include <SDL.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

// --- Diagnostics -------------------------------------------------------------------------------
void port_log(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fputc('\n', stderr);
    fflush(stderr);
}

void port_fatal(const char* fmt, ...) {
    char msg[1024];
    va_list args;
    va_start(args, fmt);
    vsnprintf(msg, sizeof(msg), fmt, args);
    va_end(args);
    fprintf(stderr, "[port] fatal: %s\n", msg);
    fflush(stderr);
    abort();
}

// --- Time --------------------------------------------------------------------------------------
uint64_t port_time_us(void) {
    static uint64_t freq;
    if (!freq) {
        freq = SDL_GetPerformanceFrequency();
    }
    uint64_t c = SDL_GetPerformanceCounter();
    return (c / freq) * 1000000u + (c % freq) * 1000000u / freq;
}

int64_t port_unix_time_us(void) {
    // FILETIME: 100 ns units since 1601-01-01.
    FILETIME ft;
    GetSystemTimePreciseAsFileTime(&ft);
    int64_t t = ((int64_t)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
    return t / 10 - 11644473600000000LL;
}

void port_sleep_us(uint32_t us) {
    SDL_Delay((us + 999) / 1000);
}

void port_yield(void) {
    SwitchToThread();
}

// --- Threads -----------------------------------------------------------------------------------
struct PortThread {
    SDL_Thread* thread;
    void* (*fn)(void*);
    void* arg;
};

static int ThreadEntry(void* p) {
    PortThread* t = (PortThread*)p;
    t->fn(t->arg);
    return 0;
}

PortThread* port_thread_create(void* (*fn)(void*), void* arg, size_t stack_size, const char* name) {
    PortThread* t = (PortThread*)calloc(1, sizeof(PortThread));
    t->fn = fn;
    t->arg = arg;
    // The game's thread stacks are 64 KB; the port's code is less frugal (and unoptimised in
    // debug builds), so give host threads plenty.
    (void)stack_size;
    t->thread = SDL_CreateThreadWithStackSize(ThreadEntry, name ? name : "game", 1024 * 1024, t);
    if (!t->thread) {
        port_fatal("SDL_CreateThread failed: %s", SDL_GetError());
    }
    SDL_DetachThread(t->thread);
    return t;
}

uintptr_t port_thread_id(void) {
    return (uintptr_t)SDL_ThreadID();
}

PortMutex* port_mutex_create(void) {
    return (PortMutex*)SDL_CreateMutex(); // SDL mutexes are recursive
}

void port_mutex_lock(PortMutex* m) {
    SDL_LockMutex((SDL_mutex*)m);
}

void port_mutex_unlock(PortMutex* m) {
    SDL_UnlockMutex((SDL_mutex*)m);
}

PortCond* port_cond_create(void) {
    return (PortCond*)SDL_CreateCond();
}

void port_cond_wait(PortCond* c, PortMutex* m) {
    SDL_CondWait((SDL_cond*)c, (SDL_mutex*)m);
}

void port_cond_broadcast(PortCond* c) {
    SDL_CondBroadcast((SDL_cond*)c);
}

// --- Memory ------------------------------------------------------------------------------------
void* port_arena_alloc(size_t size) {
    void* p = _aligned_malloc(size, 32);
    if (!p) {
        port_fatal("could not allocate the %u MB game arena", (unsigned)(size >> 20));
    }
    return p;
}
