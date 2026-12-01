#ifndef GAME_GAMELOOPINFO_H
#define GAME_GAMELOOPINFO_H

#include "game/CGameSettings.h"

// Minimal stand-ins for the MSL std::stack / std::deque used by the game loop's state stack.
// A deque is { block size, __cdeque<T*> map of blocks, start index, size }; a __cdeque is a
// circular buffer { capacity, size, start, data }. The out-of-line members are the weak
// instantiations at 0x80014E70-0x800174E4 (provisional unit GameLoopInfo_2.cpp).
namespace std {

template <class T>
class allocator {};

template <class T>
class __cdeque {
public:
    __cdeque() : cap_(0), size_(0), start_(0), data_(0) {}
    ~__cdeque();
    T& operator[](unsigned int i);

    unsigned int cap_;   // 0x0
    unsigned int size_;  // 0x4
    unsigned int start_; // 0x8
    T* data_;            // 0xc
};

template <class T>
__cdeque<T>::~__cdeque() {
    if (data_) {
        operator delete(data_);
    }
}

template <class T>
T& __cdeque<T>::operator[](unsigned int i) {
    i += start_;
    if (i >= cap_) {
        i -= cap_;
    }
    return data_[i];
}

struct __deque_block_size {
    __deque_block_size(const unsigned int& bs) : bs_(bs) {}
    unsigned int bs_; // 0x0
};

template <class T, class Allocator = allocator<T> >
class deque : private __deque_block_size, private __cdeque<T*> {
public:
    explicit deque(const Allocator& a = Allocator());
    deque(const deque& x);
    ~deque() { clear(); }

    bool empty() const { return size_ == 0; }
    T& back() {
        unsigned int i = (size_ - 1) + start_;
        return __cdeque<T*>::operator[](i / bs_)[i % bs_];
    }
    void push_back(const T& x);
    void pop_back();
    void clear();

    // __deque_block_size: block size  0x0
    // __cdeque<T*>: map of blocks     0x4
    unsigned int start_;   // 0x14
    unsigned int size_;    // 0x18
};

template <class T, class Allocator>
deque<T, Allocator>::deque(const Allocator&) : __deque_block_size(128) {
    start_ = 0;
    size_ = 0;
}

template <class T, class Container = deque<T> >
class stack {
public:
    explicit stack(const Container& x = Container()) : c(x) {}

    bool empty() const { return c.empty(); }
    T& top() { return c.back(); }
    void push(const T& x) { c.push_back(x); }
    void pop() { c.pop_back(); }

    Container c; // 0x0
};

}  // namespace std

class FlowServer;

// TODO(header): IRenderable (vtable 0x80205A94; its weak dtor 0x800174E4 is emitted in this TU)
#ifndef GAME_IRENDERABLE_DECLARED
#define GAME_IRENDERABLE_DECLARED
class IRenderable {
public:
    virtual ~IRenderable() {}
    virtual void Display() = 0;
};
#endif
// end TODO(header)

// The main loop: fixed/variable time-step simulation, the two FlowServers (simulation and
// frame) and the input-state stack. The global instance is lbl_80269D14 (defined in the
// CGameSettings TU). Named after the "Game Loop Mode" debug output that GameLoopInfo prints.
// size 0x64
class GameLoop {
public:
    GameLoop();
    ~GameLoop();
    void Init();
    void RegisterSimFlow();
    void RegisterFrameFlow();
    void ParseArg(const char* arg);
    void Run();
    int Frame();
    int Update();
    void UpdateFlow(FlowServer* flow, unsigned int dt, int more);
    unsigned int GetState();
    void ResetState(unsigned int state, bool commit);
    void PushState(unsigned int state, bool commit);
    void PopState(bool commit);
    unsigned int GetDelta();
    unsigned int GetSimDelta();
    void SetState(unsigned int state, bool commit);
    void fn_80014514(int base);

    unsigned int m_startTime;   // 0x0
    unsigned int m_simTime;     // 0x4
    int m_mode;                 // 0x8 1 = fixed, 2 = variable, 3 = fixed with catch-up limit
    int m_savedMode;            // 0xc
    int m_slowFrames;           // 0x10
    unsigned int m_maxDelta;    // 0x14
    unsigned int m_delta;       // 0x18
    unsigned int m_frameDelta;  // 0x1c
    int m_numSims;              // 0x20
    FlowServer* m_simFlow;      // 0x24
    FlowServer* m_frameFlow;    // 0x28
    unsigned int m_state;       // 0x2c
    unsigned int m_prevState;   // 0x30
    std::stack<unsigned int> m_stateStack; // 0x34
    unsigned int m_frameTime;   // 0x50
    void* m_dvd;                // 0x54
    unsigned int m_unk58;       // 0x58
    int m_frameCount;           // 0x5c
    unsigned int m_lastTime;    // 0x60
};

// Debug overlay showing the game loop's timings (global instance lbl_8026ABB0).
// size 0x2C
class GameLoopInfo : public IRenderable {
public:
    virtual void Display();
    void Print(unsigned int frameTime);

    unsigned char m_pad[0x28]; // 0x4
};

inline unsigned int GameLoop::GetSimDelta() {
    unsigned int dt = m_delta;
    if (lbl_80269DA4.fn_80017A8C(0x200) && (m_state & 0x1A0)) {
        dt >>= 1;
    }
    return dt;
}

void* fn_80014BE4(unsigned long size);
void fn_80014C24(void* p);
void fn_80014C64();

#endif
