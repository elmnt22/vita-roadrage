// UNIT-NOTE: this provisional unit (0x800BF0A0-0x800BF0DC) is the __sinit of the TU that starts
// at 0x800BE7D0 (Normalize, AnimatingTex, AnimatingObject; see src/game/CPrimGroupShadow.cpp,
// whose range also holds the end of the previous TU and its __sinit at 0x800BE794). It only
// constructs the usual header-level statics, so it is defined here on its own.

// TODO(header): rmt::Vector (radmath)
#ifndef RMT_VECTOR_TODO
#define RMT_VECTOR_TODO
namespace rmt {
class Vector {
public:
    Vector() {}
    Vector(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float x, y, z;
};
}
#endif
// end TODO(header)

// Header-level statics seen in many game TUs (each TU has its own copy).
// TODO(header): unknown 8-byte type whose constructor sets its first word to -1
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id;   // 0x0
    int m_unk4; // 0x4
};
// end TODO(header)
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2(0.0f, 0.0f, 0.0f);

// 0x800BF0A0
// (__sinit_unk_800BF0A0_cpp: the statics above)
