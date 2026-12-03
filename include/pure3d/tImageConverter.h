#ifndef PURE3D_TIMAGECONVERTER_H
#define PURE3D_TIMAGECONVERTER_H

// pure3d tImageConverter: converts between tImages, pddi textures/surfaces and pddi lock buffers.
// TU pure3d/tImageConverter.cpp (.text 0x8014CCE0-0x8014DF40, .data 0x8024EA60-0x8024EC10).
// vtable 0x8024EBD4, size 0x4 (vptr only).
#include "pure3d/tImage.h"

// TODO(header): pddi (pddiLockInfo, pddiTexture, the context's display) - no pddi headers yet
#ifndef PDDI_LOCKINFO_IMG_TODO
#define PDDI_LOCKINFO_IMG_TODO
// A locked texture / surface buffer and its pixel format.
struct pddiLockInfo {
    int width;           // 0x0
    int height;          // 0x4
    int depth;           // 0x8 (bits per pixel)
    int m_unkC;          // 0xC
    int format;          // 0x10
    bool native;         // 0x14 (32-bit buffer already in pddiColour order)
    unsigned int rPos;   // 0x18
    unsigned int gPos;   // 0x1C
    unsigned int bPos;   // 0x20
    unsigned int aPos;   // 0x24
    unsigned int rShift; // 0x28
    unsigned int gShift; // 0x2C
    unsigned int bShift; // 0x30
    unsigned int aShift; // 0x34
    unsigned int rMask;  // 0x38
    unsigned int gMask;  // 0x3C
    unsigned int bMask;  // 0x40
    unsigned int aMask;  // 0x44
    int pitch;           // 0x48 (bytes)
    int m_unk4C;         // 0x4C
    void* bits;          // 0x50
    void* palette;       // 0x54

    // pddiColour (A8R8G8B8) -> this buffer's pixel format.
    unsigned int MakePixel(unsigned int c) {
        return (((c & 0x00FF0000) >> rShift) << rPos) | (((c & 0x0000FF00) >> gShift) << gPos) |
               (((c & 0x000000FF) >> bShift) << bPos) | (((c & 0xFF000000) >> aShift) << aPos);
    }
};

class pddiTexture {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual int GetLastError(); // 0x10
    virtual void vf14();
    virtual bool Create(int width, int height, int bpp, int alphaDepth, int nMip, int type,
                        int usage); // 0x18
    virtual void vf1C();
    virtual int GetPixelFormat(); // 0x20
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void SetPalette(int count, unsigned int* palette); // 0x3C
    virtual void vf40();
    virtual pddiLockInfo* Lock(int mip, void* rect); // 0x44
    virtual void Unlock(int mip);                    // 0x48
};

// The object at tContext+0xF0 (the display): a source of lockable screen-sized surfaces.
class pddiSurface {
public:
    virtual void vf08();
    virtual void Release(); // 0xC
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int GetWidth();  // 0x1C
    virtual int GetHeight(); // 0x20
    virtual void vf24();
    virtual pddiLockInfo* Lock(int mode); // 0x28
    virtual void Unlock();                // 0x2C
};
struct pddiRect {
    int left;   // 0x0
    int top;    // 0x4
    int right;  // 0x8
    int bottom; // 0xC
};
class pddiDisplay {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual int GetHeight(); // 0x20
    virtual int GetWidth();  // 0x24
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void Screenshot(pddiSurface* surface, pddiRect* rect); // 0x40
    virtual void vf44();
    virtual pddiSurface* NewSurface(int width, int height); // 0x48
};
#endif
// end TODO(header)

// TODO(header): tTexture (ctor 0x8015EDAC)
#ifndef PURE3D_TTEXTURE_IMG_TODO
#define PURE3D_TTEXTURE_IMG_TODO
class tTexture : public tEntity {
public:
    tTexture(); // 0x8015EDAC
    pddiTexture* m_pddi; // 0x10
    int m_unk14;         // 0x14
};
extern "C" void fn_80146F24(tEntity* dst, tEntity* src); // tEntity: copy the UID
#endif
// end TODO(header)

class tImageConverter {
public:
    tImageConverter();
    virtual ~tImageConverter();
    // The second argument is unused here (tSprite passes its m_noTiling, others 0).
    virtual tTexture* ImageToTexture(tImage* image, int noTiling = 0);        // 0xC
    virtual void* fn_8014CF88();                                              // 0x10
    virtual void* fn_8014CF80();                                              // 0x14
    virtual pddiSurface* ImageToSurface(tImage* image);                       // 0x18
    virtual tImage* SurfaceToImage(pddiSurface* surface);                     // 0x1C
    virtual tImage* LockToImage(pddiLockInfo* info);                          // 0x20
    virtual tImage* Screenshot();                                             // 0x24
    virtual void UpdateTexture(tImage* image, tTexture* texture, int mip);   // 0x28
    virtual void fn_8014D144();                                               // 0x2C
    virtual void ImageToLock(tImage* image, pddiLockInfo* info);              // 0x30
    virtual void CopyLockToImage(pddiLockInfo* info, tImage* image);          // 0x34

    void Copy8(tImage* image, pddiLockInfo* info);
    static void Copy32(unsigned int* src, unsigned int* dst, pddiLockInfo* info);
    void Convert16(tImage* image, pddiLockInfo* info);
    void Convert32(tImage* image, pddiLockInfo* info);
    void Pack16(unsigned int* src, unsigned short* dst, pddiLockInfo* info);
    void Convert16Slow(tImage* image, unsigned short* dst, pddiLockInfo* info);
    void Convert32Slow(tImage* image, unsigned int* dst, pddiLockInfo* info);
};

#endif
