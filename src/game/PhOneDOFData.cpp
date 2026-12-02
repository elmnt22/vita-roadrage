// UNIT-NOTE: this provisional unit (.text 0x8012BA5C-0x8012FD3C) holds three real TUs:
//  1. the collision solver TU: .text 0x8012BA5C-0x8012C930, .data 0x8024BCC0-0x8024BD10,
//     .sdata 0x802A4F18-0x802A4F3F, .sbss 0x802A9858-0x802A985F, .sdata2 0x802AB648-0x802AB65F
//     (PhCollSolver plus the default PhBasicObj collision virtuals, slots 13-17).
//  2. the PhComposite TU: .text 0x8012C930-0x8012D808, .data 0x8024BD10-0x8024BF68,
//     .sdata2 0x802AB660-0x802AB667.
//  3. the PhDOFData TU: .text 0x8012D808-0x8012FD3C, .data 0x8024BF68-0x8024C100,
//     .sdata 0x802A4FB0-0x802A4FD7, .sdata2 0x802AB668-0x802AB68F
//     (PhDOFData, PhOneDOFData, PhThreeDOFData).
// No TU has static constructors, and none uses fused multiply-add. All three use the game/
// flags (-O4,p: two to four saved GPRs are stored one by one, stmw only from r27 down).

// ===========================================================================================
// TU 1: the collision solver
// ===========================================================================================


extern "C" float sqrtf(float x);

// TODO(header): PhVector (pure3d physics vector; copies component-wise)
#ifndef GAME_PHVECTOR_TODO
#define GAME_PHVECTOR_TODO
class PhVector {
public:
    PhVector() {}
    PhVector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    PhVector(const PhVector& v) : x(v.x), y(v.y), z(v.z) {}
    PhVector& operator=(const PhVector& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    float x, y, z;
};
#endif
// end TODO(header)
inline float PhVectorDot(const PhVector& a, const PhVector& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline PhVector operator+(const PhVector& a, const PhVector& b) {
    return PhVector(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline PhVector operator*(const PhVector& a, float f) {
    return PhVector(a.x * f, a.y * f, a.z * f);
}
inline void operator+=(PhVector& a, const PhVector& b) {
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
}
inline void operator*=(PhVector& a, float f) {
    a.x *= f;
    a.y *= f;
    a.z *= f;
}
// end TODO(header)

// TODO(header): PhSymMat (symmetric 3x3 matrix, vtable 0x8024D3B4)
#ifndef GAME_PHSYMMAT_TODO
#define GAME_PHSYMMAT_TODO
class PhSymMat {
public:
    PhSymMat();
    virtual ~PhSymMat();
    float m_xx, m_yy, m_zz, m_xy, m_xz, m_yz; // 0x4
};
#endif
// end TODO(header)
// @rename 0x8013BE24 __ct__8PhSymMatFv
// @rename 0x8013BE34 __dt__8PhSymMatFv
extern "C" void fn_8013BEE4(PhSymMat* out, PhSymMat* a, PhSymMat* b);  // out = a + b
extern "C" void fn_8013C3F0(PhSymMat* out, PhSymMat* m);               // out = inverse(m)
extern "C" void fn_8013C35C(PhSymMat* m, PhVector* v, PhVector* out);  // out = m * v
extern "C" void fn_8013C63C(PhSymMat* m);                              // m = 0


// TODO(header): AccessCounter (vtable 0x8024D958): intrusive reference count at 0x4
#ifndef GAME_ACCESSCOUNTER_TODO
#define GAME_ACCESSCOUNTER_TODO
class AccessCounter {
public:
    AccessCounter();
    virtual ~AccessCounter();
    int m_count; // 0x4
};
#endif
// end TODO(header)
// @rename 0x8013E794 __ct__13AccessCounterFv
// @rename 0x8013E7AC __dt__13AccessCounterFv

// TODO(header): the PhBasicObj family (only the collision virtuals defined in this TU)
struct PhBasicObjParams {
    unsigned char m_pad0[0xC];
    float m_restitution;     // 0xC
    float m_unk10;           // 0x10
    float m_friction;        // 0x14
    float m_mass;            // 0x18
};
struct PhBasicObjBlock {
    int m_words[6];
};
class PhBasicObj {
public:
    virtual ~PhBasicObj();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual float vf34();
    virtual void vf38();
    virtual void fn_8012C004(PhVector* point, PhSymMat* mat, PhBasicObj* other);       // 0x3C
    virtual bool fn_8012C028(PhVector* point, PhVector* impulse, PhSymMat* mat,
                             PhBasicObj* other);                                       // 0x40
    virtual void fn_8012C8EC(PhVector* point, PhVector* out);                          // 0x44
    virtual void fn_8012C0C4(PhVector* point, PhVector* normal, PhBasicObj* other);    // 0x48
    virtual void fn_8012C104(unsigned char flag);                                      // 0x4C
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void* GetGroup();                                                          // 0x5C

    float GetVf34() { return vf34(); }
    short GetType() { return m_type; }
    float GetMass() { return m_params->m_mass; }
    float GetFriction() { return m_params->m_friction; }

    PhBasicObj& operator=(const PhBasicObj& o);

    int m_refCount;               // 0x4
    unsigned long long m_uid;     // 0x8
    int m_unk10;                  // 0x10
    PhBasicObjBlock m_unk14;      // 0x14
    PhVector m_unk2C;             // 0x2C
    short m_type;                 // 0x38
    short m_unk3A;                // 0x3A
    int m_unk3C;                  // 0x3C
    unsigned char m_unk40;        // 0x40
    int m_unk44;                  // 0x44
    PhBasicObjParams* m_params;   // 0x48
    unsigned char m_marked;       // 0x4C
    unsigned char m_unk4D;        // 0x4D
    int m_unk50;                  // 0x50
    unsigned char m_unk54;        // 0x54
};
// end TODO(header)

// TODO(header): PhContact (one collision between two PhObjs, size 0x94)
struct PhContactLite {
    void* m_obj0;            // 0x0
    void* m_obj1;            // 0x4
    PhVector m_normal;       // 0x8
    float m_depth;           // 0x14
    bool m_active;           // 0x18
    bool m_unk19;            // 0x19
    bool m_valid;            // 0x1A
    PhBasicObj* m_body0;     // 0x1C
    PhBasicObj* m_body1;     // 0x20
    bool m_unk24;            // 0x24
    PhSymMat m_mat0;         // 0x28
    PhSymMat m_mat1;         // 0x44
    PhSymMat m_mat2;         // 0x60
};
// end TODO(header)

// TODO(header): PhCollisionList (pure3d physics pointer list of contacts)
#ifndef GAME_PHCOLLISIONLIST_TODO
#define GAME_PHCOLLISIONLIST_TODO
struct PhContactLite;
class PhCollisionList {
public:
    virtual ~PhCollisionList();
    int GetCount() { return m_count; }
    void** Item(int i) { return &m_items[i]; }
    PhContactLite* Get(int i) { return (PhContactLite*)*Item(i); }
    unsigned char m_locked;   // 0x4
    unsigned char m_pad5[3];
    int m_count;              // 0x8
    int m_unkC;               // 0xC
    void** m_items;           // 0x10
};
#endif
class VoidPListLock {
public:
    VoidPListLock(PhCollisionList* list);
    ~VoidPListLock();
    PhCollisionList* m_list; // 0x0
};
// end TODO(header)

// The solver's environment (PhCollSolver::m_env)
struct PhCollEnv {
    unsigned char m_pad0[0x24];
    float m_gravity; // 0x24
};

// TODO(header): PhCollSolver (vtable 0x8024BCEC, size 0x60)
class PhCollSolver : public AccessCounter {
public:
    PhCollSolver();
    virtual ~PhCollSolver();
    virtual void Solve(PhCollEnv* env, PhCollisionList* list);                  // 0xC
    virtual void SolveContact();                                                 // 0x10
    virtual bool fn_8012BF64(PhBasicObj* a, PhBasicObj* b, PhVector* point, PhSymMat* mat,
                             PhVector* impulse);                                 // 0x14
    virtual void fn_8012C0D0(PhBasicObj* body, unsigned char flag);              // 0x18
    virtual float fn_8012C618(float depth, float normalVel);                    // 0x1C

    void fn_8012C030(PhBasicObj* a, PhBasicObj* b, PhVector* point, PhSymMat* mat);
    void fn_8012C108(PhVector* impulse, float* depth);
    float fn_8012C76C();
    float fn_8012C7AC();
    float fn_8012C850();
    PhVector fn_8012C874(PhBasicObj* body, PhVector* point);
    void fn_8012C900();

    static int s_maxPasses;   // lbl_802A4F18 (3)
    static float s_unk4F1C;   // lbl_802A4F1C (2.0)
    static float s_unk4F20;   // lbl_802A4F20 (50.0)
    static float s_unk4F24;   // lbl_802A4F24 (1.0)
    static float s_unk4F28;   // lbl_802A4F28 (1.1)
    static float s_unk4F2C;   // lbl_802A4F2C (0.1)

    PhCollisionList* m_list;  // 0x8
    PhCollEnv* m_env;         // 0xC
    PhContactLite* m_contact; // 0x10
    PhVector m_point0;        // 0x14
    PhVector m_point1;        // 0x20
    PhVector m_vel0;          // 0x2C
    PhVector m_vel1;          // 0x38
    PhVector m_relVel;        // 0x44
    float m_normalVel;        // 0x50
    float m_unk54;            // 0x54
    bool m_done;              // 0x58
    bool m_firstPass;         // 0x59
    unsigned char m_unk5A;    // 0x5A
    bool m_sameGroup;         // 0x5B
    unsigned char m_unk5C;    // 0x5C
    unsigned char m_pad5D[3];
};
// end TODO(header)

extern "C" PhVector fn_80122810(PhContactLite* contact); // contact point on obj0
extern "C" PhVector fn_801228D0(PhContactLite* contact); // contact point on obj1

#ifndef GAME_PHABS_TODO
#define GAME_PHABS_TODO
inline float PhAbs(float f) {
    int bits = *(int*)&f & 0x7FFFFFFF;
    return *(float*)&bits;
}
#endif
inline float PhMin(float a, float b) { return a < b ? a : b; }
inline float PhMax(float a, float b) { return a < b ? b : a; }

int PhCollSolver::s_maxPasses = 3;
float PhCollSolver::s_unk4F1C = 2.0f;
float PhCollSolver::s_unk4F20 = 50.0f;
float PhCollSolver::s_unk4F24 = 1.0f;
float PhCollSolver::s_unk4F28 = 1.1f;
float PhCollSolver::s_unk4F2C = 0.1f;

// 0x8012BA5C
PhCollSolver::PhCollSolver() {
    m_list = 0;
    m_unk5C = 0;
}

// 0x8012BAA4
PhCollSolver::~PhCollSolver() {}

// 0x8012BB08
// NONMATCHING: register allocation of the list/env loop (89%)
void PhCollSolver::Solve(PhCollEnv* env, PhCollisionList* list) {
    VoidPListLock lock(list);
    if (list->GetCount() == 0) {
        return;
    }
    int pass;
    int i;
    m_env = env;
    m_list = list;
    m_firstPass = true;
    pass = 0;
    do {
        m_done = true;
        for (i = 0; i < m_list->GetCount(); i++) {
            PhContactLite* contact = m_list->Get(i);
            if (contact->m_active) {
                m_contact = contact;
                SolveContact();
            }
        }
        m_firstPass = false;
        pass++;
    } while (!m_done && pass < s_maxPasses);
}

// 0x8012BC18
// NONMATCHING: one register swap in the contact loop (99.3%)
void PhCollSolver::SolveContact() {
    if (!m_contact->m_valid) {
        return;
    }
    m_point0 = fn_80122810(m_contact);
    m_point1 = fn_801228D0(m_contact);
    bool sameGroup = false;
    bool grouped = sameGroup;
    bool bodies = sameGroup;
    if (m_contact->m_body0 && m_contact->m_body1) {
        bodies = true;
    }
    if (bodies && m_contact->m_body0->GetGroup()) {
        grouped = true;
    }
    if (grouped) {
        void* group = m_contact->m_body1->GetGroup();
        if (m_contact->m_body0->GetGroup() == group) {
            sameGroup = true;
        }
    }
    m_sameGroup = sameGroup;
    m_vel0 = fn_8012C874(m_contact->m_body0, &m_point0);
    m_vel1 = fn_8012C874(m_contact->m_body1, &m_point1);
    m_relVel.x = m_vel0.x - m_vel1.x;
    m_relVel.y = m_vel0.y - m_vel1.y;
    m_relVel.z = m_vel0.z - m_vel1.z;
    m_normalVel = PhVectorDot(m_relVel, m_contact->m_normal);
    if (m_normalVel >= -0.000001f) {
        return;
    }

    fn_8012C030(m_contact->m_body0, m_contact->m_body1, &m_point0, &m_contact->m_mat1);
    fn_8012C030(m_contact->m_body1, m_contact->m_body0, &m_point1, &m_contact->m_mat2);
    m_unk54 = fn_8012C850();
    m_done = false;
    bool done1 = false;
    bool done0;
    do {
        PhVector impulse;
        fn_8012C108(&impulse, &m_contact->m_depth);
        done0 = fn_8012BF64(m_contact->m_body0, m_contact->m_body1, &m_point0, &m_contact->m_mat1,
                            &impulse);
        if (done0) {
            impulse.x *= -1.0f;
            impulse.y *= -1.0f;
            impulse.z *= -1.0f;
            done1 = fn_8012BF64(m_contact->m_body1, m_contact->m_body0, &m_point1,
                                &m_contact->m_mat2, &impulse);
        }
    } while (!done0 || !done1);
    fn_8012C0D0(m_contact->m_body0, m_unk5A);
    fn_8012C0D0(m_contact->m_body1, m_unk5A);
}

// 0x8012BF64
bool PhCollSolver::fn_8012BF64(PhBasicObj* a, PhBasicObj* b, PhVector* point, PhSymMat* mat,
                               PhVector* impulse) {
    bool done = true;
    short type = a->GetType();
    if (type == 0x208 || (type & 0x10)) {
        if (!a->fn_8012C028(point, impulse, mat, b)) {
            a->fn_8012C004(point, mat, b);
            done = false;
        }
    }
    return done;
}

// 0x8012C004
void PhBasicObj::fn_8012C004(PhVector* point, PhSymMat* mat, PhBasicObj* other) {
    fn_8013C63C(mat);
}

// 0x8012C028
bool PhBasicObj::fn_8012C028(PhVector* point, PhVector* impulse, PhSymMat* mat,
                             PhBasicObj* other) {
    return true;
}

// 0x8012C030
void PhCollSolver::fn_8012C030(PhBasicObj* a, PhBasicObj* b, PhVector* point, PhSymMat* mat) {
    a->fn_8012C0C4(point, &m_contact->m_normal, b);
    a->fn_8012C004(point, mat, b);
}

// 0x8012C0C4
void PhBasicObj::fn_8012C0C4(PhVector* point, PhVector* normal, PhBasicObj* other) {
    m_marked = true;
}

// 0x8012C0D0
void PhCollSolver::fn_8012C0D0(PhBasicObj* body, unsigned char flag) {
    body->fn_8012C104(flag);
}

// 0x8012C104
void PhBasicObj::fn_8012C104(unsigned char flag) {}

// 0x8012C108
// NONMATCHING: register allocation and frame layout of the friction solve (85.8%)
void PhCollSolver::fn_8012C108(PhVector* impulse, float* depth) {
    fn_8012C900();
    if (0.0f == m_contact->m_mat0.m_xx) {
        m_contact->m_valid = false;
        return;
    }
    float e = fn_8012C618(*depth, m_normalVel) - 1.0f;
    float friction = fn_8012C76C();
    float f31 = fn_8012C7AC();
    PhVector n = m_contact->m_normal;
    PhSymMat inv;
    fn_8013C3F0(&inv, &m_contact->m_mat0);
    PhVector kn;
    fn_8013C35C(&m_contact->m_mat0, &n, &kn);
    float j = -m_normalVel / (n.x * kn.x + n.y * kn.y + n.z * kn.z);
    float jx = n.x * j;
    float jy = n.y * j;
    float jz = n.z * j;
    if (m_unk5C || m_contact->m_unk24) {
        if (0.0f == friction) {
            impulse->x = jx;
            impulse->y = jy;
            impulse->z = jz;
            return;
        }
        PhVector rv;
        fn_8013C35C(&inv, &m_relVel, &rv);
        impulse->x = rv.x + jx;
        impulse->y = rv.y + jy;
        impulse->z = rv.z + jz;
        impulse->x *= -1.0f;
        impulse->y *= -1.0f;
        impulse->z *= -1.0f;
        float s = 1.0f + e;
        impulse->x += jx * s;
        impulse->y += jy * s;
        impulse->z += jz * s;
        return;
    }
    PhVector rv;
    fn_8013C35C(&inv, &m_relVel, &rv);
    impulse->x = rv.x + jx;
    impulse->y = rv.y + jy;
    impulse->z = rv.z + jz;
    float k = 1.0f + f31;
    float s = 1.0f + e;
    float rx = jx * s;
    float ry = jy * s;
    float rz = jz * s;
    impulse->x *= -k;
    impulse->y *= -k;
    impulse->z *= -k;
    impulse->x += rx;
    impulse->y += ry;
    impulse->z += rz;
    float d = -(n.x * impulse->x + n.y * impulse->y + n.z * impulse->z);
    PhVector t;
    t.x = impulse->x + n.x * d;
    t.y = impulse->y + n.y * d;
    t.z = impulse->z + n.z * d;
    float dn = friction * (n.x * impulse->x + n.y * impulse->y + n.z * impulse->z);
    if (t.x * t.x + t.y * t.y + t.z * t.z > dn * dn) {
        float d2 = n.x * rv.x + n.y * rv.y + n.z * rv.z;
        t.x = rv.x + n.x * d2;
        t.y = rv.y + n.y * d2;
        t.z = rv.z + n.z * d2;
        float len = sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
        t.x = rv.x + jx;
        t.y = rv.y + jy;
        t.z = rv.z + jz;
        k = (friction * s * (n.x * jx + n.y * jy + n.z * jz)) /
            (len + friction * (n.x * t.x + n.y * t.y + n.z * t.z));
    }
    rv.x += jx;
    rv.y += jy;
    rv.z += jz;
    *impulse = rv;
    impulse->x *= -k;
    impulse->y *= -k;
    impulse->z *= -k;
    impulse->x += rx;
    impulse->y += ry;
    impulse->z += rz;
}

// 0x8012C618
// NONMATCHING: float register order in the restitution clamp (98.4%)
float PhCollSolver::fn_8012C618(float depth, float normalVel) {
    static bool s_unk = true;
    if (m_env && depth < m_unk54) {
        float nv2 = normalVel * normalVel;
        if (nv2 <= m_env->m_gravity * (2.0f * s_unk4F1C * m_unk54)) {
        m_unk5A = s_unk;
        float limit = m_unk54;
        float d = limit - depth;
        float scale;
        if (d > limit) {
            scale = s_unk4F28;
        } else {
            scale = s_unk4F2C + d * (s_unk4F28 - s_unk4F2C) / limit;
        }
        float r = scale * sqrtf(2.0f * limit * m_env->m_gravity);
        r = r / PhAbs(normalVel);
        return PhMax(s_unk4F24, PhMin(s_unk4F20, r));
        }
    }
    m_unk5A = 1;
    return PhMin(m_contact->m_body0->m_params->m_restitution,
                 m_contact->m_body1->m_params->m_restitution);
}

// 0x8012C76C
float PhCollSolver::fn_8012C76C() {
    if (m_sameGroup) {
        return 0.0f;
    }
    return (m_contact->m_body0->GetFriction() + m_contact->m_body1->GetFriction()) / 2.0f;
}

// 0x8012C7AC
float PhCollSolver::fn_8012C7AC() {
    if (m_sameGroup) {
        return 0.0f;
    }
    float v1 = m_contact->m_body1->GetVf34();
    float v0 = m_contact->m_body0->GetVf34();
    if (v0 < v1) {
        return m_contact->m_body1->m_params->m_unk10;
    }
    return m_contact->m_body0->m_params->m_unk10;
}

// 0x8012C850
float PhCollSolver::fn_8012C850() {
    return m_contact->m_body0->GetMass() + m_contact->m_body1->GetMass();
}

// 0x8012C874
PhVector PhCollSolver::fn_8012C874(PhBasicObj* body, PhVector* point) {
    PhVector v;
    if (body) {
        body->fn_8012C8EC(point, &v);
    } else {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
    }
    return v;
}

// 0x8012C8EC
void PhBasicObj::fn_8012C8EC(PhVector* point, PhVector* out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
}

// 0x8012C900
void PhCollSolver::fn_8012C900() {
    fn_8013BEE4(&m_contact->m_mat0, &m_contact->m_mat1, &m_contact->m_mat2);
}

// ===========================================================================================
// TU 2: PhComposite (a physics skeleton built from a tCompositeDrawable)
// ===========================================================================================

extern "C" void* memset(void* dst, int c, unsigned long n);

// TODO(header): pure3d tRefCounted / tEntity (ctor 0x80146E40, dtor 0x80146E88)
class tRefCounted {
public:
    virtual ~tRefCounted();
    void AddRef() { m_refCount++; }
    int m_refCount; // 0x4
};
extern "C" void fn_8015A4C0(tRefCounted* object); // tRefCounted::Release
class tEntity : public tRefCounted {
public:
    tEntity();
    virtual ~tEntity();
    unsigned long long m_uid; // 0x8
};
// end TODO(header)

// TODO(header): pure3d tCompositeDrawable and its elements
struct tPoseLite {
    unsigned char m_pad0[0x8];
    int m_numJoints; // 0x8
};
class DisplayListDrawable {
public:
    virtual ~DisplayListDrawable();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
};
class tCompositeDrawable : public tEntity {
public:
    class DrawableElement : public DisplayListDrawable {
    public:
        virtual unsigned long long GetUID() { return m_entity->m_uid; } // 0x1C
        virtual void vf20();
        virtual void vf24();
        bool m_visible;      // 0x4
        unsigned char m_pad5[0x7];
        tEntity* m_entity;   // 0xC
        int m_joint;         // 0x10
    };
    class DrawablePropElement : public DrawableElement {
    public:
        virtual void vf20();
    };
    class DrawablePoseElement : public DrawableElement {
    public:
        virtual unsigned long long GetUID() { return m_entity->m_uid; }
    };

    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual tPoseLite* GetPose(); // 0x34

    unsigned char m_pad10[0x3C];
    int m_numElements;              // 0x4C
    DrawableElement** m_elements;   // 0x50
};
// end TODO(header)

// TODO(header): pure3d inventory lookups (see game/LaneManager.cpp)
class tSafeEntityCasterBase {
public:
    tSafeEntityCasterBase() {}
    virtual void* Cast(tEntity* entity) = 0;
};
template <class T>
class tSafeEntityCaster : public tSafeEntityCasterBase {
public:
    virtual void* Cast(tEntity* entity) { return dynamic_cast<T*>(entity); }
};
class tInventory : public tRefCounted {
public:
    virtual tEntity* Find(tSafeEntityCasterBase* caster, unsigned long long uid); // 0xC

    template <class T>
    T* FindUID(unsigned long long uid) {
        tSafeEntityCaster<T> caster;
        T* found = (T*)Find(&caster, uid);
        return found;
    }
};
struct tContext {
    tInventory* m_inventory; // 0x0
};
extern "C" tContext** fn_801402F0(); // p3d::context
// end TODO(header)

// TODO(header): VoidPList (game/VoidPList.cpp, vtable 0x8024D4EC): growable array of void*
#ifndef GAME_VOIDPLIST_TODO
#define GAME_VOIDPLIST_TODO
class VoidPList {
public:
    VoidPList(int capacity);  // 0x8013F83C
    virtual ~VoidPList();     // 0x8013F894

    unsigned char m_locked;   // 0x4
    unsigned char m_pad5[3];
    int m_count;              // 0x8
    int m_capacity;           // 0xC
    void** m_items;           // 0x10
};
extern "C" void fn_8013F9B4(VoidPList* list, void* item);       // Add
#endif
extern "C" bool fn_8013F978(PhCollisionList* list, void* item);           // Contains
extern "C" void fn_8013FB14(PhCollisionList* list, int index, void* item); // Set
extern "C" void fn_8013FB24(PhCollisionList* list);                       // Compact
// end TODO(header)

template <class T>
class TList : public VoidPList {
public:
    TList(int capacity) : VoidPList(capacity) {}
    virtual ~TList() {}
};

// TODO(header): the physics skeleton (PhSTreeObj, vtable 0x8024CF50 for its nodes)
class PhCollObj; // size 0x40 (ctor fn_8012AC50)
struct PhCollObjLite {
    unsigned char m_pad0[0x24];
    int m_node;                  // 0x24
    unsigned char m_pad28[0x4];
    PhCollisionList* m_contacts; // 0x2C
};
extern "C" void fn_8012AC50(void* obj);                    // PhCollObj::PhCollObj
extern "C" void fn_801295DC(void* obj, int node);          // PhCollObj: set node
extern "C" void fn_8012913C(void* group, void* obj);       // PhCollObj: add child
extern "C" void* fn_801286D0(void* obj);                   // PhCollObj: clone
extern "C" void fn_8012B24C(void* obj, float density, PhSymMat* inertia, PhVector* center,
                            float* mass);                  // mass properties
class PhSubSTreeObj { // size 0x138
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void* GetUnk64() { return m_unk64; } // 0x5C
    virtual int GetUnk58() { return m_unk58; }   // 0x60

    unsigned char m_pad4[0x38];
    PhCollObjLite* m_coll;   // 0x3C
    unsigned char m_pad40[0x18];
    int m_unk58;             // 0x58
    int m_parent;            // 0x5C
    unsigned char m_pad60[0x4];
    void* m_unk64;           // 0x64
    unsigned char m_pad68[0x4];
    bool m_massValid;        // 0x6C
    unsigned char m_pad6D[0x3];
    PhSymMat m_inertia;      // 0x70
    PhVector m_center;       // 0x8C
    unsigned char m_pad98[0xC];
    float m_mass;            // 0xA4
    float m_centerDist;      // 0xA8
    unsigned char m_padAC[0x8C];
};
extern "C" void fn_80139244(PhSubSTreeObj* node, void* obj, bool attach);
extern "C" void fn_80139024(PhSubSTreeObj* node, void* obj); // detach
extern "C" void* fn_8013945C(PhSubSTreeObj* node);
extern "C" void fn_801368AC(PhSubSTreeObj* node);
struct PhSTreeParams {
    unsigned char m_pad0[0xC];
    float m_unkC; // 0xC
};
class PhSTreeObj : public tEntity { // size 0x1E0
public:
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void SetRoot(PhCollObjLite* obj); // 0x6C

    unsigned char m_pad10[0x90];
    float m_invMass;          // 0xA0
    float m_mass;             // 0xA4
    float m_unkA8;            // 0xA8
    float m_unkAC;            // 0xAC
    unsigned char m_padB0[0xC];
    PhSTreeParams* m_params;  // 0xBC
    unsigned char m_padC0[0xD0];
    PhSubSTreeObj* m_nodes;   // 0x190
    int m_numNodes;           // 0x194
};
extern "C" void fn_80139708(void* obj, PhSubSTreeObj* nodes, int count, float mass, float scale);
extern "C" void* fn_80131530(int type, tInventory* inventory, unsigned long long uid);
template <class T>
T* PhFind(int type, tInventory* inventory, unsigned long long uid) {
    return (T*)fn_80131530(type, inventory, uid);
}
// end TODO(header)

// vtable 0x8024BE68
class PhComposite : public tEntity {
public:
    struct PhCompositeElement {
        tCompositeDrawable::DrawableElement* m_element; // 0x0
        void* m_obj;                                    // 0x4
        int m_joint;                                    // 0x8
        bool m_attached;                                // 0xC
    };

    PhComposite(PhSubSTreeObj* nodes);
    virtual ~PhComposite();
    void fn_8012CBC8(tCompositeDrawable* drawable, tInventory* inventory);
    void fn_8012CDB0(tInventory* inventory);
    void fn_8012CEE4();
    bool fn_8012D1E4(tInventory* inventory, tCompositeDrawable::DrawableElement* element);
    void fn_8012D410();
    void fn_8012D480(tCompositeDrawable::DrawableElement* element);
    bool fn_8012D5C0(int ancestor, int node);
    void fn_8012D600(PhSubSTreeObj* node);
    void fn_8012D748();

    tCompositeDrawable* m_drawable;        // 0x10
    PhSubSTreeObj* m_nodes;                // 0x14
    PhSTreeObj* m_tree;                    // 0x18
    TList<PhCompositeElement*> m_elements; // 0x1C
    float m_mass;                          // 0x30
    int* m_jointRefs;                      // 0x34
    bool m_visible;                        // 0x38
};

// 0x8012C930
PhComposite::PhComposite(PhSubSTreeObj* nodes)
    : m_drawable(0), m_nodes(nodes), m_tree(0), m_elements(2), m_mass(0.0f), m_jointRefs(0),
      m_visible(false) {}

// @rename 0x8012C9CC __dt__43TList<PQ211PhComposite18PhCompositeElement>Fv

// 0x8012CA30
// NONMATCHING: list-delete loop register allocation (95.7%)
PhComposite::~PhComposite() {
    fn_8015A4C0(m_drawable);
    fn_8015A4C0(m_tree);
    delete[] m_jointRefs;
    for (int i = 0; i < m_elements.m_count; i++) {
        delete (PhCompositeElement*)m_elements.m_items[i];
    }
}

// 0x8012CB0C
PhBasicObj& PhBasicObj::operator=(const PhBasicObj& o) {
    m_refCount = o.m_refCount;
    m_uid = o.m_uid;
    m_unk10 = o.m_unk10;
    m_unk14 = o.m_unk14;
    m_unk2C = o.m_unk2C;
    m_type = o.m_type;
    m_unk3A = o.m_unk3A;
    m_unk3C = o.m_unk3C;
    m_unk40 = o.m_unk40;
    m_unk44 = o.m_unk44;
    m_params = o.m_params;
    m_marked = o.m_marked;
    m_unk4D = o.m_unk4D;
    m_unk50 = o.m_unk50;
    m_unk54 = o.m_unk54;
    return *this;
}

// 0x8012CBC8
// NONMATCHING: register choice around the inventory lookup (98.2%)
void PhComposite::fn_8012CBC8(tCompositeDrawable* drawable, tInventory* inventory) {
    m_drawable = drawable;
    if (!m_drawable) {
        if (inventory) {
            m_drawable = inventory->FindUID<tCompositeDrawable>(m_uid);
        } else {
            m_drawable = (*fn_801402F0())->m_inventory->FindUID<tCompositeDrawable>(m_uid);
        }
    }
    m_drawable->AddRef();
    fn_8012CDB0(inventory);
    if (m_elements.m_count != 0) {
        fn_8012D410();
        m_mass = 0.0f;
        for (int i = 0; i < m_drawable->GetPose()->m_numJoints; i++) {
            fn_8012D600(&m_nodes[i]);
            m_mass += m_nodes[i].m_mass;
        }
        fn_8012CEE4();
        PhSTreeObj* tree = (PhSTreeObj*)operator new(0x1E0);
        if (tree) {
            fn_80139708(tree, m_nodes, m_drawable->GetPose()->m_numJoints, m_mass, 1.0f);
        }
        m_tree = tree;
        m_tree->m_uid = m_uid;
        m_tree->AddRef();
    }
}

// 0x8012CDB0
// NONMATCHING: loop induction register (99.2%)
void PhComposite::fn_8012CDB0(tInventory* inventory) {
    m_jointRefs = new int[m_drawable->GetPose()->m_numJoints];
    memset(m_jointRefs, 0, m_drawable->GetPose()->m_numJoints * sizeof(int));
    int i;
    for (i = 0; i < m_drawable->m_numElements; i++) {
        fn_8012D1E4(inventory, m_drawable->m_elements[i]);
    }
    for (i = 0; i < m_drawable->GetPose()->m_numJoints; i++) {
        if (m_jointRefs[i] > 1) {
            void* group = operator new(0x40);
            if (group) {
                fn_8012AC50(group);
            }
            fn_801295DC(group, i);
            fn_80139244(&m_nodes[i], group, 1);
        }
    }
}

// 0x8012CEE4
// NONMATCHING: register allocation of the contact-list rewrite (94.2%)
void PhComposite::fn_8012CEE4() {
    int roots[100];
    int numRoots = 0;
    int i;
    for (i = 0; i < m_drawable->GetPose()->m_numJoints; i++) {
        if (m_nodes[i].m_coll) {
            PhSubSTreeObj* parent = &m_nodes[m_nodes[i].m_parent];
            while (parent && !parent->m_coll) {
                if (parent->GetUnk58() == 0) {
                    parent = 0;
                } else {
                    parent = &m_nodes[parent->m_parent];
                }
            }
            if (parent) {
                fn_80139244(parent, m_nodes[i].m_coll, 0);
            } else {
                roots[numRoots++] = i;
            }
        }
    }
    for (i = 0; i < m_drawable->GetPose()->m_numJoints; i++) {
        PhCollObjLite* coll = m_nodes[i].m_coll;
        if (coll) {
            PhCollisionList* contacts = coll->m_contacts;
            if (contacts) {
                bool changed = false;
                {
                    VoidPListLock lock(contacts);
                    for (int k = 0; k < contacts->m_count; k++) {
                        PhCollObjLite* item = (PhCollObjLite*)contacts->m_items[k];
                        int node = item->m_node;
                        PhCollObjLite* other = m_nodes[node].m_coll;
                        if (node != i && item != other) {
                            fn_8013FB14(contacts, k, 0);
                            if (!fn_8013F978(contacts, other)) {
                                fn_8013FB14(contacts, k, other);
                            }
                            changed = true;
                        }
                    }
                }
                if (changed) {
                    fn_8013FB24(contacts);
                }
            }
        }
    }
    if (numRoots > 1) {
        int root = m_nodes[roots[0]].m_parent;
        bool found;
        do {
            found = true;
            for (int k = 0; k < numRoots; k++) {
                if (!fn_8012D5C0(root, roots[k])) {
                    root = m_nodes[root].m_parent;
                    found = false;
                    break;
                }
            }
        } while (!found);
        void* group = operator new(0x40);
        if (group) {
            fn_8012AC50(group);
        }
        fn_801295DC(group, root);
        for (int k = 0; k < numRoots; k++) {
            fn_8012913C(group, m_nodes[roots[k]].m_coll);
        }
        fn_80139244(&m_nodes[root], group, 1);
    }
}

// @rename 0x8012D1DC GetUnk58__13PhSubSTreeObjFv

// 0x8012D1E4
// NONMATCHING: register allocation of the prop/pose branches (94.1%)
bool PhComposite::fn_8012D1E4(tInventory* inventory, tCompositeDrawable::DrawableElement* element) {
    bool found = false;
    tCompositeDrawable::DrawablePropElement* prop =
        dynamic_cast<tCompositeDrawable::DrawablePropElement*>(element);
    if (prop) {
        PhSubSTreeObj* phys = PhFind<PhSubSTreeObj>(7, inventory, prop->GetUID());
        if (phys && phys->m_coll) {
            found = true;
            void* obj = fn_801286D0(phys->m_coll);
            fn_801295DC(obj, prop->m_joint);
            PhCompositeElement* el = new PhCompositeElement;
            if (el) {
                el->m_element = prop;
                el->m_obj = obj;
                el->m_joint = prop->m_joint;
                el->m_attached = false;
            }
            fn_8013F9B4(&m_elements, el);
            m_jointRefs[prop->m_joint]++;
        }
    } else {
        tCompositeDrawable::DrawablePoseElement* pose =
            dynamic_cast<tCompositeDrawable::DrawablePoseElement*>(element);
        if (pose) {
            PhSTreeObj* tree = PhFind<PhSTreeObj>(7, inventory, pose->GetUID());
            if (tree) {
                for (int i = 1; i < tree->m_numNodes; i++) {
                    void* obj = fn_8013945C(&tree->m_nodes[i]);
                    if (obj) {
                        fn_801295DC(obj, i);
                        found = true;
                        PhCompositeElement* el = new PhCompositeElement;
                        if (el) {
                            el->m_element = pose;
                            el->m_obj = obj;
                            el->m_joint = i;
                            el->m_attached = false;
                        }
                        fn_8013F9B4(&m_elements, el);
                        m_jointRefs[i]++;
                    }
                }
            }
        }
    }
    return found;
}

// @rename 0x8012D3B0 PhFind<10PhSTreeObj>__FiP10tInventoryUx
// @rename 0x8012D3D0 GetUID__Q218tCompositeDrawable19DrawablePoseElementFv
// @rename 0x8012D3E0 PhFind<13PhSubSTreeObj>__FiP10tInventoryUx
// @rename 0x8012D400 GetUID__Q218tCompositeDrawable15DrawableElementFv

// 0x8012D410
// NONMATCHING: frame 0x30 vs 0x20 and index-scaled loop (88.8%)
void PhComposite::fn_8012D410() {
    m_visible = false;
    for (int i = 0; i < m_drawable->m_numElements; i++) {
        fn_8012D480(m_drawable->m_elements[i]);
    }
}

// 0x8012D480
// NONMATCHING: one register swap (99.9%)
void PhComposite::fn_8012D480(tCompositeDrawable::DrawableElement* element) {
    if (element->m_visible) {
        m_visible = true;
    }
    bool changed = false;
    for (int i = 0; i < m_elements.m_count; i++) {
        PhCompositeElement* el = (PhCompositeElement*)m_elements.m_items[i];
        if (el->m_element == element && el->m_attached != element->m_visible) {
            el->m_attached = element->m_visible;
            if (element->m_visible) {
                fn_80139244(&m_nodes[el->m_joint], el->m_obj, 1);
            } else {
                fn_80139024(&m_nodes[el->m_joint], el->m_obj);
            }
            float oldMass = m_nodes[el->m_joint].m_mass;
            fn_8012D600(&m_nodes[el->m_joint]);
            if (oldMass != m_nodes[el->m_joint].m_mass) {
                changed = true;
                m_mass += m_nodes[el->m_joint].m_mass - oldMass;
            }
        }
    }
    if (changed && m_tree) {
        fn_8012D748();
    }
}

// 0x8012D5C0
bool PhComposite::fn_8012D5C0(int ancestor, int node) {
    PhSubSTreeObj* n = &m_nodes[node];
    int parent = n->m_parent;
    while (parent >= 0 && parent > ancestor) {
        parent = m_nodes[parent].m_parent;
    }
    return parent == ancestor;
}

// 0x8012D600
// NONMATCHING: stack layout of the PhSymMat/PhVector locals (94.7%)
void PhComposite::fn_8012D600(PhSubSTreeObj* node) {
    if (node->m_coll) {
        PhSymMat inertia;
        PhVector center;
        float mass;
        fn_8012B24C(node->m_coll, 1.0f, &inertia, &center, &mass);
        node->m_mass = mass;
        node->m_center = center;
        node->m_centerDist = sqrtf(PhVectorDot(node->m_center, node->m_center));
        node->m_inertia = inertia;
        if (node->GetUnk64()) {
            fn_801368AC(node);
        }
        node->m_massValid = true;
        if (node->m_parent > 0) {
            m_nodes[node->m_parent].m_massValid = true;
        }
    } else {
        node->m_mass = 0.0f;
        node->m_massValid = false;
    }
}

// @rename 0x8012D740 GetUnk64__13PhSubSTreeObjFv

// 0x8012D748
// NONMATCHING: target copies this to r7 and reuses r3 for m_tree (78.3%)
void PhComposite::fn_8012D748() {
    m_tree->m_unkA8 = m_mass;
    m_tree->m_unkAC = m_tree->m_unkA8;
    m_tree->m_mass = m_tree->m_unkAC * m_tree->m_params->m_unkC;
    m_tree->m_invMass = 1.0f / m_tree->m_mass;
    int i;
    for (i = 0; i < m_tree->m_numNodes; i++) {
        if (m_nodes[i].m_coll) {
            break;
        }
    }
    m_tree->SetRoot(m_nodes[i].m_coll);
}

// ===========================================================================================
// TU 3: PhDOFData, PhOneDOFData, PhThreeDOFData
// ===========================================================================================

#include "game/PhOneDOFData.h"

// TODO(header): radmath / physics helpers in other units
extern "C" void fn_801A3E64(PhVector* out, const PhVector* a, const PhVector* b); // Vector::CrossProduct
extern "C" void fn_801A3EA0(PhVector* v);                                          // Vector::Normalize
extern "C" float fn_80102EF4(float x);                                              // acosf
extern "C" void fn_80122020(const PhVector* w, rmt::Matrix* m, float maxStep);     // integrate rotation
extern "C" void fn_80138F5C(PhDOFLink* link, rmt::Matrix m);                       // set the link's matrix
// end TODO(header)

float PhDOFData::s_maxRotStep = 0.5f;
float PhDOFData::s_minMotion = 0.0001f;
float PhDOFData::s_maxTwist = 1.5f;
float PhDOFData::s_maxVel = 20.0f;
float PhDOFData::s_maxVelSqr = 400.0f;
bool PhDOFData::s_correctLimits = true;
float PhDOFData::s_limitGain = 0.01f;
float PhDOFData::s_posSmooth = 0.01f;
float PhDOFData::s_velSmooth = 0.01f;
float PhDOFData::s_minLimit = 0.1f;

inline float PhSign(float v) {
    float sign = 0.0f;
    if (v < 0.0f) {
        sign = -1.0f;
    } else if (v > 0.0f) {
        sign = 1.0f;
    }
    return sign;
}

// Keeps a joint limit away from zero.
inline float PhDOFLimit(float v) {
    float min = PhDOFData::s_minLimit;
    float result = v;
    if (PhAbs(v) < min) {
        result = 2.0f * min * PhSign(v);
    }
    return result;
}

// 0x8012D808
// NONMATCHING: frame 0x28 vs 0x30 (inline helper slots)
void PhDOFData::SetUpperLimit(float v) {
    m_upper = PhDOFLimit(v);
}

// 0x8012D860
// NONMATCHING: frame 0x28 vs 0x30 (inline helper slots)
void PhDOFData::SetLowerLimit(float v) {
    m_lower = PhDOFLimit(v);
}

// 0x8012D8B8
// NONMATCHING: frame size (inline helper slots)
void PhThreeDOFData::SetLowerLimit(float v) {
    m_lower = PhDOFLimit(v);
    m_lower = PhDOFLimit(v);
    if (m_upper == m_lower && m_upper > 0.0f) {
        m_limited = false;
    }
    m_lower = -m_upper;
}

// 0x8012D990
// NONMATCHING: frame size (inline helper slots)
void PhOneDOFData::SetLowerLimit(float v) {
    m_lower = PhDOFLimit(v);
    if (m_upper == m_lower && m_upper > 0.0f) {
        m_limited = false;
        SetAxis(PhVector(0.0f, 0.0f, 1.0f));
        m_lower = -m_upper;
    }
}

// 0x8012DA50
void PhDOFData::Reset() {
    m_resting = true;
    m_angle = 0.0f;
    m_fixed = false;
}

// 0x8012DA6C
void PhDOFData::SetFixed(bool fixed) {
    m_fixed = fixed;
}

// 0x8012DA74
// NONMATCHING: abs temp stack slot 0x28 vs 0x24
void PhDOFData::Setup(PhDOFLink* link) {
    if (!m_limited) {
        m_angle = GetPosMagnitude();
    } else {
        m_angle = PhVectorDot(link->m_dir, link->GetParent()->m_dir) /
                  (link->m_length * link->GetParent()->m_length);
        m_angle = fn_80102EF4(m_angle);
        if (PhAbs(m_angle) < s_minLimit) {
            m_angle = 0.0f;
        }
    }
}

// 0x8012DB40
PhOneDOFData::PhOneDOFData(const PhVector& axis) {
    m_numDOF = 1;
    Reset();
    SetAxis(axis);
}

// 0x8012DBD0
PhDOFData::~PhDOFData() {}

// 0x8012DC1C
PhDOFData* PhOneDOFData::Clone() {
    PhOneDOFData* copy = new PhOneDOFData(m_localAxis);
    *copy = *this;
    return copy;
}

// 0x8012DD5C
void PhOneDOFData::Reset() {
    PhDOFData::Reset();
    m_pos = 0.0f;
    m_prevPos = 0.0f;
    m_fixedPos = 0.0f;
    m_vel = 0.0f;
    m_prevVel = 0.0f;
}

// 0x8012DD8C
void PhOneDOFData::SetFixed(bool fixed) {
    m_fixed = fixed;
    if (m_fixed) {
        ClearVelocity();
        m_fixedPos = m_pos;
    } else {
        m_fixedPos = 0.0f;
    }
}

// 0x8012DDEC
void PhOneDOFData::ClearVelocity() {
    m_vel = 0.0f;
}

// 0x8012DDF8
void PhOneDOFData::AddImpulse(const PhVector* v) {
    m_vel += PhVectorDot(*v, m_axis);
    m_resting = false;
}

// 0x8012DE3C
void PhOneDOFData::ApplyImpulse() {
    m_vel += m_impulse;
    m_resting = false;
}

// 0x8012DE58
void PhOneDOFData::Update(float damping, float scale) {
    m_vel += s_velSmooth * (m_prevVel - m_vel);
    m_pos += s_posSmooth * (m_prevPos - m_pos);
    m_vel *= scale;
    m_pos -= m_fixedPos;
    static float s_minPos = 0.01f;
    if (s_minPos > (1.0f - damping) * PhAbs(m_pos)) {
        m_pos *= damping;
    } else {
        m_pos *= 1.0f - s_minPos / PhAbs(m_pos);
    }
    m_pos += m_fixedPos;
    m_prevPos = m_pos;
    m_prevVel = m_vel;
}

// 0x8012DF60
void PhOneDOFData::ScaleVelocity(float f, const PhVector* in, PhVector* out) {
    ProjectVelocity(in, out);
    out->x *= f;
    out->y *= f;
    out->z *= f;
}

// 0x8012DFC8
void PhOneDOFData::ProjectVelocity(const PhVector* in, PhVector* out) {
    float d = -PhVectorDot(*in, m_axis);
    out->x = in->x + m_axis.x * d;
    out->y = in->y + m_axis.y * d;
    out->z = in->z + m_axis.z * d;
}

// 0x8012E030
float PhOneDOFData::GetImpulseScale(float dt, PhVector* v) {
    float d = PhVectorDot(*v, m_axis);
    if (0.0f == d) {
        return 1.0f;
    }
    return GetScale(d, dt);
}

// 0x8012E094
// NONMATCHING: float register order (98%)
float PhOneDOFData::GetScale(float impulse, float dt) {
    float vel = m_resting ? 0.0f : m_vel;
    float newVel = vel + impulse;
    if (!m_resting && ClampToLimits(m_angle + newVel * dt, &impulse)) {
        return 0.0f;
    }
    float scale = 1.0f;
    if (PhAbs(newVel) > s_maxVel) {
        float max = s_maxVel;
        if (newVel < 0.0f) {
            max = -max;
        }
        scale = (max - vel) / impulse;
        if (scale < 0.0f) {
            scale = 0.0f;
        } else if (scale > 1.0f) {
            scale = 1.0f;
        }
    }
    return scale;
}

// 0x8012E174
// NONMATCHING: scheduling and register allocation (94%)
void PhOneDOFData::Integrate(float dt, rmt::Matrix* m, PhDOFLink* link) {
    if (m_resting) {
        return;
    }
    m_pos += m_vel * dt;
    if (PhAbs(m_pos) > s_minMotion) {
        if (m_limited) {
            float range = m_upper - m_lower;
            if (m_pos > range || m_pos < -range) {
                m_pos *= 1.0f - s_limitGain;
            }
        } else {
            if (m_pos > m_upper || m_pos < -m_lower) {
                m_pos *= 1.0f - s_limitGain;
            }
        }
        PhVector w(m_axis.x * m_pos, m_axis.y * m_pos, m_axis.z * m_pos);
        fn_80122020(&w, m, s_maxRotStep);
        fn_80138F5C(link, *m);
        Constrain(dt, link);
    } else {
        Reset();
    }
}

// 0x8012E380
void PhOneDOFData::SetAxis(const PhVector& axis) {
    m_localAxis = axis;
    m_axis = axis;
}

// 0x8012E3B4
// NONMATCHING: stack slot of a temp (99.9%)
void PhOneDOFData::Setup(PhDOFLink* link) {
    if (m_limited) {
        PhDOFData::Setup(link);
        PhVector c;
        fn_801A3E64(&c, &link->m_parent->m_dir, &link->m_dir);
        if (PhVectorDot(m_axis, c) <= 0.0f) {
            m_angle = -m_angle;
        }
    } else {
        m_angle = GetPosMagnitude();
    }
}

// 0x8012E508
float PhOneDOFData::GetPosMagnitude() {
    return PhAbs(m_pos);
}

// 0x8012E52C
void PhOneDOFData::Constrain(float dt, PhDOFLink* link) {
    Setup(link);
    float scale = GetScale(0.0f, dt);
    if (scale < 1.0f) {
        m_vel *= scale;
        if (s_correctLimits) {
            if (m_angle > m_upper) {
                m_pos -= s_limitGain * (m_angle - m_upper);
                m_angle = m_upper;
            } else if (m_angle < m_lower) {
                m_pos -= s_limitGain * (m_angle - m_lower);
                m_angle = m_lower;
            }
        }
    }
}

// 0x8012E604
bool PhOneDOFData::ClampToLimits(float angle, float* impulse) {
    bool clamped = false;
    if (angle > m_upper) {
        if (*impulse > 0.0f) {
            *impulse = 0.0f;
        }
        clamped = true;
    } else if (angle < m_lower) {
        if (*impulse < 0.0f) {
            *impulse = 0.0f;
        }
        clamped = true;
    }
    return clamped;
}

// 0x8012E65C
PhThreeDOFData::PhThreeDOFData() {
    m_twist = 0.0f;
    m_numDOF = 3;
    Reset();
}

// 0x8012E6DC
PhDOFData* PhThreeDOFData::Clone() {
    PhThreeDOFData* copy = new PhThreeDOFData();
    *copy = *this;
    return copy;
}

// 0x8012E874
void PhThreeDOFData::Reset() {
    PhDOFData::Reset();
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_prevPos.x = 0.0f;
    m_prevPos.y = 0.0f;
    m_prevPos.z = 0.0f;
    m_fixedPos.x = 0.0f;
    m_fixedPos.y = 0.0f;
    m_fixedPos.z = 0.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_prevVel.x = 0.0f;
    m_prevVel.y = 0.0f;
    m_prevVel.z = 0.0f;
    m_bendAxis.x = 0.0f;
    m_bendAxis.y = 0.0f;
    m_bendAxis.z = 0.0f;
    m_twistAxis.x = 0.0f;
    m_twistAxis.y = 0.0f;
    m_twistAxis.z = 0.0f;
    m_twist = 0.0f;
}

// 0x8012E8E8
void PhThreeDOFData::SetFixed(bool fixed) {
    m_fixed = fixed;
    if (m_fixed) {
        m_fixedPos = m_pos;
        ClearVelocity();
    } else {
        m_fixedPos.x = 0.0f;
        m_fixedPos.y = 0.0f;
        m_fixedPos.z = 0.0f;
    }
}

// 0x8012E950
void PhThreeDOFData::ClearVelocity() {
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
}

// 0x8012E964
void PhThreeDOFData::AddImpulse(const PhVector* v) {
    m_vel.x += v->x;
    m_vel.y += v->y;
    m_vel.z += v->z;
    m_resting = false;
}

// 0x8012E9A0
void PhThreeDOFData::GetAxis(PhVector* out, const PhVector* a, PhDOFLink* link) {
    fn_801A3E64(out, a, &link->m_dir);
    fn_801A3EA0(out);
}

// 0x8012E9E0
void PhThreeDOFData::ApplyImpulse() {
    m_vel.x += m_impulse.x;
    m_vel.y += m_impulse.y;
    m_vel.z += m_impulse.z;
    m_resting = false;
}

// 0x8012EA1C
// NONMATCHING: scheduling (95.8%)
void PhThreeDOFData::Update(float damping, float scale) {
    float k = s_velSmooth;
    float dx = (m_prevVel.x - m_vel.x) * k;
    float dy = (m_prevVel.y - m_vel.y) * k;
    float dz = (m_prevVel.z - m_vel.z) * k;
    m_vel.x += dx;
    m_vel.y += dy;
    m_vel.z += dz;
    k = s_posSmooth;
    dx = (m_prevPos.x - m_pos.x) * k;
    dy = (m_prevPos.y - m_pos.y) * k;
    dz = (m_prevPos.z - m_pos.z) * k;
    m_pos.x += dx;
    m_pos.y += dy;
    m_pos.z += dz;
    m_vel.x *= scale;
    m_vel.y *= scale;
    m_vel.z *= scale;
    m_pos.x -= m_fixedPos.x;
    m_pos.y -= m_fixedPos.y;
    m_pos.z -= m_fixedPos.z;
    static float s_minPosSqr = 0.0001f;
    float magSqr = m_pos.x * m_pos.x + m_pos.y * m_pos.y + m_pos.z * m_pos.z;
    float keep = 1.0f - damping;
    if (s_minPosSqr > magSqr * (keep * keep)) {
        m_pos.x *= damping;
        m_pos.y *= damping;
        m_pos.z *= damping;
    } else {
        float f = 1.0f - sqrtf(s_minPosSqr / magSqr);
        m_pos.x *= f;
        m_pos.y *= f;
        m_pos.z *= f;
    }
    m_pos.x += m_fixedPos.x;
    m_pos.y += m_fixedPos.y;
    m_pos.z += m_fixedPos.z;
    m_prevPos = m_pos;
    m_prevVel = m_vel;
}

// 0x8012EC54
// NONMATCHING: frame 0x78 vs 0x88 and scheduling (90.6%)
float PhThreeDOFData::GetImpulseScale(float dt, PhVector* v) {
    PhVector total = *v;
    PhVector vel;
    if (m_resting) {
        vel.x = 0.0f;
        vel.y = vel.x;
        vel.z = vel.x;
    } else {
        vel = m_vel;
        total.x += vel.x;
        total.y += vel.y;
        total.z += vel.z;
    }
    float bend = PhVectorDot(*v, m_bendAxis);
    float twist = PhVectorDot(total, m_twistAxis);
    if (ClampToLimits(m_angle + bend * dt, m_twist + dt * twist, v)) {
        if (PhVectorDot(*v, *v) < 0.000001f) {
            return 0.0f;
        }
    }
    float scale = 1.0f;
    float max = s_maxVelSqr;
    if (PhVectorDot(total, total) > max && bend > 0.000001f) {
        GetScale(v, PhVectorDot(vel, *v), PhVectorDot(vel, vel), max, &scale);
    }
    return scale;
}

// 0x8012EE30
// NONMATCHING: float register allocation (96.7%)
void PhThreeDOFData::GetScale(const PhVector* v, float vb, float bb, float maxSqr, float* out) {
    if (bb > maxSqr && vb > 0.0f) {
        *out = 0.0f;
        return;
    }
    float over = bb - maxSqr;
    float vv = v->x * v->x + v->y * v->y + v->z * v->z;
    float b = 2.0f * vb;
    *out = b * b - 4.0f * vv * over;
    if (*out >= 0.0f) {
        *out = sqrtf(*out);
        if (*out > 0.0f) {
            *out = *out - b;
        } else {
            *out = -*out - b;
        }
        if (*out < 0.0f) {
            *out = 0.0f;
        } else {
            *out = *out / (2.0f * vv);
        }
        if (*out > 1.0f) {
            *out = 1.0f;
        }
    } else {
        *out = 0.0f;
    }
}

// 0x8012EF4C
void PhThreeDOFData::Transform(rmt::Matrix* m) {
    if (!m_resting) {
        fn_801A2D70(m, &m_pos, &m_pos);
        fn_801A2D70(m, &m_vel, &m_vel);
        if (m_fixed) {
            fn_801A2D70(m, &m_fixedPos, &m_fixedPos);
        }
    }
}

// 0x8012EFC8
// NONMATCHING: scheduling (98.3%)
void PhThreeDOFData::Integrate(float dt, rmt::Matrix* m, PhDOFLink* link) {
    if (m_resting) {
        return;
    }
    m_pos.x += m_vel.x * dt;
    m_pos.y += m_vel.y * dt;
    m_pos.z += m_vel.z * dt;
    float magSqr = m_pos.x * m_pos.x + m_pos.y * m_pos.y + m_pos.z * m_pos.z;
    if (magSqr > s_minMotion * s_minMotion) {
        float range = m_upper - m_lower;
        if (magSqr > range * range) {
            float f = 1.0f - s_limitGain;
            m_pos.x *= f;
            m_pos.y *= f;
            m_pos.z *= f;
        }
        fn_80122020(&m_pos, m, s_maxRotStep);
        fn_80138F5C(link, *m);
        Constrain(dt, link);
    } else {
        Reset();
    }
}

// 0x8012F1A4
// NONMATCHING: stack slot of a temp (99.9%)
void PhThreeDOFData::Setup(PhDOFLink* link) {
    PhDOFData::Setup(link);
    if (m_limited) {
        static PhVector s_up(0.0f, 1.0f, 0.0f);
        PhDOFLink* parent = link->m_parent;
        float inv = 1.0f / parent->m_length;
        PhVector& dir = parent->m_dir;
        m_twistAxis.x = dir.x * inv;
        m_twistAxis.y = dir.y * inv;
        m_twistAxis.z = dir.z * inv;
        m_twist = PhVectorDot(m_pos, m_twistAxis);
        fn_801A3E64(&m_bendAxis, &link->m_parent->m_dir, &link->m_dir);
        fn_801A3EA0(&m_bendAxis);
        PhVector up;
        fn_801A2D70(&link->m_parent->m_matrix, &s_up, &up);
        if (PhVectorDot(up, m_bendAxis) < 0.0f) {
            m_bendAxis.x *= -1.0f;
            m_bendAxis.y *= -1.0f;
            m_bendAxis.z *= -1.0f;
        }
        if (PhVectorDot(m_pos, m_bendAxis) < 0.0f) {
            m_angle = -m_angle;
        }
    } else {
        float inv = 1.0f / link->m_length;
        m_twistAxis.x = link->m_dir.x * inv;
        m_twistAxis.y = link->m_dir.y * inv;
        m_twistAxis.z = link->m_dir.z * inv;
        m_twist = PhVectorDot(m_pos, m_twistAxis);
        float d = -m_twist;
        m_bendAxis.x = m_pos.x + m_twistAxis.x * d;
        m_bendAxis.y = m_pos.y + m_twistAxis.y * d;
        m_bendAxis.z = m_pos.z + m_twistAxis.z * d;
        fn_801A3EA0(&m_bendAxis);
    }
}

// 0x8012F4A8
// NONMATCHING: float register allocation (98.7%)
void PhThreeDOFData::Constrain(float dt, PhDOFLink* link) {
    Setup(link);
    PhVector zero(0.0f, 0.0f, 0.0f);
    float scale = GetImpulseScale(dt, &zero);
    if (scale < 1.0f) {
        m_vel.x *= scale;
        m_vel.y *= scale;
        m_vel.z *= scale;
        if (s_correctLimits) {
            if (PhAbs(m_twist) > s_maxTwist) {
                float over = m_twist;
                if (over > 0.0f) {
                    over -= s_maxTwist;
                } else {
                    over += s_maxTwist;
                }
                float c = over * s_limitGain;
                float d = -c;
                m_pos.x += m_twistAxis.x * d;
                m_pos.y += m_twistAxis.y * d;
                m_pos.z += m_twistAxis.z * d;
                m_twist -= c;
            }
            if (PhAbs(m_angle) > m_upper) {
                float over = m_angle;
                if (over > 0.0f) {
                    over -= m_upper;
                } else {
                    over += m_upper;
                }
                float c = over * s_limitGain;
                float d = -c;
                m_pos.x += m_bendAxis.x * d;
                m_pos.y += m_bendAxis.y * d;
                m_pos.z += m_bendAxis.z * d;
                m_angle -= c;
            }
        }
    }
}

// 0x8012F67C
// NONMATCHING: one register swap (99.99%)
bool PhThreeDOFData::ClampToLimits(float bend, float twist, PhVector* v) {
    bool clamped = false;
    if (PhAbs(twist) > s_maxTwist || bend >= m_upper || bend <= m_lower) {
        bool twistHit = false;
        bool bendHit = false;
        float vt = v->x * m_twistAxis.x + v->y * m_twistAxis.y + v->z * m_twistAxis.z;
        float vb = v->x * m_bendAxis.x + v->y * m_bendAxis.y + v->z * m_bendAxis.z;
        if (PhAbs(twist) > s_maxTwist && vt * twist >= 0.0f) {
            clamped = true;
            twistHit = true;
        }
        if (bend >= m_upper && vb >= 0.0f) {
            clamped = true;
            bendHit = true;
        } else if (bend <= m_lower && vb <= 0.0f) {
            clamped = true;
            bendHit = true;
        }
        static float s_bounce = 0.5f;
        if (twistHit && bendHit) {
            v->x = 0.0f;
            v->y = 0.0f;
            v->z = 0.0f;
        } else if (twistHit) {
            float d = -vt * s_bounce;
            v->x += m_twistAxis.x * d;
            v->y += m_twistAxis.y * d;
            v->z += m_twistAxis.z * d;
        } else if (bendHit) {
            float d = -vb * s_bounce;
            v->x += m_bendAxis.x * d;
            v->y += m_bendAxis.y * d;
            v->z += m_bendAxis.z * d;
        }
    }
    return clamped;
}

// 0x8012F894
void PhOneDOFData::Write(float** p) {
    **p = m_pos;
    (*p)++;
}

// 0x8012F8B0
// NONMATCHING: stream pointer load order (99.6%)
void PhOneDOFData::Read(rmt::Matrix* m, rmt::Matrix* out, float** p) {
    float angle = **p;
    (*p)++;
    if (PhAbs(angle) > s_minMotion) {
        PhVector w;
        fn_801A2D70(m, &m_localAxis, &w);
        w.x *= angle;
        w.y *= angle;
        w.z *= angle;
        fn_80122020(&w, out, s_maxRotStep);
    }
}

// 0x8012F958
void PhThreeDOFData::Write(float** p) {
    **p = m_pos.x;
    (*p)++;
    **p = m_pos.y;
    (*p)++;
    **p = m_pos.z;
    (*p)++;
}

// 0x8012F9A4
// NONMATCHING: stream pointer load order (99.0%)
void PhThreeDOFData::Read(rmt::Matrix* m, rmt::Matrix* out, float** p) {
    PhVector w;
    w.x = **p;
    (*p)++;
    w.y = **p;
    (*p)++;
    w.z = **p;
    (*p)++;
    if (w.x * w.x + w.y * w.y + w.z * w.z > s_minMotion * s_minMotion) {
        fn_80122020(&w, out, s_maxRotStep);
    }
}

// Inline virtuals emitted weak at the end of the TU, in vtable order.
// @rename 0x8012FA48 __dt__14PhThreeDOFDataFv
// @rename 0x8012FAA4 ClearImpulse__14PhThreeDOFDataFv
// @rename 0x8012FAB8 GetVelocity__14PhThreeDOFDataFP8PhVector
// @rename 0x8012FAD4 SetImpulse__14PhThreeDOFDataFPC8PhVector
// @rename 0x8012FAF0 GetImpulse__14PhThreeDOFDataFP8PhVector
// @rename 0x8012FB0C ScaleVelocity__14PhThreeDOFDataFfPC8PhVectorP8PhVector
// @rename 0x8012FB34 ProjectVelocity__14PhThreeDOFDataFPC8PhVectorP8PhVector
// @rename 0x8012FB50 TransformAxis__14PhThreeDOFDataFPQ23rmt6Matrix
// @rename 0x8012FB54 GetPosMagnitude__14PhThreeDOFDataFv
// @rename 0x8012FB94 GetVelMagnitude__14PhThreeDOFDataFv
// @rename 0x8012FBD4 __dt__12PhOneDOFDataFv
// @rename 0x8012FC30 ClearImpulse__12PhOneDOFDataFv
// @rename 0x8012FC3C GetVelocity__12PhOneDOFDataFP8PhVector
// @rename 0x8012FC68 SetImpulse__12PhOneDOFDataFPC8PhVector
// @rename 0x8012FC9C GetImpulse__12PhOneDOFDataFP8PhVector
// @rename 0x8012FCC8 GetAxis__12PhOneDOFDataFP8PhVectorPC8PhVectorP9PhDOFLink
// @rename 0x8012FCE4 Transform__12PhOneDOFDataFPQ23rmt6Matrix
// @rename 0x8012FCE8 TransformAxis__12PhOneDOFDataFPQ23rmt6Matrix
// @rename 0x8012FD18 GetVelMagnitude__12PhOneDOFDataFv
