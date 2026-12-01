// The __sinit of the tAIMoveableObject TU and the weak function emitted after it.
// UNIT-NOTE: the tAIMoveableObject TU is .text 0x8008027C-0x800827B0: its code is the provisional
// unit pure3d/tAIMoveableObject.cpp (0x8008027C-0x800826A8, no source yet), this __sinit
// (0x800826A8-0x800826E4, .ctors 0x801FC45C) and one weak function emitted after it,
// fn_800826E4 (a vector<T*>::erase). .data 0x80210D80-0x80211090 (tSafeEntityCaster RTTI, tAIMoveableObject
// vtable, the "vector::..." error strings). Header statics: bss 0x8027BE48, sbss 0x802A9138.
// When tAIMoveableObject gets a source file this code moves to its end.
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
    int m_id;     // 0x0
    int m_unk4;   // 0x4
};
// end TODO(header)
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2(0.0f, 0.0f, 0.0f);

// @rename 0x800826A8 __sinit_unk_800826A8_cpp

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
