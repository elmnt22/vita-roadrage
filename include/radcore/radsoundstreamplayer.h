#ifndef RADCORE_RADSOUNDSTREAMPLAYER_H
#define RADCORE_RADSOUNDSTREAMPLAYER_H

// radsound stream player: streams a sound file through one HAL voice. The voice's buffer is split
// into two halves; a 1 ms timer watches the voice's play position and refills (or clears, at the
// end of the data) the half the voice has just left, from the file, while the other half plays.
// Portable code.
//
// TU radsoundstreamplayer.cpp: .text 0x801F2C18-0x801F5248 (the ctor is the last function of
// provisional unit radRefCount_16), .sbss 0x802A9B48 (radLinkedClass head).

#include "radcore/radtimer.h" // IRadTimerList
#include "radcore/radfile.h"  // IRadFile, IRadFileCompletionCallback

// TODO(header): radsoundutil.h guards its partial IRadSoundStreamPlayer copy together with the
// HAL system timer slots, fn_801F799C and rand; this header provides all of them (the timer part
// verbatim) so it can be included first. radsoundutil.h should drop its stream player copy.
#ifndef RADSOUND_STREAMPLAYER_TODO_DECLARED
#define RADSOUND_STREAMPLAYER_TODO_DECLARED
class IRadSoundHalSystemTimers : public IRefCount {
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
    virtual IRadTimerList* GetRootTimerList() = 0; // 0x3C
};
extern "C" IRadSoundHalSystemTimers* fn_801F799C(); // radSoundHalSystemGet

extern "C" int fn_800FF94C(); // rand
#endif
// end TODO(header)

#include "radcore/radsoundclip.h" // IRadSoundPlayer, HAL stand-ins, radSoundHeader, radLinkedClass

// TODO(header): radsound HAL slots the radsoundclip.h stand-ins leave untyped (GetBuffer,
// GetPlaybackPosition, GetFormat, ClearAsync) and the buffer clear callback. Stand-in copies of
// IRadSoundHalVoice / IRadSoundHalBuffer under their own names; the voice / buffer creators'
// results are cast to them.
#ifndef RADSOUND_HAL_STREAM_TODO_DECLARED
#define RADSOUND_HAL_STREAM_TODO_DECLARED
class IRadSoundHalBufferClearCallback : public IRefCount {
public:
    virtual void OnBufferClearComplete() = 0; // 0x10
};

class IRadSoundHalBufferStream : public IRefCount {
public:
    virtual void Initialize(radSoundHeader* format, unsigned int frames, IRadMemoryObject* memory,
                            bool looping) = 0; // 0x10
    virtual void vf14() = 0;
    virtual unsigned int GetNumberOfFrames() = 0; // 0x18
    virtual radSoundHeader* GetFormat() = 0;      // 0x1C
    virtual void LoadAsync(IRadFile* source, unsigned int startFrame, unsigned int frames,
                           unsigned int sourceFrame, bool unk,
                           IRadSoundHalBufferLoadCallback* callback) = 0; // 0x20
    virtual void ClearAsync(unsigned int startFrame, unsigned int frames, bool unk,
                            IRadSoundHalBufferClearCallback* callback) = 0; // 0x24
};

class IRadSoundHalVoiceStream : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void SetBuffer(IRadSoundHalBufferStream* buffer) = 0; // 0x18
    virtual IRadSoundHalBufferStream* GetBuffer() = 0;            // 0x1C
    virtual void Play() = 0;                                      // 0x20
    virtual void Stop() = 0;                                      // 0x24
    virtual bool IsHardwarePlaying() = 0;                         // 0x28
    virtual void SetPlaybackPosition(unsigned int frame) = 0;     // 0x2C
    virtual unsigned int GetPlaybackPosition() = 0;               // 0x30
    virtual void SetVolume(float volume) = 0;                     // 0x34
    virtual void vf38() = 0;
    virtual void SetTrim(float trim) = 0; // 0x3C
    virtual float GetTrim() = 0;          // 0x40
    virtual void SetMuted(bool muted) = 0; // 0x44
    virtual void vf48() = 0;
    virtual void vf4C() = 0;
    virtual void vf50() = 0;
    virtual void SetPitch(float pitch) = 0; // 0x54
    virtual void vf58() = 0;
    virtual void vf5C() = 0;
    virtual void vf60() = 0;
    virtual void vf64() = 0;
    virtual void vf68() = 0;
    virtual void SetPositional(bool positional) = 0; // 0x6C
    virtual void vf70() = 0;
    virtual void SetPosition(const radSoundVector& position) = 0; // 0x74
    virtual void vf78() = 0;
    virtual void SetVelocity(const radSoundVector& velocity) = 0; // 0x7C
    virtual void vf80() = 0;
    virtual void SetOrientation(const radSoundVector& front, const radSoundVector& up) = 0; // 0x84
    virtual void vf88() = 0;
    virtual void SetMinMaxDistance(float min, float max) = 0; // 0x8C
    virtual void vf90() = 0;
    virtual void vf94(float value) = 0; // 0x94
    virtual void vf98() = 0;
    virtual void vf9C(float a, float b) = 0; // 0x9C
    virtual void vfA0() = 0;
};
#endif
// end TODO(header)

// Stream player states (GetState, passed to the state callbacks).
enum radSoundStreamPlayerState {
    radSoundStreamPlayerState_NoSource = 0,   // no data source
    radSoundStreamPlayerState_Loading = 1,    // reading the header / filling the buffer
    radSoundStreamPlayerState_QueuedPlay = 2, // Play while loading
    radSoundStreamPlayerState_Playing = 3,
    radSoundStreamPlayerState_PlayingEnd = 4, // playing, the end of the data is in the buffer
    radSoundStreamPlayerState_Stopped = 5     // buffer filled, not playing
};

typedef void (*radSoundStreamPlayerCallback)(void* userData, int state);

class IRadSoundStreamPlayer : public IRadSoundPlayer {
public:
    virtual void SetMemoryRegion(IRadSoundHalMemoryRegion* region) = 0; // 0x98
    virtual IRadSoundHalMemoryRegion* GetMemoryRegion() = 0;            // 0x9C
    virtual void SetBufferSize(unsigned int frames) = 0;                // 0xA0
    virtual unsigned int GetBufferSize() = 0;                           // 0xA4
    virtual void SetLooping(bool looping) = 0;                          // 0xA8
    virtual bool GetLooping() = 0;                                      // 0xAC
    virtual void SetFile(const char* fileName) = 0;                     // 0xB0 (0: no data source)
    virtual const char* GetFileName() = 0;                              // 0xB4
    virtual void SetDataSource(IRadFile* file) = 0;                     // 0xB8
    virtual IRadFile* GetDataSource() = 0;                              // 0xBC
    virtual void RegisterEventCallback(radSoundStreamPlayerCallback callback,
                                       void* userData) = 0; // 0xC0
    virtual void UnregisterEventCallback(radSoundStreamPlayerCallback callback,
                                         void* userData) = 0; // 0xC4
    virtual radSoundStreamPlayerState GetState() = 0;         // 0xC8
    virtual void vfCC(void* callback, void* userData) = 0;    // 0xCC (stored, never called here)
};

extern "C" IRadSoundStreamPlayer* fn_801F51AC(radMemoryAllocator allocator); // radSoundStreamPlayerCreate

class radSoundStreamPlayer : public IRadSoundStreamPlayer,
                             public IRadSoundHalBufferLoadCallback,
                             public IRadSoundHalBufferClearCallback,
                             public IRadTimerCallback,
                             public IRadFileCompletionCallback,
                             public radLinkedClass<radSoundStreamPlayer>,
                             public radRefCount {
public:
    radSoundStreamPlayer(radMemoryAllocator allocator);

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
    virtual IRefCount* vf94(); // returns the playback time in ms (see the .cpp)
    virtual void SetMemoryRegion(IRadSoundHalMemoryRegion* region);
    virtual IRadSoundHalMemoryRegion* GetMemoryRegion();
    virtual void SetBufferSize(unsigned int frames);
    virtual unsigned int GetBufferSize();
    virtual void SetLooping(bool looping);
    virtual bool GetLooping();
    virtual void SetFile(const char* fileName);
    virtual const char* GetFileName();
    virtual void SetDataSource(IRadFile* file);
    virtual IRadFile* GetDataSource();
    virtual void RegisterEventCallback(radSoundStreamPlayerCallback callback, void* userData);
    virtual void UnregisterEventCallback(radSoundStreamPlayerCallback callback, void* userData);
    virtual radSoundStreamPlayerState GetState();
    virtual void vfCC(void* callback, void* userData);

    virtual void Service();       // 0x124 (refill both halves)
    virtual int fn_801F51A4();    // 0x128 (returns 0)
    virtual ~radSoundStreamPlayer();
    virtual void OnBufferLoadComplete();
    virtual void OnBufferClearComplete();
    virtual void OnTimerDone(unsigned int elapsedTime, void* userData);
    virtual void OnFileOperationsComplete(void* userData);

    void StartVoice();
    void StopVoice();
    void SetState(radSoundStreamPlayerState state);
    void FillHalf(int half);
    void OnBufferOperationComplete();

    bool m_looping;                                // 0x28
    unsigned int m_bufferSize;                     // 0x2C (frames, default 0x31380)
    unsigned int m_bufferOperations;               // 0x30 (outstanding loads / clears)
    unsigned int m_sourceFrame;                    // 0x34 (next frame to read from the file)
    unsigned int m_endFrame;                       // 0x38 (buffer frame the data ends at, -1: none)
    unsigned int m_playbackPosition;               // 0x3C (voice position at the last update)
    bool m_servicing;                              // 0x40
    radSoundStreamPlayerState m_state;             // 0x44
    void* m_pCallbackCC;                           // 0x48
    void* m_pCallbackCCUserData;                   // 0x4C
    unsigned int m_fileOperations;                 // 0x50 (outstanding header reads)
    ref<IRadSoundHalMemoryRegion> m_xMemoryRegion; // 0x54
    ref<IRadFile> m_xFile;                         // 0x58
    ref<IRadSoundHalVoiceStream> m_xVoice;         // 0x5C
    ref<IRadObjectList> m_xCallbacks;              // 0x60 (IRadWeakCallbackWrapper)
    ref<IRadTimer> m_xTimer;                       // 0x64
    ref<radSoundHeader> m_xHeader;                 // 0x68
};

#endif
