#ifndef GAME_AIPLAYER_H
#define GAME_AIPLAYER_H

// The AiPlayer TU (src/game/AiPlayer.cpp): .text 0x800B5E40-0x800B64CC (__sinit 0x800B6478),
// .data 0x80216628-0x802166A0 (RTTI names, vtable 0x80216664), .sdata2 0x802AAE38-0x802AAE58.
// (0x800B5E20, the head of the provisional unit, is the Wheel TU's weak PhFind<PhObj>.)
// A computer-controlled player: an AiVehicle driven by a DriverAi (the bus driver for player 3,
// Mr. Burns for player 2). The global instances are lbl_8026AE20[2].

#include "game/PhizObjectManager.h"

// TODO(header): DialogCallback / Player (game/Player.h). Player.h declares vf24() and vf28()
// without parameters, but they take (flags) and (flags, dt): Player's versions pass them on to
// the car untouched in r4/f1, AiPlayer's keep them across calls. Same layout otherwise.
class DialogCallback {
public:
    virtual void vf08() = 0;          // 0x8
    virtual void vf0C(int event) = 0; // 0xC: the line started
    virtual void vf10(int event) = 0; // 0x10: the line finished
};

class SuperCam;
class PhSphere;
class Vehicle;

// vtable 0x80214CB4, size 0x30
class Player : public DialogCallback {
public:
    Player();
    virtual ~Player();                                           // 0x14
    virtual void vf18();                                         // 0x18
    virtual void Init(int player, PhWorld* world);               // 0x1C
    virtual void Shutdown();                                     // 0x20
    virtual void Update(int unused, unsigned int flags, float dt); // 0x24
    virtual void vf24(unsigned int flags);                       // 0x28
    virtual void vf28(unsigned int flags, float dt);             // 0x2C
    virtual void EnableCarCollisions();                          // 0x30
    virtual void DisableCarCollisions();                         // 0x34
    // Inline in Player.h; declared out of line here so this TU does not emit weak copies
    // (they are referenced from the AiPlayer vtable, defined at 0x8009FCF0..0x8009FCF8).
    virtual void vf08();
    virtual void vf0C(int event);
    virtual void vf10(int event);

    Vehicle* GetVehicle() { return m_vehicle; }
    int GetIndex() { return m_index; }
    PhizObjectManager* GetPhiz() { return m_phiz; }
    void UpdatePhysicsObjects();

    bool m_unk4;               // 0x4
    bool m_unk5;               // 0x5
    bool m_unk6;               // 0x6
    bool m_unk7;               // 0x7
    int m_index;               // 0x8
    Vehicle* m_vehicle;        // 0xC
    SuperCam* m_camera;        // 0x10
    PhizObjectManager* m_phiz; // 0x14
    PhWorld* m_world;          // 0x18
    float m_dt;                // 0x1C
    float m_unk20;             // 0x20
    float m_staticRadius;      // 0x24
    float m_moveableRadius;    // 0x28
    PhSphere* m_sphere;        // 0x2C
};
// end TODO(header)

class AiVehicle;
class DriverAi;

// vtable 0x80216664, size 0x38
class AiPlayer : public Player {
public:
    AiPlayer();
    virtual ~AiPlayer();
    virtual void vf18();
    virtual void Init(int player, PhWorld* world);
    virtual void Shutdown();
    virtual void Update(int unused, unsigned int flags, float dt);
    virtual void vf24(unsigned int flags);
    virtual void vf28(unsigned int flags, float dt);
    virtual void Reset(); // 0x38
    virtual void vf08();  // a driver line finished: Mr. Burns says the next one

    DriverAi* GetDriverAi() { return m_driverAi; }
    void SetAiEnabled(bool enabled);
    void UpdateSound(); // game sound update while the AI drives
    bool IsBurns();

    AiVehicle* m_aiVehicle; // 0x30
    DriverAi* m_driverAi;   // 0x34
};

extern "C" AiPlayer lbl_8026AE20[2];

#endif
