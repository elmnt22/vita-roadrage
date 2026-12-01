#ifndef GAME_PHIZSIM_H
#define GAME_PHIZSIM_H

#include "game/FlowServer.h"

// TODO(header): Task (game task base, vtable 0x80202FCC; same block as game/cRenderEngine.h)
#ifndef GAME_TASK_RENDERENGINE_TODO
#define GAME_TASK_RENDERENGINE_TODO
class Task {
public:
    Task() {}
    virtual ~Task() {}
    virtual void OnUpdate(FlowServer* server, int id, unsigned int x, unsigned int y,
                          unsigned int mask, int userData) = 0;
    virtual void OnUpdate2(FlowServer* server, int id, unsigned int x, unsigned int y,
                           unsigned int a, unsigned int b, int userData) = 0;
    virtual void OnEnter(FlowServer* server, int id, unsigned int oldState, unsigned int newState,
                         int userData) = 0;
    virtual bool OnInput(FlowServer* server, int id, unsigned int oldState, unsigned int newState,
                         int userData) = 0;
    virtual void OnLeave(FlowServer* server, int id, unsigned int oldState, unsigned int newState,
                         int userData) = 0;
    virtual const char* GetName();
};
#endif
// end TODO(header)

// TODO(header): rmt::Vector (radmath)
#ifndef RMT_VECTOR_TODO
#define RMT_VECTOR_TODO
namespace rmt {
class Vector {
public:
    Vector() {}
    Vector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float x, y, z;
};
}
#endif
// end TODO(header)

class PhObj;
class PhWorld;
class PhEnv;
class PhizAICollSolver;

// One remembered collision pair (the same pair is not reported again within
// lbl_802A2D70 = 200 ms).
struct PhizCollision {
    unsigned int m_time; // 0x0
    PhObj* m_a;          // 0x4
    PhObj* m_b;          // 0x8
};

// The physics simulation task: owns the physics world, its environment and the AI collision
// solver while the game is in a driving state (state mask 0x13F0), steps the world and the
// players/AI players every frame and turns physics collisions into game events (7, 8, 9, 0x13).
// The global instance is lbl_8026A304. vtable 0x8021322C, size 0x10C
class PhizSim : public Task {
public:
    PhizSim();
    virtual ~PhizSim();
    void fn_80090DB0();
    bool FindPair(PhObj* a, PhObj* b, int* index);
    bool FindCollision(PhObj* a, PhObj* b, int* index);
    bool IsRecent(PhObj* a, PhObj* b);
    void RecordCollision(unsigned int time, PhObj* a, PhObj* b);
    void OnCollision(PhObj* a, PhObj* b, const rmt::Vector* pos, float impulse);
    virtual void OnUpdate(FlowServer* server, int id, unsigned int elapsed, unsigned int y,
                          unsigned int mask, int userData);
    virtual void OnUpdate2(FlowServer* server, int id, unsigned int x, unsigned int y,
                           unsigned int a, unsigned int b, int userData) {}
    virtual void OnEnter(FlowServer* server, int id, unsigned int oldState, unsigned int newState,
                         int userData);
    virtual bool OnInput(FlowServer* server, int id, unsigned int oldState, unsigned int newState,
                         int userData);
    virtual void OnLeave(FlowServer* server, int id, unsigned int oldState, unsigned int newState,
                         int userData);
    virtual const char* GetName() { return "PhizSim"; }

    // 0x0 Task vptr
    PhizCollision m_collisions[20]; // 0x4 ring buffer
    int m_nextCollision;            // 0xF4
    PhWorld* m_world;               // 0xF8
    PhEnv* m_env;                   // 0xFC
    PhizAICollSolver* m_solver;     // 0x100
    bool m_unk104;                  // 0x104
    float m_unk108;                 // 0x108
};

#endif
