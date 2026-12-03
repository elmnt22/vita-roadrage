// The host interface the port's SDK layer (port/src/sdk) runs on. One implementation per target:
// port/src/pc (SDL2) now, the Vita one later.
//
// Plain C with scalar and pointer arguments only: on PC the SDK layer is built with the game's
// ABI (-mabi=sysv) and the backend with the toolchain default, and C functions like these are
// called the same way under both. Never pass or return structs by value across this boundary.
#ifndef PORT_PLATFORM_H
#define PORT_PLATFORM_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// --- Diagnostics -------------------------------------------------------------------------------
void port_log(const char* fmt, ...);
void port_fatal(const char* fmt, ...); // logs, then stops the program

// --- Time --------------------------------------------------------------------------------------
uint64_t port_time_us(void);          // monotonic microseconds since an arbitrary start
int64_t port_unix_time_us(void);      // wall clock, microseconds since 1970-01-01 UTC
void port_sleep_us(uint32_t us);
void port_yield(void);

// --- Threads -----------------------------------------------------------------------------------
typedef struct PortThread PortThread;
typedef struct PortMutex PortMutex;
typedef struct PortCond PortCond;

// Starts fn(arg) on a new host thread. The stack size is a hint.
PortThread* port_thread_create(void* (*fn)(void*), void* arg, size_t stack_size, const char* name);
uintptr_t port_thread_id(void); // the calling thread's id (never 0)

PortMutex* port_mutex_create(void); // recursive
void port_mutex_lock(PortMutex* m);
void port_mutex_unlock(PortMutex* m);

PortCond* port_cond_create(void);
void port_cond_wait(PortCond* c, PortMutex* m); // m locked once by the caller
void port_cond_broadcast(PortCond* c);

// --- Memory ------------------------------------------------------------------------------------
// The block the game's OS arena (OSGetArenaLo/Hi) covers. Aligned to 32 bytes.
void* port_arena_alloc(size_t size);

#ifdef __cplusplus
}
#endif

#endif
