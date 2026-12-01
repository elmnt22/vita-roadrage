#ifndef GAME_CGUIMANAGERFRONTEND_H
#define GAME_CGUIMANAGERFRONTEND_H

#include "game/CGuiManager.h"
#include "game/EventListener.h"

// The front-end (menus) GUI manager. size 0x40
class CGuiManagerFrontEnd : public CGuiManager, public EventListener {
public:
    CGuiManagerFrontEnd(Scrooby::Project* project, CGuiManagerUnk24* unk, CGuiEntity* parent);
    virtual ~CGuiManagerFrontEnd();
    virtual void Populate();
    virtual void HandleMessage(int message, int param1, int param2);
    virtual void OnGotoScreenComplete();
    void RegisterEvents();
    virtual void HandleEvent(int id, void* data, unsigned int userData);

    const char* GetScreenName(int screen) {
        switch (screen) {
        case 1:
            return "Splash";
        case 2:
            return "MainMenu";
        case 3:
            return "GmLength";
        case 4:
            return "ChusLoc";
        case 5:
            return "1ChusCha";
        case 6:
            return "2ChusCha";
        case 7:
            return "Demo";
        case 8:
            return "Mission";
        case 9:
            return "Rating";
        case 10:
            return "HiScore";
        case 11:
            return "Progress";
        case 13:
            return "Unlock";
        case 14:
            return "ChusLoc";
        case 15:
            return "Options";
        case 18:
            return "Credits";
        case 17:
            return "saveload";
        case 16:
            return "saveload";
        case 12:
            return "BurnsNIS";
        }
        return 0;
    }

    // 0x28 EventListener
    int m_currentScreen; // 0x30
    int m_nextScreen;    // 0x34
    int m_state;         // 0x38
    bool m_unk3C;        // 0x3C
};

#endif
