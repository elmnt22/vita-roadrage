// UNIT-NOTE: this provisional unit (.text 0x80132234-0x801348B8) holds the tail of one TU and
// three whole TUs (all built with GC/1.2.5n, -O4,p, no fused multiply-add):
//  0. 0x80132234-0x8013263C: the end of the PhLRgdBody TU (game/PhLRgdBody.cpp, 0x80131B9C-):
//     PhLRgdBody methods 0x80132234-0x801325A8 (they use its members at 0x188/0x18C and call
//     PhRgdBody), then two weak inlines (0x801325C8 PhParticle::GetInvMass, 0x801325D0
//     PhBasicObj::fn_801325D0). .sdata2 0x802AB6BC. Not decompiled here: they belong to the
//     PhLRgdBody worker's file.
//  1. the PhMovObj TU: .text 0x8013263C-0x80132E98 (weak tail: the PhObjState,
//     PhBasicObjState and PhMovObjState dtors, PhBasicObj::GetMass/fn_80132E8C/Stop),
//     .sdata2 0x802AB6C0-0x802AB6C7.
//  2. the PhBasicObj + PhObj TU: .text 0x80132E98-0x80133F54 (weak: the iPhTime/iPhLength dtors
//     right after the PhBasicObj ctor; at the end PhBasicObj slots 0x20/0x24/0x28/0x74/0x80 and
//     PhUnits slot 0x0C), .sdata2 0x802AB6C8-0x802AB6D7, .sbss 0x802A9880-0x802A988F,
//     .bss 0x8029B370 (GetTransform's static identity).
//  3. the PhParticle TU: .text 0x80133F54-0x801348B8 (weak tail: the PhParticleState dtor and
//     PhParticle::fn_80132E8C), .sdata2 0x802AB6D8-0x802AB6E7.
// In this file TU 3 comes before TU 2 (annotations still in compiled order) so that PhParticle's
// calls into PhObj are not auto-inlined, as they are not in the target; TU 2 needs its own
// auto-inlining (the PhObj ctor into PhObj::Clone, fn_80133238 into SaveState etc.).
#define RMT_VECTOR_ASSIGN // float-wise Vector copies (see radmath/vector.hpp)
#include "radmath/vector.hpp"
#include "radmath/matrix.hpp"
#include "game/AccessCounter.h"
#include "game/PhCollEl.h"
#include "game/PhBasicObj.h"
#include "game/PhObj.h"
#include "game/PhMovObj.h"
#include "game/PhParticle.h"

// TODO(header): PhSymMat (symmetric 3x3 matrix, game/PhSTreeObj.cpp; vtable 0x8024D3B4)
#ifndef GAME_PHSYMMAT_TODO
#define GAME_PHSYMMAT_TODO
class PhSymMat {
public:
    PhSymMat();                               // 0x8013BE24
    virtual ~PhSymMat();                      // 0x8013BE34
    float m_xx, m_xy, m_xz, m_yy, m_yz, m_zz; // 0x4
};
#endif
// end TODO(header)

// TODO(header): PhUnits / iPhLength / iPhTime (unit conversion, game/iPhEnv.cpp)
#ifndef GAME_PHUNITS_TODO
#define GAME_PHUNITS_TODO
class PhUnits {
public:
    virtual ~PhUnits();     // 0x8013EE54
    virtual void vf0C() {}  // weak 0x80133F50
};
#endif
class iPhLength : public PhUnits {
public:
    iPhLength(float length); // 0x8013F6A4
    virtual ~iPhLength() {}
    float Get() { return m_value; }
    float m_value; // 0x4 (in internal units)
    float m_raw;   // 0x8 (as given)
};
class iPhTime : public PhUnits {
public:
    iPhTime(float time); // 0x8013F764
    virtual ~iPhTime() {}
    float Get() { return m_value; }
    float m_value; // 0x4 (in internal units)
    float m_raw;   // 0x8 (as given)
};
// @rename 0x8013F6A4 __ct__9iPhLengthFf
// @rename 0x8013F764 __ct__7iPhTimeFf
// end TODO(header)

// TODO(header): iPhBasicObjParam / iPhDynObjParam (shared, reference-counted parameter blocks,
// game/iPhEnv.cpp)
class iPhBasicObjParam : public AccessCounter, public PhUnits {
public:
    iPhBasicObjParam(); // 0x8013F230
    virtual ~iPhBasicObjParam();
    unsigned char m_padC[0x24 - 0xC];
};
class iPhDynObjParam : public AccessCounter, public PhUnits {
public:
    iPhDynObjParam(float density); // 0x8013F40C
    virtual ~iPhDynObjParam();
    float m_density;    // 0xC (in internal units)
    float m_unk10;      // 0x10 (as given)
};
// @rename 0x8013F230 __ct__16iPhBasicObjParamFv
// @rename 0x8013F40C __ct__14iPhDynObjParamFf
// end TODO(header)

// TODO(header): pure3d tColour (packed ARGB)
struct tColour {
    tColour(unsigned int c) : m_c(c) {}
    unsigned int m_c;
};
// end TODO(header)

// Weak (inline / compiler-generated) functions in this unit's range:
// @rename 0x80132D70 __dt__10PhObjStateFv
// @rename 0x80132DCC __dt__15PhBasicObjStateFv
// @rename 0x80132E18 __dt__13PhMovObjStateFv
// @rename 0x80132E84 GetMass__10PhBasicObjFv
// @rename 0x80132E8C fn_80132E8C__10PhBasicObjFv
// @rename 0x80132E94 Stop__10PhBasicObjFv
// @rename 0x80132FA8 __dt__7iPhTimeFv
// @rename 0x8013300C __dt__9iPhLengthFv
// @rename 0x80133F1C Scale__10PhBasicObjFf
// @rename 0x80133F20 SetTransform__10PhBasicObjFPCQ23rmt6VectorPCQ23rmt6Matrix
// @rename 0x80133F24 GetScaledTransform__10PhBasicObjFPQ23rmt6Matrix
// @rename 0x80133F48 RestoreState__10PhBasicObjFP15PhBasicObjState
// @rename 0x80133F4C SaveState__10PhBasicObjFP15PhBasicObjState
// @rename 0x80133F50 vf0C__7PhUnitsFv
// @rename 0x8013480C __dt__15PhParticleStateFv
// @rename 0x80134878 fn_80132E8C__10PhParticleFv

// TODO(header): rmt::Sqr (radmath square helper; not in include/radmath yet)
static inline float Sqr(float a) { return a * a; }

// TODO(header): PhCollEl::GetChildren (an inline accessor; PhCollEl.h is not ours)
static inline PhCollElList* GetChildren(PhCollEl* el) { return el->m_children; }

// TODO(header): rmt::Vector::Scale(v, s) (*this = v * s, component-wise); not in radmath yet
static inline void ScaleVector(rmt::Vector& out, const rmt::Vector& v, float s) {
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
}

// physics helpers (game/unk_80122020.cpp)
void fn_80122210(rmt::Vector* angVel, const rmt::Matrix* from, const rmt::Matrix* to, float dt);
void fn_801222D0(const rmt::Matrix* m, float scale, rmt::Matrix* out);
extern "C" void fn_801A2BE0(rmt::Matrix* m);                                         // re-orthonormalise
extern "C" void fn_8013EA64(const rmt::Vector* pos, const rmt::Vector* size, const tColour& colour); // debug box
extern "C" void fn_8013D2E0(void* env, PhParticle* p);                               // apply gravity
extern "C" char* fn_80100E74(char* dst, const char* src, unsigned long n);            // strncpy

// ===========================================================================================
// TU 1: PhMovObj
// ===========================================================================================

// 0x8013263C
PhMovObj::PhMovObj() {
    m_dt = 0.0f;
    m_unkBC = false;
    m_class = 8;
    m_angVel.Set(0.0f, 0.0f, 0.0f);
    m_velocity.Set(0.0f, 0.0f, 0.0f);
}

// 0x801326A8
PhMovObj::~PhMovObj() {}

// 0x8013270C
PhBasicObj* PhMovObj::Clone() {
    PhMovObj* clone = new PhMovObj();
    clone->SetParam(m_param);
    int id = clone->m_id;
    int refCount = clone->m_refCount;
    *clone = *this;
    clone->m_id = id;
    clone->m_refCount = refCount;
    fn_801328AC(clone);
    return clone;
}

// 0x801328AC
void PhMovObj::fn_801328AC(PhMovObj* clone) {
    PhObj::fn_80133860(clone);
}

// 0x801328CC
void PhMovObj::Translate(const rmt::Vector* delta) {
    m_dt = 0.0f;
    PhObj::Translate(delta);
}

// 0x801328F4
void PhMovObj::Move(const rmt::Vector* delta, const rmt::Matrix* rot) {
    m_dt = 0.0f;
    PhObj::Move(delta, rot);
}

// 0x8013291C
void PhMovObj::Move(const rmt::Vector* delta, const rmt::Matrix* rot, float dt) {
    m_dt = dt;
    if (m_dt > 0.0f) {
        ScaleVector(m_velocity, *delta, 1.0f / dt);
        rmt::Matrix old = m_transform;
        m_unkBC = false;
        PhObj::Move(delta, rot);
        fn_80122210(&m_angVel, &old, &m_transform, dt);
    } else {
        PhObj::Move(delta, rot);
    }
}

// 0x80132A40
void PhMovObj::SetTransform(const rmt::Vector* pos, const rmt::Matrix* rot) {
    m_dt = 0.0f;
    PhObj::SetTransform(pos, rot);
}

// 0x80132A68
void PhMovObj::SetTransform(const rmt::Vector* pos, const rmt::Matrix* rot, float dt) {
    m_dt = dt;
    if (m_dt > 0.0f) {
        m_unkBC = false;
        m_velocity.Sub(*pos, m_position);
        m_velocity.Scale(1.0f / dt);
        rmt::Matrix old = m_transform;
        PhObj::SetTransform(pos, rot);
        fn_80122210(&m_angVel, &old, &m_transform, dt);
    } else {
        PhObj::SetTransform(pos, rot);
    }
}

// 0x80132BBC
void PhMovObj::fn_8012C8EC(rmt::Vector* point, rmt::Vector* velocity) {
    if (0.0f == m_dt) {
        velocity->Set(0.0f, 0.0f, 0.0f);
    } else if (m_unkBC) {
        *velocity = m_velocity;
    } else {
        rmt::Vector r;
        r.Sub(*point, m_position);
        velocity->CrossProduct(m_angVel, r);
        velocity->x += m_velocity.x;
        velocity->y += m_velocity.y;
        velocity->z += m_velocity.z;
    }
}

// 0x80132CA8
void PhMovObj::RestoreState(PhBasicObjState* state) {
    PhObj::RestoreState(state);
}

// 0x80132CC8
void PhMovObj::SaveState(PhBasicObjState* state) {
    PhObj::SaveState(state);
}

// 0x80132CE8
PhBasicObjState* PhMovObj::CreateState() {
    PhMovObjState* state = new PhMovObjState(m_class);
    SaveState(state);
    return state;
}

// ===========================================================================================
// TU 3: PhParticle (placed before TU 2, see the UNIT-NOTE)
// ===========================================================================================

// 0x80133F54
PhParticle::PhParticle(float volume, float density) {
    m_baseVolume = volume;
    m_volume = volume;
    m_dynParam = 0;
    m_class = 0x10;
    m_type = 0xC;
    m_velocity.Set(0.0f, 0.0f, 0.0f);
    ClearForce();
    m_dynParam = new iPhDynObjParam(density);
    m_dynParam->AddRef();
    UpdateMass();
}

// 0x80134040
void PhParticle::ClearForce() {
    m_force.Set(0.0f, 0.0f, 0.0f);
}

// 0x80134054
PhParticle::~PhParticle() {
    m_dynParam->Release();
}

// 0x801340C0
PhBasicObj* PhParticle::Clone() {
    PhParticle* clone = new PhParticle(1.0f, 1.0f);
    clone->SetParam(m_param);
    clone->SetDynParam(m_dynParam);
    int id = clone->m_id;
    int refCount = clone->m_refCount;
    *clone = *this;
    clone->m_id = id;
    clone->m_refCount = refCount;
    fn_80134274(clone);
    return clone;
}

// 0x80134274
void PhParticle::fn_80134274(PhParticle* clone) {
    PhObj::fn_80133860(clone);
}

// 0x80134294
void PhParticle::Stop() {
    m_velocity.Set(0.0f, 0.0f, 0.0f);
}

// 0x801342A8
void PhParticle::SetDynParam(iPhDynObjParam* param) {
    if (m_dynParam) {
        m_dynParam->Release();
    }
    if (param == 0) {
        param = new iPhDynObjParam(1.0f);
    }
    m_dynParam = param;
    m_dynParam->AddRef();
    UpdateMass();
}

// 0x80134338
void PhParticle::Integrate(float dt) {
    if (0.0f != dt) {
        rmt::Vector delta = m_velocity;
        float k = dt * m_invMass;
        m_velocity.x += m_force.x * k;
        m_velocity.y += m_force.y * k;
        m_velocity.z += m_force.z * k;
        delta.x += m_velocity.x;
        delta.y += m_velocity.y;
        delta.z += m_velocity.z;
        delta.Scale(0.5f * dt);
        PhObj::Translate(&delta);
    }
}

// 0x80134420
void PhParticle::Update(float dt) {
    if (GetType() == 0xC && dt > 0.0f) {
        if (m_env) {
            fn_8013D2E0(m_env, this);
        }
        Integrate(dt);
        ClearForce();
    }
}

// 0x801344BC
void PhParticle::SetTransform(const rmt::Vector* pos, const rmt::Matrix* rot) {
    ClearForce();
    m_velocity.Set(0.0f, 0.0f, 0.0f);
    PhObj::SetTransform(pos, rot);
}

// 0x8013452C
void PhParticle::fn_8012C004(rmt::Vector* point, PhSymMat* invInertia, PhBasicObj* other) {
    invInertia->m_xx = invInertia->m_yy = invInertia->m_zz = m_invMass;
    invInertia->m_xy = invInertia->m_xz = invInertia->m_yz = 0.0f;
}

// 0x80134550
bool PhParticle::fn_8012C028(rmt::Vector* point, rmt::Vector* impulse, PhSymMat* invInertia,
                             PhBasicObj* other) {
    m_marked = false;
    float invMass = m_invMass;
    m_impulse.x = impulse->x * invMass;
    m_impulse.y = impulse->y * invMass;
    m_impulse.z = impulse->z * invMass;
    return true;
}

// 0x80134588
void PhParticle::fn_8012C104(unsigned char flag) {
    if (!m_marked && !(GetType() & 2)) {
        m_velocity.x += m_impulse.x;
        m_velocity.y += m_impulse.y;
        m_velocity.z += m_impulse.z;
    }
    m_marked = true;
}

// 0x80134610
void PhParticle::Scale(float scale) {
    PhObj::Scale(scale);
    m_volume = m_baseVolume * (scale * Sqr(scale));
    UpdateMass();
}

// 0x80134670
void PhParticle::GetScaledTransform(rmt::Matrix* out) {
    PhObj::GetScaledTransform(out);
}

// 0x80134690
void PhParticle::UpdateMass() {
    m_mass = m_volume * m_dynParam->m_density;
    m_invMass = 1.0f / m_mass;
}

// 0x801346B8
void PhParticle::fn_8012C8EC(rmt::Vector* point, rmt::Vector* velocity) {
    *velocity = m_velocity;
}

// 0x801346D4
void PhParticle::RestoreState(PhBasicObjState* state) {
    PhObj::RestoreState(state);
    PhParticleState* s = (PhParticleState*)state;
    m_velocity.Set(s->m_velocity.x, s->m_velocity.y, s->m_velocity.z);
    m_type = s->m_type;
}

// 0x8013472C
void PhParticle::SaveState(PhBasicObjState* state) {
    PhObj::SaveState(state);
    PhParticleState* s = (PhParticleState*)state;
    s->m_velocity = m_velocity;
    s->m_type = m_type;
}

// 0x80134784
PhBasicObjState* PhParticle::CreateState() {
    PhParticleState* state = new PhParticleState(m_class);
    SaveState(state);
    return state;
}

// ===========================================================================================
// TU 2: PhBasicObj and PhObj
// ===========================================================================================

static float s_unitScale; // 0x802A9880 (length per time unit)
static int s_nextId;      // 0x802A9884

// 0x80132E98
PhBasicObj::PhBasicObj() {
    m_class = 2;
    m_type = 2;
    m_collEl = 0;
    m_unk40 = false;
    m_env = 0;
    m_param = 0;
    m_marked = true;
    m_unk4D = false;
    m_unk54 = false;
    m_id = s_nextId++;
    m_position.Set(0.0f, 0.0f, 0.0f);
    SetParam(0);
    if (0.0f == s_unitScale) {
        iPhLength length(0.1f);
        iPhTime time(1.0f);
        s_unitScale = length.Get() / time.Get();
    }
    m_unk10 = 0;
}

// 0x80133070
PhBasicObj::~PhBasicObj() {
    if (m_collEl) {
        delete m_collEl;
    }
    m_param->Release();
}

// 0x80133100
PhBasicObj* PhBasicObj::Clone() {
    PhBasicObj* clone = new PhBasicObj();
    clone->SetParam(m_param);
    int id = clone->m_id;
    int refCount = clone->m_refCount;
    *clone = *this;
    clone->m_id = id;
    clone->m_refCount = refCount;
    fn_80133310(clone);
    return clone;
}

// 0x80133238
void PhBasicObj::fn_80133238() {
    if (!m_unk40) {
        if (m_unk54 && GetChildren(m_collEl) == 0) {
            fn_801332B8();
        } else {
            m_unk40 = true;
            m_collEl->fn_80128CDC();
        }
    }
    m_unk54 = false;
}

// 0x801332B8
void PhBasicObj::fn_801332B8() {
    m_unk40 = true;
    m_collEl->fn_80128CA8();
    m_collEl->UpdateExtents();
}

// 0x80133310
void PhBasicObj::fn_80133310(PhBasicObj* clone) {
    if (m_collEl && !m_unk40) {
        fn_80133238();
    }
    if (m_class != 0x150) {
        clone->m_collEl = m_collEl->Clone();
        clone->m_collEl->SetOwner(clone, true);
    }
    fn_80100E74(clone->m_name, m_name, 0x17);
    clone->m_name[0x17] = 0;
}

// 0x80133410
void PhBasicObj::SetParam(iPhBasicObjParam* param) {
    if (m_param) {
        m_param->Release();
    }
    if (param == 0) {
        param = new iPhBasicObjParam();
    }
    m_param = param;
    m_param->AddRef();
}

// 0x80133488
void PhBasicObj::SetCollEl(PhCollEl* el) {
    m_collEl = el;
    if (m_collEl) {
        m_collEl->SetOwner(this, true);
    }
    m_unk40 = false;
}

// 0x801334D4
rmt::Matrix* PhBasicObj::GetTransform() {
    static rmt::Matrix identity;
    identity.Identity();
    return &identity;
}

// 0x80133520
PhBasicObjState* PhBasicObj::CreateState() {
    return new PhBasicObjState(m_class);
}

// 0x8013356C
void PhBasicObj::DebugDraw(int mode) {
    if (mode == 2) {
        rmt::Vector size;
        if (m_collEl) {
            ScaleVector(size, m_collEl->m_extents, 0.05f);
        } else {
            size.x = size.y = size.z = 0.1f;
        }
        fn_8013EA64(&m_position, &size, tColour(0xFF32C800));
    }
}

// 0x801335F4
PhObj::PhObj() {
    m_scale = 1.0f;
    m_class = 4;
    m_transform.Identity();
    m_position.Set(0.0f, 0.0f, 0.0f);
}

// 0x80133660
PhObj::~PhObj() {}

// 0x80133700
PhBasicObj* PhObj::Clone() {
    PhObj* clone = new PhObj();
    clone->SetParam(m_param);
    int id = clone->m_id;
    int refCount = clone->m_refCount;
    *clone = *this;
    clone->m_id = id;
    clone->m_refCount = refCount;
    fn_80133860(clone);
    return clone;
}

// 0x80133860
void PhObj::fn_80133860(PhObj* clone) {
    PhBasicObj::fn_80133310(clone);
}

// 0x801338F4
void PhObj::Scale(float scale) {
    m_scale = scale;
    if (m_collEl) {
        m_collEl->Scale(scale);
    }
}

// 0x80133930
void PhObj::SetTransform(const rmt::Vector* pos, const rmt::Matrix* rot) {
    m_position = *pos;
    m_transform = *rot;
    m_transform.IdentityTranslation();
    m_unk40 = false;
}

// 0x80133A00
void PhObj::Translate(const rmt::Vector* delta) {
    m_position.x += delta->x;
    m_position.y += delta->y;
    m_position.z += delta->z;
    m_unk40 = false;
}

// 0x80133A3C
void PhObj::Move(const rmt::Vector* delta, const rmt::Matrix* rot) {
    m_position.x += delta->x;
    m_position.y += delta->y;
    m_position.z += delta->z;
    rmt::Matrix r = *rot;
    r.IdentityTranslation();
    r.IdentityProjection();
    r.Mult(m_transform);
    m_transform = r;
    fn_801A2BE0(&m_transform);
    m_unk40 = false;
}

// 0x80133CBC
void PhObj::GetScaledTransform(rmt::Matrix* out) {
    fn_801222D0(&m_transform, m_scale, out);
    out->FillTranslate(m_position);
}

// 0x80133D08
void PhObj::RestoreState(PhBasicObjState* state) {
    PhObjState* s = (PhObjState*)state;
    if (m_scale != s->m_scale) {
        Scale(s->m_scale);
    }
    SetTransform(&s->m_position, &s->m_transform);
    fn_80133238();
}

// 0x80133DFC
void PhObj::SaveState(PhBasicObjState* state) {
    PhObjState* s = (PhObjState*)state;
    s->m_position = m_position;
    s->m_transform = m_transform;
    s->m_scale = m_scale;
}

// 0x80133EA0
PhBasicObjState* PhObj::CreateState() {
    PhObjState* state = new PhObjState(m_class);
    SaveState(state);
    return state;
}
