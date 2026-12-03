#ifndef PDDI_PDDITYPES_H
#define PDDI_PDDITYPES_H

// pddi value types and the pddiObject base shared by the pddi interfaces (pddi/*.h).
// The GameCube pddi itself (pddi/gc) is linked from the library and not decompiled; these headers
// only declare what pure3d and the game call.

namespace rmt {
class Vector;
class Matrix;
}

class tColour; // pure3d's packed ARGB colour (the same thing as pddiColour in the original)

class pddiObject;
class pddiDevice;
class pddiDisplay;
class pddiRenderContext;
class pddiShader;
class pddiTexture;
class pddiPrimStream;
class gcPrimStream;
class pddiPrimBuffer;
class pddiPrimBufferStream;
class pddiExtHardwareSkinning;
struct pddiLockInfo;
struct pddiRect;

// Packed A8R8G8B8 colour, passed by value.
struct pddiColour {
    pddiColour() {}
    pddiColour(unsigned int colour) : c(colour) {}
    int Red() const {
        int v = (c >> 16) & 0xFF;
        return v;
    }
    int Green() const {
        int v = (c >> 8) & 0xFF;
        return v;
    }
    int Blue() const {
        int v = c & 0xFF;
        return v;
    }
    int Alpha() const {
        int v = (c >> 24) & 0xFF;
        return v;
    }
    unsigned int c; // 0x0
};

// Texture coordinate. The default ctor is emitted weak where arrays of it are new'ed
// (tVertexList's TU, 0x801638C0).
class pddiVector2 {
public:
    pddiVector2() {}
    void Set(float u_, float v_) {
        u = u_;
        v = v_;
    }
    float u, v;
};

// Reference-counted base of the pddi interfaces (device, display, render context, shader, texture,
// prim buffer): the first four vtable slots.
class pddiObject {
public:
    virtual void AddRef();      // 0x08
    virtual void Release();     // 0x0C
    virtual int GetLastError(); // 0x10
    virtual void vf14();        // 0x14
};

#endif
