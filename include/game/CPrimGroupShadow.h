#ifndef GAME_CPRIMGROUPSHADOW_H
#define GAME_CPRIMGROUPSHADOW_H

// The CPrimGroupShadow unit (src/game/CPrimGroupShadow.cpp): .text 0x800BC38C-0x800BF0DC.
// Projected (stencil volume) shadows of primitive groups, the shadow generator / renderer and
// the animated world objects (AnimatingTex / AnimatingObject).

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

// TODO(header): rmt::Vector (radmath)
#ifndef RMT_VECTOR_TODO
#define RMT_VECTOR_TODO
namespace rmt {
class Vector {
public:
    Vector() {}
    Vector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    Vector operator-(const Vector& v) const { return Vector(x - v.x, y - v.y, z - v.z); }
    Vector operator+(const Vector& v) const { return Vector(x + v.x, y + v.y, z + v.z); }
    Vector operator*(float s) const { return Vector(x * s, y * s, z * s); }
    void Scale(float s) {
        x *= s;
        y *= s;
        z *= s;
    }
    float Dot(const Vector& v) const { return x * v.x + y * v.y + z * v.z; }
    void Sub(const Vector& a, const Vector& b) {
        x = a.x - b.x;
        y = a.y - b.y;
        z = a.z - b.z;
    }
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
    rmt::Vector& Row(int i) { return *(rmt::Vector*)m[i]; }
    float m[4][4];
};
}
#endif
// end TODO(header)

// TODO(header): pure3d animation / drawables
class tFrameController : public tEntity {
public:
    virtual void Advance(float dt, bool update); // 0xC
};
class tAnimationFrameController : public tFrameController {};
struct tPoseJoint {
    unsigned char m_pad0[0x40];
    rmt::Matrix m_worldMatrix; // 0x40
    unsigned char m_pad80[0x10];
};
struct tPose {
    unsigned char m_pad0[0x10];
    tPoseJoint* m_joints; // 0x10
};
class tCompositeDrawable : public tEntity {
public:
    class DrawableElement {
    public:
        virtual tEntity* GetDrawable(); // 0x8
        unsigned char m_pad4[0xC];
        int m_poseIndex; // 0x10
    };
    virtual void Display(); // 0xC
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual tPose* GetPose(); // 0x34

    unsigned char m_pad10[0x3C];
    int m_numElements;            // 0x4C
    DrawableElement** m_elements; // 0x50
};
// end TODO(header)

// TODO(header): pddi colour
struct pddiColour {
    pddiColour() {}
    pddiColour(unsigned int c) : m_colour(c) {}
    pddiColour(int r, int g, int b, int a) { m_colour = (a << 24) | (r << 16) | (g << 8) | b; }
    unsigned int m_colour;
};
// end TODO(header)

// Light / projection setup shared by the shadows. vtable 0x80217174 (CShadowGenerator), size 0x38
class CShadowGenerator : public tRefCounted {
public:
    CShadowGenerator();
    virtual ~CShadowGenerator();
    void SetPosition(rmt::Vector position);

    rmt::Vector m_lightDir;  // 0x8
    rmt::Vector m_position;  // 0x14
    tRefCounted* m_unk20;    // 0x20
    float m_unk24;           // 0x24
    tRefCounted* m_unk28;    // 0x28
    float m_length;          // 0x2C shadow volume length
    unsigned char m_pad30[0x4];
    pddiColour m_colour;     // 0x34
};

// TODO(header): IRenderable (vtable 0x80205A94)
#ifndef GAME_IRENDERABLE_DECLARED
#define GAME_IRENDERABLE_DECLARED
class IRenderable {
public:
    virtual ~IRenderable() {}
    virtual void Display() = 0;
};
#endif
// end TODO(header)

// Draws the shadow pass (registered with the render engine). vtable 0x802170AC, size 0x3C
class ShadowRenderable : public IRenderable {
public:
    ShadowRenderable();
    virtual ~ShadowRenderable();
    virtual void Display();

    CShadowGenerator m_generator; // 0x4
};

// TODO(header): pure3d tDrawable / tPrimGroup
class tDrawable : public tEntity {
public:
    tDrawable() {}
    virtual ~tDrawable() {}
    virtual void Display() = 0; // 0xC
};
struct tVertexList {
    unsigned char m_pad0[0x10];
    rmt::Vector* m_positions; // 0x10
};
class tPrimGroup : public tRefCounted {
public:
    unsigned char m_pad8[0x4];
    int m_primType;           // 0xC
    unsigned char m_pad10[0x8];
    int m_numVertices;        // 0x18
    unsigned short* m_indices; // 0x1C
    tVertexList* m_vertices;  // 0x20
    int GetPrimType() { return m_primType; }
    int GetNumVertices() { return m_numVertices; }
};
// end TODO(header)

// Shadow volume of one primitive group: the triangles with their neighbours, face normals,
// light-facing flags and the silhouette edges. vtable 0x80217134, size 0x38
class CPrimGroupShadow : public tDrawable {
public:
    struct Triangle {
        unsigned short m_vertex[3];    // 0x0
        unsigned short m_neighbour[3]; // 0x6 0xFFFF: none
    };

    CPrimGroupShadow(tPrimGroup* primGroup);
    virtual ~CPrimGroupShadow();
    virtual void Display();
    int GetNumTriangles(int primType, int numVertices);
    void FindNeighbours();
    void Build();
    void FindSilhouette();
    void SetBlendMode2();
    void SetBlendMode3();
    void SetGenerator(CShadowGenerator* generator);

    unsigned short m_primType;       // 0x10
    unsigned short m_numTriangles;   // 0x12
    unsigned short m_numEdges;       // 0x14
    unsigned short m_maxEdges;       // 0x16
    Triangle* m_triangles;           // 0x18
    rmt::Vector* m_vertices;         // 0x1C
    rmt::Vector* m_normals;          // 0x20
    unsigned char* m_facing;         // 0x24
    unsigned short* m_edges;         // 0x28 pairs of vertex indices
    tPrimGroup* m_primGroup;         // 0x2C
    CShadowGenerator* m_generator;   // 0x30
    unsigned char m_pad34[0x4];
};

// An animated texture of the world. vtable 0x80217248, size 0x20
class AnimatingTex : public tEntity {
public:
    AnimatingTex();
    virtual ~AnimatingTex();
    void SetFrameController(tAnimationFrameController* controller);

    tAnimationFrameController* m_controller; // 0x10
    int m_unk14;                             // 0x14
    int m_unk18;                             // 0x18
    unsigned char m_pad1C[0x4];
};

class tWorldObject;

// An animated world object: a composite drawable whose elements are bound to world objects
// (moved with the pose joints). vtable 0x80217218, size 0x38
class AnimatingObject : public tEntity {
public:
    // A drawable element bound to a world object. size 0x14
    struct Binding {
        Binding();
        tWorldObject* m_object;                       // 0x0
        tCompositeDrawable::DrawableElement* m_element; // 0x4
        unsigned char m_pad8[0xC];
    };

    AnimatingObject();
    virtual ~AnimatingObject();
    void SetFrameController(tAnimationFrameController* controller);
    void SetDrawable(tCompositeDrawable* drawable);
    void Init();
    void Display();
    void Update(int elapsed);

    tAnimationFrameController* m_controller; // 0x10
    tCompositeDrawable* m_drawable;          // 0x14
    bool m_initialised;                      // 0x18
    Binding* m_bindings;                     // 0x1C
    int m_numBindings;                       // 0x20
    unsigned int m_frame;                    // 0x24 render frame of the last update
    int m_unk28;                             // 0x28
    int m_unk2C;                             // 0x2C
    bool m_broken;                           // 0x30 an object was knocked off: stop animating
    bool m_hidden;                           // 0x31 bound to world objects (not drawn itself)
};

#endif
