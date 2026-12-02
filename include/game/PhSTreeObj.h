#ifndef GAME_PHSTREEOBJ_H
#define GAME_PHSTREEOBJ_H

// PhSTreeObj: a physics skeleton, a rigid body made of an array of PhSubSTreeObj joints that
// drive a tPose. TU game/PhSTreeObj.cpp (first of the four TUs in that file):
// .text 0x80139708-0x8013BE24, .data 0x8024D010-0x8024D3A8 (PhSTreeState / PhBasicObjList /
// PhSTreeObj / iPhSpeed / PhSpeed RTTI and vtables; PhSTreeObj vtable 0x8024D228),
// .sdata 0x802A5348-0x802A5354 (statics), .sdata2 0x802AB768-0x802AB798, .sbss 0x802A98C0.
// Physics library: GC/1.2.5n. Include radmath with RMT_VECTOR_ASSIGN defined.

#include "radmath/vector.hpp"
#include "radmath/matrix.hpp"
#include "game/PhSymMat.h"
#include "game/PhRgdBody.h"
#include "game/PhRgdBodyState.h"
#include "game/AccessCounter.h"
#include "game/VoidPList.h"
#include "game/PhCollEl.h"
#include "game/PhPairEl.h"
#include "game/PhOneDOFData.h"

// TODO(header): iPhSpeed / PhSpeed (game/PhUnits.cpp; iPhSpeed ctor 0x8013F5D4, Set
// 0x8013F67C). game/PhUnits.h has inline versions with a different layout (value at 0x8)
// and an unguarded PhUnits that clashes with game/PhRgdBody.h's stand-in.
class iPhSpeed : public PhUnits {
public:
    iPhSpeed(float v); // 0x8013F5D4
    virtual ~iPhSpeed() {}
    float m_value; // 0x4 (internal units)
};
class PhSpeed : public iPhSpeed {
public:
    PhSpeed(float v) : iPhSpeed(v) {}
    virtual ~PhSpeed() {}
};
extern "C" void fn_8013F80C(iPhTime* t, float v);  // iPhTime::Set
extern "C" void fn_8013F67C(iPhSpeed* s, float v); // iPhSpeed::Set
// end TODO(header)

// TODO(header): PhSubSTreeObj (game/PhSubSTreeObj.h derives it from its own PhBasicObj
// stand-in, which clashes with game/PhRgdBody.h's; ctor 0x80136414, dtor 0x801364C8)
class PhSTreeObj;
class PhSubSTreeObj : public PhBasicObj {
public:
    PhSubSTreeObj();
    virtual ~PhSubSTreeObj();

    int m_depth;                // 0x58
    int m_parentIndex;          // 0x5C
    PhSubSTreeObj* m_parent;    // 0x60
    PhSTreeObj* m_tree;         // 0x64
    void* m_children;           // 0x68
    bool m_hasColl;             // 0x6C
    PhSymMat m_inertia;         // 0x70
    rmt::Vector m_localCentre;  // 0x8C
    rmt::Vector m_centre;       // 0x98
    float m_mass;               // 0xA4
    float m_length;             // 0xA8
    float m_unkAC;              // 0xAC
    float m_unkB0;              // 0xB0
    float m_unkB4;              // 0xB4
    PhDOFData* m_dof;           // 0xB8
    rmt::Matrix m_matrix;       // 0xBC
    rmt::Vector m_angVel;       // 0xFC
    rmt::Vector m_vel;          // 0x108
    rmt::Vector m_accel;        // 0x114
    float m_unk120;             // 0x120
    bool m_unk124;              // 0x124
    float m_unk128;             // 0x128
    float m_unk12C;             // 0x12C
    bool m_unk130;              // 0x130
    bool m_unk131;              // 0x131
};
extern "C" void fn_801365F0(PhSubSTreeObj* node);                         // Reset
extern "C" void fn_801366EC(PhSubSTreeObj* node, PhSubSTreeObj* parent);  // SetParent
extern "C" void fn_801368AC(PhSubSTreeObj* node);                         // ComputeInvInertia
extern "C" void fn_801368E4(PhSubSTreeObj* node, float a, float b);       // UpdateDOF
extern "C" void fn_8013691C(PhSubSTreeObj* node);
extern "C" void fn_80136A74(PhSubSTreeObj* node, rmt::Vector a, rmt::Vector b);
extern "C" void fn_80136CA4(PhSubSTreeObj* node, rmt::Vector a, rmt::Vector b, bool flag);
extern "C" bool fn_80138A50(PhSubSTreeObj* node, PhSubSTreeObj* other);   // IsAncestorOf
extern "C" void fn_80138AC4(PhSubSTreeObj* node, rmt::Matrix* m, float scale, bool integrate);
// PhBasicObj slot 0x28 takes a matrix (game/PhRgdBody.h declares it as vf28())
struct PhBasicObjSlots {
    virtual ~PhBasicObjSlots();
    virtual void s0C();
    virtual void s10();
    virtual void s14();
    virtual void s18();
    virtual void s1C();
    virtual void s20();
    virtual void s24();
    virtual void SetMatrix(rmt::Matrix* m); // 0x28
};
// end TODO(header)

// TODO(header): PhLRgdBody (game/PhLRgdBody.h): type 0x70, the joint it is linked to at 0x188
struct PhLRgdBodyLink {
    unsigned char m_pad0[0x188];
    PhSubSTreeObj* m_link; // 0x188
};
// end TODO(header)

// TODO(header): tPose (pure3d skeleton pose; joints of 0x90 bytes)
struct tPoseJoint {
    rmt::Matrix m_local;    // 0x00
    rmt::Matrix m_world;    // 0x40
    tPoseJoint* m_parent;   // 0x80
    unsigned char m_pad84[0xC];
};
struct tPose : public tRefCounted {
    unsigned char m_pad8[0x8];
    tPoseJoint* m_joints;   // 0x10
    bool m_dirty;           // 0x14
};
// end TODO(header)

// TODO(header): debug drawing (game/AccessCounter.cpp TU)
extern "C" void fn_8013E848(rmt::Vector* a, rmt::Vector* b, const void* ca, const void* cb); // debug line
// end TODO(header)

// TODO(header): the PhRgdBody methods PhSTreeObj calls (game/PhRgdBody.cpp / PhParticle.cpp)
extern "C" void fn_80133410(PhBasicObj* obj, void* param); // PhBasicObj::SetParam
extern "C" void fn_80134420(PhRgdBody* obj, float dt);     // PhRgdBody::Update
extern "C" void fn_80134588(PhRgdBody* obj, bool flag);    // PhRgdBody::fn_8012C104
// end TODO(header)

// A list of PhBasicObj* (vtable in this TU; weak dtor 0x8013A25C)
class PhBasicObjList : public VoidPList {
public:
    PhBasicObjList() : VoidPList(2) {}
    virtual ~PhBasicObjList() {}
    PhBasicObj*& operator[](int i) { return (PhBasicObj*&)Get(i); }
    PhBasicObj* GetObj(int i) { return (PhBasicObj*)Get(i); }
    bool Contains(PhBasicObj* o) { return VoidPList::Contains(o); }
    void Remove(PhBasicObj* o) { VoidPList::Remove(o); }
    void Add(PhBasicObj* o) { VoidPList::Add(o); }
};

// size 0x8C, vtable in this TU
class PhSTreeState : public PhRgdBodyState {
public:
    PhSTreeState(short type);
    virtual ~PhSTreeState();

    int m_unk7C;                   // 0x7C
    float m_dt;                    // 0x80
    int m_count;                   // 0x84
    PhRgdBodyState** m_states;     // 0x88
};

// size 0x1E0, vtable 0x8024D228
class PhSTreeObj : public PhRgdBody {
public:
    PhSTreeObj(PhSubSTreeObj* nodes, int count, float mass, float scale);
    virtual ~PhSTreeObj();
    virtual PhBasicObj* Clone();
    virtual void Scale(float s);
    virtual void SetTransform(const rmt::Vector* pos, const rmt::Matrix* m);
    virtual void vf2C(short v);
    virtual bool fn_8012C028(const rmt::Vector* point, const rmt::Vector* impulse,
                             PhSymMat* mat, PhBasicObj* other);
    virtual void fn_8012C104(bool flag);
    virtual void SetParam(void* param);
    virtual void SetMode(int mode);
    virtual void SetCollEl(PhCollEl* el);
    virtual PhRgdBodyState* CreateState();
    virtual void RestoreState(PhRgdBodyState* state);
    virtual void Update(float dt);
    virtual void SaveState(PhRgdBodyState* state);
    virtual void Translate2(const rmt::Vector* d, const rmt::Matrix* rot);
    virtual void Translate(const rmt::Vector* d);
    virtual bool vfA4(rmt::Vector* impulse, rmt::Vector* angular);

    void SetNodes(PhSubSTreeObj* nodes);
    void CopyTo(PhSTreeObj* to);
    void SetPairs(PhPairElList* pairs);
    void UpdateInertia();
    void Step(float dt);
    void ClearImpulse();
    void SetEnv(AccessCounter* env);
    void Damp();
    bool Grab(PhSubSTreeObj* node, PhBasicObj* other);
    void FindCommon(PhSubSTreeObj* a, PhSubSTreeObj* b);
    void Release(PhSubSTreeObj* node);
    void UpdatePose();

    static bool s_unk5348;  // 0x802A5348
    static float s_maxScale; // 0x802A534C
    static float s_dampScale; // 0x802A5350
    static float s_minSpeed; // 0x802A98C0

    AccessCounter* m_env;       // 0x188
    tPose* m_pose;              // 0x18C
    PhSubSTreeObj* m_nodes;     // 0x190
    int m_count;                // 0x194
    float m_dt;                 // 0x198
    bool m_updated;             // 0x19C
    float m_sleepTime;          // 0x1A0
    float m_sleepDelay;         // 0x1A4
    float m_time;               // 0x1A8
    float m_maxSpeedSqr;        // 0x1AC
    float m_damp1B0;            // 0x1B0
    float m_damp1B4;            // 0x1B4
    float m_damp1B8;            // 0x1B8
    PhSubSTreeObj* m_grabbed;   // 0x1BC
    PhSubSTreeObj* m_common;    // 0x1C0
    bool m_hasCommon;           // 0x1C4
    PhPairElList* m_pairs;      // 0x1C8
    rmt::Vector m_impulseAng;   // 0x1CC
    int m_first;                // 0x1D8
};

// 0x8013BAA0: m = mass * (|r|^2 I - r r^T)
void ParallelAxis(PhSymMat* m, const rmt::Vector* r, float mass);

#endif
