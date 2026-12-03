#ifndef PURE3D_TPARTICLEARRAY_H
#define PURE3D_TPARTICLEARRAY_H

// pure3d particles and the particle pools of the particle systems.
//
// Particle pool TU (src/pure3d/tParticleArray.cpp):
// .text 0x8017E85C-0x8017F13C, __sinit 0x8017F13C (.ctors 0x801FC560), .data
// 0x802565F8-0x80256750, .sdata2 0x802ABB08-0x802ABB10, .bss 0x8029BA38 (0x28),
// .sbss 0x802A9958-0x802A9968.
// The particle constructors (tParticle 0x801861A0, tPointParticle 0x80186254, tSpriteParticle
// 0x80186330) live in the later tParticle TU (0x801861A0-0x801863E0).
//
// A pool owns an array of particles plus two pointer lists: the live particles (m_alive,
// m_numAlive) and the free ones (m_dead, m_numDead, used as a stack). Pools share a global
// particle budget (s_maxParticles, unlimited when <= 0).
#include "pure3d/tRefCounted.h"
#include "radmath/vector.hpp"

// vtable 0x802566C8, size 0x64
class tParticle {
public:
    tParticle(); // 0x801861A0
    virtual ~tParticle() {}                           // 0x08 0x8017F0F0 (weak)
    virtual float GetAge() { return m_age; }          // 0x0C 0x8017F0E0 (weak)
    virtual void SetAge(float age) { m_age = age; }   // 0x10 0x8017F0E8 (weak)

    float m_age;            // 0x04
    float m_life;           // 0x08 the particle dies once m_age passes it
    float m_unkC;           // 0x0C
    float m_unk10;          // 0x10
    float m_unk14;          // 0x14
    float m_unk18;          // 0x18
    rmt::Vector m_unk1C;    // 0x1C
    rmt::Vector m_unk28;    // 0x28
    rmt::Vector m_direction; // 0x34 unit direction (set by the generators)
    rmt::Vector m_position; // 0x40
    rmt::Vector m_unk4C;    // 0x4C
    rmt::Vector m_unk58;    // 0x58
};

// vtable 0x802566DC, size 0x74
class tPointParticle : public tParticle {
public:
    tPointParticle();          // 0x80186254
    virtual ~tPointParticle(); // 0x8017EAC4

    unsigned int m_colour; // 0x64
    unsigned int m_unk68;  // 0x68
    int m_unk6C;           // 0x6C
    float m_unk70;         // 0x70
};

// vtable 0x80256644, size 0x80
class tSpriteParticle : public tPointParticle {
public:
    tSpriteParticle();          // 0x80186330
    virtual ~tSpriteParticle(); // 0x8017EE58

    int m_unk74;   // 0x74
    float m_unk78; // 0x78
    float m_unk7C; // 0x7C
};

// vtable 0x80256734, size 0x20
class tParticleArray : public tRefCounted {
public:
    tParticleArray()
        : m_maxCount(0), m_numAlive(0), m_numDead(0), m_alive(0), m_dead(0), m_type(4) {}
    virtual ~tParticleArray();                     // 0x08 0x8017E85C
    virtual tParticle* GetParticle(int index) = 0; // 0x0C
    virtual void Allocate(int count) = 0;          // 0x10
    virtual void Free() = 0;                       // 0x14
    virtual void Reset() = 0;                      // 0x18 kills every particle

    void Update(float deltaTime); // 0x8017E8E0 ages the live particles, then Sort()
    void Sort();                  // 0x8017E934 moves expired particles to the free list

    static int s_maxParticles; // 0x802A995C global budget (<= 0: unlimited)
    static int s_numParticles; // 0x802A9960 particles allocated by all pools

    int m_maxCount;      // 0x08
    int m_numAlive;      // 0x0C
    int m_numDead;       // 0x10
    tParticle** m_alive; // 0x14
    tParticle** m_dead;  // 0x18
    int m_type;          // 0x1C 0 point, 2 sprite
};

// vtable 0x80256718, size 0x24
class tPointParticleArray : public tParticleArray {
public:
    tPointParticleArray();                           // 0x8017E9AC
    virtual ~tPointParticleArray();                  // 0x8017EA1C
    virtual tParticle* GetParticle(int index);       // 0x8017ED2C
    virtual void Allocate(int count);                // 0x8017EB20
    virtual void Free();                             // 0x8017EC3C
    virtual void Reset();                            // 0x8017ECB0

    tPointParticle* m_particles; // 0x20
};

// vtable 0x802566AC, size 0x24
class tSpriteParticleArray : public tParticleArray {
public:
    tSpriteParticleArray();                          // 0x8017ED3C
    virtual ~tSpriteParticleArray();                 // 0x8017EDB0
    virtual tParticle* GetParticle(int index);       // 0x8017F0D0
    virtual void Allocate(int count);                // 0x8017EEC4
    virtual void Free();                             // 0x8017EFE0
    virtual void Reset();                            // 0x8017F054

    tSpriteParticle* m_particles; // 0x20
};

#endif
