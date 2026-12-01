#ifndef GAME_CGAMECONTROLLERSYSTEM_H
#define GAME_CGAMECONTROLLERSYSTEM_H

// TODO(header): std::vector / std::allocator (MSL)
// Minimal stand-in reproducing the MSL layout seen in this game: { capacity, size, data }.

namespace std {

template <class T>
class allocator {
public:
    allocator() {}
    allocator(const allocator&) {}
    T* allocate(unsigned int n);
    void deallocate(T* p, unsigned int) { ::operator delete(p); }
};

template <class A, class B>
class __compressed_pair : private A {
public:
    __compressed_pair(const A& a) : A(a) {}
    __compressed_pair(const A& a, const B& b) : A(a), m_second(b) {}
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
    typedef T* iterator;
    typedef unsigned int size_type;

    vector(const Allocator& a = Allocator()) : __vec_base<T, Allocator>(a) {}
    ~vector() {}

    iterator begin() { return m_data; }
    iterator end() { return begin() + size(); }
    size_type size() const { return m_size; }
    T& operator[](size_type n) { return m_data[n]; }

    void push_back(const T& x);
    void reserve(size_type n);
};

} // namespace std

// TODO(header): IRefCount (radcore)
struct IRefCount {
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

// TODO(header): ref<T> (radcore smart pointer)
template <class T>
class ref {
public:
    ref() : m_p(0) {}
    ref(T* p) : m_p(p) {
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
    ref& operator=(T* p) {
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
        return *this;
    }
    operator T*() const { return m_p; }
    T* operator->() const { return m_p; }

    T* m_p;
};

// TODO(header): IRadController (radcore)
struct IRadController : IRefCount {
    virtual bool IsConnected() = 0;     // 0x10
    virtual void vf0x14() = 0;
    virtual const char* GetType() = 0;  // 0x18
};

// TODO(header): IRadControllerConnectionChangeCallback (radcore)
struct IRadControllerConnectionChangeCallback {
    virtual void OnControllerConnectionStatusChange(IRadController* pController) = 0;
};

// TODO(header): IRadControllerSystem (radcore)
struct IRadControllerSystem : IRefCount {
    virtual void vf0x10() = 0;
    virtual void vf0x14() = 0;
    virtual IRadController* GetControllerByLocation(const char* location) = 0; // 0x18
    virtual void vf0x1c() = 0;
    virtual void vf0x20() = 0;
    virtual void vf0x24() = 0;
    virtual void vf0x28() = 0;
    virtual void RegisterConnectionChangeCallback(IRadControllerConnectionChangeCallback* cb) = 0; // 0x2c
};

// TODO(header): EventListener
class EventListener {
public:
    EventListener();
    virtual ~EventListener();
    virtual void HandleEvent(int id, void* data) = 0;

    unsigned int m_unk4; // 0x4
};

// TODO(header): Task
class Task {
public:
    Task() {}
    virtual ~Task() {}
    virtual void fn_80005CFC(unsigned int, unsigned int, unsigned int elapsedMs, unsigned int, unsigned int state) = 0;
    virtual void fn_80006978() = 0;
    virtual void fn_80005E4C() = 0;
    virtual bool fn_8000697C() = 0;
    virtual void fn_80005E88() = 0;
    virtual const char* GetName() { return 0; }
};

// TODO(header): CUserController
class CUserController {
public:
    CUserController(unsigned int index); // 0x80007454
    virtual void vf0x08();
    virtual void vf0x0c();
    virtual void vf0x10();
    virtual void vf0x14();
    virtual void vf0x18();
    virtual void vf0x1c();
    virtual void vf0x20(IRadController* controller);
    virtual void vf0x24();
    virtual void vf0x28();
    virtual void vf0x2c();
    virtual void vf0x30();
    virtual void vf0x34();
    virtual bool vf0x38();
    virtual void vf0x3c(float dt);
    virtual void vf0x40();
    virtual void vf0x44();
    virtual void vf0x48();
    virtual void vf0x4c(int x);
    virtual int vf0x50();

    ref<IRadController> GetController() { return m_controller; }

    unsigned char m_pad4[0x18];      // 0x4
    IRadController* m_controller;    // 0x1c
    unsigned char m_pad20[0x14];     // 0x20
    unsigned char m_unk34;           // 0x34
};

class CGameControllerSystem : public Task, public EventListener, public IRadControllerConnectionChangeCallback {
public:
    CGameControllerSystem();
    virtual ~CGameControllerSystem();

    void fn_80005AA0();
    virtual void fn_80005CFC(unsigned int, unsigned int, unsigned int elapsedMs, unsigned int, unsigned int state);
    virtual void fn_80006978() {}
    virtual void fn_80005E4C();
    void fn_80005E50(unsigned int index);
    virtual bool fn_8000697C() { return true; }
    virtual void fn_80005E88();
    virtual const char* GetName() { return "Game Controller System"; }
    virtual void HandleEvent(int id, void* data);
    void fn_80005F68(unsigned int index, int x);
    void fn_80005FA8(unsigned int index, void* mapper);
    void fn_80005FF0(unsigned int index, void* mapper);
    int fn_80006038();
    virtual void OnControllerConnectionStatusChange(IRadController* pController);
    void fn_8000610C();
    void fn_800063F0(int x);
    void fn_80006464(int index, int x);
    int fn_800064B8(int index);
    void fn_800064FC(unsigned int index, int x);
    int fn_80006548(unsigned int index);

    unsigned int m_unk10;                            // 0x10
    ref<IRadControllerSystem> m_controllerSystem;   // 0x14
    unsigned int m_unk18;                            // 0x18
    std::vector<CUserController*> m_controllers;     // 0x1c
    unsigned int m_unk28;                            // 0x28
    unsigned int m_unk2c;                            // 0x2c
    unsigned int m_unk30;                            // 0x30
    unsigned int m_unk34;                            // 0x34
    unsigned int m_idleTime;                         // 0x38
    unsigned int m_idleTimeout;                      // 0x3c
    bool m_idle;                                     // 0x40
    int m_numConnected;                              // 0x44
};

#endif
