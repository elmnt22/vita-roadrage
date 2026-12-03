#ifndef PDDI_PDDIBASESHADER_H
#define PDDI_PDDIBASESHADER_H

// pddiBaseShader: the portable shader base (vtable 0x8025BA30). Shader parameters are set by id
// through per-class tables of {id, member function} that the GameCube shaders return from the
// Get*Params virtuals; the generic setters (0x801A13DC-0x801A1718, pddiObject TU) look the id up
// and call the member through the pointer, then give the shader a new id (a parameter changed).
#include "pddi/pddiShader.h"

class pddiBaseShader;

// The pddi shader-id counter and the shader the context last set up (gcContext.cpp).
extern "C" unsigned int lbl_802A99F8; // next shader id
extern "C" pddiShader* lbl_802A99FC;  // current shader
// pddi shader object statistics (pddiObject TU .sbss).
extern "C" int lbl_802A99E8; // bytes of pddi shader objects alive
extern "C" int lbl_802A99EC; // number of pddi shader objects alive

typedef void (pddiBaseShader::*pddiShaderTexFn)(pddiTexture* texture);
typedef void (pddiBaseShader::*pddiShaderIntFn)(int value);
typedef void (pddiBaseShader::*pddiShaderFloatFn)(float value);
typedef void (pddiBaseShader::*pddiShaderColourFn)(pddiColour colour);
typedef void (pddiBaseShader::*pddiShaderVectorFn)(const rmt::Vector& v);
typedef void (pddiBaseShader::*pddiShaderMatrixFn)(const rmt::Matrix& m);

// One table entry (0x10); the tables end with an entry whose id is 0.
struct pddiShaderTexParam {
    unsigned int id;
    pddiShaderTexFn func;
};
struct pddiShaderIntParam {
    unsigned int id;
    pddiShaderIntFn func;
};
struct pddiShaderFloatParam {
    unsigned int id;
    pddiShaderFloatFn func;
};
struct pddiShaderColourParam {
    unsigned int id;
    pddiShaderColourFn func;
};
// GetVectorParams / GetMatrixParams return these tables as void*.
struct pddiShaderVectorParam {
    unsigned int id;
    pddiShaderVectorFn func;
};
struct pddiShaderMatrixParam {
    unsigned int id;
    pddiShaderMatrixFn func;
};

// Parameter ids are four characters stored first-letter-lowest (PDDI_SP('T','E','X',0) = 0x00584554).
#define PDDI_SP(a, b, c, d) ((unsigned int)(a) | ((unsigned int)(b) << 8) | ((unsigned int)(c) << 16) | ((unsigned int)(d) << 24))

class pddiBaseShader : public pddiShader {
public:
    pddiBaseShader() { m_id = lbl_802A99F8++; }
    virtual ~pddiBaseShader() {
        if (lbl_802A99FC == this) {
            lbl_802A99FC = 0;
        }
    }

    virtual const char* GetType() = 0;                                  // 0x18
    // The generic setters return whether the id was found (pddiShader declares them void).
    virtual void SetTexture(unsigned int param, pddiTexture* texture);  // 0x1C 0x801A13DC
    virtual void SetInt(unsigned int param, int value);                 // 0x20 0x801A1480
    virtual void SetFloat(unsigned int param, float value);             // 0x24 0x801A1524
    virtual void SetColour(unsigned int param, pddiColour colour);      // 0x28 0x801A15C8
    virtual void SetVector(unsigned int param, const rmt::Vector& v);   // 0x2C 0x801A1674
    virtual void SetMatrix(unsigned int param, const rmt::Matrix& m);   // 0x30 0x801A1718
    virtual int GetPasses() = 0;                                        // 0x34
    virtual void SetPass(int pass) = 0;                                 // 0x38
    virtual void SetupShader() {}                                       // 0x3C (weak 0x800BE8AC)
    virtual void EndShader() {}                                         // 0x40 (weak 0x800BE8B0)
    virtual pddiShaderTexParam* GetTextureParams() { return 0; }        // 0x44 (weak 0x8019E1F8)
    virtual pddiShaderIntParam* GetIntParams() { return 0; }            // 0x48 (weak 0x8019E200)
    virtual pddiShaderFloatParam* GetFloatParams() { return 0; }        // 0x4C (weak 0x8019E208)
    virtual pddiShaderColourParam* GetColourParams() { return 0; }      // 0x50 (weak 0x8019E210)
    virtual void* GetVectorParams() { return 0; }                       // 0x54 (weak 0x8019C7B4)
    virtual void* GetMatrixParams() { return 0; }                       // 0x58 (weak 0x8019C7BC)
};

#endif
