// UNIT-NOTE: one TU (the physics rigid body): .text 0x801348B8-0x80136414 (this unit plus
// game/PhRgdBodyState.cpp, which is the weak inline ~PhRgdBodyState emitted at the end),
// .data 0x8024CC18-0x8024CE70 (state RTTI names/base lists, PhRgdBodyState / PhRgdBody / PhTime
// vtables), .sdata 0x802A5228-0x802A52B3 (a 5.0f static, then RTTI), .sbss 0x802A9890 (float
// static). Physics library: GC/1.2.5n. The weak PhTime dtor sits right after the first ctor.
#define RMT_VECTOR_ASSIGN // float-wise Vector copies (see radmath/vector.hpp)
#include "radmath/vector.hpp"
#include "radmath/matrix.hpp"
#include "game/PhRgdBody.h"
#include "game/PhRgdBodyState.h"

// TODO(header): PhCollEl (game/PhCollEl.h has it, but its PhBasicObj forward declaration is fine)
#include "game/PhCollEl.h"
// end TODO(header)

// TODO(header): physics maths helpers (game/unk_80122020.cpp)
bool fn_80122340(const rmt::Vector* w, rmt::Quaternion* q); // rotation vector -> quaternion
void fn_801224B4(float x);                                   // finite check (result unused)
// end TODO(header)

// TODO(header): debug drawing (game/AccessCounter.cpp TU)
struct tColour {
    tColour(unsigned int c) : m_colour(c) {}
    unsigned int m_colour;
};
extern "C" void fn_8013EA64(rmt::Vector* centre, rmt::Vector* extents, const tColour& colour);
// end TODO(header)

static float s_maxAngularVelocity = 5.0f;
static float s_damping;

static inline bool NonZero(const rmt::Vector& v) {
    return v.x != 0.0f || v.y != 0.0f || v.z != 0.0f;
}

static inline void ScaleVec(rmt::Vector& out, const rmt::Vector& in, float s) {
    out.x = in.x * s;
    out.y = in.y * s;
    out.z = in.z * s;
}

static inline float Max(float a, float b) { return a < b ? b : a; }

static inline void ClampAngularVelocity(rmt::Vector& w) {
    if (w.MagnitudeSqr() > s_maxAngularVelocity * s_maxAngularVelocity) {
        float scale = s_maxAngularVelocity / sqrtf(w.MagnitudeSqr());
        w.x *= scale;
        w.y *= scale;
        w.z *= scale;
    }
}

// 0x801348B8
// NONMATCHING: code identical, but the PhTime temporary sits 4 bytes lower in the frame (0x28 vs 0x2C)
PhRgdBody::PhRgdBody(const rmt::Vector& centre, const PhSymMat& inertia, float a, float b)
    : PhParticle(a, b) {
    m_type = 0x50;
    m_centre = centre;
    m_centreOffset = centre;
    m_hasOffset = NonZero(m_centre);
    fn_8013BF94(&m_inertia, &inertia, m_dynParam->GetUnkC() / b);
    fn_80135674();
    fn_801A2E08(&m_orientation);
    if (s_damping == 0.0f) {
        s_damping = 1.0f / PhTime(10.0f).Get();
    }
}

// @rename 0x80134A3C __dt__6PhTimeFv

// 0x80134AB0
PhRgdBody::PhRgdBody(float a, float b) : PhParticle(a, b) {
    m_type = 0x50;
    fn_8013C618(&m_inertia);
    fn_8013BF48(&m_inertia, m_mass);
    m_hasOffset = false;
    fn_80135674();
    fn_801A2E08(&m_orientation);
}

// 0x80134B40
PhRgdBody::~PhRgdBody() {}

// 0x80134BC8
void PhRgdBody::vf64() {
    m_angVelocity.x = 0.0f;
    m_angVelocity.y = 0.0f;
    m_angVelocity.z = 0.0f;
    m_angMomentum.x = 0.0f;
    m_angMomentum.y = 0.0f;
    m_angMomentum.z = 0.0f;
    m_torque.x = 0.0f;
    m_torque.y = 0.0f;
    m_torque.z = 0.0f;
    PhParticle::vf64();
}

// 0x80134C10
PhBasicObj* PhRgdBody::Clone() {
    PhRgdBody* clone = new PhRgdBody(1.0f, 1.0f);
    clone->SetParam(m_param);
    clone->SetDynParam(m_dynParam);
    void* unk50 = clone->m_unk50;
    int refCount = clone->m_refCount;
    *clone = *this;
    clone->m_unk50 = unk50;
    clone->m_refCount = refCount;
    fn_80134F0C(clone);
    return clone;
}

// 0x80134F0C
void PhRgdBody::fn_80134F0C(PhBasicObj* to) {
    PhParticle::fn_80134274(to);
}

// 0x80134F2C
void PhRgdBody::GetCentreOffset(rmt::Vector* out) {
    if (m_hasOffset) {
        out->x = m_centreOffset.x;
        out->y = m_centreOffset.y;
        out->z = m_centreOffset.z;
        return;
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
}

// 0x80134F68
void PhRgdBody::SetCentreOffset(const rmt::Vector* offset) {
    if (m_type == 0x50) {
        rmt::Matrix transform = m_transform;
        rmt::Vector position = m_position;
        m_transform.Identity();
        m_position.x = 0.0f;
        m_position.y = 0.0f;
        m_position.z = 0.0f;
        SetTransform(&m_position, &m_transform);
        fn_801332B8(this);
        if (offset->MagnitudeSqr() < 0.00001f) {
            m_hasOffset = false;
        } else {
            m_hasOffset = true;
            m_centreOffset.x = offset->x;
            m_centreOffset.y = offset->y;
            m_centreOffset.z = offset->z;
        }
        UpdateCentre();
        if (m_collEl) {
            m_collEl->SetOwner(0, true);
            m_collEl->SetOwner(this, true);
        }
        SetTransform(&position, &transform);
        UpdateCentre();
    }
}

// 0x801351F8
void PhRgdBody::Scale(float s) {
    float ratio = s / m_scale;
    m_centreOffset.x *= ratio;
    m_centreOffset.y *= ratio;
    m_centreOffset.z *= ratio;
    UpdateCentre();
    fn_8013BF48(&m_inertia, ratio * ratio);
    PhParticle::Scale(s);
}

// 0x801352E8
void PhRgdBody::vf8C() {
    float mass = m_mass;
    PhParticle::vf8C();
    fn_8013BF48(&m_inertia, m_mass / mass);
    UpdateInertia();
}

// 0x80135338
void PhRgdBody::Translate(const rmt::Vector* d) {
    m_centre.x += d->x;
    m_centre.y += d->y;
    m_centre.z += d->z;
    m_position.x += d->x;
    m_position.y += d->y;
    m_position.z += d->z;
    m_unk40 = false;
}

// 0x801353A4
void PhRgdBody::Translate2(const rmt::Vector* d, const rmt::Matrix* rot) {
    rmt::Matrix transform = m_transform;
    m_transform.Mult(*rot, transform);
    m_position.x += d->x;
    m_position.y += d->y;
    m_position.z += d->z;
    UpdateCentre();
    UpdateInertia();
    fn_801A3134(&m_orientation, &m_transform);
}

// 0x8013551C
void PhRgdBody::SetTransform(const rmt::Vector* pos, const rmt::Matrix* m) {
    m_position.x = pos->x;
    m_position.y = pos->y;
    m_position.z = pos->z;
    m_transform = *m;
    UpdateCentre();
    vf98();
    UpdateInertia();
    fn_801A3134(&m_orientation, &m_transform);
}

// 0x80135674
void PhRgdBody::fn_80135674() {
    vf64();
    UpdateInertia();
}

// 0x801356B4
void PhRgdBody::UpdateInertia() {
    m_worldInertia = m_inertia;
    fn_8013BFE0(&m_worldInertia, &m_transform);
    fn_8013C3F0(&m_invWorldInertia, &m_worldInertia);
}

// 0x80135724
bool PhRgdBody::fn_8012C028(const rmt::Vector* point, const rmt::Vector* impulse, PhSymMat* mat,
                            PhBasicObj* other) {
    m_angImpulse.x = point->x - m_centre.x;
    m_angImpulse.y = point->y - m_centre.y;
    m_angImpulse.z = point->z - m_centre.z;
    m_angImpulse.CrossProduct(*impulse);
    PhParticle::fn_8012C028(point, impulse, mat, other);
    return true;
}

// 0x801357B4
void PhRgdBody::fn_8012C104() {
    if (!m_unk4C) {
        if (!(GetType() & 2)) {
            m_angMomentum.x += m_angImpulse.x;
            m_angMomentum.y += m_angImpulse.y;
            m_angMomentum.z += m_angImpulse.z;
            m_velocity.x += m_impulse.x;
            m_velocity.y += m_impulse.y;
            m_velocity.z += m_impulse.z;
            fn_8013C35C(&m_invWorldInertia, &m_angMomentum, &m_angVelocity);
            ClampAngularVelocity(m_angVelocity);
        }
    }
    m_unk4C = true;
}

// 0x801358DC
bool PhRgdBody::vfA4(rmt::Vector* impulse, rmt::Vector* angular) {
    if (m_unk4C) {
        return false;
    }
    impulse->x = m_impulse.x;
    impulse->y = m_impulse.y;
    impulse->z = m_impulse.z;
    fn_8013C35C(&m_invWorldInertia, &m_angImpulse, angular);
    return true;
}

// 0x80135938
// NONMATCHING: same ops, different scheduling/register allocation of the angular terms
float PhRgdBody::vf50() {
    float linear = m_mass * m_velocity.MagnitudeSqr();
    PhSymMat* I = &m_worldInertia;
    rmt::Vector* w = &m_angVelocity;
    return linear + (I->m_xx * (w->x * w->x) + I->m_yy * (w->y * w->y) + I->m_zz * (w->z * w->z));
}

// 0x801359A0
void PhRgdBody::fn_8012C8EC(const rmt::Vector* point, rmt::Vector* out) {
    rmt::Vector r;
    r.x = point->x - m_centre.x;
    r.y = point->y - m_centre.y;
    r.z = point->z - m_centre.z;
    out->CrossProduct(m_angVelocity, r);
    out->x += m_velocity.x;
    out->y += m_velocity.y;
    out->z += m_velocity.z;
}

// 0x80135A44
void PhRgdBody::fn_80135A44(const rmt::Vector* point, PhSymMat* out) {
    rmt::Vector r;
    r.x = point->x - m_centre.x;
    r.y = point->y - m_centre.y;
    r.z = point->z - m_centre.z;
    *out = m_invWorldInertia;
    fn_8013C1E8(out, &r);
}

// 0x80135ACC
void PhRgdBody::fn_8012C004(const rmt::Vector* point, PhSymMat* out, PhBasicObj* other) {
    if (m_flags & 8) {
        fn_80135A44(point, out);
        out->m_xx += m_invMass;
        out->m_yy += m_invMass;
        out->m_zz += m_invMass;
    } else {
        fn_8013C63C(out);
    }
}

// 0x80135BB4
void PhRgdBody::SetAngularVelocity(float x, float y, float z) {
    m_angVelocity.x = x;
    m_angVelocity.y = y;
    m_angVelocity.z = z;
    fn_8013C35C(&m_worldInertia, &m_angVelocity, &m_angMomentum);
}

// 0x80135BF0
void PhRgdBody::AddForceAt(const rmt::Vector* f, const rmt::Vector* p) {
    fn_801224B4(f->x);
    fn_801224B4(p->x);
    m_force.x += f->x;
    m_force.y += f->y;
    m_force.z += f->z;
    rmt::Vector r;
    r.x = p->x - m_centre.x;
    r.y = p->y - m_centre.y;
    r.z = p->z - m_centre.z;
    r.CrossProduct(*f);
    m_torque.x += r.x;
    m_torque.y += r.y;
    m_torque.z += r.z;
}

// 0x80135CDC
void PhRgdBody::AddTorque(const rmt::Vector* t) {
    fn_801224B4(t->x);
    m_torque.x += t->x;
    m_torque.y += t->y;
    m_torque.z += t->z;
}

// 0x80135D48
// NONMATCHING: 0.5f constant register swap and the rotated-offset temporary at 0x24 instead of 0x18
void PhRgdBody::Integrate(float dt) {
    float damp = Max(0.0f, 1.0f - dt * s_damping);
    m_angMomentum.x *= damp;
    m_angMomentum.y *= damp;
    m_angMomentum.z *= damp;
    rmt::Vector move = m_velocity;
    float s = dt * m_invMass;
    m_velocity.x += m_force.x * s;
    m_velocity.y += m_force.y * s;
    m_velocity.z += m_force.z * s;
    move.x += m_velocity.x;
    move.y += m_velocity.y;
    move.z += m_velocity.z;
    float half = 0.5f * dt;
    move.x *= half;
    move.y *= half;
    move.z *= half;
    m_angMomentum.x += m_torque.x * dt;
    m_angMomentum.y += m_torque.y * dt;
    m_angMomentum.z += m_torque.z * dt;
    fn_8013C35C(&m_invWorldInertia, &m_angMomentum, &m_angVelocity);
    ClampAngularVelocity(m_angVelocity);
    rmt::Vector rot = m_angVelocity;
    rot.x += m_angVelocity.x;
    rot.y += m_angVelocity.y;
    rot.z += m_angVelocity.z;
    rot.x *= half;
    rot.y *= half;
    rot.z *= half;
    rmt::Quaternion q;
    if (fn_80122340(&rot, &q)) {
        fn_801A2E24(&q, &m_orientation);
        m_orientation = q;
        fn_801A2EE0(&m_orientation);
        fn_801A3084(&m_orientation, &m_transform);
    }
    UpdateInertia();
    if (0.0f == m_torque.x && 0.0f == m_torque.y && 0.0f == m_torque.z) {
        fn_8013C35C(&m_invWorldInertia, &m_angMomentum, &m_angVelocity);
    } else {
        fn_8013C35C(&m_worldInertia, &m_angVelocity, &m_angMomentum);
    }
    ClampAngularVelocity(m_angVelocity);
    if (m_hasOffset) {
        float ox = m_centre.x - m_position.x;
        float oy = m_centre.y - m_position.y;
        float oz = m_centre.z - m_position.z;
        rmt::Vector r;
        m_transform.Rotate(m_centreOffset, &r);
        float dx = r.x - ox;
        float dy = r.y - oy;
        float dz = r.z - oz;
        m_position.x -= dx;
        m_position.y -= dy;
        m_position.z -= dz;
        m_centre.x = m_position.x + r.x;
        m_centre.y = m_position.y + r.y;
        m_centre.z = m_position.z + r.z;
    }
    Translate(&move);
}

// 0x801361AC
void PhRgdBody::SetMode(int mode) {
    if (mode == 2) {
        rmt::Vector extents;
        if (m_collEl) {
            ScaleVec(extents, m_collEl->m_extents, 0.2f);
        } else {
            extents.x = extents.y = extents.z = 0.1f;
        }
        fn_8013EA64(&m_centre, &extents, tColour(0xFFFF0000));
    }
    PhBasicObj::SetMode(mode);
}

// 0x80136254
void PhRgdBody::RestoreState(PhRgdBodyState* state) {
    PhParticle::RestoreState(state);
    m_angVelocity.x = state->m_angVelocity.x;
    m_angVelocity.y = state->m_angVelocity.y;
    m_angVelocity.z = state->m_angVelocity.z;
    fn_8013C35C(&m_worldInertia, &m_angVelocity, &m_angMomentum);
}

// 0x801362B4
void PhRgdBody::SaveState(PhRgdBodyState* state) {
    PhParticle::SaveState(state);
    state->m_angVelocity.x = m_angVelocity.x;
    state->m_angVelocity.y = m_angVelocity.y;
    state->m_angVelocity.z = m_angVelocity.z;
}

// 0x80136304
PhRgdBodyState* PhRgdBody::CreateState() {
    PhRgdBodyState* state = new PhRgdBodyState(m_type);
    SaveState(state);
    return state;
}

// (merged from game/PhRgdBodyState.cpp)
// @rename 0x80136398 __dt__14PhRgdBodyStateFv
