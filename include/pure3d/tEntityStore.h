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
        return FindUID<T>(fn_80146F38(name));
    }
};

class tInventory;
extern "C" void fn_80150090(tInventory* inventory, const char* name); // select/add a section

// size >= 0x58
class tInventory : public tEntityStore {
public:
    tInventory();
    virtual ~tInventory();
    virtual void* Find(tSafeEntityCasterBase* caster, unsigned long long uid); // 0xC
    virtual void Store(tEntity* entity);                                       // 0x10
    virtual void fn_80150060();                                                // 0x14

    void* m_sections;         // 0x8
    void* m_currentSection;   // 0xC
    bool m_unk10;             // 0x10
    void* m_sectionStack[16]; // 0x14
    int m_stackTop;           // 0x54
};
#endif

// tPlatform::Get (0x801402F0); pure3d/tPlatform.h has the full (unguarded) declaration.
#if !defined(PURE3D_TPLATFORM_H) && !defined(PURE3D_TPLATFORM_GET_TODO)
#define PURE3D_TPLATFORM_GET_TODO
class tPlatform {
public:
    static tPlatform* Get();
    tContext* m_context; // 0x0
};
#endif
inline tContext* p3dContext() { return tPlatform::Get()->m_context; }

#endif
