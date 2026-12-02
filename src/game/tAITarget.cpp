// UNIT-NOTE: the tAITarget TU (a jump-arc mover used by game/Passenger_2.cpp): .text
// 0x80082484-0x800827B0 (__sinit 0x800826A8, then the weak vector<T*>::erase 0x800826E4),
// .sdata2 0x802AA5F8-0x802AA608, header statics bss 0x8027BE48 / sbss 0x802A9138.
// TODO(header): rmt::Vector (radmath)
#include "radmath/radmath.hpp"
// end TODO(header)

// Header-level statics seen in many game TUs (each TU has its own copy).
// TODO(header): unknown 8-byte type whose constructor sets its first word to -1
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id;     // 0x0
    int m_unk4;   // 0x4
};
// end TODO(header)
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2(0.0f, 0.0f, 0.0f);


// TODO(header): AccessCounter / the physics gravity object (see game/PhBasicObjParam.cpp)
class AccessCounter {
public:
    virtual ~AccessCounter();
    void AddRef() { m_count++; }
    int m_count; // 0x4
};
extern "C" void fn_8013E7F8(AccessCounter* counter); // AccessCounter::Release
class PhGravity : public AccessCounter {
public:
    unsigned char m_pad8[0x1C];
    float m_gravity; // 0x24
};
// end TODO(header)

// Moves a point along a ballistic arc from one position to another in a given time.
class tAITarget {
public:
    tAITarget();
    ~tAITarget();
    void SetGravity(PhGravity* gravity);
    void Init(const rmt::Vector* from, const rmt::Vector* to, float time);
    void Update(float dt);

    rmt::Vector m_position; // 0x0
    rmt::Vector m_end;      // 0xC
    rmt::Vector m_velocity; // 0x18
    float m_time;           // 0x24
    unsigned char m_pad28[0x4];
    PhGravity* m_gravity;   // 0x2C
};

// 0x80082484
tAITarget::tAITarget() : m_time(0.0f), m_gravity(0) {
    m_position.x = 0.0f;
    m_position.y = 0.0f;
    m_position.z = 0.0f;
}

// 0x800824A4
tAITarget::~tAITarget() {
    if (m_gravity) {
        fn_8013E7F8(m_gravity);
    }
}

// 0x80082500
void tAITarget::SetGravity(PhGravity* gravity) {
    if (m_gravity) {
        fn_8013E7F8(m_gravity);
    }
    m_gravity = gravity;
    if (m_gravity) {
        m_gravity->AddRef();
    }
}

// 0x80082560
// NONMATCHING: 95.8%; fp register allocation (f0/f2 swapped) and the 0.5 product order
void tAITarget::Init(const rmt::Vector* from, const rmt::Vector* to, float time) {
    float inv = 1.0f / time;
    float t2 = time * time;
    float dx = to->x - from->x;
    float dz = to->z - from->z;
    float dy = to->y - from->y;
    m_velocity.x = dx * inv;
    m_velocity.y = 0.0f * inv;
    m_velocity.z = dz * inv;
    m_velocity.y = -m_gravity->m_gravity * t2 * 0.5f;


    m_velocity.y = inv * (dy - m_velocity.y);
    m_position = *from;
    m_end = *to;
    m_time = time;
}

// 0x80082610
// NONMATCHING: 67%; target loads the old velocity into f3-f5 and adds per component load/compute/store; ours hoists all loads
void tAITarget::Update(float dt) {
    if (m_time <= dt) {
        dt = m_time;
    }
    rmt::Vector old = m_velocity;
    m_velocity.y -= dt * m_gravity->m_gravity;
    float half = 0.5f * dt;
    m_position.x += (old.x + m_velocity.x) * half;
    m_position.y += (old.y + m_velocity.y) * half;
    m_position.z += (old.z + m_velocity.z) * half;



    m_time -= dt;
}


// @rename 0x800826A8 __sinit_tAITarget_cpp

// TODO(header): msl vector<T*> (include/msl/vector has no erase yet). In the target this is the
// weak vector<T*>::erase(iterator) instantiation emitted after the __sinit; modelled here as a
// plain member of a stand-in with the same layout.
struct PtrVector {
    unsigned int m_cap;   // 0x0
    unsigned int m_size;  // 0x4
    void** m_data;        // 0x8
    void** erase(void** pos);
};
// end TODO(header)

// 0x800826E4
// NONMATCHING: r6/r7 swapped between the end pointer and the copy source (the real msl copy loop)
void** PtrVector::erase(void** pos) {
    void** end = m_data + m_size;
    if (end - pos - 1 != 0) {
        void** d = pos;
        for (void** s = pos + 1; s < end; s++) {
            *d++ = *s;
        }
    }
    m_size--;
    return pos;
}
