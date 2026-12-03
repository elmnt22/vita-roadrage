#ifndef RADCORE_RADSOUNDVOICEGCN_H
#define RADCORE_RADSOUNDVOICEGCN_H

// radsound GameCube HAL: the HAL system (AX / ARAM setup, aux effects, load queue, timers), the
// HAL voice (one AX voice per buffer channel, software positional), and the AXFX standard reverb
// aux effect. GameCube-only backend.
//
// TUs (.text / .data / small data):
//   HAL system   0x801F6EE4-0x801F7A7C / 0x80268E50-0x80268F98 (approx.) / .sdata2 0x802ABF98,
//                .sbss 0x802A9B70 (s_pInstance)
//   HAL voice    0x801F7A7C-0x801F97B4 (__sinit 0x801F9734, thunks 0x801F978C-0x801F97B4),
//                .ctors 0x801FC5C0, .data 0x80268F98-0x80269298 (approx.), .sdata 0x802A8B00-
//                0x802A8B28, .sdata2 0x802ABFA0-0x802ABFE0, .sbss 0x802A9B78-0x802A9B80,
//                .bss 0x802A01A8 (destructor chain entry)
//   std reverb   0x801F97B4-0x801F9D84 / 0x80269298-0x80269518 / .sdata2 0x802ABFE0-0x802AC004

// radsoundutil.h's TODO(header) block declares fn_801F799C with a stand-in return type
// (IRadSoundHalSystemTimers); skip that block here (this header declares the real one).
#define RADSOUND_STREAMPLAYER_TODO_DECLARED
#include "radcore/radsoundhallistener.h" // radSoundVector, IRadSoundSoftwareListener, ref<T>
#include "radcore/radmemory.h"           // IRadMemoryObject
#include "sdk/ax.h"                      // AXVPB, AXFX_REVERBSTD

class IRadSoundHalSystem;
class IRadSoundHalBuffer;
class IRadSoundHalEffect;

// HAL system singleton accessors (kept on their fn_ names: other units call them so).
extern "C" {
IRadSoundHalSystem* fn_801F799C();                // radSoundHalSystemGet
void fn_801F79A4(radMemoryAllocator allocator);   // radSoundHalSystemInitialize
void fn_801F79D8();                               // radSoundHalSystemTerminate
}

// TODO(header): radcore radLinkedClass<T> (radlinkedclass.hpp): every instance of T is linked
// into a static list. Same copy (and guard) as radcore/radsoundclip.h.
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

// TODO(header): radsound GameCube buffer / memory region / object base (C's units
// radSoundObjectGcn / radSoundBufferGcn and the memory region TU around 0x801EFD84; only what the
// HAL system and voice use). radcore/radsoundclip.h has partial copies of IRadSoundHalBuffer,
// radSoundHeader, IRadSoundHalMemoryRegion and IRadSoundHalLoadQueueCallback (with other slot
// names), so the two headers can't be included together until those move to one shared header.
#ifndef RADSOUND_GCN_OBJECT_TODO_DECLARED
#define RADSOUND_GCN_OBJECT_TODO_DECLARED

// The audio format data a buffer was loaded with (the sound file header).
struct radSoundHeaderData {
    unsigned int m_00;            // 0x0
    char m_encoding[4];           // 0x4 "PCM ", "VAG ", "PCMB" or "XADP"
    unsigned int m_numChannels;   // 0x8
    unsigned int m_bitsPerSample; // 0xC
    unsigned int m_sampleRate;    // 0x10
};

class radSoundHeader : public IRefCount {
public:
    char m_pad04[0xC];           // 0x4
    radSoundHeaderData* m_pData; // 0x10
};

class IRadSoundHalBuffer : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual bool GetLooping() = 0;                // 0x14
    virtual unsigned int GetNumberOfFrames() = 0; // 0x18
    virtual radSoundHeader* GetFormat() = 0;      // 0x1C
};

class radSoundBufferGcn;

extern "C" {
// radSoundBufferGcn: ARAM sample address of one channel / memory used.
unsigned int fn_801F5808(IRadSoundHalBuffer* buffer, unsigned int channel);
unsigned int fn_801F57C4(radSoundBufferGcn* buffer);
void fn_801F6894(unsigned int size, radMemoryAllocator allocator); // async loader init
void fn_801F68F4();                                                // async loader terminate
void fn_801F6E24(void* data, void* context);                       // default (silent) aux callback
}

// Only the linked list link is used here (radLinkedClass<radSoundBufferGcn> at 0x4).
class radSoundBufferGcn : public IRadSoundHalBuffer, public radLinkedClass<radSoundBufferGcn> {
};

class IRadSoundHalMemoryRegion : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual void CreateMemoryObject(IRadMemoryObject** object, unsigned int size) = 0; // 0x14
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void GetStats(unsigned int* freeBytes, unsigned int* unk1, unsigned int* unk2,
                          bool unk3) = 0; // 0x28
};

extern "C" {
void fn_801EFD84();                              // memory region system init
void fn_801EFD88(unsigned int address, unsigned int size, unsigned int alignment,
                 radMemoryAllocator allocator);  // root (ARAM) memory region init
void fn_801EFE0C();                              // memory region system terminate
IRadSoundHalMemoryRegion* fn_801EFEA0();         // root memory region
}

class IRadSoundHalLoadQueueCallback : public IRefCount {
public:
    virtual void OnLoadQueueComplete() = 0; // 0x10
};

// end TODO(header) (continued below)

// HAL system interface (owned here).
struct radSoundHalSystemStats {
    unsigned int m_numBuffers;              // 0x0
    unsigned int m_numVoices;               // 0x4
    unsigned int m_numVoicesPlaying;        // 0x8
    unsigned int m_numPositionalVoices;     // 0xC
    unsigned int m_numPositionalVoicesPlaying; // 0x10
    unsigned int m_bufferMemory;            // 0x14
    unsigned int m_unk18;                   // 0x18
    unsigned int m_memoryFree;              // 0x1C
};

enum radSoundOutputMode {
    radSoundOutputMode_Mono = 0,
    radSoundOutputMode_Stereo = 1
};

class IRadSoundHalSystem : public IRefCount {
public:
    virtual void Initialize(unsigned int soundMemorySize, radMemoryAllocator allocator) = 0; // 0x10
    virtual IRadSoundHalMemoryRegion* GetRootMemoryRegion() = 0;                    // 0x14
    virtual radMemoryAllocator GetAllocator() = 0;                                  // 0x18
    virtual void SetAuxEffect(unsigned int aux, IRadSoundHalEffect* effect) = 0;    // 0x1C
    virtual IRadSoundHalEffect* GetAuxEffect(unsigned int aux) = 0;                 // 0x20
    virtual void SetAuxGain(unsigned int aux, float gain) = 0;                      // 0x24
    virtual float GetAuxGain(unsigned int aux) = 0;                                 // 0x28
    virtual void SetOutputMode(radSoundOutputMode mode) = 0;                        // 0x2C
    virtual radSoundOutputMode GetOutputMode() = 0;                                 // 0x30
    virtual void Service() = 0;                                                     // 0x34
    virtual void ServiceOncePerFrame() = 0;                                         // 0x38
    virtual IRadTimerList* GetRootTimerList() = 0;                                  // 0x3C
    virtual void AddToLoadQueue(IRadSoundHalLoadQueueCallback* callback) = 0;       // 0x40
    virtual void RemoveFromLoadQueue(IRadSoundHalLoadQueueCallback* callback) = 0;  // 0x44
    virtual void GetStats(radSoundHalSystemStats* stats) = 0;                       // 0x48
};

// TODO(header) (continued): radSoundObjectGcn / radSoundEffectGcn (C's units).
// Base of the GameCube HAL objects: holds a reference on the HAL system while alive.
class radSoundObjectGcn : public radRefCount {
public:
    radSoundObjectGcn() : radRefCount(0) { fn_801F799C()->AddRef(); }
    virtual ~radSoundObjectGcn() { fn_801F799C()->Release(); }
};

class IRadSoundHalEffect : public IRefCount {
public:
    virtual void SetGain(float gain) = 0;       // 0x10
    virtual float GetGain() = 0;                // 0x14
    virtual void SetEnabled(bool enabled) = 0;  // 0x18
    virtual bool GetEnabled() = 0;              // 0x1C
};

typedef void (*radSoundAuxCallback)(void* data, void* context);

// Base of the GameCube aux effects (constructor inline; destructor 0x801F6E28 in C's unit).
class radSoundEffectGcn : public IRadSoundHalEffect, public radSoundObjectGcn {
public:
    radSoundEffectGcn()
        : m_auxIndex((unsigned int)-1), m_gain(1.0f), m_auxGain(0.0f), m_enabled(true),
          m_dirty(-1) {}
    virtual void AddRef() = 0;  // 0x8 (resolves IRefCount vs radRefCount)
    virtual void Release() = 0; // 0xC
    virtual ~radSoundEffectGcn();

    virtual void Attach() = 0;                                                 // 0x30
    virtual void Update() = 0;                                                 // 0x34
    virtual void Detach() = 0;                                                 // 0x38
    virtual void GetCallback(radSoundAuxCallback* callback, void** context) = 0; // 0x3C

    // In the HAL system TU.
    void RegisterAuxCallback();   // 0x801F772C
    void UnregisterAuxCallback(); // 0x801F77A8

    void SetAuxGain(float gain) {
        if (m_auxGain != gain) {
            m_auxGain = gain;
            m_dirty |= 1;
        }
    }
    void SetParameter(float* parameter, float value, float min, float max) {
        if (value < min) {
            value = min;
        } else if (value > max) {
            value = max;
        }
        if (*parameter != value) {
            *parameter = value;
            m_dirty |= 2;
        }
    }

    unsigned int m_auxIndex; // 0x10 (-1: not attached)
    float m_gain;            // 0x14
    float m_auxGain;         // 0x18 (the HAL system's gain of the aux bus)
    bool m_enabled;          // 0x1C
    int m_dirty;             // 0x20 (1: gain changed, 2: parameters changed)
};
#endif
// end TODO(header)

// ---------------------------------------------------------------------------------------------
// HAL system

class radSoundHalSystem : public IRadSoundHalSystem, public radRefCount {
public:
    radSoundHalSystem();

    IMPLEMENT_REFCOUNTED(radSoundHalSystem)
    virtual void Initialize(unsigned int soundMemorySize, radMemoryAllocator allocator);
    virtual IRadSoundHalMemoryRegion* GetRootMemoryRegion();
    virtual radMemoryAllocator GetAllocator();
    virtual void SetAuxEffect(unsigned int aux, IRadSoundHalEffect* effect);
    virtual IRadSoundHalEffect* GetAuxEffect(unsigned int aux);
    virtual void SetAuxGain(unsigned int aux, float gain);
    virtual float GetAuxGain(unsigned int aux);
    virtual void SetOutputMode(radSoundOutputMode mode);
    virtual radSoundOutputMode GetOutputMode();
    virtual void Service();
    virtual void ServiceOncePerFrame();
    virtual IRadTimerList* GetRootTimerList();
    virtual void AddToLoadQueue(IRadSoundHalLoadQueueCallback* callback);
    virtual void RemoveFromLoadQueue(IRadSoundHalLoadQueueCallback* callback);
    virtual void GetStats(radSoundHalSystemStats* stats);

    virtual void ServiceLoadQueue(); // 0x58 (appended)
    virtual ~radSoundHalSystem();

    void SetOutputMode(radSoundOutputMode mode, bool setHardware);
    void UpdateAuxEffects();

    static radSoundHalSystem* s_pInstance; // .sbss 0x802A9B70

    unsigned int m_loadsInProgress;           // 0x10
    radMemoryAllocator m_allocator;           // 0x14
    float m_auxGain[2];                       // 0x18
    unsigned int m_aramBase;                  // 0x20
    radSoundOutputMode m_outputMode;          // 0x24
    ref<IRadTimerList> m_xTimerList;          // 0x28
    ref<IRadObjectList> m_xLoadQueue;         // 0x2C (IRadSoundHalLoadQueueCallback)
    ref<IRefCount> m_xUnk30;                  // 0x30 (never set here)
    ref<radSoundEffectGcn> m_xAuxEffects[2];  // 0x34
};

// ---------------------------------------------------------------------------------------------
// HAL voice

class IRadSoundHalVoice : public IRefCount {
public:
    virtual void SetPriority(unsigned int priority) = 0;           // 0x10
    virtual unsigned int GetPriority() = 0;                        // 0x14
    virtual void SetBuffer(IRadSoundHalBuffer* buffer) = 0;        // 0x18
    virtual IRadSoundHalBuffer* GetBuffer() = 0;                   // 0x1C
    virtual void Play() = 0;                                       // 0x20
    virtual void Stop() = 0;                                       // 0x24
    virtual bool IsHardwarePlaying() = 0;                          // 0x28
    virtual void SetPlaybackPosition(unsigned int frame) = 0;      // 0x2C
    virtual unsigned int GetPlaybackPosition() = 0;                // 0x30
    virtual void SetVolume(float volume) = 0;                      // 0x34
    virtual float GetVolume() = 0;                                 // 0x38
    virtual void SetTrim(float trim) = 0;                          // 0x3C
    virtual float GetTrim() = 0;                                   // 0x40
    virtual void SetMuted(bool muted) = 0;                         // 0x44
    virtual bool GetMuted() = 0;                                   // 0x48
    virtual void SetPan(float pan) = 0;                            // 0x4C
    virtual float GetPan() = 0;                                    // 0x50
    virtual void SetPitch(float pitch) = 0;                        // 0x54
    virtual float GetPitch() = 0;                                  // 0x58
    virtual void SetAuxMode(unsigned int aux, int mode) = 0;       // 0x5C
    virtual int GetAuxMode(unsigned int aux) = 0;                  // 0x60
    virtual void SetAuxGain(unsigned int aux, float gain) = 0;     // 0x64
    virtual float GetAuxGain(unsigned int aux) = 0;                // 0x68
    virtual void SetPositional(bool positional) = 0;               // 0x6C
    virtual bool GetPositional() = 0;                              // 0x70
    virtual void SetPosition(const radSoundVector& position) = 0;  // 0x74
    virtual void GetPosition(radSoundVector* position) = 0;        // 0x78
    virtual void SetVelocity(const radSoundVector& velocity) = 0;  // 0x7C
    virtual void GetVelocity(radSoundVector* velocity) = 0;        // 0x80
    virtual void SetOrientation(const radSoundVector& front,
                                const radSoundVector& top) = 0;    // 0x84
    virtual void GetOrientation(radSoundVector* front, radSoundVector* top) = 0; // 0x88
    virtual void SetMinMaxDistance(float min, float max) = 0;      // 0x8C
    virtual void GetMinMaxDistance(float* min, float* max) = 0;    // 0x90
    virtual void SetConeOutsideVolume(float volume) = 0;           // 0x94
    virtual float GetConeOutsideVolume() = 0;                      // 0x98
    virtual void SetConeAngles(float inside, float outside) = 0;   // 0x9C
    virtual void GetConeAngles(float* inside, float* outside) = 0; // 0xA0
};
extern "C" IRadSoundHalVoice* fn_801F9694(radMemoryAllocator allocator); // radSoundHalVoiceCreate

// Aux send modes (SetAuxMode).
enum {
    radSoundAuxMode_Off = 0,
    radSoundAuxMode_PreVolume = 1,  // sends the pan / trim / mute gain
    radSoundAuxMode_PostVolume = 2, // 2 and 3 also apply the voice volume
    radSoundAuxMode_PostVolume3 = 3
};

// The software positional data of one voice (filled in by the listener; layout of the
// listener's radSoundPositionalInfo).
class radSoundSoftwarePositionalInformation : public radObject {
public:
    radSoundSoftwarePositionalInformation() {
        m_position.x = 0.0f;
        m_position.y = 0.0f;
        m_position.z = 0.0f;
        m_velocity.x = 0.0f;
        m_velocity.y = 0.0f;
        m_velocity.z = 0.0f;
        m_top.x = 0.0f;
        m_top.y = 1.0f;
        m_top.z = 0.0f;
        m_front.x = 0.0f;
        m_front.y = 0.0f;
        m_front.z = 1.0f;
        m_coneInsideAngle = 360.0f;
        m_coneOutsideAngle = 360.0f;
        m_coneOutsideVolume = 1.0f;
        m_minDistance = 1.0f;
        m_maxDistance = 3.4028235e38f;
        m_volume = 1.0f;
        m_pan = 0.0f;
        m_frontBack = 0.0f;
        m_pitch = 1.0f;
    }
    virtual ~radSoundSoftwarePositionalInformation() {}

    radSoundVector m_position;  // 0x8
    radSoundVector m_velocity;  // 0x14
    radSoundVector m_top;       // 0x20
    radSoundVector m_front;     // 0x2C
    float m_coneInsideAngle;    // 0x38 (degrees)
    float m_coneOutsideAngle;   // 0x3C (degrees)
    float m_coneOutsideVolume;  // 0x40
    float m_minDistance;        // 0x44
    float m_maxDistance;        // 0x48
    float m_volume;             // 0x4C out
    float m_pan;                // 0x50 out
    float m_frontBack;          // 0x54 out
    float m_pitch;              // 0x58 out (doppler)
};

// A source the software listener positions (registered with AddPositionalSource; the listener
// header calls it IRadSoundSoftwarePositional, without the IRefCount slots).
class IRadSoundSoftwarePositionalEntity : public IRefCount {
public:
    virtual radSoundSoftwarePositionalInformation* GetPositionalInfo() = 0; // 0x10 (0: skip)
    virtual void OnPositionalInfoChanged() = 0;                             // 0x14
};

class radSoundVoiceGcn : public IRadSoundHalVoice,
                         public IRadSoundSoftwarePositionalEntity,
                         public radLinkedClass<radSoundVoiceGcn>,
                         public radSoundObjectGcn {
public:
    radSoundVoiceGcn();

    virtual void AddRef() { radRefCount::AddRef(); }
    virtual void Release() { radRefCount::Release(); }
    virtual void SetPriority(unsigned int priority);
    virtual unsigned int GetPriority();
    virtual void SetBuffer(IRadSoundHalBuffer* buffer);
    virtual IRadSoundHalBuffer* GetBuffer();
    virtual void Play();
    virtual void Stop();
    virtual bool IsHardwarePlaying();
    virtual void SetPlaybackPosition(unsigned int frame);
    virtual unsigned int GetPlaybackPosition();
    virtual void SetVolume(float volume);
    virtual float GetVolume();
    virtual void SetTrim(float trim);
    virtual float GetTrim();
    virtual void SetMuted(bool muted);
    virtual bool GetMuted();
    virtual void SetPan(float pan);
    virtual float GetPan();
    virtual void SetPitch(float pitch);
    virtual float GetPitch();
    virtual void SetAuxMode(unsigned int aux, int mode);
    virtual int GetAuxMode(unsigned int aux);
    virtual void SetAuxGain(unsigned int aux, float gain);
    virtual float GetAuxGain(unsigned int aux);
    virtual void SetPositional(bool positional);
    virtual bool GetPositional();
    virtual void SetPosition(const radSoundVector& position);
    virtual void GetPosition(radSoundVector* position);
    virtual void SetVelocity(const radSoundVector& velocity);
    virtual void GetVelocity(radSoundVector* velocity);
    virtual void SetOrientation(const radSoundVector& front, const radSoundVector& top);
    virtual void GetOrientation(radSoundVector* front, radSoundVector* top);
    virtual void SetMinMaxDistance(float min, float max);
    virtual void GetMinMaxDistance(float* min, float* max);
    virtual void SetConeOutsideVolume(float volume);
    virtual float GetConeOutsideVolume();
    virtual void SetConeAngles(float inside, float outside);
    virtual void GetConeAngles(float* inside, float* outside);

    virtual ~radSoundVoiceGcn();
    virtual radSoundSoftwarePositionalInformation* GetPositionalInfo();
    virtual void OnPositionalInfoChanged();

    void StartVoices();
    void UpdatePitch();
    void UpdateMix();
    void UpdateAddresses();
    void AcquireVoices();
    void FreeVoices();

    // Gain of each aux bus's effect (the HAL system's aux gain times the effect gain).
    static void SetEffectAuxGain(unsigned int aux, float gain);
    static float s_effectAuxGain[2]; // .sdata 0x802A8B00

    unsigned int m_priority;                     // 0x1C
    float m_pan;                                 // 0x20
    float m_unk24;                               // 0x24
    float m_volume;                              // 0x28
    float m_trim;                                // 0x2C
    float m_pitch;                               // 0x30
    bool m_muted;                                // 0x34
    int m_auxMode[2];                            // 0x38
    float m_auxGain[2];                          // 0x40
    unsigned int m_playbackPosition;             // 0x48 (frames; while no AX voice)
    AXVPB* m_voices[2];                          // 0x4C (one per buffer channel)
    radSoundSoftwarePositionalInformation* m_pPositional; // 0x54 (0: not positional)
    ref<IRadSoundHalBuffer> m_xBuffer;           // 0x58
};

extern "C" {
void fn_801F7A8C(); // creates the silent ARAM buffer (HAL system Initialize)
void fn_801F7B54(); // releases it (HAL system destructor)
}

// ---------------------------------------------------------------------------------------------
// AXFX standard reverb aux effect

class IRadSoundEffectStdReverbGcn : public IRadSoundHalEffect {
public:
    virtual void SetPreDelay(float preDelay) = 0;     // 0x20
    virtual float GetPreDelay() = 0;                  // 0x24
    virtual void SetTime(float time) = 0;             // 0x28
    virtual float GetTime() = 0;                      // 0x2C
    virtual void SetColoration(float coloration) = 0; // 0x30
    virtual float GetColoration() = 0;                // 0x34
    virtual void SetDamping(float damping) = 0;       // 0x38
    virtual float GetDamping() = 0;                   // 0x3C
};
extern "C" IRadSoundEffectStdReverbGcn* fn_801F9C10(radMemoryAllocator allocator); // create

class radSoundEffectStdReverbGcn : public IRadSoundEffectStdReverbGcn, public radSoundEffectGcn {
public:
    radSoundEffectStdReverbGcn();

    virtual void AddRef() { radRefCount::AddRef(); }
    virtual void Release() { radRefCount::Release(); }
    virtual void SetGain(float gain);
    virtual float GetGain();
    virtual void SetEnabled(bool enabled);
    virtual bool GetEnabled();
    virtual void SetPreDelay(float preDelay);
    virtual float GetPreDelay();
    virtual void SetTime(float time);
    virtual float GetTime();
    virtual void SetColoration(float coloration);
    virtual float GetColoration();
    virtual void SetDamping(float damping);
    virtual float GetDamping();

    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void GetCallback(radSoundAuxCallback* callback, void** context);

    unsigned int m_unk28;    // 0x28 (never touched)
    AXFX_REVERBSTD m_reverb; // 0x2C
};

#endif
