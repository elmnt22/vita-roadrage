#ifndef PURE3D_TENTITYSTORE_H
#define PURE3D_TENTITYSTORE_H

// pure3d tEntityStore / tInventory / tSafeEntityCaster<T>, and the p3d::context accessor.
// Lifted from game/PhLoader.h (round 13).
// tEntityStore: vtable 0x8024F0FC { dtor (weak 0x8014FDB0), Find, Store } (both pure).
// tInventory: TU .text 0x8014FD2C.. (provisional units pure3d/tEntityStore.cpp and
// pure3d/tIPUHandler.cpp), vtable 0x8024F0E4 { dtor 0x8014FE14, Find 0x8014FE9C,
// Store 0x8014FF40, 0x80150060 }.
#include "pure3d/tEntity.h"
#include "pure3d/tContext.h"

#ifndef PURE3D_TENTITYSTORE_PH_TODO
#define PURE3D_TENTITYSTORE_PH_TODO
extern "C" unsigned long long fn_80146F38(const char* name); // tName::MakeUID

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

class tEntityStore : public tRefCounted {
public:
    virtual ~tEntityStore() {}
    virtual void* Find(tSafeEntityCasterBase* caster, unsigned long long uid) = 0; // 0xC
    virtual void Store(tEntity* entity) = 0;                                       // 0x10

    template <class T>
    T* FindUID(unsigned long long uid) {
        tSafeEntityCaster<T> caster;
        return (T*)Find(&caster, uid);
    }
    template <class T>
    T* Find(const char* name) {
#ifdef PURE3D_TENTITY_UID2_TODO
        return FindUID<T>(tName::MakeUID(name));
#else
        return FindUID<T>(fn_80146F38(name)); // an older tEntity stand-in without tName came first
#endif
    }
};

class tInventory;
extern "C" void fn_80150090(tInventory* inventory, const char* name); // select/add a section

class tEntityTable;

// The entity store a tContext owns: up to 256 named sections (tEntityTables), one of them current.
// size 0x458
class tInventory : public tEntityStore {
public:
    tInventory();
    virtual ~tInventory();
    virtual void* Find(tSafeEntityCasterBase* caster, unsigned long long uid); // 0xC
    virtual void Store(tEntity* entity);                                       // 0x10
    virtual void fn_80150060();                                                // 0x14

    int SelectSection(unsigned long long uid); // 0x801505F4: makes it current; its index, or -1
    unsigned long long GetCurrentSectionUID(); // 0x80150778

    tEntityTable* GetSection(int i) {
        tEntityTable* table = m_sections[i];
        return table;
    }

    int m_count;                   // 0x8 number of sections
    int m_current;                 // 0xC current section index
    bool m_unk10;                  // 0x10 (set: Find looks only in the current section)
    int m_stack[16];               // 0x14 pushed section indices
    int m_stackTop;                // 0x54
    tEntityTable* m_sections[256]; // 0x58
};
#endif

#include "pure3d/tPlatform.h"
inline tContext* p3dContext() { return tPlatform::Get()->m_context; }

#endif
