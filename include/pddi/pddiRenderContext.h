#ifndef PDDI_PDDIRENDERCONTEXT_H
#define PDDI_PDDIRENDERCONTEXT_H

// pddiRenderContext: the pddi immediate-mode renderer (tContext +0xEC). Slot names follow the
// pddi interface order (frame, clear, matrix stack, projection, prims, lights, cull / z-buffer,
// ..., fog, state stack, extensions); vfNN slots are not used by decompiled code yet.
// The vtable (0x8025B288, 0x184 bytes) ends at slot 0x180; pddiBaseContext (pddi/pddiBaseContext.h)
// implements it and the GameCube context is gcContext (pddi/gc/gcContext.h).
// BeginPrims hands out the GameCube stream (pddi/pddiPrimStream.h) whose inline writers pure3d
// calls directly.
#include "pddi/pddiTypes.h"

class pddiRenderContext : public pddiObject {
public:
    // frame
    virtual void BeginFrame(); // 0x18
    virtual void EndFrame();   // 0x1C

    // buffer clearing
    virtual void SetClearColour(tColour colour);  // 0x20
    virtual void vf24();                          // 0x24 GetClearColour
    virtual void SetClearDepth(float depth);      // 0x28
    virtual void vf2C();                          // 0x2C GetClearDepth
    virtual void SetClearStencil(int stencil);    // 0x30
    virtual void vf34();                          // 0x34 GetClearStencil
    virtual void Clear(unsigned int bufferMask);  // 0x38

    // matrix stacks (type 0 = world/modelview, 1 = projection)
    virtual void IdentityMatrix(int type);                   // 0x3C
    virtual void LoadMatrix(int type, const rmt::Matrix& m); // 0x40
    virtual void PushMatrix(int type);                       // 0x44
    virtual void PopMatrix(int type);                        // 0x48
    virtual void MultMatrix(int type, const rmt::Matrix& m); // 0x4C
    virtual rmt::Matrix* GetMatrix(int type);                // 0x50

    // projection / viewport
    virtual void SetProjectionMode(int mode);                                        // 0x54
    virtual int GetProjectionMode();                                                 // 0x58
    virtual void SetViewWindow(float left, float top, float right, float bottom);   // 0x5C
    virtual void vf60();                                                             // 0x60 GetViewWindow
    virtual void SetProjection(float nearPlane, float farPlane, float fov, float aspect); // 0x64
    virtual void GetProjection(float* nearPlane, float* farPlane, float* fov,
                               float* aspect);                                       // 0x68
    virtual void SetScissor(pddiRect* rect);                                         // 0x6C
    virtual void GetScissor(pddiRect* rect);                                         // 0x70

    // primitives
    virtual gcPrimStream* BeginPrims(pddiShader* shader, int primType, unsigned int format,
                                     int count);                                    // 0x74
    virtual void EndPrims(gcPrimStream* stream);                                    // 0x78
    virtual void DrawPrimBuffer(pddiShader* shader, pddiPrimBuffer* buffer);        // 0x7C
    virtual void DrawString(const char* text, int x, int y, tColour colour);        // 0x80
    virtual int GetMaxLights();                                                     // 0x84

    // lighting
    virtual void SetAmbientLight(tColour colour);                            // 0x88
    virtual tColour GetAmbientLight();                                       // 0x8C
    virtual void EnableLight(int handle, bool enable);                       // 0x90
    virtual bool IsLightEnabled(int handle);                                 // 0x94
    virtual void SetLightType(int handle, int type);                         // 0x98
    virtual void vf9C();
    virtual void SetLightColour(int handle, tColour colour);                 // 0xA0
    virtual void vfA4();
    virtual void SetLightPosition(int handle, const rmt::Vector& position);  // 0xA8
    virtual void vfAC();
    virtual void SetLightDirection(int handle, const rmt::Vector& direction); // 0xB0
    virtual void vfB4();
    virtual void SetLightRange(int handle, float range);                     // 0xB8
    virtual void vfBC();
    virtual void SetLightAttenuation(int handle, float c, float l, float q); // 0xC0
    virtual void vfC4();
    virtual void SetLightCone(int handle, float phi, float theta, float falloff); // 0xC8
    virtual void vfCC();

    // culling, colour write, z-buffer
    virtual void SetCullMode(int mode);                           // 0xD0
    virtual int GetCullMode();                                    // 0xD4
    virtual void SetColourWrite(bool r, bool g, bool b, bool a);  // 0xD8
    virtual void vfDC();
    virtual void EnableZBuffer(bool enable);                      // 0xE0
    virtual bool IsZBufferEnabled();                              // 0xE4
    virtual void SetZCompare(int compare);                        // 0xE8
    virtual int GetZCompare();                                    // 0xEC
    virtual void SetZWrite(bool enable);                          // 0xF0
    virtual bool GetZWrite();                                     // 0xF4
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();

    // stencil, fill, alpha test (not used by decompiled code yet)
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void SetAlphaRef(float ref); // 0x138
    virtual float GetAlphaRef();          // 0x13C
    virtual void vf140(int mode);         // 0x140 (pddiRenderState +0x14)
    virtual void vf144();

    // fog
    virtual void EnableFog(bool enable);                                // 0x148
    virtual bool IsFogEnabled();                                        // 0x14C
    virtual void SetFog(tColour colour, float nearPlane, float farPlane); // 0x150
    virtual void GetFog(pddiColour* colour, float* start, float* end); // 0x154
    virtual void vf158();
    virtual void vf15C();

    // misc
    virtual int GetMaxTextureDimension(); // 0x160
    virtual void EnableStats(bool enable); // 0x164
    virtual void vf168();
    virtual void PushState(int state);    // 0x16C
    virtual void PopState(int state);     // 0x170
    virtual pddiObject* GetExtension(unsigned int id); // 0x174
    virtual bool VerifyExtension(unsigned int id);     // 0x178
    virtual void vf17C();                              // 0x17C (pddiBaseContext: inline, empty)
    virtual int vf180();                               // 0x180 (pddiBaseContext: inline, returns 0)
};

#endif
