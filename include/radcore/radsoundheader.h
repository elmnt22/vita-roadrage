#ifndef RADCORE_RADSOUNDHEADER_H
#define RADCORE_RADSOUNDHEADER_H

// radsound file header: the 0x40-byte header at the start of a sound file (encoding, channels,
// bits per sample, ...) and the sample <-> byte conversions for its encoding. Portable code.
//
// TU radsoundheader.cpp: .text 0x801EF478-0x801EFD84 (split between provisional
// radSoundHalListener, up to 0x801EFC70, and radSoundMemoryRegion), .data 0x802677B0-0x80267858,
// .sdata 0x802A8800-0x802A8820 (the encoding strings).

#include "radcore/radmemory.h" // radRefCount, fn_801D15B8 / fn_801D1654 (aligned alloc / free)

// Sample encodings (the 4 characters at header + 0x4).
enum radSoundEncoding {
    radSoundEncoding_Unknown = -1,
    radSoundEncoding_PCM = 0,     // "PCM "
    radSoundEncoding_VAG = 1,     // "VAG " (PlayStation ADPCM, 28 samples in 16 bytes per channel)
    radSoundEncoding_PCMB = 2,    // "PCMB" (big-endian PCM)
    radSoundEncoding_XADPCM = 3   // "XADP" (Xbox ADPCM, 64 samples in 36 bytes per channel)
};

// The header as stored in the file (allocated 0x40 bytes, 0x80 aligned).
struct radSoundHeaderData {
    unsigned int m_00;            // 0x0
    char m_encoding[4];           // 0x4
    unsigned int m_channels;      // 0x8
    unsigned int m_bitsPerSample; // 0xC
    unsigned int m_10;            // 0x10
    unsigned int m_14;            // 0x14
    unsigned int m_dataOffset;    // 0x18 (sample data start in the file)
};

class radSoundHeader : public IRefCount, public radRefCount {
public:
    virtual void AddRef();
    virtual void Release();

    radSoundHeader();
    virtual ~radSoundHeader();

    int GetEncoding() const;
    unsigned int GetBytesPerSampleFrame() const {
        return (m_pData->m_bitsPerSample / 8) * m_pData->m_channels;
    }

    radSoundHeaderData* m_pData; // 0x10
};

// Kept on their fn_ names: the not yet decompiled HAL buffer code calls them so.
extern "C" {
unsigned int fn_801EF478(radSoundHeader* header, unsigned int samples); // SamplesToBytes
unsigned int fn_801EF780(radSoundHeader* header, unsigned int bytes);   // BytesToSamples
void fn_801EFA8C(radSoundHeader* header); // byte-swaps fields 0x8-0x18 (little-endian file)
radSoundHeader* fn_801EFBB0(radMemoryAllocator allocator); // radSoundHeaderCreate
}

#endif
