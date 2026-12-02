#ifndef GAME_AIVEHICLE_H
#define GAME_AIVEHICLE_H

// A computer-driven car (Mr. Burns, the bus, ...). The AiVehicle TU is .text
// 0x800B9870-0x800B9A94 (__sinit 0x800B9A38, weak vf14 0x800B9A8C), .data 0x80216A50-0x80216AA8.

#include "game/EventListener.h"

// TODO(header): pure3d tRefCounted / tEntity (tEntity ctor 0x80146E40, dtor 0x80146E88)
#ifndef PURE3D_TREFCOUNTED_TODO
#define PURE3D_TREFCOUNTED_TODO
class tRefCounted {
public:
    tRefCounted();
    virtual ~tRefCounted();
    void AddRef() { m_refCount++; }
    int m_refCount; // 0x4
};
extern "C" void fn_8015A4C0(tRefCounted* obj); // tRefCounted::Release
#endif
#if !defined(PURE3D_TENTITY_PE_TODO) && !defined(PURE3D_TCHUNKHANDLER_SGEO_TODO)
#define PURE3D_TENTITY_PE_TODO
class tEntity : public tRefCounted {
public:
    tEntity();
    virtual ~tEntity();
    unsigned long long m_uid; // 0x8
};
#endif
// end TODO(header)

// TODO(header): MSL math
extern "C" float sqrtf(float x);
// end TODO(header)

// TODO(header): rmt::Vector / rmt::Matrix (radmath)
#ifndef RMT_VECTOR_TODO
#define RMT_VECTOR_TODO
namespace rmt {
inline float Sqrt(float x) { return sqrtf(x); }
inline float Abs(float x) {
    int i = *(int*)&x & 0x7FFFFFFF;
    return *(float*)&i;
}
class Vector {
public:
    Vector() {}
    Vector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    Vector operator-(const Vector& v) const { return Vector(x - v.x, y - v.y, z - v.z); }
    void Sub(const Vector& a, const Vector& b) {
        x = a.x - b.x;
        y = a.y - b.y;
        z = a.z - b.z;
    }
    float MagnitudeSqr() const { return x * x + y * y + z * z; }
    float Magnitude() const { return Sqrt(MagnitudeSqr()); }
    float x, y, z;
};
}
#endif
#ifndef RMT_MATRIX_TODO
#define RMT_MATRIX_TODO
namespace rmt {
class Matrix {
public:
    Matrix() {}
    float m[4][4];
};
}
#endif
// end TODO(header)

// TODO(header): the car's physics object (PhObj; only the slots used by the AI)
class VehiclePhysics {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual rmt::Matrix* GetTransform();         // 0x1C
    virtual void vf20();
    virtual void vf24();
    virtual void GetTransform(rmt::Matrix* out); // 0x28

    unsigned char m_pad4[0xAC];
    rmt::Vector m_velocity; // 0xB0
};
// end TODO(header)

// TODO(header): Vehicle (game/Vehicle_2.cpp; vtable __vt__7Vehicle 0x80216410, size 0x3CC)
#ifndef GAME_VEHICLE_AI_TODO
#define GAME_VEHICLE_AI_TODO
class Player;
class Vehicle : public EventListener {
public:
    virtual ~Vehicle();                                                  // 0x800B23D4
    virtual void HandleEvent(int id, void* data, unsigned int userData); // 0x800B1A0C
    virtual bool IsDriveable() { return true; }                          // 0x10 (weak 0x800AA090)
    virtual int vf14();                                                  // 0x14 (0x800B4F34)

    int GetPlayerIndex() { return m_player; }
    VehiclePhysics* GetPhysics() { return m_physics; }

    unsigned char m_pad8[0x84];
    float m_unk8C;             // 0x8C
    unsigned char m_pad90[0x84];
    int m_player;              // 0x114
    unsigned char m_pad118[0x8];
    void* m_unk120;            // 0x120
    Player* m_owner;           // 0x124
    VehiclePhysics* m_physics; // 0x128
    unsigned char m_pad12C[0x2A0];
};
extern "C" void fn_800B29B4(Vehicle* self, rmt::Vector* position); // GetPosition
extern "C" float fn_800B4EA0(Vehicle* self);                         // speed
extern "C" float fn_800B2614(Vehicle* self);                         // ride height
extern "C" void fn_800B2950(Vehicle* self, rmt::Vector* position, float heading); // Place
extern "C" void fn_800B2A08(Vehicle* self, rmt::Vector* out);
#endif
// end TODO(header)

// TODO(header): radcore ref-counted interface (IRefCount: 0x8 AddRef, 0xC Release)
#ifndef RADCORE_IREFCOUNT_AI_TODO
#define RADCORE_IREFCOUNT_AI_TODO
class IAiRefCount {
public:
    virtual void AddRef();  // 0x8
    virtual void Release(); // 0xC
};
#endif
// end TODO(header)

class DriverAi;

// vtable __vt__9AiVehicle 0x80216A8C
class AiVehicle : public Vehicle {
public:
    virtual ~AiVehicle();
    virtual void HandleEvent(int id, void* data, unsigned int userData);
    virtual bool IsDriveable();
    virtual int vf14() { return 0x13F0; }

    bool IsVisible(); // 0x800B9924: inside the view of any human player's camera

    float m_unk3CC;        // 0x3CC
    float m_unk3D0;        // 0x3D0
    float m_unk3D4;        // 0x3D4 arrival-time threshold
    float m_unk3D8;        // 0x3D8 pursuit force scale
    DriverAi* m_driver;    // 0x3DC
    IAiRefCount* m_unk3E0; // 0x3E0
    bool m_counted;        // 0x3E4
};

#endif
