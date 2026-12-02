#ifndef GAME_PLAYER_H
#define GAME_PLAYER_H

// The Player TU: .text 0x8009F4B0-0x8009FCFC (provisional unit game/Player.cpp plus the three
// weak DialogCallback overrides 0x8009FCF0-0x8009FCFC at the head of game/SuperCam.cpp),
// .data 0x80214C98-0x80214D00.
// One human player: owns its car, its camera and the per-player physics object manager. The
// global instances are lbl_8026AA48[2]; AiPlayer (lbl_8026AE20[2], size 0x38) derives from it.

#include "game/PhizObjectManager.h"

// TODO(header): DialogCallback (vtable lbl_8021152C). Three callback slots and no virtual
// destructor: Player overrides all three with empty functions (0x8009FCF0..0x8009FCF8) and
// declares its destructor as a new slot 0x14; AiPlayer's slot 0x8 (0x800B63FC) is a real
// callback. game/IVoiceDialog.h declares slot 0x8 as a destructor; see header_todo.
#ifndef GAME_DIALOGCALLBACK_TODO_DECLARED
#define GAME_DIALOGCALLBACK_TODO_DECLARED
class DialogCallback {
public:
    virtual void vf08() = 0;          // 0x8
    virtual void vf0C(int event) = 0; // 0xC: the line started
    virtual void vf10(int event) = 0; // 0x10: the line finished
};
#endif
// end TODO(header)

// TODO(header): VehicleWheel (same layout as PhizCarWheel in game/PhizObjectManager.h)
class VehicleWheel {
public:
    PhObj* GetPhysics() { return m_physics; }

    unsigned char m_pad0[0x10];
    PhObj* m_physics; // 0x10
};
// end TODO(header)

// TODO(header): Vehicle (the player car, vtable __vt__7Vehicle, size 0x3CC; ctor 0x800B0D58)
class Vehicle {
public:
    virtual ~Vehicle();
    PhObj* GetPhysics() { return m_physics; }
    VehicleWheel* GetWheel(int i) { return m_wheels[i]; }

    unsigned char m_pad4[0x124];
    PhObj* m_physics;          // 0x128
    unsigned char m_pad12C[0x6C];
    VehicleWheel* m_wheels[4]; // 0x198
};
extern "C" void fn_800B0D58(Vehicle* self, int player, const char* mesh, class Player* owner);
extern "C" void fn_800B3204(Vehicle* self, unsigned int flags, float dt); // update
extern "C" void fn_800B3014(Vehicle* self);
extern "C" void fn_800B4088(Vehicle* self);
extern "C" void fn_800B29B4(Vehicle* self, rmt::Vector* position);         // GetPosition
extern "C" void fn_800B2950(Vehicle* self);
// end TODO(header)

// TODO(header): SuperCam (the player camera, vtable __vt__8SuperCam, size 0x130; ctor 0x8009FCFC)
class SuperCam {
public:
    virtual ~SuperCam();
};
extern "C" void fn_8009FCFC(SuperCam* self);
extern "C" void fn_800A00EC(SuperCam* self, Vehicle* vehicle, int car, int player,
                            rmt::Vector offset);
extern "C" void fn_800A0458(SuperCam* self, float ms);
// end TODO(header)

// TODO(header): PhSphere (physics collision sphere, size 0x44; ctor 0x80129900)
class PhSphere {
public:
    virtual ~PhSphere();

    rmt::Vector m_center; // 0x4
};
extern "C" void fn_80129900(PhSphere* self, rmt::Vector* center, float radius);
extern "C" void fn_801285C4(PhSphere* self, int type);
// end TODO(header)

// vtable 0x80214CB4, size 0x30
class Player : public DialogCallback {
public:
    Player();
    virtual ~Player();
    virtual void vf18();
    virtual void Init(int player, PhWorld* world);
    virtual void Shutdown();
    virtual void Update(int unused, unsigned int flags, float dt);
    virtual void vf24();
    virtual void vf28();
    virtual void EnableCarCollisions();
    virtual void DisableCarCollisions();
    virtual void vf08() {}
    virtual void vf0C(int event) {}
    virtual void vf10(int event) {}

    Vehicle* GetVehicle() { return m_vehicle; }
    void SetCarCollision(PhObj* physics, bool enable) { m_phiz->SetCarCollision(physics, enable); }

    void UpdatePhysicsObjects();
    void fn_8009FB44();
    bool fn_8009FB68(const rmt::Vector* position);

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

extern "C" Player lbl_8026AA48[2];

#endif
