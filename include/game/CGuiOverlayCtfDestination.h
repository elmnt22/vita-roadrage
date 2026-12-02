#ifndef GAME_CGUIOVERLAYCTFDESTINATION_H
#define GAME_CGUIOVERLAYCTFDESTINATION_H

// The TODO(header) blocks below are shared by the CGuiOverlay* headers of this group
// (CtfDestination, CtfGameOver, Destination, MissionOver, OnePlayerCountdown, OnePlayerGameOver).
#include "game/CGameSettings.h"
#include "game/EventListener.h"

extern "C" EventManager lbl_80269D84;

// TODO(header): rmt::Vector (radmath)
#include "radmath/radmath.hpp"
// end TODO(header)

// TODO(header): CGuiEntity (implemented in the CGuiHudCtf unit: ctor 0x8001BF0C, dtor 0x8001BF20)
#ifndef GAME_CGUIENTITY_TODO_GUI2
#define GAME_CGUIENTITY_TODO_GUI2
class CGuiEntity {
public:
    CGuiEntity(CGuiEntity* parent);
    virtual ~CGuiEntity();
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2); // +0xC
    CGuiEntity* m_parent; // 0x4
};
#endif
// end TODO(header)

// TODO(header): front-end flow state (lbl_8026A1E4); only the field written by the overlays
#ifndef GAME_GUIFLOW_TODO_OVL
#define GAME_GUIFLOW_TODO_OVL
struct GuiFlowView {
    unsigned char m_pad0[0x54];
    int m_nextScreen; // 0x54
};
extern "C" GuiFlowView lbl_8026A1E4;
#endif
// end TODO(header)

// The Scrooby / sequencer stand-ins in game/CGuiOverlay.h lack some of the slots these overlays
// use, so this file provides fuller versions under the same guards (included first).
// TODO(header): Scrooby (front-end library) stand-ins. Page elements use virtual inheritance:
// word 0 is the virtual-base pointer and the element's own vtable pointer is at +4 (Group, Text
// and Sprite reach Drawable in two hops, Layer, Polygon and Page in one).
#ifndef SCROOBY_OVERLAY_TODO_GUI2
#define SCROOBY_OVERLAY_TODO_GUI2
#ifndef PURE3D_TCOLOUR_TODO_GUI2
#define PURE3D_TCOLOUR_TODO_GUI2
struct tColour {
    tColour() {}
    tColour(int r, int g, int b, int a = 255) { c = (a << 24) | (r << 16) | (g << 8) | b; }
    unsigned int c;
};
#endif
namespace Scrooby {
class Drawable {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void GetBounds(int& x1, int& y1, int& x2, int& y2); // +0x18
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void SetAlpha(float alpha);    // +0x40
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetVisible(bool visible); // +0x54
    virtual void Translate(int x, int y);  // +0x58
};

class BoundedDrawable : public virtual Drawable {
public:
    virtual void bvf08();
};

class Text : public virtual BoundedDrawable {
public:
    virtual void tvf08();
    virtual void SetColour(tColour colour);               // +0xC
    virtual void tvf10();
    virtual void tvf14();
    virtual void tvf18(bool unk);                         // +0x18
    virtual void tvf1C();
    virtual void tvf20();
    virtual void tvf24();
    virtual void SetString(int index, const char* str);   // +0x28
    virtual void SetShadow(int unk1, int unk2, int unk3); // +0x2C (meaning unknown)
};

class Sprite : public virtual BoundedDrawable {
public:
    virtual void svf08();
};

class Group : public virtual BoundedDrawable {
public:
    virtual void gvf08();
};

class Layer : public virtual Drawable {
public:
    virtual void lvf08();
};

class Polygon : public virtual Drawable {
public:
    virtual void yvf08();
};

class PageBase {};

class Page : public virtual Drawable {
public:
    virtual void pvf08();
    virtual Sprite* GetSprite(const char* name);   // +0xC
    virtual void pvf10();
    virtual Text* GetText(const char* name);       // +0x14
    virtual void pvf18();
    virtual Group* GetGroup(const char* name);     // +0x1C
    virtual void pvf20();
    virtual Polygon* GetPolygon(const char* name); // +0x24
    virtual void pvf28();
    virtual void pvf2C();
    virtual void pvf30();
    virtual void pvf34();
    virtual void pvf38();
    virtual void pvf3C();
    virtual Layer* GetLayer(const char* name);     // +0x40
};

class Screen : public virtual PageBase {
public:
    virtual void svf08();
    virtual void svf0C();
    virtual Page* GetPage(const char* name); // +0x10
};
} // namespace Scrooby
#endif
// end TODO(header)

// TODO(header): GUI sequencer (CGuiSequencerAction unit, 0x80048218-0x80048E68)
#ifndef GAME_CGUISEQUENCER_TODO_GUI2
#define GAME_CGUISEQUENCER_TODO_GUI2
class CGuiWindow;
class IGuiSequencerCallback {
public:
    virtual void OnUpdate(float t) = 0; // slot 0
    virtual void OnComplete() = 0;      // slot 1
};

class CGuiSequencerStep;
class CGuiSequencer {
public:
    CGuiSequencer(CGuiWindow* owner);      // 0x80048218
    void AddStep(CGuiSequencerStep* step); // 0x80048474

    unsigned char m_pad0[0x20];
    int m_unk20; // 0x20
    int m_unk24; // 0x24
    unsigned char m_pad28[4];
};

class CGuiSequencerStep {
public:
    CGuiSequencerStep(Scrooby::Drawable* drawable, int duration, CGuiSequencer* sequencer); // 0x80048758
    void Move(int x0, int y0, int x1, int y1);                      // 0x800488A4
    void fn_800488E4(float a, float b, float c, float d);           // 0x800488E4
    void SetVisible(bool visible);                                  // 0x8004891C
    void Fade(float from, float to);                                // 0x80048930
    void fn_80048948(int unk);                                      // 0x80048948
    void SetCallback(IGuiSequencerCallback* callback);              // 0x80048970

    unsigned char m_pad0[0x74];
};
#endif
// end TODO(header)

// game/CGuiOverlay.h's GAME_GLOBALS_OVERLAY_TODO_GUI2 block holds a TextBible stand-in (and the
// game timer view, unused here): skip it and take the real TextBible header.
#include "game/TextBible.h"
#ifndef GAME_GLOBALS_OVERLAY_TODO_GUI2
#define GAME_GLOBALS_OVERLAY_TODO_GUI2
#endif
#include "game/CGuiOverlay.h"

// TODO(header): CGuiOverlayCtfGameOver.cpp and CGuiOverlayDestination.cpp (which include this
// header) still call TextBible::GetString / GetDestinationName by address; drop these once they
// call lbl_8027ADAC.GetString(...) / GetDestinationName(...).
extern "C" const char* fn_800C91C0(TextBible* bible, int id); // TextBible::GetString
extern "C" const char* fn_800C9288(TextBible* bible, int id); // TextBible::GetDestinationName
// end TODO(header)

extern "C" int sprintf(char* buf, const char* fmt, ...);

// TODO(header): sound wrapper (CSoundWrapper_2 unit); plays a front-end sound
extern "C" void fn_8006F3C8(int sound);
// end TODO(header)


// TODO(header): pure3d (tRefCounted/tEntity/tDrawable/tSprite, inventory, load manager, context)
class tRefCounted {
public:
    virtual ~tRefCounted();
    int m_refCount; // 0x4
};
class tEntity : public tRefCounted {
public:
    unsigned char m_pad8[0x8];
};
class tDrawable : public tEntity {
public:
    virtual void Display();
};
class tSprite : public tDrawable {};

class tSafeEntityCasterBase {
public:
    tSafeEntityCasterBase() {}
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
extern "C" void fn_80150090(tInventory* inventory, const char* section); // add section
extern "C" void fn_80150154(tInventory* inventory, const char* section); // delete section
extern "C" void fn_801503B8(tInventory* inventory, const char* section); // remove section elements
extern "C" void fn_80150674(tInventory* inventory, const char* section); // push section
extern "C" void fn_80150754(tInventory* inventory);                      // pop section

class tFile {
public:
    tFile(const char* name, bool sync); // 0x801482F0
    unsigned char m_pad0[0x74];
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
    virtual void SetFormat(int format) = 0; // +0x2C
    virtual int GetFormat() = 0;            // +0x30
    virtual void SetFlag(bool flag) = 0;    // +0x34
};

class tLoadManager {
public:
    class AsyncDone {
    public:
        virtual void Done(int status) = 0;
    };
};
extern "C" void fn_80152708(tLoadManager* manager, tFile* file, const char* section,
                            tLoadManager::AsyncDone* done, int, int);
extern "C" tFileHandler* fn_80152A20(tLoadManager* manager, const char* extension);

class tContextUnkEC {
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
    virtual void fn_0x17C() = 0;
};

struct tContext {
    tInventory* m_inventory;     // 0x0
    tLoadManager* m_loadManager; // 0x4
    unsigned char m_pad8[0xE4];  // 0x8
    tContextUnkEC* m_unkEC;      // 0xEC
};
extern "C" tContext** fn_801402F0();

template <class T>
inline T* p3dFind(const char* name) {
    return (*fn_801402F0())->m_inventory->Find<T>(name);
}
// end TODO(header)

// TODO(header): IRenderable / CGuiSprite (CGuiSprite unit, 0x800496CC-0x80049A0C)
#ifndef GAME_IRENDERABLE_DECLARED
#define GAME_IRENDERABLE_DECLARED
class IRenderable {
public:
    virtual ~IRenderable() {}
    virtual void Display() = 0;
};
#endif
class CGuiSprite;
extern "C" void fn_80049790(CGuiSprite* self, tSprite* sprite); // set the sprite (AddRef)
extern "C" void fn_800497EC(CGuiSprite* self);                  // release the sprite
class CGuiSprite : public IRenderable {
public:
    CGuiSprite();          // 0x800496CC
    virtual ~CGuiSprite(); // 0x80049710
    virtual void Display();
    void SetSprite(tSprite* sprite) { fn_80049790(this, sprite); }
    void ReleaseSprite() { fn_800497EC(this); }

    tSprite* m_sprite; // 0x4
    bool m_visible;    // 0x8
};
// end TODO(header)

// TODO(header): render engine (global lbl_8026A700)
struct cRenderLayer;
extern "C" int fn_8005EA30(cRenderLayer* layer, IRenderable* renderable, int pass, int priority);
extern "C" void fn_8005EAAC(cRenderLayer* layer, int handle);
struct cRenderEngineView {
    unsigned char m_pad0[0x10];
    cRenderLayer* m_layer;      // 0x10
    unsigned char m_pad14[0xF8];
    int m_width;                // 0x10C
    int m_height;               // 0x110
};
extern "C" cRenderEngineView lbl_8026A700;
// end TODO(header)

// TODO(header): CTF game manager (lbl_8026A4B8); only the fields read by the overlays
#ifndef GAME_CTFMANAGER_TODO_OVL
#define GAME_CTFMANAGER_TODO_OVL
struct CtfFlagView {
    unsigned char m_pad0[0x10];
    int m_unk10; // 0x10 (destination id)
};
struct CtfManagerView {
    unsigned char m_pad0[0x30];
    int m_scores[2];          // 0x30
    bool m_unk38;             // 0x38
    unsigned char m_pad39[7];
    int m_flagCarrier;        // 0x40
    unsigned char m_pad44[4];
    CtfFlagView* m_flag;      // 0x48
};
extern "C" CtfManagerView lbl_8026A4B8;
#endif
// end TODO(header)

// "Capture the flag" destination overlay (page "CtfDest"): slides in a frame showing the
// destination's name and a picture loaded on demand ("<id>.1.png", section "Dest").
// size 0x88
class CGuiOverlayCtfDestination : public CGuiOverlay,
                                  public EventListener,
                                  public tLoadManager::AsyncDone,
                                  public IGuiSequencerCallback {
public:
    CGuiOverlayCtfDestination(Scrooby::Screen* screen, CGuiEntity* parent);
    virtual ~CGuiOverlayCtfDestination();
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2);
    virtual void Reset();
    virtual void Show();
    virtual void Hide();
    virtual void HandleEvent(int id, void* data, unsigned int userData);
    virtual void Done(int status);
    virtual void OnComplete();
    virtual void OnUpdate(float t);
    void LoadPicture();

    Scrooby::Text* m_name;            // 0x38
    Scrooby::Text* m_nameShadow;      // 0x3C
    Scrooby::Text* m_name2;           // 0x40
    Scrooby::Text* m_nameShadow2;     // 0x44
    Scrooby::Group* m_frame;          // 0x48
    Scrooby::Polygon* m_placeholder;  // 0x4C
    float m_startX;                   // 0x50
    float m_endX;                     // 0x54
    float m_startY;                   // 0x58
    float m_endY;                     // 0x5C
    CGuiSprite m_picture;             // 0x60 (its m_visible, 0x68, is toggled directly)
    float m_x;                        // 0x6C
    float m_y;                        // 0x70
    int m_renderHandle;               // 0x74
    unsigned long long m_pictureUID;  // 0x78
    int m_loadState;                  // 0x80 (0 idle, 1 loading, 2 loaded)
};

#endif
