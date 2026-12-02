// UNIT-NOTE: the real PhPairEl TU is .text 0x801224EC-0x80122EB0 (PhContact, PhPairEl and
// PhPairElList), .data 0x8024B9C8-0x8024BA18, .sdata 0x802A4E68-0x802A4E80 (RTTI),
// .sdata2 0x802AB590-0x802AB598 (its own 0.0f), .sbss 0x802A9840-0x802A9848. All but its last
// function (the weak ~PhPairEl 0x80122E64) sit in the provisional game/Console_ObjectScripter.cpp
// range, which #includes this file at its end; this unit itself only checks 0x80122E64.
// Built -O4,p, no fused multiply-add, and with GC/1.2.5n rather than the game's GC/1.2.5: only
// 1.2.5n schedules the epilogue `mr r3,r31` before `lwz r0` as the target does (the weak
// ~PhPairEl and ~PhPairElList match only with it), so this unit needs mw_version GC/1.2.5n.
#include "game/PhContact.h"
#include "game/PhPairEl.h"

// TODO(header): PhObj (pure3d physics object; only what this TU uses)
class PhObj {
public:
    virtual ~PhObj();                                 // 0x08
    virtual void vf0C();
    virtual void vf10();
    virtual rmt::Vector* GetCentre() { return &m_position; } // 0x14
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual short GetType();                          // 0x30 (2: static)
    virtual float GetMass() { return 0.0f; }          // 0x34
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual bool CanCollide(PhObj* other) { return true; } // 0x54
    virtual void vf58();
    virtual PhObj* GetParent();                       // 0x5C

    unsigned char m_pad4[0x28];
    rmt::Vector m_position; // 0x2C
    short m_flags;          // 0x38
    unsigned char m_pad3A[0x1A];
    bool m_touched;         // 0x54
};
class PhBasicObj : public PhObj {};
// end TODO(header)

// TODO(header): VoidPList::RemoveAt (game/VoidPList.cpp)
extern "C" void fn_8013FAD0(VoidPList* list, int index);
// end TODO(header)

// @rename 0x8013BE24 __ct__8PhSymMatFv
// @rename 0x8013F83C __ct__9VoidPListFi
// @rename 0x8013F894 __dt__9VoidPListFv
// @rename 0x8013F9B4 Add__9VoidPListFPv
// @rename 0x8013FAC4 Clear__9VoidPListFv
// @data 0x802A9840 s_skipStatic__8PhPairEl
// @data 0x802A9844 s_pool__8PhPairEl

bool PhPairEl::s_skipStatic;
PhPairElList* PhPairEl::s_pool;

// 0x801224EC
PhContact::PhContact(PhCollEl* el0, rmt::Vector* point0, PhCollEl* el1, rmt::Vector* point1,
                     rmt::Vector* normal, float depth)
    : m_unk24(true) {
    Set(el0, point0, el1, point1, normal, depth);
}

// 0x8012257C
// NONMATCHING: frame is 0x48 in the target, 0x30 here; code identical.
void PhContact::Set(PhCollEl* el0, rmt::Vector* point0, PhCollEl* el1, rmt::Vector* point1,
                    rmt::Vector* normal, float depth) {
    m_el0 = el0;
    m_el1 = el1;
    m_point0.x = point0->x;
    m_point0.y = point0->y;
    m_point0.z = point0->z;
    m_point1.x = point1->x;
    m_point1.y = point1->y;
    m_point1.z = point1->z;
    m_depth = depth;
    m_normal.x = normal->x;
    m_normal.y = normal->y;
    m_normal.z = normal->z;
    m_active = false;
    m_unk19 = true;
    m_valid = false;
    m_obj0 = m_el0->m_owner;
    AddBody(m_obj0, &m_point0);
    m_obj1 = !m_el1 ? 0 : m_el1->m_owner;
    AddBody(m_obj1, &m_point1);
    if (m_obj0) {
        m_valid = m_obj0->CanCollide(m_obj1);
        if (m_valid && m_obj1) {
            m_valid = m_obj1->CanCollide(m_obj0);
            if (m_valid && m_obj0->GetType() == 2 && m_obj1->GetType() == 2) {
                m_valid = false;
            }
        }
    }
}
// @rename 0x801226FC CanCollide__5PhObjFP5PhObj

// 0x80122704
void PhContact::AddBody(PhObj* obj, rmt::Vector* point) {
    if (obj) {
        obj->m_touched = true;
        if (obj->GetMass() > 0.0f) {
            m_active = true;
            rmt::Vector* centre = obj->GetCentre();
            point->x -= centre->x;
            point->y -= centre->y;
            point->z -= centre->z;
            if ((obj->m_flags & 0x50) || (obj->m_flags & 0x208)) {
                m_unk24 = false;
            }
            if (obj->GetType() == 0) {
                m_valid = false;
            }
        }
    }
}
// @rename 0x80122800 GetCentre__5PhObjFv
// @rename 0x80122808 GetMass__5PhObjFv

// 0x80122810
rmt::Vector PhContact::GetPoint0() {
    if (m_obj0 && m_obj0->GetMass() > 0.0f) {
        rmt::Vector r = *m_obj0->GetCentre();
        r.x += m_point0.x;
        r.y += m_point0.y;
        r.z += m_point0.z;
        return r;
    }
    return m_point0;
}

// 0x801228D0
rmt::Vector PhContact::GetPoint1() {
    if (m_obj1 && m_obj1->GetMass() > 0.0f) {
        rmt::Vector r = *m_obj1->GetCentre();
        r.x += m_point1.x;
        r.y += m_point1.y;
        r.z += m_point1.z;
        return r;
    }
    return m_point1;
}

// 0x80122990
PhPairEl::PhPairEl(PhCollEl* a, PhCollEl* b) {
    Set(a, b);
}

// 0x801229CC
void PhPairEl::Set(PhCollEl* a, PhCollEl* b) {
    if (a->m_type >= b->m_type) {
        m_a = a;
        m_b = b;
        m_unkC = 0;
        m_countdown = 0;
    } else {
        Set(b, a);
    }
}

static inline bool IsStatic(PhObj* obj) {
    if (!obj) {
        return true;
    }
    if (obj->GetParent()) {
        return obj->GetParent()->GetType() == 2;
    }
    return obj->GetType() == 2;
}

// 0x80122A60
// NONMATCHING: frame is 0x28 in the target, 0x18 here; code identical.
bool PhPairEl::BothStatic() {
    if (s_skipStatic) {
        bool r = IsStatic(m_a->m_owner);
        if (r) {
            r = IsStatic(m_b->m_owner);
        }
        return r;
    }
    return false;
}

// 0x80122BD0
// NONMATCHING: frame is 0x68 in the target, 0x40 here; code identical.
PhPairEl* PhPairEl::Create(PhCollEl* a, PhCollEl* b) {
    if (!s_pool) {
        s_pool = new PhPairElList(10);
    }
    PhPairEl* pair;
    if (s_pool->GetNum() > 0) {
        int last = s_pool->GetNum() - 1;
        pair = (PhPairEl*)s_pool->Get(last);
        fn_8013FAD0(s_pool, last);
        pair->Set(a, b);
    } else {
        pair = new PhPairEl(a, b);
    }
    return pair;
}

// 0x80122D1C
void PhPairEl::Release(PhPairEl* pair) {
    PhPairElList* pool = s_pool;
    pool->Add(pair);
}

// 0x80122D48
// NONMATCHING: frame is 0x38 in the target, 0x30 here; code identical.
void PhPairEl::ClearPool() {
    if (s_pool && s_pool->GetNum() > 0) {
        for (int i = 0; i < s_pool->GetNum(); i++) {
            delete (PhPairEl*)s_pool->Get(i);
        }
        s_pool->Clear();
        delete s_pool;
        s_pool = 0;
    }
}

// @rename 0x80122E00 __dt__12PhPairElListFv
// 0x80122E64 (weak)
// @rename 0x80122E64 __dt__8PhPairElFv
