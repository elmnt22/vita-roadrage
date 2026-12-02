#ifndef GAME_IPHENV_H
#define GAME_IPHENV_H
#include "radmath/vector.hpp"
#include "game/AccessCounter.h"
#include "game/PhUnits.h"

// The physics environment parameters (gravity). vtable 0x8024DA84, size 0x28.
// Implemented in game/PhUnits.cpp.
class iPhEnv : public AccessCounter, public PhUnits {
public:
    iPhEnv();          // 0x8013EF6C
    virtual ~iPhEnv(); // 0x8013F034
    virtual void UpdateUnits(); // 0x8013F0F4
    void SetGravity(float x, float y, float z); // 0x8013F1A0

    rmt::Vector m_gravity;         // 0xC  user units
    rmt::Vector m_gravityInternal; // 0x18
    float m_gravityMagnitude;      // 0x24 |m_gravityInternal|
};

#endif
