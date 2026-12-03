#ifndef PDDI_PDDIPRIMBUFFER_H
#define PDDI_PDDIPRIMBUFFER_H

// pddi retained-mode geometry: prim buffers, their fill stream, and the hardware-skinning
// extension (what tContext +0xF4 really holds; pure3d/tContext.h still calls it the default shader).
#include "pddi/pddiTypes.h"

class pddiPrimBufferStream {
public:
    virtual void Coord(float x, float y, float z) = 0;                              // 0x08
    virtual void Normal(float x, float y, float z) = 0;                             // 0x0C
    virtual void Colour(tColour colour) = 0;                                        // 0x10
    virtual void UV(float u, float v, int channel) = 0;                             // 0x14
    virtual void vf18() = 0;                                                        // 0x18
    virtual void MatrixIndices(int i0, int i1, int i2, int i3) = 0;                 // 0x1C
    virtual void Weights(float w0, float w1, float w2) = 0;                         // 0x20
    virtual void vf24() = 0;                                                        // 0x24
    virtual void Vertex(const rmt::Vector* position, const rmt::Vector* normal) = 0; // 0x28
    virtual void vf2C() = 0;                                                        // 0x2C
    virtual void vf30() = 0;                                                        // 0x30
    virtual void vf34() = 0;                                                        // 0x34
    virtual void Next() = 0;                                                        // 0x38
    virtual void vf3C() = 0;                                                        // 0x3C
    virtual void* GetMemImage() = 0;                                                // 0x40
    virtual void vf44() = 0;                                                        // 0x44
    virtual void SetMemImageParam(int param) {} // 0x48 (weak copy in tPrimGroup's TU, 0x80159608)
};

class pddiPrimBuffer : public pddiObject {
public:
    virtual void Create(int primType, unsigned int format, int unk, int numVertices,
                        int numIndices) = 0;                         // 0x18
    virtual void SetMemImage(int size, void* data) = 0;              // 0x1C
    virtual void SetIndexImageSize(int size) = 0;                    // 0x20
    virtual pddiPrimBufferStream* GetStream() = 0;                   // 0x24
    virtual void CloseStream(pddiPrimBufferStream* stream) = 0;      // 0x28
    virtual void* GetIndexImage() = 0;                               // 0x2C
    virtual void SetIndexCount(int count) = 0;                       // 0x30
    virtual void SetIndices(unsigned short* indices, int count) = 0; // 0x34
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void SetOffset(int offset) {} // 0x44 (weak copy in tPrimGroup's TU, 0x80156B70)
};

// Hardware skinning (tContext +0xF4).
class pddiExtHardwareSkinning {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual pddiPrimBuffer* NewPrimBuffer(unsigned int format, bool memImage); // 0x18
    virtual void vf1C();
    virtual void Begin();                                                    // 0x20
    virtual void End();                                                      // 0x24
    virtual void SetMatrix(int index, rmt::Matrix* matrix);                  // 0x28
    virtual void DrawPrimBuffer(pddiShader* shader, pddiPrimBuffer* buffer); // 0x2C
};

#endif
