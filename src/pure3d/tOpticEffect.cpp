// UNIT-NOTE: the tOpticEffect TU: .text 0x8017BDB0-0x8017C3F0 (tOpticEffect, with the weak tEffect
// dtor 0x8017BE50 after its ctor), .data 0x80255F68-0x80256068 (RTTI records, vtables
// tOpticEffect 0x80255FF0 and tEffect 0x8025602C), .sdata2 0x802ABAA0-0x802ABAC0.
#pragma fp_contract off
#include "pure3d/tOpticEffect.h"
#include "pure3d/tCorona.h"
#include "pure3d/tEntityStore.h"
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

inline float LengthSqrXY(const rmt::Vector& v) {
    float d = v.x * v.x + v.y * v.y;
    return d;
}
inline bool InRange(float x, float lo, float hi) {
    bool inside = false;
    if (x >= lo && x <= hi) {
        inside = true;
    }
    return inside;
}
inline float Clamp(float x, float lo, float hi) {
    if (InRange(x, lo, hi)) {
        return x;
    }
    return (x > hi) ? hi : lo;
}

// 0x8017BDB0
tOpticEffect::tOpticEffect() {
    m_intensity = 0.0f;
    m_fadeRate = 0.2f;
    m_maxDistanceSqr = 0.0f;
    m_radius = 0.25f;
    m_position.x = 0.0f;
    m_position.y = 0.0f;
    m_position.z = 0.0f;
    m_hidden = false;
    m_frame = 0.0f;
    m_frameTime = 33.3f;
    m_elapsed = 0.0f;
    m_unk3C = false;
    m_unk3D = false;
    m_zWrite = false;
}

// @rename 0x8017BE50 __dt__7tEffectFv

// 0x8017BEC4
tOpticEffect::~tOpticEffect() {}

// 0x8017BF48
void tOpticEffect::SetFrame(float frame) {
    m_frame = frame;
    if (0.0f == m_frame) {
        Reset();
    }
}

// 0x8017BF88
float tOpticEffect::GetFrame() {
    return m_frame;
}

// 0x8017BF90
void tOpticEffect::Advance(float deltaTime) {
    float frames = deltaTime / m_frameTime;
    m_elapsed += frames;
    m_frame += frames;
}

// 0x8017BFB4
void tOpticEffect::Reset() {
    m_elapsed = 0.0f;
    m_frame = 0.0f;
}

// 0x8017BFC4
// NONMATCHING: stack offsets only (frame size right, the three vectors sit 4 bytes lower)
void tOpticEffect::Display() {
    rmt::Vector cam;
    rmt::Vector world;
    rmt::Vector screen;
    tView* view = p3dCtx()->GetView();
    if (view == 0) {
        return;
    }
    tCamera* camera = view->m_camera;
    if (camera == 0) {
        return;
    }
    p3dCtx()->WorldToView(m_position, &world);
    camera->WorldToCamera(world, &cam);
    camera->CameraToView(cam, &screen);
    if (cam.z < camera->GetNearPlane()) {
        return;
    }

    bool visible = !m_hidden;
    if (visible) {
        visible &= camera->SphereVisible(cam, m_radius);
    }
    if (visible) {
        if (m_intensity < 1.0f) {
            if (m_fadeRate <= 0.0f || rmt::Epsilon(m_fadeRate, 0.0000001f)) {
                m_intensity = 1.0f;
            } else {
                m_intensity += m_elapsed * m_fadeRate;
                m_intensity = Clamp(m_intensity, 0.0f, 1.0f);
            }
        } else {
            m_intensity = 1.0f;
        }
    } else {
        if (m_intensity > 0.0f) {
            if (m_fadeRate <= 0.0f) {
                m_intensity = 0.0f;
            } else {
                m_intensity -= m_elapsed * m_fadeRate;
                m_intensity = Clamp(m_intensity, 0.0f, 1.0f);
            }
        } else {
            m_intensity = 0.0f;
        }
    }

    float intensity = m_intensity;
    if (m_maxDistanceSqr > 0.0f) {
        float distSqr = LengthSqrXY(screen);
        if (distSqr > 0.0f) {
            if (distSqr > m_maxDistanceSqr) {
                return;
            }
            intensity *= (m_maxDistanceSqr - distSqr) / m_maxDistanceSqr;
        }
    }

    bool zWrite = p3dPddi()->GetZWrite();
    p3dPddi()->SetZWrite(m_zWrite & zWrite);
    bool unkF4 = p3dPddi()->GetUnkF4();
    p3dPddi()->SetUnkF0(m_unk3D);
    bool unkE4 = p3dPddi()->GetUnkE4();
    p3dPddi()->SetUnkE0(m_unk3C);
    DisplayEffect(world, intensity);
    p3dPddi()->SetUnkE0(unkE4);
    p3dPddi()->SetUnkF0(unkF4);
    p3dPddi()->SetZWrite(zWrite);
    m_elapsed = 0.0f;
}

// 0x8017C3E0
void tOpticEffect::SetVisible(bool hidden) {
    m_hidden = hidden;
}

// 0x8017C3E8
bool tOpticEffect::LastFrameReached() {
    return true;
}
