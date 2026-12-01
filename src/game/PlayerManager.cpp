// The PlayerManager TU: .text 0x80066D24-0x80067904.
#include "game/PlayerManager.h"

// TODO(header): radcore sound interfaces (only the vtable slots this TU uses are named;
// the vfXX placeholders are named after their vtable offset).
#define PM_PAD(off) virtual void vf##off() = 0;

class RadSoundUnk9C : public IRefCount {
public:
    PM_PAD(10) PM_PAD(14) PM_PAD(18) PM_PAD(1C) PM_PAD(20) PM_PAD(24)
    virtual void vf28(float v) = 0; // 0x28
};

class IRadSoundClipPlayer : public IRefCount {
public:
    PM_PAD(10)
    virtual void Stop() = 0; // 0x14
    PM_PAD(18) PM_PAD(1C) PM_PAD(20) PM_PAD(24) PM_PAD(28) PM_PAD(2C) PM_PAD(30) PM_PAD(34)
    PM_PAD(38) PM_PAD(3C) PM_PAD(40) PM_PAD(44) PM_PAD(48) PM_PAD(4C) PM_PAD(50) PM_PAD(54)
    PM_PAD(58) PM_PAD(5C) PM_PAD(60) PM_PAD(64) PM_PAD(68) PM_PAD(6C) PM_PAD(70) PM_PAD(74)
    PM_PAD(78) PM_PAD(7C) PM_PAD(80) PM_PAD(84) PM_PAD(88) PM_PAD(8C) PM_PAD(90) PM_PAD(94)
    virtual void SetClip(IRefCount* clip) = 0; // 0x98
    virtual RadSoundUnk9C* vf9C() = 0;         // 0x9C
};

class IRadSoundStreamPlayer : public IRefCount {
public:
    PM_PAD(10)
    virtual void Stop() = 0; // 0x14
    PM_PAD(18) PM_PAD(1C) PM_PAD(20) PM_PAD(24) PM_PAD(28) PM_PAD(2C) PM_PAD(30) PM_PAD(34)
    PM_PAD(38) PM_PAD(3C) PM_PAD(40) PM_PAD(44) PM_PAD(48) PM_PAD(4C) PM_PAD(50) PM_PAD(54)
    PM_PAD(58) PM_PAD(5C) PM_PAD(60) PM_PAD(64) PM_PAD(68) PM_PAD(6C) PM_PAD(70) PM_PAD(74)
    PM_PAD(78) PM_PAD(7C) PM_PAD(80) PM_PAD(84) PM_PAD(88) PM_PAD(8C) PM_PAD(90) PM_PAD(94)
    virtual void vf98(IRefCount* p) = 0; // 0x98
    PM_PAD(9C)
    virtual void vfA0(unsigned int v) = 0; // 0xA0
    PM_PAD(A4) PM_PAD(A8) PM_PAD(AC)
    virtual void vfB0(IRefCount* p) = 0; // 0xB0
};

// The "SoundInfo" object GlobalSound hands out.
class ISoundInfo : public IRefCount {
public:
    PM_PAD(10) PM_PAD(14) PM_PAD(18) PM_PAD(1C) PM_PAD(20)
    virtual unsigned int vf24() = 0; // 0x24: stream players of type 1
    PM_PAD(28)
    virtual unsigned int vf2C() = 0; // 0x2C: clip players
    PM_PAD(30)
    virtual unsigned int vf34() = 0; // 0x34: stream players of type 2
};
#undef PM_PAD
// end TODO(header)

// TODO(header): GlobalSound (not named yet)
extern "C" void fn_80065210(GlobalSound** out, GlobalSoundCallback* cb, radMemoryAllocator allocator);
extern "C" void fn_80063F70(GlobalSound* sound, IRefCount** out, const char* name);
extern "C" void fn_8006408C(GlobalSound* sound, IRefCount** out);
// end TODO(header)

// Other units (not named yet)
extern "C" void fn_800733E0(void** out, radMemoryAllocator allocator);
extern "C" void fn_80072C40(void* p, DuckVolumeCallback* cb);
extern "C" void fn_80073254(void* p, DuckVolumeCallback* cb);
extern "C" IRadSoundClipPlayer* fn_801F2BC4(radMemoryAllocator allocator);
extern "C" IRadSoundStreamPlayer* fn_801F51AC(radMemoryAllocator allocator);
extern "C" void* fn_801D15B8(radMemoryAllocator allocator, unsigned int size, unsigned int align);
extern "C" void fn_801D1654(radMemoryAllocator allocator, void* p);

static PlayerManager* lbl_802A9038;

// @data 0x80205F64 __vt__9IRefCount
// @data 0x80205BA0 __vt__19GlobalSoundCallback
// @data 0x8020E3A4 __vt__18DuckVolumeCallback
// @data 0x8020E398 __vt__18SoundClassCallback

// 0x80066D24
PlayerManager::PlayerManager(radMemoryAllocator allocator) {
    m_allocator = allocator;
    m_unk14 = false;
    m_numClipPlayers = 0;
    m_numStreamPlayers = 0;
    m_clipPlayers = 0;
    m_streamPlayers = 0;
    m_unk30 = false;
    m_refCount = 1;
    fn_80065210(&m_globalSound, this, m_allocator);
    fn_80067238();
}

// 0x80066DF0
PlayerManager::~PlayerManager() {
    if (m_clipPlayers != 0) {
        for (unsigned int i = 0; i < m_numClipPlayers; i++) {
            m_clipPlayers[i].m_player->Stop();
            m_clipPlayers[i].m_player->Release();
            m_clipPlayers[i].m_player = 0;
        }
        fn_801D1654(0, m_clipPlayers);
        m_clipPlayers = 0;
    }
    if (m_streamPlayers != 0) {
        for (unsigned int j = 0; j < m_numStreamPlayers; j++) {
            m_streamPlayers[j].m_player->Stop();
            m_streamPlayers[j].m_player->Release();
            m_streamPlayers[j].m_player = 0;
        }
        fn_801D1654(0, m_streamPlayers);
        m_streamPlayers = 0;
    }
    if (m_unk28 != 0) {
        fn_80073254(m_unk28, this);
        ((IRefCount*)m_unk28)->Release();
        m_unk28 = 0;
    }
    ((IRefCount*)m_globalSound)->Release();
    m_globalSound = 0;
    lbl_802A9038 = 0;
}

// 0x80066FAC
void PlayerManager::AddRef() {
    m_refCount++;
}

// 0x80066FBC
void PlayerManager::Release() {
    m_refCount--;
    if (m_refCount == 0) {
        delete this;
    }
}

// 0x8006700C
void PlayerManager::fn_8006700C(IRadSoundClipPlayer* player) {
    for (unsigned int i = 0; i < m_numClipPlayers; i++) {
        if (m_clipPlayers[i].m_inUse && m_clipPlayers[i].m_player == player) {
            player->SetClip(0);
            m_clipPlayers[i].m_inUse = false;
            break;
        }
    }
}

// 0x800670B0
void PlayerManager::fn_800670B0(IRadSoundStreamPlayer* player) {
    player->Stop();
    player->vfB0(0);
    unsigned int i = 0;
    bool found = false;
    for (; i < m_numStreamPlayers && !found; i++) {
        if (m_streamPlayers[i].m_inUse && m_streamPlayers[i].m_player == player) {
            m_streamPlayers[i].m_inUse = false;
            found = true;
        }
    }
}

// 0x8006716C
void PlayerManager::fn_8006716C(IRadSoundClipPlayer** out) {
    if (!m_unk30) {
        fn_80072C40(m_unk28, this);
        m_unk30 = true;
    }
    if (m_clipPlayers == 0) {
        fn_80067238();
    }
    for (unsigned int i = 0; i < m_numClipPlayers; i++) {
        if (!m_clipPlayers[i].m_inUse) {
            m_clipPlayers[i].m_inUse = true;
            *out = m_clipPlayers[i].m_player;
            break;
        }
    }
}

// 0x80067238
void PlayerManager::fn_80067238() {
    ISoundInfo* info = 0;
    fn_80063F70(m_globalSound, (IRefCount**)&info, "SoundInfo");
    m_numClipPlayers = info->vf2C();
    m_clipPlayers = (ClipEntry*)fn_801D15B8(0, m_numClipPlayers * sizeof(ClipEntry), 0x80);
    for (unsigned int i = 0; i < m_numClipPlayers; i++) {
        m_clipPlayers[i].m_player = fn_801F2BC4(m_allocator);
        m_clipPlayers[i].m_player->AddRef();
        m_clipPlayers[i].m_inUse = false;
    }
    unsigned int numType2 = info->vf34();
    m_numStreamPlayers = numType2 + info->vf24();
    info->Release();
    m_streamPlayers = (StreamEntry*)fn_801D15B8(0, m_numStreamPlayers * sizeof(StreamEntry), 0x80);
    IRefCount* unk = 0;
    fn_8006408C(m_globalSound, &unk);
    for (unsigned int j = 0; j < m_numStreamPlayers; j++) {
        IRadSoundStreamPlayer* player = fn_801F51AC(m_allocator);
        player->AddRef();
        player->vfA0(0x31000);
        player->vf98(unk);
        m_streamPlayers[j].m_player = player;
        m_streamPlayers[j].m_inUse = false;
        if (numType2 != 0) {
            m_streamPlayers[j].m_type = 2;
            numType2--;
        } else {
            m_streamPlayers[j].m_type = 1;
        }
    }
    unk->Release();
    fn_800733E0(&m_unk28, m_allocator);
}

// 0x8006744C
void PlayerManager::fn_8006744C(IRadSoundStreamPlayer** out, unsigned int type) {
    *out = 0;
    if (m_streamPlayers == 0) {
        fn_80067238();
    }
    unsigned int i = 0;
    bool found = false;
    for (; i < m_numStreamPlayers && !found; i++) {
        if (!m_streamPlayers[i].m_inUse
            && (type == m_streamPlayers[i].m_type || m_streamPlayers[i].m_type == 0)) {
            m_streamPlayers[i].m_inUse = true;
            found = true;
            m_streamPlayers[i].m_type = type;
            *out = m_streamPlayers[i].m_player;
        }
    }
}

// 0x80067524
void PlayerManager::UnduckVolume() {
    for (unsigned int i = 0; i < m_numClipPlayers; i++) {
        IRadSoundClipPlayer* player = m_clipPlayers[i].m_player;
        player->AddRef();
        RadSoundUnk9C* p = player->vf9C();
        if (p) {
            p->AddRef();
            p->vf28(1.0f);
            p->Release();
        }
        player->Release();
    }
}

// 0x800675F8
void PlayerManager::DuckVolume() {
    float volume = 0.5f;
    IDuckInfo* duck = 0;
    fn_80063F70(m_globalSound, (IRefCount**)&duck, "SfxDuckInfo");
    if (duck != 0) {
        volume = (float)duck->fn_80063648() / 127.0f;
        duck->Release();
    }
    for (unsigned int i = 0; i < m_numClipPlayers; i++) {
        IRadSoundClipPlayer* player = m_clipPlayers[i].m_player;
        player->AddRef();
        RadSoundUnk9C* p = player->vf9C();
        if (p) {
            p->AddRef();
            p->vf28(volume);
            p->Release();
        }
        player->Release();
    }
}

// 0x80067744
void PlayerManager::fn_slot0() {
    m_unk14 = true;
}

// 0x80067750
void PlayerManager::OnSoundClassLoaded() {}

// 0x80067754
void PlayerManager::fn_80067754() {
    for (unsigned int i = 0; i < m_numClipPlayers; i++) {
        IRadSoundClipPlayer* player = m_clipPlayers[i].m_player;
        player->AddRef();
        player->Stop();
        player->Release();
    }
    for (unsigned int j = 0; j < m_numStreamPlayers; j++) {
        IRadSoundStreamPlayer* player = m_streamPlayers[j].m_player;
        player->AddRef();
        player->Stop();
        player->Release();
    }
}

// 0x8006785C
void PlayerManager::fn_8006785C(PlayerManager** out, radMemoryAllocator allocator) {
    if (lbl_802A9038 == 0) {
        lbl_802A9038 = new PlayerManager(allocator);
    } else {
        lbl_802A9038->AddRef();
    }
    *out = lbl_802A9038;
}

// @rename 0x800678E4 @4@fn_slot0__13PlayerManagerFv
// @rename 0x800678EC @8@UnduckVolume__13PlayerManagerFv
// @rename 0x800678F4 @8@DuckVolume__13PlayerManagerFv
// @rename 0x800678FC @12@OnSoundClassLoaded__13PlayerManagerFv
