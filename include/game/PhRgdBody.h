#ifndef GAME_PHRGDBODY_H
#define GAME_PHRGDBODY_H

// PhRgdBody: the pure3d physics rigid body (PhParticle plus orientation, centre of mass,
// angular momentum and inertia tensors), size 0x188. One TU (src/game/PhRgdBody.cpp, provisional
// units game/PhRgdBody.cpp + game/PhRgdBodyState.cpp): .text 0x801348B8-0x80136414,
// .data 0x8024CC18-0x8024CE70, .sdata 0x802A5228-0x802A52B3 (incl. a 5.0f static),
// .sbss 0x802A9890 (one float static). Physics library: built with GC/1.2.5n.
// Include radmath with RMT_VECTOR_ASSIGN defined (every Vector copy in this TU is float-wise).

#include "radmath/vector.hpp"
#include "radmath/matrix.hpp"

class PhCollEl;
class PhRgdBodyState;

// TODO(header): rmt::Quaternion (radmath; w first; out-of-line code in game/pddiObject.cpp)
#ifndef RMT_QUATERNION_TODO
#define RMT_QUATERNION_TODO
namespace rmt {
class Quaternion {
public:
    float w, x, y, z;
};
} // namespace rmt
#endif
extern "C" void fn_801A2E08(rmt::Quaternion* q);                          // identity
extern "C" void fn_801A2E24(rmt::Quaternion* q, rmt::Quaternion* other);  // q = q * other
extern "C" void fn_801A2EE0(rmt::Quaternion* q);                          // normalise
extern "C" void fn_801A3084(rmt::Quaternion* q, rmt::Matrix* out);        // to rotation matrix
extern "C" void fn_801A3134(rmt::Quaternion* q, rmt::Matrix* m);          // from rotation matrix
// end TODO(header)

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

// TODO(header): PhSymMat (symmetric 3x3 matrix, game/PhSTreeObj.cpp; vtable 0x8024D3B4).
// Layout xx, xy, xz, yy, yz, zz (PhRgdBody reads the diagonal at 0x4/0x10/0x18).
#ifndef GAME_PHSYMMAT_TODO
#define GAME_PHSYMMAT_TODO
class PhSymMat {
public:
    PhSymMat();                         // 0x8013BE24
    virtual ~PhSymMat();                // 0x8013BE34
    float m_xx, m_xy, m_xz, m_yy, m_yz, m_zz; // 0x4
};
#endif
extern "C" void fn_8013BF48(PhSymMat* m, float s);                         // m *= s
extern "C" void fn_8013BF94(PhSymMat* m, const PhSymMat* src, float s);    // m = src * s
extern "C" void fn_8013BFE0(PhSymMat* m, rmt::Matrix* rot);                // m = rot^T m rot
extern "C" void fn_8013C1E8(PhSymMat* m, rmt::Vector* r);                  // m = r~ m r~^T style
extern "C" void fn_8013C35C(PhSymMat* m, rmt::Vector* v, rmt::Vector* out);// out = m * v
extern "C" void fn_8013C3F0(PhSymMat* out, PhSymMat* m);                   // out = inverse(m)
extern "C" void fn_8013C618(PhSymMat* m);                                  // identity
extern "C" void fn_8013C63C(PhSymMat* m);                                  // zero
// end TODO(header)

// TODO(header): PhUnits / iPhTime / PhTime (unit conversion; iPhTime ctor 0x8013F764,
// PhUnits dtor 0x8013F4xx). PhTime's dtor is inline (weak copy in this TU at 0x80134A3C).
#ifndef GAME_PHUNITS_TODO
#define GAME_PHUNITS_TODO
class PhUnits {
public:
    virtual ~PhUnits();
    virtual void vf0C() {}
};
#endif
class iPhTime : public PhUnits {
public:
    iPhTime(float t); // 0x8013F764
    virtual ~iPhTime() {}
    float Get() { return m_value; }
    float m_value; // 0x4
};
class PhTime : public iPhTime {
public:
    PhTime(float t) : iPhTime(t) {}
    virtual ~PhTime() {}
};
// end TODO(header)

// TODO(header): PhDynObjParam (refcounted dynamic parameters, size 0x14; AccessCounter base)
struct PhRgdDynParam {
    void* m_vtable;   // 0x0
    int m_count;      // 0x4
    float m_unk8;     // 0x8
    float m_unkC;     // 0xC (inertia scale)
    float GetUnkC() { return m_unkC; }
};
// end TODO(header)

// TODO(header): the PhBasicObj / PhObj / PhParticle family (game/PhParticle.cpp TU,
// .text 0x80132234-0x801348B8). Slots named after the existing global names where known.
class PhBasicObj : public tEntity {
public:
    virtual ~PhBasicObj();
    virtual PhBasicObj* Clone();                                        // 0x0C
    virtual void GetPosition(rmt::Vector* out);                         // 0x10
    virtual rmt::Vector* GetCentre();                                   // 0x14
    virtual rmt::Vector* GetPositionPtr();                              // 0x18
    virtual rmt::Matrix* GetTransform();                                // 0x1C
    virtual void Scale(float s);                                        // 0x20
    virtual void SetTransform(const rmt::Vector* pos, const rmt::Matrix* m); // 0x24
    virtual void vf28();                                                // 0x28
    virtual void vf2C();                                                // 0x2C
    virtual short GetType();                                            // 0x30
    virtual void vf34();                                                // 0x34
    virtual float GetMass();                                            // 0x38
    virtual void fn_8012C004(const rmt::Vector* point, PhSymMat* out, PhBasicObj* other); // 0x3C
    virtual bool fn_8012C028(const rmt::Vector* point, const rmt::Vector* impulse,
                             PhSymMat* mat, PhBasicObj* other);         // 0x40
    virtual void fn_8012C8EC(const rmt::Vector* point, rmt::Vector* out); // 0x44
    virtual void fn_8012C0C4(rmt::Vector* point, rmt::Vector* normal, PhBasicObj* other); // 0x48
    virtual void fn_8012C104();                                         // 0x4C
    virtual float vf50();                                               // 0x50
    virtual bool CanCollide(PhBasicObj* other);                         // 0x54
    virtual void SetParam(void* param);                                 // 0x58
    virtual int GetGroup();                                             // 0x5C
    virtual int GetGroup2();                                            // 0x60
    virtual void vf64();                                                // 0x64
    virtual void SetMode(int mode);                                     // 0x68
    virtual void SetCollEl(PhCollEl* el);                               // 0x6C
    virtual PhRgdBodyState* CreateState();                              // 0x70
    virtual void RestoreState(PhRgdBodyState* state);                   // 0x74
    virtual void vf78();                                                // 0x78
    virtual void Update(float dt);                                      // 0x7C
    virtual void SaveState(PhRgdBodyState* state);                      // 0x80

    PhBasicObj& operator=(const PhBasicObj& o);
    void fn_80133860(PhBasicObj* to);

    unsigned char m_pad10[0x1C];
    rmt::Vector m_position;   // 0x2C
    short m_type;             // 0x38
    short m_flags;            // 0x3A
    PhCollEl* m_collEl;       // 0x3C
    bool m_unk40;             // 0x40 (centre / bounds up to date)
    int m_unk44;              // 0x44
    void* m_param;            // 0x48
    bool m_unk4C;             // 0x4C (impulses applied this step)
    void* m_unk50;            // 0x50 (kept by Clone)
    int m_unk54;              // 0x54
};
extern "C" void fn_801332B8(PhBasicObj* obj); // update the bounds

// a PhUnits-like member with a vtable and no data: the implicit copy skips it
struct PhObjUnk9C {
    virtual ~PhObjUnk9C();
};

class PhObj : public PhBasicObj {
public:
    virtual void Translate2(const rmt::Vector* d, const rmt::Matrix* rot); // 0x84
    virtual void Translate(const rmt::Vector* d);                       // 0x88

    rmt::Matrix m_transform;  // 0x58
    float m_scale;            // 0x98
    PhObjUnk9C m_unk9C;       // 0x9C
    float m_invMass;          // 0xA0
    float m_mass;             // 0xA4
};

class PhParticle : public PhObj {
public:
    PhParticle(float a, float b); // 0x80133F54
    virtual ~PhParticle();        // 0x80134054
    virtual void vf8C();                              // 0x8C
    virtual void SetDynParam(PhRgdDynParam* param);   // 0x90
    virtual void AddForce(const rmt::Vector& f);      // 0x94
    virtual void vf98();                              // 0x98
    virtual void Integrate(float dt);                 // 0x9C

    void fn_80134274(PhBasicObj* to);

    float m_unkA8;            // 0xA8
    float m_unkAC;            // 0xAC
    rmt::Vector m_velocity;   // 0xB0
    PhRgdDynParam* m_dynParam; // 0xBC
    rmt::Vector m_impulse;    // 0xC0 (linear impulse of this step)
    rmt::Vector m_force;      // 0xCC
};
// end TODO(header)

// size 0x188, vtable 0x8024CD7C
class PhRgdBody : public PhParticle {
public:
    PhRgdBody(const rmt::Vector& centre, const PhSymMat& inertia, float a, float b);
    PhRgdBody(float a, float b);
    virtual ~PhRgdBody();
    virtual PhBasicObj* Clone();
    virtual void GetPosition(rmt::Vector* out);        // weak, 0x800786CC
    virtual rmt::Vector* GetCentre();                  // weak, 0x80082394
    virtual void Scale(float s);
    virtual void SetTransform(const rmt::Vector* pos, const rmt::Matrix* m);
    virtual float GetMass();                           // weak, 0x800B0D1C
    virtual void fn_8012C004(const rmt::Vector* point, PhSymMat* out, PhBasicObj* other);
    virtual bool fn_8012C028(const rmt::Vector* point, const rmt::Vector* impulse,
                             PhSymMat* mat, PhBasicObj* other);
    virtual void fn_8012C8EC(const rmt::Vector* point, rmt::Vector* out);
    virtual void fn_8012C104();
    virtual float vf50();
    virtual void vf64();
    virtual void SetMode(int mode);
    virtual PhRgdBodyState* CreateState();
    virtual void RestoreState(PhRgdBodyState* state);
    virtual void SaveState(PhRgdBodyState* state);
    virtual void Translate2(const rmt::Vector* d, const rmt::Matrix* rot);
    virtual void Translate(const rmt::Vector* d);
    virtual void vf8C();
    virtual void AddForce(const rmt::Vector& f);       // weak, 0x800B0D24
    virtual void vf98();                               // weak, 0x801325A8
    virtual void Integrate(float dt);
    virtual void GetCentreOffset(rmt::Vector* out);                     // 0xA0
    virtual bool vfA4(rmt::Vector* impulse, rmt::Vector* angular);      // 0xA4
    virtual void AddForceAt(const rmt::Vector* f, const rmt::Vector* p); // 0xA8
    virtual void AddTorque(const rmt::Vector* t);                       // 0xAC

    void fn_80134F0C(PhBasicObj* to);
    void SetCentreOffset(const rmt::Vector* offset);
    void fn_80135674();
    void UpdateInertia();
    void fn_80135A44(const rmt::Vector* point, PhSymMat* out);
    void SetAngularVelocity(float x, float y, float z);

    void UpdateCentre() {
        if (m_hasOffset) {
            rmt::Vector r;
            m_transform.Rotate(m_centreOffset, &r);
            m_centre.x = m_position.x + r.x;
            m_centre.y = m_position.y + r.y;
            m_centre.z = m_position.z + r.z;
        } else {
            m_centre.x = m_position.x;
            m_centre.y = m_position.y;
            m_centre.z = m_position.z;
        }
        m_unk40 = false;
    }

    rmt::Vector m_centre;          // 0xD8 (world centre of mass)
    rmt::Vector m_centreOffset;    // 0xE4 (centre of mass in body space)
    bool m_hasOffset;              // 0xF0
    rmt::Vector m_angMomentum;     // 0xF4
    rmt::Vector m_angVelocity;     // 0x100
    PhSymMat m_inertia;            // 0x10C (body space)
    PhSymMat m_worldInertia;       // 0x128
    PhSymMat m_invWorldInertia;    // 0x144
    rmt::Vector m_torque;          // 0x160
    rmt::Vector m_angImpulse;      // 0x16C (angular impulse of this step)
    rmt::Quaternion m_orientation; // 0x178
};

#endif
