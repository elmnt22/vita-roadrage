// The CGuiSystem TU: .text 0x80049A48-0x8004B278, .data 0x8020AC18-0x8020B0F8.
// UNIT-NOTE: the provisional units CGuiForegroundRenderer.cpp (0x80049A48), CGui3DRenderer.cpp
// (0x80049AD8), CGuiBackgroundRenderer.cpp (0x80049B6C), this file (0x80049BFC, the CGuiSystem
// ctor), CGuiBackgroundRenderer_2.cpp / CGui3DRenderer_2.cpp / CGuiForegroundRenderer_2.cpp
// (0x80049D20-0x80049E34, the renderers' implicit dtors), CGuiSystem_2.cpp
// (0x80049E34-0x8004B114), CGuiSystem_3.cpp (0x8004B114, the __sinit), CGuiSystem_4.cpp
// (0x8004B150-0x8004B1B8, the MI thunks), scrooby/Scrooby_ResourceManagerCallback.cpp
// (0x8004B1B8, the weak Scrooby::ResourceManagerCallback dtor), CGuiSystem_5.cpp (0x8004B204, the
// weak inline CGuiSystem::GetName) and the first 0x68 bytes of pure3d/tSafeEntityCaster_tCamera_.cpp
// (0x8004B210-0x8004B278, the weak tSafeEntityCaster<tCamera> / <tLightGroup>::Cast) are all
// this one TU. The other unit files #include this one. (0x8004B278-0x8004B7F8 is the CNameEntry
// TU, whose __sinit is unk_8004B7BC.cpp.) The tSafeEntityCaster<Scenegraph::Scenegraph> vtable
// it uses is the copy kept from the CGuiHudTimer TU (0x802064EC).
#include "game/CGuiSystem.h"
#include "game/GameLoopInfo.h"
#include "game/CGameSettings.h"

extern "C" int sprintf(char* buf, const char* fmt, ...);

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

// TODO(header): pure3d (p3d::context, inventory lookup, the entity types used here)
class tPddiRenderContext {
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
    virtual void SetZWrite(bool enable); // +0x148
    virtual bool GetZWrite();            // +0x14C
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
    virtual void vf17C();                // +0x17C
};
class tRefCounted {
public:
    virtual ~tRefCounted();
    void AddRef() { m_refCount++; }
    int m_refCount; // 0x4
};
extern "C" void fn_8015A4C0(tRefCounted* obj); // tRefCounted::Release

class tEntity : public tRefCounted {
public:
};
class tDrawable : public tEntity {
public:
    virtual void Display(); // +0xC
};
class tCamera : public tEntity {};
class tLight;
class tLightGroup : public tEntity {
public:
    unsigned char m_pad8[0x8];
    int m_count;       // 0x10
    tLight** m_lights; // 0x14
};
namespace Scenegraph {
class Scenegraph : public tDrawable {};
}

extern "C" unsigned long long fn_80146F38(const char* name); // tName::MakeUID

class tSafeEntityCasterBase {
public:
    tSafeEntityCasterBase();
    virtual void* Cast(tEntity* entity) = 0;
};

template <class T>
class tSafeEntityCaster : public tSafeEntityCasterBase {
public:
    virtual void* Cast(tEntity* entity) { return dynamic_cast<T*>(entity); }
};

class tInventory {
public:
    virtual void vf08();
    virtual void* Find(tSafeEntityCasterBase* caster, unsigned long long uid); // +0xC

    template <class T>
    T* Find(const char* name) {
        return FindUID<T>(fn_80146F38(name));
    }
    template <class T>
    T* FindUID(unsigned long long uid) {
        tSafeEntityCaster<T> caster;
        return (T*)Find(&caster, uid);
    }
};
extern "C" void fn_80150090(tInventory* inventory, const char* section); // AddSection
extern "C" void fn_80150674(tInventory* inventory, const char* section); // SelectSection
extern "C" void fn_80150754(tInventory* inventory);                      // pop section
extern "C" void fn_801503B8(tInventory* inventory, const char* section); // RemoveSectionElements
extern "C" void fn_80150154(tInventory* inventory, const char* section); // DeleteSection

class tLoadRequest;
class tLoadManager;
extern "C" tLoadRequest* fn_80163438(const char* fileName, int async);
extern "C" void fn_80152598(tLoadManager* manager, tLoadRequest* request, int unk);

struct tContextImpl {
    tInventory* m_inventory;        // 0x0
    tLoadManager* m_loadManager;    // 0x4
    unsigned char m_pad8[0xE4];
    tPddiRenderContext* m_pddi;     // 0xEC
};
struct tContext {
    tContextImpl* m_impl; // 0x0
};
extern "C" tContext* fn_801402F0(); // p3d context

template <class T>
inline T* p3dFind(const char* name) {
    return fn_801402F0()->m_impl->m_inventory->Find<T>(name);
}
// end TODO(header)

// TODO(header): render engine (global lbl_8026A700)
struct cRenderView;
extern "C" void fn_8005B3F8(void* engine);
extern "C" void fn_8005E994(cRenderView* view, tLight* light);
extern "C" void fn_8005E7CC(cRenderView* view, tCamera* camera);
extern "C" void fn_8005E9B8(cRenderView* view);
struct cRenderEngine {
    unsigned char m_pad0[0x14];
    cRenderView* m_view; // 0x14
};
extern "C" cRenderEngine lbl_8026A700;
// end TODO(header)

// TODO(header): radcore file system
extern "C" void fn_801DA9AC(IRadCementLibrary** library, const char* fileName, int cacheSize, int unk1, int unk2);
// end TODO(header)

extern "C" GameLoop lbl_80269D14;
extern "C" EventManager lbl_80269D84;
extern "C" CGuiSystem lbl_8026A1E4;

static bool s_foregroundZWrite;
static bool s_3dZWrite;
static bool s_backgroundZWrite;

// 0x80049A48
void CGuiForegroundRenderer::Display() {
    s_foregroundZWrite = fn_801402F0()->m_impl->m_pddi->GetZWrite();
    fn_801402F0()->m_impl->m_pddi->SetZWrite(false);
    fn_8011C568()->DrawForeground();
    fn_801402F0()->m_impl->m_pddi->SetZWrite(s_foregroundZWrite);
}

// 0x80049AD8
void CGui3DRenderer::Display() {
    if (m_enabled) {
        s_3dZWrite = fn_801402F0()->m_impl->m_pddi->GetZWrite();
        fn_801402F0()->m_impl->m_pddi->SetZWrite(false);
        lbl_8026A1E4.DrawScene();
        fn_801402F0()->m_impl->m_pddi->SetZWrite(s_3dZWrite);
    }
}

// 0x80049B6C
void CGuiBackgroundRenderer::Display() {
    s_backgroundZWrite = fn_801402F0()->m_impl->m_pddi->GetZWrite();
    fn_801402F0()->m_impl->m_pddi->SetZWrite(false);
    fn_8011C568()->DrawBackground();
    fn_801402F0()->m_impl->m_pddi->SetZWrite(s_backgroundZWrite);
}

// 0x80049BFC
CGuiSystem::CGuiSystem()
    : CGuiEntity(0),
      m_scene(0),
      m_lights(0),
      m_camera(0),
      m_state(0),
      m_frontEnd(0),
      m_inGame(0),
      m_project(0),
      m_unk50(0),
      m_unk54(0),
      m_elapsed(0),
      m_unk68(false) {
    for (int i = 0; i < 3; i++) {
        m_libraries[i] = 0;
    }
}

// @rename 0x80049D20 __dt__22CGuiBackgroundRendererFv
// @rename 0x80049D7C __dt__14CGui3DRendererFv
// @rename 0x80049DD8 __dt__22CGuiForegroundRendererFv

// 0x80049E34
CGuiSystem::~CGuiSystem() {
    if (m_frontEnd) {
        delete m_frontEnd;
    }
    if (m_inGame) {
        delete m_inGame;
    }
}

// 0x80049FB4
void CGuiSystem::fn_80049FB4() {
    m_app = fn_8011C568();
    lbl_80269D84.AddListener(this, 1, 0);
}

// 0x8004A008
void CGuiSystem::HandleMessage(int message, int param1, int param2) {
    switch (message) {
    case 0:
        fn_8004AD60(param1);
        break;
    case 0x14:
        m_frontEnd = new CGuiManagerFrontEnd(m_project, (CGuiManagerUnk24*)static_cast<IGuiLoadingCallback*>(this), this);
        m_frontEnd->Populate();
        m_frontEnd->RegisterEvents();
        m_frontEnd->HandleMessage(0x14, 0, 0);
        break;
    case 0x11:
        LoadFrontEnd();
        break;
    case 0x12:
        ReloadFrontEnd();
        break;
    case 0x13:
        LoadInGame();
        break;
    case 0x1B:
        m_state = 5;
        break;
    case 0x1C:
        m_state = 8;
        break;
    case 0x1D:
        m_state = 9;
        break;
    case 0x1F:
        if (m_inGame) {
            m_inGame->HandleMessage(0x1F, param1, 0);
        }
        break;
    case 0x20:
        if (m_inGame) {
            m_inGame->HandleMessage(0x20, param1, 0);
        }
        break;
    default:
        if (m_state == 3 && m_frontEnd) {
            m_frontEnd->HandleMessage(message, param1, param2);
        }
        if (m_state == 7 && m_inGame) {
            m_inGame->HandleMessage(message, param1, param2);
        }
        break;
    }
}

// TODO(header): GameLoop accessor (a GetInstance-style inline with a local; it adds the
// function's extra stack slot)
static inline GameLoop* GetGameLoop() {
    GameLoop* loop = &lbl_80269D14;
    return loop;
}
// end TODO(header)

// 0x8004A200
void CGuiSystem::fn_80005CFC(unsigned int, unsigned int, unsigned int elapsedMs, unsigned int flush, unsigned int state) {
    if ((state & 0x800) && !m_unk68) {
        m_unk68 = true;
        GetGameLoop()->ResetState(0x10, false);
    } else if (!(state & 0x800)) {
        m_unk68 = false;
    }
    if (m_state == 5) {
        delete m_frontEnd;
        m_frontEnd = 0;
        lbl_80269D14.ResetState(0x10, false);
    } else if (m_state == 8) {
        delete m_inGame;
        m_inGame = 0;
        lbl_80269D14.ResetState(0x8, false);
    } else if (m_state == 9) {
        delete m_inGame;
        m_inGame = 0;
        lbl_80269D14.ResetState(0x800, false);
    } else {
        m_elapsed += elapsedMs;
        if ((unsigned char)flush) {
            HandleMessage(0, m_elapsed, 0);
            m_elapsed = 0;
        }
    }
}

// 0x8004A39C
void CGuiSystem::fn_80006978(unsigned int, unsigned int, unsigned int param) {
    HandleMessage(0, param, 0);
}

// 0x8004A3D4
// NONMATCHING: stack layout only (frame 0x140 vs 0xA0; the casters sit at 0xE8/0xE4/0xE0 in the
// original). The pure3d find/load inlines had more dead locals (like CGuiHudTimer's ctor); adding
// a tName-like temp per find moves it partway but not to the original layout. Code is identical.
void CGuiSystem::fn_80005E4C(unsigned int, unsigned int, unsigned int oldState, unsigned int newState) {
    if (oldState == 0x4000 || newState == 0x4000) {
        return;
    }
    if (!(oldState & 0x480C) && (newState & 0x480C)) {
        fn_80150090(fn_801402F0()->m_impl->m_inventory, "FERoad");
        fn_80150674(fn_801402F0()->m_impl->m_inventory, "FERoad");
        tLoadManager* loadManager = fn_801402F0()->m_impl->m_loadManager;
        fn_80152598(loadManager, fn_80163438("road.p3d", 1), 0);
        fn_80150754(fn_801402F0()->m_impl->m_inventory);
        m_scene = p3dFind<Scenegraph::Scenegraph>("RoadScene");
        if (m_scene) {
            m_scene->AddRef();
            fn_8005B3F8(&lbl_8026A700);
            m_lights = p3dFind<tLightGroup>("RoadLight");
            if (m_lights) {
                m_lights->AddRef();
                for (int i = 0; i < m_lights->m_count; i++) {
                    tLight* light = m_lights->m_lights[i];
                    if (light) {
                        fn_8005E994(lbl_8026A700.m_view, light);
                    }
                }
            }
            m_camera = p3dFind<tCamera>("RoadCamera");
            if (m_camera) {
                m_camera->AddRef();
                fn_8005E7CC(lbl_8026A700.m_view, m_camera);
            }
        }
    }
    if (!(oldState & 0x4) && (newState & 0x4)) {
        HandleMessage(0x14, 0, 0);
    }
}

// 0x8004A668
bool CGuiSystem::fn_8000697C(unsigned int, unsigned int, unsigned int oldState, unsigned int newState) {
    if (oldState == 0x4000 || newState == 0x4000) {
        return true;
    }
    if (!(oldState & 0x2000) && (newState & 0x2000)) {
        switch (m_state) {
        case 4:
            return true;
        case 1:
            return false;
        default:
            HandleMessage(0x11, 0, 0);
            return false;
        }
    }
    if (!(oldState & 0x13F0) && (newState & 0x13F0)) {
        switch (m_state) {
        case 7:
            return true;
        case 6:
            return false;
        default:
            HandleMessage(0x13, 0, 0);
            return false;
        }
    }
    if (!(oldState & 0x8) && (newState & 0x8)) {
        switch (m_state) {
        case 3:
            return true;
        case 2:
            return false;
        default:
            HandleMessage(0x12, 0, 0);
            return false;
        }
    }
    if (!(oldState & 0x800) && (newState & 0x800)) {
        m_state = 10;
        return true;
    }
    return true;
}

// 0x8004A7E0
// NONMATCHING: frame 0xA8 vs 0x30 (0x78 bytes of dead locals in the original) and register
// assignment (original: this r29, oldState r30, newState r31; here this r31). Instructions are
// otherwise identical. Inline UnloadProject / tRefCounted::Release helpers changed neither.
void CGuiSystem::fn_80005E88(unsigned int, unsigned int, unsigned int oldState, unsigned int newState) {
    if (oldState == 0x4000 || newState == 0x4000) {
        return;
    }
    if (newState == 1) {
        fn_8011C59C();
    } else if (!(oldState & 0x13F0) && (newState & 0x13F0)) {
        if (m_project) {
            fn_801402F0()->m_impl->m_pddi->vf17C();
            m_app->UnloadProject(m_project);
            m_project = 0;
        }
    } else if (!(oldState & 0x8) && (newState & 0x8)) {
        if (m_project) {
            fn_801402F0()->m_impl->m_pddi->vf17C();
            m_app->UnloadProject(m_project);
            m_project = 0;
        }
    } else if (!(oldState & 0x800) && (newState & 0x800)) {
        if (m_project) {
            fn_801402F0()->m_impl->m_pddi->vf17C();
            m_app->UnloadProject(m_project);
            m_project = 0;
        }
    }
    if ((oldState & 0x480C) && !(newState & 0x480C)) {
        fn_801402F0()->m_impl->m_pddi->vf17C();
        fn_8005E9B8(lbl_8026A700.m_view);
        if (m_scene) {
            fn_8015A4C0(m_scene);
            m_scene = 0;
        }
        if (m_lights) {
            fn_8015A4C0(m_lights);
            m_lights = 0;
        }
        if (m_camera) {
            fn_8015A4C0(m_camera);
            m_camera = 0;
        }
        fn_801503B8(fn_801402F0()->m_impl->m_inventory, "FERoad");
        fn_80150154(fn_801402F0()->m_impl->m_inventory, "FERoad");
    }
}

// 0x8004AA00
void CGuiSystem::HandleEvent(int id, void* data, unsigned int userData) {
    switch (id) {
    case 1:
        unsigned int* states = (unsigned int*)data;
        if (states[0] != 0x40 && states[1] == 0x40) {
            HandleMessage(0x17, 0, 0);
        }
        if (states[0] == 0x40 && states[1] != 0x40) {
            HandleMessage(0x18, 0, 0);
        }
        break;
    }
}

// 0x8004AAB0
void CGuiSystem::fn_8004AAB0(int state) {
    switch (state) {
    case 0:
        m_state = 3;
        break;
    case 1:
        m_state = 7;
        break;
    case 2:
        m_state = 3;
        break;
    }
}

// 0x8004AAF8
void CGuiSystem::OnProjectLoadComplete(Scrooby::Project* project) {
    m_project = project;
    m_app->GetResourceManager()->LoadResources(m_project, this);
}

// 0x8004AB64
void CGuiSystem::OnResourceLoadComplete() {
    for (int i = 0; i < 3; i++) {
        if (m_libraries[i]) {
            m_libraries[i]->Release();
            m_libraries[i] = 0;
        }
    }
    switch (m_state) {
    case 1:
        if (m_unk50) {
            m_unk50->vf08(0);
        }
        m_state = 4;
        break;
    case 2:
        m_state = 3;
        m_frontEnd = new CGuiManagerFrontEnd(m_project, (CGuiManagerUnk24*)static_cast<IGuiLoadingCallback*>(this), this);
        m_frontEnd->Populate();
        m_frontEnd->RegisterEvents();
        m_frontEnd->HandleMessage(0x15, 0, 0);
        break;
    case 6:
        m_state = 7;
        m_inGame = new CGuiManagerInGame(m_project, (CGuiManagerUnk24*)static_cast<IGuiLoadingCallback*>(this), this);
        m_inGame->Populate();
        m_inGame->HandleMessage(0x16, 0, 0);
        break;
    }
}

// 0x8004AD20
void CGuiSystem::SetUnk50(CGuiSystemUnk50* p) {
    m_unk50 = p;
}

// 0x8004AD28
void CGuiSystem::DrawScene() {
    if (m_scene) {
        m_scene->Display();
    }
}

// 0x8004AD60
void CGuiSystem::fn_8004AD60(int param) {
    switch (m_state) {
    case 3:
        if (m_frontEnd) {
            m_frontEnd->HandleMessage(0, param, 0);
        }
        break;
    case 7:
        if (m_inGame) {
            m_inGame->HandleMessage(0, param, 0);
        }
        break;
    }
}

// 0x8004ADEC
void CGuiSystem::LoadFrontEnd() {
    m_state = 1;
    m_app->LoadProject("gui\\frontend.p3d", this);
}

// 0x8004AE3C
void CGuiSystem::ReloadFrontEnd() {
    m_state = 2;
    m_app->LoadProject("gui\\frontend.p3d", this);
}

// 0x8004AE8C
void CGuiSystem::LoadInGame() {
    m_state = 6;
    if (lbl_80269DA4.fn_8001825C() == 1) {
        m_app->LoadProject("ingame\\ingame.p3d", this);
    } else {
        m_app->LoadProject("ingame\\ctfgame.p3d", this);
    }
}

// 0x8004AF2C
void CGuiSystem::fn_8004AF2C() {
    char fileName[64];
    char language = 'e';
    switch (lbl_80269DA4.GetLanguage()) {
    case 0:
        language = 'e';
        break;
    case 1:
        break;
    case 2:
        language = 'g';
        break;
    case 3:
        language = 'f';
        break;
    case 4:
        language = 's';
        break;
    case 5:
        language = 'i';
        break;
    }
    for (int i = 0; i < 3; i++) {
        sprintf(fileName, "art\\gui\\%cfe%d.rcf", language, i + 1);
        fn_801DA9AC(&m_libraries[i], fileName, 600000, 0, 0);
        m_libraries[i]->vf24();
    }
}

// 0x8004B030
void CGuiSystem::fn_8004B030() {
    char fileName[64];
    char language = 'e';
    switch (lbl_80269DA4.GetLanguage()) {
    case 0:
        language = 'e';
        break;
    case 1:
        break;
    case 2:
        language = 'g';
        break;
    case 3:
        language = 'f';
        break;
    case 4:
        language = 's';
        break;
    case 5:
        language = 'i';
        break;
    }
    sprintf(fileName, "art\\gui\\%cig.rcf", language);
    fn_801DA9AC(&m_libraries[0], fileName, 0x4B000, 0, 0);
    m_libraries[0]->vf24();
}

// (0x8004B114: the __sinit, checked via CGuiSystem_3.cpp)

// @rename 0x8004B114 __sinit_CGuiSystem_cpp

// MI thunks (checked via CGuiSystem_4.cpp)
// @rename 0x8004B150 @8@GetName__10CGuiSystemFv
// @rename 0x8004B158 @8@fn_80005E88__10CGuiSystemFUiUiUiUi
// @rename 0x8004B160 @8@fn_8000697C__10CGuiSystemFUiUiUiUi
// @rename 0x8004B168 @8@fn_80005E4C__10CGuiSystemFUiUiUiUi
// @rename 0x8004B170 @8@fn_80006978__10CGuiSystemFUiUiUi
// @rename 0x8004B178 @8@fn_80005CFC__10CGuiSystemFUiUiUiUiUi
// @rename 0x8004B180 @8@__dt__10CGuiSystemFv
// @rename 0x8004B188 @12@HandleEvent__10CGuiSystemFiPvUi
// @rename 0x8004B190 @12@__dt__10CGuiSystemFv
// @rename 0x8004B198 @20@fn_8004AAB0__10CGuiSystemFi
// @rename 0x8004B1A0 @24@OnProjectLoadComplete__10CGuiSystemFPQ27Scrooby7Project
// @rename 0x8004B1A8 @28@OnResourceLoadComplete__10CGuiSystemFv
// @rename 0x8004B1B0 @28@__dt__10CGuiSystemFv

// Weak functions emitted after the thunks
// @rename 0x8004B1B8 __dt__Q27Scrooby23ResourceManagerCallbackFv
// @rename 0x8004B204 GetName__10CGuiSystemFv
// @rename 0x8004B210 Cast__27tSafeEntityCaster<7tCamera>FP7tEntity
// @rename 0x8004B244 Cast__32tSafeEntityCaster<11tLightGroup>FP7tEntity

// (merged from game/CGuiForegroundRenderer.cpp)
// @rename 0x80049A48 Display__22CGuiForegroundRendererFv
// (merged from game/CGui3DRenderer.cpp)
// @rename 0x80049AD8 Display__14CGui3DRendererFv
// (merged from game/CGuiBackgroundRenderer.cpp)
// @rename 0x80049B6C Display__22CGuiBackgroundRendererFv
// (merged from game/CGuiBackgroundRenderer_2.cpp)
// @rename 0x80049D20 __dt__22CGuiBackgroundRendererFv
// (merged from game/CGui3DRenderer_2.cpp)
// @rename 0x80049D7C __dt__14CGui3DRendererFv
// (merged from game/CGuiForegroundRenderer_2.cpp)
// @rename 0x80049DD8 __dt__22CGuiForegroundRendererFv
// (merged from game/CGuiSystem_2.cpp)
// @rename 0x80049E34 __dt__10CGuiSystemFv
// @rename 0x80049FB4 fn_80049FB4__10CGuiSystemFv
// @rename 0x8004A008 HandleMessage__10CGuiSystemFiii
// @rename 0x8004A200 fn_80005CFC__10CGuiSystemFUiUiUiUiUi
// @rename 0x8004A39C fn_80006978__10CGuiSystemFUiUiUi
// @rename 0x8004A3D4 fn_80005E4C__10CGuiSystemFUiUiUiUi
// @rename 0x8004A668 fn_8000697C__10CGuiSystemFUiUiUiUi
// @rename 0x8004A7E0 fn_80005E88__10CGuiSystemFUiUiUiUi
// @rename 0x8004AA00 HandleEvent__10CGuiSystemFiPvUi
// @rename 0x8004AAB0 fn_8004AAB0__10CGuiSystemFi
// @rename 0x8004AAF8 OnProjectLoadComplete__10CGuiSystemFPQ27Scrooby7Project
// @rename 0x8004AB64 OnResourceLoadComplete__10CGuiSystemFv
// @rename 0x8004AD20 SetUnk50__10CGuiSystemFP15CGuiSystemUnk50
// @rename 0x8004AD28 DrawScene__10CGuiSystemFv
// @rename 0x8004AD60 fn_8004AD60__10CGuiSystemFi
// @rename 0x8004ADEC LoadFrontEnd__10CGuiSystemFv
// @rename 0x8004AE3C ReloadFrontEnd__10CGuiSystemFv
// @rename 0x8004AE8C LoadInGame__10CGuiSystemFv
// @rename 0x8004AF2C fn_8004AF2C__10CGuiSystemFv
// @rename 0x8004B030 fn_8004B030__10CGuiSystemFv
// (merged from game/CGuiSystem_3.cpp)
// @rename 0x8004B114 __sinit_CGuiSystem_cpp
// (merged from game/CGuiSystem_4.cpp)
// @rename 0x8004B150 @8@GetName__10CGuiSystemFv
// @rename 0x8004B158 @8@fn_80005E88__10CGuiSystemFUiUiUiUi
// @rename 0x8004B160 @8@fn_8000697C__10CGuiSystemFUiUiUiUi
// @rename 0x8004B168 @8@fn_80005E4C__10CGuiSystemFUiUiUiUi
// @rename 0x8004B170 @8@fn_80006978__10CGuiSystemFUiUiUi
// @rename 0x8004B178 @8@fn_80005CFC__10CGuiSystemFUiUiUiUiUi
// @rename 0x8004B180 @8@__dt__10CGuiSystemFv
// @rename 0x8004B188 @12@HandleEvent__10CGuiSystemFiPvUi
// @rename 0x8004B190 @12@__dt__10CGuiSystemFv
// @rename 0x8004B198 @20@fn_8004AAB0__10CGuiSystemFi
// @rename 0x8004B1A0 @24@OnProjectLoadComplete__10CGuiSystemFPQ27Scrooby7Project
// @rename 0x8004B1A8 @28@OnResourceLoadComplete__10CGuiSystemFv
// @rename 0x8004B1B0 @28@__dt__10CGuiSystemFv
// (merged from game/CGuiSystem_5.cpp)
// @rename 0x8004B204 GetName__10CGuiSystemFv
