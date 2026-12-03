#ifndef PDDI_PDDIBASECONTEXT_H
#define PDDI_PDDIBASECONTEXT_H

// pddiBaseContext: the portable part of every pddi render context (vtable 0x8025AFA4, TU
// game/pddiBaseContext.cpp, .text 0x8019E6EC-0x801A0D4C, not decompiled yet). It keeps the
// render state (matrix stacks, view / lighting / fog state) and forwards the hardware work to the
// platform context (gcContext) through the virtuals it adds at 0x184-0x1A0.
// Only the members the GameCube context uses are declared; slot addresses are the base
// implementations. vf names are placeholders until pddiBaseContext is decompiled.
#include "pddi/pddiRenderContext.h"
#include "radmath/matrix.hpp"

// A matrix stack (pddiBaseContext +0x20, one per matrix type).
struct pddiMatrixStack {
    rmt::Matrix* Top() { return &m_stack[m_top]; }

    unsigned char m_pad0[0x8]; // 0x0
    int m_top;                 // 0x8
    rmt::Matrix* m_stack;      // 0xC
};

// View / projection state (pddiBaseContext +0x48).
struct pddiViewState {
    unsigned char m_pad0[0x4];  // 0x0
    unsigned int m_clearColour; // 0x4 (tColour)
    float m_clearDepth;         // 0x8
    int m_unkC;                 // 0xC
    int m_projectionMode;       // 0x10 (0 perspective, 1 orthographic, 2 pixel orthographic)
    float m_viewLeft;           // 0x14 (view window, fractions of the display)
    float m_viewTop;            // 0x18
    float m_viewRight;          // 0x1C
    float m_viewBottom;         // 0x20
    float m_near;               // 0x24
    float m_far;                // 0x28
    float m_fov;                // 0x2C
    float m_aspect;             // 0x30
};

// One light of the lighting state (stride 0x60).
struct pddiLight {
    rmt::Vector position;      // 0x0
    float m_unkC[3];           // 0xC
    rmt::Vector direction;     // 0x18
    unsigned char m_pad24[0x10];
    bool enabled;              // 0x34
    int type;                  // 0x38 (0 directional, 1 point, 2 spot)
    unsigned int colour;       // 0x3C (tColour)
    float range;               // 0x40
    float attenuation[3];      // 0x44 (constant, linear, quadratic)
    float phi;                 // 0x50
    float theta;               // 0x54
    float falloff;             // 0x58
    unsigned char m_pad5C[0x4];
};

// Lighting state (pddiBaseContext +0x50).
struct pddiLightingState {
    unsigned char m_pad0[0xC]; // 0x0
    pddiLight lights[8];       // 0xC
};

class pddiBaseContext : public pddiRenderContext {
public:
    pddiBaseContext(pddiDisplay* display, pddiDevice* device); // 0x8019E6EC
    virtual ~pddiBaseContext();                                // 0x14 0x8019E880

    virtual void BeginFrame();                                      // 0x18 0x8019F80C
    virtual void EndFrame();                                        // 0x1C 0x8019F890
    virtual void SetClearColour(tColour colour);                    // 0x20 0x8019F8F4
    virtual void SetClearDepth(float depth);                        // 0x28 0x8019F914
    virtual void Clear(unsigned int bufferMask);                    // 0x38 0x8019F944
    virtual void SetScissor(pddiRect* rect);                        // 0x6C 0x8019FF20
    virtual gcPrimStream* BeginPrims(pddiShader* shader, int primType, unsigned int format,
                                     int count);                    // 0x74 0x8019FF70
    virtual void EndPrims(gcPrimStream* stream);                    // 0x78 0x8019FF78
    virtual void SetAmbientLight(tColour colour);                   // 0x88 0x801A0148
    virtual void SetCullMode(int mode);                             // 0xD0 0x801A0584
    virtual int GetCullMode();                                      // 0xD4 0x801A0590
    virtual void SetColourWrite(bool r, bool g, bool b, bool a);    // 0xD8 0x801A059C
    virtual void EnableZBuffer(bool enable);                        // 0xE0 0x801A05F4
    virtual bool IsZBufferEnabled();                                // 0xE4 0x801A0600
    virtual void SetZCompare(int compare);                          // 0xE8 0x801A060C
    virtual int GetZCompare();                                      // 0xEC 0x801A0618
    virtual void SetZWrite(bool enable);                            // 0xF0 0x801A0624
    virtual bool GetZWrite();                                       // 0xF4 0x801A0630
    virtual void vf100();                                           // 0x100 0x801A0654
    virtual void vf108();                                           // 0x108 0x801A0684
    virtual void vf110();                                           // 0x110 0x801A069C
    virtual void vf118();                                           // 0x118 0x801A06B4
    virtual void vf120();                                           // 0x120 0x801A06CC
    virtual void vf128();                                           // 0x128 0x801A06E4
    virtual void vf130();                                           // 0x130 0x801A06FC
    virtual void SetAlphaRef(float ref);                            // 0x138 0x801A0740
    virtual void vf140(int mode);                                   // 0x140 0x801A0758
    virtual void EnableFog(bool enable);                            // 0x148 0x801A0770
    virtual bool IsFogEnabled();                                    // 0x14C 0x801A077C
    virtual void SetFog(tColour colour, float start, float end);    // 0x150 0x801A0788
    virtual void GetFog(pddiColour* colour, float* start, float* end); // 0x154 0x801A07A8
    virtual pddiObject* GetExtension(unsigned int id);              // 0x174 0x801A0D10
    virtual bool VerifyExtension(unsigned int id);                  // 0x178 0x801A0D30
    virtual void vf17C() {}                                         // 0x17C (weak 0x80195DE8)
    virtual int vf180() { return 0; }                               // 0x180 (weak 0x80195DEC)

    // Added by pddiBaseContext (platform hooks).
    virtual void vf184(); // 0x184 0x8019FC78
    virtual void vf188(); // 0x188 0x8019EC78
    virtual void vf18C(); // 0x18C 0x8019F3FC
    virtual void vf190(); // 0x190 0x8019F024
    virtual void vf194(); // 0x194 0x8019EF50
    virtual void vf198(); // 0x198 0x8019F360
    virtual void vf19C(); // 0x19C 0x8019F3B8
    virtual void vf1A0(); // 0x1A0 0x8019F754

    pddiDisplay* m_display;            // 0xC
    pddiDevice* m_device;              // 0x10
    unsigned char m_unk14[0x8];        // 0x14
    bool m_colourWrite[4];             // 0x1C
    pddiMatrixStack* m_matrixStack[5]; // 0x20 (world, then the texture matrices)
    unsigned char m_unk34[0x14];       // 0x34
    pddiViewState* m_viewState;        // 0x48
    void* m_unk4C;                     // 0x4C
    pddiLightingState* m_lightState;   // 0x50
    unsigned char m_unk54[0xAC];       // 0x54
    bool m_unk100;                     // 0x100
    bool m_unk101;                     // 0x101
    unsigned char m_pad102[0x2];       // 0x102
};

#endif
