// UNIT-NOTE: this unit holds two TUs. ClipInfo is its own TU (.text 0x80078EF0-0x80079714,
// .data 0x80210558-0x802105A0, .sdata 0x802A25C8-0x802A25D8: it has its own IRefCount RTTI);
// fCarPlayer is .text 0x80079714-0x8007B550, .data 0x802105A0-0x80210680,
// .sdata 0x802A25D8-0x802A2630, .sdata2 0x802AA4C0-0x802AA4FC. Both live in this file, so the
// ClipInfo methods after the ctor are wrapped in auto_inline off (the original fCarPlayer TU
// could not inline them; dont_inline would also keep the implicit IRefCount ctor out of line).
#include "game/fCarPlayer.h"
#include "game/soundPlayer.h" // ISoundPlayer
#include "game/DialogQueue.h"

// TODO(header): LevelSound (game/LevelSound.h clashes with game/DialogQueue.h: it declares its
// own DialogQueue stand-in). Only the members used here; the vtable is padded to AddRef at 0x38.
class IRadSoundObject;
class LevelSoundCallback;

class LevelSound {
public:
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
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
    virtual void AddRef() = 0;  // 0x38
    virtual void Release() = 0; // 0x3C

    bool FindDuckInfo(const char* name, IRadSoundObject** out);
    bool FindPlayer(const char* name, IRadSoundObject** out);
    static void GetInstance(LevelSound** out, const char* name, LevelSoundCallback* callback,
                            radMemoryAllocator allocator);
};
// end TODO(header)

// TODO(header): radcore sound clip / players (radsound.hpp). Only the slots used here are
// named; the vfXX placeholders are named after their vtable offset.
#define FCP_PAD(off) virtual void vf##off() = 0;

class IRadSoundClip : public IRefCount {
public:
    FCP_PAD(10) FCP_PAD(14)
    virtual void Load(const char* name) = 0; // 0x18
    FCP_PAD(1C)
    virtual void SetLooping(bool looping) = 0; // 0x20
};

extern "C" IRadSoundClip* fn_801F1718(radMemoryAllocator allocator); // radSoundClipCreate

class IRadSoundPlayer : public IRefCount {
public:
    virtual void Play(int unk) = 0; // 0x10
    virtual void Stop() = 0;        // 0x14
    FCP_PAD(18) FCP_PAD(1C) FCP_PAD(20) FCP_PAD(24) FCP_PAD(28)
    virtual void SetVolume(float volume) = 0; // 0x2C
    FCP_PAD(30)
    virtual void SetTrim(float trim) = 0;   // 0x34
    FCP_PAD(38)
    virtual void SetPitch(float pitch) = 0; // 0x3C
    FCP_PAD(40) FCP_PAD(44) FCP_PAD(48) FCP_PAD(4C) FCP_PAD(50) FCP_PAD(54) FCP_PAD(58)
    virtual void SetPositional(bool positional) = 0; // 0x5C
    FCP_PAD(60)
    virtual void SetPosition(const radSoundVector& position) = 0; // 0x64
    FCP_PAD(68)
    virtual void SetVelocity(const radSoundVector& velocity) = 0; // 0x6C
    FCP_PAD(70) FCP_PAD(74) FCP_PAD(78)
    virtual void SetMinMaxDistance(float min, float max) = 0; // 0x7C
    FCP_PAD(80)
    virtual void vf84(float value) = 0; // 0x84
    FCP_PAD(88)
    virtual void vf8C(float a, float b) = 0; // 0x8C
    FCP_PAD(90) FCP_PAD(94)
};

class IRadSoundClipPlayer : public IRadSoundPlayer {
public:
    virtual void SetClip(IRadSoundClip* clip) = 0; // 0x98
    virtual IRadSoundClip* GetClip() = 0;           // 0x9C
    virtual int GetState() = 0;                    // 0xA0
};
#undef FCP_PAD

extern "C" float fn_801EA80C(float cents); // radSoundCentsToPitch-like
// end TODO(header)


// 0x80078EF0
ClipInfo::ClipInfo(fCarPlayer* owner, radMemoryAllocator allocator)
    : m_allocator(allocator),
      m_looping(true),
      m_owner(owner),
      m_settings(0),
      m_clip(0),
      m_player(0),
      m_positional(true),
      m_object(0),
      m_refCount(1),
      m_playerManager(0) {
    PlayerManager::fn_8006785C(&m_playerManager, m_allocator);
    if (m_positional) {
        m_positional = true;
    }
}

#pragma auto_inline off

// 0x80078F88
ClipInfo::~ClipInfo() {
    if (m_player) {
        m_player->Stop();
        m_player->SetClip(0);
        m_playerManager->fn_8006700C(m_player);
        m_player = 0;
    }
    if (m_clip) {
        m_clip->Release();
        m_clip = 0;
    }
    if (m_object) {
        m_object->fn_80069BF4(false);
        m_object->Release();
        m_object = 0;
    }
    if (m_playerManager) {
        m_playerManager->Release();
        m_playerManager = 0;
    }
}

// 0x800790AC
void ClipInfo::AddRef() {
    m_refCount++;
}

// 0x800790BC
void ClipInfo::Release() {
    m_refCount--;
    if (m_refCount == 0) {
        delete this;
    }
}

// 0x8007910C
void ClipInfo::GetClip(IRadSoundClip** out) {
    if (m_clip) {
        m_clip->AddRef();
    }
    *out = m_clip;
}

// 0x80079164
void ClipInfo::GetPlayer(IRadSoundClipPlayer** out) {
    if (m_player) {
        m_player->AddRef();
    }
    *out = m_player;
}

// 0x800791BC
bool ClipInfo::IsLooping() {
    return m_looping;
}

// 0x800791C4
bool ClipInfo::HasClip() {
    if (m_clip == 0) {
        return false;
    }
    return true;
}

// 0x800791E0
bool ClipInfo::Load(const char* name, bool create, CarClipSettings* settings, LevelSound* level) {
    bool loaded = false;
    if (create) {
        if (m_clip == 0) {
            m_clip = fn_801F1718(0);
            m_clip->AddRef();
            m_clip->Load(name);
            m_clip->SetLooping(m_looping);
        }
    } else {
        level->AddRef();
        if (m_object) {
            m_object->Release();
            m_object = 0;
        }
        level->FindPlayer(name, (IRadSoundObject**)&m_object);
        if (m_object) {
            m_clip = m_object->GetClip();
            m_clip->AddRef();
            m_object->fn_80069BF4(true);
        }
        level->Release();
    }
    if (m_clip) {
        loaded = true;
        if (m_player == 0) {
            m_playerManager->fn_8006716C(&m_player);
            m_player->AddRef();
            m_player->SetPositional(m_positional);
        } else {
            m_player->SetClip(0);
        }
        m_player->SetClip(m_clip);
        m_settings = settings;
        if (settings) {
            Apply(true);
        }
    }
    return loaded;
}

// 0x800793C8
bool ClipInfo::IsPlaying() {
    bool playing = false;
    if (m_player) {
        if (m_player->GetState() == 3) {
            playing = true;
        }
    }
    return playing;
}

// 0x8007941C
void ClipInfo::Play() {
    if (m_player && m_clip) {
        m_player->Play(0);
    }
}

// 0x80079468
void ClipInfo::Apply(bool unused) {
    if (m_settings) {
        m_player->SetTrim(m_settings->volume / 127.0f);
        m_player->SetMinMaxDistance(m_settings->minDistance, m_settings->maxDistance);
        m_player->vf84(m_settings->unk0C);
        m_player->vf8C(m_settings->unk10, m_settings->unk14);
    }
}

// 0x80079530
void ClipInfo::SetLooping(bool looping) {
    m_looping = looping;
}

// 0x80079538
void ClipInfo::SetPitch(float pitch) {
    if (m_player) {
        m_player->SetPitch(pitch);
    }
}

// 0x80079570
void ClipInfo::SetPosition(const radSoundVector& position) {
    if (m_player && m_clip) {
        m_player->SetPosition(position);
    }
}

// 0x800795B8
void ClipInfo::SetPositional(bool positional) {
    m_positional = positional;
}

// 0x800795C0
void ClipInfo::SetVelocity(const radSoundVector& velocity) {
    if (m_player && m_clip) {
        m_player->SetVelocity(velocity);
    }
}

// 0x80079608
void ClipInfo::SetVolume(float volume) {
    if (m_player) {
        m_owner->SetPlayerVolume(m_player, volume);
    }
}

// 0x80079638
void ClipInfo::SetClip(IRadSoundClip* clip) {
    if (m_clip) {
        m_clip->Release();
        m_clip = 0;
    }
    m_clip = clip;
    if (m_player) {
        m_player->SetClip(m_clip);
    }
}

// 0x800796B4
void ClipInfo::Stop() {
    if (m_player) {
        m_player->Stop();
    }
    if (m_object) {
        m_object->Stop();
    }
}

#pragma auto_inline reset

// fCarPlayer TU

struct SurfaceSound {
    int surface;
    const char* name;
};

// @data
SurfaceSound lbl_802105D0[3] = {
    {2, "Dirt"},
    {3, "Water"},
    {4, ""},
};

// elapsed is in ms; the rates are per 16 ms frame.
static inline void FadeDown(float& volume, unsigned int elapsed, float rate) {
    float delta = elapsed / 16.0f * rate;
    volume = volume - delta;
}

static inline void FadeUp(float& volume, unsigned int elapsed, float rate) {
    float delta = elapsed / 16.0f * rate;
    volume = volume + delta;
}

static inline void ClampUnit(float& value) {
    if (value > 1.0f) {
        value = 1.0f;
    } else if (value <= 0.0f) {
        value = 0.0f;
    }
}

// 0x80079714
fCarPlayer::fCarPlayer(radMemoryAllocator allocator)
    : m_allocator(allocator),
      m_loaded(false),
      m_playing(false),
      m_duckVolume(0x5F),
      m_fadeOutState(1),
      m_gearVolume(0.0f),
      m_unk114(false),
      m_unk118(0.5f),
      m_fadeInState(2),
      m_engineVolume(0.0f),
      m_engineClips(1),
      m_gear(1),
      m_oldGear(1),
      m_newGear(1),
      m_surfaceSpeed(0),
      m_ducked(false),
      m_position(0.0f, 0.0f, 0.0f),
      m_soundClassLoaded(false),
      m_ducker(0),
      m_duckInfo(0),
      m_gearDelay(0),
      m_land(0),
      m_levelSound(0),
      m_wasPlaying(false),
      m_surfaceName(""),
      m_refCount(1),
      m_rpm(0),
      m_surface(4),
      m_surfaceVolume(1.0f),
      m_effectScale(1.0f),
      m_unk1C4(1.0f) {
    GlobalSound::GetInstance(&m_globalSound, this, allocator);
    m_engine = new ClipInfo(this, allocator);
    m_engine2 = new ClipInfo(this, allocator);
    m_idle = new ClipInfo(this, allocator);
    m_idle->SetPositional(false);
    m_peelOutClip = new ClipInfo(this, allocator);
    m_skidClip = new ClipInfo(this, allocator);
    m_squealClip = new ClipInfo(this, allocator);
    m_squealClip->SetLooping(false);
    m_surfaceClip = new ClipInfo(this, allocator);
}

// 0x80079988
fCarPlayer::~fCarPlayer() {
    if (m_loaded) {
        Stop();
        StopSurface();
        StopSurface2();
    }
    if (m_duckInfo) {
        m_duckInfo->Release();
        m_duckInfo = 0;
    }
    if (m_ducker) {
        m_ducker->RemoveDuckCallback(this);
        m_ducker->Release();
        m_ducker = 0;
    }
    m_engine->Stop();
    m_engine->Release();
    m_engine = 0;
    m_engine2->Stop();
    m_engine2->Release();
    m_engine2 = 0;
    m_idle->Stop();
    m_idle->Release();
    m_idle = 0;
    if (m_land) {
        m_land->Stop();
        m_land->Release();
        m_land = 0;
    }
    m_peelOutClip->Stop();
    m_peelOutClip->Release();
    m_peelOutClip = 0;
    m_skidClip->Stop();
    m_skidClip->Release();
    m_skidClip = 0;
    m_squealClip->Stop();
    m_squealClip->Release();
    m_squealClip = 0;
    m_surfaceClip->Stop();
    m_surfaceClip->Release();
    m_surfaceClip = 0;
    if (m_levelSound) {
        m_levelSound->Release();
        m_levelSound = 0;
    }
    m_globalSound->Release();
    m_globalSound = 0;
}

// 0x80079BDC
void fCarPlayer::AddRef() {
    m_refCount++;
}

// 0x80079BEC
void fCarPlayer::Release() {
    m_refCount--;
    if (m_refCount == 0) {
        delete this;
    }
}

// 0x80079C3C
void fCarPlayer::UpdateVolume(float* volume, ClipInfo* clip, unsigned int maxVolume) {
    ClampVolume(volume);
    float max = m_globalSound->VolumeToFloat(maxVolume);
    if (*volume > max) {
        *volume = max;
    }
    float scaled = *volume * m_effectScale;
    clip->SetVolume(scaled);
    if (scaled > 0.0f) {
        clip->Play();
    } else {
        clip->Stop();
    }
}

// 0x80079CE8
float fCarPlayer::GetEnginePitch(unsigned int rpm, unsigned int gear) {
    if (rpm < m_data.minRpm) {
        rpm = m_data.minRpm;
    } else if (rpm > m_data.maxRpm) {
        rpm = m_data.maxRpm;
    }
    float pitch = 0.5f;
    if (rpm < m_data.midRpm) {
        unsigned int offset = (gear - 1) * 100;
        unsigned int range = m_data.midRpm - m_data.minRpm;
        unsigned int delta = rpm - m_data.minRpm;
        float low = (4800.0f + offset - m_data.pitchLow) / 9600.0f;
        pitch = low + delta * ((0.5f - low) / range);
    } else if (rpm > m_data.midRpm) {
        unsigned int offset = (gear - 1) * 100;
        unsigned int range = m_data.maxRpm - m_data.midRpm;
        unsigned int delta = rpm - m_data.midRpm;
        float high = (m_data.pitchHigh + (4800.0f - offset)) / 9600.0f;
        pitch = pitch + delta * ((high - pitch) / range);
    }
    return fn_801EA80C(pitch);
}

// 0x80079E48
void fCarPlayer::Start() {
    if (m_loaded && !m_playing) {
        m_playing = true;
    }
}

// 0x80079E6C
void fCarPlayer::Stop() {
    if (m_loaded && m_playing) {
        m_playing = false;
    }
}

// 0x80079E90
void fCarPlayer::StopSurface2() {
    StopSurface();
    m_surfaceClip->SetClip(0);
}

// 0x80079EC8
void fCarPlayer::ClampVolume(float* volume) {
    if (*volume > 1.0f) {
        *volume = 1.0f;
    } else if (*volume <= 0.0f) {
        *volume = 0.0f;
    }
}

// 0x80079EF8
void fCarPlayer::PlayIdle() {
    if (m_loaded && m_playing && !m_idle->IsPlaying()) {
        m_idle->Play();
    }
}

// 0x80079F50
void fCarPlayer::StopIdle() {
    if (m_loaded && m_idle->IsPlaying() && m_idle->IsLooping()) {
        m_idle->Stop();
    }
}

// 0x80079FAC
void fCarPlayer::PlayLand() {
    m_land->SetPosition(m_position);
    m_land->Play();
}

// 0x8007A000
void fCarPlayer::Load(const char* name, CarSoundFile* file) {
    m_data = file->data;
    if (m_data.minRpm > 10) {
        m_data.minRpm -= 10;
    }
    m_unk150 = m_data.unk00 == 0 ? 1.0f : 0.0f;
    const char** names = file->names;
    m_engine->Load(names[0], true, &m_data.engine, m_levelSound);
    IRadSoundClip* clip = 0;
    m_engine->GetClip(&clip);
    m_engine2->SetClip(clip);
    m_engine2->Load(names[0], true, &m_data.engine, m_levelSound);
    m_idle->SetPositional(false);
    bool looping = m_data.idleLooping ? true : false;
    m_idle->SetLooping(looping);
    m_idle->Load(names[1], true, &m_data.idle, m_levelSound);
    if (names[2]) {
        m_peelOutClip->Load(names[2], true, &m_data.peelOut.settings, m_levelSound);
    }
    if (names[3]) {
        m_skidClip->Load(names[3], true, &m_data.skid.settings, m_levelSound);
    }
    if (names[4]) {
        m_squealClip->Load(names[4], true, &m_data.squeal.settings, m_levelSound);
    }
    m_levelSound->FindPlayer("Car_Land", (IRadSoundObject**)&m_land);
    m_rpm = m_data.minRpm;
    SetEngineClips(1);
    m_engineVolume = m_globalSound->VolumeToFloat(m_data.volume);
    UpdateEngineVolume();
    m_gearVolume = 0.0f;
    UpdateGearVolume();
    DialogQueue::GetInstance(&m_ducker, m_allocator);
    m_ducker->AddDuckCallback(this);
    m_loaded = true;
}

// 0x8007A204
void fCarPlayer::UnduckVolume() {
    m_ducked = false;
    UpdateEngineVolume();
    UpdateGearVolume();
}

// 0x8007A240
void fCarPlayer::DuckVolume() {
    m_ducked = true;
    UpdateEngineVolume();
    UpdateGearVolume();
}

// 0x8007A27C
void fCarPlayer::fn_slot0() {
    if (m_levelSound == 0) {
        LevelSound::GetInstance(&m_levelSound, "ingame",
                                (LevelSoundCallback*)(SoundClassCallback*)this, m_allocator);
    }
}

// 0x8007A2C4
void fCarPlayer::OnSoundClassLoaded() {
    m_soundClassLoaded = true;
}

// 0x8007A2D0
void fCarPlayer::SetEngineClips(unsigned int which) {
    if (which == 1) {
        m_engineClips = 1;
        m_engineClip = m_engine;
        m_gearClip = m_engine2;
    } else {
        m_engineClips = 2;
        m_gearClip = m_engine;
        m_engineClip = m_engine2;
    }
}

// 0x8007A310
void fCarPlayer::Update(unsigned int elapsed) {
    if (m_loaded && m_playing) {
        switch (m_fadeOutState) {
        case 0:
            FadeDown(m_gearVolume, elapsed, m_fadeOutRate);
            if (m_gearVolume <= 0.0f) {
                m_gearVolume = 0.0f;
                m_fadeOutState = 1;
            }
            break;
        case 1:
            break;
        }
        switch (m_fadeInState) {
        case 0:
            if (elapsed >= m_gearDelay) {
                elapsed -= m_gearDelay;
                m_gearDelay = 0;
                m_fadeInState = 1;
                if (elapsed == 0) {
                    break;
                }
            } else {
                m_gearDelay -= elapsed;
                break;
            }
        case 1:
            FadeUp(m_engineVolume, elapsed, m_fadeInRate);
            float max = m_globalSound->VolumeToFloat(m_data.volume);
            if (m_engineVolume >= max) {
                m_engineVolume = max;
                m_fadeInState = 2;
            }
            break;
        case 2:
            break;
        }
        UpdateGearVolume();
        UpdateEngineVolume();
        m_idle->SetVolume(1.0f);
        m_peelOutClip->SetVolume(m_peelOut);
        m_skidClip->SetVolume(m_skid);
        m_squealClip->SetVolume(m_squeal);
        m_engine->Apply(false);
        m_engine2->Apply(false);
        m_idle->Apply(true);
        m_peelOutClip->Apply(true);
        m_skidClip->Apply(true);
        m_squealClip->Apply(true);
        if (m_wasPlaying != m_playing) {
            SetRpm(m_rpm);
            SetSurface(m_surface);
            m_wasPlaying = m_playing;
        }
    } else if (m_wasPlaying != m_playing) {
        StopEngine();
        StopIdle();
        StopSurface();
        SetPeelOut(0.0f);
        SetSkid(0.0f);
        SetSqueal(0.0f);
        m_wasPlaying = m_playing;
    }
}

// 0x8007A5AC
void fCarPlayer::SetPlayerVolume(IRadSoundClipPlayer* player, float volume) {
    ClampUnit(volume);
    unsigned int master = m_globalSound->fn_80063C90();
    float scale = m_globalSound->VolumeToFloat(master);
    if (m_ducked) {
        if (m_duckInfo == 0 && m_levelSound) {
            m_levelSound->FindDuckInfo("Car", (IRadSoundObject**)&m_duckInfo);
        }
        if (m_duckInfo) {
            m_duckVolume = m_duckInfo->fn_80063648();
            scale *= m_globalSound->VolumeToFloat(m_duckVolume);
        }
    }
    float final = volume * scale;
    if (0.0f == final) {
        player->SetVolume(0.00001f);
    }
    player->SetVolume(final);
}

// 0x8007A6DC
void fCarPlayer::UpdateGearVolume() {
    SetClipVolume(m_gearClip, m_gearVolume);
}

// 0x8007A704
void fCarPlayer::UpdateEngineVolume() {
    SetClipVolume(m_engineClip, m_engineVolume);
}

// 0x8007A72C
void fCarPlayer::SetClipVolume(ClipInfo* clip, float volume) {
    ClampUnit(volume);
    if (m_loaded && m_playing) {
        IRadSoundClipPlayer* player = 0;
        clip->GetPlayer(&player);
        if (player) {
            int state = player->GetState();
            if (0.0f == volume) {
                if (state == 3) {
                    player->Stop();
                }
            } else if (state != 3) {
                player->Play(0);
            }
            player->Release();
        }
        clip->SetVolume(volume);
    }
}

// 0x8007A83C
void fCarPlayer::SetGear(unsigned int gear) {
    if (m_loaded && m_playing) {
        if (gear == 0) {
            gear = 1;
        }
        if (m_gear != gear) {
            unsigned int old = m_gear;
            m_gear = gear;
            ShiftGear(old, m_gear);
        }
    }
}

// 0x8007A898
void fCarPlayer::SetSurfaceSpeed(unsigned int speed) {
    if (m_loaded && m_playing) {
        m_surfaceSpeed = speed;
        if (m_surfaceSpeed >= m_data.surfaceMinSpeed) {
            m_surfaceVolume = m_globalSound->VolumeToFloat(m_data.surfaceVolume);
            if (m_surfaceSpeed <= m_data.surfaceMaxSpeed) {
                unsigned int speed = m_surfaceSpeed + 1 - m_data.surfaceMinSpeed;
                m_surfaceVolume = speed;
                if (m_surfaceVolume > 0.0f) {
                    m_surfaceVolume = m_surfaceVolume / m_data.surfaceMaxSpeed;
                    float max = m_globalSound->VolumeToFloat(m_data.surfaceVolume);
                    if (m_surfaceVolume > max) {
                        m_surfaceVolume = max;
                    }
                }
            }
            if (m_surface == 4) {
                StopSurface();
            } else {
                m_surfaceClip->SetVolume(m_surfaceVolume);
                m_surfaceClip->Play();
            }
        } else {
            StopSurface();
        }
    }
}

// 0x8007A9B4
void fCarPlayer::SetPeelOut(float value) {
    ClampUnit(value);
    if (m_loaded) {
        if (!m_playing) {
            value = 0.0f;
        }
        if (!m_peelOutClip->HasClip()) {
            m_peelOutClip->Load("PeelOut", false, &m_data.peelOut.settings, m_levelSound);
        }
        m_peelOut = value;
        UpdateVolume(&m_peelOut, m_peelOutClip, m_data.peelOut.volume);
    }
}

// 0x8007AAE4
void fCarPlayer::SetPosition(float x, float y, float z) {
    m_position.x = x;
    m_position.y = y;
    m_position.z = z;
    m_engine->SetPosition(m_position);
    m_engine2->SetPosition(m_position);
    m_idle->SetPosition(m_position);
    m_peelOutClip->SetPosition(m_position);
    m_skidClip->SetPosition(m_position);
    m_squealClip->SetPosition(m_position);
    m_surfaceClip->SetPosition(m_position);
}

// 0x8007AB6C
void fCarPlayer::SetRpm(unsigned int rpm) {
    if (m_loaded && m_playing) {
        m_rpm = rpm;
        if (m_rpm >= m_data.minRpm && m_rpm <= m_data.maxRpm) {
            m_engine->SetPitch(GetEnginePitch(m_rpm, m_newGear));
            m_engine2->SetPitch(GetEnginePitch(m_rpm, m_oldGear));
        }
    }
}

// An inline level of its own: SetSurface inlines SetSkid but leaves this ClampVolume call out of line.
static inline void SetSkidPitch(fCarPlayer* player, float value) {
    player->ClampVolume(&value);
    player->m_skidPitch = value;
    player->SetEffectPitch(&player->m_data.skid, value, player->m_skidClip);
}

// 0x8007ABF8
void fCarPlayer::SetSkid(float value) {
    ClampUnit(value);
    if (m_loaded) {
        if (!m_playing) {
            value = 0.0f;
        }
        if (!m_skidClip->HasClip()) {
            m_skidClip->Load("Skid", false, &m_data.skid.settings, m_levelSound);
        }
        m_skid = value;
        UpdateVolume(&m_skid, m_skidClip, m_data.skid.volume);
    }
    SetSkidPitch(this, value);
}

// 0x8007AD70
void fCarPlayer::SetSqueal(float value) {
    ClampUnit(value);
    if (m_loaded) {
        if (!m_playing) {
            value = 0.0f;
        }
        if (!m_squealClip->HasClip()) {
            m_squealClip->Load("Squeal", false, &m_data.squeal.settings, m_levelSound);
        }
        m_squeal = value;
        UpdateVolume(&m_squeal, m_squealClip, m_data.squeal.volume);
    }
}

// 0x8007AEA0
void fCarPlayer::SetSurface(int surface) {
    if (m_loaded && m_playing) {
        switch (surface) {
        case 0:
        case 1:
            surface = 4;
            break;
        }
        if (surface != m_surface) {
            m_surfaceName = 0;
            for (unsigned int i = 0; i < 3 && m_surfaceName == 0; i++) {
                if (surface == lbl_802105D0[i].surface) {
                    m_surfaceName = lbl_802105D0[i].name;
                }
            }
            StopSurface();
            m_surfaceClip->SetClip(0);
            if (*m_surfaceName) {
                if (!m_surfaceClip->HasClip()) {
                    if (m_levelSound) {
                        if (m_surfaceClip->Load(m_surfaceName, false, 0, m_levelSound)) {
                            m_surface = surface;
                        }
                    }
                } else {
                    m_surface = surface;
                }
            } else {
                m_surface = 4;
            }
            if (m_surface == 3) {
                m_effectScale = 0.0f;
            } else {
                m_effectScale = 1.0f;
            }
            SetSurfaceSpeed(m_surfaceSpeed);
            if (m_surface == 4) {
                StopSurface();
            } else {
                m_surfaceClip->SetVolume(m_surfaceVolume);
                m_surfaceClip->Play();
            }
            SetPeelOut(m_peelOut);
            SetSkid(m_skid);
            SetSqueal(m_squeal);
        }
    }
}

// 0x8007B1F0
void fCarPlayer::SetEffectPitch(CarSoundEffect* effect, float value, ClipInfo* clip) {
    ClampUnit(value);
    if (m_loaded && m_playing) {
        float low = (4800.0f - effect->pitchDown) / 9600.0f;
        float high = (4800.0f + effect->pitchUp) / 9600.0f;
        value *= high - low;
        value += low;
        clip->SetPitch(fn_801EA80C(value));
    }
}

// 0x8007B2B8
void fCarPlayer::SetVelocity(float x, float y, float z) {
    fCarVector velocity(x, y, z);
    m_engine->SetVelocity(velocity);
    m_engine2->SetVelocity(velocity);
    m_idle->SetVelocity(velocity);
    m_skidClip->SetVelocity(velocity);
    m_peelOutClip->SetVelocity(velocity);
    m_squealClip->SetVelocity(velocity);
    m_surfaceClip->SetVelocity(velocity);
}

// 0x8007B340
void fCarPlayer::StopEngine() {
    m_unk114 = false;
    m_engine->Stop();
    m_engine2->Stop();
    m_engine->SetVolume(0.0f);
    m_engine2->SetVolume(0.0f);
}

// 0x8007B398
void fCarPlayer::StopSurface() {
    m_surfaceClip->Stop();
}

// 0x8007B3BC
void fCarPlayer::ShiftGear(unsigned int oldGear, unsigned int newGear) {
    if (m_fadeInState == 2 && m_fadeOutState == 1) {
        if (m_data.fadeOutTime == 0) {
            m_data.fadeOutTime = 1;
        }
        if (m_data.gearDelay == 0) {
            m_data.gearDelay = 1;
        }
        if (m_data.fadeInTime == 0) {
            m_data.fadeInTime = 1;
        }
        m_fadeOutState = 0;
        m_gearVolume = m_globalSound->VolumeToFloat(m_data.volume);
        m_oldGear = oldGear;
        m_fadeInState = 0;
        m_gearDelay = 16.666666f * m_data.gearDelay;
        m_engineVolume = 0.0f;
        m_newGear = newGear;
        float volume = m_globalSound->VolumeToFloat(m_data.volume);
        m_fadeOutRate = volume / m_data.fadeOutTime;
        m_fadeInRate = volume / m_data.fadeInTime;
        unsigned int which = 1;
        if (m_engineClips == 1) {
            which = 2;
        }
        SetEngineClips(which);
    }
}

// @rename 0x8007B530 @4@OnSoundClassLoaded__10fCarPlayerFv
// @rename 0x8007B538 @8@fn_slot0__10fCarPlayerFv
// @rename 0x8007B540 @12@UnduckVolume__10fCarPlayerFv
// @rename 0x8007B548 @12@DuckVolume__10fCarPlayerFv
