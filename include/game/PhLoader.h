#ifndef GAME_PHLOADER_H
#define GAME_PHLOADER_H

// The physics object loader. PhLoader reads a physics object chunk (0xC111; PhOldLoader the old
// 0xC000 format without the object name and dynamic flag) into its scratch fields and builds a
// PhObj, PhRgdBody, PhSTreeObj skeleton or PhComposite from them (or, while lbl_802A9878 is
// set, a PhGenericObj template from which PhFindObject later creates objects of any type).
// TU: game/PhGenericObj.cpp (.text 0x8012FD3C-0x80131B9C). vtables: PhLoader 0x8024C3C8,
// PhOldLoader 0x8024C41C, PhGenericObj 0x8024C470.

#include "game/PhLRgdBody.h"
#include "game/PhCollEl.h"

// TODO(header): pure3d tEntity::SetName / tName::MakeUID
extern "C" void fn_80146EEC(tEntity* entity, const char* name);   // tEntity::SetName
extern "C" unsigned long long fn_80146F38(const char* name);      // tName::MakeUID
// end TODO(header)

// TODO(header): pure3d tChunkHandler / tSimpleChunkHandler (vtable slots 0x0C-0x14 are
// tSimpleChunkHandler's 0x80152BF0 / 0x80152CC8 / 0x80152CA4)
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
    virtual unsigned int GetChunkID() = 0;
};
class tSimpleChunkHandler : public tChunkHandler {
public:
    tSimpleChunkHandler(unsigned int chunkID) { m_chunkID = chunkID; }
    virtual ~tSimpleChunkHandler() {}
    virtual int Load(tChunkFile* file, tEntityStore* store);
    virtual bool CheckChunkID(unsigned int id);
    virtual unsigned int GetChunkID();
    virtual tEntity* LoadObject(tChunkFile* file, tEntityStore* store) = 0;

    unsigned int m_chunkID; // 0x10
    int m_unk14;            // 0x14
};
#endif
// end TODO(header)

// TODO(header): pure3d tFile / tChunkFile / tEntityStore / tSafeEntityCaster / p3d::context
#ifndef PURE3D_TCHUNKFILE_PH_TODO
#define PURE3D_TCHUNKFILE_PH_TODO
class tFile {
public:
    virtual ~tFile();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual unsigned char GetUChar(); // 0x20
    virtual unsigned short GetUWord() { // 0x24 (weak copy 0x801307E8)
        unsigned short w;
        GetData(&w, 1, 2);
        return w;
    }
    virtual long GetLong();                                          // 0x28
    virtual void vf2C();
    virtual void GetData(void* buf, unsigned int count, int size);   // 0x30
};

extern "C" bool fn_80142984(tChunkFile* file);         // ChunksRemaining
extern "C" int fn_80142A00(tChunkFile* file);          // BeginChunk
extern "C" void fn_80142C04(tChunkFile* file);         // EndChunk
extern "C" unsigned int fn_80142C8C(tChunkFile* file); // GetCurrentID

class tChunkFile {
public:
    bool ChunksRemaining() { return fn_80142984(this); }
    int BeginChunk() { return fn_80142A00(this); }
    void EndChunk() { fn_80142C04(this); }
    unsigned int GetCurrentID() { return fn_80142C8C(this); }
    unsigned char GetUChar() { return m_stream->GetUChar(); }
    short GetUWord() {
        short w = m_stream->GetUWord();
        return w;
    }
    long GetLong() { return m_stream->GetLong(); }
    float GetFloat() {
        long value = m_stream->GetLong();
        return *(float*)&value;
    }
    void GetData(void* buf, unsigned int count, int size) { m_stream->GetData(buf, count, size); }
    char* GetPString(char* buf) {
        unsigned char len = GetUChar();
        GetData(buf, len, 1);
        buf[len] = 0;
        return buf;
    }

    unsigned char m_pad0[0x204];
    tFile* m_stream; // 0x204
};

class tSafeEntityCasterBase {
public:
    tSafeEntityCasterBase() {}
    virtual void* Cast(tEntity* entity) = 0;
};
template <class T>
class tSafeEntityCaster : public tSafeEntityCasterBase {
public:
    virtual void* Cast(tEntity* entity) { return dynamic_cast<T*>(entity); }
};

class tEntityStore {
public:
    virtual ~tEntityStore();
    virtual void* Find(tSafeEntityCasterBase* caster, unsigned long long uid); // 0xC
    virtual void Store(tEntity* entity);                                       // 0x10

    template <class T>
    T* FindUID(unsigned long long uid) {
        tSafeEntityCaster<T> caster;
        return (T*)Find(&caster, uid);
    }
    template <class T>
    T* Find(const char* name) {
        return FindUID<T>(fn_80146F38(name));
    }
};
class tInventory : public tEntityStore {};

struct tContext {
    tInventory* m_inventory; // 0x0
};
extern "C" tContext** fn_801402F0(); // p3d::context
inline tContext* p3dContext() { return *fn_801402F0(); }
#endif
// end TODO(header)

class PhPairElList;

// A physics object template (size 0x148): PhFindObject creates objects of any type from it.
// vtable 0x8024C470
class PhGenericObj : public tEntity {
public:
    PhGenericObj() : m_coll(0) {}
    virtual ~PhGenericObj();
    PhBasicObj* CreateObj(tEntityStore* store, int type);

    float m_mass;         // 0x10
    float m_radius;       // 0x14
    rmt::Vector m_centre; // 0x18
    PhSymMat m_inertia;   // 0x24
    PhCollEl* m_coll;     // 0x40
    char m_name[0x100];   // 0x44
    bool m_dynamic;       // 0x144
};

// size 0x268, vtable 0x8024C3C8
class PhLoader : public tSimpleChunkHandler {
public:
    PhLoader();
    virtual ~PhLoader();
    virtual tEntity* LoadObject(tChunkFile* file, tEntityStore* store);

    tEntity* Build(tEntityStore* store);
    static PhBasicObj* FindObject(int type, tEntityStore* store, unsigned long long uid);
    void Reset(tEntityStore* store);
    void ReadChunks(tChunkFile* file);
    void ReadCollEl(tChunkFile* file, PhCollEl** out);
    void ReadPair(tChunkFile* file);
    PhCollEl* GetCollEl(tChunkFile* file);
    void ReadLink(tChunkFile* file, PhSubSTreeObj* link);
    static void ReadVectorChunk(tChunkFile* file, rmt::Vector* v);
    static void ReadVector(tChunkFile* file, rmt::Vector* v);
    static void ReadSymMat(tChunkFile* file, PhSymMat* m);

protected:
    PhLoader(unsigned int chunkID) : tSimpleChunkHandler(chunkID) {}

public:
    PhGenericObj* m_obj;    // 0x18
    char m_name[0x100];     // 0x1C (entity name)
    char m_objName[0x100];  // 0x11C (physics object name)
    bool m_dynamic;         // 0x21C
    int m_numLinks;         // 0x220
    int m_unk224;           // 0x224
    float m_mass;           // 0x228
    float m_radius;         // 0x22C
    rmt::Vector m_centre;   // 0x230
    PhSymMat m_inertia;     // 0x23C
    PhCollEl* m_coll;       // 0x258
    PhSubSTreeObj* m_links; // 0x25C
    PhPairElList* m_pairs;  // 0x260
    bool m_old;             // 0x264
};

// vtable 0x8024C41C
class PhOldLoader : public PhLoader {
public:
    PhOldLoader();
};

// Finds the physics object a game object uses: type 6 a skeleton, type 7 a skeleton or else a
// PhObj (static) / PhRgdBody (dynamic); 0-5 PhBasicObj, PhObj, PhMovObj, PhParticle, PhRgdBody,
// PhLRgdBody, created from a PhGenericObj template if there is one.
PhBasicObj* PhFindObject(int type, tEntityStore* store, unsigned long long uid); // 0x80131530

#endif
