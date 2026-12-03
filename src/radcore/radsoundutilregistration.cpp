// UNIT-NOTE: radcore/radsoundutilregistration.cpp (real name unknown: radsound utility/HAL factory
// registration): .text 0x801EC7F0-0x801EC8EC, .data 0x80266DE8-0x80266F78 (the class name strings;
// the pool also holds "Queueing", "QueuedPlay", "Stopping", "Unknown State" and a memory region
// report format whose functions were dead-stripped).
#include "radcore/radsoundutil.h"
#include "radcore/radnamespace.h" // fn_801E6CAC (radFactoryRegister)

// TODO(header): HAL / sequencer / effect factories registered here (other radsound TUs).
extern "C" {
IRefCount* fn_801F1718(radMemoryAllocator allocator); // radSoundClipCreate
IRefCount* fn_801F2BC4(radMemoryAllocator allocator); // radSoundClipPlayerCreate
IRefCount* fn_801EE4B4(radMemoryAllocator allocator); // radSoundUtilEventSequencerCreate
IRefCount* fn_801F9C10(radMemoryAllocator allocator); // radSoundEffectStdReverbGcnCreate
}
// end TODO(header)

// 0x801EC7F0
void fn_801EC7F0() {
    fn_801E6CAC("radSoundClip", fn_801F1718);
    fn_801E6CAC("radSoundClipPlayer", fn_801F2BC4);
    fn_801E6CAC("radSoundStreamPlayer", (radFactoryCreateFunction)fn_801F51AC);
    fn_801E6CAC("radSoundFade", (radFactoryCreateFunction)radSoundFadeCreate);
    fn_801E6CAC("radSoundMultiplier", (radFactoryCreateFunction)radSoundMultiplierCreate);
    fn_801E6CAC("radSoundKnob", (radFactoryCreateFunction)radSoundKnobCreate);
    fn_801E6CAC("radSoundChannelSwitch", (radFactoryCreateFunction)radSoundChannelSwitchCreate);
    fn_801E6CAC("radSoundPlayListItem", (radFactoryCreateFunction)radSoundPlayListItemCreate);
    fn_801E6CAC("radSoundPlayList", (radFactoryCreateFunction)radSoundPlayListCreate);
    fn_801E6CAC("radSoundJukeBox", (radFactoryCreateFunction)radSoundJukeBoxCreate);
    fn_801E6CAC("radSoundUtilEventSequencer", fn_801EE4B4);
    fn_801E6CAC("radSoundUtilEnvelope", (radFactoryCreateFunction)radSoundUtilEnvelopeCreate);
    fn_801E6CAC("radSoundEffectStdReverbGcn", fn_801F9C10);
}
