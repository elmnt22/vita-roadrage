// UNIT-NOTE: PARTIAL. The Pedestrian TU: .text 0x8008696C-0x80087A28 (.ctors 0x801FC464, so it
// ends with a header-statics __sinit), .data from 0x80211960 (the "Passengers" / "passenger" /
// "goofball" / "%s_VisAnim" string block), __vt__24PedestrianEventRecipient 0x80211A3C,
// __vt__10Pedestrian 0x80211BDC. Only the constructor, destructor and Init (0x80086A3C) are
// written; everything from 0x80086C50 on (vf80, vf7C, HandleMessage 0x80086C7C, OnCollision
// 0x800878B4, Display, PedestrianEventRecipient, the __sinit) is still to do. The header statics
// are left out until the __sinit is written.
#include "game/Pedestrian.h"

// TODO(header): MSL C library
extern "C" int sprintf(char* buf, const char* format, ...);
// end TODO(header)

// TODO(header): pure3d inventory lookup (see game/Passenger_2.cpp)
class tSafeEntityCasterBase {
public:
    tSafeEntityCasterBase();
    virtual tEntity* Cast(tEntity* entity);
};
template <class T>
class tSafeEntityCaster : public tSafeEntityCasterBase {
public:
    virtual tEntity* Cast(tEntity* entity) { return dynamic_cast<T*>(entity); }
};
class tInventory {
public:
    virtual void vf08();
    virtual tEntity* Find(tSafeEntityCasterBase* caster, unsigned long long uid); // 0xC
};
struct tContext {
    tInventory* m_inventory; // 0x0
};
extern "C" tContext** fn_801402F0(); // p3d::context
extern "C" unsigned long long fn_80146F38(const char* name); // tEntity::MakeUID
struct tInventoryFlags {
    bool GetFlag() { return m_unk10; }
    void SetFlag(bool b) { m_unk10 = b; }
    unsigned char m_pad0[0x10];
    bool m_unk10; // 0x10
};
inline tInventoryFlags* p3dInventory() { return (tInventoryFlags*)(*fn_801402F0())->m_inventory; }
template <class T>
inline T* p3dFind(const char* name) {
    tInventory* inventory = (*fn_801402F0())->m_inventory;
    unsigned long long uid = fn_80146F38(name);
    T* result;
    {
        tSafeEntityCaster<T> caster;
        result = (T*)inventory->Find(&caster, uid);
    }
    return result;
}
class tCompDrawVisibilityAnimationController : public tEntity {};
class tDrawable : public tEntity {};
// end TODO(header)

// TODO(header): animation event recipients (pure3d)
class tEvent;
class tEventRecipient : public tEntity {
public:
    virtual void HandleEvent(tEvent* event) = 0;
};
class animEventRecipient : public tEventRecipient {
public:
    animEventRecipient(void* owner) : m_owner(owner) {}
    void* m_owner; // 0x10
};
// end TODO(header)

// TODO(header): voice manager
class VoiceManager {
    unsigned char m_pad0[0x100];
};
extern "C" void fn_8008EF9C(VoiceManager* manager, const char* name, PedestrianVoice** out);
extern "C" VoiceManager lbl_8026AD9C;
extern "C" const char* __RTTI__18passenger_shadow01; // "passenger_shadow01"
// end TODO(header)

// Forwards the animation events of a pedestrian's model to it. vtable 0x80211A3C, size 0x14
class PedestrianEventRecipient : public animEventRecipient {
public:
    PedestrianEventRecipient(Pedestrian* pedestrian) : animEventRecipient(pedestrian) {}
    virtual ~PedestrianEventRecipient();
    virtual void HandleEvent(tEvent* event);
};

// 0x8008696C
Pedestrian::Pedestrian() {
    m_voice = 0;
    m_unk124 = false;
    m_unk134 = 0;
    m_unkD8 = false;
}

// 0x800869BC
Pedestrian::~Pedestrian() {
    if (m_voice != 0) {
        m_voice->Release();
    }
}

// 0x80086A3C
// NONMATCHING: frame 0x260 vs 0x2E0 (the p3dFind inline-temporary gap, see game/Passenger_2.cpp); code identical
void Pedestrian::Init(const char* name) {
    bool flag = p3dInventory()->GetFlag();
    p3dInventory()->SetFlag(false);
    fn_8008122C(this, name, name, "Passengers", "passenger");
    fn_8008EF9C(&lbl_8026AD9C, "goofball", &m_voice);
    p3dInventory()->SetFlag(flag);
    tEventRecipient* recipient = new PedestrianEventRecipient(this);
    fn_80081920(this, recipient);
    fn_80080514(this, 0x80000001, this, 0, 0);
    vf80();
    char visName[256];
    sprintf(visName, "%s_VisAnim", name);
    fn_80081944(this, p3dFind<tCompDrawVisibilityAnimationController>(visName));
    vf78(999999.0f);
    char shadowName[256];
    sprintf(shadowName, __RTTI__18passenger_shadow01);
    m_shadow = p3dFind<tDrawable>(shadowName);
}
