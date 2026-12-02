#ifndef PURE3D_TSHADER_H
#define PURE3D_TSHADER_H

// pure3d tShader (a named wrapper around a pddiShader) and the shader / shader-definition / material
// chunk loaders. TU .text 0x8015A510-0x8015B94C (src/pure3d/tShader.cpp), .data
// 0x80250B48-0x80250D98, .sdata 0x802A5C30-0x802A5C90, .rodata 0x802010E0-0x802012E0.
//   tShader                 vtable 0x80250D6C { dtor }, size 0x18
//   tShaderLoader           vtable 0x80250D28 (chunk 0x11000)
//   tShaderDefinitionLoader vtable 0x80250C54 { dtor, Load, CheckChunkID } (chunk 0x11001; a plain
//                           tChunkHandler: the vtable has no ReleaseObject slot)
//   tMaterialLoader         vtable 0x80250C04 (chunk 0x3120, old material chunks -> "simple" shaders)
#include "pure3d/tChunkHandler.h"
#include "pure3d/tChunkFile.h"
#include "pure3d/tEntityStore.h"

class pddiShader;
class pddiTexture;
struct pddiColour;
class tTexture;
namespace rmt {
class Vector;
class Matrix;
}

class tShader : public tEntity {
public:
    tShader();                                    // 0x8015A510 ("simple")
    tShader(const char* type, const char* param); // 0x8015A5A8
    virtual ~tShader();                           // 0x8015A658

    pddiShader* GetShader() { return m_shader; }
    // inline setters forwarding to the pddiShader (defined where pddi is declared)
    void SetTexture(unsigned int param, tTexture* texture);
    void SetInt(unsigned int param, int value);
    void SetFloat(unsigned int param, float value);
    void SetColour(unsigned int param, pddiColour colour);
    void SetVector(unsigned int param, const rmt::Vector& value);
    void SetMatrix(unsigned int param, const rmt::Matrix& value);

    pddiShader* m_shader; // 0x10
    int m_unk14;          // 0x14
};

class tShaderLoader : public tSimpleChunkHandler {
public:
    tShaderLoader();
    virtual ~tShaderLoader() {}
    virtual tEntity* LoadObject(tChunkFile* file, tEntityStore* store);
};

class tShaderDefinitionLoader : public tChunkHandler {
public:
    virtual ~tShaderDefinitionLoader() {}
    virtual bool CheckChunkID(unsigned int id);
    virtual int Load(tChunkFile* file, tEntityStore* store);
};

class tMaterialLoader : public tSimpleChunkHandler {
public:
    tMaterialLoader();
    virtual ~tMaterialLoader() {}
    virtual tEntity* LoadObject(tChunkFile* file, tEntityStore* store);
};

#endif
