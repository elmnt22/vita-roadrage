#ifndef RADCORE_RADSOUNDCLIP_H
#define RADCORE_RADSOUNDCLIP_H

// radsound clip and clip player. A clip loads a whole sound file into a HAL buffer
// (header first, then the sample data into a memory object from its memory region). A clip player
// plays a loaded clip on a HAL voice; it forwards most of the voice settings to the voice. Portable
// code.
//
// TUs (.text / .data):
//   radsoundclip.cpp       0x801F0640-0x801F17A4 / 0x802679B8-0x80267CE0
//   radsoundclipplayer.cpp 0x801F17A4-0x801F2C18 / 0x80267CE0-0x80268100

#include "radcore/radsoundutil.h"          // ref<T>, radRefCount, IRadObjectList, IRadTimer*, IRadFile
#include "radcore/radstring.h"             // IRadString, fn_801E29A8 (radStringCreate)
#include "radcore/radweakcallbackwrapper.h" // IRadWeakCallbackWrapper, radWeakCallbackWrapperCreate
#include "radcore/radmemory.h"             // fn_801D1638 (round up)
#include "radcore/radsoundmemoryregion.h" // IRadSoundHalMemoryRegion
#include "radcore/radsoundheader.h"       // radSoundHeader, fn_801EFBB0 / fn_801EFA8C / fn_801EF780
#include "radcore/radsoundhallistener.h"  // radSoundVector

// TODO(header): radcore radLinkedClass<T> (radlinkedclass.hpp): every instance of T is linked
// into a static list.
#ifndef RADCORE_RADLINKEDCLASS_TODO_DECLARED
#define RADCORE_RADLINKEDCLASS_TODO_DECLARED
template <class T>
class radLinkedClass {
public:
    radLinkedClass() {
        m_pLinkedClassNext = s_pLinkedClassHead;
        if (m_pLinkedClassNext != 0) {
            m_pLinkedClassNext->m_pLinkedClassPrev = static_cast<T*>(this);
        }
        m_pLinkedClassPrev = 0;
        s_pLinkedClassHead = static_cast<T*>(this);
    }
    ~radLinkedClass() {
        if (m_pLinkedClassPrev != 0) {
            m_pLinkedClassPrev->m_pLinkedClassNext = m_pLinkedClassNext;
        } else {
            s_pLinkedClassHead = m_pLinkedClassNext;
        }
        if (m_pLinkedClassNext != 0) {
            m_pLinkedClassNext->m_pLinkedClassPrev = m_pLinkedClassPrev;
        }
    }

    T* m_pLinkedClassNext; // 0x0
    T* m_pLinkedClassPrev; // 0x4

    static T* s_pLinkedClassHead;
};

template <class T>
T* radLinkedClass<T>::s_pLinkedClassHead;
#endif
// end TODO(header)

// TODO(header): radsound HAL interfaces (radsoundhal.hpp; only the slots used here). The HAL
// system getter is C's fn_801F799C (radsoundutil.h, IRadSoundHalSystemTimers without the slots
// below); game/GlobalSound.h has its own unguarded IRadSoundHalLoadQueueCallback copy.
#ifndef RADSOUND_HAL_CLIP_TODO_DECLARED
#define RADSOUND_HAL_CLIP_TODO_DECLARED
class IRadSoundHalLoadQueueCallback : public IRefCount {
public:
    virtual void OnLoadQueueComplete() = 0; // 0x10
};

class IRadSoundHalBufferLoadCallback : public IRefCount {
public:
    virtual void OnBufferLoadComplete() = 0; // 0x10
};

extern unsigned int lbl_802A8978; // .sdata (HAL buffer size alignment per channel)

class IRadSoundHalBuffer : public IRefCount {
public:
    virtual void Initialize(radSoundHeader* format, unsigned int frames, IRadMemoryObject* memory,
                            bool looping) = 0; // 0x10
    virtual void vf14() = 0;
    virtual unsigned int GetNumberOfFrames() = 0; // 0x18
    virtual void vf1C() = 0;
    virtual void LoadAsync(IRadFile* source, unsigned int startFrame, unsigned int frames,
                           unsigned int unk1, unsigned int unk2,
                           IRadSoundHalBufferLoadCallback* callback) = 0; // 0x20
};
extern "C" IRadSoundHalBuffer* fn_801F5890(radMemoryAllocator allocator); // radSoundHalBufferCreate

class IRadSoundHalVoice : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void SetBuffer(IRadSoundHalBuffer* buffer) = 0; // 0x18
    virtual void vf1C() = 0;
    virtual void Play() = 0;                                  // 0x20
    virtual void Stop() = 0;                                  // 0x24
    virtual bool IsHardwarePlaying() = 0;                     // 0x28
    virtual void SetPlaybackPosition(unsigned int frame) = 0; // 0x2C
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
    virtual void SetTrim(float trim) = 0; // 0x3C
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
    virtual void vf98() = 0;
    virtual void vf9C() = 0;
    virtual void vfA0() = 0;
};
extern "C" IRadSoundHalVoice* fn_801F9694(radMemoryAllocator allocator); // radSoundHalVoiceCreate

// The HAL system slots the clip uses (same object as fn_801F799C's IRadSoundHalSystemTimers).
class IRadSoundHalSystemClip : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual IRadSoundHalMemoryRegion* GetRootMemoryRegion() = 0; // 0x14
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
    virtual void AddToLoadQueue(IRadSoundHalLoadQueueCallback* callback) = 0;      // 0x40
    virtual void RemoveFromLoadQueue(IRadSoundHalLoadQueueCallback* callback) = 0; // 0x44
};
inline IRadSoundHalSystemClip* radSoundHalSystemGetClip() {
    return (IRadSoundHalSystemClip*)fn_801F799C();
}
#endif
// end TODO(header)

typedef void (*radSoundClipCallback)(void* userData, int state);

enum radSoundClipState {
    radSoundClipState_NoData = 0,  // nothing loaded (or the load failed)
    radSoundClipState_Loading = 1, // Load until the buffer load completes
    radSoundClipState_Ready = 2    // loaded
};

// game TUs (ClipInfo, fCarPlayer, soundPlayer, PlayerManager, tWorldObjectCollisionSound) and
// radsoundutileventsequencer.h carry partial copies of the interfaces below.
#define RADSOUND_CLIPPLAYER_TODO_DECLARED

class IRadSoundClip : public IRefCount {
public:
    virtual void SetMemoryRegion(IRadSoundHalMemoryRegion* region) = 0; // 0x10
    virtual IRadSoundHalMemoryRegion* GetMemoryRegion() = 0;            // 0x14
    virtual void Load(const char* fileName) = 0;                        // 0x18
    virtual const char* GetFileName() = 0;                              // 0x1C
    virtual void SetLooping(bool looping) = 0;                          // 0x20
    virtual bool GetLooping() = 0;                                      // 0x24
    virtual void SetTrim(float trim) = 0;                               // 0x28
    virtual float GetTrim() = 0;                                        // 0x2C
    virtual radSoundClipState GetState() = 0;                           // 0x30
    virtual void RegisterStateChangeCallback(radSoundClipCallback callback,
                                             void* userData) = 0; // 0x34
    virtual void UnregisterStateChangeCallback(radSoundClipCallback callback,
                                               void* userData) = 0; // 0x38
};

extern "C" IRadSoundClip* fn_801F1718(radMemoryAllocator allocator); // radSoundClipCreate

class radSoundClip : public IRadSoundClip,
                     public IRadFileCompletionCallback,
                     public IRadSoundHalLoadQueueCallback,
                     public IRadSoundHalBufferLoadCallback,
                     public radLinkedClass<radSoundClip>,
                     public radRefCount {
public:
    radSoundClip();

    virtual void AddRef();
    virtual void Release();
    virtual void SetMemoryRegion(IRadSoundHalMemoryRegion* region);
    virtual IRadSoundHalMemoryRegion* GetMemoryRegion();
    virtual void Load(const char* fileName);
    virtual const char* GetFileName();
    virtual void SetLooping(bool looping);
    virtual bool GetLooping();
    virtual void SetTrim(float trim);
    virtual float GetTrim();
    virtual radSoundClipState GetState();
    virtual void RegisterStateChangeCallback(radSoundClipCallback callback, void* userData);
    virtual void UnregisterStateChangeCallback(radSoundClipCallback callback, void* userData);

    virtual IRadSoundHalBuffer* GetBuffer(); // 0x84 (the clip player calls it)
    virtual ~radSoundClip();
    virtual void OnLoadQueueComplete();
    virtual void OnFileOperationsComplete(void* userData);
    virtual void OnBufferLoadComplete();

    void SetState(radSoundClipState state);

    bool m_looping;                             // 0x24
    float m_trim;                               // 0x28
    radSoundClipState m_state;                  // 0x2C
    ref<IRadSoundHalMemoryRegion> m_xMemoryRegion; // 0x30
    ref<IRadFile> m_xFile;                      // 0x34
    ref<IRadString> m_xFileName;                // 0x38
    ref<IRadObjectList> m_xCallbacks;           // 0x3C (IRadWeakCallbackWrapper)
    ref<IRadSoundHalBuffer> m_xBuffer;          // 0x40
    ref<radSoundHeader> m_xHeader;              // 0x44
};

// Clip player states (GetState, passed to the state callbacks).
enum radSoundClipPlayerState {
    radSoundClipPlayerState_NoClip = 0,
    radSoundClipPlayerState_ClipLoading = 1,
    radSoundClipPlayerState_QueuedPlay = 2, // Play while the clip is still loading
    radSoundClipPlayerState_Playing = 3,
    radSoundClipPlayerState_Stopped = 4
};

typedef void (*radSoundClipPlayerCallback)(void* userData, int state);

class IRadSoundPlayer : public IRefCount {
public:
    // hold: keep a reference on the player while it plays (released by Stop or Play(false)).
    virtual void Play(bool hold) = 0;    // 0x10
    virtual void Stop() = 0;             // 0x14
    virtual bool IsPlaying() = 0;        // 0x18
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void SetMuted(bool muted) = 0; // 0x24
    virtual void vf28() = 0;
    virtual void SetVolume(float volume) = 0; // 0x2C
    virtual void vf30() = 0;
    virtual void SetTrim(float trim) = 0; // 0x34
    virtual float GetTrim() = 0;          // 0x38
    virtual void SetPitch(float pitch) = 0; // 0x3C
    virtual void vf40() = 0;
    virtual void vf44() = 0;
    virtual void vf48() = 0;
    virtual void vf4C() = 0;
    virtual void vf50() = 0;
    virtual void vf54() = 0;
    virtual void vf58() = 0;
    virtual void SetPositional(bool positional) = 0; // 0x5C
    virtual void vf60() = 0;
    virtual void SetPosition(const radSoundVector& position) = 0; // 0x64
    virtual void vf68() = 0;
    virtual void SetVelocity(const radSoundVector& velocity) = 0; // 0x6C
    virtual void vf70() = 0;
    virtual void SetOrientation(const radSoundVector& front, const radSoundVector& up) = 0; // 0x74
    virtual void vf78() = 0;
    virtual void SetMinMaxDistance(float min, float max) = 0; // 0x7C
    virtual void vf80() = 0;
    virtual void vf84(float value) = 0; // 0x84
    virtual void vf88() = 0;
    virtual void vf8C(float a, float b) = 0; // 0x8C
    virtual void vf90() = 0;
    virtual IRefCount* vf94() = 0; // 0x94 (the clip player returns 0)
};

class IRadSoundClipPlayer : public IRadSoundPlayer {
public:
    virtual void SetClip(IRadSoundClip* clip) = 0;       // 0x98
    virtual IRadSoundClip* GetClip() = 0;                // 0x9C
    virtual radSoundClipPlayerState GetState() = 0;      // 0xA0
    virtual void RegisterStateChangeCallback(radSoundClipPlayerCallback callback,
                                             void* userData) = 0; // 0xA4
    virtual void UnregisterStateChangeCallback(radSoundClipPlayerCallback callback,
                                               void* userData) = 0; // 0xA8
};

extern "C" IRadSoundClipPlayer* fn_801F2BC4(radMemoryAllocator allocator); // radSoundClipPlayerCreate

class radSoundClipPlayer : public IRadSoundClipPlayer, public IRadTimerCallback, public radRefCount {
public:
    radSoundClipPlayer(radMemoryAllocator allocator);

    virtual void AddRef();
    virtual void Release();
    virtual void Play(bool hold);
    virtual void Stop();
    virtual bool IsPlaying();
    virtual void vf1C();
    virtual void vf20();
    virtual void SetMuted(bool muted);
    virtual void vf28();
    virtual void SetVolume(float volume);
    virtual void vf30();
    virtual void SetTrim(float trim);
    virtual float GetTrim();
    virtual void SetPitch(float pitch);
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void SetPositional(bool positional);
    virtual void vf60();
    virtual void SetPosition(const radSoundVector& position);
    virtual void vf68();
    virtual void SetVelocity(const radSoundVector& velocity);
    virtual void vf70();
    virtual void SetOrientation(const radSoundVector& front, const radSoundVector& up);
    virtual void vf78();
    virtual void SetMinMaxDistance(float min, float max);
    virtual void vf80();
    virtual void vf84(float value);
    virtual void vf88();
    virtual void vf8C(float a, float b);
    virtual void vf90();
    virtual IRefCount* vf94();
    virtual void SetClip(IRadSoundClip* clip);
    virtual IRadSoundClip* GetClip();
    virtual radSoundClipPlayerState GetState();
    virtual void RegisterStateChangeCallback(radSoundClipPlayerCallback callback, void* userData);
    virtual void UnregisterStateChangeCallback(radSoundClipPlayerCallback callback, void* userData);

    virtual ~radSoundClipPlayer();
    virtual void OnTimerDone(unsigned int elapsedTime, void* userData);

    void SetState(radSoundClipPlayerState state);
    void StartVoice();
    void StopVoice();
    void OnClipReady();
    static void ClipCallback(void* userData, int state);

    radSoundClipPlayerState m_state; // 0x14
    bool m_holding;                  // 0x18 (Play(true) took a reference)
    float m_trim;                    // 0x1C
    ref<radSoundClip> m_xClip;       // 0x20
    ref<IRadSoundHalVoice> m_xVoice; // 0x24
    ref<IRadObjectList> m_xCallbacks; // 0x28 (IRadWeakCallbackWrapper)
    ref<IRadTimer> m_xTimer;         // 0x2C
};

#endif
