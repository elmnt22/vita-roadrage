#ifndef RADCORE_RADSOUNDEFFECTGCN_H
#define RADCORE_RADSOUNDEFFECTGCN_H

// radsound GameCube backend: radSoundEffectGcn, the abstract base of the GameCube aux-bus effects
// (radSoundEffectStdReverbGcn). TU radSoundEffectGcn.cpp: .text 0x801F6E24-0x801F6EE4 (tail of
// the provisional radSoundBufferAsyncClearerGcn unit), .data 0x80268CC8-0x80268DAC (vtable
// 0x80268D54).
#include "radcore/radsoundobjectgcn.h"

// TODO(header): radsound HAL effect interface (B owns the HAL headers; slot names are stand-ins).
#ifndef RADSOUND_HAL_EFFECT_TODO_DECLARED
#define RADSOUND_HAL_EFFECT_TODO_DECLARED
class IRadSoundHalEffect : public IRefCount {
public:
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
};
#endif
// end TODO(header)

class radSoundEffectGcn : public IRadSoundHalEffect, public radSoundObjectGcn {
public:
    virtual ~radSoundEffectGcn();
    // The four effect slots of the GameCube backend (implemented by the reverb).
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;

    // Aux-bus callback registered (AXRegisterAuxACallback / AuxB) while no effect is attached.
    static void NullAuxCallback(void* data, void* context);
};

#endif
