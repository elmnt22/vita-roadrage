#ifndef GAME_IPHBASICOBJPARAM_H
#define GAME_IPHBASICOBJPARAM_H
#include "game/AccessCounter.h"
#include "game/PhUnits.h"

// Per-object physics parameters. vtable 0x8024DA50, size 0x24.
// Implemented in game/PhUnits.cpp.
class iPhBasicObjParam : public AccessCounter, public PhUnits {
public:
    iPhBasicObjParam();          // 0x8013F230
    virtual ~iPhBasicObjParam(); // 0x8013F300
    virtual void UpdateUnits();  // 0x8013F3C0
    void SetUnk1C(float value);  // 0x8013F3DC
    void SetUnkC(float value);   // 0x8013F3EC
    void SetMargin(float value); // 0x8013F3F4

    float m_unkC;        // 0xC  (1.5)
    float m_unk10;       // 0x10
    float m_unk14;       // 0x14 internal m_unk1C (dimensionless)
    float m_margin;      // 0x18 internal collision margin
    float m_unk1C;       // 0x1C
    float m_marginUser;  // 0x20 collision margin in user units (1.0)
};

#endif
