// The DrawTrigger TU: .text 0x800538F0-0x8005460C, .data 0x8020C568-0x8020C788.
// UNIT-NOTE: the TU ends with three weak in-class virtuals of TriggerLocator emitted after the
// __sinit (0x800545F8, 0x80054600, 0x80054604: they sit at the start of the provisional unit
// GeoSorter.cpp; TriggerLocator is not decompiled yet, so they are not reproduced here). The tSafeEntityCaster vtables and
// the tSafeEntityCasterBase ctor it calls are the weak copies kept from the CGuiHudTimer TU.
#include "game/DrawTrigger.h"
#include "game/GameLoopInfo.h"

// TODO(header): rmt::Vector / rmt::Matrix / rmt::Sphere (radmath)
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
namespace rmt {
class Matrix;
}
extern "C" void fn_801A1F58(rmt::Matrix* m);                                       // Identity
extern "C" void fn_801A1FE4(rmt::Matrix* m);
extern "C" void fn_801A24CC(rmt::Matrix* m, const rmt::Vector* v);                 // FillTranslate
extern "C" void fn_801A24E8(rmt::Matrix* m, float x, float y, float z);           // FillScale
extern "C" void fn_801A3D30(rmt::Matrix* out, const rmt::Matrix* a, const rmt::Matrix* b); // Mult
namespace rmt {
class Matrix {
public:
    Matrix() {}
    void Identity() { fn_801A1F58(this); }
    void FillScale(float x, float y, float z) { fn_801A24E8(this, x, y, z); }
    void FillTranslate(const Vector& v) { fn_801A24CC(this, &v); }
    void Mult(const Matrix& b) {
        Matrix t;
        fn_801A3D30(&t, this, &b);
        *this = t;
    }
    Vector& Row(int i) { return *(Vector*)m[i]; }
    float m[4][4];
};
class Sphere {
public:
    Sphere(const Vector& c, float r) : centre(c), radius(r) {}
    Vector centre; // 0x0
    float radius;  // 0xC
};
}
// end TODO(header)

// TODO(header): pure3d (tRefCounted, tDrawable, tFrameController, Scenegraph, inventory, context,
// camera, matrix stack, pddi render context)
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
class tEntity : public tRefCounted {};
class tDrawable : public tEntity {
public:
    virtual void Display(); // +0xC
};
class tFrameController : public tEntity {
public:
    virtual void Advance(float deltaTime, bool update); // +0xC
    virtual void vf10();
    virtual void vf14();
    virtual void SetFrame(float frame);                 // +0x18
};
class tMultiController : public tFrameController {};
namespace Scenegraph {
class Scenegraph : public tDrawable {};
class Transform : public tRefCounted {
public:
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual const rmt::Matrix& GetTransform(); // +0x20
};
}
extern "C" Scenegraph::Transform* fn_801909CC(Scenegraph::Scenegraph* graph, const char* name); // find node
extern "C" void fn_80191798(Scenegraph::Transform* node, const rmt::Matrix* m);            // set transform

extern "C" unsigned long long fn_80146F38(const char* name); // tName::MakeUID

class tSafeEntityCasterBase {
public:
    tSafeEntityCasterBase();
    virtual void* Cast(tEntity* entity) = 0;
};

template <class T>
class tSafeEntityCaster : public tSafeEntityCasterBase {
public:
    virtual void* Cast(tEntity* entity) { return dynamic_cast<T*>(entity); }
};

class tInventory {
public:
    virtual void vf08();
    virtual void* Find(tSafeEntityCasterBase* caster, unsigned long long uid); // +0xC

    template <class T>
    T* Find(const char* name) {
        return FindUID<T>(fn_80146F38(name));
    }
    template <class T>
    T* FindUID(unsigned long long uid) {
        tSafeEntityCaster<T> caster;
        return (T*)Find(&caster, uid);
    }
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
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void Scale(float s);                  // +0x44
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
    virtual void SetColourWrite(bool enable); // +0xF0
    PDDI_VF(F4) PDDI_VF(F8) PDDI_VF(FC) PDDI_VF(100) PDDI_VF(104) PDDI_VF(108) PDDI_VF(10C)
    PDDI_VF(110) PDDI_VF(114) PDDI_VF(118) PDDI_VF(11C) PDDI_VF(120) PDDI_VF(124) PDDI_VF(128)
    PDDI_VF(12C) PDDI_VF(130) PDDI_VF(134) PDDI_VF(138) PDDI_VF(13C) PDDI_VF(140) PDDI_VF(144)
#undef PDDI_VF
    virtual void SetZWrite(bool enable); // +0x148
    virtual bool GetZWrite();            // +0x14C
};

struct tContextData {
    tInventory* m_inventory;            // 0x0
    unsigned char m_pad4[0xE8];
    pddiRenderContext* m_renderContext; // 0xEC
};
struct tContext {
    tContextData* m_data; // 0x0
};
extern "C" tContext* fn_801402F0();                                 // p3d context
extern "C" tMatrixStack* fn_80143198(tContextData* ctx, int i);     // matrix stack accessor

template <class T>
inline T* p3dFind(const char* name) {
    return fn_801402F0()->m_data->m_inventory->Find<T>(name);
}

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
// end TODO(header)

// TODO(header): the object a DrawTrigger draws the zone for (class unknown)
class DrawTriggerAnim {
public:
    virtual void vf08();
    virtual unsigned int GetFlags();         // +0xC
    virtual void Update(unsigned int dt);    // +0x10
    virtual unsigned int GetFrame();         // +0x14
};
class DrawTriggerTarget {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int GetType();                   // +0x18 0 = drop-off / pick-up, 1 = mission

    unsigned char m_pad4[0xC];
    DrawTriggerAnim* m_anim;                 // 0x10
    unsigned char m_pad14[0xC];
    rmt::Vector m_position;                  // 0x20
    float m_radius;                          // 0x2C
    unsigned char m_pad30[0x20];
    rmt::Vector m_scale;                     // 0x50
    rmt::Matrix m_orientation;               // 0x5C
};
// end TODO(header)

extern "C" GameLoop lbl_80269D14;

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

// 0x800538F0
DrawTrigger::DrawTrigger()
    : m_dropZone(0), m_dropZoneNode(0), m_dropZoneBeam(0), m_dropZoneController(0), m_pickupZone(0),
      m_pickupZoneController(0), m_missionZone(0), m_missionZoneController(0), m_loaded(false) {}

// 0x80053934
DrawTrigger::~DrawTrigger() {
    Unload();
}

// 0x800539A8
// NONMATCHING: stack frame 0x140 vs 0x170 (missing inline temporaries in the p3dFind/caster chain); code otherwise matches
void DrawTrigger::Load() {
    m_dropZone = p3dFind<Scenegraph::Scenegraph>("dropZoneT");
    if (!m_dropZone) {
        return;
    }
    m_dropZone->AddRef();
    m_dropZoneNode = fn_801909CC(m_dropZone, "dropzone");
    if (!m_dropZoneNode) {
        return;
    }
    m_dropZoneNode->AddRef();
    m_dropZoneBeam = fn_801909CC(m_dropZone, "dzBeam");
    if (!m_dropZoneBeam) {
        return;
    }
    m_dropZoneBeam->AddRef();
    m_dropZoneController = p3dFind<tMultiController>("dropZoneController");
    if (!m_dropZoneController) {
        return;
    }
    m_dropZoneController->AddRef();
    m_pickupZone = p3dFind<Scenegraph::Scenegraph>("pickupzone");
    if (!m_pickupZone) {
        return;
    }
    m_pickupZone->AddRef();
    m_pickupZoneController = p3dFind<tMultiController>("pickZoneController");
    if (!m_pickupZoneController) {
        return;
    }
    m_pickupZoneController->AddRef();
    m_missionZone = p3dFind<Scenegraph::Scenegraph>("missionZone");
    if (!m_missionZone) {
        return;
    }
    m_missionZone->AddRef();
    m_missionZoneController = p3dFind<tMultiController>("missionZoneController");
    if (!m_pickupZoneController) { // sic: checks the pick-up controller again
        return;
    }
    m_missionZoneController->AddRef();
    m_loaded = true;
}

// 0x80053C9C
void DrawTrigger::Unload() {
    if (m_dropZone) {
        fn_8015A4C0(m_dropZone);
        m_dropZone = 0;
    }
    if (m_dropZoneNode) {
        fn_8015A4C0(m_dropZoneNode);
        m_dropZoneNode = 0;
    }
    if (m_dropZoneBeam) {
        fn_8015A4C0(m_dropZoneBeam);
        m_dropZoneBeam = 0;
    }
    if (m_dropZoneController) {
        fn_8015A4C0(m_dropZoneController);
        m_dropZoneController = 0;
    }
    if (m_pickupZone) {
        fn_8015A4C0(m_pickupZone);
        m_pickupZone = 0;
    }
    if (m_pickupZoneController) {
        fn_8015A4C0(m_pickupZoneController);
        m_pickupZoneController = 0;
    }
    if (m_missionZone) {
        fn_8015A4C0(m_missionZone);
        m_missionZone = 0;
    }
    if (m_missionZoneController) {
        fn_8015A4C0(m_missionZoneController);
        m_missionZoneController = 0;
    }
}

// 0x80053D84
// NONMATCHING: stack frame 0x1F0 vs 0x308, register allocation r28-r31 rotated, Sphere temp built in different order
void DrawTrigger::Display() {
    float frame = 0.0f;
    if (!m_target || !m_loaded) {
        return;
    }
    DrawTriggerAnim* anim = m_target->m_anim;
    if (!anim) {
        return;
    }
    if (anim->GetFlags() & 0x20 | 0x4021010) {
        if (lbl_80269D14.GetState() != 0x40) {
            anim->Update(lbl_80269D14.GetDelta());
        }
        frame = anim->GetFrame();
    }
    switch (m_target->GetType()) {
    case 0: {
        Scenegraph::Scenegraph* zone;
        tMultiController* controller;
        if (anim->GetFlags() & 0x21010) {
            zone = m_pickupZone;
            controller = m_pickupZoneController;
        } else {
            zone = m_missionZone;
            controller = m_missionZoneController;
        }
        tCamera* camera = (tCamera*)fn_80018C18();
        float farPlane = camera->GetFarPlane();
        camera->SetFarPlane(300.0f);
        rmt::Vector centre = m_target->m_position;
        rmt::Sphere sphere(centre, m_target->m_radius);
        if (camera->SphereVisible(sphere)) {
            controller->SetFrame(0.0f);
            controller->Advance(frame, true);
            fn_80143198(fn_801402F0()->m_data, 0)->Push();
            fn_80143198(fn_801402F0()->m_data, 0)->Translate(centre);
            fn_80143198(fn_801402F0()->m_data, 0)->Scale(sphere.radius);
            bool zwrite = fn_801402F0()->m_data->m_renderContext->GetZWrite();
            fn_801402F0()->m_data->m_renderContext->SetZWrite(false);
            fn_801402F0()->m_data->m_renderContext->SetColourWrite(false);
            zone->Display();
            fn_801402F0()->m_data->m_renderContext->SetColourWrite(true);
            fn_801402F0()->m_data->m_renderContext->SetZWrite(zwrite);
            fn_80143198(fn_801402F0()->m_data, 0)->Pop();
        }
        camera->SetFarPlane(farPlane);
        break;
    }
    case 1: {
        DrawTriggerTarget* target = m_target;
        tCamera* camera = (tCamera*)fn_80018C18();
        float farPlane = camera->GetFarPlane();
        camera->SetFarPlane(600.0f);
        if (camera->SphereVisible(rmt::Sphere(target->m_position, 15.0f))) {
            m_dropZoneController->SetFrame(0.0f);
            m_dropZoneController->Advance(frame, true);
            fn_80143198(fn_801402F0()->m_data, 0)->Push();
            fn_80143198(fn_801402F0()->m_data, 0)->Translate(target->m_position);
            rmt::Matrix transform;
            transform.Identity();
            rmt::Matrix scale;
            scale.Identity();
            scale.FillScale(2.0f * target->m_scale.x, 2.0f * target->m_scale.y, 2.0f * target->m_scale.z);
            transform.Mult(scale);
            rmt::Matrix orientation = target->m_orientation;
            fn_801A1FE4(&orientation);
            transform.Mult(orientation);
            fn_80191798(m_dropZoneNode, &transform);
            rmt::Vector beamPos = transform.Row(3);
            beamPos.y += target->m_scale.y;
            rmt::Matrix beam = m_dropZoneBeam->GetTransform();
            beam.FillTranslate(beamPos);
            fn_80191798(m_dropZoneBeam, &beam);
            bool zwrite = fn_801402F0()->m_data->m_renderContext->GetZWrite();
            fn_801402F0()->m_data->m_renderContext->SetZWrite(false);
            fn_801402F0()->m_data->m_renderContext->SetColourWrite(false);
            m_dropZone->Display();
            fn_801402F0()->m_data->m_renderContext->SetColourWrite(true);
            fn_801402F0()->m_data->m_renderContext->SetZWrite(zwrite);
            fn_80143198(fn_801402F0()->m_data, 0)->Pop();
        }
        camera->SetFarPlane(farPlane);
        break;
    }
    }
}

// @rename 0x800545BC __sinit_DrawTrigger_cpp
