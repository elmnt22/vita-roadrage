#ifndef GAME_NAVLOADER_H
#define GAME_NAVLOADER_H

#include "game/NAVGraph.h"

// TODO(header): pure3d tChunkHandler (vtable 0x8020C8B8: { dtor, Load, CheckChunkID })
class tChunkFile;
class tEntityStore;
#ifndef PURE3D_TCHUNKHANDLER_NAV_TODO
#define PURE3D_TCHUNKHANDLER_NAV_TODO
class tChunkHandler : public tEntity {
public:
    tChunkHandler() {}
    virtual ~tChunkHandler() {}
    virtual int Load(tChunkFile* file, tEntityStore* store) = 0;
    virtual bool CheckChunkID(unsigned int id) = 0;
};
#endif
// end TODO(header)

// Loads the navigation graph (chunk 0x1006) into the "NAV" inventory section.
// vtable 0x80210BC0, size 0x10
class NAVLoader : public tChunkHandler {
public:
    NAVLoader();
    virtual ~NAVLoader();
    virtual int Load(tChunkFile* file, tEntityStore* store);
    virtual bool CheckChunkID(unsigned int id);
};

#endif
