#ifndef PURE3D_TCONTEXT_H
#define PURE3D_TCONTEXT_H

// pure3d tContext: one per display; owns the inventory, the load manager and the pddi objects.
// TU .text 0x80142CA8-0x80143594 (provisional unit pure3d/tCameraLoader.cpp), .sdata2
// 0x802AB840, .data 0x8024DFA0-0x8024E010 ("p3d_default", the tMatrixStack vtable). size 0xFC.
// Older stand-ins (pure3d/tPlatform.h, pure3d/Pure2DPoly.h, game/SimpleLoad.h) declare the
// same class without a guard; don't include them together with this header.
#include "radmath/radmath.hpp"

class tInventory;
class tLoadManager;
class tMatrixStack;
class tView;
class pddiDevice;
class pddiDisplay;
class pddiRenderContext;
class pddiShader;

#ifndef PURE3D_TCONTEXT_A_TODO
#define PURE3D_TCONTEXT_A_TODO
class tContext {
public:
    tContext(pddiDevice* device, pddiDisplay* display, pddiRenderContext* renderContext); // 0x80142CA8
    ~tContext();                                     // dead-stripped

    void fn_80142EE4();                              // creates and stores the "p3d_default" shader
    void BeginFrame();                               // 0x80142F54
    void EndFrame(bool swap);                        // 0x801430DC
    void SetView(tView* view);                       // 0x80143154
    tView* GetView();                                // 0x8014315C
    void SwapBuffers();                              // 0x80143164
    tMatrixStack* GetMatrixStack(int which);         // 0x80143198
    void SetWorldMatrix(const rmt::Matrix* world, const rmt::Matrix* view); // 0x801431A0
    rmt::Matrix* GetWorldViewMatrix();               // 0x80143374
    void WorldToView(const rmt::Vector& in, rmt::Vector* out); // 0x801433C4
    void ViewToWorld(const rmt::Vector& in, rmt::Vector* out); // 0x80143440
    void fn_80143544();                              // m_view->m_unk18->vf38()
    pddiShader* GetDefaultShader();                  // 0x8014358C

    pddiRenderContext* GetRenderContext() { return m_renderContext; }
    pddiDisplay* GetDisplay() { return m_display; }
    tInventory* GetInventory() { return m_inventory; }
    tLoadManager* GetLoadManager() { return m_loadManager; }

    tInventory* m_inventory;                // 0x0
    tLoadManager* m_loadManager;            // 0x4
    int m_frame;                            // 0x8
    tMatrixStack* m_matrixStack;            // 0xC
    tView* m_view;                          // 0x10
    rmt::Matrix m_world;                    // 0x14
    rmt::Matrix m_view2;                    // 0x54
    rmt::Matrix m_worldView;                // 0x94
    unsigned int m_clearColour;             // 0xD4
    float m_clearDepth;                     // 0xD8
    int m_clearStencil;                     // 0xDC
    unsigned int m_clearMask;               // 0xE0
    int m_unkE4;                            // 0xE4
    pddiDevice* m_device;                   // 0xE8
    pddiRenderContext* m_renderContext;     // 0xEC
    pddiDisplay* m_display;                 // 0xF0
    pddiShader* m_defaultShader;            // 0xF4
    pddiShader* m_unkF8;                    // 0xF8
};
#endif

#endif
