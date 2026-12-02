#ifndef PURE3D_TCHUNKHANDLER_H
#define PURE3D_TCHUNKHANDLER_H

// pure3d tChunkHandler / tSimpleChunkHandler. tSimpleChunkHandler (vtable 0x8024F4D4) slots
// 0x0C-0x14 are Load 0x80152BF0 / CheckChunkID 0x80152CC8 / ReleaseObject 0x80152CA4 (the load
// manager TU, pure3d/tP3DFileHandler.cpp); slot 0x14 releases the given object (real name
// unknown; earlier headers called it GetChunkID). Size of tSimpleChunkHandler: 0x18.
//
// Lifted from game/PhLoader.h (round 13); the guard is the one PhLoader.h used. Older
// TODO(header) copies in other game headers use their own guards and have not been merged yet
// (docs/re/header_todo.md).
#include "pure3d/tEntity.h"

#ifndef PURE3D_TSIMPLECHUNKHANDLER_PH_TODO
#define PURE3D_TSIMPLECHUNKHANDLER_PH_TODO
class tChunkFile;
class tEntityStore;

class tChunkHandler : public tEntity {
public:
    tChunkHandler() {}
    virtual ~tChunkHandler() {}
    virtual int Load(tChunkFile* file, tEntityStore* store) = 0;
    virtual bool CheckChunkID(unsigned int id) = 0;
    virtual void ReleaseObject(tEntity* object) = 0;
};

class tSimpleChunkHandler : public tChunkHandler {
public:
    tSimpleChunkHandler(unsigned int chunkID) { m_chunkID = chunkID; }
    virtual ~tSimpleChunkHandler() {}
    virtual int Load(tChunkFile* file, tEntityStore* store);
    virtual bool CheckChunkID(unsigned int id);
    virtual void ReleaseObject(tEntity* object);
    virtual tEntity* LoadObject(tChunkFile* file, tEntityStore* store) = 0;

    unsigned int m_chunkID; // 0x10
    int m_status;           // 0x14 set by LoadObject on failure (0 = generic failure)
};
#endif

#endif
