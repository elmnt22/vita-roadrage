#ifndef GAME_FMVPLAYER_H
#define GAME_FMVPLAYER_H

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

// TODO(header): IRadMoviePlayerCallback (radcore). One pure virtual, no destructor.
class IRadMoviePlayerCallback {
public:
    virtual bool fn_8004EB20() = 0;
};

// TODO(header): IRadMoviePlayer (radcore; created by fn_801F9D84)
class IRadMoviePlayer {
public:
    virtual void AddRef();                                    // 0x08
    virtual void Release();                                   // 0x0C
    virtual void Load(const char* name);                      // 0x10
    virtual void vf14();                                      // 0x14
    virtual void Play();                                      // 0x18
    virtual void vf1C();                                      // 0x1C
    virtual void vf20();                                      // 0x20
    virtual void vf24();                                      // 0x24
    virtual int GetState();                                   // 0x28
    virtual void vf2C();                                      // 0x2C
    virtual void vf30();                                      // 0x30
    virtual void vf34();                                      // 0x34
    virtual void SetVolume(float volume);                     // 0x38
    virtual float GetVolume();                                // 0x3C
    virtual void SetCallback(IRadMoviePlayerCallback* cb);    // 0x40
    virtual void vf44();                                      // 0x44
    virtual void vf48();                                      // 0x48
    virtual void vf4C();                                      // 0x4C
    virtual void vf50();                                      // 0x50
    virtual void vf54();                                      // 0x54
};
// end TODO(header)

class tView;
class tPointCamera;
class tDirectionalLight;

struct FMVMovie {
    const char* name; // 0x0
    bool skippable;   // 0x4
};

// Plays the intro movies (and the movies of the front-end / the ending). The global instance is
// lbl_8026ADCC.
// size 0x30
class FMVPlayer : public Task, public IRadMoviePlayerCallback {
public:
    FMVPlayer();
    virtual ~FMVPlayer();
    virtual void fn_80005CFC(unsigned int, unsigned int, unsigned int elapsedMs, unsigned int, unsigned int state);
    virtual void fn_80006978() {}
    virtual void fn_80005E4C(unsigned int, unsigned int, unsigned int oldState, unsigned int newState);
    virtual bool fn_8000697C(unsigned int, unsigned int, unsigned int oldState, unsigned int newState);
    virtual void fn_80005E88(unsigned int, unsigned int, unsigned int oldState, unsigned int newState);
    virtual bool fn_8004EB20();
    virtual const char* GetName() { return "FMV Player"; }

    void Skip();
    void Pause(bool pause);
    void fn_8004EBF8();
    void fn_8004EC7C();

    static const char* GetMovieName(int index) { return s_movies[index].name; }

    static FMVMovie s_movies[3];

    tView* m_view;                 // 0x8
    tPointCamera* m_camera;        // 0xC
    tDirectionalLight* m_light;    // 0x10
    IRadMoviePlayer* m_player;     // 0x14
    bool m_done;                   // 0x18
    int m_index;                   // 0x1C
    int m_count;                   // 0x20
    int m_mode;                    // 0x24
    float m_volume;                // 0x28
    int m_skipDelay;               // 0x2C
};

extern "C" FMVPlayer lbl_8026ADCC;

#endif
