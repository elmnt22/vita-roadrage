// UNIT-NOTE: the prim group TU: .text 0x80155D3C-0x8015A268, .data 0x8024FAA8-0x80250A00
// (compressed-normal table, "p3d_default", three jumptables, RTTI, the eight vtables).
#define PURE3D_TCHUNKFILE_IMPL
#include "pure3d/tPrimGroup.h"
#include "pure3d/tChunkFile.h"
#include "pure3d/tEntityStore.h"
#include "pure3d/tShader.h"
#include "pure3d/tVertexList.h"

// No pure3d TU uses fused multiply-add (no fmadds anywhere in the pure3d asm).
#pragma fp_contract off

extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void DCFlushRange(void* addr, unsigned int size);
extern "C" void* fn_801634D8(unsigned long size); // pure3d temp allocation
extern "C" void fn_80163500(void* p);              // its free

#ifndef PURE3D_TCOLOUR_TODO
#define PURE3D_TCOLOUR_TODO
// pure3d tColour (packed ARGB, passed by value)
struct tColour {
    tColour() {}
    tColour(unsigned int v) : c(v) {}
    unsigned int c; // 0x0
};
#endif

// TODO(header): pddi (no pddi headers yet; only what this TU uses)
struct pddiVector2 {
    float u, v;
};

class pddiPrimBufferStream {
public:
    virtual void Coord(float x, float y, float z) = 0;                         // 0x08
    virtual void Normal(float x, float y, float z) = 0;                        // 0x0C
    virtual void Colour(tColour colour) = 0;                                   // 0x10
    virtual void UV(float u, float v, int channel) = 0;                        // 0x14
    virtual void vf18() = 0;                                                   // 0x18
    virtual void MatrixIndices(int i0, int i1, int i2, int i3) = 0;            // 0x1C
    virtual void Weights(float w0, float w1, float w2) = 0;                    // 0x20
    virtual void vf24() = 0;                                                   // 0x24
    virtual void Vertex(const rmt::Vector* position, const rmt::Vector* normal) = 0; // 0x28
    virtual void vf2C() = 0;                                                   // 0x2C
    virtual void vf30() = 0;                                                   // 0x30
    virtual void vf34() = 0;                                                   // 0x34
    virtual void Next() = 0;                                                   // 0x38
    virtual void vf3C() = 0;                                                   // 0x3C
    virtual void* GetMemImage() = 0;                                           // 0x40
    virtual void vf44() = 0;                                                   // 0x44
    virtual void SetMemImageParam(int param) {}                                // 0x48 (weak 0x80159608)
};

class pddiPrimBuffer {
public:
    virtual void AddRef();                                                     // 0x08
    virtual void Release();                                                    // 0x0C
    virtual void vf10();                                                       // 0x10
    virtual void vf14();                                                       // 0x14
    virtual void Create(int primType, unsigned int format, int unk, int numVertices,
                        int numIndices) = 0;                                   // 0x18
    virtual void SetMemImage(int size, void* data) = 0;                        // 0x1C
    virtual void SetIndexImageSize(int size) = 0;                              // 0x20
    virtual pddiPrimBufferStream* GetStream() = 0;                             // 0x24
    virtual void CloseStream(pddiPrimBufferStream* stream) = 0;                // 0x28
    virtual void* GetIndexImage() = 0;                                         // 0x2C
    virtual void SetIndexCount(int count) = 0;                                 // 0x30
    virtual void SetIndices(unsigned short* indices, int count) = 0;           // 0x34
    virtual void vf38();                                                       // 0x38
    virtual void vf3C();                                                       // 0x3C
    virtual void vf40();                                                       // 0x40
    virtual void SetOffset(int offset) {}                                      // 0x44 (weak 0x80156B70)
};

// The pddi device: 0x28 makes an (uninitialised) prim buffer for a render context.
class pddiDevice {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual pddiPrimBuffer* NewPrimBuffer(pddiRenderContext* context); // 0x28
};

// What tContext::GetDefaultShader() (0x8014358C, returns tContext+0xF4) hands back is used here as
// the pddi hardware-skinning extension, not as a shader.
class pddiExtHardwareSkinning {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual pddiPrimBuffer* NewPrimBuffer(unsigned int format, bool memImage); // 0x18
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void SetMatrix(int index, rmt::Matrix* matrix);                 // 0x28
    virtual void DrawPrimBuffer(pddiShader* shader, pddiPrimBuffer* buffer); // 0x2C
};
inline pddiExtHardwareSkinning* p3dSkinExt() {
    pddiExtHardwareSkinning* ext = (pddiExtHardwareSkinning*)p3dContext()->GetDefaultShader();
    return ext;
}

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
    virtual gcPrimStream* BeginPrims(pddiShader* shader, int primType, unsigned int format,
                                     int count);                              // 0x74
    virtual void EndPrims(gcPrimStream* stream);                             // 0x78
    virtual void DrawPrimBuffer(pddiShader* shader, pddiPrimBuffer* buffer); // 0x7C
};

// The GameCube pddi immediate-mode stream (tVertexList writes straight into it).
class gcPrimStream {
public:
    struct Vert {
        rmt::Vector position; // 0x0
        rmt::Vector normal;   // 0xC
        pddiVector2 uv[4];    // 0x18
        unsigned int colour;  // 0x38 stored RGBA
    };

    void Next(); // 0x800527D0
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
    void UV(float u, float v, int channel) {
        m_verts[m_current].uv[channel].u = u;
        m_verts[m_current].uv[channel].v = v;
    }
    void Colour(tColour c) { m_verts[m_current].colour = (c.c << 8) | (c.c >> 24); }

    unsigned char m_pad0[0x14];
    int m_current;   // 0x14
    Vert m_verts[1]; // 0x18
};

inline pddiRenderContext* p3dPddi() {
    pddiRenderContext* pddi = p3dContext()->GetRenderContext();
    return pddi;
}
inline pddiDevice* p3dDevice() {
    return p3dContext()->m_device;
}
// TODO(header): tVertexList accessors (the original calls value-returning inline accessors here)
inline unsigned int GetVertexFormat(tVertexList* vertices) {
    unsigned int format = vertices->m_format;
    return format;
}
inline int GetVertexCount(tVertexList* vertices) {
    int count = vertices->m_count;
    return count;
}
// end TODO(header)

// Unit normals indexed by the compressed-normal chunk (0x10010).
static float sNormalTable[256][3] = {
    {0.0f, 0.0f, -1.0f},
    {0.0f, 0.0f, 1.0f},
    {0.0f, -1.0f, 0.0f},
    {0.0f, 1.0f, 0.0f},
    {-1.0f, 0.0f, 0.0f},
    {1.0f, 0.0f, 0.0f},
    {0.894427f, 0.0f, 0.447214f},
    {0.276393f, 0.850651f, 0.447214f},
    {-0.723607f, 0.525731f, 0.447214f},
    {-0.723607f, -0.525731f, 0.447214f},
    {0.276393f, -0.850651f, 0.447214f},
    {0.723607f, 0.525731f, -0.447214f},
    {-0.276393f, 0.850651f, -0.447214f},
    {-0.894427f, -0.0f, -0.447214f},
    {-0.276393f, -0.850651f, -0.447214f},
    {0.723607f, -0.525731f, -0.447214f},
    {0.219625f, 0.0f, 0.975585f},
    {0.428525f, 0.0f, 0.90353f},
    {0.6165f, 0.0f, 0.787355f},
    {0.77437f, 0.0f, 0.632733f},
    {0.067868f, 0.208875f, 0.975585f},
    {0.132421f, 0.407551f, 0.90353f},
    {0.190509f, 0.586326f, 0.787355f},
    {0.239294f, 0.73647f, 0.632733f},
    {-0.17768f, 0.129092f, 0.975585f},
    {-0.346684f, 0.251881f, 0.90353f},
    {-0.498759f, 0.362369f, 0.787355f},
    {-0.626479f, 0.455163f, 0.632733f},
    {-0.17768f, -0.129092f, 0.975585f},
    {-0.346684f, -0.251881f, 0.90353f},
    {-0.498759f, -0.362369f, 0.787355f},
    {-0.626479f, -0.455163f, 0.632733f},
    {0.067868f, -0.208875f, 0.975585f},
    {0.132422f, -0.407551f, 0.90353f},
    {0.190509f, -0.586326f, 0.787355f},
    {0.239294f, -0.73647f, 0.632733f},
    {0.842238f, 0.208875f, 0.496997f},
    {0.748921f, 0.407551f, 0.522512f},
    {0.619034f, 0.586326f, 0.522512f},
    {0.458918f, 0.73647f, 0.496997f},
    {0.061613f, 0.865562f, 0.496997f},
    {-0.156175f, 0.838207f, 0.522512f},
    {-0.366337f, 0.769921f, 0.522512f},
    {-0.558611f, 0.664039f, 0.496997f},
    {-0.804159f, 0.326071f, 0.496997f},
    {-0.845443f, 0.110489f, 0.522512f},
    {-0.845443f, -0.110489f, 0.522512f},
    {-0.804159f, -0.326071f, 0.496997f},
    {-0.558611f, -0.664039f, 0.496997f},
    {-0.366337f, -0.769921f, 0.522512f},
    {-0.156175f, -0.838207f, 0.522512f},
    {0.061614f, -0.865562f, 0.496997f},
    {0.458918f, -0.73647f, 0.496997f},
    {0.619034f, -0.586326f, 0.522512f},
    {0.748921f, -0.407551f, 0.522512f},
    {0.842238f, -0.208875f, 0.496997f},
    {0.95205f, 0.129092f, 0.277373f},
    {0.963184f, 0.251881f, 0.093987f},
    {0.927284f, 0.362369f, -0.093987f},
    {0.846103f, 0.455163f, -0.277373f},
    {0.171426f, 0.945345f, 0.277373f},
    {0.058087f, 0.993877f, 0.093987f},
    {-0.058087f, 0.993877f, -0.093987f},
    {-0.171426f, 0.945345f, -0.277373f},
    {-0.846103f, 0.455163f, 0.277373f},
    {-0.927284f, 0.362369f, 0.093987f},
    {-0.963184f, 0.25188f, -0.093987f},
    {-0.95205f, 0.129092f, -0.277373f},
    {-0.694346f, -0.664039f, 0.277373f},
    {-0.63118f, -0.769921f, 0.093987f},
    {-0.537193f, -0.838207f, -0.093987f},
    {-0.416973f, -0.865562f, -0.277373f},
    {0.416974f, -0.865562f, 0.277373f},
    {0.537193f, -0.838207f, 0.093987f},
    {0.63118f, -0.769921f, -0.093987f},
    {0.694346f, -0.664039f, -0.277373f},
    {0.95205f, -0.129092f, 0.277373f},
    {0.963184f, -0.251881f, 0.093987f},
    {0.927284f, -0.362369f, -0.093987f},
    {0.846103f, -0.455163f, -0.277373f},
    {0.416974f, 0.865562f, 0.277373f},
    {0.537193f, 0.838207f, 0.093987f},
    {0.63118f, 0.769921f, -0.093987f},
    {0.694346f, 0.664039f, -0.277373f},
    {-0.694346f, 0.664039f, 0.277373f},
    {-0.63118f, 0.769921f, 0.093987f},
    {-0.537193f, 0.838207f, -0.093987f},
    {-0.416974f, 0.865562f, -0.277373f},
    {-0.846103f, -0.455163f, 0.277373f},
    {-0.927284f, -0.36237f, 0.093987f},
    {-0.963184f, -0.251881f, -0.093987f},
    {-0.95205f, -0.129092f, -0.277373f},
    {0.171426f, -0.945345f, 0.277373f},
    {0.058088f, -0.993877f, 0.093987f},
    {-0.058087f, -0.993877f, -0.093987f},
    {-0.171426f, -0.945345f, -0.277373f},
    {0.558611f, 0.664039f, -0.496997f},
    {0.366337f, 0.769921f, -0.522512f},
    {0.156175f, 0.838207f, -0.522512f},
    {-0.061613f, 0.865562f, -0.496997f},
    {-0.458918f, 0.73647f, -0.496997f},
    {-0.619034f, 0.586326f, -0.522512f},
    {-0.748921f, 0.407551f, -0.522512f},
    {-0.842238f, 0.208875f, -0.496997f},
    {-0.842238f, -0.208876f, -0.496997f},
    {-0.748921f, -0.407551f, -0.522512f},
    {-0.619034f, -0.586326f, -0.522512f},
    {-0.458918f, -0.73647f, -0.496997f},
    {-0.061613f, -0.865562f, -0.496997f},
    {0.156175f, -0.838207f, -0.522512f},
    {0.366337f, -0.769921f, -0.522512f},
    {0.558611f, -0.664039f, -0.496997f},
    {0.804159f, -0.326071f, -0.496997f},
    {0.845443f, -0.110489f, -0.522512f},
    {0.845443f, 0.110489f, -0.522512f},
    {0.804159f, 0.326071f, -0.496997f},
    {0.17768f, 0.129092f, -0.975585f},
    {0.346684f, 0.251881f, -0.90353f},
    {0.498759f, 0.362369f, -0.787355f},
    {0.626479f, 0.455163f, -0.632733f},
    {-0.067868f, 0.208875f, -0.975585f},
    {-0.132421f, 0.407551f, -0.90353f},
    {-0.190509f, 0.586326f, -0.787355f},
    {-0.239294f, 0.73647f, -0.632733f},
    {-0.219625f, -0.0f, -0.975585f},
    {-0.428525f, -0.0f, -0.90353f},
    {-0.6165f, -0.0f, -0.787355f},
    {-0.77437f, -0.0f, -0.632733f},
    {-0.067868f, -0.208876f, -0.975585f},
    {-0.132421f, -0.407551f, -0.90353f},
    {-0.190509f, -0.586326f, -0.787355f},
    {-0.239293f, -0.73647f, -0.632733f},
    {0.17768f, -0.129092f, -0.975585f},
    {0.346684f, -0.251881f, -0.90353f},
    {0.498759f, -0.362369f, -0.787355f},
    {0.626479f, -0.455163f, -0.632733f},
    {0.289817f, 0.210565f, 0.933632f},
    {0.502093f, 0.212399f, 0.838326f},
    {0.357158f, 0.411884f, 0.838326f},
    {0.69099f, 0.212688f, 0.690867f},
    {0.569213f, 0.413557f, 0.71061f},
    {0.415806f, 0.591446f, 0.690867f},
    {-0.1107f, 0.340701f, 0.933632f},
    {-0.046848f, 0.543153f, 0.838326f},
    {-0.281357f, 0.466957f, 0.838326f},
    {0.011249f, 0.722895f, 0.690867f},
    {-0.21742f, 0.66915f, 0.71061f},
    {-0.434008f, 0.578222f, 0.690867f},
    {-0.358234f, -0.0f, 0.933632f},
    {-0.531046f, 0.123288f, 0.838326f},
    {-0.531046f, -0.123289f, 0.838326f},
    {-0.684038f, 0.234085f, 0.690867f},
    {-0.703586f, -0.0f, 0.71061f},
    {-0.684038f, -0.234086f, 0.690867f},
    {-0.1107f, -0.340701f, 0.933632f},
    {-0.281357f, -0.466957f, 0.838326f},
    {-0.046848f, -0.543153f, 0.838326f},
    {-0.434008f, -0.578222f, 0.690867f},
    {-0.21742f, -0.66915f, 0.71061f},
    {0.011249f, -0.722895f, 0.690867f},
    {0.289817f, -0.210565f, 0.933632f},
    {0.357159f, -0.411884f, 0.838326f},
    {0.502093f, -0.212399f, 0.838326f},
    {0.415806f, -0.591446f, 0.690867f},
    {0.569213f, -0.413557f, 0.71061f},
    {0.69099f, -0.212688f, 0.690867f},
    {0.995273f, 0.0f, 0.097119f},
    {0.987312f, -0.123288f, -0.100072f},
    {0.987312f, 0.123289f, -0.100072f},
    {0.923841f, -0.234085f, -0.302857f},
    {0.950242f, 0.0f, -0.311512f},
    {0.923841f, 0.234086f, -0.302857f},
    {0.307556f, 0.946561f, 0.097119f},
    {0.422351f, 0.900892f, -0.100072f},
    {0.187842f, 0.977088f, -0.100072f},
    {0.508111f, 0.806288f, -0.302857f},
    {0.293641f, 0.903734f, -0.311512f},
    {0.062854f, 0.950961f, -0.302857f},
    {-0.805193f, 0.585007f, 0.097119f},
    {-0.726285f, 0.68007f, -0.100072f},
    {-0.87122f, 0.480585f, -0.100072f},
    {-0.609811f, 0.732399f, -0.302857f},
    {-0.768762f, 0.558538f, -0.311512f},
    {-0.884995f, 0.353641f, -0.302857f},
    {-0.805192f, -0.585007f, 0.097119f},
    {-0.87122f, -0.480585f, -0.100072f},
    {-0.726285f, -0.68007f, -0.100072f},
    {-0.884995f, -0.353641f, -0.302857f},
    {-0.768762f, -0.558538f, -0.311512f},
    {-0.609811f, -0.732399f, -0.302857f},
    {0.307556f, -0.946561f, 0.097119f},
    {0.187842f, -0.977088f, -0.100072f},
    {0.422351f, -0.900892f, -0.100072f},
    {0.062854f, -0.950961f, -0.302857f},
    {0.293641f, -0.903734f, -0.311512f},
    {0.508111f, -0.806288f, -0.302857f},
    {0.805193f, 0.585007f, -0.097119f},
    {0.726285f, 0.68007f, 0.100072f},
    {0.87122f, 0.480585f, 0.100072f},
    {0.609811f, 0.732399f, 0.302857f},
    {0.768762f, 0.558538f, 0.311512f},
    {0.884995f, 0.353641f, 0.302857f},
    {-0.307556f, 0.946561f, -0.097119f},
    {-0.422351f, 0.900892f, 0.100072f},
    {-0.187842f, 0.977088f, 0.100072f},
    {-0.508111f, 0.806288f, 0.302857f},
    {-0.293641f, 0.903734f, 0.311512f},
    {-0.062854f, 0.950961f, 0.302857f},
    {-0.995273f, -0.0f, -0.097119f},
    {-0.987312f, -0.123289f, 0.100072f},
    {-0.987312f, 0.123288f, 0.100072f},
    {-0.923841f, -0.234086f, 0.302857f},
    {-0.950242f, -0.0f, 0.311512f},
    {-0.923841f, 0.234085f, 0.302857f},
    {-0.307556f, -0.946561f, -0.097119f},
    {-0.187842f, -0.977088f, 0.100072f},
    {-0.42235f, -0.900892f, 0.100072f},
    {-0.062854f, -0.950961f, 0.302857f},
    {-0.293641f, -0.903734f, 0.311512f},
    {-0.508111f, -0.806288f, 0.302857f},
    {0.805193f, -0.585007f, -0.097119f},
    {0.87122f, -0.480585f, 0.100072f},
    {0.726285f, -0.68007f, 0.100072f},
    {0.884995f, -0.353641f, 0.302857f},
    {0.768762f, -0.558538f, 0.311512f},
    {0.609811f, -0.732399f, 0.302857f},
    {0.1107f, 0.340701f, -0.933632f},
    {0.046848f, 0.543153f, -0.838326f},
    {0.281357f, 0.466957f, -0.838326f},
    {-0.011249f, 0.722895f, -0.690867f},
    {0.21742f, 0.66915f, -0.71061f},
    {0.434008f, 0.578222f, -0.690867f},
    {-0.289817f, 0.210565f, -0.933632f},
    {-0.502093f, 0.212399f, -0.838326f},
    {-0.357158f, 0.411884f, -0.838326f},
    {-0.69099f, 0.212688f, -0.690867f},
    {-0.569213f, 0.413557f, -0.71061f},
    {-0.415806f, 0.591446f, -0.690867f},
    {-0.289817f, -0.210565f, -0.933632f},
    {-0.357158f, -0.411884f, -0.838326f},
    {-0.502093f, -0.212399f, -0.838326f},
    {-0.415806f, -0.591446f, -0.690867f},
    {-0.569213f, -0.413558f, -0.71061f},
    {-0.69099f, -0.212688f, -0.690867f},
    {0.1107f, -0.340701f, -0.933632f},
    {0.281357f, -0.466957f, -0.838326f},
    {0.046848f, -0.543153f, -0.838326f},
    {0.434008f, -0.578222f, -0.690867f},
    {0.21742f, -0.66915f, -0.71061f},
    {-0.011249f, -0.722895f, -0.690867f},
    {0.358234f, 0.0f, -0.933632f},
    {0.531046f, 0.123289f, -0.838326f},
    {0.531046f, -0.123288f, -0.838326f},
    {0.684038f, 0.234086f, -0.690867f},
    {0.703586f, 0.0f, -0.71061f},
    {0.684038f, -0.234085f, -0.690867f},
};

// ---------------------------------------------------------------------------------------------
// tPrimGroup / tPrimGroupOptimised

// 0x80155D3C
tPrimGroup::~tPrimGroup() {
    if (m_shader) {
        m_shader->Release();
        m_shader = 0;
    }
}

// 0x80155DB8
// NONMATCHING: frame 0x18 vs 0x20 (target reserves one extra 8-byte slot; code identical)
void tPrimGroup::SetShader(tShader* shader) {
    if (shader) {
        shader->AddRef();
    }
    if (m_shader) {
        m_shader->Release();
    }
    m_shader = shader;
}

inline tPrimGroupOptimised::tPrimGroupOptimised(pddiPrimBuffer* buffer) {
    m_buffer = buffer;
    if (m_buffer) {
        m_buffer->AddRef();
    }
}

// 0x80155E10
tPrimGroupOptimised::~tPrimGroupOptimised() {
    if (m_buffer) {
        m_buffer->Release();
        m_buffer = 0;
    }
}

// 0x80155EC4
void tPrimGroupOptimised::Display() {
    p3dPddi()->DrawPrimBuffer(m_shader->GetShader(), m_buffer);
}

// ---------------------------------------------------------------------------------------------
// tPrimGroupStreamed

inline tPrimGroupStreamed::tPrimGroupStreamed(unsigned int format, int numVertices, int numIndices)
    : m_numVertices(numVertices), m_numIndices(numIndices), m_indices(0), m_vertices(0) {
    m_vertexFormat = format;
    m_vertices = new tVertexList(numVertices, m_vertexFormat);
    if (m_numIndices > 0) {
        m_indices = new unsigned short[m_numIndices];
        memset(m_indices, 0, m_numIndices * 2);
    }
}

// 0x80155F20
tPrimGroupStreamed::~tPrimGroupStreamed() {
    if (m_vertices) {
        m_vertices->Release();
        m_vertices = 0;
    }
    delete[] m_indices;
}

// 0x80155FD0
void tPrimGroupStreamed::Display() {
    gcPrimStream* stream = p3dPddi()->BeginPrims(m_shader->GetShader(), m_primType,
                                                 ::GetVertexFormat(m_vertices), ::GetVertexCount(m_vertices));
    Stream(stream);
    p3dPddi()->EndPrims(stream);
}

// 0x80156080
int tPrimGroupStreamed::GetVertexCount() {
    if (m_vertices) {
        return m_vertices->m_count;
    }
    return 0;
}

// 0x8015609C
void tPrimGroupStreamed::Stream(gcPrimStream* stream) {
    if (m_numIndices > 0) {
        StreamIndexed(stream);
    } else {
        StreamDirect(stream);
    }
}

// ---------------------------------------------------------------------------------------------
// tPrimGroupSkinned

inline tPrimGroupSkinned::tPrimGroupSkinned(int numVertices)
    : m_numVertices(numVertices), m_unk18(0), m_instanceStride(0), m_numGroups(0), m_unk24(0),
      m_groups(0), m_hasGroups(false) {}

// 0x801560D0
tPrimGroupSkinned::~tPrimGroupSkinned() {
    for (unsigned int i = 0; i < m_numGroups; i++) {
        delete[] m_groups[i]->m_weights;
        delete m_groups[i];
    }
    delete[] m_groups;
}

// 0x801561B8
tPrimGroupSkinned::MatrixGroup* tPrimGroupSkinned::GetMatrixGroup(int i) {
    return m_groups[i];
}

// 0x801561C8
tPrimGroupSkinnedStreamed::SkinVertex::SkinVertex() {}

// ---------------------------------------------------------------------------------------------
// tPrimGroupSkinnedStreamed

inline tPrimGroupSkinnedStreamed::tPrimGroupSkinnedStreamed(int numVertices)
    : tPrimGroupSkinned(numVertices), m_buffer(0), m_matrices(0), m_skinVertices(0) {
    if (m_numVertices) {
        m_skinVertices = new SkinVertex[m_numVertices];
    }
}

// The derived skinned dtors inline the whole base dtor chain (smart inlining stops one level short).
#pragma inline_depth(2)
// 0x801561CC
tPrimGroupSkinnedStreamed::~tPrimGroupSkinnedStreamed() {
    delete[] m_skinVertices;
    delete[] m_matrices;
    if (m_buffer) {
        m_buffer->Release();
    }
}

// 0x801562F8
// NONMATCHING: CPU skinning; the scheduling of the two transform loops differs
void tPrimGroupSkinnedStreamed::Display() {
    pddiPrimBufferStream* stream = m_buffer->GetStream();
    int count = m_numVertices;
    SkinVertex* v = m_skinVertices;
    if (m_vertexFormat & 0x10) {
        for (int i = 0; i < count; i++, v++) {
            rmt::Vector p;
            rmt::Vector n;
            rmt::Matrix* m = m_matrices[v->m_matrix[0]];
            n.x = m->m[0][0] * v->m_normal.x + m->m[1][0] * v->m_normal.y + m->m[2][0] * v->m_normal.z;
            n.y = m->m[0][1] * v->m_normal.x + m->m[1][1] * v->m_normal.y + m->m[2][1] * v->m_normal.z;
            n.z = m->m[0][2] * v->m_normal.x + m->m[1][2] * v->m_normal.y + m->m[2][2] * v->m_normal.z;
            float w = v->m_weight[0];
            p.x = w * (m->m[0][0] * v->m_position.x + m->m[1][0] * v->m_position.y +
                       m->m[2][0] * v->m_position.z + m->m[3][0]);
            p.y = w * (m->m[0][1] * v->m_position.x + m->m[1][1] * v->m_position.y +
                       m->m[2][1] * v->m_position.z + m->m[3][1]);
            p.z = w * (m->m[0][2] * v->m_position.x + m->m[1][2] * v->m_position.y +
                       m->m[2][2] * v->m_position.z + m->m[3][2]);
            m = m_matrices[v->m_matrix[1]];
            w = v->m_weight[1];
            p.x += w * (m->m[0][0] * v->m_position.x + m->m[1][0] * v->m_position.y +
                        m->m[2][0] * v->m_position.z + m->m[3][0]);
            p.y += w * (m->m[0][1] * v->m_position.x + m->m[1][1] * v->m_position.y +
                        m->m[2][1] * v->m_position.z + m->m[3][1]);
            p.z += w * (m->m[0][2] * v->m_position.x + m->m[1][2] * v->m_position.y +
                        m->m[2][2] * v->m_position.z + m->m[3][2]);
            m = m_matrices[v->m_matrix[2]];
            w = v->m_weight[2];
            p.x += w * (m->m[0][0] * v->m_position.x + m->m[1][0] * v->m_position.y +
                        m->m[2][0] * v->m_position.z + m->m[3][0]);
            p.y += w * (m->m[0][1] * v->m_position.x + m->m[1][1] * v->m_position.y +
                        m->m[2][1] * v->m_position.z + m->m[3][1]);
            p.z += w * (m->m[0][2] * v->m_position.x + m->m[1][2] * v->m_position.y +
                        m->m[2][2] * v->m_position.z + m->m[3][2]);
            m = m_matrices[v->m_matrix[3]];
            w = 1.0f - (v->m_weight[0] + v->m_weight[1] + v->m_weight[2]);
            p.x += w * (m->m[0][0] * v->m_position.x + m->m[1][0] * v->m_position.y +
                        m->m[2][0] * v->m_position.z + m->m[3][0]);
            p.y += w * (m->m[0][1] * v->m_position.x + m->m[1][1] * v->m_position.y +
                        m->m[2][1] * v->m_position.z + m->m[3][1]);
            p.z += w * (m->m[0][2] * v->m_position.x + m->m[1][2] * v->m_position.y +
                        m->m[2][2] * v->m_position.z + m->m[3][2]);
            stream->Vertex(&p, &n);
        }
    } else {
        for (int i = 0; i < count; i++, v++) {
            rmt::Matrix* m0 = m_matrices[v->m_matrix[0]];
            rmt::Matrix* m1 = m_matrices[v->m_matrix[1]];
            rmt::Matrix* m2 = m_matrices[v->m_matrix[2]];
            float x = v->m_position.x;
            float y = v->m_position.y;
            float z = v->m_position.z;
            float w0 = v->m_weight[0];
            float w1 = v->m_weight[1];
            float w2 = v->m_weight[2];
            float px = w0 * (m0->m[0][0] * x + m0->m[1][0] * y + m0->m[2][0] * z + m0->m[3][0]) +
                       w1 * (m1->m[0][0] * x + m1->m[1][0] * y + m1->m[2][0] * z + m1->m[3][0]) +
                       w2 * (m2->m[0][0] * x + m2->m[1][0] * y + m2->m[2][0] * z + m2->m[3][0]);
            float py = w0 * (m0->m[0][1] * x + m0->m[1][1] * y + m0->m[2][1] * z + m0->m[3][1]) +
                       w1 * (m1->m[0][1] * x + m1->m[1][1] * y + m1->m[2][1] * z + m1->m[3][1]) +
                       w2 * (m2->m[0][1] * x + m2->m[1][1] * y + m2->m[2][1] * z + m2->m[3][1]);
            float pz = w0 * (m0->m[0][2] * x + m0->m[1][2] * y + m0->m[2][2] * z + m0->m[3][2]) +
                       w1 * (m1->m[0][2] * x + m1->m[1][2] * y + m1->m[2][2] * z + m1->m[3][2]) +
                       w2 * (m2->m[0][2] * x + m2->m[1][2] * y + m2->m[2][2] * z + m2->m[3][2]);
            rmt::Matrix* m3 = m_matrices[v->m_matrix[3]];
            float w3 = 1.0f - (w0 + w1 + w2);
            px += w3 * (m3->m[0][0] * x + m3->m[1][0] * y + m3->m[2][0] * z + m3->m[3][0]);
            py += w3 * (m3->m[0][1] * x + m3->m[1][1] * y + m3->m[2][1] * z + m3->m[3][1]);
            pz += w3 * (m3->m[0][2] * x + m3->m[1][2] * y + m3->m[2][2] * z + m3->m[3][2]);
            stream->Coord(px, py, pz);
        }
    }
    m_buffer->CloseStream(stream);
    p3dPddi()->DrawPrimBuffer(m_shader->GetShader(), m_buffer);
}

// 0x80156B00
void tPrimGroupSkinnedStreamed::DisplayInstance(int instance) {
    m_buffer->SetOffset(instance * m_instanceStride);
    Display();
    m_buffer->SetOffset(0);
}

// 0x80156B74
// NONMATCHING: 93% (register allocation in the 8x-unrolled copy loop)
bool tPrimGroupSkinnedStreamed::GetPositions(unsigned int start, unsigned int count, rmt::Vector* out) {
    for (unsigned int i = start; i < start + count; i++) {
        const rmt::Vector& src = m_skinVertices[i].m_position;
        rmt::Vector* dst = out++;
        dst->x = src.x;
        dst->y = src.y;
        dst->z = src.z;
    }
    return true;
}

// 0x80156D74
// NONMATCHING: 99% (register allocation in the 8x-unrolled copy loop)
bool tPrimGroupSkinnedStreamed::SetPositions(unsigned int start, unsigned int count, const rmt::Vector* in) {
    for (unsigned int i = start; i < start + count; i++) {
        const rmt::Vector* src = in++;
        rmt::Vector* dst = &m_skinVertices[i].m_position;
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
    return true;
}

// ---------------------------------------------------------------------------------------------
// tPrimGroupSkinnedOptimised

inline tPrimGroupSkinnedOptimised::tPrimGroupSkinnedOptimised(int numVertices)
    : tPrimGroupSkinned(numVertices), m_buffer(0), m_positions(0), m_numMatrices(0), m_matrices(0) {}

// 0x80156F74
tPrimGroupSkinnedOptimised::~tPrimGroupSkinnedOptimised() {
    if (m_buffer) {
        m_buffer->Release();
        m_buffer = 0;
    }
    delete[] m_matrices;
    fn_80163500(m_positions);
}
#pragma inline_depth(smart)

// 0x801570A4
void tPrimGroupSkinnedOptimised::Display() {
    pddiExtHardwareSkinning* ext = p3dSkinExt();
    for (unsigned int i = 0; i < m_numMatrices; i++) {
        ext->SetMatrix(i, m_matrices[i]);
    }
    ext->DrawPrimBuffer(m_shader->GetShader(), GetBuffer());
}

// 0x80157160
void tPrimGroupSkinnedOptimised::DisplayInstance(int instance) {
    m_buffer->SetOffset(instance * m_instanceStride);
    Display();
    m_buffer->SetOffset(0);
}

// 0x801571D0
pddiPrimBuffer* tPrimGroupSkinnedOptimised::GetBuffer() {
    return m_buffer;
}

// 0x801571D8
bool tPrimGroupSkinnedOptimised::GetPositions(unsigned int start, unsigned int count, rmt::Vector* out) {
    if (!m_positions) {
        return false;
    }
    memcpy(out, m_positions + start, count * sizeof(rmt::Vector));
    return true;
}

// 0x80157220
bool tPrimGroupSkinnedOptimised::SetPositions(unsigned int start, unsigned int count, const rmt::Vector* in) {
    pddiPrimBufferStream* stream = m_buffer->GetStream();
    for (unsigned int i = 0; i < count; i++) {
        stream->Coord(in[i].x, in[i].y, in[i].z);
    }
    m_buffer->CloseStream(stream);
    return true;
}

// 0x801572C4
void tPrimGroupSkinnedOptimised::FreePositions() {
    fn_80163500(m_positions);
    m_positions = 0;
}

// ---------------------------------------------------------------------------------------------
// tPrimGroupStreamed vertex writers

// 0x801572FC
// NONMATCHING: 82% (register allocation / scheduling of the per-index vertex emission)
void tPrimGroupStreamed::StreamIndexed(gcPrimStream* stream) {
    tVertexList* vertices = m_vertices;
    int count = m_numIndices;
    unsigned short* indices = m_indices;
    rmt::Vector* coords = vertices->m_coords;
    rmt::Vector* normals = vertices->m_normals;
    tColour* colours = vertices->m_colours;
    pddiVector2* uv0 = vertices->m_uv[0];
    pddiVector2* uv1 = vertices->m_uv[1];
    pddiVector2* uv2 = vertices->m_uv[2];
    pddiVector2* uv3 = vertices->m_uv[3];
    int i;

    switch (vertices->m_format) {
    case 0x20:
        for (i = 0; i < count; i++) {
            tColour c = colours[indices[i]];
            stream->m_verts[stream->m_current].position = coords[indices[i]];
            stream->Colour(c);
            stream->Next();
        }
        break;
    case 0x10:
        for (i = 0; i < count; i++) {
            stream->m_verts[stream->m_current].position = coords[indices[i]];
            stream->m_verts[stream->m_current].normal = normals[indices[i]];
            stream->Next();
        }
        break;
    case 0x1:
        for (i = 0; i < count; i++) {
            stream->m_verts[stream->m_current].position = coords[indices[i]];
            stream->m_verts[stream->m_current].uv[0] = uv0[indices[i]];
            stream->Next();
        }
        break;
    case 0x21:
        for (i = 0; i < count; i++) {
            tColour c = colours[indices[i]];
            pddiVector2* uv = &uv0[indices[i]];
            stream->m_verts[stream->m_current].position = coords[indices[i]];
            stream->Colour(c);
            stream->m_verts[stream->m_current].uv[0] = *uv;
            stream->Next();
        }
        break;
    case 0x11:
        for (i = 0; i < count; i++) {
            stream->m_verts[stream->m_current].position = coords[indices[i]];
            stream->m_verts[stream->m_current].normal = normals[indices[i]];
            stream->m_verts[stream->m_current].uv[0] = uv0[indices[i]];
            stream->Next();
        }
        break;
    default:
        for (i = 0; i < count; i++) {
            if (normals) {
                rmt::Vector& n = normals[indices[i]];
                stream->Normal(n.x, n.y, n.z);
            }
            if (colours) {
                stream->Colour(colours[indices[i]]);
            }
            if (uv0) {
                pddiVector2& uv = uv0[indices[i]];
                stream->UV(uv.u, uv.v, 0);
            }
            if (uv1) {
                pddiVector2& uv = uv1[indices[i]];
                stream->UV(uv.u, uv.v, 1);
            }
            if (uv2) {
                pddiVector2& uv = uv2[indices[i]];
                stream->UV(uv.u, uv.v, 2);
            }
            if (uv3) {
                pddiVector2& uv = uv3[indices[i]];
                stream->UV(uv.u, uv.v, 3);
            }
            rmt::Vector& p = coords[indices[i]];
            stream->Coord(p.x, p.y, p.z);
            stream->Next();
        }
        break;
    }
}

// 0x80157858
void tPrimGroupStreamed::StreamDirect(gcPrimStream* stream) {
    m_vertices->fn_8016397C(stream, 0, m_vertices->m_count);
}

// ---------------------------------------------------------------------------------------------
// tPrimGroupLoader

// 0x80157884
tPrimGroupLoader::tPrimGroupLoader() {
    m_formatMask = 0xFFFFFFFF;
}

// 0x8015789C
tPrimGroupLoader::~tPrimGroupLoader() {}

inline bool tPrimGroupLoader::ReadHeader(tChunkFile* file, tEntityStore* store) {
    if (file->GetCurrentID() != 0x10002) {
        return false;
    }
    file->GetLong();
    char name[256];
    file->GetPString(name);
    m_shader = store->Find<tShader>(name);
    if (m_shader == 0) {
        m_shader = store->Find<tShader>("p3d_default");
    }
    m_primType = file->GetLong();
    m_vertexFormat = file->GetLong() & m_formatMask;
    m_numVertices = file->GetLong();
    m_numIndices = file->GetLong();
    m_numMatrices = file->GetLong();
    return true;
}

// 0x801578E8
// NONMATCHING: 92% (register allocation / stack layout)
tPrimGroup* tPrimGroupLoader::LoadStreamed(tChunkFile* file, tEntityStore* store) {
    if (!ReadHeader(file, store)) {
        return 0;
    }
    tPrimGroupStreamed* group = new tPrimGroupStreamed(m_vertexFormat, m_numVertices, m_numIndices);
    int numUVs = m_vertexFormat & 0xF;
    group->SetShader(m_shader);
    group->m_primType = m_primType;
    group->m_vertexFormat = m_vertexFormat;
    tVertexList* vertices = group->m_vertices;
    while (file->ChunksRemaining()) {
        file->BeginChunk();
        switch (file->GetCurrentID()) {
        case 0x10005: {
            int count = file->GetLong();
            for (int i = 0; i < count; i++) {
                file->GetData(&vertices->m_coords[i], 3, 4);
            }
            break;
        }
        case 0x10006:
            if (m_vertexFormat & 0x10) {
                int count = file->GetLong();
                for (int i = 0; i < count; i++) {
                    file->GetData(&vertices->m_normals[i], 3, 4);
                }
            }
            break;
        case 0x10008:
            if (m_vertexFormat & 0x20) {
                int count = file->GetLong();
                for (int i = 0; i < count; i++) {
                    file->GetData(&vertices->m_colours[i], 1, 4);
                }
            }
            break;
        case 0x10007: {
            int count = file->GetLong();
            int channel = file->GetLong();
            if (channel < numUVs) {
                for (int i = 0; i < count; i++) {
                    file->GetData(&vertices->m_uv[channel][i], 2, 4);
                }
            }
            break;
        }
        case 0x1000A: {
            int count = file->GetLong();
            for (int i = 0; i < count; i++) {
                group->m_indices[i] = file->GetLong();
            }
            break;
        }
        }
        file->EndChunk();
    }
    return group;
}

// 0x80157E08
// NONMATCHING: register allocation
tPrimGroup* tPrimGroupLoader::LoadSkinnedStreamed(tChunkFile* file, tEntityStore* store,
                                                  rmt::Matrix* matrices) {
    if (!ReadHeader(file, store)) {
        return 0;
    }
    tPrimGroupSkinnedStreamed* group = new tPrimGroupSkinnedStreamed(m_numVertices);
    int i;
    for (i = 0; i < m_numVertices; i++) {
        group->m_skinVertices[i].m_weight[0] = 1.0f;
        group->m_skinVertices[i].m_weight[1] = 0.0f;
        group->m_skinVertices[i].m_weight[2] = 0.0f;
    }
    pddiPrimBuffer* buffer = p3dDevice()->NewPrimBuffer(p3dContext()->GetRenderContext());
    m_vertexFormat &= ~0x180;
    buffer->Create(m_primType, m_vertexFormat, 0, m_numVertices, m_numIndices);
    if (buffer) {
        buffer->AddRef();
    }
    if (group->m_buffer) {
        group->m_buffer->Release();
    }
    group->m_buffer = buffer;
    group->SetShader(m_shader);
    group->m_primType = m_primType;
    group->m_vertexFormat = m_vertexFormat;
    int numUVs = m_vertexFormat & 0xF;
    tColour colour;
    while (file->ChunksRemaining()) {
        file->BeginChunk();
        pddiPrimBufferStream* stream = buffer->GetStream();
        switch (file->GetCurrentID()) {
        case 0x10005: {
            int count = file->GetLong();
            for (i = 0; i < count; i++) {
                rmt::Vector p;
                file->GetData(&p, 3, 4);
                group->m_skinVertices[i].m_position.x = p.x;
                group->m_skinVertices[i].m_position.y = p.y;
                group->m_skinVertices[i].m_position.z = p.z;
                stream->Coord(p.x, p.y, p.z);
            }
            break;
        }
        case 0x10006:
            if (m_vertexFormat & 0x10) {
                int count = file->GetLong();
                for (i = 0; i < count; i++) {
                    rmt::Vector n;
                    file->GetData(&n, 3, 4);
                    group->m_skinVertices[i].m_normal.x = n.x;
                    group->m_skinVertices[i].m_normal.y = n.y;
                    group->m_skinVertices[i].m_normal.z = n.z;
                    stream->Normal(n.x, n.y, n.z);
                    stream->Next();
                }
            }
            break;
        case 0x10008:
            if (m_vertexFormat & 0x20) {
                int count = file->GetLong();
                for (i = 0; i < count; i++) {
                    unsigned int c;
                    file->GetData(&c, 1, 4);
                    colour.c = c;
                    stream->Colour(colour);
                    stream->Next();
                }
            }
            break;
        case 0x10007: {
            int count = file->GetLong();
            int channel = file->GetLong();
            if (channel < numUVs) {
                for (i = 0; i < count; i++) {
                    float uv[2];
                    file->GetData(uv, 2, 4);
                    stream->UV(uv[0], uv[1], channel);
                    stream->Next();
                }
            }
            break;
        }
        case 0x1000A: {
            int count = file->GetLong();
            unsigned short* indices = (unsigned short*)fn_801634D8(count * 2);
            unsigned short* p = indices;
            for (i = 0; i < count; i++) {
                *p++ = file->GetLong();
            }
            buffer->SetIndices(indices, count);
            fn_80163500(indices);
            break;
        }
        case 0x1000C: {
            int count = file->GetLong();
            for (i = 0; i < count; i++) {
                file->GetData(group->m_skinVertices[i].m_weight, 3, 4);
            }
            break;
        }
        case 0x1000B: {
            int count = file->GetLong();
            for (i = 0; i < count; i++) {
                unsigned char m[4];
                file->GetData(m, 4, 1);
                group->m_skinVertices[i].m_matrix[0] = m[3];
                group->m_skinVertices[i].m_matrix[1] = m[2];
                group->m_skinVertices[i].m_matrix[2] = m[1];
                group->m_skinVertices[i].m_matrix[3] = m[0];
            }
            break;
        }
        case 0x1000D: {
            int count = file->GetLong();
            group->m_numMatrices = count;
            group->m_matrices = new rmt::Matrix*[count];
            for (i = 0; i < count; i++) {
                int index;
                file->GetData(&index, 1, 4);
                group->m_matrices[i] = &matrices[index];
            }
            break;
        }
        case 0x1000F: {
            group->m_unk18 = file->GetLong();
            int a = file->GetLong();
            int b = file->GetLong();
            group->m_instanceStride = m_numIndices > 0 ? b : a;
            break;
        }
        case 0x1000E: {
            group->m_hasGroups = true;
            tPrimGroupSkinned::MatrixGroup* mg = new tPrimGroupSkinned::MatrixGroup;
            int count = file->GetLong();
            mg->m_unk4 = file->GetLong();
            mg->m_count = count;
            mg->m_weights = new tPrimGroupSkinned::MatrixWeight[count];
            memset(mg->m_weights, 0, count * sizeof(tPrimGroupSkinned::MatrixWeight));
            for (i = 0; i < count; i++) {
                mg->m_weights[i].m_matrix = file->GetLong();
                file->GetData(mg->m_weights[i].m_weight, 3, 4);
            }
            if (group->m_groups == 0) {
                group->m_groups = new tPrimGroupSkinned::MatrixGroup*[0x20];
            }
            group->m_groups[group->m_numGroups] = mg;
            group->m_numGroups++;
            break;
        }
        }
        buffer->CloseStream(stream);
        file->EndChunk();
    }
    return group;
}

// 0x80158838
// NONMATCHING: register allocation / stack layout
tPrimGroup* tPrimGroupLoader::LoadSkinned(tChunkFile* file, tEntityStore* store, rmt::Matrix* matrices,
                                          bool hardware) {
    pddiExtHardwareSkinning* ext = p3dSkinExt();
    if (!ext || !hardware) {
        return LoadSkinnedStreamed(file, store, matrices);
    }
    if (!ReadHeader(file, store)) {
        return 0;
    }
    rmt::Vector* positions = 0;
    if (ext) {
        positions = (rmt::Vector*)fn_801634D8(m_numVertices * sizeof(rmt::Vector));
    }
    tPrimGroupSkinnedOptimised* group = new tPrimGroupSkinnedOptimised(m_numVertices);
    pddiPrimBuffer* buffer = 0;
    bool haveBuffer = false;
    group->SetShader(m_shader);
    group->m_primType = m_primType;
    group->m_vertexFormat = m_vertexFormat;
    pddiPrimBufferStream* stream = 0;
    int numUVs = m_vertexFormat & 0xF;
    tColour colour;
    int i;
    while (file->ChunksRemaining()) {
        file->BeginChunk();
        switch (file->GetCurrentID()) {
        case 0x10014: {
            file->GetLong();
            file->GetLong();
            int size = file->GetLong();
            char data[256];
            file->GetData(data, size, 1);
            haveBuffer = true;
            buffer = p3dSkinExt()->NewPrimBuffer(m_vertexFormat, true);
            if (buffer) {
                buffer->AddRef();
            }
            if (group->m_buffer) {
                group->m_buffer->Release();
            }
            group->m_buffer = buffer;
            buffer->SetMemImage(size, data);
            break;
        }
        case 0x10005:
        case 0x10006:
        case 0x10007:
        case 0x10008:
        case 0x10010:
            if (!haveBuffer) {
                haveBuffer = true;
                buffer = p3dSkinExt()->NewPrimBuffer(m_vertexFormat, false);
                if (buffer) {
                    buffer->AddRef();
                }
                if (group->m_buffer) {
                    group->m_buffer->Release();
                }
                group->m_buffer = buffer;
                buffer->Create(m_primType, m_vertexFormat, 0, m_numVertices, m_numIndices);
            }
            break;
        }
        if (haveBuffer) {
            stream = buffer->GetStream();
        }
        switch (file->GetCurrentID()) {
        case 0x10005: {
            int count = file->GetLong();
            rmt::Vector* p = positions;
            for (i = 0; i < count; i++) {
                rmt::Vector v;
                file->GetData(&v, 3, 4);
                stream->Coord(v.x, v.y, v.z);
                if (ext) {
                    p->x = v.x;
                    p->y = v.y;
                    p->z = v.z;
                }
                p++;
            }
            break;
        }
        case 0x10006:
            if (m_vertexFormat & 0x10) {
                int count = file->GetLong();
                for (i = 0; i < count; i++) {
                    rmt::Vector n;
                    file->GetData(&n, 3, 4);
                    stream->Normal(n.x, n.y, n.z);
                    stream->Next();
                }
            }
            break;
        case 0x10010:
            if (m_vertexFormat & 0x10) {
                int count = file->GetLong();
                unsigned char* data = (unsigned char*)fn_801634D8(count);
                file->GetData(data, count, 1);
                for (i = 0; i < count; i++) {
                    float* n = sNormalTable[i];
                    stream->Normal(n[0], n[1], n[2]);
                    stream->Next();
                }
                fn_80163500(data);
            }
            break;
        case 0x10008:
            if (m_vertexFormat & 0x20) {
                int count = file->GetLong();
                for (i = 0; i < count; i++) {
                    unsigned int c;
                    file->GetData(&c, 1, 4);
                    colour.c = c;
                    stream->Colour(colour);
                    stream->Next();
                }
            }
            break;
        case 0x10007: {
            int count = file->GetLong();
            int channel = file->GetLong();
            if (channel < numUVs) {
                for (i = 0; i < count; i++) {
                    float uv[2];
                    file->GetData(uv, 2, 4);
                    stream->UV(uv[0], uv[1], channel);
                    stream->Next();
                }
            }
            break;
        }
        case 0x1000A: {
            int count = file->GetLong();
            unsigned short* indices = (unsigned short*)fn_801634D8(count * 2);
            unsigned short* p = indices;
            for (i = 0; i < count; i++) {
                *p++ = file->GetLong();
            }
            buffer->SetIndices(indices, count);
            fn_80163500(indices);
            break;
        }
        case 0x1000C: {
            int count = file->GetLong();
            for (i = 0; i < count; i++) {
                float w[3];
                file->GetData(w, 3, 4);
                stream->Weights(w[0], w[1], w[2]);
                stream->Next();
                group->m_singleWeight = group->m_singleWeight && w[1] == 0.0f;
            }
            break;
        }
        case 0x1000B: {
            int count = file->GetLong();
            for (i = 0; i < count; i++) {
                char m[4];
                file->GetData(m, 4, 1);
                stream->MatrixIndices(m[3], m[2], m[1], m[0]);
                stream->Next();
            }
            break;
        }
        case 0x1000D: {
            int count = file->GetLong();
            group->m_numMatrices = count;
            group->m_matrices = new rmt::Matrix*[count];
            for (i = 0; i < count; i++) {
                int index;
                file->GetData(&index, 1, 4);
                group->m_matrices[i] = &matrices[index];
            }
            break;
        }
        case 0x1000F: {
            group->m_unk18 = file->GetLong();
            int a = file->GetLong();
            int b = file->GetLong();
            group->m_instanceStride = m_numIndices > 0 ? b : a;
            break;
        }
        case 0x1000E: {
            group->m_hasGroups = true;
            tPrimGroupSkinned::MatrixGroup* mg = new tPrimGroupSkinned::MatrixGroup;
            int count = file->GetLong();
            mg->m_unk4 = file->GetLong();
            mg->m_count = count;
            mg->m_weights = new tPrimGroupSkinned::MatrixWeight[count];
            memset(mg->m_weights, 0, count * sizeof(tPrimGroupSkinned::MatrixWeight));
            for (i = 0; i < count; i++) {
                mg->m_weights[i].m_matrix = file->GetLong();
                file->GetData(mg->m_weights[i].m_weight, 3, 4);
            }
            if (group->m_groups == 0) {
                group->m_groups = new tPrimGroupSkinned::MatrixGroup*[0x20];
            }
            group->m_groups[group->m_numGroups] = mg;
            group->m_numGroups++;
            break;
        }
        case 0x10012: {
            file->GetLong();
            stream->SetMemImageParam(file->GetLong());
            int size = file->GetLong();
            void* image = stream->GetMemImage();
            file->GetData(image, size, 1);
            DCFlushRange(image, size);
            break;
        }
        case 0x10013: {
            file->GetLong();
            file->GetLong();
            int size = file->GetLong();
            buffer->SetIndexImageSize(size);
            file->GetData(buffer->GetIndexImage(), size, 1);
            buffer->SetIndexCount(m_numIndices);
            break;
        }
        }
        if (stream) {
            buffer->CloseStream(stream);
            stream = 0;
        }
        file->EndChunk();
    }
    if (positions && !group->m_hasGroups) {
        fn_80163500(positions);
        positions = 0;
    }
    if (group && positions) {
        group->m_positions = positions;
    }
    return group;
}

// 0x8015960C
// NONMATCHING: register allocation / stack layout
tPrimGroup* tPrimGroupLoader::Load(tChunkFile* file, tEntityStore* store) {
    if (!ReadHeader(file, store)) {
        return 0;
    }
    int numUVs = m_vertexFormat & 0xF;
    tColour colour;
    pddiPrimBuffer* buffer = 0;
    unsigned short* indices = 0;
    bool haveIndices = false;
    int i;
    while (file->ChunksRemaining()) {
        file->BeginChunk();
        switch (file->GetCurrentID()) {
        case 0x10014:
            if (buffer == 0) {
                file->GetLong();
                file->GetLong();
                int size = file->GetLong();
                char data[256];
                file->GetData(data, size, 1);
                buffer = p3dDevice()->NewPrimBuffer(p3dContext()->GetRenderContext());
                buffer->SetMemImage(size, data);
            }
            break;
        case 0x10005:
        case 0x10006:
        case 0x10007:
        case 0x10008:
            if (buffer == 0) {
                buffer = p3dDevice()->NewPrimBuffer(p3dContext()->GetRenderContext());
                buffer->Create(m_primType, m_vertexFormat, 0, m_numVertices, m_numIndices);
            }
            break;
        }
        switch (file->GetCurrentID()) {
        case 0x10005: {
            int count = file->GetLong();
            pddiPrimBufferStream* stream = buffer->GetStream();
            for (i = 0; i < count; i++) {
                rmt::Vector v;
                file->GetData(&v, 3, 4);
                stream->Coord(v.x, v.y, v.z);
            }
            buffer->CloseStream(stream);
            break;
        }
        case 0x10006:
            if (m_vertexFormat & 0x10) {
                int count = file->GetLong();
                pddiPrimBufferStream* stream = buffer->GetStream();
                for (i = 0; i < count; i++) {
                    rmt::Vector v;
                    file->GetData(&v, 3, 4);
                    stream->Normal(v.x, v.y, v.z);
                    stream->Next();
                }
                buffer->CloseStream(stream);
            }
            break;
        case 0x10008:
            if (m_vertexFormat & 0x20) {
                int count = file->GetLong();
                pddiPrimBufferStream* stream = buffer->GetStream();
                for (i = 0; i < count; i++) {
                    unsigned int c;
                    file->GetData(&c, 1, 4);
                    colour.c = c;
                    stream->Colour(colour);
                    stream->Next();
                }
                buffer->CloseStream(stream);
            }
            break;
        case 0x10007: {
            int count = file->GetLong();
            int channel = file->GetLong();
            if (channel < numUVs) {
                pddiPrimBufferStream* stream = buffer->GetStream();
                for (i = 0; i < count; i++) {
                    float uv[2];
                    file->GetData(uv, 2, 4);
                    stream->UV(uv[0], uv[1], channel);
                    stream->Next();
                }
                buffer->CloseStream(stream);
            }
            break;
        }
        case 0x1000A: {
            int count = file->GetLong();
            indices = (unsigned short*)fn_801634D8(count * 2);
            unsigned short* p = indices;
            for (i = 0; i < count; i++) {
                *p++ = file->GetLong();
            }
            break;
        }
        case 0x10014:
            haveIndices = true;
            break;
        case 0x10012: {
            haveIndices = true;
            pddiPrimBufferStream* stream = buffer->GetStream();
            file->GetLong();
            stream->SetMemImageParam(file->GetLong());
            int size = file->GetLong();
            void* image = stream->GetMemImage();
            file->GetData(image, size, 1);
            buffer->CloseStream(stream);
            DCFlushRange(image, size);
            break;
        }
        case 0x10013: {
            haveIndices = true;
            file->GetLong();
            file->GetLong();
            int size = file->GetLong();
            buffer->SetIndexImageSize(size);
            file->GetData(buffer->GetIndexImage(), size, 1);
            buffer->SetIndexCount(m_numIndices);
            break;
        }
        }
        file->EndChunk();
    }
    if (m_numIndices > 0 && !haveIndices) {
        buffer->SetIndices(indices, m_numIndices);
        fn_80163500(indices);
    }
    tPrimGroupOptimised* group = new tPrimGroupOptimised(buffer);
    group->SetShader(m_shader);
    group->m_primType = m_primType;
    group->m_vertexFormat = m_vertexFormat;
    return group;
}

// ---------------------------------------------------------------------------------------------
// tPrimGroupLoaderV13

// 0x80159F54
// NONMATCHING: 97% (register allocation)
tPrimGroup* tPrimGroupLoaderV13::Load(tChunkFile* file, tEntityStore* store, tVertexList* vertexList,
                                      bool owned) {
    if (file->GetCurrentID() != 0x3107) {
        return 0;
    }
    char name[256];
    file->GetPString(name);
    tShader* shader = store->Find<tShader>(name);
    if (shader == 0) {
        shader = store->Find<tShader>("p3d_default");
    }
    int primType = file->GetLong();
    int start = file->GetLong();
    int count = file->GetLong();
    int numIndices = file->GetLong();
    pddiPrimBuffer* buffer = p3dDevice()->NewPrimBuffer(p3dContext()->GetRenderContext());
    buffer->Create(primType, vertexList->m_format, 0, count, numIndices);
    pddiPrimBufferStream* stream = buffer->GetStream();
    vertexList->fn_80163EE4((pddiPrimStream*)stream, start, count);
    buffer->CloseStream(stream);
    tPrimGroupOptimised* group = new tPrimGroupOptimised(buffer);
    group->SetShader(shader);
    group->m_primType = primType;
    group->m_vertexFormat = vertexList->m_format;
    if (numIndices > 0) {
        unsigned short* indices = (unsigned short*)fn_801634D8(numIndices * 2);
        file->GetData(indices, numIndices, 2);
        buffer->SetIndices(indices, numIndices);
        fn_80163500(indices);
    }
    return group;
}

// @rename 0x80158834 __ct__Q217tPrimGroupSkinned12MatrixWeightFv
// @rename 0x80159608 SetMemImageParam__20pddiPrimBufferStreamFi
// @rename 0x80156B70 SetOffset__14pddiPrimBufferFi
// @rename 0x8015A25C HasMatrixGroups__17tPrimGroupSkinnedFv
// @rename 0x8015A264 FreePositions__17tPrimGroupSkinnedFv
