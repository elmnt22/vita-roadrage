#ifndef GAME_SUPERCAMDEFLOADER_H
#define GAME_SUPERCAMDEFLOADER_H

#include "game/CameraSpline.h"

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

// Loads the SuperCam definition chunk (0x1014): a name, a player/definition id and a flag
// selecting the mode-4 (or non-mode-4) game type, followed by up to four 0x1013 sub-chunks of
// twelve floats each, stored in SuperCam's static definition table (lbl_8027C638, two sets of
// four 0x30-byte entries; the set's id goes to lbl_802A329C). vtable 0x80214FC4, size 0x10
class SuperCamDefLoader : public tChunkHandler {
public:
    SuperCamDefLoader();
    virtual ~SuperCamDefLoader();
    virtual int Load(tChunkFile* file, tEntityStore* store);
    virtual bool CheckChunkID(unsigned int id);
};

#endif
