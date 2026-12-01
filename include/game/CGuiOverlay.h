#ifndef GAME_CGUIOVERLAY_H
#define GAME_CGUIOVERLAY_H

// TODO(header): CGuiEntity (implemented in the CGuiHudCtf unit: ctor 0x8001BF0C, dtor 0x8001BF20)
#ifndef GAME_CGUIENTITY_TODO_GUI2
#define GAME_CGUIENTITY_TODO_GUI2
class CGuiEntity {
public:
    CGuiEntity(CGuiEntity* parent);
    virtual ~CGuiEntity();
    CGuiEntity* m_parent; // 0x4
};
#endif
// end TODO(header)

// TODO(header): CGuiWindow (implemented at 0x8004BFA8-0x8004C2D0, CNis unit)
// vtable: { dtor, HandleMessage, 3 pure virtuals }
#ifndef GAME_CGUIWINDOW_TODO_GUI2
#define GAME_CGUIWINDOW_TODO_GUI2
class CGuiSequencer;
class CGuiWindow : public CGuiEntity {
public:
    CGuiWindow(int id, CGuiEntity* parent);                                             // 0x8004BFA8
    virtual ~CGuiWindow();                                                              // 0x8004C018
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2); // 0x8004C0A0
    virtual void Reset() = 0; // +0x10
    virtual void Show() = 0;  // +0x14
    virtual void Hide() = 0;  // +0x18

    void AddSequencer(CGuiSequencer* sequencer); // 0x8004C288

    int m_state;                // 0x8
    unsigned char m_padC[0x14]; // 0xC (0x10: sr::CArray<CGuiSequencer*>)
    int m_id;                   // 0x20
};
#endif
// end TODO(header)

// TODO(header): Scrooby (front-end library) stand-ins; only the slots used by the overlays.
// Page elements use virtual inheritance: word 0 is the virtual-base pointer and the element's
// own vtable pointer is at +4 (Group and Text reach Drawable in two hops, Layer and Page in one).
#ifndef SCROOBY_OVERLAY_TODO_GUI2
#define SCROOBY_OVERLAY_TODO_GUI2
namespace Scrooby {
class Drawable {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void ResetTransform(); // +0x24 (meaning guessed)
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void SetAlpha(float alpha); // +0x40 (meaning guessed)
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetVisible(bool visible); // +0x54
};

class BoundedDrawable : public virtual Drawable {
public:
    virtual void bvf08();
};

class Text : public virtual BoundedDrawable {
public:
    virtual void tvf08();
    virtual void tvf0C();
    virtual void tvf10();
    virtual void tvf14();
    virtual void tvf18();
    virtual void tvf1C();
    virtual void tvf20();
    virtual void tvf24();
    virtual void SetString(int index, const char* str); // +0x28
    virtual void SetColour(int r, int g, int b); // +0x2C
};

class Group : public virtual BoundedDrawable {
public:
    virtual void gvf08();
};

class Layer : public virtual Drawable {
public:
    virtual void lvf08();
};

class PageBase {};

class Page : public virtual Drawable {
public:
    virtual void pvf08();
    virtual void pvf0C();
    virtual void pvf10();
    virtual Text* GetText(const char* name);   // +0x14
    virtual void pvf18();
    virtual Group* GetGroup(const char* name); // +0x1C
    virtual void pvf20();
    virtual void pvf24();
    virtual void pvf28();
    virtual void pvf2C();
    virtual void pvf30();
    virtual void pvf34();
    virtual void pvf38();
    virtual void pvf3C();
    virtual Layer* GetLayer(const char* name); // +0x40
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

// TODO(header): GUI sequencer (0x80048218-0x80048938): timed steps acting on a drawable
#ifndef GAME_CGUISEQUENCER_TODO_GUI2
#define GAME_CGUISEQUENCER_TODO_GUI2
class CGuiSequencerStep;
class CGuiSequencer {
public:
    CGuiSequencer(CGuiWindow* owner); // 0x80048218
    void AddStep(CGuiSequencerStep* step); // 0x80048474

    unsigned char m_pad0[0x20];
    int m_unk20; // 0x20
    int m_unk24; // 0x24
    unsigned char m_pad28[4];
};

class CGuiSequencerStep {
public:
    CGuiSequencerStep(Scrooby::Drawable* drawable, int duration, CGuiSequencer* sequencer); // 0x80048758
    void SetVisible(bool visible); // 0x8004891C

    unsigned char m_pad0[0x74];
};
#endif
// end TODO(header)

// TODO(header): TripManager (lbl_8026A434); only the fields read by the overlays
#ifndef GAME_TRIPMANAGER_TODO_GUI2
#define GAME_TRIPMANAGER_TODO_GUI2
class TripManager {
public:
    int GetGoalCount() const { return m_goalCount; }
    int GetGoalTarget() const { return m_goalTarget; }
    int GetUnk28() const { return m_unk28; }
    unsigned int fn_8009A1BC(); // 0x8009A1BC

    unsigned char m_pad0[0x28];
    int m_unk28;          // 0x28
    unsigned char m_pad2C[0x1C];
    int m_goalCount;      // 0x48 (avoided objects / collisions so far)
    int m_goalTarget;     // 0x4C
    unsigned char m_pad50[0x34];
};
extern TripManager lbl_8026A434;
extern "C" void fn_80085F78(float seconds); // takes 2.0f when a time bonus is granted
#endif
// end TODO(header)

// TODO(header): game timer (lbl_8026A41C) and text bible (lbl_8027ADAC)
#ifndef GAME_GLOBALS_OVERLAY_TODO_GUI2
#define GAME_GLOBALS_OVERLAY_TODO_GUI2
struct CGameTimerView {
    unsigned char m_pad0[0x8];
    int m_timeMs; // 0x8
    unsigned char m_padC[0xC];
};
extern "C" CGameTimerView lbl_8026A41C;

struct TextBible;
extern "C" const char* fn_800C91C0(TextBible* bible, int id);
struct TextBible {
    const char* GetString(int id) { return fn_800C91C0(this, id); }
    unsigned char m_pad[0x100]; // real size 4; padded to keep it out of .sbss addressing
};
extern "C" TextBible lbl_8027ADAC;
#endif
// end TODO(header)

// A window drawn over the in-game screen. size 0x28
class CGuiOverlay : public CGuiWindow {
public:
    CGuiOverlay(Scrooby::Screen* screen, CGuiEntity* parent, int id);
    virtual ~CGuiOverlay();
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2);

    Scrooby::Screen* m_screen; // 0x24
};

#endif
