// The LanguageSelect TU: .text 0x800C8298-0x800C8E14 (the __sinit is 0x800C8DC8), .data
// 0x8023A578-0x8023A6A8, .sdata 0x802A3C70-0x802A3CB8.
// UNIT-NOTE: the provisional units LanguageSelect.cpp (0x800C8298-0x800C8E04) and
// LanguageSelect_2.cpp (0x800C8E04-0x800C8E14: the in-class OnUpdate2 / GetName emitted weak after
// the __sinit) are this one TU. LanguageSelect_2.cpp includes this file so the tool can check its
// range.
#include "game/LanguageSelect.h"
#include "game/GameLoopInfo.h"
#include "radmath/radmath.hpp"

// TODO(header): pure3d stand-ins (tRefCounted, tEntity, tDrawable, tSprite, tView, tPointCamera,
// inventory, load manager, file stream, context, matrix stack, pddi render context)
extern "C" void fn_8015A4C0(void* object); // tRefCounted::Release

class tRefCounted {
public:
    virtual ~tRefCounted();
    void AddRef() { m_refCount++; }
    int m_refCount; // 0x4
};

class tEntity : public tRefCounted {
public:
    unsigned char m_pad8[0x8];
};

struct tBox {
    rmt::Vector m_min; // 0x0
    rmt::Vector m_max; // 0xC
};

class tDrawable : public tEntity {
public:
    virtual void Display();                // 0xC
    virtual void vf10();
    virtual void vf14();
    virtual void GetBoundingBox(tBox* box); // 0x18
};
class tSprite : public tDrawable {};

struct tColour {
    tColour(int r, int g, int b, int a) : c((a << 24) | (r << 16) | (g << 8) | b) {}
    unsigned int c;
};

class tView : public tRefCounted {
public:
    tView(); // 0x8016443C
    void SetBackgroundColour(tColour c) { m_background = c; }
    unsigned char m_pad8[0x18];
    tColour m_background; // 0x20
    unsigned char m_pad24[0x8];
    int m_unk2C; // 0x2C
    unsigned char m_pad30[0x90];
};
class tPointCamera : public tRefCounted {
public:
    tPointCamera(); // 0x80155774
    unsigned char m_pad8[0x110];
};
extern "C" void fn_80164638(tView* view, tColour colour);              // SetClearColour?
extern "C" void fn_801645CC(tView* view, tPointCamera* camera);        // SetCamera
extern "C" void fn_80155868(tPointCamera* camera, const rmt::Vector& position);
extern "C" void fn_8016474C(tView* view);                              // BeginRender
extern "C" void fn_80164AE8(tView* view);                              // EndRender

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
    virtual void* Find(tSafeEntityCasterBase* caster, unsigned long long uid); // 0xC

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
    tFileStream(const char* name, bool sync);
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
extern "C" void fn_80152598(tLoadManager* manager, tFileStream* file, int unk); // load synchronously
extern "C" tFileHandler* fn_80152A20(tLoadManager* manager, const char* extension);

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
    virtual void SetUnk54(int v); // 0x54
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void SetProjection(float a, float b, float c, float d); // 0x64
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
    virtual void SetZCompare(int mode); // 0xD0
    virtual int GetZCompare();          // 0xD4
    virtual void vfD8();
    virtual void vfDC();
    virtual void SetUnkE0(int v); // 0xE0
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
    virtual void SetUnk138(float v); // 0x138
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
    virtual void Enable(int state);  // 0x16C
    virtual void Disable(int state); // 0x170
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
    virtual void vf34();
    virtual void Translate(float x, float y, float z); // 0x38
};

struct tContextData {
    tInventory* m_inventory;            // 0x0
    tLoadManager* m_loadManager;        // 0x4
    unsigned char m_pad8[0xE4];
    pddiRenderContext* m_renderContext; // 0xEC
};

struct tContext {
    tContextData* m_data; // 0x0
};

extern "C" tContext* fn_801402F0();                             // p3d context accessor
extern "C" tMatrixStack* fn_80143198(tContextData* ctx, int i); // matrix stack accessor
extern "C" void fn_80142F54(tContextData* ctx);                 // BeginFrame
extern "C" void fn_801430DC(tContextData* ctx, int swap);       // EndFrame

inline tContextData* p3dData() {
    tContext* context = fn_801402F0();
    tContextData* data = context->m_data;
    return data;
}
inline pddiRenderContext* p3dPddi() {
    pddiRenderContext* pddi = p3dData()->m_renderContext;
    return pddi;
}
inline pddiRenderContext* p3dPddiD() { return p3dData()->m_renderContext; }
inline tInventory* p3dInventory() {
    tInventory* inventory = p3dData()->m_inventory;
    return inventory;
}
inline tLoadManager* p3dLoadManager() {
    tLoadManager* manager = p3dData()->m_loadManager;
    return manager;
}
inline tMatrixStack* p3dStack() { return fn_80143198(p3dData(), 0); }
// end TODO(header)

// TODO(header): IRadCementLibrary (radcore)
class IRadCementLibrary {
public:
    virtual void vf08();
    virtual void Release(); // 0xC
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void WaitForCompletion(); // 0x24
};
extern "C" void fn_801DA9AC(IRadCementLibrary** library, const char* fileName, int cacheSize,
                            int unk1, int unk2);
// end TODO(header)

extern "C" GameLoop lbl_80269D14;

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

// TODO(header): header-level constants of an unknown header (CGameSettings, TireSFX, CGuiScreenOptions
// have the same ones)
static const unsigned int s_unkFlags[8] = {
    0x1, 0x4, 0x20, 0x40, 0x800, 0x1000, 0x2000, 0x4000,
};
static const char s_unkBuffer[256] = {0};
// end TODO(header)

// The inventory section the flags are loaded into (dtk mislabels it __RTTI__14LanguageSelect).
// @data 0x802A3C70 s_section
static const char* s_section = "LanguageSelect";

template <class T>
inline void tRelease(T*& object) {
    if (object) {
        fn_8015A4C0(object);
        object = 0;
    }
}

// 0x800C8298
LanguageSelect::LanguageSelect() : m_view(0), m_camera(0), m_selection(0), m_done(false), m_time(0) {
    for (int i = 0; i < 5; i++) {
        m_flags[i] = 0;
    }
}

// 0x800C82E0
LanguageSelect::~LanguageSelect() {}

// 0x800C833C
// NONMATCHING: code identical; reloc names only (p3dPddiD call sites pick the accessor slot count)
void LanguageSelect::OnUpdate(FlowServer*, int, unsigned int elapsedMs, unsigned int, unsigned int, int) {
    m_time += elapsedMs;
    if (m_done) {
        lbl_80269D14.ResetState(0x8000, false);
    } else if (m_time > 1000) {
        fn_80142F54(p3dData());
        fn_8016474C(m_view);
        p3dPddi()->Enable(1);
        p3dPddi()->Enable(2);
        p3dPddi()->SetUnkE0(0);
        p3dPddi()->SetUnk54(1);
        p3dPddi()->SetUnk138(1.0f / 127.0f);
        p3dPddiD()->SetZCompare(0);
        p3dPddi()->SetProjection(0.4f, 10.0f, 1.5707f, 1.33f);
        p3dStack()->Push();
        p3dStack()->LoadIdentity();
        p3dStack()->Translate(0.0f, 0.0f, 0.5f);
        tBox box;
        char pad[4]; // frame filler
        m_flags[m_selection]->GetBoundingBox(&box);
        p3dStack()->Translate(-((box.m_max.x - box.m_min.x) / 2.0f),
                              -((box.m_max.y - box.m_min.y) / 2.0f), 0.0f);
        m_flags[m_selection]->Display();
        p3dStack()->Pop();
        p3dPddiD()->Disable(1);
        p3dPddiD()->Disable(2);
        fn_80164AE8(m_view);
        fn_801430DC(p3dData(), 1);
    }
}

// 0x800C861C
void LanguageSelect::OnEnter(FlowServer*, int, unsigned int, unsigned int, int) {}

// 0x800C8620
// NONMATCHING: frame 0x260 vs 0x280; stack offsets only: Find<tSprite> casters 0xC apart vs 8 (FindUID u64 param slot), caller locals 0x1C lower, 4 unexplained bytes above `library` (OnUpdate has the same top gap); code otherwise identical
bool LanguageSelect::OnInput(FlowServer*, int, unsigned int, unsigned int newState, int) {
    if (newState & 0x10000) {
        IRadCementLibrary* library;
        fn_801DA9AC(&library, "loading.rcf", 0, 0, 0);
        library->WaitForCompletion();
        fn_80150090(p3dInventory(), s_section);
        fn_80150674(p3dInventory(), s_section);
        tFileHandler* handler = fn_80152A20(p3dLoadManager(), "png");
        int format = handler->GetFormat();
        handler->SetFormat(2);
        handler->SetFlag(true);

        m_view = new tView;
        m_view->AddRef();
        m_view->SetBackgroundColour(tColour(0, 0, 0, 0xFF));
        fn_80164638(m_view, tColour(0x80, 0x80, 0x80, 0xFF));
        m_view->m_unk2C = 7;
        rmt::Vector position(0.0f, 0.0f, -300.0f);
        m_camera = new tPointCamera;
        m_camera->AddRef();
        fn_80155868(m_camera, position);
        fn_801645CC(m_view, m_camera);

        char english[] = "cflage.png";
        char french[] = "cflagf.png";
        char german[] = "cflagg.png";
        char italian[] = "cflagi.png";
        char spanish[] = "cflags.png";

        tFileStream* file = new tFileStream(english, true);
        file->AddRef();
        fn_80152598(p3dLoadManager(), file, 0);
        file->Release();
        m_flags[0] = p3dInventory()->Find<tSprite>(english);
        m_flags[0]->AddRef();

        file = new tFileStream(french, true);
        file->AddRef();
        fn_80152598(p3dLoadManager(), file, 0);
        file->Release();
        m_flags[1] = p3dInventory()->Find<tSprite>(french);
        m_flags[1]->AddRef();

        file = new tFileStream(german, true);
        file->AddRef();
        fn_80152598(p3dLoadManager(), file, 0);
        file->Release();
        m_flags[2] = p3dInventory()->Find<tSprite>(german);
        m_flags[2]->AddRef();

        file = new tFileStream(italian, true);
        file->AddRef();
        fn_80152598(p3dLoadManager(), file, 0);
        file->Release();
        m_flags[3] = p3dInventory()->Find<tSprite>(italian);
        m_flags[3]->AddRef();

        file = new tFileStream(spanish, true);
        file->AddRef();
        fn_80152598(p3dLoadManager(), file, 0);
        file->Release();
        m_flags[4] = p3dInventory()->Find<tSprite>(spanish);
        m_flags[4]->AddRef();

        handler->SetFormat(format);
        fn_80150754(p3dInventory());
        library->Release();
    }
    return true;
}

// 0x800C8C88
void LanguageSelect::OnLeave(FlowServer*, int, unsigned int oldState, unsigned int, int) {
    if (oldState & 0x10000) {
        if (m_view) {
            fn_8015A4C0(m_view);
            m_view = 0;
        }
        if (m_camera) {
            fn_8015A4C0(m_camera);
            m_camera = 0;
        }
        for (int i = 0; i < 5; i++) {
            if (m_flags[i]) {
                fn_8015A4C0(m_flags[i]);
                m_flags[i] = 0;
            }
        }
        fn_801503B8(p3dInventory(), s_section);
        fn_80150154(p3dInventory(), s_section);
    }
}

// 0x800C8D50
void LanguageSelect::Next() {
    if (m_time >= 1000) {
        m_selection++;
        if (m_selection == 5) {
            m_selection = 0;
        }
    }
}

// 0x800C8D80
void LanguageSelect::Previous() {
    if (m_time >= 1000) {
        if (m_selection == 0) {
            m_selection = 4;
        } else {
            m_selection--;
        }
    }
}

// 0x800C8DB0
void LanguageSelect::Select() {
    if (m_time >= 1000) {
        m_done = true;
    }
}

// 0x800C8DC8
// @rename 0x800C8DC8 __sinit_LanguageSelect_cpp

// (merged from game/LanguageSelect_2.cpp)
// @rename 0x800C8E04 OnUpdate2__14LanguageSelectFP10FlowServeriUiUiUiUii
// @rename 0x800C8E08 GetName__14LanguageSelectFv

// (merged from game/LanguageSelect_2.cpp)
// @rename 0x800C8E04 OnUpdate2__14LanguageSelectFP10FlowServeriUiUiUiUii
// @rename 0x800C8E08 GetName__14LanguageSelectFv
