#ifndef GAME_PHIZAICOLLSOLVER_H
#define GAME_PHIZAICOLLSOLVER_H

// The PhizAICollSolver TU: .text 0x8008F350-0x80090D0C (plus the weak PhBody::vf5C at
// 0x80090D0C), .data 0x80213148-0x802131CF (RTTI names, base lists, vtable), .sdata
// 0x802A2D50-0x802A2D6F, .sdata2 0x802AA7D0-0x802AA80F.
// The game's collision solver: PhCollSolver plus the game rules for cars against walls,
// static objects and breakables. Owned by PhizSim (m_solver), which it reports collisions to.

class PhizSim;
class PhObj;
class PhBody;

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

// TODO(header): PhSymMat (symmetric 3x3 matrix, vtable 0x8024D3B4, dtor 0x8013BE34)
#ifndef GAME_PHSYMMAT_TODO
#define GAME_PHSYMMAT_TODO
class PhSymMat {
public:
    virtual ~PhSymMat();
    float m_xx, m_yy, m_zz, m_xy, m_xz, m_yz; // 0x4
};
#endif
// end TODO(header)

// TODO(header): PhContact (one collision between two PhObjs, size 0x94)
#ifndef GAME_PHCONTACT_TODO
#define GAME_PHCONTACT_TODO
struct PhContact {
    PhObj* m_obj0;          // 0x0
    PhObj* m_obj1;          // 0x4
    PhVector m_normal;      // 0x8 (from obj1 towards obj0)
    float m_depth;          // 0x14
    bool m_active;          // 0x18
    bool m_unk19;           // 0x19
    bool m_valid;           // 0x1A
    PhBody* m_body0;        // 0x1C
    PhBody* m_body1;        // 0x20
    bool m_unk24;           // 0x24
    PhSymMat m_mat0;        // 0x28
    PhSymMat m_mat1;        // 0x44
    PhSymMat m_mat2;        // 0x60
    float m_unk7C, m_unk80, m_unk84, m_unk88, m_unk8C, m_unk90; // 0x7C
};
#endif
// end TODO(header)

// TODO(header): AccessCounter (vtable 0x8024D958): intrusive reference count at 0x4
#ifndef GAME_ACCESSCOUNTER_TODO
#define GAME_ACCESSCOUNTER_TODO
class AccessCounter {
public:
    virtual ~AccessCounter();
    int m_count; // 0x4
};
#endif
// end TODO(header)

// TODO(header): PhCollisionList (pure3d physics pointer list of contacts)
#ifndef GAME_PHCOLLISIONLIST_TODO
#define GAME_PHCOLLISIONLIST_TODO
class PhCollisionList {
public:
    virtual ~PhCollisionList();
    unsigned char m_locked;   // 0x4
    unsigned char m_pad5[3];
    int m_count;              // 0x8
    int m_unkC;               // 0xC
    PhContact** m_items;      // 0x10
};
#endif
// end TODO(header)

// TODO(header): PhCollSolver (vtable 0x8024BCEC, size 0x60)
#ifndef GAME_PHCOLLSOLVER_TODO
#define GAME_PHCOLLSOLVER_TODO
class PhCollSolver : public AccessCounter {
public:
    PhCollSolver();
    virtual ~PhCollSolver();
    virtual void Solve(void* env, PhCollisionList* list);           // 0x8012BB08
    virtual void SolveContact();                                    // 0x8012BC18
    virtual bool fn_8012BF64(PhBody* a, PhBody* b, PhVector* point, PhSymMat* mat,
                             PhVector* impulse);                    // 0x8012BF64
    virtual void fn_8012C0D0(PhBody* body, unsigned char flag);     // 0x8012C0D0
    virtual void fn_8012C618();                                     // 0x8012C618

    PhCollisionList* m_list;  // 0x8
    void* m_env;              // 0xC
    PhContact* m_contact;     // 0x10
    PhVector m_point0;        // 0x14
    PhVector m_point1;        // 0x20
    PhVector m_vel0;          // 0x2C
    PhVector m_vel1;          // 0x38
    PhVector m_relVel;        // 0x44
    float m_normalVel;        // 0x50
    float m_unk54;            // 0x54
    bool m_done;              // 0x58 (cleared by SolveContact when another pass is needed)
    bool m_firstPass;         // 0x59
    unsigned char m_unk5A;    // 0x5A
    bool m_sameGroup;         // 0x5B
    unsigned char m_unk5C;    // 0x5C
    unsigned char m_pad5D[3];
};
#endif
// end TODO(header)

// vtable 0x8021319C, size 0x88
class PhizAICollSolver : public PhCollSolver {
public:
    PhizAICollSolver();
    virtual ~PhizAICollSolver();
    virtual void Solve(void* env, PhCollisionList* list);
    virtual void SolveContact();

    static int s_maxPasses; // lbl_802A2D50 (3)

    unsigned char m_pad60[4];
    bool m_staticHit;         // 0x64 (a car already hit a static object this solve)
    unsigned char m_pad65[3];
    int m_unk68;              // 0x68
    int m_unk6C;              // 0x6C
    int m_unk70;              // 0x70
    int m_unk74;              // 0x74
    int m_unk78;              // 0x78
    int m_unk7C;              // 0x7C
    int m_unk80;              // 0x80
    PhizSim* m_sim;           // 0x84
};

#endif
