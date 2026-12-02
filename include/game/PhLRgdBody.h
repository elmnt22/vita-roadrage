#ifndef GAME_PHLRGDBODY_H
#define GAME_PHLRGDBODY_H

// PhLRgdBody: a rigid body linked to up to two other bodies (m_link0/m_link1): its collision
// response (impulses, inverse inertia, point velocity) is forwarded to them, and it does not
// collide with the skeleton joints near them. vtable 0x8024C65C, size 0x1D0.
// TU: game/PhLRgdBody.cpp, .text 0x80131B9C-0x8013263C, .data 0x8024C560-0x8024C710.
// The physics library (0x80122020-0x80140F64) is built with GC/1.2.5n.
// Include radmath with RMT_VECTOR_ASSIGN defined (see game/PhBasicObj.h).

#include "game/PhParticle.h"
#include "game/PhSymMat.h"
#include "game/PhSubSTreeObj.h"

// TODO(header): PhRgdBody (game/PhRgdBody.cpp). game/PhRgdBody.h cannot be included together
// with game/PhBasicObj.h (it carries its own unguarded PhBasicObj/PhObj/PhParticle stand-ins), so
// this repeats its layout on top of the shared PhParticle. Only what PhLRgdBody uses.
#ifndef GAME_PHRGDBODY_LRGD_TODO
#define GAME_PHRGDBODY_LRGD_TODO
#ifndef RMT_QUATERNION_TODO
#define RMT_QUATERNION_TODO
namespace rmt {
class Quaternion {
public:
    float w, x, y, z;
};
} // namespace rmt
#endif

// size 0x188, vtable 0x8024CD7C
class PhRgdBody : public PhParticle {
public:
    PhRgdBody(const rmt::Vector& centre, const PhSymMat& inertia, float mass, float radius); // 0x801348B8
    PhRgdBody(float mass, float radius); // 0x80134AB0
    virtual ~PhRgdBody();                // 0x80134B40
    virtual void fn_8012C004(rmt::Vector* point, PhSymMat* invInertia, PhBasicObj* other); // 0x80135ACC
    virtual bool fn_8012C028(rmt::Vector* point, rmt::Vector* impulse, PhSymMat* invInertia,
                             PhBasicObj* other);                                         // 0x80135724
    virtual void fn_8012C8EC(rmt::Vector* point, rmt::Vector* velocity);                 // 0x801359A0
    virtual void fn_8012C104(unsigned char flag);                                        // 0x801357B4
    virtual void ClearForce() {                                                          // weak 0x801325A8
        m_force.x = 0.0f;
        m_force.y = 0.0f;
        m_force.z = 0.0f;
        m_torque.x = m_torque.y = m_torque.z = 0.0f;
    }
    virtual void Integrate(float dt); // 0x80135D48

    void fn_80134F0C(PhBasicObj* clone); // the rest of Clone

    rmt::Vector m_centre;          // 0xD8 (world centre of mass)
    rmt::Vector m_centreOffset;    // 0xE4
    bool m_hasOffset;              // 0xF0
    rmt::Vector m_angMomentum;     // 0xF4
    rmt::Vector m_angVelocity;     // 0x100
    PhSymMat m_inertia;            // 0x10C
    PhSymMat m_worldInertia;       // 0x128
    PhSymMat m_invWorldInertia;    // 0x144
    rmt::Vector m_torque;          // 0x160
    rmt::Vector m_angImpulse;      // 0x16C
    rmt::Quaternion m_orientation; // 0x178
};
#endif
// end TODO(header)

// vtable 0x8024C65C, size 0x1D0
class PhLRgdBody : public PhRgdBody {
public:
    PhLRgdBody() : PhRgdBody(1.0f, 1.0f), m_link0(0), m_link1(0) { m_class = 0x70; }
    PhLRgdBody(const rmt::Vector& centre, const PhSymMat& inertia, float mass, float radius);
    virtual ~PhLRgdBody();
    virtual PhBasicObj* Clone();
    virtual void SetType(short type);
    virtual void fn_8012C004(rmt::Vector* point, PhSymMat* invInertia, PhBasicObj* other);
    virtual bool fn_8012C028(rmt::Vector* point, rmt::Vector* impulse, PhSymMat* invInertia,
                             PhBasicObj* other);
    virtual void fn_8012C8EC(rmt::Vector* point, rmt::Vector* velocity);
    virtual void fn_8012C0C4(rmt::Vector* point, rmt::Vector* normal, PhBasicObj* other);
    virtual void fn_8012C104(unsigned char flag);
    virtual bool CanCollide(PhBasicObj* other);
    virtual void Integrate(float dt);

    bool CanCollide(PhBasicObj* link, PhBasicObj* other);
    bool IsNear(PhSubSTreeObj* ancestor, PhSubSTreeObj* joint);

    PhBasicObj* m_link0;    // 0x188
    PhBasicObj* m_link1;    // 0x18C
    PhSymMat m_inertia0;    // 0x190 (scratch: a link's inverse inertia)
    PhSymMat m_inertia1;    // 0x1AC
    bool m_collideSkeleton; // 0x1C8 (collide with the other joints of its link's skeleton)
    int m_maxDepth;         // 0x1CC (joints up the skeleton that do not collide with it)
};

#endif
