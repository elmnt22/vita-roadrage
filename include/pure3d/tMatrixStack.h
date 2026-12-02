#ifndef PURE3D_TMATRIXSTACK_H
#define PURE3D_TMATRIXSTACK_H

// pure3d tMatrixStack: the abstract matrix stack a tContext owns. Its (non-inline) dtor 0x80142E98
// is the key function, so the vtable (0x8024DFBC: dtor + 18 pure slots) lives in the tContext TU.
// Implementations: tBasicMatrixStack (0x8015342C-), tPddiMatrixStack (0x80153F28-).
#include "radmath/radmath.hpp"

class tMatrixStack {
public:
    virtual ~tMatrixStack();
    virtual void Load(const rmt::Matrix& m) = 0;     // 0xC
    virtual void LoadIdentity() = 0;                 // 0x10
    virtual void Push() = 0;                         // 0x14
    virtual void Pop() = 0;                          // 0x18
    virtual void Multiply(const rmt::Matrix& m) = 0; // 0x1C
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
    virtual void vf3C() = 0;
    virtual void vf40() = 0;
    virtual void vf44() = 0;
    virtual rmt::Matrix* Top() = 0; // 0x48
    virtual void vf4C() = 0;
    virtual void vf50() = 0;
};

#endif
