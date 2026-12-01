#ifndef GAME_CUSERCONTROLLER_H
#define GAME_CUSERCONTROLLER_H

#include "game/IButtonedObject.h"

// TODO(header): IRefCount / ref<T> (radcore). Same guard as game/CUserInputButton.h; this
// copy has the full operator set CUserController needs (operator= returns T*, as seen in the
// out-of-line instantiations 0x8000947C / 0x80009568).
#ifndef TODO_HEADER_RADCORE_REF
#define TODO_HEADER_RADCORE_REF
struct IRefCount {
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

template <class T>
class ref {
public:
    ref() : m_p(0) {}
    ref(T* p) : m_p(p) {
        if (m_p) {
            m_p->AddRef();
        }
    }
    ref(const ref& r) : m_p(r.m_p) {
        if (m_p) {
            m_p->AddRef();
        }
    }
    ~ref() {
        if (m_p) {
            T* p = m_p;
            m_p = 0;
            p->Release();
        }
    }
    T* operator=(T* p) {
        if (m_p != p) {
            T* old = m_p;
            m_p = p;
            if (m_p) {
                m_p->AddRef();
            }
            if (old) {
                old->Release();
            }
        }
        return m_p;
    }
    T** operator&() { return &m_p; }
    operator T*() const { return m_p; }
    T* operator->() const { return m_p; }

    T* m_p; // 0x0
};
#endif
// end TODO(header)

// TODO(header): radcore controller interfaces (only the slots used here are named)
#ifndef TODO_HEADER_RADCONTROLLER
#define TODO_HEADER_RADCONTROLLER
struct IRadControllerInputPoint : IRefCount {
    virtual const char* GetName() = 0;                  // 0x10
    virtual const char* GetType() = 0;                  // 0x14
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual float GetCurrentValue(unsigned int i) = 0;  // 0x28
    virtual void SetRange(float min, float max) = 0;    // 0x2C
};

struct IRadControllerOutputPoint : IRefCount {
    virtual const char* GetName() = 0;  // 0x10
    virtual const char* GetType() = 0;  // 0x14
    virtual float GetGain() = 0;        // 0x18
    virtual void SetGain(float g) = 0;  // 0x1C
};

struct IRadController : IRefCount {
    virtual bool IsConnected() = 0; // 0x10
    virtual void vf14() = 0;
    virtual const char* GetType() = 0; // 0x18
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual unsigned int GetNumberOfInputPoints() = 0;                          // 0x38
    virtual IRadControllerInputPoint* GetInputPointByIndex(unsigned int i) = 0;   // 0x3C
    virtual unsigned int GetNumberOfOutputPoints() = 0;                         // 0x40
    virtual IRadControllerOutputPoint* GetOutputPointByIndex(unsigned int i) = 0; // 0x44
};
#endif
// end TODO(header)

// TODO(header): EventListener
#ifndef TODO_HEADER_EVENTLISTENER
#define TODO_HEADER_EVENTLISTENER
class EventListener {
public:
    EventListener();          // fn_80010B6C
    virtual ~EventListener(); // fn_80010B84
    virtual void HandleEvent(int id, void* data, int unk) = 0;

    unsigned int m_unk4; // 0x4
};
#endif
// end TODO(header)

class CMapper;
class CMappable;
class IButtonMapper;
class CUserInputButton;
class HapticRender;

// TODO(header): std::vector stand-in (MSL layout { capacity, size, data }); see
// game/CGameControllerSystem.h. Only declared here, defined in the .cpp.
#ifndef TODO_HEADER_STD_VECTOR
#define TODO_HEADER_STD_VECTOR
namespace std {

template <class T>
class allocator {
public:
    allocator() {}
    allocator(const allocator&) {}
    void deallocate(T* p, unsigned int) { ::operator delete(p); }
};

template <class A, class B>
class __compressed_pair : private A {
public:
    __compressed_pair(const A& a) : A(a) {}
    B m_second;
};

template <class T, class Allocator>
class __vec_base {
public:
    __vec_base(Allocator a) : m_capacity(a) {
        m_capacity.m_second = 0;
        m_size = 0;
        m_data = 0;
    }
    ~__vec_base() {
        if (m_data) {
            Allocator().deallocate(m_data, m_capacity.m_second);
        }
    }

    __compressed_pair<Allocator, unsigned int> m_capacity; // 0x0
    unsigned int m_size;                                   // 0x4
    T* m_data;                                             // 0x8
};

template <class T, class Allocator = allocator<T> >
class vector : public __vec_base<T, Allocator> {
public:
    typedef unsigned int size_type;

    vector(const Allocator& a = Allocator()) : __vec_base<T, Allocator>(a) {}
    ~vector() {}

    size_type size() const { return m_size; }
    T* begin() { return m_data; }
    T& operator[](size_type n) { return *(begin() + n); }

    void push_back(const T& x);
    void reserve(size_type n);
};

} // namespace std
#endif
// end TODO(header)

// Per-player game controller: owns the input buttons of one physical controller, the
// button mappers feeding CMappable targets and the force-feedback (HapticRender).
// size 0x38
class CUserController : public IButtonedObject, public EventListener {
public:
    CUserController(int index);
    virtual ~CUserController();
    virtual void SetController(IRadController* controller); // 0x20
    virtual void Init();                                     // 0x24
    virtual void ReleaseController();                        // 0x28
    virtual void fn_8000731C(int unk);                       // 0x2C
    virtual void fn_8000739C(int unk);                       // 0x30
    virtual void HandleEvent(int id, void* data, int unk);   // 0x34
    virtual bool Poll();                                     // 0x38
    virtual void Update(float dt);                           // 0x3C
    virtual void ForceUpdate();                              // 0x40
    virtual bool AddMapping(const char* name, int to, IButtonMapper* mapper); // 0x44
    virtual int FindButton(const char* name);                // 0x48
    virtual void EnableHaptics(bool enable);                 // 0x4C
    virtual bool HapticsEnabled();                           // 0x50
    virtual int OnButton(int controllerId, int buttonId, float value);

    void fn_8000741C(int mask);
    void Pause();
    void Resume();
    void SetConnected(bool connected);
    void RegisterEvents(int index);
    void AddMapper(CMappable* target);
    void LoadMappings();
    void RemoveMapper(CMappable* target);

    ref<IRadController> GetController() { return m_controller; }

    // 0x00 IButtonedObject vptr, 0x04 EventListener
    int m_unkC;                                  // 0x0C
    std::vector<CUserInputButton*> m_buttons;    // 0x10
    ref<IRadController> m_controller;            // 0x1C
    CMapper* m_mappers;                          // 0x20
    int m_index;                                 // 0x24
    bool m_unk28;                                // 0x28
    HapticRender* m_haptic;                      // 0x2C
    unsigned int m_numInputs;                    // 0x30
    bool m_paused;                               // 0x34
    bool m_pauseChanged;                         // 0x35
};

#endif
