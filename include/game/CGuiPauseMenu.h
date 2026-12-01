#ifndef GAME_CGUIPAUSEMENU_H
#define GAME_CGUIPAUSEMENU_H

#include "game/CGuiOverlay.h"
#include "game/EventListener.h"

class CGuiMenuStatic;
namespace Scrooby {
class Sprite;
}
class CGuiPauseMenu;

// One page of the pause menu (a layer of page "PauzMenu"). Implemented in the same real TU as
// CGuiPauseMenu (provisional units CGuiPMMainMenu.cpp, CGuiPMSubMenu.cpp, ...).
// vtable: { dtor, HandleMessage, Reset, vf14, Show, Hide }
class CGuiPMSubMenu : public CGuiEntity {
public:
    CGuiPMSubMenu(CGuiPauseMenu* parent) : CGuiEntity((CGuiEntity*)parent) {}
    virtual ~CGuiPMSubMenu() {} // weak, 0x8002CC80
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2) = 0; // +0xC
    virtual void Reset() = 0; // +0x10
    virtual void vf14() = 0;  // +0x14 (empty inline in every subclass)
    virtual void Show() = 0;  // +0x18
    virtual void Hide() = 0;  // +0x1C
};

// "Controller unplugged" page. size 0xC
class CGuiPMControllerUnplugged : public CGuiPMSubMenu {
public:
    CGuiPMControllerUnplugged(CGuiPauseMenu* parent); // 0x8002CA94
    virtual ~CGuiPMControllerUnplugged();
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2);
    virtual void Reset();
    virtual void vf14() {}
    virtual void Show();
    virtual void Hide();

    unsigned char m_pad8[0x4];
};

// Main pause page: continue / sound settings / camera / vibration / restart / quit. size 0x24
class CGuiPMMainMenu : public CGuiPMSubMenu {
public:
    CGuiPMMainMenu(CGuiPauseMenu* parent); // 0x8002AB40
    virtual ~CGuiPMMainMenu();
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2);
    virtual void Reset();
    virtual void vf14() {}
    virtual void Show();
    virtual void Hide();

    Scrooby::Layer* m_layer;          // 0x8 "MainMenu"
    Scrooby::Group* m_cameraArrows;   // 0xC
    Scrooby::Text* m_camera;          // 0x10
    Scrooby::Group* m_vibrationArrows; // 0x14
    Scrooby::Text* m_vibration;       // 0x18
    Scrooby::Text* m_help;            // 0x1C
    CGuiMenuStatic* m_menu;           // 0x20
};

// Sound settings page. size 0x50
class CGuiPMSoundSettings : public CGuiPMSubMenu {
public:
    CGuiPMSoundSettings(CGuiPauseMenu* parent); // 0x8002B698
    virtual ~CGuiPMSoundSettings();
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2);
    virtual void Reset();
    virtual void vf14() {}
    virtual void Show();
    virtual void Hide();

    unsigned char m_pad8[0x48];
};

// "Are you sure?" page for restart / quit. size 0x24
class CGuiPMConfirmation : public CGuiPMSubMenu {
public:
    CGuiPMConfirmation(CGuiPauseMenu* parent); // 0x8002C390
    virtual ~CGuiPMConfirmation();
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2);
    virtual void Reset();
    virtual void vf14() {}
    virtual void Show();
    virtual void Hide();
    void SetRestart(); // 0x8002CA7C (m_quit = false)
    void SetQuit();    // 0x8002CA88 (m_quit = true)

    bool m_quit; // 0x8
    unsigned char m_pad9[0x1B];
};

// The in-game pause menu window (page "PauzMenu"). Listens for controller unplug (0x3E) and
// replug (0x3D) events. size 0x58
class CGuiPauseMenu : public CGuiWindow, public EventListener {
public:
    enum SubMenu {
        kUnplugged,
        kMainMenu,
        kSoundSettings,
        kConfirmRestart,
        kConfirmQuit,
    };

    CGuiPauseMenu(Scrooby::Screen* project, CGuiEntity* parent);
    virtual ~CGuiPauseMenu();
    virtual void HandleEvent(int id, void* data, unsigned int userData);
    virtual void HandleMessage(int message, unsigned int param1, unsigned int param2);
    virtual void Reset();
    virtual void Show();
    virtual void Hide();
    void SetSubMenu(int subMenu, int unused); // 0x8002A988

    Scrooby::Screen* m_project;         // 0x2C
    Scrooby::Sprite* m_menuTitles;      // 0x30
    int m_subMenu;                      // 0x34
    CGuiPMControllerUnplugged* m_unplugged; // 0x38
    CGuiPMMainMenu* m_mainMenu;         // 0x3C
    CGuiPMSoundSettings* m_soundSettings; // 0x40
    CGuiPMConfirmation* m_confirmation; // 0x44
    Scrooby::Group* m_accept;           // 0x48
    Scrooby::Group* m_back;             // 0x4C
    Scrooby::Group* m_acceptBack;       // 0x50
    bool m_plugged[2];                  // 0x54
};

#endif
