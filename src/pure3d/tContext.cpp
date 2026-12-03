// UNIT-NOTE: the tContext TU: .text 0x80142CA8-0x80143594, .data 0x8024DFA0-0x8024E010
// ("p3d_default", the tMatrixStack vtable), .sdata2 0x802AB840-0x802AB848. No __sinit.
// The tContext dtor was dead-stripped. tMatrixStack's out-of-line dtor (its key function) is
// defined here, so its vtable is emitted in this TU.
#include "pure3d/tContext.h"
#include "pure3d/tMatrixStack.h"

#include "pure3d/tEntityStore.h"
#include "pure3d/tLoadManager.h"
#include "pure3d/tView.h"
#include "pure3d/tCamera.h"
#include "pure3d/tShader.h"

// TODO(header): pddi (only the slots used by this file's TUs and by the camera TU)
#ifndef PDDI_RENDERCONTEXT_A_TODO
#define PDDI_RENDERCONTEXT_A_TODO
struct pddiColour {
    unsigned int c;
};
struct pddiRect {
    pddiRect(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
    int left;   // 0x0
    int top;    // 0x4
    int right;  // 0x8
    int bottom; // 0xC
};
class gcPrimStream;
class pddiShader {
public:
    virtual void AddRef(); // 0x8
};
class pddiDevice {
public:
    virtual void AddRef(); // 0x8
};
class pddiExtHardwareSkinning {
public:
    virtual void AddRef(); // 0x8
};
class pddiDisplay {
public:
    virtual void AddRef(); // 0x8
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
    virtual void SwapBuffers(bool wait); // 0x3C
};
class pddiRenderContext {
public:
    virtual void AddRef(); // 0x8
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void BeginFrame(); // 0x18
    virtual void EndFrame(); // 0x1C
    virtual void SetClearColour(pddiColour colour); // 0x20
    virtual void vf24();
    virtual void SetClearDepth(float depth); // 0x28
    virtual void vf2C();
    virtual void SetClearStencil(int stencil); // 0x30
    virtual void vf34();
    virtual void Clear(unsigned int mask); // 0x38
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void SetProjection(float nearPlane, float farPlane, float fov, float aspect); // 0x64
    virtual void vf68();
    virtual void SetScissor(const pddiRect& rect); // 0x6C
    virtual void vf70();
    virtual gcPrimStream* BeginPrims(pddiShader* shader, int type, int vertexType, int count); // 0x74
    virtual void EndPrims(gcPrimStream* stream); // 0x78
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0(int unk); // 0xE0
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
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
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140(int unk); // 0x140
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual pddiShader* vf174(int type); // 0x174
};
#endif
// end TODO(header)


// @rename 0x80153F28 __ct__16tPddiMatrixStackFP17pddiRenderContexti

#ifndef P3D_ACCESSORS_A2_TODO
#define P3D_ACCESSORS_A2_TODO
inline tContext* p3dContextA2() {
    tContext* context = tPlatform::Get()->m_context;
    return context;
}
inline pddiDisplay* p3dDisplayA2() {
    return p3dContextA2()->GetDisplay();
}
inline pddiRenderContext* p3dPddiA2() {
    return p3dContextA2()->GetRenderContext();
}
inline tPlatform* p3dPlatformA2() {
    tPlatform* platform = tPlatform::Get();
    return platform;
}
#endif

// 0x80142CA8
tContext::tContext(pddiDevice* device, pddiDisplay* display, pddiRenderContext* renderContext) {
    m_frame = 0;
    m_view = 0;
    m_unkE4 = 0;
    m_device = device;
    m_display = display;
    m_renderContext = renderContext;
    m_device->AddRef();
    m_display->AddRef();
    m_renderContext->AddRef();
    m_clearColour = 0xFF000000;
    m_clearDepth = 1.0f;
    m_clearStencil = 0;
    m_renderContext->vf140(0);
    m_renderContext->vfE0(1);
    m_world.Identity();
    m_view2.Identity();
    m_matrixStack = new tPddiMatrixStack(m_renderContext, 0);
    unsigned int mask = 0;
    m_clearMask = mask;
    m_clearColour = 0xFF000000;
    m_inventory = new tInventory;
    m_inventory->AddRef();
    m_loadManager = new tLoadManager(0x40);
    m_loadManager->AddRef();
    m_loadManager->m_defaultStore = m_inventory;
    m_skinning = (pddiExtHardwareSkinning*)m_renderContext->vf174(0x102);
    if (m_skinning) {
        m_skinning->AddRef();
    }
    m_unkF8 = m_renderContext->vf174(0x500003);
    if (m_unkF8) {
        m_unkF8->AddRef();
    }
}

// The dtor was dead-stripped; its `delete m_matrixStack` is what makes this TU emit the weak
// tMatrixStack dtor (0x80142E98) and vtable. The rest of its body is unknown.
// @stripped
tContext::~tContext() {
    delete m_matrixStack;
}

// @rename 0x80142E98 __dt__12tMatrixStackFv

// 0x80142EE4
void tContext::fn_80142EE4() {
    tShader* shader = new tShader;
    shader->SetName("p3d_default");
    m_inventory->Store(shader);
}

// 0x80142F54
void tContext::BeginFrame() {
    m_frame++;
    p3dPddiA2()->BeginFrame();
    if (m_clearMask) {
        pddiRect rect(0, 0, p3dDisplayA2()->GetWidth(),
                      p3dDisplayA2()->GetHeight());
        p3dPddiA2()->SetClearColour(*(pddiColour*)&m_clearColour);
        p3dPddiA2()->SetClearDepth(m_clearDepth);
        p3dPddiA2()->SetClearStencil(m_clearStencil);
        p3dPddiA2()->SetScissor(rect);
        p3dPddiA2()->Clear(m_clearMask);
    }
    p3dContextA2()->GetMatrixStack(0)->LoadIdentity();
}

// 0x801430DC
void tContext::EndFrame(bool swap) {
    p3dContextA2()->GetRenderContext()->EndFrame();
    p3dPlatformA2()->Yield();
    p3dContextA2()->GetLoadManager()->ProcessAsyncCallbacks();
    if (swap) {
        SwapBuffers();
    }
}

// 0x80143154
void tContext::SetView(tView* view) {
    m_view = view;
}

// 0x8014315C
tView* tContext::GetView() {
    return m_view;
}

// 0x80143164
void tContext::SwapBuffers() {
    m_display->SwapBuffers(true);
}

// The debug-draw TU after this one calls this out of line; keep CW from auto-inlining it there
// while both TUs share this file.
#pragma auto_inline off
// 0x80143198
tMatrixStack* tContext::GetMatrixStack(int which) {
    return m_matrixStack;
}
#pragma auto_inline reset

// 0x801431A0
void tContext::SetWorldMatrix(const rmt::Matrix* world, const rmt::Matrix* view) {
    m_world = *world;
    if (view) {
        m_view2 = *view;
    } else {
        m_view2 = m_world;
        m_view2.InvertOrtho();
    }
    m_matrixStack->Load(m_world);
}

// 0x80143374
rmt::Matrix* tContext::GetWorldViewMatrix() {
    m_worldView.Mult(*m_matrixStack->Top(), m_view2);
    return &m_worldView;
}

// 0x801433C4
void tContext::WorldToView(const rmt::Vector& in, rmt::Vector* out) {
    out->x = in.x;
    out->y = in.y;
    out->z = in.z;
    out->Transform(*GetWorldViewMatrix());
}

// 0x80143440
void tContext::ViewToWorld(const rmt::Vector& in, rmt::Vector* out) {
    out->x = in.x;
    out->y = in.y;
    out->z = in.z;
    rmt::Matrix m = *GetWorldViewMatrix();
    m.Invert();
    out->Transform(m);
}

// 0x80143544
void tContext::fn_80143544(const rmt::Vector& in, rmt::Vector* out) {
    tView* view = m_view;
    if (view) {
        tCamera* camera = view->m_camera;
        if (camera) {
            camera->WorldToView(in, out);
        }
    }
}

// 0x8014358C
pddiExtHardwareSkinning* tContext::GetDefaultShader() {
    return m_skinning;
}
