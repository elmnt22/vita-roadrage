#ifndef GAME_TRIGGERVOLUMELOADER_H
#define GAME_TRIGGERVOLUMELOADER_H

// The TriggerVolumeLoader TU (src/game/TriggerVolumeLoader.cpp): .text 0x800A86E0-0x800A8CB4
// (__sinit 0x800A8C78), .data 0x80215C58-0x80215D00.
#include "game/TriggerVolume.h"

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

// Loads trigger volume chunks (0x1004, "SPHERE" or "RECT") into the "TriggerVolumes"
// inventory section. Registered by cRenderEngine. vtable 0x80215CD4, size 0x10
class TriggerVolumeLoader : public tChunkHandler {
public:
    TriggerVolumeLoader();
    virtual ~TriggerVolumeLoader();
    virtual int Load(tChunkFile* file, tEntityStore* store);
    virtual bool CheckChunkID(unsigned int id);
};

#endif
