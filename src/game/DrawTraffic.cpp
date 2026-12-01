// UNIT-NOTE: the provisional unit DrawTraffic.cpp (0x80052A8C-0x80053894) is two TUs:
//   * the DrawPassenger TU, .text 0x80052A8C-0x80053090: DrawPassenger::Display, the non-weak
//     ~DrawPassenger, its __sinit (0x80052FCC) and the weak MSL sqrtf (0x80053020);
//   * the DrawTraffic TU, .text 0x80053090-0x800538F0: DrawTraffic::Display and the traffic /
//     lane drawing helpers, its __sinit (0x80053858) and the weak implicit ~DrawTraffic
//     (0x80053894, the provisional unit DrawTraffic_2.cpp).
// Both are reproduced here. Only the DrawPassenger TU's file statics are, so the single __sinit
// compiled from this file matches 0x80052FCC; the DrawTraffic TU's __sinit (0x80053858, its own
// copies of the header statics) shows as missing.
#include "game/DrawPassenger.h"
#include "game/DrawTraffic.h"
#include "game/CGameSettings.h"

// TODO(header): MSL math.h sqrtf (the inline copy every TU using it gets as a weak function;
// its body follows DrawPassenger::Display, which calls it out of line)
extern "C" inline float sqrtf(float x);
// end TODO(header)

// TODO(header): rmt::Vector / rmt::Matrix / rmt::Box / rmt::Sphere (radmath)
#ifndef RMT_VECTOR_TODO
#define RMT_VECTOR_TODO
namespace rmt {
class Vector {
public:
    Vector() {}
    Vector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float x, y, z;
};
}
#endif
// (the Vector members DrawPassenger uses)
inline void VectorSub(rmt::Vector& a, const rmt::Vector& b) {
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
}
inline float VectorMagnitudeSqr(const rmt::Vector& a) { return a.x * a.x + a.y * a.y + a.z * a.z; }
inline float VectorMagnitude(const rmt::Vector& a) { return sqrtf(VectorMagnitudeSqr(a)); }
extern "C" void fn_801A1F58(void* m); // rmt::Matrix::Identity
namespace rmt {
class Matrix {
public:
    Matrix() {}
    void Identity() { fn_801A1F58(this); }
    Vector& Row(int i) { return *(Vector*)m[i]; }
    float m[4][4];
};
class Box {
public:
    Vector low;  // 0x0
    Vector high; // 0xC
};
class Sphere {
public:
    Sphere() {}
    Sphere(const Vector& c, float r) : centre(c), radius(r) {}
    Vector centre; // 0x0
    float radius;  // 0xC
};
}
// end TODO(header)

// TODO(header): pure3d (tDrawable, context, matrix stack, pddi render context, camera)
class tDrawable {
public:
    virtual ~tDrawable();
    virtual void Display();                            // +0xC
    virtual void vf10();
    virtual void vf14();
    virtual void GetBoundingBox(rmt::Box* box);        // +0x18
    virtual void GetBoundingSphere(rmt::Sphere* s);    // +0x1C
};

class tMatrixStack {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void Push();                          // +0x14
    virtual void Pop();                           // +0x18
    virtual void Multiply(const rmt::Matrix& m);  // +0x1C
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void Translate(const rmt::Vector& v); // +0x34
};

class pddiRenderContext {
public:
#define PDDI_VF(n) virtual void vf##n();
    PDDI_VF(08) PDDI_VF(0C) PDDI_VF(10) PDDI_VF(14) PDDI_VF(18) PDDI_VF(1C) PDDI_VF(20) PDDI_VF(24)
    PDDI_VF(28) PDDI_VF(2C) PDDI_VF(30) PDDI_VF(34) PDDI_VF(38) PDDI_VF(3C) PDDI_VF(40) PDDI_VF(44)
    PDDI_VF(48) PDDI_VF(4C) PDDI_VF(50) PDDI_VF(54) PDDI_VF(58) PDDI_VF(5C) PDDI_VF(60) PDDI_VF(64)
    PDDI_VF(68) PDDI_VF(6C) PDDI_VF(70) PDDI_VF(74) PDDI_VF(78) PDDI_VF(7C) PDDI_VF(80) PDDI_VF(84)
    PDDI_VF(88) PDDI_VF(8C) PDDI_VF(90) PDDI_VF(94) PDDI_VF(98) PDDI_VF(9C) PDDI_VF(A0) PDDI_VF(A4)
    PDDI_VF(A8) PDDI_VF(AC) PDDI_VF(B0) PDDI_VF(B4) PDDI_VF(B8) PDDI_VF(BC) PDDI_VF(C0) PDDI_VF(C4)
    PDDI_VF(C8) PDDI_VF(CC)
    virtual void vfD0(int value);  // +0xD0
    virtual int vfD4();            // +0xD4
    PDDI_VF(D8) PDDI_VF(DC) PDDI_VF(E0) PDDI_VF(E4) PDDI_VF(E8) PDDI_VF(EC)
    PDDI_VF(F0) PDDI_VF(F4) PDDI_VF(F8) PDDI_VF(FC) PDDI_VF(100) PDDI_VF(104) PDDI_VF(108)
    PDDI_VF(10C) PDDI_VF(110) PDDI_VF(114) PDDI_VF(118) PDDI_VF(11C) PDDI_VF(120) PDDI_VF(124)
    PDDI_VF(128) PDDI_VF(12C) PDDI_VF(130) PDDI_VF(134) PDDI_VF(138) PDDI_VF(13C) PDDI_VF(140)
    PDDI_VF(144)
#undef PDDI_VF
    virtual void SetZWrite(bool enable); // +0x148
    virtual bool GetZWrite();            // +0x14C
};

struct tContextData {
    void* m_inventory;                  // 0x0
    unsigned char m_pad4[0xE8];
    pddiRenderContext* m_renderContext; // 0xEC
};
struct tContext {
    tContextData* m_data; // 0x0
};
extern "C" tContext* fn_801402F0();                             // p3d context
extern "C" tMatrixStack* fn_80143198(tContextData* ctx, int i); // matrix stack accessor

inline tMatrixStack* p3dStack() { return fn_80143198(fn_801402F0()->m_data, 0); }
inline pddiRenderContext* p3dPddi() { return fn_801402F0()->m_data->m_renderContext; }

// the camera returned by fn_80018C18
class tCamera {
public:
#define CAM_VF(n) virtual void vf##n();
    CAM_VF(08) CAM_VF(0C) CAM_VF(10) CAM_VF(14) CAM_VF(18)
    virtual void SetFarPlane(float f);   // +0x1C
    virtual float GetFarPlane();         // +0x20
    CAM_VF(24) CAM_VF(28) CAM_VF(2C) CAM_VF(30) CAM_VF(34) CAM_VF(38) CAM_VF(3C) CAM_VF(40)
#undef CAM_VF
    virtual bool PointVisible(const rmt::Vector& p);                    // +0x44
    virtual bool SphereVisible(const rmt::Vector& centre, float radius); // +0x48

    bool SphereVisible(const rmt::Sphere& s) { return SphereVisible(s.centre, s.radius); }
};
extern "C" void fn_801558CC(tCamera* camera, rmt::Vector* position); // tCamera::GetPosition
// end TODO(header)

// TODO(header): the game vehicle (class unknown; only the members used here)
class VehicleShadowGeometry;
class VehicleUnkDrawable {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C(); // +0x1C
};
class Vehicle {
public:
#define VEH_VF(n) virtual void vf##n();
    VEH_VF(08) VEH_VF(0C) VEH_VF(10) VEH_VF(14)
    virtual const rmt::Vector* GetPosition(); // +0x18
    VEH_VF(1C) VEH_VF(20) VEH_VF(24) VEH_VF(28) VEH_VF(2C) VEH_VF(30) VEH_VF(34) VEH_VF(38)
    VEH_VF(3C) VEH_VF(40) VEH_VF(44) VEH_VF(48) VEH_VF(4C) VEH_VF(50) VEH_VF(54) VEH_VF(58)
    VEH_VF(5C) VEH_VF(60) VEH_VF(64) VEH_VF(68) VEH_VF(6C) VEH_VF(70) VEH_VF(74)
#undef VEH_VF
    virtual void SetCameraDistance(float distance); // +0x78
    virtual float GetPassengerHeight();             // +0x7C

    struct Unk18 {
        unsigned char m_pad0[0x3C];
        VehicleUnkDrawable* m_unk3C;         // 0x3C
    };
    struct ShadowInfo {
        unsigned char m_pad0[0x4];
        VehicleShadowGeometry* m_geometry;   // 0x4
    };

    unsigned char m_pad4[0x10];
    tDrawable* m_drawable;                   // 0x14
    Unk18* m_unk18;                          // 0x18
    unsigned char m_pad1C[0x8C];
    unsigned int m_type;                     // 0xA8
    unsigned char m_padAC[0x2D];
    bool m_visible;                          // 0xD9
    unsigned char m_padDA[0x43];
    bool m_onGround;                         // 0x11D
    unsigned char m_pad11E[0x34];
    bool m_unk152;                           // 0x152
    unsigned char m_pad153[0x15];
    bool m_unk168;                           // 0x168
    unsigned char m_pad169[0xF];
    Vehicle* m_next;                         // 0x178
    unsigned char m_pad17C[0x4];
    ShadowInfo* m_shadow;                    // 0x180
};
extern "C" const rmt::Matrix* fn_8008B434(Vehicle* vehicle); // vehicle transform
inline rmt::Matrix GetVehicleTransform(Vehicle* vehicle) { return *fn_8008B434(vehicle); }
extern "C" void fn_80081154(Vehicle* vehicle);
extern "C" void fn_80081448(Vehicle* vehicle);
extern "C" bool fn_8008BE98(Vehicle* vehicle);
extern "C" void fn_8013DBD4(VehicleUnkDrawable* drawable);
// end TODO(header)

// TODO(header): TripManager (lbl_8026A434); only the calls made here
struct TripUnk {
    unsigned char m_pad0[0x10];
    void* m_unk10; // 0x10
};
class TripManager {
public:
    Vehicle* fn_8009A1BC(); // 0x8009A1BC
    TripUnk* fn_8009A200(); // 0x8009A200

    unsigned char m_pad0[0x84];
};
extern "C" TripManager lbl_8026A434;
extern "C" bool fn_800A3374(void* p);
// end TODO(header)

// TODO(header): ground height query (lbl_8026A92C) and the shadow renderers
struct GroundQuery;
extern "C" GroundQuery lbl_8026A92C;
extern "C" void fn_8005CF48(GroundQuery* q, void* owner, float* height, rmt::Vector* normal,
                            int flags, float x, float z);
extern "C" int lbl_802A9184;
extern "C" void fn_800BE434(rmt::Matrix m, int texture, rmt::Vector normal, int flags,
                            float height);
class CPrimGroupShadow {
public:
    unsigned char m_pad0[0x24];
    float m_height; // 0x24
};
extern "C" void fn_800BCD6C(CPrimGroupShadow* shadow, rmt::Vector position);
extern "C" void fn_8005BB64(VehicleShadowGeometry* geometry, CPrimGroupShadow* shadow);
extern "C" void fn_8005BE38(VehicleShadowGeometry* geometry);
// end TODO(header)

// ---------------------------------------------------------------------------------------------
// The DrawPassenger TU
// ---------------------------------------------------------------------------------------------

static rmt::Vector s_unkVectorDP(4.3f, 1.4f, -9.08f);

// Header-level statics seen in many game TUs (each TU has its own copy).
// TODO(header): unknown 8-byte type whose constructor sets its first word to -1
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id;     // 0x0
    int m_unk4;   // 0x4
};
// end TODO(header)
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2(0.0f, 0.0f, 0.0f);

// This TU never fuses multiply-adds (the project default is -fp_contract on).
#pragma fp_contract off
// 0x80052A8C
// NONMATCHING: stack frame 0xF0 vs 0x190 (0xA0 of unidentified inline temporaries below the by-value argument copies); code and registers otherwise match
void DrawPassenger::Display() {
    if (!m_vehicle->m_visible) {
        return;
    }
    Vehicle* current = lbl_8026A434.fn_8009A1BC();
    if (current && current == m_vehicle) {
        TripUnk* unk = lbl_8026A434.fn_8009A200();
        if (unk != 0 && !fn_800A3374(unk->m_unk10)) {
            fn_80081154(current);
            return;
        }
    }

    tCamera* camera = (tCamera*)fn_80018C18();
    rmt::Vector position = *m_vehicle->GetPosition();
    rmt::Vector delta;
    fn_801558CC(camera, &delta);
    VectorSub(delta, position);
    float distance = VectorMagnitude(delta);

    float farPlane = camera->GetFarPlane();
    camera->SetFarPlane(200.0f);
    if (current == m_vehicle || m_vehicle->m_unk152 || camera->PointVisible(position)) {
        bool noShadow = m_vehicle->m_unk168 || m_vehicle->m_type == 14;
        if (!noShadow && distance < 50.0f) {
            rmt::Matrix m;
            m.Identity();
            m.m[3][0] = position.x;
            m.m[3][2] = position.z;
            float height;
            rmt::Vector normal;
            fn_8005CF48(&lbl_8026A92C, this, &height, &normal, 0, m.m[3][0], m.m[3][2]);
            fn_800BE434(m, lbl_802A9184, normal, 0, height);
        }

        p3dStack()->Push();
        p3dStack()->Multiply(*fn_8008B434(m_vehicle));
        p3dStack()->Translate(rmt::Vector(0.0f, m_vehicle->GetPassengerHeight(), 0.0f));
        fn_80081154(m_vehicle);
        fn_80081448(m_vehicle);
        m_vehicle->SetCameraDistance(distance);

        bool zWrite = p3dPddi()->GetZWrite();
        int unkD4 = p3dPddi()->vfD4();
        if (lbl_80269DA4.fn_80017A8C(0x100)) {
            p3dPddi()->vfD0(1);
        }
        p3dPddi()->SetZWrite(false);
        m_vehicle->m_drawable->Display();
        p3dPddi()->SetZWrite(zWrite);
        if (lbl_80269DA4.fn_80017A8C(0x100)) {
            p3dPddi()->vfD0(unkD4);
        }
        p3dStack()->Pop();
    }
    camera->SetFarPlane(farPlane);
}

// TODO(header): MSL math.h sqrtf body
extern "C" {
inline float sqrtf(float x) {
    static const double _half = .5;
    static const double _three = 3.0;
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
}
// end TODO(header)
#pragma fp_contract reset

// 0x80052F70
DrawPassenger::~DrawPassenger() {}

// @rename 0x80052FCC __sinit_DrawTraffic_cpp
// @rename 0x80053020 sqrtf

// ---------------------------------------------------------------------------------------------
// The DrawTraffic TU
// ---------------------------------------------------------------------------------------------

// TODO(header): traffic lanes (LaneManager lbl_8026ABDC, TrafficManager lbl_8026ABF0)
class Lane {
public:
    void fn_800531D0(CPrimGroupShadow* shadow);
    void fn_80053540();

    unsigned char m_pad0[0x48];
    Vehicle* m_traffic; // 0x48 (circular list through Vehicle::m_next)
};
class LaneManager {
public:
    void fn_80053170(CPrimGroupShadow* shadow);
    void fn_800534D0();

    unsigned char m_pad0[0x4];
    Lane** m_lanes; // 0x4
    unsigned char m_pad8[0xC];
};
class TrafficManager {
public:
    void fn_800530C0(CPrimGroupShadow* shadow);
    void fn_800534A8();

    unsigned char m_pad0[0x10];
};
extern "C" LaneManager lbl_8026ABDC;
extern "C" TrafficManager lbl_8026ABF0;
extern "C" unsigned int lbl_802A9224; // the last lane index
inline unsigned int GetNumLanes() { return lbl_802A9224 + 1; }
// end TODO(header)

static tCamera* s_camera;
static bool s_zWrite;

// 0x80053090
void DrawTraffic::Display() {
    s_camera = (tCamera*)fn_80018C18();
    lbl_8026ABF0.fn_800534A8();
}

// 0x800530C0
void TrafficManager::fn_800530C0(CPrimGroupShadow* shadow) {
    s_camera = (tCamera*)fn_80018C18();
    static float s_shadowFarPlane = 120.0f;
    float farPlane = s_camera->GetFarPlane();
    s_camera->SetFarPlane(s_shadowFarPlane);
    lbl_8026ABDC.fn_80053170(shadow);
    s_camera->SetFarPlane(farPlane);
}

// 0x80053170
// NONMATCHING: loop counter/limit/offset registers rotated (i r29 vs r30, count r31 vs r29); frame and code otherwise match
void LaneManager::fn_80053170(CPrimGroupShadow* shadow) {
    unsigned int count = GetNumLanes();
    for (unsigned int i = 0; i < count; i++) {
        m_lanes[i]->fn_800531D0(shadow);
    }
}

// 0x800531D0
// NONMATCHING: locals sit 8 bytes higher / the by-value Vector copy 0x38 lower than in the target (frame size matches)
void Lane::fn_800531D0(CPrimGroupShadow* shadow) {
    Vehicle* vehicle = m_traffic;
    if (!vehicle) {
        return;
    }
    bool first = true;
    while (first || (vehicle != m_traffic && vehicle != 0)) {
        if (!vehicle->m_shadow) {
            continue;
        }
        rmt::Sphere sphere;
        rmt::Matrix m = GetVehicleTransform(vehicle);
        sphere.radius = 5.0f;
        sphere.centre.x = m.m[3][0];
        sphere.centre.y = m.m[3][1];
        sphere.centre.z = m.m[3][2];
        if (s_camera->SphereVisible(sphere.centre, sphere.radius)) {
            rmt::Box box;
            bool draw = false;
            vehicle->m_drawable->GetBoundingBox(&box);
            if (vehicle->m_onGround) {
                float height;
                rmt::Vector normal;
                fn_8005CF48(&lbl_8026A92C, this, &height, &normal, 0, m.m[3][0], m.m[3][2]);
                float above = m.m[3][1] - height;
                if (above < 3.5f) {
                    float y = 1.0f + (box.high.y + above);
                    if (y <= 12.0f) {
                        shadow->m_height = y;
                        draw = true;
                    }
                }
            } else {
                draw = true;
                shadow->m_height = 1.0f + box.high.y;
            }
            if (draw) {
                p3dStack()->Push();
                p3dStack()->Multiply(m);
                fn_8005BB64(vehicle->m_shadow->m_geometry, shadow);
                rmt::Vector position = sphere.centre;
                position.y = 0.0f;
                fn_800BCD6C(shadow, position);
                fn_8005BE38(vehicle->m_shadow->m_geometry);
                p3dStack()->Pop();
            }
        }
        vehicle = vehicle->m_next;
        first = false;
    }
}

// 0x800534A8
void TrafficManager::fn_800534A8() {
    lbl_8026ABDC.fn_800534D0();
}

// 0x800534D0
// NONMATCHING: same register rotation as 0x80053170, and r29/r28 saved before the loop setup instead of interleaved
void LaneManager::fn_800534D0() {
    unsigned int count = GetNumLanes();
    for (unsigned int i = 0; i < count; i++) {
        m_lanes[i]->fn_80053540();
    }
}

// 0x80053540
// NONMATCHING: stack frame 0xC8 vs 0xF0; this/vehicle/settings registers rotated (r30/r31/r29 vs r29/r30/r31)
void Lane::fn_80053540() {
    Vehicle* vehicle = m_traffic;
    if (!vehicle) {
        return;
    }
    bool first = true;
    s_zWrite = p3dPddi()->GetZWrite();
    p3dPddi()->SetZWrite(false);
    while (first || (vehicle != m_traffic && vehicle != 0)) {
        rmt::Sphere sphere;
        vehicle->m_drawable->GetBoundingSphere(&sphere);
        rmt::Vector centre;
        centre.x = sphere.centre.x;
        centre.y = sphere.centre.y;
        centre.z = sphere.centre.z;
        rmt::Matrix m = GetVehicleTransform(vehicle);
        centre.x = m.m[3][0];
        centre.y = m.m[3][1];
        centre.z = m.m[3][2];
        float farPlane = s_camera->GetFarPlane();
        s_camera->SetFarPlane(200.0f);
        if (s_camera->SphereVisible(centre, 3.0f + sphere.radius)) {
            VehicleUnkDrawable* extra;
            if (lbl_80269DA4.fn_80017A8C(0x8000000) && fn_8008BE98(vehicle) &&
                (extra = vehicle->m_unk18->m_unk3C) != 0) {
                extra->vf1C();
                fn_8013DBD4(extra);
            }
            p3dStack()->Push();
            p3dStack()->Multiply(*fn_8008B434(vehicle));
            vehicle->m_drawable->Display();
            p3dStack()->Pop();
        }
        s_camera->SetFarPlane(farPlane);
        vehicle = vehicle->m_next;
        first = false;
    }
    p3dPddi()->SetZWrite(s_zWrite);
}

// (merged from game/DrawTraffic_2.cpp)
// @rename 0x80053894 __dt__11DrawTrafficFv
