#ifndef RADCORE_RADSOUNDUTIL_H
#define RADCORE_RADSOUNDUTIL_H

// radsound utility objects: the juke box, fade, multiplier, knob, play list (+ item), channel
// switch and envelope. Portable code; the GameCube build registers their factories (with the
// HAL ones) in fn_801EC7F0 so scripts can create them by class name.
//
// TUs (.text / .data):
//   radSoundJukeBox       0x801EA8D0-0x801EB4F8 / 0x802668D0-0x80266A50
//   radSoundFade          0x801EB4F8-0x801EC104 / 0x80266A50-0x80266BD8
//   radSoundMultiplier    0x801EC104-0x801EC4C4 / 0x80266BD8-0x80266CF0
//   radSoundKnob          0x801EC4C4-0x801EC7F0 / 0x80266CF0-0x80266DE8
//   (factory registration) 0x801EC7F0-0x801EC8EC / 0x80266DE8-0x80266F78
//   radSoundPlayList      0x801EC8EC-0x801ED048 / 0x80266F78-0x80267128 (+ radSoundPlayListItem)
//   radSoundChannelSwitch 0x801ED048-0x801ED42C / 0x80267128-0x80267250
//   radSoundUtilEnvelope  0x801ED42C-0x801ED864 / 0x80267250-0x80267358
//
// Game stand-ins that predate this header (not switched yet): game/GlobalSound.h IRadSoundFader
// (= IRadSoundFade, slot names below), game/ragePlayList.h / game/masterVolumeKnob.h are game
// classes of their own (not radsound ones).

// TODO(header): radcore ref<T> smart pointer (radobject.hpp); same as the copy in
// radcore/radcontrollergcn.h (slot-taking operator& / Get()), which radobjectbtree.h's copy lacks.
#if !defined(RADCORE_REF_DEFINED) && !defined(TODO_HEADER_RADCORE_REF) &&     !defined(RADCORE_REF_ONLY_TODO_DECLARED)
#define RADCORE_REF_DEFINED
#define RADCORE_REF_ONLY_TODO_DECLARED
template <class T>
class ref {
public:
    ref() : m_p(0) {}
    ref(T* p) : m_p(p) {
        if (m_p) {
            m_p->AddRef();
        }
    }
    ref(const ref& r) : m_p(r.m_p) {
        if (m_p) {
            m_p->AddRef();
        }
    }
    ~ref() {
        if (m_p) {
            T* p = m_p;
            m_p = 0;
            p->Release();
        }
    }
    T* operator=(T* p) {
        if (m_p != p) {
            T* old = m_p;
            m_p = p;
            if (m_p) {
                m_p->AddRef();
            }
            if (old) {
                old->Release();
            }
        }
        return m_p;
    }
    ref& operator=(const ref& r) {
        if (m_p != r.m_p) {
            if (m_p) {
                m_p->Release();
            }
            m_p = r.m_p;
            if (m_p) {
                m_p->AddRef();
            }
        }
        return *this;
    }
    T** operator&() {
        T** pp = &m_p;
        return pp;
    }
    operator T*() const { return m_p; }
    T* operator->() const { return m_p; }
    // Same as operator->, but the inlined local costs the caller a stack slot (as in
    // game/ragePlayList.h); the original frames need exactly one such slot per call site written
    // with Get() here. The real source construct is unknown.
    T* Get() const {
        T* p = m_p;
        return p;
    }

    T* m_p; // 0x0
};
#endif
// end TODO(header)

#include "radcore/radobjectlist.h" // IRadObjectList, radObjectListCreate, ref<T>, radRefCount
#include "radcore/radtimer.h"      // IRadTimer, IRadTimerList, IRadTimerCallback
#include "radcore/radfile.h"       // IRadFile, fn_801DA96C (radFileOpen)
#include "radcore/radtypeinfo.h"   // IRadTypeInfoDistributor, radTypeInfoDistributorCreate


// TODO(header): radsound stream player / HAL system (only the slots used here). game/GlobalSound.h
// carries its own partial copies of these (different slot names).
#ifndef RADSOUND_STREAMPLAYER_TODO_DECLARED
#define RADSOUND_STREAMPLAYER_TODO_DECLARED
typedef void (*radSoundStreamPlayerCallback)(void* userData, int event);

class IRadSoundStreamPlayer : public IRefCount {
public:
    virtual void Play(unsigned int unk) = 0; // 0x10
    virtual void Stop() = 0;                 // 0x14
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void SetTrim(float trim) = 0; // 0x2C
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
    virtual void vf98() = 0;
    virtual void vf9C() = 0;
    virtual void vfA0(unsigned int value) = 0; // 0xA0 (forwarded by the juke box)
    virtual void vfA4(unsigned int value) = 0; // 0xA4 (forwarded by the juke box)
    virtual void vfA8() = 0;
    virtual void vfAC() = 0;
    virtual void SetFile(const char* fileName) = 0; // 0xB0 (0: no data source)
    virtual void vfB4() = 0;                        // 0xB4 (forwarded by the juke box)
    virtual void SetDataSource(IRadFile* file) = 0; // 0xB8
    virtual void vfBC() = 0;
    virtual void RegisterEventCallback(radSoundStreamPlayerCallback callback,
                                       void* userData) = 0; // 0xC0
    virtual void UnregisterEventCallback(radSoundStreamPlayerCallback callback,
                                         void* userData) = 0; // 0xC4
    virtual int GetState() = 0;                               // 0xC8 (0: stopped)
};
extern "C" IRadSoundStreamPlayer* fn_801F51AC(radMemoryAllocator allocator); // radSoundStreamPlayerCreate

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

extern "C" int fn_800FF94C();                                // rand
#endif
// end TODO(header)

// Fade states (IRadSoundFade::GetState, passed to the fade callbacks).
enum radSoundFadeState {
    radSoundFadeState_Max = 0,       // at the max value
    radSoundFadeState_Min = 1,       // at the min value
    radSoundFadeState_ToMax = 2,     // fading towards max
    radSoundFadeState_ToMin = 3      // fading towards min
};

typedef void (*radSoundFadeCallback)(void* userData, int state);

// Fades a float between min and max over the fade time and distributes it to the added objects.
class IRadSoundFade : public IRefCount {
public:
    virtual void SetRange(float min, float max) = 0;                       // 0x10
    virtual void GetRange(float* min, float* max) = 0;                     // 0x14
    virtual void SetFadeTime(unsigned int milliseconds) = 0;               // 0x18
    virtual unsigned int GetFadeTime() = 0;                                // 0x1C
    virtual void SetUpdateInterval(unsigned int milliseconds) = 0;         // 0x20
    virtual unsigned int GetUpdateInterval() = 0;                          // 0x24
    virtual void SetValue(float value) = 0;                                // 0x28
    virtual float GetValue() = 0;                                          // 0x2C
    virtual void AddObject(IRefCount* object, const char* method) = 0;     // 0x30
    virtual void RemoveObject(IRefCount* object, const char* method) = 0;  // 0x34
    virtual void Fade(bool toMax) = 0;                                     // 0x38
    virtual void RegisterCallback(radSoundFadeCallback callback, void* userData) = 0;   // 0x3C
    virtual void UnregisterCallback(radSoundFadeCallback callback, void* userData) = 0; // 0x40
    virtual radSoundFadeState GetState() = 0;                              // 0x44
};

class IRadSoundPlayListItem : public IRefCount {
public:
    virtual void SetFileName(const char* fileName) = 0; // 0x10
    virtual const char* GetFileName() = 0;              // 0x14
    virtual void SetTrim(float trim) = 0;               // 0x18
    virtual float GetTrim() = 0;                        // 0x1C
};

class IRadSoundPlayList : public IRefCount {
public:
    virtual void AddFile(const char* fileName, float trim) = 0;  // 0x10
    virtual void AddItem(IRadSoundPlayListItem* item) = 0;       // 0x14
    virtual void Shuffle() = 0;                                  // 0x18
    virtual IRadSoundPlayListItem* GetNext() = 0;                // 0x1C
};

// Streams the items of a play list one after the other, fading between them.
class IRadSoundJukeBox : public IRefCount {
public:
    virtual void SetCacheSize(unsigned int size) = 0;            // 0x10 (0: stream by file name)
    virtual unsigned int GetCacheSize() = 0;                     // 0x14
    virtual void vf18(unsigned int value) = 0;                   // 0x18 (stream player slot 0xA0)
    virtual void vf1C(unsigned int value) = 0;                   // 0x1C (stream player slot 0xA4)
    virtual void SetTrim(float trim) = 0;                        // 0x20
    virtual float GetTrim() = 0;                                 // 0x24
    virtual void SetFadeTime(unsigned int milliseconds) = 0;     // 0x28
    virtual unsigned int GetFadeTime() = 0;                      // 0x2C
    virtual void SetPlayList(IRadSoundPlayList* playList) = 0;   // 0x30
    virtual IRadSoundPlayList* GetPlayList() = 0;                // 0x34
    virtual void Play() = 0;                                     // 0x38
    virtual void Stop() = 0;                                     // 0x3C
    virtual void vf40() = 0;                                     // 0x40 (stream player slot 0xB4)
};

// Distributes value a * value b.
class IRadSoundMultiplier : public IRefCount {
public:
    virtual void AddObject(IRefCount* object, const char* method) = 0;    // 0x10
    virtual void RemoveObject(IRefCount* object, const char* method) = 0; // 0x14
    virtual void SetValueA(float value) = 0;                              // 0x18
    virtual float GetValueA() = 0;                                        // 0x1C
    virtual void SetValueB(float value) = 0;                              // 0x20
    virtual float GetValueB() = 0;                                        // 0x24
    virtual float GetValue() = 0;                                         // 0x28
};

class IRadSoundKnob : public IRefCount {
public:
    virtual void AddObject(IRefCount* object, const char* method) = 0;    // 0x10
    virtual void RemoveObject(IRefCount* object, const char* method) = 0; // 0x14
    virtual void SetValue(float value) = 0;                               // 0x18
    virtual float GetValue() = 0;                                         // 0x1C
};

// Distributes value a while switched on, value b while off.
class IRadSoundChannelSwitch : public IRefCount {
public:
    virtual void SetValueA(float value) = 0;                              // 0x10
    virtual float GetValueA() = 0;                                        // 0x14
    virtual void SetValueB(float value) = 0;                              // 0x18
    virtual float GetValueB() = 0;                                        // 0x1C
    virtual void SetSwitch(bool on) = 0;                                  // 0x20
    virtual bool GetSwitch() = 0;                                         // 0x24
    virtual void AddObject(IRefCount* object, const char* method) = 0;    // 0x28
    virtual void RemoveObject(IRefCount* object, const char* method) = 0; // 0x2C
};

// Piecewise linear function of (x, y) points.
class IRadSoundUtilEnvelope : public IRefCount {
public:
    virtual void AddPoint(float x, float y) = 0; // 0x10
    virtual void RemovePoint(float x) = 0;       // 0x14
    virtual void Clear() = 0;                    // 0x18
    virtual float GetValue(float x) = 0;         // 0x1C
};

IRadSoundJukeBox* radSoundJukeBoxCreate(radMemoryAllocator allocator);             // 0x801EB448
IRadSoundFade* radSoundFadeCreate(radMemoryAllocator allocator);                   // 0x801EB4F8
IRadSoundMultiplier* radSoundMultiplierCreate(radMemoryAllocator allocator);       // 0x801EC104
IRadSoundKnob* radSoundKnobCreate(radMemoryAllocator allocator);                   // 0x801EC4C4
IRadSoundPlayList* radSoundPlayListCreate(radMemoryAllocator allocator);           // 0x801EC8EC
IRadSoundPlayListItem* radSoundPlayListItemCreate(radMemoryAllocator allocator);   // 0x801EC9B8
IRadSoundChannelSwitch* radSoundChannelSwitchCreate(radMemoryAllocator allocator); // 0x801ED048
IRadSoundUtilEnvelope* radSoundUtilEnvelopeCreate(radMemoryAllocator allocator);   // 0x801ED7BC

// Registers the radsound class factories (HAL objects and the utilities above) by class name.
// Kept on its fn_ name: game/GlobalSound.cpp calls it that way.
extern "C" void fn_801EC7F0();

#endif
