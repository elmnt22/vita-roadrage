// UNIT-NOTE: the real TU (CGuiPauseMenu.cpp in the original) runs .text 0x8002A1B0-0x8002CCF4 and
// .data 0x80207F18-0x80208368: this unit (CGuiPauseMenu + the CGuiPMMainMenu ctor), then the
// provisional units CGuiPMMainMenu.cpp (rest of the submenus, 0x8002AE28-0x8002CC6C),
// CGuiPauseMenu_2.cpp (the EventListener-in-CGuiPauseMenu thunks @36@HandleEvent 0x8002CC6C and
// @36@__dt__ 0x8002CC74), CGuiPMControllerUnplugged.cpp / CGuiPMSubMenu.cpp / ... (the weak
// inline submenu functions, 0x8002CC7C-0x8002CCF4). No __sinit.
#include "game/CGuiPauseMenu.h"
#include "game/CGuiMenuStatic.h"
#include "game/CGameSettings.h"
#include "game/GameLoopInfo.h"

// TODO(header): Scrooby stand-ins with the slots used here (layouts as in CGuiOverlay.h)
#ifndef SCROOBY_PAUSEMENU_TODO_GUI3
#define SCROOBY_PAUSEMENU_TODO_GUI3
namespace Scrooby {
class Sprite : public virtual BoundedDrawable {
public:
    virtual void SetIndex(int index); // +0x8
};
class TextC : public virtual BoundedDrawable {
public:
    virtual void tvf08();
    virtual void SetColour(tColour colour); // +0xC
};
class PageS : public virtual Drawable {
public:
    virtual void pvf08();
    virtual Sprite* GetSprite(const char* name); // +0xC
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
} // namespace Scrooby
#endif
// end TODO(header)

// TODO(header): globals and helpers used here
extern "C" EventManager lbl_80269D84;
extern "C" GameLoop lbl_80269D14;
extern "C" void fn_8006F3C8(int sound);         // play a front-end sound
extern "C" void fn_8004C2D0(CGuiWindow* window); // CGuiWindow (0x8004C2D0, after AddSequencer)
// end TODO(header)

struct CGuiPMColour : public tColour {
    CGuiPMColour(unsigned int argb) { c = argb; }
};

static const int kPauseMenuId = 0x26;

// 0x8002A1B0
CGuiPauseMenu::CGuiPauseMenu(Scrooby::Screen* project, CGuiEntity* parent)
    : CGuiWindow(kPauseMenuId, parent) {
    m_project = project;
    m_menuTitles = 0;
    m_accept = 0;
    m_back = 0;
    m_acceptBack = 0;
    m_plugged[0] = true;
    m_plugged[1] = true;
    m_unplugged = new CGuiPMControllerUnplugged(this);
    m_mainMenu = new CGuiPMMainMenu(this);
    m_soundSettings = new CGuiPMSoundSettings(this);
    m_confirmation = new CGuiPMConfirmation(this);
    Scrooby::PageS* page = (Scrooby::PageS*)m_project->GetPage("PauzMenu");
    int unused[2]; // unknown 8 bytes of locals (the frame size needs them)
    m_menuTitles = page->GetSprite("msptMenuTitles");
    m_accept = page->GetGroup("grpAccept");
    m_back = page->GetGroup("grpBack");
    m_acceptBack = page->GetGroup("grpAcceptBack");
    page->SetVisible(false);
    lbl_80269D84.AddListener(this, 0x3E, 0);
    lbl_80269D84.AddListener(this, 0x3D, 0);
}

// 0x8002A3C0
CGuiPauseMenu::~CGuiPauseMenu() {
    delete m_unplugged;
    delete m_mainMenu;
    delete m_soundSettings;
    delete m_confirmation;
    lbl_80269D84.RemoveListener(this, 0x3E);
    lbl_80269D84.RemoveListener(this, 0x3D);
}

// 0x8002A4F8
void CGuiPauseMenu::HandleEvent(int id, void* data, unsigned int userData) {
    switch (id) {
    case 0x3E:
        for (int i = 0; i < 2; i++) {
            if (lbl_80269DA4.fn_80017948(i) == (int)data) {
                m_plugged[i] = false;
                lbl_80269D14.m_unk58 = i;
                SetSubMenu(kUnplugged, 0);
            }
        }
        break;
    case 0x3D: {
        bool allPlugged = true;
        for (int i = 0; i < 2; i++) {
            if (lbl_80269DA4.fn_80017948(i) == (int)data) {
                m_plugged[i] = true;
            }
            if (!m_plugged[i]) {
                lbl_80269D14.m_unk58 = i;
                allPlugged = false;
            }
        }
        if (allPlugged == true) {
            SetSubMenu(kMainMenu, 0);
        } else {
            SetSubMenu(kUnplugged, 0);
        }
        break;
    }
    }
}

// 0x8002A620
void CGuiPauseMenu::HandleMessage(int message, unsigned int param1, unsigned int param2) {
    if (message > 1 && message < 0x10) {
        int player = lbl_80269D14.m_unk58;
        if ((int)param1 != lbl_80269DA4.fn_80017948(player)) {
            return;
        }
    } else {
        if ((unsigned int)(message - 0x24) <= 1) {
            return;
        }
        if (message == 0x28) {
            ((CGuiWindow*)m_parent)->HandleMessage(0x28, 0, 0);
        } else if (message == 0x1A) {
            ((CGuiWindow*)m_parent)->HandleMessage(0x1A, 0, 0);
        }
    }
    if (m_state == 2) {
        if (message == 6) {
            fn_8006F3C8(0x25);
            lbl_80269D14.PopState(true);
        } else {
            switch (m_subMenu) {
            case kUnplugged:
                m_unplugged->HandleMessage(message, param1, param2);
                break;
            case kMainMenu:
                m_mainMenu->HandleMessage(message, param1, param2);
                break;
            case kSoundSettings:
                m_soundSettings->HandleMessage(message, param1, param2);
                break;
            case kConfirmRestart:
            case kConfirmQuit:
                m_confirmation->HandleMessage(message, param1, param2);
                break;
            }
        }
    }
    if (message == 0x22) {
        if (m_state == 4 || m_state == 0) {
            return;
        }
        Hide();
        fn_8004C2D0(this);
        m_state = 0;
    } else {
        CGuiWindow::HandleMessage(message, param1, param2);
    }
}

// 0x8002A844
void CGuiPauseMenu::Reset() {
    m_unplugged->Reset();
    m_mainMenu->Reset();
    m_soundSettings->Reset();
    m_confirmation->Reset();
    SetSubMenu(kMainMenu, 0);
    Scrooby::PageS* page = (Scrooby::PageS*)m_project->GetPage("PauzMenu");
    page->GetLayer("Background")->SetVisible(true);
    page->SetVisible(true);
}

// 0x8002A934
void CGuiPauseMenu::Show() {
}

// 0x8002A938
void CGuiPauseMenu::Hide() {
    m_project->GetPage("PauzMenu")->SetVisible(false);
}

// 0x8002A988
void CGuiPauseMenu::SetSubMenu(int subMenu, int unused) {
    m_subMenu = subMenu;
    m_unplugged->Hide();
    m_mainMenu->Hide();
    m_soundSettings->Hide();
    m_confirmation->Hide();
    switch (m_subMenu) {
    case kUnplugged:
        m_menuTitles->SetIndex(lbl_80269D14.m_unk58);
        m_unplugged->Show();
        break;
    case kMainMenu:
        m_menuTitles->SetIndex(lbl_80269D14.m_unk58);
        m_mainMenu->Show();
        break;
    case kSoundSettings:
        m_menuTitles->SetIndex(2);
        m_soundSettings->Show();
        break;
    case kConfirmRestart:
        m_menuTitles->SetIndex(3);
        m_confirmation->SetRestart();
        m_confirmation->Show();
        break;
    case kConfirmQuit:
        m_menuTitles->SetIndex(4);
        m_confirmation->SetQuit();
        m_confirmation->Show();
        break;
    }
}

// 0x8002AB40
CGuiPMMainMenu::CGuiPMMainMenu(CGuiPauseMenu* parent) : CGuiPMSubMenu(parent) {
    m_layer = 0;
    m_cameraArrows = 0;
    m_camera = 0;
    m_vibrationArrows = 0;
    m_vibration = 0;
    m_help = 0;
    m_menu = 0;
    Scrooby::PageS* page = (Scrooby::PageS*)parent->m_project->GetPage("PauzMenu");
    m_layer = page->GetLayer("MainMenu");
    m_help = page->GetText("mtxtMainMenuHelp");
    m_cameraArrows = page->GetGroup("grpCameraArrows");
    m_vibrationArrows = page->GetGroup("grpVibrationArrows");
    m_menu = new CGuiMenuStatic(this);
    Scrooby::Text* item = page->GetText("txtContinue");
    m_menu->AddItem(item);
    m_menu->AddItem(page->GetText("txtSoundSettings"));
    m_camera = page->GetText("mtxtCamera");
    m_menu->AddItem(m_camera);
    m_vibration = page->GetText("mtxtVibration");
    m_menu->AddItem(m_vibration);
    m_menu->AddItem(page->GetText("txtRestart"));
    m_menu->AddItem(page->GetText("txtQuit"));
    CGuiPMColour white(0xFFFFFFFF);
    m_menu->SetColour(white);
    CGuiPMColour yellow(0xFFF6DA00);
    m_menu->SetSelectedColour(yellow);
    CGuiPMColour black(0xFF000000);
    ((Scrooby::TextC*)m_help)->SetColour(black);
}
// @rename 0x8002CC6C @36@HandleEvent__13CGuiPauseMenuFiPvUi
// @rename 0x8002CC74 @36@__dt__13CGuiPauseMenuFv
// @rename 0x8002CC80 __dt__13CGuiPMSubMenuFv
