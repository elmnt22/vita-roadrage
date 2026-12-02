// UNIT-NOTE: the tVertexList TU: .text 0x80163758-0x8016443C (ctor, its weak pddiVector2 ctor,
// dtor, the two prim-stream writers, tVertexListLoader::LoadObject).
#define PURE3D_TCHUNKFILE_IMPL
#include "pure3d/tVertexList.h"
#include "pure3d/tChunkFile.h"

// No pure3d TU uses fused multiply-add (no fmadds anywhere in the pure3d asm).
#pragma fp_contract off

// TODO(header): tColour (game/SkidMark.h has a stand-in under the same guard without the ctors)
#ifndef P3D_TCOLOUR_TODO
#define P3D_TCOLOUR_TODO
class tColour {
public:
    tColour() {}
    tColour(int r, int g, int b, int a = 255) { c = b | (g << 8) | (r << 16) | (a << 24); }
    int Alpha() const { return c >> 24; }
    int Red() const { return (c >> 16) & 0xFF; }
    int Green() const { return (c >> 8) & 0xFF; }
    int Blue() const { return c & 0xFF; }
    unsigned int c;
};
#endif
// end TODO(header)

// TODO(header): pddiVector2 (pddi texture coordinate)
class pddiVector2 {
public:
    pddiVector2() {}
    void Set(float u_, float v_) {
        u = u_;
        v = v_;
    }
    float u, v;
};
// end TODO(header)

// TODO(header): pddiPrimStream (abstract pddi vertex sink, only the slots used here)
class pddiPrimStream {
public:
    virtual void Coord(float x, float y, float z);                                       // 0x08
    virtual void Normal(float x, float y, float z);                                      // 0x0C
    virtual void Colour(tColour c);                                                      // 0x10
    virtual void UV(float u, float v, int channel);                                      // 0x14
    virtual void vf18();
    virtual void vf1C();
    void End() {}
    virtual void vf20();
    virtual void Vertex(const rmt::Vector& v, tColour c);                                // 0x24
    virtual void Vertex(const rmt::Vector& v, const rmt::Vector& n);                     // 0x28
    virtual void Vertex(const rmt::Vector& v, const pddiVector2& uv);                    // 0x2C
    virtual void Vertex(const rmt::Vector& v, tColour c, const pddiVector2& uv);         // 0x30
    virtual void Vertex(const rmt::Vector& v, const rmt::Vector& n, const pddiVector2& uv); // 0x34
};
// end TODO(header)

// TODO(header): gcPrimStream (pddi GameCube prim stream; Next is weak in game/DebugInfo.cpp)
#ifndef GCPRIMSTREAM_E14_TODO
#define GCPRIMSTREAM_E14_TODO
class gcPrimStream {
public:
    struct Vert {
        rmt::Vector position; // 0x0
        rmt::Vector normal;   // 0xC
        pddiVector2 uv[4];    // 0x18
        unsigned int colour;  // 0x38, stored RGBA
    };

    void Next(); // 0x800527D0
    void End() { Next(); }
    void Coord(float x, float y, float z) {
        m_verts[m_current].position.x = x;
        m_verts[m_current].position.y = y;
        m_verts[m_current].position.z = z;
    }
    void Normal(float x, float y, float z) {
        m_verts[m_current].normal.x = x;
        m_verts[m_current].normal.y = y;
        m_verts[m_current].normal.z = z;
    }
    void Colour(tColour c) {
        unsigned int rgba = (c.Red() << 24) | (c.Green() << 16) | (c.Blue() << 8) | c.Alpha();
        m_verts[m_current].colour = rgba;
    }
    void UV(float u, float v, int channel) {
        m_verts[m_current].uv[channel].u = u;
        m_verts[m_current].uv[channel].v = v;
    }
    void Vertex(const rmt::Vector& v, tColour c) {
        m_verts[m_current].position = v;
        m_verts[m_current].colour = (c.Red() << 24) | (c.Green() << 16) | (c.Blue() << 8) | c.Alpha();
        Next();
    }
    void Vertex(const rmt::Vector& v, const rmt::Vector& n) {
        m_verts[m_current].position = v;
        m_verts[m_current].normal = n;
        Next();
    }
    void Vertex(const rmt::Vector& v, const pddiVector2& uv) {
        m_verts[m_current].position = v;
        m_verts[m_current].uv[0] = uv;
        Next();
    }
    void Vertex(const rmt::Vector& v, tColour c, const pddiVector2& uv) {
        m_verts[m_current].position = v;
        m_verts[m_current].colour = (c.Red() << 24) | (c.Green() << 16) | (c.Blue() << 8) | c.Alpha();
        m_verts[m_current].uv[0] = uv;
        Next();
    }
    void Vertex(const rmt::Vector& v, const rmt::Vector& n, const pddiVector2& uv) {
        m_verts[m_current].position = v;
        m_verts[m_current].normal = n;
        m_verts[m_current].uv[0] = uv;
        Next();
    }

    unsigned char m_pad0[0x14];
    int m_current;   // 0x14 vertex being filled (double-buffered)
    Vert m_verts[2]; // 0x18
};
#endif
// end TODO(header)

// 0x80163758
tVertexList::tVertexList(int count, unsigned int format) {
    m_format = format;
    m_count = count;
    m_normals = 0;
    m_colours = 0;
    m_coords = new rmt::Vector[m_count];
    if (m_format & 0x10) {
        m_normals = new rmt::Vector[m_count];
    }
    if (m_format & 0x20) {
        m_colours = new tColour[m_count];
    }
    for (int i = 0; i < 4; i++) {
        m_uv[i] = 0;
        if (i < (int)(m_format & 0xF)) {
            m_uv[i] = new pddiVector2[m_count];
        }
    }
}

// @rename 0x801638C0 __ct__11pddiVector2Fv

// 0x801638C4
tVertexList::~tVertexList() {
    delete[] m_coords;
    delete[] m_normals;
    delete[] m_colours;
    delete[] m_uv[0];
    delete[] m_uv[1];
    delete[] m_uv[2];
    delete[] m_uv[3];
}

// Both stream writers share one body (a template over the stream type in the original, judging
// by the identical code and register allocation).
template <class T>
inline void tVertexListSend(tVertexList* list, T* stream, int start, int count) {
    // Three Vector-sized frame slots the original reserves (unexplained: unused class-type
    // locals are the only form found that reserves them without changing the code).
    rmt::Vector a, b, c;
    rmt::Vector* coords = list->m_coords;
    tColour* colours = list->m_colours;
    rmt::Vector* normals = list->m_normals;
    pddiVector2* uv0 = list->m_uv[0];
    pddiVector2* uv1 = list->m_uv[1];
    pddiVector2* uv2 = list->m_uv[2];
    pddiVector2* uv3 = list->m_uv[3];
    int i;
    switch (list->m_format) {
    case 0x20:
        for (i = start; i < start + count; i++) {
            stream->Vertex(coords[i], colours[i]);
        }
        break;
    case 0x10:
        for (i = start; i < start + count; i++) {
            stream->Vertex(coords[i], normals[i]);
        }
        break;
    case 0x1:
        for (i = start; i < start + count; i++) {
            stream->Vertex(coords[i], uv0[i]);
        }
        break;
    case 0x21:
        for (i = start; i < start + count; i++) {
            stream->Vertex(coords[i], colours[i], uv0[i]);
        }
        break;
    case 0x11:
        for (i = start; i < start + count; i++) {
            stream->Vertex(coords[i], normals[i], uv0[i]);
        }
        break;
    default:
        for (i = start; i < start + count; i++) {
            if (normals) {
                stream->Normal(normals[i].x, normals[i].y, normals[i].z);
            }
            if (colours) {
                stream->Colour(colours[i]);
            }
            if (uv0) {
                stream->UV(uv0[i].u, uv0[i].v, 0);
            }
            if (uv1) {
                stream->UV(uv1[i].u, uv1[i].v, 1);
            }
            if (uv2) {
                stream->UV(uv2[i].u, uv2[i].v, 2);
            }
            if (uv3) {
                stream->UV(uv3[i].u, uv3[i].v, 3);
            }
            stream->Coord(coords[i].x, coords[i].y, coords[i].z);
            stream->End();
        }
        break;
    }
}

// 0x8016397C
void tVertexList::fn_8016397C(gcPrimStream* stream, int start, int count) {
    tVertexListSend(this, stream, start, count);
}

// 0x80163EE4
void tVertexList::fn_80163EE4(pddiPrimStream* stream, int start, int count) {
    tVertexListSend(this, stream, start, count);
}

// One vertex as stored in the chunk (11 words).
struct tVertexListData {
    rmt::Vector coord;  // 0x0
    rmt::Vector normal; // 0xC
    tColour colour;     // 0x18
    pddiVector2 uv;     // 0x1C
    float unk24[2];     // 0x24
};

// 0x80164298
tVertexList* tVertexListLoader::LoadObject(tChunkFile* file, unsigned int format) {
    if (file->GetCurrentID() != 0x3101) {
        return 0;
    }
    long count = file->GetLong();
    int type = file->GetLong();
    unsigned int fileFormat = 0;
    switch (type) {
    case 0:
        fileFormat = 0x20;
        break;
    case 1:
        fileFormat = 0x10;
        break;
    case 2:
        fileFormat = 0x1;
        break;
    case 4:
        fileFormat = 0x11;
        break;
    case 3:
        fileFormat = 0x21;
        break;
    }
    fileFormat &= format;
    tVertexList* list = new tVertexList(count, fileFormat);
    rmt::Vector* coords = list->m_coords;
    rmt::Vector* normals = list->m_normals;
    tColour* colours = list->m_colours;
    pddiVector2* uv = list->m_uv[0];
    for (int i = 0; i < count; i++) {
        tVertexListData data;
        file->GetData(&data, 11, 4);
        coords->Set(data.coord.x, data.coord.y, data.coord.z);
        coords++;
        if (normals) {
            normals->Set(data.normal.x, data.normal.y, data.normal.z);
            normals++;
        } else if (colours) {
            *colours = data.colour;
            colours++;
        }
        if (uv) {
            pddiVector2 t = data.uv;
            uv->Set(t.u, t.v);
            uv++;
        }
    }
    return list;
}
