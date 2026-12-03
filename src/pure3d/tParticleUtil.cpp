// UNIT-NOTE: pure3d particle utility TU (random numbers, curve/channel sample tables, plane from
// three points): .text 0x80188520-0x80188A28 (__sinit 0x801889EC, .ctors 0x801FC578),
// .sdata2 0x802ABB90-0x802ABBA8, .bss 0x8029BB28-0x8029BB68, .sbss 0x802A9990-0x802A99AC.
// No .data.
#include "pure3d/tEmitter.h"
#include "radmath/radmath.hpp"

#pragma fp_contract off

// TODO(header): radmath random generator (8 bytes; library block near 0x801A35A8)
namespace rmt {
class Randomizer {
public:
    Randomizer(unsigned int seed = 0); // 0x801A35A8
    ~Randomizer();                     // 0x801A35D8
    unsigned int Int(unsigned int n);  // 0x801A363C random in [0, n)
    float FloatSigned();               // 0x801A36F0 random in [-1, 1]

    unsigned int m_unk0; // 0x0
    unsigned int m_unk4; // 0x4
};
} // namespace rmt
// end TODO(header)

extern "C" void fn_801A3BC4(rmt::Vector* v, const rmt::Matrix* m); // Vector::Transform

// Header statics every pure3d/game TU constructs (see game/VehicleDB.cpp).
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id;
    int m_unk4;
};
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f), s_unkVector2(0.0f, 0.0f, 0.0f);

// 0x80188520
float fn_80188520(float centre, float spread) {
    static rmt::Randomizer random;
    return centre + spread * random.FloatSigned();
}

// 0x80188598
int fn_80188598(int base, int range) {
    static rmt::Randomizer random;
    if (range > 0) {
        unsigned int r = random.Int(range * 2) / 2;
        return r + base;
    }
    return 0;
}

// 0x80188624
// NONMATCHING: frame 0x48 vs target 0x50; code otherwise identical
void fn_80188624(tGeneratorCurve* curve, float* out, int count, float frames, float def) {
    if (curve) {
        float frame = 0.0f;
        float step = frames / (float)count;
        for (int i = 0; i < count; i++) {
            float value = curve->GetValue(frame);
            frame += step;
            out[i] = value;
        }
    } else {
        for (int i = 0; i < count; i++) {
            out[i] = def;
        }
    }
}

// 0x80188760
// NONMATCHING: colour temp at 0x20 vs target 0x24
void fn_80188760(tColourChannel* channel, tColour* out, int count, float frames, const tColour& def) {
    if (channel) {
        unsigned int colour;
        float step = frames / (float)count;
        float frame = 0.0f;
        for (int i = 0; i < count; i++) {
            channel->GetValue(frame, (tColour*)&colour);
            frame += step;
            out[i].c = colour;
        }
    } else {
        for (int i = 0; i < count; i++) {
            out[i] = def;
        }
    }
}

// 0x801888D4
// NONMATCHING: frame 0x68 vs target 0x58 and CrossProduct argument load order
tPlane fn_801888D4(rmt::Matrix m, rmt::Vector a, rmt::Vector b, rmt::Vector c) {
    tPlane plane;
    fn_801A3BC4(&a, &m);
    fn_801A3BC4(&b, &m);
    fn_801A3BC4(&c, &m);
    c.Sub(a);
    b.Sub(a);
    rmt::Vector n;
    n.CrossProduct(b, c);
    n.Normalize();
    plane.normal.x = n.x;
    plane.normal.y = n.y;
    plane.normal.z = n.z;
    plane.d = n.x * -a.x + n.y * -a.y + n.z * -a.z;
    return plane;
}

// @rename 0x801889EC __sinit_tParticleUtil_cpp
