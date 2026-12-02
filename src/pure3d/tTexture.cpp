// UNIT-NOTE: the tTexture TU: .text 0x8015EDAC-0x8015FC48 (tTexture ctor/dtor, tTextureLoader,
// tTextureLoaderV13), .data 0x802511B8-0x802513B8, no .sdata2.
#define PURE3D_TCHUNKFILE_IMPL
#include "pure3d/tTexture.h"
#include "pure3d/tImageHandler.h"
#include "pure3d/tChunkFile.h"
#include "pure3d/tEntityStore.h"

// TODO(header): pddi device / texture slots used here (no pddi headers yet; pure3d/tTextureFont.cpp
// has the same block)
#ifndef PURE3D_PDDITEXTURE_T_TODO
#define PURE3D_PDDITEXTURE_T_TODO
class pddiTextureT {
public:
    virtual void AddRef();  // 0x08
    virtual void Release(); // 0x0C
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual int GetWidth();  // 0x24
    virtual int GetHeight(); // 0x28
    virtual void vf2C();
    virtual void vf30();
    virtual int GetNumMipMaps(); // 0x34
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void SetPriority(int priority); // 0x58
};
class pddiDeviceT {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual pddiTexture* NewTexture(pddiRenderContext* context); // 0x24
};
inline pddiTextureT* PDDI(pddiTexture* t) { return (pddiTextureT*)t; }
#endif
// end TODO(header)

// TODO(header): tChunkFile 0x80142CA4 takes the tFile* returned by GetFile (empty; pure3d/tChunkFile.h
// declares it without the argument)
class tChunkFileT {
public:
    void fn_80142CA4(tFile* file);
};
inline void ReturnFile(tChunkFile* chunk, tFile* file) { ((tChunkFileT*)chunk)->fn_80142CA4(file); }
// end TODO(header)

template <class T>
inline T* p3dFind(const char* name) {
    tEntityStore* inventory = p3dContext()->m_inventory;
    return inventory->Find<T>(name);
}

// TODO(header): pure3d's p3d::device / p3d::pddi accessors
inline pddiRenderContext* p3dRenderContext() { return p3dContext()->m_renderContext; }
inline pddiDeviceT* p3dDeviceT() { return (pddiDeviceT*)p3dContext()->m_device; }
// end TODO(header)

// NONMATCHING: frame size only (target 0x40, ours 0x18: the original inlines more accessors)
// 0x8015EDAC
tTexture::tTexture() {
    m_pddi = p3dDeviceT()->NewTexture(p3dRenderContext());
    ((pddiTextureT*)m_pddi)->AddRef();
}

// 0x8015EE3C
tTexture::~tTexture() {
    ((pddiTextureT*)m_pddi)->Release();
}

// 0x8015EEB4
tTextureLoader::tTextureLoader() : tSimpleChunkHandler(0x19000) {
    m_factory = new tImageFactory;
    m_converter = new tImageConverter;
}

// 0x8015EF58
tTextureLoader::~tTextureLoader() {
    delete m_factory;
    delete m_converter;
}

// NONMATCHING: frame size (0x110 vs 0xF0) and the register of the name length (r27 vs r26)
// 0x8015F00C
tEntity* tTextureLoader::LoadObject(tChunkFile* file, tEntityStore* store) {
    char name[128];
    int bpp;
    int alphaDepth;
    int maxMip;
    int type;
    int usage;
    int priority;
    bool gotVolume;
    int mip;
    bool gotImage;
    file->GetPString(name);
    tTexture* tex = p3dFind<tTexture>(name);
    if (tex) {
        return tex;
    }
    file->GetLong();
    file->GetLong();
    file->GetLong();
    bpp = file->GetLong();
    alphaDepth = file->GetLong();
    int numMips = file->GetLong();
    maxMip = numMips ? numMips - 1 : numMips;
    type = file->GetLong();
    usage = file->GetLong();
    priority = file->GetLong();
    m_factory->m_bpp = bpp;
    m_factory->fn_8014F0C8(alphaDepth, maxMip, type, usage);
    gotImage = false;
    gotVolume = false;
    mip = 0;
    while (file->ChunksRemaining() && mip <= maxMip) {
        switch (file->BeginChunk()) {
        case 0x19001:
            if (!gotVolume) {
                tex = LoadImage(file, m_factory, tex, mip);
                gotVolume = false;
                gotImage = true;
                mip++;
            }
            break;
        case 0x19004:
            if (!gotImage) {
                tex = LoadVolumeImage(file, m_factory, tex, mip, maxMip);
                gotVolume = true;
                gotImage = false;
                mip++;
            }
            break;
        }
        file->EndChunk();
    }
    tex->SetName(name);
    PDDI(tex->m_pddi)->SetPriority(priority);
    return tex;
}

// NONMATCHING: frame size only (0x1F0 vs 0x1C8); fn_80142CA4 is called with the file (see TODO)
// 0x8015F2D0
tTexture* tTextureLoader::LoadImage(tChunkFile* file, tImageFactory* factory, tTexture* tex, int mip) {
    char name[128];
    char filename[256];
    if (!factory) {
        factory = m_factory;
    }
    file->GetPString(name);
    file->GetLong();
    file->GetLong();
    file->GetLong();
    file->GetLong();
    file->GetLong();
    file->GetLong();
    int format = file->GetLong();
    tTexture* result = tex;
    while (file->ChunksRemaining()) {
        switch (file->BeginChunk()) {
        case 0x19002: {
            int size = file->GetLong();
            if (!result) {
                tFile* f = file->GetFile();
                result = factory->fn_8014F450(f, name, size, format);
                ReturnFile(file, f);
            } else {
                tFile* f = file->GetFile();
                factory->fn_8014F5FC(f, result, format, mip);
                ReturnFile(file, f);
            }
            break;
        }
        case 0x19003:
            file->GetPString(filename);
            if (!result) {
                result = factory->fn_8014F318(filename, name);
            } else {
                factory->fn_8014F564(filename, result, mip);
            }
            break;
        }
        file->EndChunk();
    }
    return result;
}

// NONMATCHING: frame size only (0xF8 vs 0xC0)
// 0x8015F534
tTexture* tTextureLoader::LoadVolumeImage(tChunkFile* file, tImageFactory* factory, tTexture* tex,
                                          int mip, int maxMip) {
    char name[128];
    if (!factory) {
        factory = m_factory;
    }
    file->GetPString(name);
    file->GetLong();
    file->GetLong();
    file->GetLong();
    file->GetLong();
    file->GetLong();
    file->GetLong();
    file->GetLong();
    file->GetLong();
    while (file->ChunksRemaining()) {
        switch (file->BeginChunk()) {
        case 0x19001:
            if (!tex) {
                tex = LoadImage(file, factory, tex, 0);
            }
            break;
        }
        file->EndChunk();
    }
    return tex;
}

// 0x8015F6B4
tTextureLoaderV13::tTextureLoaderV13() : tSimpleChunkHandler(0x3500) {
    m_factory = new tImageFactory;
}

// 0x8015F734
tTextureLoaderV13::~tTextureLoaderV13() {
    delete m_factory;
}

// NONMATCHING: frame size only
// 0x8015F7C8
tEntity* tTextureLoaderV13::LoadObject(tChunkFile* file, tEntityStore* store) {
    char name[128];
    file->GetPString(name);
    file->GetLong();
    file->GetLong();
    file->GetLong();
    int bpp = file->GetLong();
    int alphaDepth = file->GetLong();
    int numMips = file->GetLong();
    int maxMip = numMips ? numMips - 1 : numMips;
    file->GetLong();
    int type = file->GetLong();
    int usage = file->GetLong();
    int priority = file->GetLong();
    m_factory->m_bpp = bpp;
    m_factory->fn_8014F0C8(alphaDepth, maxMip, type, usage);
    file->BeginChunk();
    tTexture* tex = LoadImage(file, m_factory, 0, 0);
    file->EndChunk();
    if (tex) {
        tex->SetName(name);
        PDDI(tex->m_pddi)->SetPriority(priority);
        if (PDDI(tex->m_pddi)->GetNumMipMaps() > 0) {
            for (int i = 1; i <= maxMip; i++) {
                file->BeginChunk();
                LoadImage(file, m_factory, tex, i);
                file->EndChunk();
            }
        }
    }
    return tex;
}

// NONMATCHING: frame size only; fn_80142CA4 is called with the file (see TODO)
// 0x8015FA08
tTexture* tTextureLoaderV13::LoadImage(tChunkFile* file, tImageFactory* factory, tTexture* tex,
                                       int mip) {
    char name[128];
    char filename[256];
    if (!factory) {
        factory = m_factory;
    }
    file->GetPString(name);
    file->GetLong();
    file->GetLong();
    file->GetLong();
    file->GetLong();
    file->GetLong();
    file->GetLong();
    int format = file->GetLong();
    tTexture* result = tex;
    while (file->ChunksRemaining()) {
        file->BeginChunk();
        switch (file->GetCurrentID()) {
        case 0x3511: {
            int size = file->GetLong();
            if (!result) {
                tFile* f = file->GetFile();
                result = factory->fn_8014F450(f, name, size, format);
                ReturnFile(file, f);
            } else {
                tFile* f = file->GetFile();
                factory->fn_8014F5FC(f, result, format, mip);
                ReturnFile(file, f);
            }
            break;
        }
        case 0x3512:
            file->GetPString(filename);
            result = factory->fn_8014F318(filename, name);
            break;
        }
        file->EndChunk();
    }
    return result;
}
