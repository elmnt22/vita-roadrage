// UNIT-NOTE: the tCorona TU: .text 0x8017C3F0-0x8017CB04, .data 0x80256068-0x80256158 (RTTI
// records, vtable 0x8025611C), .sdata 0x802A6978 (__RTTI__7tCorona), .sdata2 0x802ABAC0-0x802ABAD0.
#pragma fp_contract off
#define PURE3D_TMATRIXSTACK_REAL
#include "pure3d/tCorona.h"
#include "pure3d/tShader.h"
#include "pure3d/tEntityStore.h"
#include "pure3d/tMatrixStack.h"
#include "pure3d/tView.h"
#include "pure3d/tCamera.h"

// TODO(header): pddiRenderContext / gcPrimStream (pddi GameCube prim stream)
#ifndef PURE3D_PDDI_OPTIC_TODO
#define PURE3D_PDDI_OPTIC_TODO
class gcPrimStream {
public:
    struct Position {
        float x, y, z;
    };
    struct TexCoord {
        float u, v;
    };
    struct Vert {
        Position position;    // 0x0
        float normal[3];      // 0xC
        float uv[4][2];       // 0x18
        unsigned int colour;  // 0x38, stored RGBA
    };

    void Next();
    void Colour(tColour c) {
        unsigned int v = c.c;
        m_verts[m_current].colour = (((v >> 16) & 0xFF) << 24) | (((v >> 8) & 0xFF) << 16) |
                                    ((v & 0xFF) << 8) | (v >> 24);
    }
    void UV(float u, float v) {
        m_verts[m_current].uv[0][0] = u;
        m_verts[m_current].uv[0][1] = v;
    }
    void Vertex(const Position& p, tColour c, const TexCoord& uv) {
        m_verts[m_current].position = p;
        unsigned int v = c.c;
        m_verts[m_current].colour = (((v >> 16) & 0xFF) << 24) | (((v >> 8) & 0xFF) << 16) |
                                    ((v & 0xFF) << 8) | (v >> 24);
        *(TexCoord*)m_verts[m_current].uv[0] = uv;
        Next();
    }
    void Coord(float x, float y, float z) {
        m_verts[m_current].position.x = x;
        m_verts[m_current].position.y = y;
        m_verts[m_current].position.z = z;
    }

    unsigned char m_pad0[0x14];
    int m_current;   // 0x14
    Vert m_verts[4]; // 0x18
};
class pddiRenderContext {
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
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual gcPrimStream* BeginPrims(pddiShader* shader, int type, int vertexType, int count); // 0x74
    virtual void EndPrims(gcPrimStream* stream); // 0x78
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void SetUnkE0(bool value); // 0xE0
    virtual bool GetUnkE4();           // 0xE4
    virtual void vfE8();
    virtual void vfEC();
    virtual void SetUnkF0(bool value); // 0xF0
    virtual bool GetUnkF4();           // 0xF4
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void SetZWrite(bool enable); // 0x148
    virtual bool GetZWrite();            // 0x14C
};
inline tContext* p3dCtx() {
    tContext* context = p3dContext();
    return context;
}
inline pddiRenderContext* p3dPddi() {
    tContext* context = p3dContext();
    return context->GetRenderContext();
}
#endif
// end TODO(header)

// tColour channel helpers (packed ARGB)
inline int ColourRed(const tColour& c) { return (c.c >> 16) & 0xFF; }
inline int ColourGreen(const tColour& c) { return (c.c >> 8) & 0xFF; }
inline int ColourBlue(const tColour& c) { return c.c & 0xFF; }
inline void SetRed(tColour& c, int r) { c.c = (c.c & 0xFF00FFFF) | ((r & 0xFF) << 16); }
inline void SetGreen(tColour& c, int g) { c.c = (c.c & 0xFFFF00FF) | ((g & 0xFF) << 8); }
inline void SetBlue(tColour& c, int b) { c.c = (c.c & 0xFFFFFF00) | (b & 0xFF); }
inline int ColourAlpha(const tColour& c) { return c.c >> 24; }
inline void SetAlpha(tColour& c, int a) { c.c = (c.c & 0xFFFFFF) | (a << 24); }
inline void SetRGBA(tColour& c, int r, int g, int b, int a) {
    SetRed(c, r);
    SetGreen(c, g);
    SetBlue(c, b);
    SetAlpha(c, a);
}

// 0x8017C3F0
tCorona::tCorona() : m_shader(0), m_colour(0xFFFFFFFF) {
    m_frameDelay = 1;
    m_numFrames = 1;
    m_halfWidth = 1.0f;
    m_halfHeight = 1.0f;
    m_fixedSize = true;
}

// 0x8017C458
tCorona::~tCorona() {
    if (m_shader) {
        m_shader->Release();
        m_shader = 0;
    }
}

// 0x8017C4D4
void tCorona::SetColour(tColour colour) {
    m_colour = colour;
}

// 0x8017C4E0
void tCorona::SetShader(tShader* shader) {
    tRefCounted* p = shader;
    if (p) {
        p->AddRef();
    }
    if (m_shader) {
        m_shader->Release();
    }
    m_shader = shader;
}

// 0x8017C538
// NONMATCHING: frame 0x170 vs 0x208 and the colour build (rlwimi chain through stack temps) is
// scheduled differently; the matrix transform and the four vertices match
void tCorona::DisplayEffect(const rmt::Vector& position, float intensity) {
    tColour colour;
    SetRGBA(colour, (int)(intensity * ColourRed(m_colour)), (int)(intensity * ColourGreen(m_colour)),
            (int)(intensity * ColourBlue(m_colour)), ColourAlpha(m_colour));
    float halfWidth = m_halfWidth;
    float halfHeight = m_halfHeight;
    rmt::Matrix view = *p3dCtx()->GetView()->m_camera->GetWorldToCameraMatrix();
    float x = view.m[0][0] * position.x + view.m[1][0] * position.y + view.m[2][0] * position.z + view.m[3][0];
    float y = view.m[0][1] * position.x + view.m[1][1] * position.y + view.m[2][1] * position.z + view.m[3][1];
    float z = view.m[0][2] * position.x + view.m[1][2] * position.y + view.m[2][2] * position.z + view.m[3][2];
    if (!m_fixedSize) {
        halfWidth *= z;
        halfHeight *= z;
    }
    float cell = 1.0f / m_numFrames;
    int frame = ((int)m_frame / m_frameDelay) % m_numFrames;
    float u0 = cell * frame;
    float u1 = u0 + cell;

    p3dCtx()->GetMatrixStack(0)->Push();
    p3dCtx()->GetMatrixStack(0)->LoadIdentity();
    pddiShader* shader = m_shader->m_shader;
    gcPrimStream* stream = p3dPddi()->BeginPrims(shader, 1, 0x21, 4);
    stream->Colour(colour);
    stream->UV(u0, 1.0f);
    stream->Coord(x - halfWidth, y + halfHeight, z);
    stream->Next();
    stream->Colour(colour);
    stream->UV(u1, 1.0f);
    stream->Coord(x + halfWidth, y + halfHeight, z);
    stream->Next();
    stream->Colour(colour);
    stream->UV(u0, 0.0f);
    stream->Coord(x - halfWidth, y - halfHeight, z);
    stream->Next();
    stream->Colour(colour);
    stream->UV(u1, 0.0f);
    stream->Coord(x + halfWidth, y - halfHeight, z);
    stream->Next();
    p3dPddi()->EndPrims(stream);
    p3dCtx()->GetMatrixStack(0)->Pop();
}
