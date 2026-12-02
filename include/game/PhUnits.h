#ifndef GAME_PHUNITS_H
#define GAME_PHUNITS_H
#include "game/VoidPList.h"

// Physics unit conversion. Every PhUnits object registers itself in a global list; a
// parameter object keeps the user's values and their internal (scaled) equivalents, which
// UpdateUnits() recomputes from the global length/mass/time scales.
// Implemented in game/PhUnits.cpp (.text 0x8013EDD0-0x8013F83C).
class PhUnits {
public:
    PhUnits();          // 0x8013EDD0
    virtual ~PhUnits(); // 0x8013EE54
    virtual void UpdateUnits() {} // weak, 0x80133F50

    static float s_mass;   // 0x802A5520
    static float s_length; // 0x802A5524
    static float s_time;   // 0x802A5528
    static bool s_unitsSet;              // 0x802A98F8
    static TList<PhUnits*>* s_instances; // 0x802A98FC
};

// vtable 0x8024DAC0
class PhUnitsManager : public PhUnits {
public:
    PhUnitsManager() {}
    virtual ~PhUnitsManager() {}
    virtual void UpdateUnits(); // 0x8013EF50
    void SetUnits(float length, float mass, float time); // 0x8013EF54
};

// Unit-converted scalars (all-inline vtables; the copies the linker kept are in other TUs).
// size 0xC
class iPhSpeed : public PhUnits {
public:
    iPhSpeed(float value) { Set(value); }
    void Set(float value); // inline, defined in game/PhUnits.cpp after its callers
    float m_internal; // 0x4
    float m_value;    // 0x8
};

// size 0xC
class iPhLength : public PhUnits {
public:
    iPhLength(float value) { Set(value); }
    void Set(float value); // inline, defined in game/PhUnits.cpp after its callers
    float m_internal; // 0x4
    float m_value;    // 0x8
};

// size 0xC
class iPhTime : public PhUnits {
public:
    iPhTime(float value) { Set(value); }
    void Set(float value); // inline, defined in game/PhUnits.cpp after its callers
    float m_internal; // 0x4
    float m_value;    // 0x8
};

#endif
