// Force-included into every decompiled unit when building the port (-include port/compat.h).
// Replaces CodeWarrior/PowerPC-only constructs with portable equivalents. The GameCube build
// never sees this file, so nothing here can affect the matching DOL.
#ifndef PORT_COMPAT_H
#define PORT_COMPAT_H

#ifndef PORT
#define PORT 1
#endif

// The game's main() (game/GameLoopInfo.cpp) becomes RoadRageMain; the port's own entry point
// (port/src/main.cpp) sets up the platform and then calls it.
#define main RoadRageMain

#ifdef __cplusplus
extern "C++" {
#endif

// --- PowerPC intrinsics ---------------------------------------------------------------------
// lwbrx/lhbrx load byte-reversed. On the big-endian GameCube that reads little-endian data;
// the port runs little-endian, so the same data is read with a plain load.
static inline unsigned int __lwbrx(const void* base, int offset) {
    const unsigned char* p = (const unsigned char*)base + offset;
    return (unsigned int)p[0] | ((unsigned int)p[1] << 8) | ((unsigned int)p[2] << 16) |
           ((unsigned int)p[3] << 24);
}
static inline unsigned short __lhbrx(const void* base, int offset) {
    const unsigned char* p = (const unsigned char*)base + offset;
    return (unsigned short)(p[0] | (p[1] << 8));
}
static inline double __fabs(double x) { return __builtin_fabs(x); }
static inline float __fabsf(float x) { return __builtin_fabsf(x); }
// frsqrte is a reciprocal square root estimate; callers refine it with Newton steps, so an
// exact value is fine.
static inline double __frsqrte(double x) { return 1.0 / __builtin_sqrt(x); }

#ifdef __cplusplus
}
#endif

#endif
