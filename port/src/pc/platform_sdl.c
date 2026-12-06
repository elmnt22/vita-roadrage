// PC implementation of port/platform.h on SDL2 (built with the toolchain's default ABI).
#include "port/platform.h"

#include <SDL.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void port_split2(void (*fn)(void*, int), void* arg) {
    fn(arg, 0);
    fn(arg, 1);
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

// --- Audio -------------------------------------------------------------------------------------
static PortAudioFill s_audioFill;
static void* s_audioUser;

// Development aid: with PORT_WAV=<file>, the mixed output is also recorded as a WAV (the header's
// sizes are rewritten after every buffer, so a killed run still leaves a valid file).
static FILE* s_wav;
static uint32_t s_wavBytes;
static int s_wavRate;

static void WavHeader(void) {
    uint8_t h[44];
    uint32_t v;
    memcpy(h, "RIFF", 4);
    v = 36 + s_wavBytes;
    memcpy(h + 4, &v, 4);
    memcpy(h + 8, "WAVEfmt ", 8);
    v = 16;
    memcpy(h + 16, &v, 4);
    uint16_t fmt[2] = {1, 2}; // PCM, stereo
    memcpy(h + 20, fmt, 4);
    v = (uint32_t)s_wavRate;
    memcpy(h + 24, &v, 4);
    v = (uint32_t)s_wavRate * 4;
    memcpy(h + 28, &v, 4);
    uint16_t blk[2] = {4, 16};
    memcpy(h + 32, blk, 4);
    memcpy(h + 36, "data", 4);
    memcpy(h + 40, &s_wavBytes, 4);
    fseek(s_wav, 0, SEEK_SET);
    fwrite(h, 1, 44, s_wav);
    fseek(s_wav, 0, SEEK_END);
}

static void SDLCALL AudioCallback(void* user, Uint8* stream, int len) {
    (void)user;
    s_audioFill((int16_t*)stream, len / 4, s_audioUser);
    if (s_wav) {
        fwrite(stream, 1, (size_t)len, s_wav);
        s_wavBytes += (uint32_t)len;
        WavHeader();
        fflush(s_wav);
    }
}

int port_audio_open(int rate, PortAudioFill fill, void* user) {
    SDL_AudioSpec want, have;
    SDL_AudioDeviceID dev;
    SDL_zero(want);
    want.freq = rate;
    want.format = AUDIO_S16SYS;
    want.channels = 2;
    want.samples = 512;
    want.callback = AudioCallback;
    s_audioFill = fill;
    s_audioUser = user;
    dev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    if (!dev) {
        port_log("[audio] no output device (%s); running silent", SDL_GetError());
        return 0;
    }
    port_log("[audio] %d Hz stereo, %d-frame buffer", have.freq, have.samples);
    const char* wav = getenv("PORT_WAV");
    if (wav && (s_wav = fopen(wav, "wb")) != NULL) {
        s_wavRate = have.freq;
        WavHeader();
    }
    SDL_PauseAudioDevice(dev, 0);
    return 1;
}

// --- Files -------------------------------------------------------------------------------------
static int FileExists(const char* path) {
    FILE* f = fopen(path, "rb");
    if (f) {
        fclose(f);
    }
    return f != 0;
}

const char* port_data_dir(void) {
    static char dir[1024];
    if (dir[0]) {
        return dir;
    }
    const char* env = getenv("PORT_DATA");
    if (env && env[0]) {
        SDL_strlcpy(dir, env, sizeof(dir));
    } else {
        // data/ next to the exe; while developing, the disc tree dtk extracts into orig/.
        char* base = SDL_GetBasePath();
        const char* b = base ? base : "";
        char probe[1100];
        SDL_snprintf(probe, sizeof(probe), "%sdata/always.rcf", b);
        if (FileExists(probe)) {
            SDL_snprintf(dir, sizeof(dir), "%sdata", b);
        } else {
            SDL_snprintf(dir, sizeof(dir), "%s../../orig/GSPP69/files", b);
        }
        SDL_free(base);
    }
    size_t n = strlen(dir);
    while (n && (dir[n - 1] == '/' || dir[n - 1] == '\\')) {
        dir[--n] = 0;
    }
    port_log("[port] data folder: %s", dir);
    return dir;
}

const char* port_save_dir(void) {
    static char dir[1024];
    if (dir[0]) {
        return dir;
    }
    // PORT_SAVE, or save/ next to the exe (a portable install keeps its saves with it).
    const char* env = getenv("PORT_SAVE");
    if (env && env[0]) {
        SDL_strlcpy(dir, env, sizeof(dir));
    } else {
        char* base = SDL_GetBasePath();
        SDL_snprintf(dir, sizeof(dir), "%ssave", base ? base : "");
        SDL_free(base);
    }
    size_t n = strlen(dir);
    while (n && (dir[n - 1] == '/' || dir[n - 1] == '\\')) {
        dir[--n] = 0;
    }
    CreateDirectoryA(dir, NULL); // fails harmlessly when it exists
    port_log("[port] save folder: %s", dir);
    return dir;
}
