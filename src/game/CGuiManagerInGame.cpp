// The CGuiManagerInGame TU: .text 0x80020650-0x80020EB0, .data 0x80206A58-0x80206B40,
// .sdata 0x802A09E0-0x802A09F0. It has no __sinit; 0x80020EA8 is the GotoScreenCallback thunk.
#include "game/CGuiManagerInGame.h"
#include "game/CGameSettings.h"

// Windows created by Populate (constructors in other units, all (Screen*, CGuiEntity* parent)),
// in order: fn_8002A1B0 size 0x58, fn_8002740C size 0x28, fn_8001DEF8 CGuiHudTimer, size 0x54, fn_8001EBE0 size 0x48, fn_8001D834 size 0x44, fn_80025618 size 0x70, fn_80027A98 size 0x30, fn_80029990 size 0x38, fn_80022DA0 CGuiOverlayAvoidCounter, fn_800239FC CGuiOverlayCollisionCounter, fn_80029438 size 0x28, fn_80028B74 size 0x2C, fn_80028444 size 0x2C, fn_800235A0 CGuiOverlayBurnsBonus, fn_80027FF8 size 0x28, fn_800262A4 size 0x64, fn_8001BF74 CGuiHudCtf, size 0xA0, fn_80024204 size 0x88, fn_80024FFC size 0x48

// Stand-in for the window classes built here (their constructors live in other units).
template <int Size, int Tag>
class InGameWindow : public CGuiWindow {
public:
    InGameWindow(Scrooby::Screen* screen, CGuiEntity* parent);
    virtual void HandleMessage(int message, int param1, int param2);
    unsigned char m_pad[Size - sizeof(CGuiWindow)];
};

// A `new` expression stored in a local before AddWindow gives the original argument order.
#define ADD_WINDOW(size, ctor) window = new InGameWindow<size, __LINE__>(screen, this); AddWindow(window)

// TODO(header): sr::CArray element accessor (not in the shared CGuiManager.h stand-in; the
// inlined call is what gives the original's frame size and add+lwz element loads)
template <class T> inline T& ArrayAt(sr::CArray<T>& a, int i) { return a.m_data[i]; }
template <class T> inline int ArrayCount(sr::CArray<T>& a) { return a.m_count; }
// end TODO(header)

// 0x80020650
CGuiManagerInGame::CGuiManagerInGame(Scrooby::Project* project, CGuiManagerUnk24* unk, CGuiEntity* parent)
    : CGuiManager(project, unk, parent), m_active(0) {}

// 0x8002069C
CGuiManagerInGame::~CGuiManagerInGame() {}

// 0x80020708
void CGuiManagerInGame::Populate() {
    Scrooby::Screen* screen;
    CGuiWindow* window;

    if (lbl_80269DA4.fn_8001825C() == 1) {
        screen = m_project->GetScreen("ingame");
    } else {
        screen = m_project->GetScreen("ctfgame");
    }
    ADD_WINDOW(0x58, fn_8002A1B0);
    ADD_WINDOW(0x28, fn_8002740C);
    if (lbl_80269DA4.fn_8001825C() == 1) {
        ADD_WINDOW(0x54, fn_8001DEF8);
        ADD_WINDOW(0x48, fn_8001EBE0);
        ADD_WINDOW(0x44, fn_8001D834);
        ADD_WINDOW(0x70, fn_80025618);
        ADD_WINDOW(0x30, fn_80027A98);
        ADD_WINDOW(0x38, fn_80029990);
        ADD_WINDOW(0x54, fn_80022DA0);
        ADD_WINDOW(0x54, fn_800239FC);
        ADD_WINDOW(0x28, fn_80029438);
        ADD_WINDOW(0x2C, fn_80028B74);
        ADD_WINDOW(0x2C, fn_80028444);
        ADD_WINDOW(0x28, fn_800235A0);
        ADD_WINDOW(0x28, fn_80027FF8);
        ADD_WINDOW(0x64, fn_800262A4);
    } else {
        ADD_WINDOW(0xA0, fn_8001BF74);
        ADD_WINDOW(0x88, fn_80024204);
        ADD_WINDOW(0x48, fn_80024FFC);
    }
}

// 0x80020AF0
void CGuiManagerInGame::HandleMessage(int message, int param1, int param2) {
    switch (message) {
    case 0x16:
        if (lbl_80269DA4.fn_8001825C() == 1) {
            m_project->GotoScreen("ingame", this);
        } else {
            m_project->GotoScreen("ctfgame", this);
        }
        break;
    case 0x1F: {
        CGuiWindow* window = FindWindow(param1);
        if (window) {
            window->HandleMessage(0x21, 0, 0);
        }
        break;
    }
    case 0x20: {
        CGuiWindow* window = FindWindow(param1);
        if (window) {
            window->HandleMessage(0x22, 0, 0);
        }
        break;
    }
    case 0x17:
        for (int i = 0; i < ArrayCount(m_windows); i++) {
            ArrayAt(m_windows, i)->HandleMessage(0x24, 0, 0);
        }
        FindWindow(0x26)->HandleMessage(0x21, 0, 0);
        break;
    case 0x18:
        for (int i = 0; i < ArrayCount(m_windows); i++) {
            ArrayAt(m_windows, i)->HandleMessage(0x25, 0, 0);
        }
        FindWindow(0x26)->HandleMessage(0x22, 0, 0);
        break;
    case 0x1A:
        m_parent->HandleMessage(0x1C, 0, 0);
        break;
    case 0x28:
        m_parent->HandleMessage(0x1D, 0, 0);
        break;
    default:
        if (m_active == 1) {
            for (int i = 0; i < ArrayCount(m_windows); i++) {
                ArrayAt(m_windows, i)->HandleMessage(message, param1, param2);
            }
        }
        break;
    }
}

// 0x80020DA0
void CGuiManagerInGame::OnGotoScreenComplete() {
    if (m_unk24) {
        m_unk24->vf08(1);
    }
    m_active = 1;
    if (lbl_80269DA4.fn_8001825C() == 1) {
        FindWindow(0x22)->HandleMessage(0x21, 0, 0);
        FindWindow(0x23)->HandleMessage(0x21, 0, 0);
        FindWindow(0x25)->HandleMessage(0x21, 0, 0);
    } else {
        FindWindow(0x24)->HandleMessage(0x21, 0, 0);
    }
}

// GotoScreenCallback thunk of OnGotoScreenComplete, emitted by the compiler:
// @rename 0x80020EA8 @8@OnGotoScreenComplete__17CGuiManagerInGameFv
