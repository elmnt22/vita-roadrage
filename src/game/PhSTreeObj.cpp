// UNIT-NOTE: this provisional unit (.text 0x80139708-0x8013E678) holds FOUR TUs:
//   1. PhSTreeObj.cpp  .text 0x80139708-0x8013BE24, .data 0x8024D010-0x8024D3A8,
//      .sdata 0x802A5348-0x802A5418 (statics + RTTI), .sdata2 0x802AB768-0x802AB798,
//      .sbss 0x802A98C0-0x802A98C8 (PhSTreeObj, PhSTreeState, PhBasicObjList, weak PhSpeed)
//   2. PhSymMat.cpp    .text 0x8013BE24-0x8013C65C, .data 0x8024D3A8-0x8024D3C0,
//      .sdata2 0x802AB798-0x802AB7A8
//   3. PhWorld.cpp     .text 0x8013C65C-0x8013DBD4, .data 0x8024D3C0-0x8024D508,
//      .sdata 0x802A5418-0x802A5470, .sdata2 0x802AB7A8-0x802AB7E0, .sbss 0x802A98C8-0x802A98D8
//   4. a game-side collision debug-draw TU (draws PhCollEl trees; its __sinit 0x8013E63C builds
//      the usual game header statics) .text 0x8013DBD4-0x8013E678, .data 0x8024D508-0x8024D524
//      (the switch jump table), .sdata2 0x802AB7E0-0x802AB7F0, .sbss 0x802A98D8-0x802A98E8,
//      .bss 0x8029B3B0-0x8029B3D8.
// They are kept in one file here; inlining across the boundaries is blocked with
// #pragma auto_inline off around the functions the later TUs call.
// Built -O4,p, no fused multiply-add, with GC/1.2.5n (physics library, see PhPairEl.cpp).
#define RMT_VECTOR_ASSIGN // float-wise Vector copies (see radmath/vector.hpp)
#include "radmath/vector.hpp"
#include "radmath/matrix.hpp"
#include "game/PhSTreeObj.h"

extern "C" float sqrtf(float x);
extern "C" void fn_801A2BE0(rmt::Matrix* m); // radmath: orthonormalise the rotation

// ---------------------------------------------------------------------------------------------
// TU 1: PhSTreeObj.cpp
// ---------------------------------------------------------------------------------------------

bool PhSTreeObj::s_unk5348 = true;
float PhSTreeObj::s_maxScale = 15.0f;
float PhSTreeObj::s_dampScale = 0.5f;
float PhSTreeObj::s_minSpeed;

// 0x80139708
// NONMATCHING: register allocation in the PhTime/PhSpeed member construction
PhSTreeObj::PhSTreeObj(PhSubSTreeObj* nodes, int count, float mass, float scale)
    : PhRgdBody(mass, scale), m_env(0), m_pose(0), m_nodes(0), m_count(count), m_dt(0.0f),
      m_updated(false), m_sleepTime(1.0e9f), m_sleepDelay(0.0f), m_time(0.0f), m_grabbed(0),
      m_common(0), m_hasCommon(false), m_pairs(0), m_first(0) {
    m_type = 0x150;
    PhTime time(0.1f);
    m_sleepDelay = time.m_value;
    fn_8013F80C(&time, 0.333f);
    m_damp1B0 = 1.0f / time.m_value;
    fn_8013F80C(&time, 0.05f);
    m_damp1B4 = 1.0f / time.m_value;
    fn_8013F80C(&time, 0.25f);
    m_damp1B8 = 1.0f / time.m_value;
    PhSpeed speed(5000.0f);
    m_maxSpeedSqr = speed.m_value * speed.m_value;
    fn_8013F67C(&speed, 5.0f);
    s_minSpeed = speed.m_value;
    SetNodes(nodes);
    ClearImpulse();
}

// @rename 0x801398A0 __dt__7PhSpeedFv
// @rename 0x80139914 __dt__8iPhSpeedFv

// 0x80139978
// NONMATCHING: register allocation and stack frame size
PhSTreeObj::~PhSTreeObj() {
    for (int i = 1; i < m_count; i++) {
        fn_801366EC(&m_nodes[i], 0);
    }
    delete[] m_nodes;
    m_collEl = 0;
    if (m_env != 0) {
        m_env->Release();
    }
    if (m_pairs != 0) {
        for (int i = 0; i < m_pairs->m_count; i++) {
            PhPairEl* pair = (PhPairEl*)m_pairs->m_data[i];
            if (pair != 0) {
                delete pair;
            }
        }
        delete m_pairs;
    }
    if (m_pose != 0) {
        fn_8015A4C0(m_pose);
    }
}

// 0x80139AC4
// NONMATCHING: register allocation
void PhSTreeObj::SetNodes(PhSubSTreeObj* nodes) {
    m_nodes = nodes;
    if (m_nodes != 0) {
        m_nodes->m_tree = this;
        m_nodes->SetParam(m_param);
        fn_801368AC(m_nodes);
        for (int i = 1; i < m_count; i++) {
            m_nodes[i].m_tree = this;
            fn_801366EC(&m_nodes[i], &m_nodes[m_nodes[i].m_parentIndex]);
            m_nodes[i].SetParam(m_param);
            fn_801368AC(&m_nodes[i]);
        }
        int i;
        for (i = 0; m_nodes[i].m_collEl == 0 ||
                    (m_nodes[i].m_collEl->m_children != 0 &&
                     m_nodes[i].m_collEl->m_children->m_count == 1);
             i++) {
        }
        m_collEl = m_nodes[i].m_collEl;
        for (i = 0; i < m_count; i++) {
            m_nodes[i].m_hasColl = false;
        }
        for (i = 0; i < m_count; i++) {
            PhSubSTreeObj* node = &m_nodes[i];
            if (node->m_collEl != 0 && node->m_parent != 0) {
                for (PhSubSTreeObj* p = node->m_parent; p != 0 && !p->m_hasColl; p = p->m_parent) {
                    p->m_hasColl = true;
                }
                m_nodes[i].m_hasColl = true;
            }
        }
    }
}

// 0x80139CA0
void PhSTreeObj::SetCollEl(PhCollEl* el) {
    m_collEl = el;
    m_unk40 = false;
}

static inline PhCollEl* MapCollEl(PhSubSTreeObj* from, PhSubSTreeObj* to, PhCollEl* el) {
    int group = el->m_group;
    if (from[group].m_collEl == el) {
        return to[group].m_collEl;
    }
    return to[group].m_collEl->fn_80128674();
}

// 0x80139CB0
// NONMATCHING: register allocation / scheduling in the node copy loop
PhBasicObj* PhSTreeObj::Clone() {
    PhSubSTreeObj* nodes = new PhSubSTreeObj[m_count];
    PhBasicObjList list;
    int i;
    for (i = 0; i < m_count; i++) {
        nodes[i].SetParam(m_param);
        nodes[i] = m_nodes[i];
        list.Add(&nodes[i]);
        nodes[i].m_tree = 0;
        nodes[i].m_parent = 0;
        nodes[i].m_children = 0;
        nodes[i].m_collEl = 0;
        if (m_nodes[i].m_dof != 0) {
            nodes[i].m_dof = m_nodes[i].m_dof->Clone();
        }
    }
    PhSTreeObj* clone = new PhSTreeObj(0, 0, 1.0f, 1.0f);
    clone->SetParam(m_param);
    clone->SetDynParam(m_dynParam);
    void* save50 = clone->m_unk50;
    int save4 = clone->m_refCount;
    *clone = *this;
    clone->m_unk50 = save50;
    clone->m_refCount = save4;
    if (m_env != 0) {
        clone->m_env->AddRef();
    }
    for (i = 0; m_nodes[i].m_collEl == 0; i++) {
    }
    nodes[i].m_collEl = m_nodes[i].m_collEl->Clone();
    nodes[i].m_collEl->fn_80129380(&list);
    clone->m_collEl = nodes[m_collEl->m_owner->GetGroup2()].m_collEl;
    clone->SetNodes(nodes);
    CopyTo(clone);
    if (m_pairs != 0) {
        clone->m_pairs = new PhPairElList(2);
        for (i = 0; i < m_pairs->m_count; i++) {
            PhPairEl* pair = (PhPairEl*)m_pairs->m_data[i];
            PhCollEl* a = MapCollEl(m_nodes, nodes, pair->m_a);
            PhCollEl* b = MapCollEl(m_nodes, nodes, pair->m_b);
            clone->m_pairs->Add(new PhPairEl(a, b));
        }
    }
    return clone;
}

// @rename 0x8013A25C __dt__14PhBasicObjListFv

// 0x8013A2C0
void PhSTreeObj::CopyTo(PhSTreeObj* to) {
    fn_80134F0C(to);
}

// 0x8013A2E0
void PhSTreeObj::SetParam(void* param) {
    fn_80133410(this, param);
    for (int i = 0; i < m_count; i++) {
        m_nodes[i].SetParam(param);
    }
}

// 0x8013A364
// NONMATCHING: register allocation
void PhSTreeObj::SetPairs(PhPairElList* pairs) {
    if (m_pairs != 0) {
        for (int i = 0; i < m_pairs->m_count; i++) {
            PhPairEl* pair = (PhPairEl*)m_pairs->m_data[i];
            if (pair != 0) {
                delete pair;
            }
        }
        delete m_pairs;
    }
    m_pairs = pairs;
}

// 0x8013A41C
// NONMATCHING: stack layout (the target keeps fewer Matrix temporaries) and f28/f30 accumulator swap
void PhSTreeObj::UpdateInertia() {
    if (!(m_sleepTime < m_sleepDelay)) {
        float zero = 0.0f;
        float x, y, z;
        m_sleepTime = zero;
        x = y = z = zero;
        for (int i = m_first; i < m_count; i++) {
            PhSubSTreeObj* node = &m_nodes[i];
            if (node->m_mass > zero) {
                node->m_matrix.Rotate(node->m_localCentre, &node->m_centre);
                rmt::Vector c = m_nodes[i].m_position + m_nodes[i].m_centre;
                c = c * m_nodes[i].m_mass;
                x += c.x;
                y += c.y;
                z += c.z;
            }
        }
        float inv = 1.0f / m_unkAC;
        x *= inv;
        y *= inv;
        z *= inv;
        rmt::Vector d;
        d.x = x - m_position.x;
        d.y = y - m_position.y;
        d.z = z - m_position.z;
        if (d.x * d.x + d.y * d.y + d.z * d.z > 1.0e-6f) {
            m_centre.x = x;
            m_centre.y = y;
            m_centre.z = z;
            rmt::Matrix m = m_transform;
            m.Transpose();
            m.Rotate(d, &m_centreOffset);
            m_hasOffset = true;
        }
        PhSymMat inertia;
        m_worldInertia.Zero();
        for (int i = 1; i < m_count; i++) {
            PhSubSTreeObj* node = &m_nodes[i];
            if (node->m_mass > zero) {
                rmt::Matrix m = node->m_matrix;
                m.Transpose();
                inertia = m_nodes[i].m_inertia;
                inertia.Rotate(m_transform);
                m_worldInertia.Add(inertia);
                rmt::Vector r;
                r.x = m_nodes[i].m_position.x + m_nodes[i].m_centre.x;
                r.y = m_nodes[i].m_position.y + m_nodes[i].m_centre.y;
                r.z = m_nodes[i].m_position.z + m_nodes[i].m_centre.z;
                r.x -= x;
                r.y -= y;
                r.z -= z;
                ParallelAxis(&inertia, &r, m_nodes[i].m_mass * m_dynParam->m_unkC);
                m_worldInertia.Add(inertia);
            }
        }
        m_inertia = m_worldInertia;
        rmt::Matrix m = m_transform;
        m.Transpose();
        m_inertia.Rotate(m);
        m_invWorldInertia.Invert(m_worldInertia);
    }
}

// 0x8013A8F4
void PhSTreeObj::Update(float dt) {
    fn_80134420(this, dt);
    Step(dt);
}

// 0x8013A938
// NONMATCHING: loop index/offset register swap
void PhSTreeObj::Step(float dt) {
    m_dt = dt;
    m_time += dt;
    if (m_dt > 0.0f && (GetType() & 8)) {
        m_sleepTime += m_dt;
        UpdatePose();
        Damp();
    } else {
        m_dt = 0.0f;
        for (int i = 0; i < m_count; i++) {
            fn_801365F0(&m_nodes[i]);
        }
        UpdatePose();
    }
}

// 0x8013AA0C
void PhSTreeObj::Translate(const rmt::Vector* d) {
    m_updated = false;
    PhRgdBody::Translate(d);
}

// 0x8013AA34
void PhSTreeObj::Translate2(const rmt::Vector* d, const rmt::Matrix* rot) {
    m_updated = false;
    PhRgdBody::Translate2(d, rot);
}

// 0x8013AA5C
void PhSTreeObj::SetTransform(const rmt::Vector* pos, const rmt::Matrix* m) {
    m_updated = false;
    PhRgdBody::SetTransform(pos, m);
}

// 0x8013AA84
// NONMATCHING: register allocation / scheduling
void PhSTreeObj::Scale(float scale) {
    float old = m_scale;
    if (old != scale) {
        float zero = 0.0f;
        if (!(scale <= zero)) {
            float k = scale / old;
            float k3 = (scale * (scale * scale)) / (old * (old * old));
            float k5 = k3 * (k * k);
            for (int i = m_first; i < m_count; i++) {
                float* mass = &m_nodes[i].m_mass;
                if (*mass > zero) {
                    *mass = k3 * *mass;
                    rmt::Vector* v = &m_nodes[i].m_localCentre;
                    v->x *= k;
                    v->y *= k;
                    v->z *= k;
                    v = &m_nodes[i].m_centre;
                    v->x *= k;
                    v->y *= k;
                    v->z *= k;
                    m_nodes[i].m_inertia.Scale(k5);
                    m_nodes[i].m_length *= k;
                    m_nodes[i].m_unkB0 *= k;
                    fn_801368AC(&m_nodes[i]);
                }
            }
            m_updated = false;
            PhRgdBody::Scale(scale);
            m_dt = 0.0f;
            for (int i = 0; i < m_count; i++) {
                fn_801365F0(&m_nodes[i]);
            }
        }
    }
}

// 0x8013AC58
void PhSTreeObj::fn_8012C104(bool flag) {
    if (!s_unk5348) {
        if (m_common == 0) {
            if (!m_unk4C && !(GetType() & 2)) {
                fn_80134588(this, flag);
                m_angMomentum.x += m_angImpulse.x;
                m_angMomentum.y += m_angImpulse.y;
                m_angMomentum.z += m_angImpulse.z;
                m_angVelocity.x += m_impulseAng.x;
                m_angVelocity.y += m_impulseAng.y;
                m_angVelocity.z += m_impulseAng.z;
                fn_80136A74(m_nodes, m_impulse, m_impulseAng);
            } else {
                fn_8013691C(m_nodes);
            }
        } else if (!m_hasCommon) {
            fn_8013691C(m_common);
            m_common = 0;
        }
    } else {
        if (m_common == 0) {
            if (!m_unk4C && !(GetType() & 2)) {
                fn_80134588(this, flag);
                m_angMomentum.x += m_angImpulse.x;
                m_angMomentum.y += m_angImpulse.y;
                m_angMomentum.z += m_angImpulse.z;
                m_angVelocity.x += m_impulseAng.x;
                m_angVelocity.y += m_impulseAng.y;
                m_angVelocity.z += m_impulseAng.z;
            }
            if (flag) {
                fn_80136CA4(m_nodes, m_impulse, m_impulseAng, true);
            } else {
                fn_8013691C(m_nodes);
            }
        } else if (!m_hasCommon) {
            fn_8013691C(m_common);
            m_common = 0;
        }
    }
    if (!m_unk4C) {
        ClearImpulse();
    }
}

// 0x8013AECC
// NONMATCHING: store scheduling
void PhSTreeObj::ClearImpulse() {
    m_unk4C = true;
    m_impulse.x = m_impulse.y = m_impulse.z = 0.0f;
    m_impulseAng.x = m_impulseAng.y = m_impulseAng.z = 0.0f;
    m_angImpulse.x = m_angImpulse.y = m_angImpulse.z = 0.0f;
}

// 0x8013AF00
bool PhSTreeObj::vfA4(rmt::Vector* impulse, rmt::Vector* angular) {
    if (m_unk4C) {
        return false;
    }
    impulse->x = m_impulse.x;
    impulse->y = m_impulse.y;
    impulse->z = m_impulse.z;
    angular->x = m_impulseAng.x;
    angular->y = m_impulseAng.y;
    angular->z = m_impulseAng.z;
    return true;
}

// 0x8013AF4C
// NONMATCHING: register allocation / scheduling
bool PhSTreeObj::fn_8012C028(const rmt::Vector* point, const rmt::Vector* impulse,
                             PhSymMat* mat, PhBasicObj* other) {
    rmt::Vector dir;
    mat->Transform(impulse, &dir);
    float len;
    if (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z > 1.0e-7f) {
        len = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        float inv = 1.0f / len;
        dir.x *= inv;
        dir.y *= inv;
        dir.z *= inv;
    } else {
        len = 0.0f;
        dir.z = len;
        dir.y = len;
        dir.x = len;
    }
    if (len > s_minSpeed) {
        float invMass = m_invMass;
        m_impulse.x = impulse->x * invMass;
        m_impulse.y = impulse->y * invMass;
        m_impulse.z = impulse->z * invMass;
        rmt::Vector r;
        r.x = point->x - m_centre.x;
        r.y = point->y - m_centre.y;
        r.z = point->z - m_centre.z;
        m_angImpulse.CrossProduct(r, *impulse);
        m_invWorldInertia.Transform(&m_angImpulse, &m_impulseAng);
        rmt::Vector w;
        w.CrossProduct(m_impulseAng, r);
        float v = ((w.x + m_impulse.x) * dir.x + (w.y + m_impulse.y) * dir.y +
                   (w.z + m_impulse.z) * dir.z) /
                  len;
        if (v > 1.0e-6f) {
            float s = 1.0f / v;
            if (s > s_maxScale) {
                s = s_maxScale;
            }
            m_impulse.x *= s;
            m_impulse.y *= s;
            m_impulse.z *= s;
            m_impulseAng.x *= s;
            m_impulseAng.y *= s;
            m_impulseAng.z *= s;
            m_angImpulse.x *= s;
            m_angImpulse.y *= s;
            m_angImpulse.z *= s;
            m_unk4C = false;
        } else {
            ClearImpulse();
        }
    } else {
        ClearImpulse();
    }
    return true;
}

#pragma auto_inline off
// 0x8013B1F8
void PhSTreeObj::SetEnv(AccessCounter* env) {
    if (env != m_env) {
        if (m_env != 0) {
            m_env->Release();
        }
        m_env = env;
        if (m_env != 0) {
            m_env->AddRef();
        }
    }
}
#pragma auto_inline reset

static inline float ClampLow(float x) {
    return 0.0f >= x ? 0.0f : x;
}

// 0x8013B260
// NONMATCHING: float register allocation and stack layout
void PhSTreeObj::Damp() {
    float a;
    float b;
    if (GetType() == 0x1C) {
        float dt = m_dt * s_dampScale;
        a = ClampLow(1.0f - m_damp1B0 * dt);
        b = ClampLow(1.0f - m_damp1B4 * dt);
        float c = ClampLow(1.0f - m_dt * m_damp1B8);
        m_angMomentum.x *= c;
        m_angMomentum.y *= c;
        m_angMomentum.z *= c;
        m_angVelocity.x *= c;
        m_angVelocity.y *= c;
        m_angVelocity.z *= c;
    } else {
        a = ClampLow(1.0f - m_dt * m_damp1B0);
        b = ClampLow(1.0f - m_dt * m_damp1B4);
    }
    for (int i = 1; i < m_count; i++) {
        fn_801368E4(&m_nodes[i], a, b);
    }
}

// 0x8013B41C
// NONMATCHING: register allocation
bool PhSTreeObj::Grab(PhSubSTreeObj* node, PhBasicObj* other) {
    if (m_grabbed == 0) {
        m_grabbed = node;
        m_time = 0.0f;
        m_hasCommon = false;
        if (!m_hasCommon && other != 0 && m_common == 0) {
            if (other->m_type == 0x208) {
                if (node->m_tree == ((PhSubSTreeObj*)other)->m_tree) {
                    FindCommon(node, (PhSubSTreeObj*)other);
                    m_hasCommon = true;
                }
            } else if (other->m_type == 0x70) {
                PhSubSTreeObj* link = ((PhLRgdBodyLink*)other)->m_link;
                if (link != 0 && node->m_tree == link->m_tree) {
                    FindCommon(node, link);
                    m_hasCommon = true;
                }
            }
        }
        return true;
    }
    if (m_grabbed == node) {
        return true;
    }
    return false;
}

// 0x8013B504
// NONMATCHING: register allocation
void PhSTreeObj::FindCommon(PhSubSTreeObj* a, PhSubSTreeObj* b) {
    int i = a->m_depth >= b->m_depth ? b->m_depth : a->m_depth;
    do {
        if (fn_80138A50(&m_nodes[i], a) && fn_80138A50(&m_nodes[i], b)) {
            m_common = &m_nodes[i];
        } else {
            i--;
        }
    } while (i > 0 && m_common == 0);
}

// 0x8013B5B0
void PhSTreeObj::Release(PhSubSTreeObj* node) {
    if (m_grabbed == node) {
        m_grabbed = 0;
    }
}

// 0x8013B5C8
// NONMATCHING: the target inlines Step here (CW would not); hand-expanded copy differs in register allocation
void PhSTreeObj::RestoreState(PhRgdBodyState* state) {
    PhSTreeState* s = (PhSTreeState*)state;
    PhRgdBody::RestoreState(s);
    m_dt = s->m_dt;
    m_time = 0.0f;
    m_updated = false;
    m_sleepTime = m_sleepDelay;
    for (int i = 0; i < m_count; i++) {
        m_nodes[i].RestoreState(s->m_states[i]);
    }
    m_centre.x = m_position.x;
    m_centre.y = m_position.y;
    m_centre.z = m_position.z;
    // Step(0.0f), written out
    float dt = 0.0f;
    m_dt = dt;
    m_time += dt;
    if (m_dt > 0.0f && (GetType() & 8)) {
        m_sleepTime += m_dt;
        UpdatePose();
        Damp();
    } else {
        m_dt = 0.0f;
        for (int i = 0; i < m_count; i++) {
            fn_801365F0(&m_nodes[i]);
        }
        UpdatePose();
    }
    for (int i = 0; i < m_count; i++) {
        m_nodes[i].m_matrix.Rotate(m_nodes[i].m_localCentre, &m_nodes[i].m_centre);
    }
    UpdateInertia();
}

// 0x8013B754
// NONMATCHING: register allocation
void PhSTreeObj::SaveState(PhRgdBodyState* state) {
    PhSTreeState* s = (PhSTreeState*)state;
    PhRgdBody::SaveState(s);
    s->m_dt = m_dt;
    s->m_count = m_count;
    s->m_states = new PhRgdBodyState*[m_count];
    for (int i = 0; i < m_count; i++) {
        s->m_states[i] = m_nodes[i].CreateState();
    }
}

// 0x8013B7EC
// NONMATCHING: register allocation / branch layout
void PhSTreeObj::SetMode(int mode) {
    float zero = 0.0f;
    for (int i = m_first; i < m_count; i++) {
        PhSubSTreeObj* node = &m_nodes[i];
        if (node->m_mass > zero) {
            node->SetMode(mode);
        }
    }
    if (mode == 3 && m_pairs != 0) {
        for (int i = 0; i < m_pairs->m_count; i++) {
            unsigned int colour = 0xFFFF0000;
            PhPairEl* pair = (PhPairEl*)m_pairs->m_data[i];
            fn_8013E848(&pair->m_a->m_pos, &pair->m_b->m_pos, &colour, &colour);
        }
    }
    PhRgdBody::SetMode(mode);
}

// 0x8013B8E8
PhRgdBodyState* PhSTreeObj::CreateState() {
    PhSTreeState* state = new PhSTreeState(m_type);
    SaveState(state);
    return state;
}

// 0x8013B950
PhSTreeState::PhSTreeState(short type) : PhRgdBodyState(type) {
    m_states = 0;
    m_count = 0;
}

// 0x8013B9A0
// NONMATCHING: register allocation in the state array delete loop
PhSTreeState::~PhSTreeState() {
    if (m_states != 0) {
        for (int i = 0; i < m_count; i++) {
            if (m_states[i] != 0) {
                delete m_states[i];
            }
        }
        delete m_states;
    }
}

// 0x8013BAA0
// NONMATCHING: float register allocation
void ParallelAxis(PhSymMat* m, const rmt::Vector* r, float mass) {
    m->m_xx = r->y * r->y + r->z * r->z;
    m->m_xy = -r->x * r->y;
    m->m_xz = -r->x * r->z;
    m->m_yy = r->x * r->x + r->z * r->z;
    m->m_yz = -r->y * r->z;
    m->m_zz = r->x * r->x + r->y * r->y;
    m->Scale(mass);
}

// 0x8013BB44
void PhSTreeObj::vf2C(short v) {
    m_time = 0.0f;
    m_flags = v;
}

// 0x8013BB54
// NONMATCHING: register allocation and stack layout
void PhSTreeObj::UpdatePose() {
    if (!m_updated) {
        float inv = 1.0f / m_scale;
        rmt::Vector p;
        p.x = m_position.x * inv;
        p.y = m_position.y * inv;
        p.z = m_position.z * inv;
        fn_801A2BE0(&m_transform);
        m_transform.IdentityProjection();
        rmt::Matrix m = m_transform;
        m.FillTranslate(p);
        m_pose->m_joints[0].m_world.Mult(m_pose->m_joints[0].m_local, m);
        if (m_first == 0) {
            m_nodes[0].m_position.x = m_position.x;
            m_nodes[0].m_position.y = m_position.y;
            m_nodes[0].m_position.z = m_position.z;
            m_nodes[0].m_matrix = m_transform;
        }
        bool moving = false;
        if (m_dt > 0.0f && (GetType() & 8)) {
            moving = true;
        }
        for (int i = 1; i < m_count; i++) {
            tPoseJoint* joint = &m_pose->m_joints[i];
            joint->m_world.Mult(joint->m_local, joint->m_parent->m_world);
            fn_80138AC4(&m_nodes[i], &joint->m_world, m_scale, moving);
        }
        m_unk40 = false;
        m_updated = true;
        if (moving) {
            UpdateInertia();
        }
        for (int i = 1; i < m_count; i++) {
            ((PhBasicObjSlots*)&m_nodes[i])->SetMatrix(&m_pose->m_joints[i].m_world);
        }
        m_pose->m_dirty = true;
    }
}

// ---------------------------------------------------------------------------------------------
// TU 2: PhSymMat.cpp
// ---------------------------------------------------------------------------------------------

// 0x8013BE24
PhSymMat::PhSymMat() {}

// 0x8013BE34
PhSymMat::~PhSymMat() {}

#pragma auto_inline off
// 0x8013BE80
void PhSymMat::Add(const PhSymMat& m) {
    m_xx += m.m_xx;
    m_xy += m.m_xy;
    m_xz += m.m_xz;
    m_yy += m.m_yy;
    m_yz += m.m_yz;
    m_zz += m.m_zz;
}

// 0x8013BEE4
void PhSymMat::Add(const PhSymMat& a, const PhSymMat& b) {
    m_xx = a.m_xx + b.m_xx;
    m_xy = a.m_xy + b.m_xy;
    m_xz = a.m_xz + b.m_xz;
    m_yy = a.m_yy + b.m_yy;
    m_yz = a.m_yz + b.m_yz;
    m_zz = a.m_zz + b.m_zz;
}

// 0x8013BF48
void PhSymMat::Scale(float s) {
    m_xx *= s;
    m_xy *= s;
    m_xz *= s;
    m_yy *= s;
    m_yz *= s;
    m_zz *= s;
}

// 0x8013BF94
void PhSymMat::Scale(const PhSymMat& m, float s) {
    m_xx = m.m_xx * s;
    m_xy = m.m_xy * s;
    m_xz = m.m_xz * s;
    m_yy = m.m_yy * s;
    m_yz = m.m_yz * s;
    m_zz = m.m_zz * s;
}

// 0x8013BFE0
// NONMATCHING: float register allocation
void PhSymMat::Rotate(const rmt::Matrix& r) {
    PhSymMat t;
    float cx = r.m[0][0];
    float cy = r.m[1][0];
    float cz = r.m[2][0];
    float a0 = m_xx * cx + m_xy * cy + m_xz * cz;
    float a1 = m_xy * cx + m_yy * cy + m_yz * cz;
    float a2 = m_xz * cx + m_yz * cy + m_zz * cz;
    t.m_xx = a0 * cx + a1 * cy + a2 * cz;
    t.m_xz = a0 * r.m[0][2] + a1 * r.m[1][2] + a2 * r.m[2][2];
    cx = r.m[0][1];
    cy = r.m[1][1];
    cz = r.m[2][1];
    t.m_xy = a0 * cx + a1 * cy + a2 * cz;
    a0 = m_xx * cx + m_xy * cy + m_xz * cz;
    a1 = m_xy * cx + m_yy * cy + m_yz * cz;
    a2 = m_xz * cx + m_yz * cy + m_zz * cz;
    t.m_yy = a0 * cx + a1 * cy + a2 * cz;
    cx = r.m[0][2];
    cy = r.m[1][2];
    cz = r.m[2][2];
    t.m_yz = a0 * cx + a1 * cy + a2 * cz;
    a0 = m_xx * cx + m_xy * cy + m_xz * cz;
    a1 = m_xy * cx + m_yy * cy + m_yz * cz;
    a2 = m_xz * cx + m_yz * cy + m_zz * cz;
    t.m_zz = a0 * cx + a1 * cy + a2 * cz;
    *this = t;
}

// 0x8013C1E8
// NONMATCHING: float register allocation
void PhSymMat::CrossMult(const rmt::Vector& v) {
    PhSymMat t;
    float a = -m_yy * v.z + m_yz * v.y;
    float b = -m_yz * v.z + m_zz * v.y;
    float c = -m_xy * v.z + m_xz * v.y;
    t.m_xx = -a * v.z + b * v.y;
    t.m_xz = -c * v.y + a * v.x;
    t.m_xy = c * v.z - b * v.x;
    a = m_xx * v.z - m_xz * v.x;
    t.m_yy = a * v.z - (m_xz * v.z - m_zz * v.x) * v.x;
    t.m_yz = -a * v.y;
    a = -m_xx * v.y + m_xy * v.x;
    t.m_zz = -a * v.y + (-m_xy * v.y + m_yy * v.x) * v.x;
    *this = t;
}

// 0x8013C35C
void PhSymMat::Transform(const rmt::Vector* in, rmt::Vector* out) const {
    out->x = m_xx * in->x + m_xy * in->y + m_xz * in->z;
    out->y = m_xy * in->x + m_yy * in->y + m_yz * in->z;
    out->z = m_xz * in->x + m_yz * in->y + m_zz * in->z;
}

// 0x8013C3F0
// NONMATCHING: float register allocation
void PhSymMat::Invert(const PhSymMat& m) {
    float s = 1.0f / m.m_xx;
    PhSymMat t;
    t.m_xx = m.m_xx * s;
    t.m_xy = m.m_xy * s;
    t.m_xz = m.m_xz * s;
    t.m_yy = m.m_yy * s;
    t.m_yz = m.m_yz * s;
    t.m_zz = m.m_zz * s;
    float p = t.m_zz * (t.m_xx * t.m_yy);
    if (0.0f == p) {
        Zero();
        return;
    }
    *this = t;
    float det = p + m_xz * (2.0f * m_xy * m_yz) - m_yy * (m_xz * m_xz) - m_zz * (m_xy * m_xy) -
                m_xx * (m_yz * m_yz);
    float inv = s / det;
    t.m_xx = inv * (m_yy * m_zz - m_yz * m_yz);
    t.m_xy = inv * -(m_xy * m_zz - m_yz * m_xz);
    t.m_xz = inv * (m_xy * m_yz - m_yy * m_xz);
    t.m_yy = inv * (m_xx * m_zz - m_xz * m_xz);
    t.m_yz = inv * -(m_xx * m_yz - m_xy * m_xz);
    t.m_zz = inv * (m_xx * m_yy - m_xy * m_xy);
    *this = t;
}

// 0x8013C618
void PhSymMat::Identity() {
    m_xx = m_yy = m_zz = 1.0f;
    m_xy = m_xz = m_yz = 0.0f;
}

// 0x8013C63C
void PhSymMat::Zero() {
    m_xy = m_xz = m_yz = m_xx = m_yy = m_zz = 0.0f;
}
#pragma auto_inline reset

// TU 3 and 4 headers. game/PhCollDetect.h carries an AccessCounter stand-in and game/PhCollData.h
// a PhCollisionList one written against an older VoidPList; both are suppressed here.
#define GAME_ACCESSCOUNTER_TODO
#define GAME_PHCOLLISIONLIST_TODO
// TODO(header): PhCollisionList (vtable 0x8024BAB8): a VoidPList of PhContact*
class PhCollisionList : public VoidPList {
public:
    PhCollisionList(int capacity) : VoidPList(capacity) {}
    virtual ~PhCollisionList() {}
};
// end TODO(header)
#include "game/PhCollData.h"
#include "game/PhCollDetect.h"
#include "game/PhWorld.h"
#include "game/PhCyl.h"
#include "game/PhSphere.h"
#include "game/PhOBBox.h"
#include "game/PhWall.h"

// ---------------------------------------------------------------------------------------------
// TU 3: PhWorld.cpp
// ---------------------------------------------------------------------------------------------

PhCollDetect* PhWorld::s_detect;
PhCollSolver* PhWorld::s_solver;
bool PhWorld::s_carry;
float PhWorld::s_dtScale = 0.4f;

// TODO(header): a typed PhPairElList accessor returning a reference (game/PhPairEl.h)
static inline PhPairEl*& PairAt(PhPairElList& list, int i) {
    return (PhPairEl*&)list.Get(i);
}
// end TODO(header)

// MSL math.h's inline sqrtf
inline float PhSqrt(float x) {
    static const double _half = .5;
    static const double _three = 3.0;
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

// 0x8013C65C
void PhWorld::SetSolver(PhCollSolver* solver) {
    if (s_solver != 0) {
        s_solver->Release();
    }
    s_solver = solver;
    if (solver != 0) {
        solver->AddRef();
    }
}

// 0x8013C6B0
PhCollDetect* PhWorld::GetDetect() {
    return s_detect;
}

// 0x8013C6B8
void PhWorld::ClearStatics() {
    s_detect = 0;
    s_solver = 0;
}

// 0x8013C6C8
// NONMATCHING: stack frame 8 bytes smaller (an inline layer is missing)
PhWorld::PhWorld()
    : m_pairs(2), m_env(0), m_unk48(0), m_unk4C(false), m_active(false), m_maxDt(0.0f), m_stepDt(0.0f),
      m_dt(0.0f), m_steps(1), m_time(0.0f), m_carry(0.0f), m_fixedDt(false), m_unk6C(0),
      m_unk70(0), m_hasTrees(false) {
    SetEnv(0);
    m_collData = new PhCollData;
    if (s_detect == 0) {
        s_detect = new PhCollDetect;
    }
    s_detect->AddRef();
    if (s_solver == 0) {
        SetSolver(new PhCollSolver);
    }
}

// @rename 0x8013C864 __dt__14PhSTreeObjListFv

#pragma auto_inline off

// 0x8013C8C8
PhWorld::~PhWorld() {
    Clear();
    PhPairEl::ClearPool();
    m_env->Release();
    s_detect->Release();
    delete m_collData;
}

// 0x8013C9C0
void PhWorld::Clear() {
    RemoveAll();
    ReleasePairs();
    m_collData->fn_801282C4();
    m_collData->fn_8012827C();
}

// 0x8013CA04
void PhWorld::RemoveAll() {
    for (int i = 0; i < m_objects.GetNum(); i++) {
        (m_objects[i])->m_unk44 = 0;
        fn_8015A4C0(m_objects[i]);
    }
    m_objects.Clear();
    m_active = false;
}

// 0x8013CA94
void PhWorld::ReleasePairs() {
    for (int i = 0; i < m_pairs.GetCount(); i++) {
        PhPairEl::Release(PairAt(m_pairs, i));
    }
    m_pairs.Clear();
}

// 0x8013CB04
// NONMATCHING: stack frame 8 bytes smaller (an inline layer is missing)
void PhWorld::Remove(PhBasicObj* obj) {
    if (m_objects.Contains(obj)) {
        RemovePairs(obj);
        if (m_hasTrees && obj->m_type == 0x150) {
            RemoveTree((PhSTreeObj*)obj);
        }
        m_objects.Remove(obj);
        if (m_active && (obj->GetType() & 8)) {
            UpdateActive();
        }
        fn_8015A4C0(obj);
    }
}

// 0x8013CBBC
bool PhWorld::Add(PhBasicObj* obj, bool pairs) {
    bool added = !m_objects.Contains(obj);
    if (added) {
        obj->AddRef();
        obj->m_unk44 = (int)this;
        if (pairs) {
            AddPairs(obj);
        }
        m_objects.Add(obj);
        if (m_hasTrees && obj->m_type == 0x150) {
            AddTree((PhSTreeObj*)obj);
        }
        if (obj->GetType() & 0xC) {
            m_active = true;
        }
        UpdateMaxDt();
        if (obj->m_type == 0x150) {
            ((PhSTreeObj*)obj)->SetEnv(m_env);
        }
    }
    return added;
}

// 0x8013CCC0
void PhWorld::UpdateActive() {
    m_active = false;
    for (int i = 0; i < m_objects.GetNum(); i++) {
        if ((m_objects[i])->GetType() & 8) {
            m_active = true;
            break;
        }
    }
}

static inline bool PairHas(PhPairEl* pair, PhCollEl* el) {
    return pair->m_a == el || pair->m_b == el;
}

inline bool PhWorldHasPair(PhPairElList& pairs, PhCollEl* a, PhCollEl* b) {
    for (int i = pairs.GetCount() - 1; i >= 0; i--) {
        if (PairHas(PairAt(pairs, i), a) && PairHas(PairAt(pairs, i), b)) {
            return true;
        }
    }
    return false;
}

// 0x8013CD4C
// NONMATCHING: stack frame size
void PhWorld::EnablePair(PhBasicObj* a, PhBasicObj* b) {
    if (!PhWorldHasPair(m_pairs, a->m_collEl, b->m_collEl)) {
        m_pairs.Add(PhPairEl::Create(a->m_collEl, b->m_collEl));
    }
}

// 0x8013CE24
void PhWorld::DisablePair(PhBasicObj* a, PhBasicObj* b) {
    PhCollEl* elB = b->m_collEl;
    DisablePair(a->m_collEl, elB);
}

// 0x8013CE4C
void PhWorld::DisablePair(PhCollEl* a, PhCollEl* b) {
    for (int i = m_pairs.GetCount() - 1; i >= 0; i--) {
        if (PairHas(PairAt(m_pairs, i), a) && PairHas(PairAt(m_pairs, i), b)) {
            PhPairEl::Release(PairAt(m_pairs, i));
            m_pairs.RemoveAt(i);
        }
    }
}

// 0x8013CF0C
void PhWorld::RemovePairs(PhBasicObj* obj) {
    RemovePairs(obj->m_collEl);
}

// 0x8013CF30
void PhWorld::RemovePairs(PhCollEl* el) {
    int removed = 0;
    for (int i = m_pairs.GetCount() - 1; i >= 0; i--) {
        if (PairHas(PairAt(m_pairs, i), el)) {
            PhPairEl::Release(PairAt(m_pairs, i));
            m_pairs.Set(i, 0);
            removed++;
        }
    }
    if (removed > 0) {
        m_pairs.Compact();
    }
}

// 0x8013CFE4
// NONMATCHING: stack frame size and el register copy order
void PhWorld::AddPairs(PhBasicObj* obj) {
    PhCollEl* el = obj->m_collEl;
    RemovePairs(el);
    for (int i = 0; i < m_objects.GetNum(); i++) {
        PhBasicObj* other = m_objects[i];
        if (obj != other) {
            if (m_unk4C || (obj->m_type & 0x10) || (other->m_type & 0x10)) {
                m_pairs.Add(PhPairEl::Create(other->m_collEl, el));
            }
        }
    }
}

// 0x8013D088
// NONMATCHING: stack frame size
void PhWorld::SetEnv(iPhEnv* env) {
    if (m_env != 0) {
        m_env->Release();
    }
    if (env == 0) {
        env = new iPhEnv;
    }
    m_env = env;
    m_env->AddRef();
    for (int i = 0; i < m_objects.GetNum(); i++) {
        if (m_objects[i]->m_type == 0x150) {
            ((PhSTreeObj*)m_objects[i])->SetEnv(m_env);
        }
    }
}

// 0x8013D148
iPhEnv* PhWorld::GetEnv() {
    return m_env;
}

// 0x8013D150
// NONMATCHING: stack frame 0x30 smaller (inline layers missing)
void PhWorld::Collide() {
    VoidPListLock lockObjects((PhCollisionList*)&m_objects);
    VoidPListLock lockPairs((PhCollisionList*)&m_pairs);
    int i;
    for (i = 0; i < m_objects.GetNum(); i++) {
        fn_80133238(m_objects[i]);
    }
    s_detect->m_data = m_collData;
    s_detect->m_unk4 = (int)&m_pairs;
    m_collData->fn_801282C4();
    if (m_unk70 > 0 && m_collData->m_list18.m_count > 0) {
        s_detect->fn_80123068();
        m_unk70--;
    } else {
        s_detect->fn_80122F90();
        if (m_unk6C != 0) {
            m_unk70 = m_unk6C;
            m_collData->fn_8012827C();
            m_collData->fn_80128240();
        }
    }
    for (i = 0; i < m_trees.GetNum(); i++) {
        s_detect->m_unk4 = (int)m_trees[i]->m_pairs;
        s_detect->fn_80122F90();
    }
}

// 0x8013D2A0
void PhWorld::Solve() {
    s_solver->Solve(m_env, &m_collData->m_list4);
}

// 0x8013D2E0
// NONMATCHING: stack frame size
void PhWorld::ApplyGravity(PhParticle* obj) {
    if (obj->GetType() & 4) {
        rmt::Vector g = m_env->m_gravityInternal;
        float mass = obj->GetMass();
        g.x *= mass;
        g.y *= mass;
        g.z *= mass;
        obj->AddForce(g);
    }
}

// 0x8013D39C
void PhWorld::Update() {
    if (m_active) {
        for (int i = 0; i < m_steps; i++) {
            Step();
        }
    } else {
        m_stepDt = m_dt;
        Collide();
    }
}

// 0x8013D418
void PhWorld::Step() {
    for (int i = 0; i < m_objects.GetNum(); i++) {
        (m_objects[i])->Update(m_stepDt);
    }
    Collide();
    s_solver->Solve(m_env, &m_collData->m_list4);
    m_time += m_stepDt;
}

// 0x8013D4C8
// NONMATCHING: stack frame size
void PhWorld::SetDt(float dt) {
    if (m_dt > 0.0f && dt > 10.0f * m_dt) {
        dt = 2.0f * m_dt;
    }
    m_dt = dt;
    UpdateSteps();
}

// 0x8013D620
// NONMATCHING: stack frame size; fixed-step compare operand order in the inlined UpdateSteps
void PhWorld::UpdateMaxDt() {
    float size = 1.0e9f;
    float g = m_env->m_gravityMagnitude;
    if (0.0f == g) {
        PhLength length(980.0f);
        PhTime time(1.0f);
        g = length.m_value / (time.m_value * time.m_value);
    }
    for (int i = 0; i < m_objects.GetNum(); i++) {
        float s = ((PhWorldObjParam*)(m_objects[i])->m_param)->m_size;
        size = s < size ? s : size;
    }
    m_maxDt = s_dtScale * PhSqrt(2.0f * size / g);
    UpdateSteps();
}

// @rename 0x8013D8E8 __dt__8PhLengthFv

// 0x8013D95C
// NONMATCHING: stack frame size
void PhWorld::AddTree(PhSTreeObj* tree) {
    if (tree != 0 && tree->m_pairs != 0 && !m_trees.Contains(tree)) {
        m_trees.Add(tree);
    }
}

// 0x8013D9C0
void PhWorld::RemoveTree(PhSTreeObj* tree) {
    m_trees.Remove(tree);
}

// 0x8013D9E4
// NONMATCHING: stack frame size
void PhWorld::RestoreState(PhWorldState* state) {
    m_time = state->m_time;
    m_carry = 0.0f;
    m_collData->fn_801282C4();
    m_collData->fn_8012827C();
    for (int i = 0; i < state->m_count; i++) {
        (m_objects[i])->m_unk44 = (int)this;
        (m_objects[i])->RestoreState((PhRgdBodyState*)state->m_states[i]);
        fn_801332B8(m_objects[i]);
    }
}

// 0x8013DAA8
PhWorldState* PhWorld::CreateState() {
    PhWorldState* state = new PhWorldState;
    SaveState(state);
    return state;
}

// 0x8013DB0C
void PhWorld::SaveState(PhWorldState* state) {
    state->m_time = m_time;
    state->m_count = m_objects.m_count;
    state->m_states = new PhBasicObjState*[state->m_count];
    for (int i = 0; i < state->m_count; i++) {
        state->m_states[i] = (m_objects[i])->CreateState();
    }
}

// 0x8013DBB4
void PhWorld::GetBounds(int unused, rmt::Vector* a, rmt::Vector* b) {
    b->x = b->y = b->z = 0.0f;
    a->x = a->y = a->z = 0.0f;
}
#pragma auto_inline reset

// ---------------------------------------------------------------------------------------------
// TU 4: the collision debug drawing (game side)
// ---------------------------------------------------------------------------------------------

// TODO(header): pure3d context / matrix stack (see game/CNis.h)
class tMatrixStack {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void LoadIdentity();                 // 0x10
    virtual void Push();                         // 0x14
    virtual void Pop();                          // 0x18
    virtual void Multiply(const rmt::Matrix& m); // 0x1C
};
struct tContextData;
struct tContext {
    tContextData* m_data; // 0x0
};
extern "C" tContext* fn_801402F0();                             // p3d::context
extern "C" tMatrixStack* fn_80143198(tContextData* ctx, int i); // matrix stack accessor
static inline tMatrixStack* P3dStack() {
    return fn_80143198(fn_801402F0()->m_data, 0);
}
// end TODO(header)

// TODO(header): pure3d debug shapes (a refcounted 0x18-byte shader/drawable, ctor 0x8015A510)
struct tColour {
    tColour(unsigned int c) : m_c(c) {}
    unsigned int m_c;
};
class tDebugShader : public tRefCounted {
public:
    tDebugShader();
    unsigned char m_pad8[0x10];
};
extern "C" void fn_801438EC(rmt::Vector lo, rmt::Vector hi, tDebugShader* shader, tColour colour,
                            bool solid); // box
extern "C" void fn_80144870(rmt::Vector centre, tDebugShader* shader, tColour colour,
                            float radius, float a, float b); // sphere
extern "C" void fn_8014528C(rmt::Vector a, rmt::Vector b, tDebugShader* shader, tColour colour,
                            float radius, float c, float d); // cylinder
// end TODO(header)

// TODO(header): debug lines (game/AccessCounter.cpp TU: line 0x8013E848, box 0x8013EA64,
// cross 0x8013EC40; the colour is a pddiColour passed by reference)
struct DbgColour {
    DbgColour(int r, int g, int b, int a) { c = (a << 24) | (r << 16) | (g << 8) | b; }
    DbgColour(unsigned int v) : c(v) {}
    unsigned int c;
};
extern "C" void fn_8013EC40(rmt::Vector* pos, DbgColour* colour, float size);
extern "C" void fn_8013EA64(rmt::Vector* centre, rmt::Vector* extents, DbgColour* colour);
// end TODO(header)

// Header-level statics seen in many game TUs (each TU has its own copy).
// TODO(header): unknown 8-byte type whose constructor sets its first word to -1
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id;     // 0x0
    int m_unk4;   // 0x4
};
// end TODO(header)
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2(0.0f, 0.0f, 0.0f);

static int s_maxDepth;  // 0x802A98DC
static int s_onlyDepth; // 0x802A98E0

void DrawBox(PhCollEl* el);
void DrawCyl(PhCyl* cyl);
void DrawSphere(PhSphere* sphere);
void DrawOBBox(PhOBBox* box);
void DrawWall(PhWall* wall);
void DrawOBBoxShape(PhOBBox* box);
void DrawSphereShape(PhSphere* sphere);
void DrawCylShape(PhCyl* cyl);

// 0x8013DBD4
void DrawCollEl(PhCollEl* el) {
    PhCollElList* children = el->m_children;
    if (children != 0 && children->m_count != 0) {
        for (int i = 0; i < children->GetNum(); i++) {
            DrawCollEl((*children)[i]);
        }
    }
    switch ((unsigned int)el->m_type) {
    case 6:
        DrawBox(el);
        break;
    case 1:
        DrawSphere((PhSphere*)el);
        DrawSphereShape((PhSphere*)el);
        break;
    case 2:
        DrawCyl((PhCyl*)el);
        DrawCylShape((PhCyl*)el);
        break;
    case 0:
    case 3:
        break;
    case 4:
        DrawOBBox((PhOBBox*)el);
        DrawOBBoxShape((PhOBBox*)el);
        break;
    case 5:
        DrawWall((PhWall*)el);
        break;
    }
}

// 0x8013DCD0
// NONMATCHING: stack frame (target 0x40) and clamp branch shape
void DrawBox(PhCollEl* el) {
    if (s_maxDepth != 0 && el->m_depth > s_maxDepth) {
        return;
    }
    if (s_onlyDepth != 0 && s_onlyDepth != el->m_depth) {
        return;
    }
    int r = (el->m_depth - 1) * 25;
    int g = 255 - r;
    if (g <= 0) {
        g = 0;
    }
    if (r > 255) {
        r = 255;
    }
    DbgColour colour(r, 0, g, 255);
    fn_8013EA64(&el->m_pos, &el->m_extents, &colour);
}

// 0x8013DD6C
// NONMATCHING: stack slot of the colour
void DrawCyl(PhCyl* cyl) {
    DbgColour colour(0xFF00FF00);
    float h = cyl->m_halfLength;
    rmt::Vector a;
    a.x = cyl->m_pos.x + cyl->m_axis.x * h;
    a.y = cyl->m_pos.y + cyl->m_axis.y * h;
    a.z = cyl->m_pos.z + cyl->m_axis.z * h;
    float nh = -cyl->m_halfLength;
    rmt::Vector b;
    b.x = cyl->m_pos.x + cyl->m_axis.x * nh;
    b.y = cyl->m_pos.y + cyl->m_axis.y * nh;
    b.z = cyl->m_pos.z + cyl->m_axis.z * nh;
    fn_8013E848(&a, &b, &colour, &colour);
    if (!cyl->m_flat) {
        rmt::Vector p;
        h = cyl->m_halfLength;
        p.x = cyl->m_pos.x + cyl->m_axis.x * h;
        p.y = cyl->m_pos.y + cyl->m_axis.y * h;
        p.z = cyl->m_pos.z + cyl->m_axis.z * h;
        fn_8013EC40(&p, &colour, cyl->m_cylRadius);
        nh = -cyl->m_halfLength;
        p.x = cyl->m_pos.x + cyl->m_axis.x * nh;
        p.y = cyl->m_pos.y + cyl->m_axis.y * nh;
        p.z = cyl->m_pos.z + cyl->m_axis.z * nh;
        fn_8013EC40(&p, &colour, cyl->m_cylRadius);
    }
}

// 0x8013DEE8
void DrawSphere(PhSphere* sphere) {
    DbgColour colour(0xFF00FF00);
    fn_8013EC40(&sphere->m_pos, &colour, sphere->m_radius);
}

// 0x8013DF24
// NONMATCHING: stack slot of the colour
void DrawOBBox(PhOBBox* box) {
    DbgColour colour(0xFF00FF00);
    for (int i = 0; i < 4; i++) {
        rmt::Vector c;
        box->GetCorner(&c, i);
        rmt::Vector a;
        a.x = box->m_pos.x + c.x;
        a.y = box->m_pos.y + c.y;
        a.z = box->m_pos.z + c.z;
        rmt::Vector b;
        b.x = box->m_pos.x - c.x;
        b.y = box->m_pos.y - c.y;
        b.z = box->m_pos.z - c.z;
        fn_8013E848(&a, &b, &colour, &colour);
    }
}

// 0x8013DFE8
// NONMATCHING: stack layout and colour computation order
void DrawWall(PhWall* wall) {
    int r = (wall->m_depth - 1) * 25;
    DbgColour colour(r, 0, 255 - r, 255);
    rmt::Vector v(1.0f, 1.0f, 1.0f);
    rmt::Vector u;
    u.CrossProduct(v, wall->m_normal);
    v.CrossProduct(u, wall->m_normal);
    u.Normalize();
    v.Normalize();
    u.x *= 4.0f;
    u.y *= 4.0f;
    u.z *= 4.0f;
    v.x *= 4.0f;
    v.y *= 4.0f;
    v.z *= 4.0f;
    rmt::Vector a;
    rmt::Vector b;
    a.x = wall->m_pos.x + (u.x + v.x);
    a.y = wall->m_pos.y + (u.y + v.y);
    a.z = wall->m_pos.z + (u.z + v.z);
    b.x = wall->m_pos.x + (-u.x - v.x);
    b.y = wall->m_pos.y + (-u.y - v.y);
    b.z = wall->m_pos.z + (-u.z - v.z);
    fn_8013E848(&a, &b, &colour, &colour);
    a.x = wall->m_pos.x + (-u.x + v.x);
    a.y = wall->m_pos.y + (-u.y + v.y);
    a.z = wall->m_pos.z + (-u.z + v.z);
    b.x = wall->m_pos.x + (u.x - v.x);
    b.y = wall->m_pos.y + (u.y - v.y);
    b.z = wall->m_pos.z + (u.z - v.z);
    fn_8013E848(&a, &b, &colour, &colour);
    a = wall->m_pos;
    u.x = wall->m_normal.x * 1.0f;
    u.y = wall->m_normal.y * 1.0f;
    u.z = wall->m_normal.z * 1.0f;
    b.x = u.x + wall->m_pos.x;
    b.y = u.y + wall->m_pos.y;
    b.z = u.z + wall->m_pos.z;
    fn_8013E848(&a, &b, &colour, &colour);
}

// 0x8013E270
// NONMATCHING: stack layout
void DrawOBBoxShape(PhOBBox* box) {
    tDebugShader* shader = new tDebugShader;
    shader->AddRef();
    rmt::Vector lo(-box->m_halfExtents[0], -box->m_halfExtents[1], -box->m_halfExtents[2]);
    rmt::Vector hi(box->m_halfExtents[0], box->m_halfExtents[1], box->m_halfExtents[2]);
    P3dStack()->Push();
    rmt::Matrix m;
    m.Row(0) = box->m_axes[0];
    m.Row(1) = box->m_axes[1];
    m.Row(2) = box->m_axes[2];
    m.Row(3) = box->m_pos;
    P3dStack()->Multiply(m);
    hi.x *= 1.1f;
    hi.y *= 1.1f;
    hi.z *= 1.1f;
    lo.x *= 1.1f;
    lo.y *= 1.1f;
    lo.z *= 1.1f;
    tColour colour(0xFFFF0000);
    fn_801438EC(lo, hi, shader, colour, true);
    P3dStack()->Pop();
    fn_8015A4C0(shader);
}

// 0x8013E474
// NONMATCHING: stack frame size and fmuls operand order
void DrawSphereShape(PhSphere* sphere) {
    tDebugShader* shader = new tDebugShader;
    shader->AddRef();
    fn_80144870(sphere->m_pos, shader, tColour(0xFFFF0000), 1.1f * sphere->m_baseRadius, 4.0f, 4.0f);
    fn_8015A4C0(shader);
}

// 0x8013E51C
// NONMATCHING: end-point computation order and stack layout
void DrawCylShape(PhCyl* cyl) {
    tDebugShader* shader = new tDebugShader;
    shader->AddRef();
    rmt::Vector axis(cyl->m_axis.x * cyl->m_halfLength, cyl->m_axis.y * cyl->m_halfLength, cyl->m_axis.z * cyl->m_halfLength);
    rmt::Vector top(cyl->m_pos.x + axis.x, cyl->m_pos.y + axis.y, cyl->m_pos.z + axis.z);
    rmt::Vector bottom(cyl->m_pos.x - axis.x, cyl->m_pos.y - axis.y, cyl->m_pos.z - axis.z);
    fn_8014528C(bottom, top, shader, tColour(0xFF00FF00), 1.1f * cyl->m_cylRadius, 4.0f, 4.0f);
    fn_8015A4C0(shader);
}

// 0x8013E63C
// (__sinit_PhSTreeObj_cpp: the header statics)
