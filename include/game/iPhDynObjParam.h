#ifndef GAME_IPHDYNOBJPARAM_H
#define GAME_IPHDYNOBJPARAM_H
#include "game/AccessCounter.h"
#include "game/PhUnits.h"

// Dynamic-object physics parameters (mass). vtable 0x8024DA08, size 0x14.
// Implemented in game/PhUnits.cpp.
class iPhDynObjParam : public AccessCounter, public PhUnits {
public:
    iPhDynObjParam(float mass);  // 0x8013F40C
    virtual ~iPhDynObjParam();   // 0x8013F4D0
    virtual void UpdateUnits();  // 0x8013F590
    void SetMass(float mass);    // 0x8013F5A4

    float m_massInternal; // 0xC
    float m_mass;         // 0x10 user units
};

#endif
