// UNIT-NOTE: the tContext TU: .text 0x80142CA8-0x80143594, .data 0x8024DFA0-0x8024E010
// ("p3d_default", the tMatrixStack vtable), .sdata2 0x802AB840-0x802AB848. No __sinit.
// The tContext dtor was dead-stripped. tMatrixStack's out-of-line dtor (its key function) is
// defined here, so its vtable is emitted in this TU.
#include "pure3d/tContext.h"
#include "pure3d/tMatrixStack.h"

// TODO(header): tPlatform (pure3d/tPlatform.h carries unguarded tRefCounted/tContext stand-ins)
#ifndef PURE3D_TPLATFORM_A_TODO
#define PURE3D_TPLATFORM_A_TODO
#define PURE3D_TPLATFORM_GET_TODO
class tPlatform {
public:
    static tPlatform* Get(); // 0x801402F0
    void Yield();            // 0x80140468
    tContext* GetContext() { return m_context; }

    tContext* m_context; // 0x0
};
#endif
// end TODO(header)

#include "pure3d/tEntityStore.h"
// TODO(header): tLoadManager. pure3d/tLoadManager.h has the real declaration, but its
// tFileHandler clashes with the unguarded stand-in in pure3d/tBMPHandler.h, which the camera
// TU included by this file needs. Once the TUs are split, include pure3d/tLoadManager.h instead.
#ifndef PURE3D_TLOADMANAGER_H
class tLoadManager : public tRefCounted {
public:
    tLoadManager(int maxHandlers);  // 0x80152174
    virtual ~tLoadManager();
    void ProcessAsyncCallbacks();   // 0x80152938

    tEntityStore* m_defaultStore; // 0x8
    unsigned char m_padC[0x14];
};
#endif
// end TODO(header)

// TODO(header): tColour (game/SkidMark.h has a stand-in under the same guard without the ctors)
#ifndef P3D_TCOLOUR_TODO
#define P3D_TCOLOUR_TODO
class tColour {
public:
    tColour() {}
    tColour(int r, int g, int b, int a = 255) { c = b | (g << 8) | (r << 16) | (a << 24); }
    int Alpha() const { return c >> 24; }
    int Red() const { return (c >> 16) & 0xFF; }
    int Green() const { return (c >> 8) & 0xFF; }
    int Blue() const { return c & 0xFF; }
    unsigned int c;
};
#endif
// end TODO(header)

// TODO(header): pddi (only the slots used by this file's TUs and by the camera TU)
#ifndef PDDI_RENDERCONTEXT_A_TODO
#define PDDI_RENDERCONTEXT_A_TODO
typedef tColour pddiColour;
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

// TODO(header): tShader (pure3d/tShader.cpp, ctor 0x8015A510), size 0x18
#ifndef PURE3D_TSHADER_A2_TODO
#define PURE3D_TSHADER_A2_TODO
class tShader : public tEntity {
public:
    tShader();
    pddiShader* GetShader() { return m_pddiShader; }

    pddiShader* m_pddiShader; // 0x10
    int m_unk14;              // 0x14
};
#endif
// end TODO(header)

// TODO(header): tPddiMatrixStack (pure3d/tPddiMatrixStack.cpp, ctor 0x80153F28), size 0xC
class tPddiMatrixStack : public tMatrixStack {
public:
    tPddiMatrixStack(pddiRenderContext* context, int unk);
    virtual ~tPddiMatrixStack();
    virtual void Load(const rmt::Matrix& m);
    virtual void LoadIdentity();
    virtual void Push();
    virtual void Pop();
    virtual void Multiply(const rmt::Matrix& m);
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual rmt::Matrix* Top();
    virtual void vf4C();
    virtual void vf50();

    pddiRenderContext* m_context; // 0x4
    int m_unk8;                   // 0x8
};
// @rename 0x80153F28 __ct__16tPddiMatrixStackFP17pddiRenderContexti
// end TODO(header)

// TODO(header): tView (only the object at 0x18 is used)
class tViewUnk18 {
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
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38(); // 0x38
};
class tView {
public:
    unsigned char m_pad0[0x18];
    tViewUnk18* m_unk18; // 0x18
};
// end TODO(header)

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

// TODO(header): tInventory (pure3d/tEntityStore.h, owner D): the real size is 0x458 (this ctor
// news 0x458 bytes); the header's layout ends at 0x58. Until it gets the 0x400 tail, the ctor
// below differs only in that size.

// 0x80142CA8
// NONMATCHING: `li r3,0x58` instead of 0x458 until pure3d/tEntityStore.h has tInventory's real size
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
    m_inventory = new tInventory; // needs sizeof(tInventory) == 0x458, see TODO(header) above
    m_inventory->AddRef();
    m_loadManager = new tLoadManager(0x40);
    m_loadManager->AddRef();
    m_loadManager->m_defaultStore = m_inventory;
    m_defaultShader = m_renderContext->vf174(0x102);
    if (m_defaultShader) {
        m_defaultShader->AddRef();
    }
    m_unkF8 = m_renderContext->vf174(0x500003);
    if (m_unkF8) {
        m_unkF8->AddRef();
    }
}

// 0x80142E98
tMatrixStack::~tMatrixStack() {}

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
void tContext::fn_80143544() {
    tView* view = m_view;
    if (view) {
        tViewUnk18* unk = view->m_unk18;
        if (unk) {
            unk->vf38();
        }
    }
}

// 0x8014358C
pddiShader* tContext::GetDefaultShader() {
    return m_defaultShader;
}
