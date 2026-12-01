#ifndef GAME_GLOBALSOUND_H
#define GAME_GLOBALSOUND_H

// The GlobalSound TU: .text 0x800637DC-0x80065518 (inside the provisional unit
// game/LevelSound.cpp), .data 0x8020DF10-0x8020E0E8, .sdata 0x802A1EF0-0x802A1F18,
// .sdata2 0x802AA2C8-0x802AA2F0. Singleton lbl_802A9028 (.sbss).

#include "game/duckInfo.h" // IRefCount, radMemoryAllocator

// TODO(header): GlobalSoundCallback (one pure slot; CGameSettings also derives from it)
#ifndef GAME_GLOBALSOUNDCALLBACK_TODO_DECLARED
#define GAME_GLOBALSOUNDCALLBACK_TODO_DECLARED
class GlobalSoundCallback {
public:
    virtual void fn_slot0() = 0;
};
#endif
// end TODO(header)

// TODO(header): MusicCallback (game; two slots called from the music stream callback)
class MusicCallback {
public:
    virtual void vf08() = 0; // stream event 5
    virtual void vf0C() = 0; // stream event 0
    virtual void vf10() = 0; // fade finished
};
// end TODO(header)

// TODO(header): radcore sound interfaces (only the slots GlobalSound / LevelSound use)
struct radSoundVector {
    radSoundVector() {}
    radSoundVector(const radSoundVector& v) {
        float fz = v.z;
        float fy = v.y;
        float fx = v.x;
        x = fx;
        y = fy;
        z = fz;
    }
    float x, y, z;
};

class IRadSoundHalLoadQueueCallback : public IRefCount {
public:
    virtual void OnLoadQueueComplete() = 0; // 0x10
};

typedef void (*radSoundCallbackFn)(void* userData);
typedef void (*radSoundEventFn)(void* userData, int event);

class IRadNameSpaceObject : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void SetFloat(float value) = 0; // 0x18
};

class IRadNameSpace : public IRefCount {
public:
    virtual void SetName(const char* name) = 0;   // 0x10
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual IRefCount* GetInstance(const char* name) = 0;  // 0x1C
    virtual IRefCount* FindInstance(const char* name) = 0; // 0x20
    virtual void AddInstance(const char* name, IRefCount* obj) = 0; // 0x24
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
    virtual void vf3C() = 0;
    virtual void vf40() = 0;
    virtual void vf44() = 0;
    virtual void SetParent(IRadNameSpace* parent) = 0; // 0x48
};

class IRadSoundHalListener : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual void SetPosition(radSoundVector v) = 0; // 0x14
    virtual void vf18() = 0;
    virtual void SetVelocity(radSoundVector v) = 0; // 0x1C
    virtual void vf20() = 0;
    virtual void SetOrientation(radSoundVector front, radSoundVector up) = 0; // 0x24
};

class IMasterVolumeKnob : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual unsigned int vf18() = 0;
    virtual void vf1C() = 0;
    virtual unsigned int vf20() = 0;
    virtual void vf24() = 0;
    virtual unsigned int vf28() = 0;
    virtual void vf2C() = 0;
    virtual unsigned int vf30() = 0;
    virtual void vf34() = 0;
    virtual unsigned int vf38() = 0;
};

class IRadSoundStreamPlayer;

class IRadSoundFader : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual void vf14(float* a, float* b) = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28(float value) = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34(IRadSoundStreamPlayer* player, int unk) = 0;
    virtual void vf38(bool value) = 0;
    virtual void vf3C(radSoundEventFn fn, void* userData) = 0;
    virtual void vf40(radSoundEventFn fn, void* userData) = 0;
};

class IRadSoundStreamPlayer : public IRefCount {
public:
    virtual void vf10(int unk) = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
    virtual void vf3C() = 0;
    virtual void vf40() = 0;
    virtual void vf44() = 0;
    virtual void vf48() = 0;
    virtual void vf4C() = 0;
    virtual void vf50() = 0;
    virtual void vf54() = 0;
    virtual void vf58() = 0;
    virtual void vf5C() = 0;
    virtual void vf60() = 0;
    virtual void vf64() = 0;
    virtual void vf68() = 0;
    virtual void vf6C() = 0;
    virtual void vf70() = 0;
    virtual void vf74() = 0;
    virtual void vf78() = 0;
    virtual void vf7C() = 0;
    virtual void vf80() = 0;
    virtual void vf84() = 0;
    virtual void vf88() = 0;
    virtual void vf8C() = 0;
    virtual void vf90() = 0;
    virtual void vf94() = 0;
    virtual void vf98(IRefCount* source) = 0;
    virtual void vf9C() = 0;
    virtual void vfA0() = 0;
    virtual void vfA4() = 0;
    virtual void vfA8() = 0;
    virtual void vfAC() = 0;
    virtual void vfB0(IRefCount* data) = 0;
    virtual void vfB4() = 0;
    virtual void vfB8(IRefCount* data) = 0;
    virtual void vfBC() = 0;
    virtual void vfC0(radSoundEventFn fn, void* userData) = 0;
    virtual void vfC4(radSoundEventFn fn, void* userData) = 0;
};

class IRadSoundHalDataSource;

class IRadSoundObjectFactory : public IRefCount {
public:
    virtual IRefCount* vf10(IRefCount* obj) = 0;
};

class IRadSoundHalSystem : public IRefCount {
public:
    virtual void vf10(unsigned int size, int unk) = 0;
    virtual IRadSoundObjectFactory* vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C(int value) = 0;
    virtual int vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
    virtual void vf3C() = 0;
    virtual void vf40(IRadSoundHalLoadQueueCallback* cb) = 0;
    virtual void vf44(IRadSoundHalLoadQueueCallback* cb) = 0;
};

class IRadScriptLoader : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual void vf14(const char* fileName, int unk) = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24(const char* a, const char* b) = 0;
    virtual void SetNameSpace(IRadNameSpace* ns) = 0; // 0x28
};

class IRadTypeInfoLoader : public IRefCount {
public:
    virtual void vf10(const char* fileName, radSoundCallbackFn fn, void* userData) = 0;
};

class IRadSoundInfo : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
    virtual void vf3C() = 0;
    virtual void vf40() = 0;
    virtual IRefCount* vf44() = 0;
};

#ifndef RAD_CEMENT_LIBRARY_TODO
#define RAD_CEMENT_LIBRARY_TODO
class IRadCementLibrary {
public:
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void vf0x10() = 0;
    virtual void vf0x14() = 0;
    virtual void vf0x18() = 0;
    virtual void vf0x1c() = 0;
    virtual void vf0x20() = 0;
    virtual void WaitForCompletion() = 0; // 0x24
};
extern "C" void fn_801DA9AC(IRadCementLibrary** library, const char* fileName, int cacheSize, int unk1, int unk2);
#endif

class PlayerManager;
// end TODO(header)

class GlobalSound : public IRadSoundHalLoadQueueCallback {
public:
    GlobalSound(GlobalSoundCallback* callback, radMemoryAllocator allocator);
    virtual ~GlobalSound();
    virtual void AddRef();
    virtual void Release();
    virtual void OnLoadQueueComplete();

    void AddCallback(GlobalSoundCallback* callback);
    void fn_80063C0C(const char* name, IRefCount* obj);
    unsigned int FloatToVolume(float value);
    unsigned int fn_80063C90();
    unsigned int fn_80063D40();
    void fn_80063DF0(IRefCount** out);
    unsigned int fn_80063E18();
    unsigned int fn_80063EC0();
    void FindObject(IRefCount** out, const char* name);
    void GetObject(IRefCount** out, const char* name) { FindObject(out, name); }
    unsigned int fn_80063FE4();
    void fn_8006408C(IRefCount** out);
    void fn_80064098(IRadNameSpace** nameSpace, const char* name, IRadScriptLoader** loader,
                     const char* fileName, radSoundCallbackFn fn, void* userData);
    void fn_80064130(IRadNameSpace* nameSpace, const char* name, IRadScriptLoader** loader, const char* fileName,
                     radSoundCallbackFn fn, void* userData);
    void fn_stripped_LoadGlobals();
    void LoadNext();
    float VolumeToFloat(unsigned int volume);
    void fn_80064310(bool value);
    void fn_80064348(IRadSoundFader* fader, unsigned int ms, bool value);
    static void fn_80064388(void* userData, int event);
    static void fn_8006438C(void* userData, int event);
    void fn_800644CC(IRefCount* data);
    void fn_80064530();
    void fn_80064584();
    void fn_800645BC();
    static void fn_800645F0(void* userData, int event);
    void ReleaseStreamPlayer() {
        if (m_streamPlayer) {
                m_streamPlayer->vf14();
                m_streamPlayer->vfC4(fn_800645F0, this);
                m_streamPlayer->Release();
                m_streamPlayer = 0;
        }
    }
    void fn_80064658();
    void fn_stripped_FindFaders();
    void InitMusic();
    void SetMusicVolume(unsigned int volume);
    static void fn_80064BBC(void* userData);
    void SetMusicCallback(MusicCallback* callback);
    static void fn_80064CB8(void* userData);
    void fn_80064D30();
    void fn_80064D84(unsigned int volume);
    void SetListener(const radSoundVector& position, const radSoundVector& velocity,
                     const radSoundVector& front, const radSoundVector& up);
    void ClearMusicCallback();
    void ApplySettings();
    static void GetInstance(GlobalSound** out, GlobalSoundCallback* callback, radMemoryAllocator allocator);
    // Only needed because both TUs share one source file here: an explicit inline wrapper keeps
    // the LevelSound TU from auto-inlining GetInstance (it is a call in the original).
    static void GetInstanceNoInline(GlobalSound** out, GlobalSoundCallback* callback, radMemoryAllocator allocator) {
        GetInstance(out, callback, allocator);
    }
    bool fn_800652EC();
    void fn_80065330(bool value);

    radMemoryAllocator m_allocator;          // 0x04
    GlobalSoundCallback* m_callbacks[8];     // 0x08
    unsigned int m_numCallbacks;             // 0x28
    unsigned int m_unk2C;                    // 0x2C volume (knob slot 0x18)
    unsigned int m_loadStage;                // 0x30
    unsigned int m_unk34;                    // 0x34 volume (knob slot 0x28)
    bool m_loaded;                           // 0x38
    unsigned int m_unk3C;                    // 0x3C
    unsigned int m_musicVolume;              // 0x40 (knob slot 0x38)
    unsigned int m_unk44;                    // 0x44
    IRadCementLibrary* m_musicLibrary;       // 0x48
    GlobalSoundCallback* m_unk4C;            // 0x4C
    IRadSoundHalListener* m_listener;        // 0x50
    int m_unk54;                             // 0x54
    IMasterVolumeKnob* m_knob;               // 0x58
    MusicCallback* m_musicCallback;          // 0x5C
    IRadSoundFader* m_duckFade;              // 0x60
    IRadSoundFader* m_masterFade;            // 0x64
    IRadSoundStreamPlayer* m_streamPlayer;   // 0x68
    IRadNameSpace* m_nameSpace;              // 0x6C
    unsigned int m_unk70;                    // 0x70 volume (knob slot 0x30)
    PlayerManager* m_playerManager;          // 0x74
    IRadScriptLoader* m_scriptLoader;        // 0x78
    IRadSoundHalSystem* m_system;            // 0x7C
    IRefCount* m_unk80;                      // 0x80
    IRadTypeInfoLoader* m_typeLoader;        // 0x84
    unsigned int m_refCount;                 // 0x88
    unsigned int m_unk8C;                    // 0x8C volume (knob slot 0x20)
    bool m_unk90;                            // 0x90
};

extern "C" GlobalSound* lbl_802A9028; // GlobalSound::s_instance

#endif
