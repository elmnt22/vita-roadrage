#ifndef PDDI_PDDITEXTURE_H
#define PDDI_PDDITEXTURE_H

// pddiTexture (tTexture +0x10). pure3d/tImageConverter.h still carries its own copy (with
// pddiLockInfo / pddiSurface / pddiDisplay); a TU cannot include both until that copy is switched.
#include "pddi/pddiTypes.h"

class pddiTexture : public pddiObject {
public:
    virtual bool Create(int width, int height, int bpp, int alphaDepth, int nMip, int type,
                        int usage);                        // 0x18
    virtual void vf1C();
    virtual int GetPixelFormat();                          // 0x20
    virtual int GetWidth();                                // 0x24
    virtual int GetHeight();                               // 0x28
    virtual void vf2C();
    virtual void vf30();
    virtual int GetNumMipMaps();                           // 0x34
    virtual void vf38();
    virtual void SetPalette(int count, unsigned int* palette); // 0x3C
    virtual void vf40();
    virtual pddiLockInfo* Lock(int mip, void* rect);       // 0x44
    virtual void Unlock(int mip);                          // 0x48
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void SetPriority(int priority);                // 0x58
};

#endif
