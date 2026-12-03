// UNIT-NOTE: the tLensFlare TU: .text 0x8017CB04-0x8017D33C, .data 0x80256158-0x80256258
// (RTTI records, vtable 0x80256218), .sdata2 0x802ABAD0-0x802ABAE8.
#pragma fp_contract off
#define PURE3D_TMATRIXSTACK_REAL
#include "pure3d/tLensFlare.h"
#include "pure3d/tShader.h"
#include "pure3d/tEntityStore.h"
#include "pure3d/tMatrixStack.h"
#include "pure3d/tView.h"
#include "pure3d/tCamera.h"

// TODO(header): pddiRenderContext / gcPrimStream (pddi GameCube prim stream)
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

// 0x8017CB04
tLensFlare::tLensFlare(unsigned int numFlares) : m_numFlares(numFlares), m_flares(0) {
    Flare* flares = new Flare[m_numFlares];
    m_flares = flares;
    for (unsigned int i = 0; i < m_numFlares; i++) {
        m_flares[i].shader = 0;
        m_flares[i].colour.c = 0xFFFFFFFF;
        m_flares[i].distance = 0.0f;
        m_flares[i].halfWidth = 0.5f;
        m_flares[i].halfHeight = 0.5f;
    }
}

// @rename 0x8017CBFC __ct__Q210tLensFlare5FlareFv

// 0x8017CC00
tLensFlare::~tLensFlare() {
    for (unsigned int i = 0; i < m_numFlares; i++) {
        Flare& flare = m_flares[i];
        if (flare.shader) {
            flare.shader->Release();
            flare.shader = 0;
        }
    }
    delete[] m_flares;
}

// 0x8017CCA8
void tLensFlare::SetShader(unsigned int index, tShader* shader) {
    Flare& flare = m_flares[index];
    tRefCounted* p = shader;
    if (p) {
        p->AddRef();
    }
    if (flare.shader) {
        flare.shader->Release();
    }
    flare.shader = shader;
}

// 0x8017CD08
void tLensFlare::SetColour(unsigned int index, tColour colour) {
    m_flares[index].colour = colour;
}

// 0x8017CD20
void tLensFlare::SetDistance(unsigned int index, float distance) {
    m_flares[index].distance = distance;
}

// 0x8017CD34
void tLensFlare::SetWidth(unsigned int index, float width) {
    m_flares[index].halfWidth = 0.5f * width;
}

// 0x8017CD50
void tLensFlare::SetHeight(unsigned int index, float height) {
    m_flares[index].halfHeight = 0.5f * height;
}

// 0x8017CD6C
// NONMATCHING: frame size / stack offsets and the colour build scheduling (same as tCorona);
// the quad corner math and the six vertex emits match
void tLensFlare::DisplayEffect(const rmt::Vector& position, float intensity) {
    if (m_numFlares == 0) {
        return;
    }
    Flare* flares = m_flares;
    Flare* flare = flares;
    Flare* end = flares + m_numFlares;
    rmt::Vector pos;
    p3dCtx()->GetView()->m_camera->WorldToCamera(position, &pos);
    p3dCtx()->GetMatrixStack(0)->Push();
    p3dCtx()->GetMatrixStack(0)->LoadIdentity();
    pddiShader* shader = flares->shader->m_shader;
    gcPrimStream* stream = p3dPddi()->BeginPrims(shader, 0, 0x21, (end - flare) * 6);
    for (; flare < end; flare++) {
        tColour colour;
        SetRGBA(colour, (int)(intensity * ColourRed(flare->colour)), (int)(intensity * ColourGreen(flare->colour)),
                (int)(intensity * ColourBlue(flare->colour)), ColourAlpha(flare->colour));
        float x = pos.x - pos.x * flare->distance;
        float y = pos.y - pos.y * flare->distance;
        float halfWidth = flare->halfWidth * pos.z;
        float halfHeight = flare->halfHeight * pos.z;
        gcPrimStream::Position p3, p2, p1, p0;
        gcPrimStream::TexCoord uv3, uv2, uv1, uv0;
        p3.x = x + halfWidth;
        p2.x = x - halfWidth;
        p1.x = x - halfWidth;
        p0.x = x + halfWidth;
        p3.y = y + halfHeight;
        p2.y = y + halfHeight;
        p1.y = y - halfHeight;
        p0.y = y - halfHeight;
        p3.z = pos.z;
        p2.z = pos.z;
        p1.z = pos.z;
        p0.z = pos.z;
        uv3.u = 1.0f;
        uv3.v = 1.0f;
        uv2.u = 0.0f;
        uv2.v = 1.0f;
        uv1.u = 0.0f;
        uv1.v = 0.0f;
        uv0.u = 1.0f;
        uv0.v = 0.0f;
        stream->Vertex(p3, colour, uv3);
        stream->Vertex(p1, colour, uv1);
        stream->Vertex(p2, colour, uv2);
        stream->Vertex(p3, colour, uv3);
        stream->Vertex(p0, colour, uv0);
        stream->Vertex(p1, colour, uv1);
    }
    p3dPddi()->EndPrims(stream);
    p3dCtx()->GetMatrixStack(0)->Pop();
}
