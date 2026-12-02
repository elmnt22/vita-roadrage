// pure3d/tPlatform.h: the GameCube tPlatform and the pure3d/pddi/Dolphin OS declarations it needs.
// Split out of the VoidPList provisional unit; these are still TODO(header) stand-ins.
#ifndef PURE3D_TPLATFORM_H
#define PURE3D_TPLATFORM_H

// TODO(header): Dolphin OS
struct OSThread {
    unsigned long long m_data[0x62]; // 0x310 bytes (8-byte aligned: the context holds the FPRs)
};
struct OSMutex {
    unsigned int m_data[6];
};
extern "C" void OSInit();
extern "C" void fn_800D68F8();
extern "C" void fn_800DB824();
extern "C" void fn_800CFAE8(OSMutex* mutex);   // OSInitMutex
extern "C" void fn_800CFB20(OSMutex* mutex);   // OSLockMutex
extern "C" void fn_800CFBFC(OSMutex* mutex);   // OSUnlockMutex
extern "C" OSThread* fn_800D1360();            // OSGetCurrentThread
extern "C" void fn_800D18D0();                 // OSYieldThread
extern "C" int fn_800D190C(OSThread* thread, void* (*func)(void*), void* param, void* stack,
                           unsigned int stackSize, int priority, unsigned short attr); // OSCreateThread
extern "C" int fn_800D1CCC(OSThread* thread);  // OSResumeThread
// end TODO(header)

// TODO(header): pure3d refcounting / pddi device / tContext
class tRefCounted {
public:
    tRefCounted();
    virtual ~tRefCounted();
    void AddRef() { m_refCount++; }
    int m_refCount; // 0x4
};
extern "C" void fn_8015A4C0(tRefCounted* obj); // tRefCounted::Release

class pddiDisplay {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int InitDisplay(int xres, int yres, int bpp); // 0x1C
};
class pddiRenderContext;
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
extern "C" int fn_801963DC(int version, int unk, pddiDevice** device); // pddiCreate

class tContext;
extern "C" void fn_80142EE4(tContext* context);                // tContext::MakeCurrent
class tContext {
public:
    tContext(pddiDevice* device, pddiDisplay* display, pddiRenderContext* renderContext); // 0x80142CA8
    unsigned char m_pad0[0xEC];
    pddiRenderContext* m_renderContext; // 0xEC
    unsigned char m_padF0[0xC];
};
// end TODO(header)

class tThread : public tRefCounted {
public:
    virtual void Run(); // 0xC
};

// size 0x18
class tContextInitData {
public:
    tContextInitData(); // 0x801400C0
    int xres;     // 0x0
    int yres;     // 0x4
    int bpp;      // 0x8
    int m_unkC;   // 0xC
    int m_unk10;  // 0x10
    bool m_unk14; // 0x14
};

// size 0x328
struct tThreadSlot {
    tThread* m_thread;        // 0x0
    OSThread m_osThread;      // 0x8
    char* m_stack;            // 0x318
    unsigned int m_stackSize; // 0x31C
    bool m_used;              // 0x320
};

// size 0xCC0
class tPlatform {
public:
    static tPlatform* Create();                      // 0x801400F4
    tPlatform();                                     // 0x80140144
    tContext* CreateContext(tContextInitData* init); // 0x8014020C
    static tPlatform* Get();                         // 0x801402F0
    void StartThread(tThread* thread);               // 0x801402F8
    void StopThread(tThread* thread);                // 0x801403CC
    void Yield();                                    // 0x80140468

    tContext* m_context;    // 0x0
    int m_unk4;             // 0x4
    tThreadSlot m_slots[4]; // 0x8
    OSMutex m_mutex;        // 0xCA8
};
#endif
