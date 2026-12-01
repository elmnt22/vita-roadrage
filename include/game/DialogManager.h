#ifndef GAME_DIALOGMANAGER_H
#define GAME_DIALOGMANAGER_H

// The DialogManager TU: .text 0x8008DB0C-0x8008F350 (provisional units game/DialogManager.cpp and
// game/DialogManager_2.cpp), .data 0x80212840-0x8021311F, .rodata 0x801FD028 (the designer's
// name), .sdata 0x802A2CD0-0x802A2D50.
// Turns game events into voice dialog: the drivers' lines (one dialog per player), the
// passengers' and the pedestrians' lines. The global instance is lbl_8026AD9C.

#include "game/EventListener.h"

class FlowServer;

// TODO(header): Task (game task base, vtable 0x80202FCC). Same block as in game/cRenderEngine.h;
// it also stands in for the copy in game/DBLoader.h (other slot names, same layout).
#if !defined(GAME_TASK_RENDERENGINE_TODO) && !defined(GAME_TASK_TODO_DECLARED)
#define GAME_TASK_RENDERENGINE_TODO
#define GAME_TASK_TODO_DECLARED
class Task {
public:
    Task() {}
    virtual ~Task() {}
    virtual void OnUpdate(FlowServer* server, int id, unsigned int x, unsigned int y,
                          unsigned int mask, int userData) = 0;
    virtual void OnUpdate2(FlowServer* server, int id, unsigned int x, unsigned int y,
                           unsigned int a, unsigned int b, int userData) = 0;
    virtual void OnEnter(FlowServer* server, int id, unsigned int oldState, unsigned int newState,
                         int userData) = 0;
    virtual bool OnInput(FlowServer* server, int id, unsigned int oldState, unsigned int newState,
                         int userData) = 0;
    virtual void OnLeave(FlowServer* server, int id, unsigned int oldState, unsigned int newState,
                         int userData) = 0;
    virtual const char* GetName();
};
#endif
// end TODO(header)

class IVoiceDialog;
class IVoiceDialogManager;
class Passenger;

// vtable 0x802130C4, size 0x24
class DialogManager : public EventListener, public Task {
public:
    DialogManager();
    virtual ~DialogManager();
    virtual void HandleEvent(int id, void* data, unsigned int userData);
    virtual void OnUpdate(FlowServer* server, int id, unsigned int x, unsigned int y,
                          unsigned int mask, int userData) {}
    virtual void OnUpdate2(FlowServer* server, int id, unsigned int x, unsigned int y,
                           unsigned int a, unsigned int b, int userData) {}
    virtual void OnEnter(FlowServer* server, int id, unsigned int oldState, unsigned int newState,
                         int userData);
    virtual void OnLeave(FlowServer* server, int id, unsigned int oldState, unsigned int newState,
                         int userData);
    virtual bool OnInput(FlowServer* server, int id, unsigned int oldState, unsigned int newState,
                         int userData) {
        return true;
    }
    virtual const char* GetName() { return "Dialog Manager"; }

    void Shutdown();
    void Init();
    void LoadDriverDialog(unsigned int player);
    void StartDriverDialog(int player, int event);
    void StopDriverDialog(int player);
    void StartPassengerDialog(Passenger* passenger, int event);
    void StopPassengerDialog(Passenger* passenger);
    bool Play(IVoiceDialog* dialog, int event);
    bool Queue(IVoiceDialog* dialog, int event);
    void GetPassengerDialog(const char* name, IVoiceDialog** out);
    void GetPedestrianDialog(const char* name, IVoiceDialog** out);
    void fn_8008F068(int event);

    inline void GetDriverDialog(const char* name, IVoiceDialog** out);

    IVoiceDialogManager* m_manager; // 0xC
    IVoiceDialog* m_drivers[4];     // 0x10
    unsigned int m_lastTime;        // 0x20 (game time of the last near-miss line)
};

#endif
