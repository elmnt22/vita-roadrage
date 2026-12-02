#ifndef GAME_PHRGDBODYSTATE_H
#define GAME_PHRGDBODYSTATE_H

// PhRgdBodyState: a saved PhRgdBody state (PhParticleState plus the angular velocity), size 0x7C.
// All of its members are inline; its dtor is emitted weak at the end of the PhRgdBody TU
// (0x80136398, provisional unit game/PhRgdBodyState.cpp), vtable 0x8024CC90.

#include "radmath/vector.hpp"

// TODO(header): PhBasicObjState / PhObjState / PhParticleState (game/PhParticle.cpp TU;
// vtables 0x8024C774, 0x8024C768, 0x8024CACC; their inline dtors are emitted there).
class PhBasicObjState {
public:
    PhBasicObjState(short type) : m_type(type) {}
    virtual ~PhBasicObjState() {}
    short m_type; // 0x4
};
class PhObjState : public PhBasicObjState {
public:
    PhObjState(short type) : PhBasicObjState(type) {}
    virtual ~PhObjState() {}
    unsigned char m_pad8[0x70 - 0x8];
};
class PhParticleState : public PhObjState {
public:
    PhParticleState(short type) : PhObjState(type) {}
    virtual ~PhParticleState() {}
};
// end TODO(header)

class PhRgdBodyState : public PhParticleState {
public:
    PhRgdBodyState(short type) : PhParticleState(type) {}
    virtual ~PhRgdBodyState() {}

    rmt::Vector m_angVelocity; // 0x70
};

#endif
