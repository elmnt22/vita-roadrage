#ifndef GAME_CAMERACHAINLOADER_H
#define GAME_CAMERACHAINLOADER_H

// The CameraChainLoader TU (src/game/CameraChainLoader.cpp): .text 0x800C0370-0x800C0868
// (__sinit 0x800C07F8, then the weak tSafeEntityCaster<CameraSpline>::Cast).
#include "game/CameraChain.h"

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

// Loads camera chain chunks (0x1011) into the "CameraChains" inventory section: the event and
// car/world masks, a car-relative flag and the links (0x1010 sub-chunks naming a CameraLocator
// or a CameraSpline). vtable 0x802173D4, size 0x10
class CameraChainLoader : public tChunkHandler {
public:
    CameraChainLoader();
    virtual ~CameraChainLoader();
    virtual int Load(tChunkFile* file, tEntityStore* store);
    virtual bool CheckChunkID(unsigned int id);
};

#endif
