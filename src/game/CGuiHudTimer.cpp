// The CGuiHudTimer TU: .text 0x8001DEF8-0x8001EBE0, .data 0x802063A0-0x802065C0,
// .sdata 0x802A07E0-0x802A0860.
// UNIT-NOTE: the TU also owns the weak tSafeEntityCaster<tMultiController>::Cast /
// tSafeEntityCaster<Scenegraph::Scenegraph>::Cast instantiations emitted after its __sinit
// (provisional unit pure3d/tSafeEntityCaster_tMultiController_.cpp, 0x8001EB78-0x8001EBE0); their
// vtables (0x802064A8, 0x802064EC) are in this TU's .data. CGuiHudScore uses the same vtables.
#include "game/CGameSettings.h"
#include "game/CGuiHudIcon.h"

extern "C" int sprintf(char* buf, const char* fmt, ...);

// TODO(header): CGuiEntity / CGuiWindow (CGuiWindow is implemented at 0x8004BFA8-0x8004C288)
class CGuiEntity {
public:
    CGuiEntity(CGuiEntity* parent) : m_parent(parent) {}
    virtual ~CGuiEntity() {}
    CGuiEntity* m_parent; // 0x4
};

class CGuiWindow : public CGuiEntity {
public:
    CGuiWindow(int id, CGuiEntity* parent);     // fn_8004BFA8
    virtual ~CGuiWindow();                      // fn_8004C018
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2); // fn_8004C0A0
    virtual void Update() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;

    int m_state;                  // 0x8
    unsigned char m_padC[0x18];   // 0xC
};
extern "C" void fn_8004C288(CGuiWindow* window, void* sequencer);
// end TODO(header)

// TODO(header): Scrooby (front-end library) stand-ins: the objects returned by a page keep a
// pointer to their drawable first and their vtable at +4.
namespace Scrooby {
struct Colour {
    Colour(int r, int g, int b, int a = 255) { m_value = (a << 24) | (r << 16) | (g << 8) | b; }
    unsigned int m_value;
};

class Drawable {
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
    virtual void SetColour(Colour colour); // +0x44
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetVisible(bool visible); // +0x54
};

struct DrawableRef {
    Drawable* m_drawable; // 0x0
};

struct ElementBase {
    DrawableRef* m_ref; // 0x0
};

class Group : public ElementBase {
public:
    virtual void vf08();
};

class Sprite : public ElementBase {
public:
    virtual void SetIndex(int index); // +0x8
};

struct Pure3dObject {
    void* m_object; // 0x0
};
inline void* GetObject(Pure3dObject* p) {
    void* r = p;
    if (p) {
        r = p->m_object;
    }
    return r;
}

class Page : public ElementBase {
public:
    virtual void vf08();
    virtual Sprite* GetSprite(const char* name);         // +0xC
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual Group* vf1C(const char* name);               // +0x1C
    virtual void vf20();
    virtual Pure3dObject* vf24(const char* name);        // +0x24
};

class Screen : public ElementBase {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual Page* GetPage(const char* name); // +0x10
};
} // namespace Scrooby
// end TODO(header)

// TODO(header): pure3d inventory lookup (p3d::find<T>)
class tEntity {
public:
    virtual ~tEntity();
};
class tMultiController : public tFrameController {};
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
struct tInventoryHolder {
    tInventory* m_inventory; // 0x0
};
struct tContext {
    tInventoryHolder* m_unk0; // 0x0
};
extern "C" tContext* fn_801402F0(); // p3d context

template <class T>
inline T* p3dFind(const char* name) {
    return fn_801402F0()->m_unk0->m_inventory->Find<T>(name);
}
// end TODO(header)

// TODO(header): render engine (global lbl_8026A700) / game timer (global lbl_8026A41C)
struct cRenderLayer;
extern "C" int fn_8005EA30(cRenderLayer* layer, IRenderable* renderable, int pass, int priority);
extern "C" void fn_8005EAAC(cRenderLayer* layer, int handle);
struct cRenderEngineView {
    unsigned char m_pad0[0x10];
    cRenderLayer* m_layer; // 0x10
};
extern "C" cRenderEngineView lbl_8026A700;
struct CGameTimerView {
    unsigned char m_pad0[0x5];
    bool m_unk5;   // 0x5
    unsigned char m_pad6[0x2];
    int m_timeMs;  // 0x8
};
extern "C" CGameTimerView lbl_8026A41C;
// end TODO(header)

// TODO(header): GUI sequencer (CGuiSequencerAction unit, 0x80048218-0x80048944)
extern "C" void fn_80048218(void* self, CGuiWindow* window);                    // ctor, size 0x2C
extern "C" void fn_80048474(void* self, void* action);                         // add action
extern "C" void fn_80048758(void* self, void* object, int durationMs, void* sequencer); // ctor, size 0x74
extern "C" void fn_8004891C(void* self, int unk);
extern "C" void fn_80048930(void* self, float from, float to);
// end TODO(header)

extern "C" void fn_8006F3C8(int sound); // play a front-end sound

// Header-level statics seen in many game TUs (each TU has its own copy).
// TODO(header): rmt::Vector (radmath); unknown 8-byte type whose ctor sets its first word to -1
namespace rmt {
class Vector {
public:
    Vector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float x, y, z;
};
}
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id;   // 0x0
};
// end TODO(header)
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2(0.0f, 0.0f, 0.0f);

static float s_iconX = -0.392f;
static float s_iconY = 0.276f;
static float s_iconZ = 0.1f;
static float s_iconScale = 0.008f;
static float s_iconSpeed = 0.67f;

static inline void SetIconPosition(CGuiHudIcon* icon, float x, float y, float z) {
    icon->m_x = x;
    icon->m_y = y;
    icon->m_z = z;
}

// HUD element showing the remaining time (m:ss, or m:ss.cc in some modes) plus an hourglass icon.
// size 0x54
class CGuiHudTimer : public CGuiWindow {
public:
    CGuiHudTimer(Scrooby::Screen* screen, CGuiEntity* parent);
    virtual ~CGuiHudTimer();
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2);
    void fn_8001E260(unsigned int elapsedMs);
    virtual void Update();
    virtual void vf10();
    virtual void vf14();
    void SetTime(int ms);
    static void fn_8001EB0C(int seconds, int durationMs);

    static int s_shownMs;   // lbl_802A8D3C
    static int s_startMs;   // lbl_802A8D40
    static int s_targetMs;  // lbl_802A8D44
    static int s_unk48;     // lbl_802A8D48
    static int s_unk4C;     // lbl_802A8D4C
    static int s_duration;  // lbl_802A8D50
    static int s_elapsed;   // lbl_802A8D54

    Scrooby::Screen* m_screen;   // 0x24
    Scrooby::Sprite* m_digits[8]; // 0x28
    CGuiHudIcon* m_icon;         // 0x48
    int m_iconHandle;            // 0x4C
    bool m_flashing;             // 0x50
};

int CGuiHudTimer::s_shownMs;
int CGuiHudTimer::s_startMs;
int CGuiHudTimer::s_targetMs;
int CGuiHudTimer::s_unk48;
int CGuiHudTimer::s_unk4C;
int CGuiHudTimer::s_duration;
int CGuiHudTimer::s_elapsed;

// 0x8001DEF8
// NONMATCHING: stack layout only. The original frame is 0x1A8 (name buffer at 0x88, casters
// at 0x68/0x64); dead 8-byte inline locals (likely a pure3d tName per find) are missing.
CGuiHudTimer::CGuiHudTimer(Scrooby::Screen* screen, CGuiEntity* parent) : CGuiWindow(0x22, parent) {
    m_screen = screen;
    m_iconHandle = -1;
    m_flashing = false;
    s_shownMs = 0;
    s_startMs = 0;
    s_targetMs = 0;
    s_unk48 = 0;
    s_unk4C = 0;
    s_duration = 0;
    s_elapsed = 0;
    Scrooby::Page* page = m_screen->GetPage("HUD");
    for (int i = 0; i < 8; i++) {
        char name[256];
        m_digits[i] = 0;
        sprintf(name, "timerDigit_%d", i);
        m_digits[i] = page->GetSprite(name);
    }
    Scenegraph::Scenegraph* drawable = p3dFind<Scenegraph::Scenegraph>("hourglassT");
    tMultiController* controller = p3dFind<tMultiController>("hourglassMasterController");
    m_icon = new CGuiHudIcon(drawable, controller);
    m_iconHandle = fn_8005EA30(lbl_8026A700.m_layer, m_icon, 4, 0x13F0);
    SetIconPosition(m_icon, s_iconX, s_iconY, s_iconZ);
    m_icon->m_scale = s_iconScale;
    m_icon->m_speed = s_iconSpeed;
}

// @rename 0x8001E110 __ct__21tSafeEntityCasterBaseFv
inline tSafeEntityCasterBase::tSafeEntityCasterBase() {}

// 0x8001E120
CGuiHudTimer::~CGuiHudTimer() {
    fn_8005EAAC(lbl_8026A700.m_layer, m_iconHandle);
    delete m_icon;
}

// 0x8001E1B8
void CGuiHudTimer::HandleMessage(int message, unsigned int param1, unsigned int param2) {
    int unused; // CW still reserves a stack slot for this dead local
    if (m_state == 2) {
        switch (message) {
        case 0:
            if (lbl_80269DA4.m_unk4 != 3 || lbl_80269DA4.fn_80017A8C(2)) {
                fn_8001E260(param1);
            }
            break;
        }
    }
    CGuiWindow::HandleMessage(message, param1, param2);
}

// 0x8001E260
void CGuiHudTimer::fn_8001E260(unsigned int elapsedMs) {
    int t;
    if (s_shownMs < s_targetMs) {
        s_elapsed += elapsedMs;
        float delta = ((float)s_elapsed / (float)s_duration) * (float)(s_targetMs - s_startMs);
        t = (int)(s_startMs + delta);
        if (t > s_targetMs) {
            t = s_targetMs;
        }
        SetTime(t);
        s_shownMs = t;
    } else {
        s_targetMs = 0;
        int unused1; // dead locals: CW still reserves stack slots for them
        int unused2;
        int now = lbl_8026A41C.m_timeMs;
        if (s_shownMs != now) {
            SetTime(now);
            s_shownMs = now;
        }
    }
    if (m_icon) {
        m_icon->Update(elapsedMs);
    }
}

// 0x8001E3A4
// NONMATCHING: stack layout only (the SetColour argument copy is at 0x18, ours 0x10).
void CGuiHudTimer::Update() {
    Scrooby::Page* page = m_screen->GetPage("HUD");
    if (lbl_80269DA4.m_unk4 != 3 || lbl_80269DA4.fn_80017A8C(2)) {
        Scrooby::Colour colour = Scrooby::Colour(248, 195, 32);
        for (int i = 0; i < 8; i++) {
            m_digits[i]->m_ref->m_drawable->SetColour(colour);
        }
        s_shownMs = lbl_8026A41C.m_timeMs;
        SetTime(s_shownMs);
    } else {
        m_screen->GetPage("HUD")->vf1C("grpTimer")->m_ref->m_drawable->SetVisible(false);
        m_icon->m_visible = false;
    }
    Scrooby::Pure3dObject* fader = page->vf24("plyFader");
    void* object = GetObject(fader);
    void* sequencer = operator new(0x2C);
    if (sequencer) {
        fn_80048218(sequencer, this);
    }
    void* mem = operator new(0x74);
    if (mem) {
        fn_80048758(mem, object, 1500, sequencer);
    }
    void* action = mem;
    fn_80048930(action, 1.0f, 0.0f);
    fn_8004891C(action, 0);
    fn_80048474(sequencer, action);
    fn_8004C288(this, sequencer);
}

// 0x8001E580
void CGuiHudTimer::vf10() {
    if (lbl_80269DA4.fn_80017A8C(2)) {
        lbl_8026A41C.m_unk5 = false;
    }
}

// 0x8001E5C4
void CGuiHudTimer::vf14() {}

// 0x8001E5C8
void CGuiHudTimer::SetTime(int ms) {
    bool hundredths = lbl_80269DA4.fn_80017A8C(2);
    if (ms >= 3600000) {
        ms = 3599999;
    }
    int secs = ms / 1000;
    int mins = secs / 60;
    int digits[8];
    int n = 0;
    int unused1; // dead locals: CW still reserves stack slots for them
    int unused2;
    if (mins >= 10) {
        digits[n++] = mins / 10;
    }
    if (mins > 0 || hundredths) {
        digits[n++] = mins % 10;
    }
    digits[n++] = 10;
    if (secs >= 10 || hundredths) {
        digits[n++] = (secs % 60) / 10;
    }
    digits[n++] = secs % 10;
    if (hundredths) {
        digits[n++] = 11;
        digits[n++] = (ms / 100) % 10;
        digits[n++] = (ms / 10) % 10;
    }
    for (; n < 8; n++) {
        digits[n] = -1;
    }
    for (int i = 0; i < 8; i++) {
        if (digits[i] == -1) {
            m_digits[i]->m_ref->m_drawable->SetVisible(false);
        } else {
            m_digits[i]->SetIndex(digits[i]);
            m_digits[i]->m_ref->m_drawable->SetVisible(true);
        }
    }

    bool flash = false;
    if (ms < 11000 && ms > 5999) {
        int frac = ms % 1000;
        if (frac > 900 || (frac < 500 && frac > 400)) {
            flash = true;
        }
    } else if (ms < 6000 && ms > 2999) {
        int frac = ms % 1000;
        if (frac > 900 || (frac < 666 && frac > 566) || (frac < 333 && frac > 233)) {
            flash = true;
        }
    } else if (ms < 3000 && ms > 150) {
        int frac = ms % 1000;
        if (frac > 900 || (frac < 750 && frac > 650) || (frac < 500 && frac > 400) ||
            (frac < 250 && frac > 150)) {
            flash = true;
        }
    } else if (ms < 150) {
        flash = true;
    }
    if (lbl_80269DA4.fn_80017A8C(2)) {
        flash = false;
    }
    if (flash != m_flashing) {
        if (flash == true) {
            m_flashing = true;
            Scrooby::Colour red(255, 0, 0);
            for (int i = 0; i < 8; i++) {
                m_digits[i]->m_ref->m_drawable->SetColour(red);
            }
            fn_8006F3C8(0x2D);
        } else {
            m_flashing = false;
            Scrooby::Colour normal(248, 195, 32);
            for (int i = 0; i < 8; i++) {
                m_digits[i]->m_ref->m_drawable->SetColour(normal);
            }
        }
    }
}

// 0x8001EB0C
// NONMATCHING: register allocation only (original keeps 0 in r0 and s_startMs in r5,
// computing the target into r3).
void CGuiHudTimer::fn_8001EB0C(int seconds, int durationMs) {
    int ms = seconds * 1000;
    s_unk4C = 0;
    s_startMs = s_shownMs;
    s_unk48 = s_shownMs;
    ms += s_startMs;
    s_targetMs = ms;
    s_elapsed = 0;
    s_duration = durationMs;
}

// 0x8001EB3C
// (the __sinit: header-level statics above)
