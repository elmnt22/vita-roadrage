// The LoadManager TU: .text 0x8004F888-0x80050E40, .data 0x8020C0D0-0x8020C2B8,
// .sdata 0x802A18D0-0x802A1924, .sdata2 0x802AA068-0x802AA0B8, .rodata 0x801FCC98-0x801FCCE0.
// UNIT-NOTE: the provisional units LoadManager.cpp (0x8004F888-0x80050DE8, ending with this TU's
// __sinit at 0x80050DAC), LoadManager_2.cpp (0x80050DE8-0x80050E00: the three this-adjusting
// thunks), pure3d/tSprite.cpp (0x80050E00-0x80050E34: the weak tSprite bounding-box inline,
// tSprite vtable slot 0x18) and LoadManager_3.cpp (0x80050E34-0x80050E40: the weak GetName) are
// this one TU. LoadManager_2.cpp and LoadManager_3.cpp include this file so the tool can check
// their ranges.
#include "game/LoadManager.h"
#include "game/GameLoopInfo.h"

extern "C" EventManager lbl_80269D84;
extern "C" GameLoop lbl_80269D14;
extern "C" CGuiSystem lbl_8026A1E4;
extern "C" int sprintf(char* s, const char* format, ...);

// TODO(header): rmt::Vector (radmath)
#ifndef RMT_VECTOR_TODO_DECLARED
#define RMT_VECTOR_TODO_DECLARED
namespace rmt {
class Vector {
public:
    Vector() {}
    Vector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float x, y, z;
};
}
#endif

// TODO(header): pure3d (only what is used here)
struct tColour {
    tColour(int r, int g, int b, int a) : c((a << 24) | (r << 16) | (g << 8) | b) {}
    unsigned int c;
};

struct tBox3D {
    rmt::Vector low;  // 0x0
    rmt::Vector high; // 0xC
};

class tRefCounted {
public:
    virtual void vf08();
    void AddRef() { m_refCount++; }
    int m_refCount; // 0x4
};
class tEntity : public tRefCounted {
public:
    unsigned char m_pad8[0x8];
};
class tDrawable : public tEntity {
public:
    virtual void Display();                          // 0x0C
    virtual void vf10();
    virtual void vf14();
    virtual void GetBoundingBox(tBox3D* box);        // 0x18
};
class tSprite : public tDrawable {};
class tFrameController : public tEntity {
public:
    virtual void Advance(float deltaMs, bool update); // 0x0C
    virtual void vf10();
    virtual void vf14();
    virtual void SetFrame(float frame);               // 0x18
    unsigned char m_pad10[0x18];
    bool m_cycle;                                     // 0x28
};
class tMultiController : public tFrameController {};

class tView : public tRefCounted {
public:
    tView(); // 0x8016443C
    void SetBackgroundColour(tColour c) { m_background = c; }
    unsigned char m_pad8[0x18];
    tColour m_background; // 0x20
    unsigned char m_pad24[0x8];
    int m_unk2C;          // 0x2C
    unsigned char m_pad30[0x90];
};
class tCamera : public tRefCounted {
public:
    tCamera(); // 0x80141AF4
    virtual void SetFOV(float fov, float aspect); // 0x0C
    virtual void vf10();
    virtual void SetNearPlane(float n);           // 0x14
    virtual void vf18();
    virtual void SetFarPlane(float f);            // 0x1C
    unsigned char m_pad8[0xE8];
};
// @rename 0x8016443C __ct__5tViewFv
// @rename 0x80141AF4 __ct__7tCameraFv
extern "C" void fn_80164638(tView* view, tColour colour);    // set ambient colour
extern "C" void fn_801645CC(tView* view, tCamera* camera);   // set camera
extern "C" void fn_8016474C(tView* view);                    // begin render
extern "C" void fn_80164AE8(tView* view);                    // end render
extern "C" void fn_8015D314(tSprite* sprite, tColour colour); // set colour
extern "C" void fn_8015A4C0(tRefCounted* object);            // release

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
extern "C" unsigned long long fn_80146F38(const char* name); // tName::MakeUID

class tInventory {
public:
    virtual void vf08();
    virtual void* Find(tSafeEntityCasterBase* caster, unsigned long long uid); // 0x0C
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
extern "C" void fn_80150090(tInventory* inventory, const char* section); // add section
extern "C" void fn_80150154(tInventory* inventory, const char* section); // delete section
extern "C" void fn_801503B8(tInventory* inventory, const char* section); // remove section elements
extern "C" void fn_80150674(tInventory* inventory, const char* section); // push section
extern "C" void fn_80150754(tInventory* inventory);                      // pop section

class tFileStream {
public:
    tFileStream(const char* name, bool sync); // 0x801482F0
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
    virtual void AddRef();  // 0x54
    virtual void Release(); // 0x58
    unsigned char m_pad4[0x70];
};

class tFileHandler {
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
    virtual void SetFormat(int format) = 0; // 0x2C
    virtual int GetFormat() = 0;            // 0x30
    virtual void SetFlag(bool flag) = 0;    // 0x34
};

class tLoadManager;
extern "C" tFileHandler* fn_80152A20(tLoadManager* manager, const char* extension);
extern "C" int fn_80152598(tLoadManager* manager, tFileStream* file, int handler); // sync load

class pddiRenderContext {
public:
    virtual void vf8();
    virtual void vfC();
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
    virtual void vf54(int mode); // 0x54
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
    virtual void SetCullMode(int mode); // 0xD0
    virtual int GetCullMode(); // 0xD4
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0(int mode); // 0xE0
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
    virtual void vf138(float value); // 0x138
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
    virtual void PopState(int state); // 0x170
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C(); // 0x17C
};

class tMatrixStack {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void LoadIdentity();                       // 0x10
    virtual void Push();                               // 0x14
    virtual void Pop();                                // 0x18
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void Translate(const rmt::Vector& v);      // 0x34
    virtual void Translate(float x, float y, float z); // 0x38
};

class tContext {
public:
    tInventory* GetInventory() { return m_inventory; }
    tLoadManager* GetLoadManager() { return m_loadManager; }
    pddiRenderContext* GetPddi() { return m_pddi; }
    tInventory* m_inventory;           // 0x0
    tLoadManager* m_loadManager;       // 0x4
    unsigned char m_pad8[0xE4];
    pddiRenderContext* m_pddi;         // 0xEC
};
// fn_801402F0 returns the current-context holder (the context pointer is its first word)
struct tContextHolder {
    tContext* Get() { return m_context; }
    tContext* m_context;
};
extern "C" tContextHolder* fn_801402F0();
extern "C" void fn_80142F54(tContext* context);              // begin frame
extern "C" void fn_801430DC(tContext* context, int swap);    // end frame
extern "C" tMatrixStack* fn_80143198(tContext* context, int i);
inline tContext* GetContext() { return fn_801402F0()->Get(); }
inline tMatrixStack* GetStack() { return fn_80143198(GetContext(), 0); }
// end TODO(header)

extern "C" void fn_801DA9AC(IRadCementLibrary** library, const char* fileName, int cacheSize, int unk1, int unk2);

// Header-level statics seen in many game TUs (each TU has its own copy).
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id;     // 0x0
    int m_unk4;   // 0x4
};
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2(0.0f, 0.0f, 0.0f);

// @data 0x802A18D0 s_sectionName
static const char* s_sectionName = "LoadScreen";


// 0x8004F888
// NONMATCHING: frame/stack-slot layout only (the view temp sits 8 bytes lower); code identical
LoadManager::LoadManager()
    : m_active(false), m_elapsed(0), m_logosDone(false), m_guiLoaded(false), m_mode(0), m_view(0),
      m_camera(0), m_logo0(0), m_eaLogo(0), m_foxLogo(0), m_logo(0), m_loadText(0), m_shape(0),
      m_controller(0) {
    tView* view = new tView;
    m_view = view;
    m_view->AddRef();
    m_view->SetBackgroundColour(tColour(0, 0, 0, 0));
    fn_80164638(m_view, tColour(0x80, 0x80, 0x80, 0xFF));
    m_view->m_unk2C = 7;
    m_camera = new tCamera;
    m_camera->AddRef();
    m_camera->SetFarPlane(10.0f);
    m_camera->SetNearPlane(0.1f);
    m_camera->SetFOV(1.5707f, 1.33333f);
    fn_801645CC(m_view, m_camera);
}

// 0x8004FA30
LoadManager::~LoadManager() {
    fn_80150154(GetContext()->GetInventory(), s_sectionName);
    fn_8015A4C0(m_view);
    fn_8015A4C0(m_camera);
}

// 0x8004FADC
void LoadManager::Init() {
    fn_80150090(GetContext()->GetInventory(), s_sectionName);
    lbl_80269D84.AddListener(this, 1, 0);
    lbl_80269D84.AddListener(this, 2, 0);
    lbl_80269D84.AddListener(this, 0, 0);
    lbl_8026A1E4.SetUnk50((CGuiSystemUnk50*)static_cast<IGuiLoadingCallback*>(this));
}

// 0x8004FBA0
void LoadManager::fn_80005CFC(unsigned int, unsigned int, unsigned int elapsedMs, unsigned int, unsigned int state) {
    if (state == 0x2000) {
        lbl_80269D14.ResetState(2, false);
    } else if (state == 0x800) {
        UpdateLoadScreen(elapsedMs);
    }
}

// 0x8004FBEC
void LoadManager::fn_80006978(unsigned int, unsigned int, unsigned int elapsedMs) {
    switch (m_mode) {
    case 1:
        UpdateLogos(elapsedMs);
        break;
    case 2:
    case 3:
        UpdateLoadScreen(elapsedMs);
        break;
    }
}

// 0x8004FC38
void LoadManager::fn_80005E4C(unsigned int, unsigned int, unsigned int, unsigned int) {}

// 0x8004FC3C
bool LoadManager::fn_8000697C(unsigned int, unsigned int, unsigned int oldState, unsigned int newState) {
    if (!(oldState & 0x2000) && (newState & 0x2000)) {
        if (m_logosDone && m_guiLoaded) {
            return true;
        }
        return false;
    }
    return true;
}

// 0x8004FC7C
void LoadManager::fn_80005E88(unsigned int, unsigned int, unsigned int, unsigned int) {}

struct LoadStateEventData {
    unsigned int m_newState; // 0x0
    unsigned int m_oldState; // 0x4
};

// 0x8004FC80
void LoadManager::HandleEvent(int id, void* data, unsigned int) {
    LoadStateEventData* event = (LoadStateEventData*)data;
    switch (id) {
    case 1:
        if ((event->m_newState & 0x8000) && (event->m_oldState & 0x2000)) {
            m_mode = 1;
            LoadLogos();
        }
        if ((event->m_newState & 0x400c) && (event->m_oldState & 0x13f0)) {
            m_mode = 2;
            LoadLoadScreen();
        }
        break;
    case 0:
        if ((event->m_newState & 0x13f0) && (event->m_oldState & 0x480c)) {
            m_mode = 3;
            LoadLoadScreen();
        }
        if (m_mode != 0) {
            m_active = true;
        }
        break;
    case 2:
        if ((event->m_newState & 0x13f0) && (event->m_oldState & 0x800)) {
            m_mode = 2;
        } else if (m_mode != 0) {
            m_active = false;
            GetContext()->GetPddi()->vf17C();
            fn_801503B8(GetContext()->GetInventory(), s_sectionName);
            switch (m_mode) {
            case 1:
                UnloadLogos();
                break;
            case 2:
            case 3:
                UnloadLoadScreen();
                break;
            }
            m_mode = 0;
        }
        break;
    }
}

// 0x8004FE0C
void LoadManager::fn_8004AAB0(int) {
    m_guiLoaded = true;
}

// 0x8004FE18
// NONMATCHING: frame 0x110 vs 0x120 (two inline-temp slots missing); code identical
void LoadManager::LoadLogos() {
    IRadCementLibrary* library;
    fn_801DA9AC(&library, "loading.rcf", 0, 0, 0);
    library->vf24();
    fn_80150674(GetContext()->GetInventory(), s_sectionName);
    tFileHandler* handler = fn_80152A20(GetContext()->GetLoadManager(), "png");
    int format = handler->GetFormat();
    handler->SetFormat(2);
    handler->SetFlag(true);
    char eaName[] = "ea_logo.png";
    {
        tFileStream* file = new tFileStream(eaName, true);
        file->AddRef();
        fn_80152598(GetContext()->GetLoadManager(), file, 0);
        file->Release();
    }
    m_eaLogo = GetContext()->GetInventory()->Find<tSprite>(eaName);
    m_eaLogo->AddRef();
    char foxName[] = "fox_logo.png";
    {
        tFileStream* file = new tFileStream(foxName, true);
        file->AddRef();
        fn_80152598(GetContext()->GetLoadManager(), file, 0);
        file->Release();
    }
    m_foxLogo = GetContext()->GetInventory()->Find<tSprite>(foxName);
    m_foxLogo->AddRef();
    handler->SetFormat(format);
    fn_80150754(GetContext()->GetInventory());
    library->Release();
}

// 0x800500F0
void LoadManager::UnloadLogos() {
    if (m_logo0) {
        fn_8015A4C0(m_logo0);
        m_logo0 = 0;
    }
    if (m_eaLogo) {
        fn_8015A4C0(m_eaLogo);
        m_eaLogo = 0;
    }
    if (m_foxLogo) {
        fn_8015A4C0(m_foxLogo);
        m_foxLogo = 0;
    }
}

// 0x80050160
void LoadManager::UpdateLogos(unsigned int elapsedMs) {
    if (m_active) {
        if (m_elapsed < 7650 || m_guiLoaded) {
            m_elapsed += elapsedMs;
        }
        DrawLogos();
    }
}

// 0x800501B0
// NONMATCHING: frame 0x78 vs 0xA8 and r30 saved but unused in the original (an inline helper
// whose argument was propagated away); the colour temps sit in 8-byte slots there
void LoadManager::DrawLogos() {
    fn_80142F54(fn_801402F0()->m_context);
    fn_8016474C(m_view);
    unsigned int t = m_elapsed;
    if (t < 3000) {
        if (t < 3350) {
            int alpha = (int)(255.0f * ((float)(t - 3000) / 350.0f));
            fn_8015D314(m_eaLogo, tColour(0xFF, 0xFF, 0xFF, alpha));
        } else if (t > 2650) {
            int alpha = (int)(255.0f * (1.0f - (float)(t - 2650) / 350.0f));
            fn_8015D314(m_eaLogo, tColour(0xFF, 0xFF, 0xFF, alpha));
        }
        DrawSprite(m_eaLogo, 0.0f, 0.0f);
    } else if (t < 5500) {
        if (t < 3350) {
            int alpha = (int)(255.0f * ((float)(t - 3000) / 350.0f));
            fn_8015D314(m_foxLogo, tColour(0xFF, 0xFF, 0xFF, alpha));
        } else if (t > 5150) {
            int alpha = (int)(255.0f * (1.0f - (float)(t - 5150) / 350.0f));
            fn_8015D314(m_foxLogo, tColour(0xFF, 0xFF, 0xFF, alpha));
        }
        DrawSprite(m_foxLogo, 0.0f, 0.0f);
    } else {
        m_logosDone = true;
    }
    fn_80164AE8(m_view);
    fn_801430DC(fn_801402F0()->m_context, 1);
    GetContext()->GetPddi()->vf17C();
}

// 0x8005041C
// NONMATCHING: frame 0x1C0 vs 0x1D0 (two inline-temp slots missing); code identical
void LoadManager::LoadLoadScreen() {
    IRadCementLibrary* library;
    fn_801DA9AC(&library, "loading.rcf", 0, 0, 0);
    library->vf24();
    fn_80150674(GetContext()->GetInventory(), s_sectionName);
    {
        tFileStream* file = new tFileStream("load.p3d", true);
        file->AddRef();
        fn_80152598(GetContext()->GetLoadManager(), file, 0);
        file->Release();
    }
    m_controller = GetContext()->GetInventory()->Find<tMultiController>("MasterController");
    m_controller->AddRef();
    m_controller->m_cycle = true;
    m_controller->SetFrame(0.0f);
    m_shape = GetContext()->GetInventory()->Find<tDrawable>("loadscreenShape");
    m_shape->AddRef();
    tFileHandler* handler = fn_80152A20(GetContext()->GetLoadManager(), "png");
    int format = handler->GetFormat();
    handler->SetFormat(2);
    handler->SetFlag(true);
    char logoName[] = "logo.png";
    {
        tFileStream* file = new tFileStream(logoName, true);
        file->AddRef();
        fn_80152598(GetContext()->GetLoadManager(), file, 0);
        file->Release();
    }
    m_logo = GetContext()->GetInventory()->Find<tSprite>(logoName);
    m_logo->AddRef();
    const char* languages[] = { "e", "u", "g", "f", "s", "i", "j" };
    char textName[32];
    sprintf(textName, "loadtxt%s.png", languages[lbl_80269DA4.GetLanguage()]);
    {
        tFileStream* file = new tFileStream(textName, true);
        file->AddRef();
        fn_80152598(GetContext()->GetLoadManager(), file, 0);
        file->Release();
    }
    m_loadText = GetContext()->GetInventory()->Find<tSprite>(textName);
    m_loadText->AddRef();
    handler->SetFormat(format);
    fn_80150754(GetContext()->GetInventory());
    library->Release();
}

// 0x80050884
void LoadManager::UnloadLoadScreen() {
    if (m_controller) {
        fn_8015A4C0(m_controller);
        m_controller = 0;
    }
    if (m_shape) {
        fn_8015A4C0(m_shape);
        m_shape = 0;
    }
    if (m_logo) {
        fn_8015A4C0(m_logo);
        m_logo = 0;
    }
    if (m_loadText) {
        fn_8015A4C0(m_loadText);
        m_loadText = 0;
    }
}

// 0x8005090C
void LoadManager::UpdateLoadScreen(unsigned int elapsedMs) {
    if (m_active) {
        m_controller->Advance((float)elapsedMs, true);
        DrawLoadScreen();
    }
}

// 0x80050978
void LoadManager::DrawLoadScreen() {
    fn_80142F54(fn_801402F0()->m_context);
    fn_8016474C(m_view);
    DrawSprite(m_logo, 0.0f, 0.0f);
    DrawSprite(m_loadText, -0.25f, 0.2f);
    GetContext()->GetPddi()->PushState(-1);
    GetContext()->GetPddi()->vfE0(1);
    GetStack()->Push();
    GetStack()->Translate(2.0f, -2.0f, 5.0f);
    m_shape->Display();
    GetStack()->Pop();
    GetContext()->GetPddi()->PopState(-1);
    fn_80164AE8(m_view);
    fn_801430DC(fn_801402F0()->m_context, 1);
    GetContext()->GetPddi()->vf17C();
}

// 0x80050AF0
// NONMATCHING: frame 0x150 vs 0x138, and the half-extent multiply has its operands swapped
void LoadManager::DrawSprite(tSprite* sprite, float x, float y) {
    GetContext()->GetPddi()->PushState(1);
    GetContext()->GetPddi()->PushState(2);
    GetContext()->GetPddi()->vfE0(0);
    GetContext()->GetPddi()->vf54(1);
    GetContext()->GetPddi()->vf138(1.0f / 127.0f);
    int cullMode = GetContext()->GetPddi()->GetCullMode();
    GetContext()->GetPddi()->SetCullMode(0);
    GetContext()->GetPddi()->SetProjection(0.4f, 10.0f, 1.5707f, 1.33f);
    GetStack()->Push();
    GetStack()->LoadIdentity();
    GetStack()->Translate(x, y, 0.5f);
    tBox3D box;
    sprite->GetBoundingBox(&box);
    GetStack()->Translate(-((box.high.x - box.low.x) * 0.5f), -((box.high.y - box.low.y) * 0.5f), 0.0f);
    sprite->Display();
    GetStack()->Pop();
    GetContext()->GetPddi()->SetCullMode(cullMode);
    GetContext()->GetPddi()->PopState(1);
    GetContext()->GetPddi()->PopState(2);
}

// 0x80050DAC
// @rename 0x80050DAC __sinit_LoadManager_cpp

// (merged from game/LoadManager_2.cpp)
// @rename 0x80050DE8 @4@HandleEvent__11LoadManagerFiPvUi
// @rename 0x80050DF0 @4@__dt__11LoadManagerFv
// @rename 0x80050DF8 @12@fn_8004AAB0__11LoadManagerFi
// (merged from game/LoadManager_3.cpp)
// @rename 0x80050E34 GetName__11LoadManagerFv
