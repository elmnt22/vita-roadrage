#ifndef GAME_SPLINELOADER_H
#define GAME_SPLINELOADER_H

// The SplineLoader TU (src/game/SplineLoader.cpp): .text 0x800AA0A4-0x800AA5AC (__sinit
// 0x800AA570), .data 0x80215DF0-0x80215E18.
#include "game/DirectionalSpline.h"

// TODO(header): pure3d tChunkHandler (vtable 0x8020C8B8: { dtor, Load, CheckChunkID })
class tChunkFile;
class tEntityStore;
#ifndef PURE3D_TCHUNKHANDLER_GRID_TODO
#define PURE3D_TCHUNKHANDLER_GRID_TODO
class tChunkHandler : public tEntity {
public:
    tChunkHandler() {}
    virtual ~tChunkHandler() {}
    virtual int Load(tChunkFile* file, tEntityStore* store) = 0;
    virtual bool CheckChunkID(unsigned int id) = 0;
};
#endif
// end TODO(header)

// Loads lane spline chunks (0x1005) into the "Splines" inventory section as
// UniformNonRationalBSplines: density, speed, closed flag, the child lanes (offset, density,
// speed, flag) and the control vertices (0x1003 sub-chunks). vtable 0x80215DF0, size 0x10
class SplineLoader : public tChunkHandler {
public:
    SplineLoader();
    virtual ~SplineLoader();
    virtual int Load(tChunkFile* file, tEntityStore* store);
    virtual bool CheckChunkID(unsigned int id);
};

#endif
