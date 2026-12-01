// UNIT-NOTE: the NAVLoader TU is .text 0x8007F2EC-0x8007F8AC. Its first function, the
// NAVLoader ctor 0x8007F2EC, is the provisional unit pure3d/tChunkHandler.cpp (not mine, so it
// is defined here without an address). Then this unit (0x8007F334-0x8007F7C8), the __sinit
// (game/unk_8007F7C8.cpp), the weak NAVGraph dtor (game/NAVGraph.cpp) and the weak
// tSafeEntityCaster<TriggerLocator>::Cast 0x8007F878 (pure3d/tSafeEntityCaster_TriggerLocator_.cpp).
// .data 0x80210A7C-0x80210BD0, .sdata 0x802A2734-0x802A2774, .bss 0x8027BD78, .sbss 0x802A9118.
#include "game/NAVLoader.h"

// TODO(header): pure3d entity store, inventory, context, chunk file
extern "C" unsigned long long fn_80146F38(const char* name);    // tName::MakeUID
extern "C" void fn_80146EEC(tEntity* entity, const char* name); // tEntity::SetName

class tSafeEntityCasterBase {
public:
    tSafeEntityCasterBase();
    virtual tEntity* Cast(tEntity* entity) = 0;
};

template <class T>
class tSafeEntityCaster : public tSafeEntityCasterBase {
public:
    virtual tEntity* Cast(tEntity* entity) { return dynamic_cast<T*>(entity); }
};

class tEntityStore {
public:
    virtual void vf08();
    virtual tEntity* Find(tSafeEntityCasterBase* caster, unsigned long long uid); // 0xC
    virtual void Store(tEntity* entity);                                           // 0x10

    template <class T>
    T* Find(const char* name) {
        return FindUID<T>(fn_80146F38(name));
    }
    template <class T>
    T* FindUID(unsigned long long uid) {
        tSafeEntityCaster<T> caster;
        return (T*)Find(&caster, uid);
    }
};

class tInventory : public tEntityStore {};
extern "C" void fn_80150674(tInventory* inventory, const char* section); // PushSection
extern "C" void fn_80150754(tInventory* inventory);                      // PopSection

struct tContext {
    tInventory* m_inventory; // 0x0
};
extern "C" tContext** fn_801402F0(); // p3d::context
inline tContext* p3dContext() {
    tContext* context = *fn_801402F0();
    return context;
}
inline tInventory* p3dInventory() {
    tInventory* inventory = p3dContext()->m_inventory;
    return inventory;
}

template <class T>
inline T* p3dFind(const char* name) {
    return p3dInventory()->Find<T>(name);
}

class tFileStream {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual unsigned char GetUChar();                              // 0x20
    virtual void vf24();
    virtual long GetLong();                                        // 0x28
    virtual void vf2C();
    virtual void GetData(void* buf, unsigned int count, int size); // 0x30
};

class tChunkFile {
public:
    unsigned char GetUChar() { return m_stream->GetUChar(); }
    long GetLong() { return m_stream->GetLong(); }
    void GetData(void* buf, unsigned int count, int size) { m_stream->GetData(buf, count, size); }
    char* GetPString(char* buf) {
        unsigned char len = GetUChar();
        GetData(buf, len, 1);
        buf[len] = 0;
        return buf;
    }

    unsigned char m_pad0[0x204];
    tFileStream* m_stream; // 0x204
};
// end TODO(header)

// TODO(header): TriggerLocator (game/Passenger.h has a stand-in too)
class TriggerLocator : public tEntity {};
// end TODO(header)

// Header-level statics seen in many game TUs (each TU has its own copy).
// TODO(header): rmt::Vector and an unknown 8-byte type whose ctor sets its first word to -1
namespace rmt {
class Vector {
public:
    Vector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float x, y, z;
};
}
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id;   // 0x0
    int m_unk4; // 0x4
};
// end TODO(header)
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2(0.0f, 0.0f, 0.0f);

// The ctor is the provisional unit pure3d/tChunkHandler.cpp.
// 0x8007F2EC
NAVLoader::NAVLoader() {}

// 0x8007F334
NAVLoader::~NAVLoader() {}

// 0x8007F3A8
// NONMATCHING: register allocation only (file/locator buffer vs inventory/graph swap)
int NAVLoader::Load(tChunkFile* file, tEntityStore* store) {
    tInventory* inventory = p3dInventory();
    NAVGraph* graph = new NAVGraph;
    char name[256];
    file->GetPString(name);
    fn_80146EEC(graph, name);

    unsigned int count = file->GetLong();
    NAVEdge* edges = new NAVEdge[count];
    NAVEdge* edge = edges;
    for (unsigned int i = 0; i < count; i++) {
        char locator[256];
        file->GetPString(locator);
        edge->m_from = p3dFind<TriggerLocator>(locator);
        file->GetPString(locator);
        edge->m_to = p3dFind<TriggerLocator>(locator);
        edge++;
    }
    graph->SetEdges(edges, count);
    graph->m_count = count;
    delete[] edges;

    fn_80150674(inventory, "NAV");
    inventory->Store(graph);
    fn_80150754(inventory);
    return 0;
}

// 0x8007F604
bool NAVLoader::CheckChunkID(unsigned int id) {
    return id == 0x1006;
}

// 0x8007F614
void NAVGraph::SetEdges(NAVEdge* edges, unsigned int count) {
    if (m_edges) {
        delete[] m_edges;
    }
    m_edges = new NAVEdge[count];
    for (unsigned int i = 0; i < count; i++) {
        m_edges[i] = edges[i];
    }
}

// @rename 0x8007F7C8 __sinit_NAVLoader_cpp
// @rename 0x8007F804 __dt__8NAVGraphFv
// @rename 0x8007F878 Cast__35tSafeEntityCaster<14TriggerLocator>FP7tEntity
