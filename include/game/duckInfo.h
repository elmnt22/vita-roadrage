#ifndef GAME_DUCKINFO_H
#define GAME_DUCKINFO_H

// TODO(header): radcore memory / object / ref-count basics (radobject.hpp, radmemory.hpp).
// Shared by the game sound headers (GlobalSound.h, LevelSound.h) through this file.
#ifndef RADCORE_REFCOUNT_TODO_DECLARED
#define RADCORE_REFCOUNT_TODO_DECLARED
typedef int radMemoryAllocator;

extern "C" void* fn_801D1564(radMemoryAllocator allocator, unsigned long size); // radMemoryAlloc
extern "C" void fn_801D1508(radMemoryAllocator allocator, void* p);            // radMemoryFree
extern "C" radMemoryAllocator lbl_802A9A10; // radObject::s_Allocator

class IRefCount {
public:
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

class radObject {
public:
    radObject() { m_thisAllocator = lbl_802A9A10; }
    virtual ~radObject() { lbl_802A9A10 = m_thisAllocator; }

    static void* operator new(unsigned long size, radMemoryAllocator allocator) {
        lbl_802A9A10 = allocator;
        return fn_801D1564(allocator, size);
    }
    static void operator delete(void* p) { fn_801D1508(lbl_802A9A10, p); }

    radMemoryAllocator m_thisAllocator; // 0x4
};

class radRefCount : public radObject {
public:
    radRefCount(unsigned int count) : m_refCount(count) {}

    void AddRef() { m_refCount++; }
    void Release() {
        m_refCount--;
        if (m_refCount == 0) {
            m_refCount = 1000;
            delete this;
        }
    }

    int m_refCount; // 0x8
};

#define IMPLEMENT_REFCOUNTED(ClassName)              \
    virtual void AddRef() { radRefCount::AddRef(); } \
    virtual void Release() { radRefCount::Release(); }
#endif

// TODO(header): IDuckInfo (only duckInfo implements it)
class IDuckInfo : public IRefCount {
public:
    virtual void fn_80063650(unsigned int value) = 0;
    virtual unsigned int fn_80063648() = 0;
};

class duckInfo : public IDuckInfo, public radRefCount {
public:
    IMPLEMENT_REFCOUNTED(duckInfo)

    duckInfo(radMemoryAllocator allocator);
    virtual ~duckInfo();
    virtual void fn_80063650(unsigned int value);
    virtual unsigned int fn_80063648();

    radMemoryAllocator m_unk10; // 0x10
    unsigned int m_unk14;       // 0x14 (0..127)
};

IDuckInfo* fn_80063664(radMemoryAllocator allocator);

#endif
