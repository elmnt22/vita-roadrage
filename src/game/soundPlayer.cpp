// soundPlayer TU: .text 0x80067904-0x8006A870, .data 0x8020E3D0-0x8020E624,
// .sdata 0x802A1F88-0x802A1F98 ("Sfx", "Car", "Dlg", "Music"), .sdata2 0x802AA310-0x802AA338.
#include "game/soundPlayer.h"

#pragma fp_contract off

extern "C" char* strcpy(char* dst, const char* src);
extern "C" int strcmp(const char* a, const char* b);
extern "C" unsigned long strlen(const char* s);
extern "C" int sprintf(char* dst, const char* format, ...);
extern "C" int fn_800FF94C(); // rand

// TODO(header): radcore memory (radmemory.hpp)
extern "C" void* fn_801D15B8(radMemoryAllocator allocator, unsigned int size, unsigned int align);
extern "C" void fn_801D1654(radMemoryAllocator allocator, void* p);
// end TODO(header)

// TODO(header): radcore sound clip / players (radsound.hpp). Only the slots soundPlayer uses
// are named; the vfXX placeholders are named after their vtable offset.
#define SP_PAD(off) virtual void vf##off() = 0;

class IRadSoundClip : public IRefCount {
public:
    SP_PAD(10) SP_PAD(14)
    virtual void Load(const char* name) = 0; // 0x18
    SP_PAD(1C)
    virtual void SetLooping(bool looping) = 0; // 0x20
    SP_PAD(24)
    virtual void SetTrim(float trim) = 0; // 0x28
    virtual float GetTrim() = 0;          // 0x2C
};

extern "C" IRadSoundClip* fn_801F1718(radMemoryAllocator allocator); // radSoundClipCreate
extern "C" float fn_801EA770(float value);

class IRadSoundPlayer : public IRefCount {
public:
    virtual void Play(int unk) = 0; // 0x10
    virtual void Stop() = 0;        // 0x14
    SP_PAD(18) SP_PAD(1C) SP_PAD(20)
    virtual void vf24(bool value) = 0; // 0x24
    SP_PAD(28)
    virtual void SetVolume(float volume) = 0; // 0x2C
    virtual float GetVolume() = 0;            // 0x30
    SP_PAD(34)
    virtual float GetTrim() = 0;           // 0x38
    virtual void SetPan(float pan) = 0;    // 0x3C
    SP_PAD(40) SP_PAD(44) SP_PAD(48) SP_PAD(4C) SP_PAD(50) SP_PAD(54) SP_PAD(58)
    virtual void SetPositional(bool positional) = 0; // 0x5C
    SP_PAD(60)
    virtual void SetPosition(const radSoundVector& position) = 0; // 0x64
    SP_PAD(68)
    virtual void SetVelocity(const radSoundVector& velocity) = 0; // 0x6C
    SP_PAD(70)
    virtual void SetOrientation(const radSoundVector& front, const radSoundVector& up) = 0; // 0x74
    SP_PAD(78)
    virtual void SetMinMaxDistance(float min, float max) = 0; // 0x7C
    SP_PAD(80)
    virtual void vf84(float value) = 0; // 0x84
    SP_PAD(88)
    virtual void vf8C(float a, float b) = 0; // 0x8C
    SP_PAD(90) SP_PAD(94)
};

class IRadSoundClipPlayer : public IRadSoundPlayer {
public:
    virtual void SetClip(IRadSoundClip* clip) = 0;                        // 0x98
    virtual IRadSoundClip* GetClip() = 0;                                  // 0x9C
    virtual int GetState() = 0;                                           // 0xA0
    virtual void SetEventCallback(radSoundEventFn fn, void* userData) = 0;   // 0xA4
    virtual void ClearEventCallback(radSoundEventFn fn, void* userData) = 0; // 0xA8
};

// radcore's IRadSoundStreamPlayer (GlobalSound.h declares an untyped copy of it).
class ISoundStreamPlayer : public IRadSoundPlayer {
public:
    SP_PAD(98) SP_PAD(9C)
    virtual void vfA0(unsigned int value) = 0; // 0xA0
    SP_PAD(A4) SP_PAD(A8) SP_PAD(AC)
    virtual void SetFile(const char* name) = 0; // 0xB0
    SP_PAD(B4) SP_PAD(B8) SP_PAD(BC)
    virtual void SetEventCallback(radSoundEventFn fn, void* userData) = 0;   // 0xC0
    virtual void ClearEventCallback(radSoundEventFn fn, void* userData) = 0; // 0xC4
    virtual int GetState() = 0;                                             // 0xC8
};

// The "SoundInfo" object GlobalSound hands out (game/soundInfo.cpp).
class ISoundInfo : public IRefCount {
public:
    SP_PAD(10) SP_PAD(14) SP_PAD(18) SP_PAD(1C) SP_PAD(20) SP_PAD(24) SP_PAD(28) SP_PAD(2C)
    SP_PAD(30) SP_PAD(34) SP_PAD(38) SP_PAD(3C) SP_PAD(40) SP_PAD(44) SP_PAD(48) SP_PAD(4C)
    SP_PAD(50) SP_PAD(54) SP_PAD(58) SP_PAD(5C) SP_PAD(60) SP_PAD(64) SP_PAD(68) SP_PAD(6C)
    virtual void GetDistances(float* min, float* max) = 0; // 0x70
    SP_PAD(74)
    virtual float vf78() = 0; // 0x78
    SP_PAD(7C)
    virtual void vf80(float* a, float* b) = 0; // 0x80
    SP_PAD(84) SP_PAD(88)
    virtual bool IsDebug() = 0; // 0x8C
};
#undef SP_PAD
// end TODO(header)

// TODO(header): the ducking object at 0x80072xxx (game/DialogQueue.cpp?)
extern "C" void fn_800733E0(IRefCount** out, radMemoryAllocator allocator);
extern "C" void fn_80072120(IRefCount* p);
extern "C" void fn_80072130(IRefCount* p);
// end TODO(header)

// 0x80067904
soundPlayer::soundPlayer(radMemoryAllocator allocator)
    : radRefCount(0),
      m_allocator(allocator),
      m_unk48(0.0f),
      m_unk4C(0),
      m_ducking(false),
      m_unk54(360.0f),
      m_unk58(360.0f),
      m_unk5C(1.0f),
      m_clipIndex(0),
      m_unk64(127),
      m_trim(1.0f),
      m_pending78(false),
      m_pending79(false),
      m_pendingDistance(false),
      m_pendingOrientation(false),
      m_pendingPosition(false),
      m_pendingVelocity(false),
      m_looping(false),
      m_unk7F(false),
      m_positional(false),
      m_streaming(false),
      m_volume(127),
      m_unk88(false),
      m_maxDistance(100.0f),
      m_minDistance(10.0f),
      m_maxChildren(12),
      m_unk98(false),
      m_children(0),
      m_clipPlayer(0),
      m_unkA4(0),
      m_unkB0(0),
      m_unkB4(0),
      m_parent(0),
      m_callback(0),
      m_streamPlayer(0),
      m_callbackData(0),
      m_callbackSet(false),
      m_unkD5(false) {
    for (unsigned int i = 0; i < 5; i++) {
        m_clips[i] = 0;
        m_clipChanged[i] = true;
        m_clipNames[i] = 0;
    }
    strcpy(m_soundClass, "Sfx");
    GlobalSound::GetInstance(&m_globalSound, this, m_allocator);
    IRefCount* info = 0;
    m_globalSound->FindObject(&info, "SoundInfo");
    if (info) {
        ((ISoundInfo*)info)->GetDistances(&m_minDistance, &m_maxDistance);
        m_unk5C = ((ISoundInfo*)info)->vf78();
        ((ISoundInfo*)info)->vf80(&m_unk54, &m_unk58);
        info->Release();
    }
    PlayerManager::fn_8006785C(&m_playerManager, m_allocator);
}

// 0x80067B80
soundPlayer::~soundPlayer() {
    Stop();
    if (m_children) {
        for (unsigned int i = 0; i < m_maxChildren; i++) {
            soundPlayer* child = m_children[i];
            if (child) {
                child->RemoveChild(child);
            }
        }
        fn_801D1654(0, m_children);
        m_children = 0;
    } else if (m_parent) {
        m_parent->RemoveChild(this);
        m_parent = 0;
    }
    if (m_unkA4) {
        if (m_ducking) {
            fn_80072130(m_unkA4);
        }
        ClearEventCallback(EventCallback);
        m_unkA4->Release();
        m_unkA4 = 0;
    }
    ReleaseClipPlayer();
    ReleaseStreamPlayer();
    for (unsigned int j = 0; j < 5; j++) {
        ReleaseClip(j);
        char* name = m_clipNames[j];
        if (name) {
            fn_801D1654(0, name);
            m_clipNames[j] = 0;
        }
    }
    ((IRefCount*)m_playerManager)->Release();
    m_playerManager = 0;
    ((IRefCount*)m_globalSound)->Release();
    m_globalSound = 0;
}

// 0x80067D80
void soundPlayer::AddChild(ISoundPlayer* p) {
    if (p == 0) {
        return;
    }
    soundPlayer* child = (soundPlayer*)p;
    if (child->m_parent) {
        if (child->m_parent == this) {
            return;
        }
        soundPlayer* old = child->m_parent;
        if (old) {
            old->AddRef();
            old->RemoveChild(child);
            old->Release();
        }
    }
    child->SetStreaming(m_streaming);
    child->SetLooping(m_looping);
    child->SetPositional(m_positional);
    child->fn_800695EC(m_unk7F);
    child->SetVolume(m_volume);
    child->SetMinMaxDistance(m_minDistance, m_maxDistance);
    child->fn_80069310(m_unk5C);
    child->fn_800691F4(m_unk54, m_unk58);
    child->fn_80069138(m_unk4C);
    child->SetSoundClass(m_soundClass);
    child->fn_80069BF4(m_unkD5);
    child->fn_80069950(m_unkB4, m_unkB0);
    if (m_children == 0) {
        m_children = AllocChildren(m_maxChildren);
    }
    if (m_unk88) {
        for (unsigned int i = 0; i < 5; i++) {
            if (m_clips[i] == 0 && m_clipNames[i] != 0) {
                CreateClip(i);
            }
        }
    }
    for (unsigned int j = 0; j < m_maxChildren; j++) {
        if (m_children[j] == 0) {
            m_children[j] = child;
            child->SetParent(this);
            return;
        }
    }
}

// 0x80067FFC
void soundPlayer::Release() {
    radRefCount::Release();
}

// 0x80068058
void soundPlayer::AddRef() {
    radRefCount::AddRef();
}

// 0x80068068
void soundPlayer::EventCallback(void* userData, int event) {
    ((soundPlayer*)userData)->OnEvent(event);
}

// 0x80068088
void soundPlayer::OnEvent(int event) {
    switch (event) {
    case 2:
        break;
    case 3:
        if (m_unkA4) {
            fn_80072120(m_unkA4);
            m_ducking = true;
        }
        break;
    case 4:
        if (m_unkA4) {
            fn_80072130(m_unkA4);
            m_ducking = false;
        }
        if (m_unk98) {
            ReleaseClipPlayer();
        }
        break;
    }
}

// 0x80068114
soundPlayer** soundPlayer::AllocChildren(unsigned int count) {
    soundPlayer** children = (soundPlayer**)fn_801D15B8(0, count * 4, 0x80);
    for (unsigned int i = 0; i < count; i++) {
        children[i] = 0;
    }
    return children;
}

// 0x800681E0
// NONMATCHING: register allocation only; the clip name is loaded into r0 and copied to r4
// after the call setup in the original (one extra mr), every local/temporary form tried
// moves the copy or the load elsewhere.
void soundPlayer::CreateClip(unsigned int index) {
    if (m_parent) {
        m_parent->CreateClip(index);
        return;
    }
    if (m_clips[index] == 0) {
        m_clips[index] = fn_801F1718(m_allocator);
        IRadSoundClip* clip = m_clips[index];
        clip->AddRef();
        clip->SetLooping(m_looping);
        clip->SetTrim(m_trim);
        if (m_clipNames[index]) {
            clip->Load(m_clipNames[index]);
        }
    }
}

#pragma dont_inline on
// 0x80068358
void soundPlayer::AcquireClipPlayer() {
    Stop();
    if (m_clipPlayer == 0) {
        m_playerManager->fn_8006716C(&m_clipPlayer);
    }
    if (m_clipPlayer) {
        IRadSoundClip* clip;
        if (m_parent) {
            clip = m_parent->GetClip();
            if (m_unkA4 == 0) {
                fn_800733E0(&m_unkA4, m_allocator);
            }
        } else {
            clip = m_clips[m_clipIndex];
        }
        m_clipPlayer->SetClip(clip);
        SetEventCallback(EventCallback, this);
    }
}

// 0x80068440
void soundPlayer::AcquireStreamPlayer() {
    if (m_streamPlayer == 0) {
        m_playerManager->fn_8006744C((IRadSoundStreamPlayer**)&m_streamPlayer, 2);
        if (m_streamPlayer) {
            if (m_unk4C) {
                m_streamPlayer->vfA0(m_unk4C);
            }
            soundPlayer* root = this;
            if (m_parent) {
                root = m_parent;
            }
            char* name = root->m_clipNames[root->m_clipIndex];
            if (name) {
                m_streamPlayer->SetFile(name);
                root->m_clipChanged[root->m_clipIndex] = false;
            }
            if (m_callback) {
                m_streamPlayer->SetEventCallback(m_callback, m_callbackData);
            }
            SetVolume(m_volume);
        }
    }
}
#pragma dont_inline reset

// 0x80068544
IRadSoundClip* soundPlayer::GetClip() {
    IRadSoundClip* clip = 0;
    if (m_parent) {
        clip = m_parent->GetClip();
    } else {
        if (m_clips[m_clipIndex] == 0 && m_unk88) {
            CreateClip(m_clipIndex);
        }
        if (m_clips[m_clipIndex]) {
            clip = m_clips[m_clipIndex];
        }
    }
    return clip;
}

// 0x80068684
unsigned int soundPlayer::GetVolume() {
    return m_globalSound->FloatToVolume(m_trim);
}

// 0x800686B0
bool soundPlayer::IsPlaying() {
    bool playing = false;
    if (m_clipPlayer) {
        switch (m_clipPlayer->GetState()) {
        case 0:
        case 4:
            break;
        default:
            playing = true;
            break;
        }
    } else if (m_streamPlayer) {
        switch (m_streamPlayer->GetState()) {
        case 0:
        case 5:
            break;
        default:
            playing = true;
            break;
        }
    }
    return playing;
}

// 0x8006874C
void soundPlayer::fn_slot0() {}

// 0x80068750
// NONMATCHING: the original frame has one more 4-byte stack slot (0x140 vs 0x138), placed
// above `info` (so a local declared before it, not an inline temporary, which CW puts at the
// bottom), and computes the sprintf buffer address last.
void soundPlayer::Play() {
    ChooseClip();
    soundPlayer* root = this;
    if (m_parent) {
        root = m_parent;
    }
    if (m_streaming) {
        if (m_streamPlayer == 0) {
            AcquireStreamPlayer();
        } else if (m_streamPlayer->GetState() == 0 || root->m_clipChanged[root->m_clipIndex]) {
            m_streamPlayer->Stop();
            m_streamPlayer->SetFile(0);
            m_streamPlayer->SetFile(root->m_clipNames[root->m_clipIndex]);
            root->m_clipChanged[root->m_clipIndex] = false;
        }
        if (m_unk4C) {
            fn_80069138(m_unk4C);
        }
        if (m_streamPlayer) {
            m_streamPlayer->SetPositional(m_positional);
            m_streamPlayer->vf24(m_unk7F);
            ApplySettings();
            m_streamPlayer->Play(0);
        }
    } else {
        AcquireClipPlayer();
        if (m_clipPlayer) {
            m_clipPlayer->SetPositional(m_positional);
            m_clipPlayer->vf24(m_unk7F);
            ApplySettings();
            if (!m_looping && !m_positional && m_parent == 0) {
                m_unk98 = true;
            } else {
                m_unk98 = false;
            }
            IRefCount* info = 0;
            m_globalSound->FindObject(&info, "SoundInfo");
            if (info) {
                bool debug = ((ISoundInfo*)info)->IsDebug();
                info->Release();
                if (debug) {
                    char buf[256];
                    soundPlayer* owner = this;
                    if (m_parent) {
                        owner = m_parent;
                    }
                    float trim = m_clipPlayer->GetTrim();
                    float volume = m_clipPlayer->GetVolume();
                    float clipTrim = 0.0f;
                    IRadSoundClip* clip = m_clipPlayer->GetClip();
                    if (clip) {
                        clip->AddRef();
                        clipTrim = clip->GetTrim();
                        clip->Release();
                    }
                    sprintf(buf, "%X Play( %s, CTrim=%1.5f, CPTrim=%1.5f, CPVolume=%1.5f )\n", this,
                            owner->m_clipNames[owner->m_clipIndex], clipTrim, trim, volume);
                }
            }
            m_clipPlayer->Play(0);
        }
    }
}

// 0x80068AAC
void soundPlayer::SetEventCallback(radSoundEventFn fn, void* userData) {
    if (m_clipPlayer) {
        m_clipPlayer->SetEventCallback(fn, userData);
        m_callbackSet = true;
    } else {
        AcquireStreamPlayer();
        if (m_streamPlayer) {
            m_streamPlayer->SetEventCallback(fn, userData);
            m_callbackSet = true;
        } else {
            fn(userData, 0);
        }
    }
    m_callback = fn;
    m_callbackData = userData;
}

// 0x80068B70
void soundPlayer::SetParent(soundPlayer* parent) {
    m_parent = parent;
}

// 0x80068B78
// NONMATCHING: register allocation only; the outermost level (of the two self-inlined
// recursion levels) loads m_clips[index] via r0 + mr r3, the inlined levels use r3 directly.
void soundPlayer::ReleaseClip(unsigned int index) {
    if (m_parent) {
        m_parent->ReleaseClip(index);
    } else if (m_clips[index]) {
        m_clips[index]->Release();
        m_clips[index] = 0;
    }
}

// 0x80068C58
void soundPlayer::ReleaseClipPlayer() {
    if (m_clipPlayer) {
        ClearEventCallback(EventCallback);
        if (m_parent && m_unkA4) {
            m_unkA4->Release();
            m_unkA4 = 0;
        }
        m_playerManager->fn_8006700C(m_clipPlayer);
        m_clipPlayer = 0;
    }
}

// 0x80068CEC
void soundPlayer::ReleaseStreamPlayer() {
    if (m_streamPlayer) {
        m_streamPlayer->Stop();
        ClearEventCallback(m_callback);
        m_playerManager->fn_800670B0((IRadSoundStreamPlayer*)m_streamPlayer);
        m_streamPlayer = 0;
    }
}

// 0x80068D5C
void soundPlayer::ChooseClip() {
    if (!m_streaming) {
        if (!IsPlaying()) {
            soundPlayer* root = this;
            if (m_parent) {
                root = m_parent;
            }
            unsigned int count = 0;
            for (unsigned int i = 0; i < 5; i++) {
                if (root->m_clips[i]) {
                    count++;
                }
            }
            if (count > 1) {
                unsigned int old = root->m_clipIndex;
                unsigned int tries = 0;
                do {
                    root->m_clipIndex = fn_800FF94C() % count;
                    tries++;
                } while (root->m_clipIndex == old && tries < 100);
                if (root->m_clips[root->m_clipIndex] == 0) {
                    bool found = false;
                    for (unsigned int j = 0; !found && j < root->m_clipIndex; j++) {
                        if (root->m_clipNames[j]) {
                            found = true;
                            root->m_clipIndex = j;
                        }
                    }
                }
                m_clipIndex = root->m_clipIndex;
            } else {
                m_clipIndex = 0;
            }
        } else {
            m_clipIndex = 0;
        }
    }
}

// 0x80068ED0
void soundPlayer::SetClip(const char* name, unsigned int index) {
    soundPlayer* root = this;
    if (m_parent) {
        root = m_parent;
    }
    if (root->m_clipNames[index]) {
        if (strcmp(root->m_clipNames[index], name) == 0) {
            return;
        }
        fn_801D1654(0, root->m_clipNames[index]);
        root->m_clipNames[index] = 0;
    }
    bool playing = IsPlaying();
    if (playing) {
        Stop();
    }
    root->m_clipNames[index] = (char*)fn_801D15B8(0, strlen(name) + 1, 0x80);
    strcpy(root->m_clipNames[index], name);
    root->m_clipChanged[index] = true;
    if (m_streaming) {
        if (playing && m_streamPlayer) {
            m_streamPlayer->SetFile(root->m_clipNames[index]);
        }
    } else if (!m_unk88 || m_children) {
        root->ReleaseClip(index);
        root->CreateClip(index);
    }
    if (playing) {
        Play();
    }
}

// 0x80069134
void soundPlayer::fn_80069134() {}

// 0x80069138
void soundPlayer::fn_80069138(unsigned int value) {
    m_unk4C = value;
    if (m_streamPlayer) {
        m_streamPlayer->vfA0(value);
    }
    if (m_children) {
        for (unsigned int i = 0; i < m_maxChildren; i++) {
            soundPlayer* child = m_children[i];
            if (child) {
                child->fn_80069138(value);
            }
        }
    }
}

// 0x800691F4
void soundPlayer::fn_800691F4(float a, float b) {
    if (m_positional) {
        m_pending78 = false;
        m_unk54 = a;
        m_unk58 = b;
        if (m_clipPlayer) {
            m_clipPlayer->vf8C(a, b);
        } else if (m_streamPlayer) {
            m_streamPlayer->vf8C(a, b);
        } else {
            m_pending78 = true;
        }
    }
    if (m_children) {
        for (unsigned int i = 0; i < m_maxChildren; i++) {
            soundPlayer* child = m_children[i];
            if (child) {
                child->fn_800691F4(a, b);
            }
        }
    }
}

// 0x80069310
void soundPlayer::fn_80069310(float value) {
    if (m_positional) {
        m_pending79 = false;
        m_unk5C = value;
        if (m_clipPlayer) {
            m_clipPlayer->vf84(value);
        } else if (m_streamPlayer) {
            m_streamPlayer->vf84(value);
        } else {
            m_pending79 = true;
        }
    }
    if (m_children) {
        for (unsigned int i = 0; i < m_maxChildren; i++) {
            soundPlayer* child = m_children[i];
            if (child) {
                child->fn_80069310(value);
            }
        }
    }
}

// 0x80069410
void soundPlayer::fn_80069410(unsigned int volume) {
    if (volume > 127) {
        volume = 127;
    }
    m_unk64 = volume;
}

// 0x80069424
void soundPlayer::SetClip(const char* name) {
    SetClip(name, 0);
}

// 0x80069454
void soundPlayer::SetLooping(bool looping) {
    if (looping) {
        looping = true;
    }
    m_looping = looping;
    soundPlayer* parent = m_parent;
    if (parent) {
        parent->SetLooping(looping);
    } else {
        IRadSoundClip* clip = m_clips[m_clipIndex];
        if (clip) {
            clip->SetLooping(looping);
        }
    }
}

// 0x800694D0
void soundPlayer::SetMinMaxDistance(float min, float max) {
    if (m_positional) {
        m_pendingDistance = false;
        m_minDistance = min;
        m_maxDistance = max;
        if (m_clipPlayer) {
            m_clipPlayer->SetMinMaxDistance(min, max);
        } else if (m_streamPlayer) {
            m_streamPlayer->SetMinMaxDistance(min, max);
        } else {
            m_pendingDistance = true;
        }
    }
    if (m_children) {
        for (unsigned int i = 0; i < m_maxChildren; i++) {
            soundPlayer* child = m_children[i];
            if (child) {
                child->SetMinMaxDistance(min, max);
            }
        }
    }
}

// 0x800695EC
void soundPlayer::fn_800695EC(bool value) {
    if (value) {
        value = true;
    }
    m_unk7F = value;
    if (m_clipPlayer) {
        m_clipPlayer->vf24(value);
    } else if (m_streamPlayer) {
        m_streamPlayer->vf24(value);
    }
    if (m_children) {
        for (unsigned int i = 0; i < m_maxChildren; i++) {
            soundPlayer* child = m_children[i];
            if (child) {
                child->fn_800695EC(value);
            }
        }
    }
}

// 0x800696D8
void soundPlayer::SetMaxChildren(unsigned int count) {
    if (count == m_maxChildren && m_children) {
        return;
    }
    soundPlayer** children = AllocChildren(count);
    if (m_children) {
        for (unsigned int i = 0; i < m_maxChildren; i++) {
            if (m_children[i]) {
                bool done = false;
                for (unsigned int j = 0; j < count && !done; j++) {
                    if (children[j] == 0) {
                        done = true;
                        children[j] = m_children[i];
                    }
                }
            }
        }
        fn_801D1654(0, m_children);
        m_children = 0;
    }
    m_children = children;
    m_maxChildren = count;
}

// 0x8006988C
void soundPlayer::fn_8006988C(bool value) {
    if (value) {
        value = true;
    }
    m_unk88 = value;
}

// 0x800698A0
void soundPlayer::SetOrientation(const radSoundVector& front, const radSoundVector& up) {
    if (m_positional) {
        m_pendingOrientation = false;
        if (m_clipPlayer) {
            m_clipPlayer->SetOrientation(front, up);
        } else if (m_streamPlayer) {
            m_streamPlayer->SetOrientation(front, up);
        } else {
            m_front = front;
            m_up = up;
            m_pendingOrientation = true;
        }
    }
}

// 0x80069950
void soundPlayer::fn_80069950(unsigned int a, unsigned int b) {
    if (a != m_unkB4 || b != m_unkB0) {
        m_unkB4 = a;
        m_unkB0 = b;
        SetVolume(m_volume);
        if (m_children) {
            for (unsigned int i = 0; i < m_maxChildren; i++) {
                soundPlayer* child = m_children[i];
                if (child) {
                    child->fn_80069950(a, b);
                }
            }
        }
    }
}

// 0x80069A10
void soundPlayer::SetPosition(const radSoundVector& position) {
    if (m_positional) {
        m_pendingPosition = false;
        if (m_clipPlayer) {
            m_clipPlayer->SetPosition(position);
        } else if (m_streamPlayer) {
            m_streamPlayer->SetPosition(position);
        } else {
            m_position = position;
            m_pendingPosition = true;
        }
    }
}

// 0x80069AA8
void soundPlayer::SetPositional(bool positional) {
    m_positional = positional;
    if (positional) {
        positional = true;
    }
    m_positional = positional;
    if (m_positional) {
        SetMinMaxDistance(m_minDistance, m_maxDistance);
        fn_80069310(m_unk5C);
        fn_800691F4(m_unk54, m_unk58);
    }
    if (m_clipPlayer) {
        m_clipPlayer->SetPositional(positional);
    } else if (m_streamPlayer) {
        m_streamPlayer->SetPositional(positional);
    }
    if (m_children) {
        for (unsigned int i = 0; i < m_maxChildren; i++) {
            soundPlayer* child = m_children[i];
            if (child) {
                child->SetPositional(positional);
            }
        }
    }
}

// 0x80069BF4
void soundPlayer::fn_80069BF4(bool value) {
    if (value) {
        value = true;
    }
    bool old = m_unkD5;
    m_unkD5 = value;
    if (value) {
        if (!old) {
            if (m_streaming) {
                AcquireStreamPlayer();
            } else {
                AcquireClipPlayer();
            }
        }
    } else if (old && !IsPlaying()) {
        if (m_clipPlayer) {
            ReleaseClipPlayer();
        } else if (m_streamPlayer) {
            ReleaseStreamPlayer();
        }
    }
    if (m_children) {
        for (unsigned int i = 0; i < m_maxChildren; i++) {
            soundPlayer* child = m_children[i];
            if (child) {
                child->fn_80069BF4(value);
            }
        }
    }
}

// 0x80069DB8
void soundPlayer::SetStreaming(bool streaming) {
    bool playing = IsPlaying();
    bool old = m_streaming;
    m_streaming = streaming;
    if (old != m_streaming) {
        Stop();
    }
    if (streaming) {
        if (!old) {
            ReleaseClipPlayer();
            ReleaseClip(m_clipIndex);
            if (playing) {
                AcquireStreamPlayer();
            }
        }
    } else if (old) {
        ReleaseStreamPlayer();
        CreateClip(m_clipIndex);
        if (playing) {
            AcquireClipPlayer();
        }
    }
    if (old != streaming && playing) {
        Play();
    }
    if (m_children) {
        for (unsigned int i = 0; i < m_maxChildren; i++) {
            soundPlayer* child = m_children[i];
            if (child) {
                child->SetStreaming(streaming);
            }
        }
    }
}

// 0x8006A0B0
void soundPlayer::SetSoundClass(const char* name) {
    if (name == 0 || name[0] == '\0') {
        m_soundClass[0] = '\0';
    } else {
        strcpy(m_soundClass, name);
    }
    if (m_children) {
        for (unsigned int i = 0; i < m_maxChildren; i++) {
            soundPlayer* child = m_children[i];
            if (child) {
                child->SetSoundClass(name);
            }
        }
    }
}

// 0x8006A170
void soundPlayer::SetVelocity(const radSoundVector& velocity) {
    if (m_positional) {
        m_pendingVelocity = false;
        if (m_clipPlayer) {
            m_clipPlayer->SetVelocity(velocity);
        } else if (m_streamPlayer) {
            m_streamPlayer->SetVelocity(velocity);
        } else {
            m_velocity = velocity;
            m_pendingVelocity = true;
        }
    }
}

// 0x8006A208
void soundPlayer::SetVolume(unsigned int volume) {
    if (volume > 127) {
        volume = 127;
    }
    m_volume = volume;
    m_trim = m_globalSound->VolumeToFloat(m_volume);
    UpdateVolume(m_trim);
    float pan = 1.0f;
    if (m_unkB0 != 0 || m_unkB4 != 0) {
        float lo = (4800.0f - m_unkB0) / 9600.0f;
        float hi = (4800.0f + m_unkB4) / 9600.0f;
        pan = m_trim;
        pan *= hi - lo;
        pan += lo;
        pan = fn_801EA770(pan);
        pan += 98.0f;
        pan /= 98.0f;
        if (pan > 1.0f) {
            pan = 1.0f;
        } else if (pan < 0.0f) {
            pan = 0.0f;
        }
    }
    if (m_clipPlayer) {
        m_clipPlayer->SetPan(pan);
    } else if (m_streamPlayer) {
        m_streamPlayer->SetPan(pan);
    }
    if (m_children) {
        for (unsigned int i = 0; i < m_maxChildren; i++) {
            soundPlayer* child = m_children[i];
            if (child) {
                child->SetVolume(volume);
            }
        }
    }
}

// 0x8006A3AC
void soundPlayer::UpdateVolume(float trim) {
    if (trim < 0.0f) {
        trim = 0.0f;
    } else if (trim > 1.0f) {
        trim = 1.0f;
    }
    unsigned int volume = m_globalSound->fn_80063FE4();
    if (m_unk64 < 127) {
        volume = m_unk64;
    } else if (m_soundClass[0] != '\0') {
        if (strcmp(m_soundClass, "Car") == 0) {
            volume = m_globalSound->fn_80063C90();
        } else if (strcmp(m_soundClass, "Dlg") == 0) {
            volume = m_globalSound->fn_80063D40();
        } else if (strcmp(m_soundClass, "Music") == 0) {
            volume = m_globalSound->fn_80063E18();
        }
    }
    float v = m_globalSound->VolumeToFloat(volume);
    v *= trim;
    if (m_streamPlayer) {
        m_streamPlayer->SetVolume(v);
    } else if (m_clipPlayer) {
        m_clipPlayer->SetVolume(v);
    }
}

// 0x8006A4EC
void soundPlayer::Stop() {
    if (m_clipPlayer) {
        m_clipPlayer->Stop();
        if (!m_unkD5) {
            ReleaseClipPlayer();
        }
    } else if (m_streamPlayer) {
        m_streamPlayer->Stop();
        if (!m_unkD5) {
            ReleaseStreamPlayer();
        }
    }
}

// 0x8006A61C
void soundPlayer::ClearEventCallback(radSoundEventFn fn) {
    if (m_callbackSet) {
        if (m_clipPlayer) {
            m_clipPlayer->ClearEventCallback(fn, this);
        } else if (m_streamPlayer) {
            m_streamPlayer->ClearEventCallback(fn, m_callbackData);
        }
        m_callbackSet = false;
    }
    m_callback = 0;
    m_callbackData = 0;
}

// 0x8006A6A8
void soundPlayer::RemoveChild(soundPlayer* child) {
    for (unsigned int i = 0; i < m_maxChildren; i++) {
        if (m_children[i] == child) {
            m_children[i] = 0;
            return;
        }
    }
}

// 0x8006A6F0
void soundPlayer::ApplySettings() {
    SetVolume(m_volume);
    if (m_positional) {
        if (m_pendingPosition) {
            SetPosition(m_position);
        }
        if (m_pendingVelocity) {
            SetVelocity(m_velocity);
        }
        if (m_pendingOrientation) {
            SetOrientation(m_front, m_up);
        }
        if (m_pendingDistance) {
            SetMinMaxDistance(m_minDistance, m_maxDistance);
        }
        if (m_pending79) {
            fn_80069310(m_unk5C);
        }
        if (m_pending78) {
            fn_800691F4(m_unk54, m_unk58);
        }
    }
}

// 0x8006A81C
soundPlayer* fn_8006A81C(radMemoryAllocator allocator) {
    return new (allocator) soundPlayer(allocator);
}

// @rename 0x8006A860 @4@__dt__11soundPlayerFv
// @rename 0x8006A868 @16@fn_slot0__11soundPlayerFv
