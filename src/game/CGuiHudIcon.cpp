// The CGuiHudIcon TU: .text 0x8001D4A0-0x8001D834 (.data from 0x80206258: "CGuiHudIcon",
// "IRenderable", the IRenderable type_info table and the CGuiHudIcon vtable; .sdata2
// 0x802A9CD0-0x802A9CF8). 0x8001D7F8 is the TU's __sinit (the usual header statics).
#include "game/CGuiHudIcon.h"

// TODO(header): pure3d context / matrix stack / pddi render context (only what is used here)
class pddiRenderContext {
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
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int mode);                                       // 0x54
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void SetProjection(float n, float f, float fov, float aspect); // 0x64
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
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
    virtual void vfE0();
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
    virtual void vf140();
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
    virtual void PushState(int state); // 0x16C
    virtual void PopState(int state);  // 0x170
};

namespace rmt {
class Vector {
public:
    Vector() {}
    Vector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float x, y, z;
};
}

class tMatrixStack {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void LoadIdentity();                   // 0x10
    virtual void Push();                           // 0x14
    virtual void Pop();                            // 0x18
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void Translate(const rmt::Vector& v);  // 0x34
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void Scale(float s);                   // 0x44
};

struct tContextData {
    unsigned char m_pad0[0xEC];
    pddiRenderContext* m_renderContext; // 0xEC
};

struct tContext {
    tContextData* m_data; // 0x0
};

extern "C" tContext* fn_801402F0();                          // p3d context accessor
extern "C" tMatrixStack* fn_80143198(tContextData* ctx, int i);  // matrix stack accessor
// end TODO(header)

// TODO(header): unknown 8-byte type whose constructor sets its first word to -1
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id;     // 0x0
    int m_unk4;   // 0x4
};
// end TODO(header)

// Header-level statics seen in many game TUs (each TU has its own copy).
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2(0.0f, 0.0f, 0.0f);

// 0x8001D4A0
CGuiHudIcon::CGuiHudIcon(tDrawable* drawable, tFrameController* controller)
    : m_drawable(drawable), m_controller(controller), m_animate(true), m_visible(true), m_time(0.0f),
      m_x(0.0f), m_y(0.0f), m_z(0.0f), m_scale(0.0f), m_speed(0.0f) {
    m_drawable->m_refCount++;
    m_controller->m_refCount++;
}

// 0x8001D50C
CGuiHudIcon::~CGuiHudIcon() {
    fn_8015A4C0(m_drawable);
    fn_8015A4C0(m_controller);
}

// 0x8001D588
void CGuiHudIcon::Update(unsigned int elapsedMs) {
    if (m_animate == true) {
        m_time += (float)(elapsedMs * m_speed);
        m_controller->SetFrame(0.0f);
        m_controller->Advance(m_time, true);
    }
}

// 0x8001D61C
// NONMATCHING: the original frame is 0xB0 (pos at sp+0x9C, 0x94 bytes of other, unused locals
// below it); the code is otherwise identical.
void CGuiHudIcon::Display() {
    if (m_visible) {
        fn_801402F0()->m_data->m_renderContext->PushState(1);
        fn_801402F0()->m_data->m_renderContext->PushState(2);
        fn_801402F0()->m_data->m_renderContext->vf54(1);
        fn_801402F0()->m_data->m_renderContext->SetProjection(0.1f, 10.0f, 1.5707f, 1.333f);
        fn_80143198(fn_801402F0()->m_data, 0)->Push();
        fn_80143198(fn_801402F0()->m_data, 0)->LoadIdentity();
        rmt::Vector pos(m_x, m_y, m_z + 0.1f);
        fn_80143198(fn_801402F0()->m_data, 0)->Translate(pos);
        fn_80143198(fn_801402F0()->m_data, 0)->Scale(m_scale);
        m_drawable->Display();
        fn_80143198(fn_801402F0()->m_data, 0)->Pop();
        fn_801402F0()->m_data->m_renderContext->PopState(1);
        fn_801402F0()->m_data->m_renderContext->PopState(2);
    }
}

// @rename 0x8001D7F8 __sinit_CGuiHudIcon_cpp
