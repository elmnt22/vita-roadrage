#ifndef PDDI_PDDIDEVICE_H
#define PDDI_PDDIDEVICE_H

// pddiDevice (tContext +0xE8): the pddi object factory.
#include "pddi/pddiTypes.h"

class pddiDevice : public pddiObject {
public:
    virtual void vf18();
    virtual pddiDisplay* NewDisplay(int id);                            // 0x1C
    virtual pddiRenderContext* NewRenderContext(pddiDisplay* display);  // 0x20
    virtual pddiTexture* NewTexture(pddiRenderContext* context);        // 0x24
    virtual pddiPrimBuffer* NewPrimBuffer(pddiRenderContext* context);  // 0x28 (uninitialised)
    virtual pddiShader* NewShader(pddiRenderContext* context, const char* type,
                                  const char* param);                   // 0x2C
    virtual void AddShaderDefinition(const char* name, const char* source); // 0x30
};

#endif
