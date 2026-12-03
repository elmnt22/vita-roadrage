#ifndef PDDI_PDDISHADER_H
#define PDDI_PDDISHADER_H

// pddiShader: a pddi material instance (tShader +0x10). Parameters are set by 4-char ids.
#include "pddi/pddiTypes.h"

class pddiShader : public pddiObject {
public:
    pddiShader() {}
    virtual ~pddiShader() {} // 0x14 (inline: the shaders' dtors reset the vtable, then ~pddiObject)
    virtual const char* GetType();                                        // 0x18 ("lightmap", ...)
    virtual void SetTexture(unsigned int param, pddiTexture* texture);    // 0x1C
    virtual void SetInt(unsigned int param, int value);                   // 0x20
    virtual void SetFloat(unsigned int param, float value);               // 0x24
    virtual void SetColour(unsigned int param, pddiColour colour);        // 0x28
    virtual void SetVector(unsigned int param, const rmt::Vector& value); // 0x2C
    virtual void SetMatrix(unsigned int param, const rmt::Matrix& value); // 0x30
    virtual int GetPasses();                                              // 0x34
    virtual void SetPass(int pass);                                       // 0x38
    virtual void SetupShader();                                           // 0x3C
    virtual void EndShader();                                             // 0x40

    // Identifies the shader setup; the GameCube context skips SetupShader when the same id is
    // already current (gcContext.cpp, lbl_802A70A0).
    unsigned int m_id; // 0xC
};

#endif

// pure3d/tShader.h's inline setters forward to this class: compile them now if tShader is declared.
#ifdef PURE3D_TSHADER_H
#include "pure3d/tShader.h"
#endif
