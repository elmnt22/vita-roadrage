// UNIT-NOTE: the shader TU: .text 0x8015A510-0x8015B94C (tShader, tShaderLoader,
// tShaderDefinitionLoader, tMaterialLoader, then the weak loader dtors), .data
// 0x80250B48-0x80250D98, .sdata 0x802A5C30-0x802A5C90, .rodata 0x802010E0-0x802012E0 (two zero
// initialisers).
#define PURE3D_TCHUNKFILE_IMPL
#include "pure3d/tShader.h"
#include "pure3d/tTexture.h"
#include "pure3d/tContext.h"
#include "radmath/radmath.hpp"

// TODO(header): pddi (only what is used here)
#ifndef PDDI_SHADER_C_TODO
#define PDDI_SHADER_C_TODO
class pddiTexture;
struct pddiColour {
    pddiColour() {}
    pddiColour(unsigned int v) : c(v) {}
    unsigned int c;
};
class pddiShader {
public:
    virtual void AddRef();                                                   // 0x08
    virtual void Release();                                                  // 0x0C
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void SetTexture(unsigned int param, pddiTexture* texture);       // 0x1C
    virtual void SetInt(unsigned int param, int value);                      // 0x20
    virtual void SetFloat(unsigned int param, float value);                  // 0x24
    virtual void SetColour(unsigned int param, pddiColour colour);           // 0x28
    virtual void SetVector(unsigned int param, const rmt::Vector& value);    // 0x2C
    virtual void SetMatrix(unsigned int param, const rmt::Matrix& value);    // 0x30
};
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
    virtual void vf28();
    virtual pddiShader* NewShader(pddiRenderContext* context, const char* type,
                                  const char* param);                        // 0x2C
    virtual void AddShaderDefinition(const char* name, const char* source);  // 0x30
};
#endif
// end TODO(header)


inline void tShader::SetTexture(unsigned int param, tTexture* texture) {
    m_shader->SetTexture(param, texture ? texture->m_pddi : 0);
}
inline void tShader::SetInt(unsigned int param, int value) {
    m_shader->SetInt(param, value);
}
inline void tShader::SetFloat(unsigned int param, float value) {
    m_shader->SetFloat(param, value);
}
inline void tShader::SetColour(unsigned int param, pddiColour colour) {
    m_shader->SetColour(param, colour);
}
inline void tShader::SetVector(unsigned int param, const rmt::Vector& value) {
    m_shader->SetVector(param, value);
}
inline void tShader::SetMatrix(unsigned int param, const rmt::Matrix& value) {
    m_shader->SetMatrix(param, value);
}

// TODO(header): pure3d temp allocator
extern "C" void* fn_801634D8(unsigned long size); // allocate
extern "C" void fn_80163500(void* p);             // free
// end TODO(header)

// p3d::context / p3d::pddi / p3d::device stand-ins (their inline nesting sets the frame sizes)
inline tContext* Ctx() {
    return p3dContext();
}
inline tContext* CtxL() {
    tContext* c = p3dContext();
    return c;
}
inline pddiDevice* GetDevice(tContext* c) {
    return c->m_device;
}
inline pddiRenderContext* p3dPddi() {
    return CtxL()->GetRenderContext();
}
inline pddiDevice* p3dDevice() {
    pddiDevice* d = CtxL()->m_device;
    return d;
}
// p3d::MallocTemp
inline void* MallocTemp(unsigned long size) {
    void* p = fn_801634D8(size);
    return p;
}

// tEntityStore::Find<T>(const char*) with the named MakeUID (tEntityStore.h calls fn_80146F38)
template <class T>
inline T* FindNamed(tEntityStore* store, const char* name) {
    return store->FindUID<T>(tName::MakeUID(name));
}
// p3d::find<T>(store, name)
template <class T>
inline T* p3dFind(tEntityStore* store, const char* name) {
    return FindNamed<T>(store, name);
}

// 0x8015A510
tShader::tShader() {
    m_shader = p3dDevice()->NewShader(p3dPddi(), "simple", 0);
    m_shader->AddRef();
}

// 0x8015A5A8
tShader::tShader(const char* type, const char* param) {
    m_shader = p3dDevice()->NewShader(p3dPddi(), type, param);
    m_shader->AddRef();
}

// 0x8015A658
tShader::~tShader() {
    if (m_shader) {
        m_shader->Release();
    }
    m_shader = 0;
}

// 0x8015A6E0
tShaderLoader::tShaderLoader() : tSimpleChunkHandler(0x11000) {}

// 0x8015A740
// NONMATCHING: stack layout only (frame 0x5C8 vs 0x598; inline temporaries placed differently), code identical
tEntity* tShaderLoader::LoadObject(tChunkFile* file, tEntityStore* store) {
    char name[128];
    char type[128];
    file->GetPString(name);
    tShader* shader = FindNamed<tShader>(store, name);
    if (shader) {
        return shader;
    }
    int version = file->GetLong();
    file->GetPString(type);
    int hasTranslucency = file->GetLong();
    int vertexNeeds = file->GetLong();
    int vertexMask = file->GetLong();
    int numParams = file->GetLong();

    while (file->ChunksRemaining()) {
        file->BeginChunk();
        switch (file->GetCurrentID()) {
        case 0x11001: {
            char defName[256];
            file->GetPString(defName);
            int length = file->GetLong();
            char* param = (char*)MallocTemp(length + 1);
            file->GetData(param, length, 1);
            param[length] = 0;
            shader = new tShader(type, param);
            fn_80163500(param);
            break;
        }
        case 0x11002: {
            if (!shader) {
                shader = new tShader(type, 0);
            }
            unsigned int param = file->GetLong();
            char texName[256];
            file->GetPString(texName);
            tTexture* texture = p3dFind<tTexture>(store, texName);
            shader->SetTexture(param, texture);
            break;
        }
        case 0x11003: {
            if (!shader) {
                shader = new tShader(type, 0);
            }
            unsigned int param = file->GetLong();
            int value = file->GetLong();
            shader->SetInt(param, value);
            break;
        }
        case 0x11004: {
            if (!shader) {
                shader = new tShader(type, 0);
            }
            unsigned int param = file->GetLong();
            shader->SetFloat(param, file->GetFloat());
            break;
        }
        case 0x11005: {
            if (!shader) {
                shader = new tShader(type, 0);
            }
            unsigned int param = file->GetLong();
            shader->SetColour(param, pddiColour(file->GetLong()));
            break;
        }
        case 0x11006: {
            if (!shader) {
                shader = new tShader(type, 0);
            }
            unsigned int param = file->GetLong();
            rmt::Vector v;
            v.x = file->GetFloat();
            v.y = file->GetFloat();
            v.z = file->GetFloat();
            shader->SetVector(param, v);
            break;
        }
        case 0x11007: {
            if (!shader) {
                shader = new tShader(type, 0);
            }
            unsigned int param = file->GetLong();
            rmt::Matrix m;
            file->GetData(&m, 16, 4);
            shader->SetMatrix(param, m);
            break;
        }
        }
        file->EndChunk();
    }
    if (!shader) {
        shader = new tShader(type, 0);
    }
    shader->SetName(name);
    return shader;
}

// 0x8015B058
bool tShaderDefinitionLoader::CheckChunkID(unsigned int id) {
    return id == 0x11001;
}

// 0x8015B070
int tShaderDefinitionLoader::Load(tChunkFile* file, tEntityStore* store) {
    char name[256];
    file->GetPString(name);
    int length = file->GetLong();
    char* source = (char*)MallocTemp(length + 1);
    file->GetData(source, length, 1);
    source[length] = 0;
    GetDevice(Ctx())->AddShaderDefinition(name, source);
    fn_80163500(source);
    return 0;
}

// 0x8015B170
tMaterialLoader::tMaterialLoader() : tSimpleChunkHandler(0x3120) {}

// 0x8015B1CC
// NONMATCHING: stack layout only (inline temporaries placed differently), code identical
tEntity* tMaterialLoader::LoadObject(tChunkFile* file, tEntityStore* store) {
    tShader* shader = new tShader;
    char name[128];
    file->GetPString(name);
    shader->SetName(name);
    file->GetLong();
    file->GetLong();
    while (file->ChunksRemaining()) {
        file->BeginChunk();
        if (file->GetCurrentID() == 0x3125) {
            char matName[255] = {0};
            char texName[255] = {0};
            file->GetPString(matName);
            file->GetLong();
            file->GetLong();
            file->GetPString(texName);
            tTexture* texture = p3dFind<tTexture>(store, texName);
            shader->SetTexture(0x584554, texture);
            file->GetLong();
            shader->SetInt(0x444D5655, file->GetLong());
            file->GetLong();
            shader->SetInt(0x444D4946, file->GetLong());
            shader->SetInt(0x444D4853, file->GetLong());
            shader->SetInt(0x54494C, file->GetLong() == 1);
            shader->SetColour(0x49424D41, pddiColour(file->GetLong()));
            shader->SetColour(0x46464944, pddiColour(file->GetLong()));
            shader->SetColour(0x53494D45, pddiColour(file->GetLong()));
            shader->SetColour(0x43455053, pddiColour(file->GetLong()));
            shader->SetFloat(0x4E494853, file->GetFloat());
            shader->SetInt(0x444D4C42, file->GetLong());
            shader->SetInt(0x54535441, file->GetLong() == 1);
            shader->SetInt(0x504D4341, file->GetLong());
        }
        file->EndChunk();
    }
    return shader;
}

// @rename 0x8015B7D0 __dt__15tMaterialLoaderFv
// @rename 0x8015B854 __dt__23tShaderDefinitionLoaderFv
// @rename 0x8015B8C8 __dt__13tShaderLoaderFv
