// UNIT-NOTE: the cRenderEngine TU is .text 0x80059F20-0x8005BAA0, .data 0x8020D290-0x8020D458.
// Provisional units: cRenderEngine.cpp (its first 0x4B8 bytes, 0x80059A68-0x80059F20, are the
// std::map<> template tail of the second cGridLoader TU: tree destroy/find/clear/insert_unique/
// ctor/insert, called from cGridLoader only), pure3d/tImageHandler.cpp (0x8005AEA8, the weak
// tImageHandler dtor this TU emits after InstallLoaders), cRenderEngine_2.cpp (rest, __sinit at
// 0x8005B9D4), pure3d/tFileHandler.cpp (0x8005BA28, weak tFileHandler dtor) and
// cRenderEngine_3.cpp (0x8005BA8C/0x8005BA94, the weak inline OnInput/GetName).
#include "game/cRenderEngine.h"
#include "game/GameLoopInfo.h"
#include "game/SimpsonGeometryLoader.h"

// TODO(header): MSL C library
extern "C" char* strcpy(char* dst, const char* src);
// end TODO(header)

// TODO(header): rmt::Vector (radmath)
#ifndef RMT_VECTOR_TODO
#define RMT_VECTOR_TODO
namespace rmt {
class Vector {
public:
    Vector() {}
    Vector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float x, y, z;
};
}
#endif
// end TODO(header)

// TODO(header): pure3d context, load manager, pddi render context (only the slots used here)
class pddiColour {
public:
    pddiColour(int r, int g, int b, int a = 255) { m_c = b | (g << 8) | (r << 16) | (a << 24); }
    unsigned int m_c;
};
class pddiRenderContext {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void SetClearColour(pddiColour colour); // +0x20
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void Clear(unsigned int bufferMask); // +0x38
    virtual void vf3C(int unk); // +0x3C
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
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
    virtual void vfD0(int unk); // +0xD0
    virtual int vfD4(); // +0xD4
    virtual void vfD8(int a, int b, int c, int d); // +0xD8
    virtual void vfDC();
    virtual void vfE0(int unk); // +0xE0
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
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C(); // +0x17C
};
struct tLoadManager;
struct tP3DFileHandler;
class tFileHandler;
class tChunkHandler;
extern "C" void fn_801529BC(tLoadManager* manager, tFileHandler* handler);    // AddHandler
extern "C" tP3DFileHandler* fn_80152B44(tLoadManager* manager);              // P3D handler
extern "C" void fn_80151FF8(tP3DFileHandler* handler, tChunkHandler* loader); // AddHandler
struct tLoadManager {
    void AddHandler(tFileHandler* handler) { fn_801529BC(this, handler); }
    tP3DFileHandler* GetP3DHandler() {
        tP3DFileHandler* h = fn_80152B44(this);
        return h;
    }
};
struct tP3DFileHandler {
    void AddHandler(tChunkHandler* loader) { fn_80151FF8(this, loader); }
};
struct tContext {
    void* m_inventory;               // 0x0
    tLoadManager* m_loadManager;     // 0x4
    unsigned char m_pad8[0xE4];
    pddiRenderContext* m_pddi;       // 0xEC
    pddiRenderContext* m_unkF0;      // 0xF0
};
extern "C" tContext** fn_801402F0(); // p3d::context
inline tContext* p3dContext() {
    tContext* context = *fn_801402F0();
    return context;
}
inline tLoadManager* LoadManager() {
    tLoadManager* manager = p3dContext()->m_loadManager;
    return manager;
}
inline tP3DFileHandler* P3DHandler() { return p3dContext()->m_loadManager->GetP3DHandler(); }
// end TODO(header)

// TODO(header): pure3d file handlers (dtors / ctors in pure3d)
class tFileHandler : public tRefCounted {
public:
    tFileHandler() {}
    virtual ~tFileHandler() {}
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
};
class tImageHandler : public tFileHandler {
public:
    tImageHandler(); // 0x8014F7B8
    virtual ~tImageHandler() {}
    virtual void vf0C();
    virtual void vf10();
    unsigned char m_pad8[0x10];
};
class tTargaHandler : public tImageHandler {
public:
    tTargaHandler() {}
    virtual ~tTargaHandler();
};
class tPNGHandler : public tImageHandler {
public:
    tPNGHandler() {}
    virtual ~tPNGHandler();
};
class tBMPHandler : public tImageHandler {
public:
    tBMPHandler() {}
    virtual ~tBMPHandler();
};
class tTypeFaceHandler : public tFileHandler {
public:
    tTypeFaceHandler() {}
    virtual ~tTypeFaceHandler();
    virtual void vf0C();
    virtual void vf10();
};
extern "C" void fn_80151BF0(void* obj, int unk); // tP3DFileHandler ctor
extern "C" void fn_80150B50(void* obj);          // image handler ctor
// end TODO(header)

// TODO(header): pure3d chunk loaders created here (ctors elsewhere)
class tIntersectMeshLoader : public tChunkHandler {
public:
    tIntersectMeshLoader() {}
    virtual ~tIntersectMeshLoader();
};
class tFrameControllerLoader : public tChunkHandler {
public:
    class Handler : public tRefCounted {
    public:
        Handler() {}
        virtual ~Handler();
    };
};
namespace Scenegraph {
class TransformFrameControllerLoader : public tFrameControllerLoader::Handler {
public:
    TransformFrameControllerLoader() {}
    virtual ~TransformFrameControllerLoader();
};
}
extern "C" void fn_80165DCC(void* obj); // tFrameControllerLoader ctor
extern "C" void fn_80165F20(tFrameControllerLoader* loader, tFrameControllerLoader::Handler* handler);
// constructors of the loaders created with an explicit operator new
extern "C" void fn_80140BC8(void* obj);
extern "C" void fn_801423D0(void* obj);
extern "C" void fn_8014A550(void* obj);
extern "C" void fn_8014C97C(void* obj);
extern "C" void fn_8014F920(void* obj);
extern "C" void fn_80151024(void* obj);
extern "C" void fn_80151554(void* obj);
extern "C" void fn_80151850(void* obj);
extern "C" void fn_801533CC(void* obj);
extern "C" void fn_8015A6E0(void* obj);
extern "C" void fn_8015B170(void* obj);
extern "C" void fn_8015D668(void* obj);
extern "C" void fn_8015EEB4(void* obj);
extern "C" void fn_8015F6B4(void* obj);
extern "C" void fn_801613BC(void* obj);
extern "C" void fn_80167488(void* obj);
extern "C" void fn_8016A74C(void* obj);
extern "C" void fn_8016B984(void* obj);
extern "C" void fn_8016FEEC(void* obj);
extern "C" void fn_80170FDC(void* obj);
extern "C" void fn_801728B8(void* obj);
extern "C" void fn_80178CD4(void* obj);
extern "C" void fn_8017970C(void* obj);
extern "C" void fn_8017BCD0(void* obj);

// end TODO(header)

// TODO(header): pure3d / game chunk loaders installed by InstallLoaders whose class names are
// not known yet (named after their constructors; sizes from the operator new calls)
struct L_80170724 : tChunkHandler { L_80170724(); unsigned char pad[0x18 - 0x10]; };
struct L_80182164 : tChunkHandler { L_80182164(); unsigned char pad[0x18 - 0x10]; };
struct L_8018244C : tChunkHandler { L_8018244C(); unsigned char pad[0x18 - 0x10]; };
struct L_8018272C : tChunkHandler { L_8018272C(); unsigned char pad[0x18 - 0x10]; };
struct L_80182A38 : tChunkHandler { L_80182A38(); unsigned char pad[0x18 - 0x10]; };
struct L_80182C9C : tChunkHandler { L_80182C9C(); unsigned char pad[0x18 - 0x10]; };
struct L_801806A8 : tChunkHandler { L_801806A8(); unsigned char pad[0x18 - 0x10]; };
struct L_80183118 : tChunkHandler { L_80183118(); unsigned char pad[0x18 - 0x10]; };
struct L_8017D33C : tChunkHandler { L_8017D33C(); unsigned char pad[0x18 - 0x10]; };
struct L_8017DB48 : tChunkHandler { L_8017DB48(); unsigned char pad[0x18 - 0x10]; };
struct L_8017D73C : tChunkHandler { L_8017D73C(); unsigned char pad[0x18 - 0x10]; };
struct L_8017DEBC : tChunkHandler { L_8017DEBC(); unsigned char pad[0x18 - 0x10]; };
struct L_80192324 : tChunkHandler { L_80192324(); unsigned char pad[0x20 - 0x10]; };
struct L_801922A0 : tChunkHandler { L_801922A0(); unsigned char pad[0x20 - 0x10]; };
struct L_801901F8 : tChunkHandler { L_801901F8(); unsigned char pad[0x18 - 0x10]; };
struct L_8016DFE4 : tChunkHandler { L_8016DFE4(); unsigned char pad[0x18 - 0x10]; };
struct L_8016F548 : tChunkHandler { L_8016F548(); unsigned char pad[0x18 - 0x10]; };
struct L_8016E1D4 : tChunkHandler { L_8016E1D4(); unsigned char pad[0x18 - 0x10]; };
struct L_80179E44 : tChunkHandler { L_80179E44(); unsigned char pad[0x18 - 0x10]; };
struct L_80179AD0 : tChunkHandler { L_80179AD0(); unsigned char pad[0x18 - 0x10]; };
struct L_800571A4 : tChunkHandler { L_800571A4(); unsigned char pad[0x20 - 0x10]; };
struct L_800A86E0 : tChunkHandler { L_800A86E0(); unsigned char pad[0x10 - 0x10]; };
struct L_800A533C : tChunkHandler { L_800A533C(); unsigned char pad[0x10 - 0x10]; };
struct L_800AA0A4 : tChunkHandler { L_800AA0A4(); unsigned char pad[0x10 - 0x10]; };
struct L_8007F2EC : tChunkHandler { L_8007F2EC(); unsigned char pad[0x10 - 0x10]; };
struct L_8007FCE4 : tChunkHandler { L_8007FCE4(); unsigned char pad[0x10 - 0x10]; };

struct L_800C0370 : tChunkHandler { L_800C0370(); unsigned char pad[0x10 - 0x10]; };
struct L_800A4B0C : tChunkHandler { L_800A4B0C(); unsigned char pad[0x10 - 0x10]; };
struct L_800A635C : tChunkHandler { L_800A635C(); unsigned char pad[0x10 - 0x10]; };
struct L_800C5960 : tChunkHandler { L_800C5960(); unsigned char pad[0x10 - 0x10]; };
// end TODO(header)

// TODO(header): view display (cViewDisplay, ctor 0x8005E280, size 0xA8) and its helpers
struct pddiCamera {
    virtual void vf08();
    virtual void SetFOV(float fov, float aspect);   // +0xC
    virtual void GetFOV(float* fov, float* aspect); // +0x10
};
class cViewDisplay : public FlowClient {
public:
    cViewDisplay(); // 0x8005E280
    void* m_viewport;      // 0x4
    pddiCamera* m_camera;  // 0x8
    void* GetViewport() {
        void* viewport = m_viewport;
        return viewport;
    }
    pddiCamera* GetCamera() {
        pddiCamera* camera = m_camera;
        return camera;
    }
    unsigned char m_padC[0x98];
    bool m_unkA4;          // 0xA4
};
extern "C" void fn_8005E830(cViewDisplay* view, int unk);
extern "C" void fn_8005E83C(cViewDisplay* view);
extern "C" void fn_8005E7CC(cViewDisplay* view, void* camera);
extern "C" int fn_8005EA30(cViewDisplay* view, void* renderable, int pass, int priority);
extern "C" void fn_8005EAAC(cViewDisplay* view, int handle);
extern "C" void fn_80164624(void* viewport, float left, float top, float right, float bottom);
// end TODO(header)

// TODO(header): pure3d platform / context creation
struct tContextInitData {
    int m_xsize;        // 0x0
    int m_ysize;        // 0x4
    int m_bpp;          // 0x8
    int m_unkC;         // 0xC
    int m_displayMode;  // 0x10
};
struct tPlatform {
    void* m_activeContext; // 0x0
};
extern "C" tPlatform* fn_801400F4();                                       // tPlatform::Create
extern "C" void fn_801400C0(tContextInitData* data);                       // tContextInitData ctor
extern "C" void* fn_8014020C(tPlatform* platform, tContextInitData* data); // CreateContext
extern "C" void fn_80142F54(void* context);                                // BeginFrame
extern "C" void fn_801430DC(void* context, int unk);                       // EndFrame
inline tPlatform* CreatePlatform() {
    tPlatform* platform = fn_801400F4();
    return platform;
}
inline void* CreateContext(tPlatform* platform, tContextInitData* data) {
    return fn_8014020C(platform, data);
}
inline pddiRenderContext* GetPddi() {
    pddiRenderContext* pddi = p3dContext()->m_pddi;
    return pddi;
}
// end TODO(header)

// TODO(header): game globals used by the render engine
extern "C" GameLoop lbl_80269D14;
struct cRenderGlobalsA {
    unsigned char m_pad0[0x20];
    unsigned char m_unk20[4];  // 0x20
    unsigned char m_unk24[8];  // 0x24
    unsigned char m_unk2C[4];  // 0x2C
};
extern "C" cRenderGlobalsA lbl_8026A1E4;
inline cRenderGlobalsA* GetRenderGlobalsA() {
    cRenderGlobalsA* globals = &lbl_8026A1E4;
    return globals;
}
extern "C" unsigned char lbl_8026A6E8[];
extern "C" unsigned char lbl_8026ABB0[];
extern "C" unsigned char lbl_8026A92C[];
extern "C" void* fn_800A302C(void* unk);
struct cPlayerCamera {
    void* GetCamera() {
        void* camera = fn_800A302C(m_unk10);
        return camera;
    }
    unsigned char m_pad0[0x10];
    void* m_unk10;            // 0x10
    unsigned char m_pad14[0x1C];
};
extern "C" cPlayerCamera lbl_8026AA48[];
extern "C" void fn_8005C958(void* unk);
extern "C" void fn_8005CE3C(void* unk);
extern "C" void fn_800BCD88();
extern "C" float lbl_802A1D48; // fog near
extern "C" float lbl_802A1D4C; // fog far
extern "C" int lbl_802A8FFC;   // fog red
extern "C" int lbl_802A9000;   // fog green
extern "C" int lbl_802A9004;   // fog blue
inline CGameSettings* GetGameSettings() {
    CGameSettings* settings = &lbl_80269DA4;
    return settings;
}
inline int GetNumPlayers() {
    int numPlayers = GetGameSettings()->fn_8001825C();
    return numPlayers;
}
inline pddiRenderContext* GetUnkF0() {
    pddiRenderContext* r = p3dContext()->m_unkF0;
    return r;
}
inline GameLoop* GetGameLoop() {
    GameLoop* loop = &lbl_80269D14;
    return loop;
}
// Copies a fog setting into the global fog parameters.
inline void ApplyFog(const cFogSetting* fog, int index) {
    lbl_802A1D48 = fog[index].m_near;
    lbl_802A1D4C = fog[index].m_far;
    lbl_802A8FFC = fog[index].m_red;
    lbl_802A9000 = fog[index].m_green;
    lbl_802A9004 = fog[index].m_blue;
}
inline void ApplyFog(const cFogSetting* fog) {
    lbl_802A1D48 = fog->m_near;
    lbl_802A1D4C = fog->m_far;
    lbl_802A8FFC = fog->m_red;
    lbl_802A9000 = fog->m_green;
    lbl_802A9004 = fog->m_blue;
}
// end TODO(header)

// @rename 0x8015A45C __ct__11tRefCountedFv
// @rename 0x80146E40 __ct__7tEntityFv
// @rename 0x8014F7B8 __ct__13tImageHandlerFv

// @data 0x8020D290 s_fog
static cFogSetting s_fog[6] = {
    {300.0f, 600.0f, 0, 0, 0},
    {33.0f, 672.0f, 181, 184, 181},
    {550.0f, 750.0f, 147, 183, 221},
    {55.0f, 600.0f, 164, 204, 220},
    {300.0f, 560.0f, 82, 181, 241},
    {0.0f, 144.0f, 0, 0, 0},
};

// Header-level statics seen in many game TUs (each TU has its own copy).
// TODO(header): unknown 8-byte type whose constructor sets its first word to -1
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id;     // 0x0
    int m_unk4;   // 0x4
};
// end TODO(header)
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector3(4.3f, 1.4f, -9.08f);


// 0x80059F20
void cRenderEngine::SetFog(bool enable, int index) {
    if (index < 6) {
        m_fogEnabled = enable;
        m_fogIndex = index;
    }
}

// 0x80059F34
cRenderEngine::cRenderEngine() {
    m_fogEnabled = false;
    GetInitData()->SetDefaults();
    m_init.SetHeight(528);
    strcpy(m_init.m_pddiLib, "pddidx8d.dll");
    strcpy(m_init.m_appName, "Simpsons");
    m_frame = 0;
    m_views[0] = 0;
    m_viewIds[0] = -1;
    m_views[1] = 0;
    m_viewIds[1] = -1;
    m_views[2] = 0;
    m_viewIds[2] = -1;
    m_views[3] = 0;
    m_viewIds[3] = -1;
    m_view8 = 0;
    m_view8Id = -1;
    m_playerViews[0] = 0;
    m_playerViewIds[0] = -1;
    m_playerOverlays[0] = 0;
    m_playerOverlayIds[0] = -1;
    m_playerViews[1] = 0;
    m_playerViewIds[1] = -1;
    m_playerOverlays[1] = 0;
    m_playerOverlayIds[1] = -1;
}

// 0x8005A024
cRenderEngine::~cRenderEngine() {
}

// 0x8005A09C
void cRenderEngine::Init() {
    InitPure3D();
    InstallLoaders();
    CreateView1();
    fn_8005E830(m_views[1], 0);
    cRenderGlobalsA* g = GetRenderGlobalsA();
    m_unkE8 = fn_8005EA30(m_views[1], g->m_unk2C, 3, -0x4801);
    CreateView0();
    fn_8005E830(m_views[0], 0);
    m_unkEC = fn_8005EA30(m_views[0], g->m_unk20, 1, 0xC);
    CreateView2();
    fn_8005E830(m_views[2], 0);
    m_unkF0 = fn_8005EA30(m_views[2], g->m_unk24, 2, 0xC);
    m_unkFC = fn_8005EA30(m_views[1], lbl_8026ABB0, 0, -0x4003);
    CreateView2();
    CreateView3();
    m_views[3]->m_unkA4 = 0;
}

// 0x8005A19C
void cRenderEngine::InitPure3D() {
    tContextInitData init;
    m_platform = CreatePlatform();
    fn_801400C0(&init);
    init.m_displayMode = 3;
    init.m_xsize = 640;
    init.m_ysize = 528;
    init.m_bpp = 32;
    m_context = CreateContext((tPlatform*)m_platform, &init);
    ((tPlatform*)m_platform)->m_activeContext = m_context;
    GetPddi()->vfE0(1);
}

// 0x8005A230
void cRenderEngine::InstallLoaders() {
    tFileHandler* fileHandler;
    fileHandler = (tFileHandler*)operator new(0x58);
    if (fileHandler) {
        fn_80151BF0(fileHandler, 0x40);
    }
    LoadManager()->AddHandler(fileHandler);
    fileHandler = new tTargaHandler;
    LoadManager()->AddHandler(fileHandler);
    fileHandler = new tPNGHandler;
    LoadManager()->AddHandler(fileHandler);
    fileHandler = (tFileHandler*)operator new(0x18);
    if (fileHandler) {
        fn_80150B50(fileHandler);
    }
    LoadManager()->AddHandler(fileHandler);
    fileHandler = new tBMPHandler;
    LoadManager()->AddHandler(fileHandler);
    fileHandler = new tTypeFaceHandler;
    LoadManager()->AddHandler(fileHandler);

    tChunkHandler* loader;
    loader = new SimpsonGeometryLoader;
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x20);
    if (loader) {
        fn_8015EEB4(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x20);
    if (loader) {
        fn_8015F6B4(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_8015B170(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_8015A6E0(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_801423D0(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_8014A550(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_80151554(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_801533CC(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_80151024(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_80151850(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x20);
    if (loader) {
        fn_8014C97C(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x28);
    if (loader) {
        fn_801613BC(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x20);
    if (loader) {
        fn_8014F920(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x28);
    if (loader) {
        fn_8015D668(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_80140BC8(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_80178CD4(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x20);
    if (loader) {
        fn_80170FDC(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_8016A74C(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_8016B984(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_801728B8(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_80167488(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_8016FEEC(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_8017BCD0(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x18);
    if (loader) {
        fn_8017970C(loader);
    }
    P3DHandler()->AddHandler(loader);
    loader = (tChunkHandler*)operator new(0x20);
    if (loader) {
        fn_80165DCC(loader);
    }
    fn_80165F20((tFrameControllerLoader*)loader, new Scenegraph::TransformFrameControllerLoader);
    P3DHandler()->AddHandler(loader);
    P3DHandler()->AddHandler(new L_80170724);
    P3DHandler()->AddHandler(new L_80182164);
    P3DHandler()->AddHandler(new L_8018244C);
    P3DHandler()->AddHandler(new L_8018272C);
    P3DHandler()->AddHandler(new L_80182A38);
    P3DHandler()->AddHandler(new L_80182C9C);
    P3DHandler()->AddHandler(new L_801806A8);
    P3DHandler()->AddHandler(new L_80183118);
    P3DHandler()->AddHandler(new L_8017D33C);
    P3DHandler()->AddHandler(new L_8017DB48);
    P3DHandler()->AddHandler(new L_8017D73C);
    P3DHandler()->AddHandler(new L_8017DEBC);
    P3DHandler()->AddHandler(new L_80192324);
    P3DHandler()->AddHandler(new L_801922A0);
    P3DHandler()->AddHandler(new L_801901F8);
    P3DHandler()->AddHandler(new L_8016DFE4);
    P3DHandler()->AddHandler(new L_8016F548);
    P3DHandler()->AddHandler(new L_8016E1D4);
    P3DHandler()->AddHandler(new L_80179E44);
    P3DHandler()->AddHandler(new L_80179AD0);
    P3DHandler()->AddHandler(new L_800571A4);
    P3DHandler()->AddHandler(new L_800A86E0);
    P3DHandler()->AddHandler(new L_800A533C);
    P3DHandler()->AddHandler(new L_800AA0A4);
    P3DHandler()->AddHandler(new L_8007F2EC);
    P3DHandler()->AddHandler(new L_8007FCE4);
    P3DHandler()->AddHandler(new tIntersectMeshLoader);
    P3DHandler()->AddHandler(new L_800C0370);
    P3DHandler()->AddHandler(new L_800A4B0C);
    P3DHandler()->AddHandler(new L_800A635C);
    P3DHandler()->AddHandler(new L_800C5960);
}

// 0x8005AF1C
void cRenderEngine::OnUpdate(FlowServer* server, int id, unsigned int x, unsigned int y,
                             unsigned int mask, int userData) {
    Render();
}

// 0x8005AF3C
void cRenderEngine::OnUpdate2(FlowServer* server, int id, unsigned int x, unsigned int y,
                              unsigned int a, unsigned int b, int userData) {
    if (((a & 0x13F0) && (b & 0x20)) || ((a & 0x20) && (b & 0x13F0))) {
        OnUpdate(server, id, x, y, a, userData);
    }
}

// 0x8005AF8C
void cRenderEngine::OnEnter(FlowServer* server, int id, unsigned int oldState,
                            unsigned int newState, int userData) {
    cFogSetting* fog = s_fog;
    if (!(oldState & 0x13F0) && (newState & 0x13F0)) {
        if (m_fogIndex < 6) {
            ApplyFog(fog, m_fogIndex);
        }
        fn_8005E830(m_views[0], 0);
        int numPlayers = GetGameSettings()->fn_8001825C();
        for (int i = 0; i < numPlayers; i++) {
            CreatePlayerView(i);
            cViewDisplay* view;
            cPlayerCamera* player = &lbl_8026AA48[i];
            void* camera = player->GetCamera();
            view = m_playerViews[i];
            fn_8005E7CC(view, camera);
            m_playerHandles[i] = fn_8005EA30(m_playerViews[i], lbl_8026A6E8, 0xD, 0x13F0);
            fn_8005E830(m_playerViews[i], 0);
            fn_8005E83C(m_playerViews[i]);
            CreatePlayerOverlay(i);
            fn_8005E830(m_playerOverlays[i], 0);
        }
        fn_8005C958(lbl_8026A92C);
        if (numPlayers == 2) {
            if (lbl_80269DA4.m_unkD0 != 0 || lbl_80269DA4.fn_80017A8C(0x80)) {
                fn_80164624(m_playerViews[0]->GetViewport(), 0.0f, 0.0f, 0.5f, 1.0f);
                fn_80164624(m_playerViews[1]->GetViewport(), 0.5f, 0.0f, 1.0f, 1.0f);
                m_playerViews[0]->GetCamera()->SetFOV(0.83775806f, 1.0666667f);
                m_playerViews[1]->GetCamera()->SetFOV(0.83775806f, 1.0666667f);
            } else {
                float aspect;
                float fov;
                fn_80164624(m_playerViews[0]->GetViewport(), 0.0f, 0.0f, 1.0f, 0.5f);
                fn_80164624(m_playerViews[1]->GetViewport(), 0.0f, 0.5f, 1.0f, 1.0f);
                m_playerViews[0]->GetCamera()->GetFOV(&fov, &aspect);
                m_playerViews[0]->GetCamera()->SetFOV(fov, 2.6666667f);
                m_playerViews[1]->GetCamera()->GetFOV(&fov, &aspect);
                m_playerViews[1]->GetCamera()->SetFOV(fov, 2.6666667f);
            }
        }
        fn_800A302C(lbl_8026AA48[0].m_unk10);
    }
    if ((oldState & 0x13F0) && !(newState & 0x13F0)) {
        fn_8005E830(m_views[0], 0);
    }
}

// 0x8005B258
void cRenderEngine::OnLeave(FlowServer* server, int id, unsigned int oldState,
                            unsigned int newState, int userData) {
    cFogSetting* fog = s_fog;
    if ((oldState & 0x13F0) && !(newState & 0x13F0)) {
        m_fogEnabled = false;
        ApplyFog(fog);
        p3dContext()->m_pddi->vf17C();
        fn_8005CE3C(lbl_8026A92C);
        int numPlayers = GetNumPlayers();
        for (int i = 0; i < numPlayers; i++) {
            cViewDisplay* view = m_playerViews[i];
            fn_8005EAAC(view, m_playerHandles[i]);
            DestroyPlayerView(i);
            DestroyPlayerOverlay(i);
        }
        DestroyView8();
    }
}

// 0x8005B360
void cRenderEngine::CreateView0() {
    if (!m_views[0]) {
        m_views[0] = AddView(1, 0xC, &m_viewIds[0]);
    }
}

// 0x8005B3AC
void cRenderEngine::CreateView1() {
    if (!m_views[1]) {
        m_views[1] = AddView(3, -0x4001, &m_viewIds[1]);
    }
}

// 0x8005B3F8
void cRenderEngine::CreateView2() {
    if (!m_views[2]) {
        m_views[2] = AddView(2, 0xC, &m_viewIds[2]);
    }
}

// 0x8005B444
void cRenderEngine::CreateView3() {
    if (!m_views[3]) {
        m_views[3] = AddView(2, 0xC, &m_viewIds[3]);
    }
}

// 0x8005B490
void cRenderEngine::CreatePlayerView(int player) {
    if (!m_playerViews[player]) {
        m_playerViews[player] = AddView(5, -1, &m_playerViewIds[player]);
    }
}

// 0x8005B4E0
void cRenderEngine::DestroyPlayerView(int player) {
    RemoveView(m_playerViewIds[player]);
    m_playerViews[player] = 0;
    m_playerViewIds[player] = -1;
}

// 0x8005B53C
void cRenderEngine::CreatePlayerOverlay(int player) {
    if (!m_playerOverlays[player]) {
        m_playerOverlays[player] = AddView(4, -0x4003, &m_playerOverlayIds[player]);
    }
}

// 0x8005B58C
void cRenderEngine::DestroyPlayerOverlay(int player) {
    RemoveView(m_playerOverlayIds[player]);
    m_playerOverlays[player] = 0;
    m_playerOverlayIds[player] = -1;
}

// 0x8005B5E8
void cRenderEngine::DestroyView8() {
    RemoveView(m_view8Id);
    m_view8 = 0;
    m_view8Id = -1;
}

// 0x8005B628
// NONMATCHING: the GameLoop pointer returned through an inline local is copied via r0
// (addi r0 / mr r30) instead of a direct addi r30; frame and everything else match
void cRenderEngine::Render() {
    fn_80142F54(m_context);
    GetPddi()->SetClearColour(pddiColour(lbl_802A8FFC, lbl_802A9000, lbl_802A9004));
    GetPddi()->Clear(7);
    GameLoop* loop = GetGameLoop();
    m_flow.Update(loop->GetState(), 0, 0);
    m_frame++;
    if (GetNumPlayers() == 1 && (loop->GetState() & 0x3B0)) {
        fn_800BCD88();
    }
    fn_801430DC(m_context, 0);
    GetPddi()->vfD8(1, 1, 1, 1);
    GetPddi()->SetClearColour(pddiColour(lbl_802A8FFC, lbl_802A9000, lbl_802A9004));
    GetUnkF0()->vf3C(0);
    GetPddi()->SetClearColour(pddiColour(0, 0, 0, 0));
    GetPddi()->vfD8(1, 1, 1, 0);
}

// 0x8005B830
cViewDisplay* cRenderEngine::AddView(int priority, unsigned int mask, int* outId) {
    cViewDisplay* view = new cViewDisplay;
    m_flow.Add((FlowClient*)view, priority, mask, 0, outId);
    return view;
}

// 0x8005B89C
void cRenderEngine::RemoveView(int id) {
    FlowClient* client = m_flow.Find(id);
    if (client) {
        delete client;
    }
    m_flow.Remove(id);
}

// TODO(header): object tested by fn_8005B904 (a scalable bounding volume?)
class cScaledVolume {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void SetScale(float scale);  // +0x1C
    virtual float GetScale();            // +0x20
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual bool Test(float radius, const float* sphere); // +0x48
};
// end TODO(header)

// 0x8005B904
bool fn_8005B904(cScaledVolume* volume, const float* sphere, float scale) {
    float old = volume->GetScale();
    volume->SetScale(scale);
    if (volume->Test(sphere[3], sphere)) {
        volume->SetScale(old);
        return true;
    }
    volume->SetScale(old);
    return false;
}

// (the __sinit at 0x8005B9D4 is in game/cRenderEngine_2.cpp)

// (merged from game/cRenderEngine_2.cpp)
// @rename 0x8005AF1C OnUpdate__13cRenderEngineFP10FlowServeriUiUiUii
// @rename 0x8005AF3C OnUpdate2__13cRenderEngineFP10FlowServeriUiUiUiUii
// @rename 0x8005AF8C OnEnter__13cRenderEngineFP10FlowServeriUiUii
// @rename 0x8005B258 OnLeave__13cRenderEngineFP10FlowServeriUiUii
// @rename 0x8005B360 CreateView0__13cRenderEngineFv
// @rename 0x8005B3AC CreateView1__13cRenderEngineFv
// @rename 0x8005B3F8 CreateView2__13cRenderEngineFv
// @rename 0x8005B444 CreateView3__13cRenderEngineFv
// @rename 0x8005B490 CreatePlayerView__13cRenderEngineFi
// @rename 0x8005B4E0 DestroyPlayerView__13cRenderEngineFi
// @rename 0x8005B53C CreatePlayerOverlay__13cRenderEngineFi
// @rename 0x8005B58C DestroyPlayerOverlay__13cRenderEngineFi
// @rename 0x8005B5E8 DestroyView8__13cRenderEngineFv
// @rename 0x8005B628 Render__13cRenderEngineFv
// @rename 0x8005B830 AddView__13cRenderEngineFiUiPi
// @rename 0x8005B89C RemoveView__13cRenderEngineFi
// @rename 0x8005B904 fn_8005B904__FP13cScaledVolumePCff
// @rename 0x8005B9D4 __sinit_cRenderEngine_cpp
// @data 0x8020D290 s_fog
// (merged from game/cRenderEngine_3.cpp)
// @rename 0x8005BA8C OnInput__13cRenderEngineFP10FlowServeriUiUii
// @rename 0x8005BA94 GetName__13cRenderEngineFv
// @rename 0x8005AEA8 __dt__13tImageHandlerFv
// @rename 0x8005BA28 __dt__12tFileHandlerFv
