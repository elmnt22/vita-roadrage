#ifndef SDK_OS_H
#define SDK_OS_H

// Dolphin SDK OS / cache prototypes (the SDK stays linked from asm). Names from symbols.txt;
// unnamed ones keep their fn_ names with the SDK name in a comment.
#include "sdk/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef s64 OSTime;
typedef u32 OSTick;

// Clocks (dolphin/os.h): the bus clock is read from the boot info at 0x800000F8.
#define OS_BUS_CLOCK (*(u32*)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToMicroseconds(ticks) (((ticks) * 8) / (OS_TIMER_CLOCK / 125000))
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))

OSTime OSGetTime(void);
OSTick OSGetTick(void);
void OSReport(const char* msg, ...);
void* OSGetArenaHi(void);
void* OSGetArenaLo(void);
void OSSetArenaHi(void* addr);
void OSSetArenaLo(void* addr);
u32 OSGetConsoleType(void);
int OSDisableInterrupts(void);
int OSEnableInterrupts(void);
int OSRestoreInterrupts(int level);
void fn_800D18D0(void); // OSYieldThread

void DCEnable(void);
void DCFlushRange(void* addr, u32 nBytes);
void DCFlushRangeNoSync(void* addr, u32 nBytes);
void DCInvalidateRange(void* addr, u32 nBytes);

#ifdef __cplusplus
}
#endif

#endif
