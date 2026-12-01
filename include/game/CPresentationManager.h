#ifndef GAME_CPRESENTATIONMANAGER_H
#define GAME_CPRESENTATIONMANAGER_H

#include "game/EventListener.h"

// TODO(header): Task (slot names as in game/DBLoader.h; here every state slot takes the four
// state arguments: FMVPlayer and CPresentationManager read the 3rd/4th)
#ifndef GAME_TASK4_TODO_DECLARED
#define GAME_TASK4_TODO_DECLARED
class Task {
public:
    Task() {}
    virtual ~Task() {}
    virtual void fn_80005CFC(unsigned int, unsigned int, unsigned int elapsedMs, unsigned int, unsigned int state) = 0;
    virtual void fn_80006978() = 0;
    virtual void fn_80005E4C(unsigned int, unsigned int, unsigned int oldState, unsigned int newState) = 0;
    virtual bool fn_8000697C(unsigned int, unsigned int, unsigned int oldState, unsigned int newState) = 0;
    virtual void fn_80005E88(unsigned int, unsigned int, unsigned int oldState, unsigned int newState) = 0;
    virtual const char* GetName() { return 0; }
};
#endif
// end TODO(header)

// Runs the presentation sequence shown before a race (the timed intro states 0-6) and forwards
// presentation-related events to the GUI system.
// size 0x18
class CPresentationManager : public Task, public EventListener {
public:
    CPresentationManager();
    virtual ~CPresentationManager();
    void Init();
    virtual void fn_80005CFC(unsigned int, unsigned int, unsigned int elapsedMs, unsigned int, unsigned int state);
    virtual void fn_80006978();
    virtual void fn_80005E4C(unsigned int, unsigned int, unsigned int oldState, unsigned int newState);
    virtual bool fn_8000697C(unsigned int, unsigned int, unsigned int oldState, unsigned int newState);
    virtual void fn_80005E88(unsigned int, unsigned int, unsigned int oldState, unsigned int newState);
    virtual void HandleEvent(int id, void* data, unsigned int userData);

    // 0x0 Task, 0x4 EventListener
    bool m_unkC;    // 0xC
    float m_timer;  // 0x10
    int m_state;    // 0x14
};

#endif
