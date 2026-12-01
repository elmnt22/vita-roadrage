#ifndef GAME_RAGEPLAYLIST_H
#define GAME_RAGEPLAYLIST_H

// The ragePlayList TU: .text 0x8006B9D8-0x8006C500 (factory and ctor sit at the end of the
// provisional unit game/PlayList.cpp), .data 0x8020E7B8-0x8020E938.

#include "game/duckInfo.h" // IRefCount, radObject, radRefCount, radMemoryAllocator

// TODO(header): ref<T> (radcore smart pointer; same shape as the copies in
// game/CUserController.h / game/CUserInputButton.h, which also declare IRefCount).
#ifndef RADCORE_REF_ONLY_TODO_DECLARED
#define RADCORE_REF_ONLY_TODO_DECLARED
template <class T>
class ref {
public:
    ref() : m_p(0) {}
    ~ref() {
        if (m_p) {
            T* p = m_p;
            m_p = 0;
            p->Release();
        }
    }
    T** operator&() { T** pp = &m_p; return pp; }
    operator T*() const { return m_p; }
    T* operator->() const { return m_p; }
    // Same as operator->, but the inlined local costs the caller a stack slot. The original
    // frames have exactly one such slot per call site written with Get() here; the real
    // source construct is unknown.
    T* Get() const {
        T* p = m_p;
        return p;
    }

    T* m_p; // 0x0
};
#endif
// end TODO(header)

// TODO(header): radcore string / object list (only the slots used here)
#ifndef RADCORE_STRING_LIST_TODO_DECLARED
#define RADCORE_STRING_LIST_TODO_DECLARED
class IRadString : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void SetString(const char* s) = 0; // 0x18
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual const char* GetString() = 0; // 0x24
};

class IRadObjectList : public IRefCount {
public:
    virtual void AddObject(IRefCount* obj) = 0;          // 0x10
    virtual void RemoveObject(IRefCount* obj) = 0;       // 0x14
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual IRefCount* GetAt(unsigned int index) = 0;   // 0x20
    virtual unsigned int GetSize() = 0;                 // 0x24
};

extern "C" void fn_801E29A8(IRadString** out, radMemoryAllocator allocator);     // radStringCreate
extern "C" void fn_801D2C80(IRadObjectList** out, radMemoryAllocator allocator); // radObjectListCreate
#endif

// The object the play list reports the current song's volume to (slot 0x18 takes a float).
class IRagePlayListVolume : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void SetVolume(float volume) = 0; // 0x18
};
// end TODO(header)

class IRagePlayList : public IRefCount {
public:
    virtual void SetName(const char* name) = 0;                                      // 0x10
    virtual const char* GetName() = 0;                                               // 0x14
    virtual const char* GetCurrentName() = 0;                                        // 0x18
    virtual void AddSong(const char* file, const char* name, unsigned int volume) = 0; // 0x1C
    virtual void Shuffle() = 0;                                                      // 0x20
    virtual const char* Next() = 0;                                                  // 0x24
    virtual const char* Prev() = 0;                                                  // 0x28
    virtual const char* Select(unsigned int index) = 0;                              // 0x2C
    virtual void SetVolumeTarget(IRagePlayListVolume* target) = 0;                   // 0x30
};

class ragePlayList : public IRagePlayList, public radRefCount {
public:
    class RagePlayListNode : public IRefCount, public radRefCount {
    public:
        IMPLEMENT_REFCOUNTED(RagePlayListNode)

        RagePlayListNode(const char* file, const char* name, unsigned int volume,
                         radMemoryAllocator allocator);
        virtual ~RagePlayListNode();

        ref<IRadString> m_file; // 0x10
        ref<IRadString> m_name; // 0x14
        unsigned int m_volume;  // 0x18
        bool m_unk1C;           // 0x1C
    };

    ragePlayList(radMemoryAllocator allocator);
    virtual void AddRef();
    virtual void Release();
    virtual void SetName(const char* name);
    virtual const char* GetName();
    virtual const char* GetCurrentName();
    virtual void AddSong(const char* file, const char* name, unsigned int volume);
    virtual void Shuffle();
    virtual const char* Next();
    virtual const char* Prev();
    virtual const char* Select(unsigned int index);
    virtual void SetVolumeTarget(IRagePlayListVolume* target);
    virtual ~ragePlayList();

    RagePlayListNode* GetNode(unsigned int index) {
        return static_cast<RagePlayListNode*>(m_list->GetAt(index));
    }

    IRagePlayListVolume* m_volumeTarget; // 0x10
    radMemoryAllocator m_allocator;      // 0x14
    unsigned int m_current;              // 0x18
    ref<IRadObjectList> m_list;          // 0x1C
    ref<IRadString> m_name;              // 0x20
};

extern "C" IRefCount* fn_8006B9D8(radMemoryAllocator allocator);

#endif
