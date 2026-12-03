// UNIT-NOTE: tPlatform (GameCube) TU: .text 0x801400C0-0x8014057C, .sbss 0x802A9910. GC/1.2.5.
#include "pure3d/tPlatform.h"
#include "pure3d/tLoadManager.h"

// TODO(header): pddi device / display (only the slots used here)
#ifndef PDDI_DEVICE_PLATFORM_TODO
#define PDDI_DEVICE_PLATFORM_TODO
class pddiDisplay {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int InitDisplay(int xres, int yres, int bpp); // 0x1C
};
class pddiDevice {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual pddiDisplay* NewDisplay(int id);                           // 0x1C
    virtual pddiRenderContext* NewRenderContext(pddiDisplay* display); // 0x20
};
#endif
extern "C" int fn_801963DC(int version, int unk, pddiDevice** device); // pddiCreate
// end TODO(header)

static tPlatform* s_platform; // 0x802A9910

static void* ThreadMain(void* arg);

// 0x801400C0
tContextInitData::tContextInitData() {
    xres = 640;
    yres = 480;
    bpp = 32;
    m_unkC = 2;
    m_unk10 = 3;
    m_unk14 = false;
}

// 0x801400F4
tPlatform* tPlatform::Create() {
    if (s_platform == 0) {
        s_platform = new tPlatform;
    }
    return s_platform;
}

// 0x80140144
tPlatform::tPlatform() : m_context(0) {
    OSInit();
    fn_800D68F8();
    fn_800DB824();
    for (int i = 0; i < 4; i++) {
        m_slots[i].m_thread = 0;
        m_slots[i].m_used = false;
        m_slots[i].m_stack = 0;
        m_slots[i].m_stackSize = 0;
    }
    fn_800CFAE8(&m_mutex);
    fn_800CFB20(&m_mutex);
    m_slots[0].m_osThread = *fn_800D1360();
    m_slots[0].m_used = true;
}

// 0x8014020C
tContext* tPlatform::CreateContext(tContextInitData* init) {
    pddiDevice* device = 0;
    int result = fn_801963DC(14, 5, &device);
    pddiDisplay* display = device->NewDisplay(0);
    int ok = display->InitDisplay(init->xres, init->yres, init->bpp);
    pddiRenderContext* renderContext = device->NewRenderContext(display);
    tContext* context = new tContext(device, display, renderContext);
    m_context = context;
    m_context->fn_80142EE4();
    return m_context;
}

// 0x801402F0
tPlatform* tPlatform::Get() {
    return s_platform;
}

// 0x801402F8
void tPlatform::StartThread(tTask* thread) {
    if (thread != 0) {
        thread->AddRef();
        for (int i = 0; i < 4; i++) {
            if (!m_slots[i].m_used != true) {
                m_slots[i].m_thread = thread;
                m_slots[i].m_used = true;
                m_slots[i].m_stackSize = 0x10000;
                m_slots[i].m_stack = new char[m_slots[i].m_stackSize];
                int ok = fn_800D190C(&m_slots[i].m_osThread, ThreadMain, thread,
                                     m_slots[i].m_stack + m_slots[i].m_stackSize,
                                     m_slots[i].m_stackSize, 16, 1);
                fn_800D1CCC(&m_slots[i].m_osThread);
                return;
            }
        }
    }
}

// 0x801403CC
void tPlatform::StopThread(tTask* thread) {
    if (thread != 0) {
        for (int i = 0; i < 4; i++) {
            if (m_slots[i].m_thread == thread) {
                thread->Release();
                m_slots[i].m_thread = 0;
                m_slots[i].m_used = false;
                delete[] m_slots[i].m_stack;
                m_slots[i].m_stack = 0;
                m_slots[i].m_stackSize = 0;
                return;
            }
        }
    }
}

// 0x80140468
void tPlatform::Yield() {
    fn_800CFBFC(&m_mutex);
    fn_800D18D0();
    fn_800CFB20(&m_mutex);
}

// 0x801404A4
static void* ThreadMain(void* arg) {
    tTask* thread = (tTask*)arg;
    if (thread != 0) {
        fn_800CFB20(&s_platform->m_mutex);
        thread->Run();
        fn_800CFBFC(&s_platform->m_mutex);
        s_platform->StopThread(thread);
    }
    return 0;
}
