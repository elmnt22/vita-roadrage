#ifndef RADCORE_RADSOUNDBUFFERGCN_H
#define RADCORE_RADSOUNDBUFFERGCN_H

// radsound GameCube backend: the ARAM sound buffer (radSoundBufferGcn) and its asynchronous
// MRAM -> ARAM transfers (radSoundBufferAsyncRequestGcn: an ARQ request queue with a high and a
// low priority list; radSoundBufferAsyncLoaderGcn: file -> buffer, deinterleaving / byte
// swapping PCM; radSoundBufferAsyncClearerGcn: fills a buffer region with silence).
//
// TU radSoundBufferGcn.cpp: .text 0x801F5248-0x801F5998 (provisional units radRefCount_17,
//   radSoundObjectGcn, radSoundBufferGcn), .sbss 0x802A9B50.
// TU radSoundBufferAsyncLoaderGcn.cpp: .text 0x801F5998-0x801F6410.
// TU radSoundBufferAsyncRequestGcn.cpp: .text 0x801F6410-0x801F6930, .sbss 0x802A9B58-0x802A9B70.
// TU radSoundBufferAsyncClearerGcn.cpp: .text 0x801F6930-0x801F6E24.
#include "radcore/radsoundobjectgcn.h" // radSoundObjectGcn, ref<T>, IRadTimer, IRadFile
#include "radcore/radlinkedclass.h"
#include "sdk/ar.h" // ARQRequest
#include "sdk/os.h" // DCFlushRange

// TODO(header): radsound HAL interfaces (B owns the HAL headers; only what the GameCube buffer
// uses, names are stand-ins).
#ifndef RADSOUND_HAL_BUFFER_TODO_DECLARED
#define RADSOUND_HAL_BUFFER_TODO_DECLARED
extern "C" int fn_800FD8EC(const void* a, const void* b, unsigned long n); // memcmp

// Audio format description (the radsoundheader TU, 0x801EF478-0x801EFC70).
struct radSoundHalAudioFormatInfo {
    unsigned int m_unk0;         // 0x0
    char m_encoding[4];          // 0x4 "VAG ", "PCM " (little endian), "PCMB" (big endian), "XADP"
    unsigned int m_channels;     // 0x8
    unsigned int m_bitsPerSample; // 0xC
    unsigned int m_unk10;        // 0x10
    unsigned int m_unk14;        // 0x14
    unsigned int m_dataOffset;   // 0x18 (byte offset of the sample data in a sound file)
};

enum radSoundHalEncoding {
    radSoundHalEncodingPcm = 0,  // "PCM "
    radSoundHalEncodingVag = 1,  // "VAG "
    radSoundHalEncodingPcmB = 2, // "PCMB"
    radSoundHalEncodingXadp = 3  // "XADP"
};

class radSoundHalAudioFormat : public IRefCount {
public:
    int GetEncoding() {
        int encoding;
        if (fn_800FD8EC(m_pInfo->m_encoding, "VAG ", 4) == 0) {
            encoding = radSoundHalEncodingVag;
        } else if (fn_800FD8EC(m_pInfo->m_encoding, "PCM ", 4) == 0) {
            encoding = radSoundHalEncodingPcm;
        } else if (fn_800FD8EC(m_pInfo->m_encoding, "PCMB", 4) == 0) {
            encoding = radSoundHalEncodingPcmB;
        } else if (fn_800FD8EC(m_pInfo->m_encoding, "XADP", 4) == 0) {
            encoding = radSoundHalEncodingXadp;
        } else {
            encoding = -1;
        }
        return encoding;
    }
    unsigned int GetNumberOfChannels() { return m_pInfo->m_channels; }
    unsigned int GetBitsPerSample() { return m_pInfo->m_bitsPerSample; }
    unsigned int GetDataOffset() { return m_pInfo->m_dataOffset; }

    unsigned char m_pad4[0xC];
    radSoundHalAudioFormatInfo* m_pInfo; // 0x10
};
extern "C" unsigned int fn_801EF478(radSoundHalAudioFormat* format, unsigned int frames); // FramesToBytes
extern "C" unsigned int fn_801EF780(radSoundHalAudioFormat* format, unsigned int bytes);  // BytesToFrames

class IRadSoundHalMemoryRegion : public IRefCount {
public:
    virtual unsigned int GetStartAddress() = 0; // 0x10
};

class IRadSoundHalBufferLoadCallback : public IRefCount {
public:
    virtual void OnBufferLoadComplete() = 0; // 0x10
};

class IRadSoundHalBufferClearCallback : public IRefCount {
public:
    virtual void OnBufferClearComplete() = 0; // 0x10
};

class IRadSoundHalBuffer : public IRefCount {
public:
    virtual void Initialize(radSoundHalAudioFormat* format, unsigned int sizeInFrames,
                            IRadSoundHalMemoryRegion* region, bool looping) = 0; // 0x10
    virtual bool IsLooping() = 0;                                               // 0x14
    virtual unsigned int GetSizeInFrames() = 0;                                 // 0x18
    virtual radSoundHalAudioFormat* GetFormat() = 0;                            // 0x1C
    virtual void LoadAsync(IRadFile* file, unsigned int bufferStartFrame,
                           unsigned int numberOfFrames, unsigned int fileStartFrame,
                           int priority, IRadSoundHalBufferLoadCallback* callback) = 0; // 0x20
    virtual void ClearAsync(unsigned int bufferStartFrame, unsigned int numberOfFrames,
                            int priority, IRadSoundHalBufferClearCallback* callback) = 0; // 0x24
};
#endif
// end TODO(header)

class radSoundBufferGcn : public IRadSoundHalBuffer,
                         public radLinkedClass<radSoundBufferGcn>,
                         public radSoundObjectGcn {
public:
    radSoundBufferGcn();
    virtual ~radSoundBufferGcn();

    virtual void AddRef();
    virtual void Release();
    virtual void Initialize(radSoundHalAudioFormat* format, unsigned int sizeInFrames,
                            IRadSoundHalMemoryRegion* region, bool looping);
    virtual bool IsLooping();
    virtual unsigned int GetSizeInFrames();
    virtual radSoundHalAudioFormat* GetFormat();
    virtual void LoadAsync(IRadFile* file, unsigned int bufferStartFrame,
                           unsigned int numberOfFrames, unsigned int fileStartFrame, int priority,
                           IRadSoundHalBufferLoadCallback* callback);
    virtual void ClearAsync(unsigned int bufferStartFrame, unsigned int numberOfFrames,
                            int priority, IRadSoundHalBufferClearCallback* callback);

    unsigned int GetSizeInBytes();                                   // 0x801F57C4
    unsigned int GetChannelAddress(unsigned int channel);            // 0x801F57CC (ARAM bytes)
    unsigned int GetChannelSampleAddress(unsigned int channel);      // 0x801F5808 (ARAM samples)
    unsigned int GetChannelSizeInBytes();                            // 0x801F5858

    bool m_looping;                            // 0x18
    unsigned int m_sizeInBytes;                // 0x1C
    unsigned int m_aramAddress;                // 0x20 (32-byte aligned start of the region)
    ref<IRadSoundHalMemoryRegion> m_xRegion;   // 0x24
    ref<radSoundHalAudioFormat> m_xFormat;     // 0x28
}; // 0x2C
extern "C" radSoundBufferGcn* fn_801F5890(radMemoryAllocator allocator); // radSoundHalBufferCreate

// One queued MRAM -> ARAM transfer job; the head of its priority list is running. Derived classes
// start a transfer with Transfer(); OnTimerDone() polls the ARQ callback's mark every tick and calls
// OnTransferDone() when the DMA has finished.
class radSoundBufferAsyncRequestGcn : public IRadTimerCallback, public radSoundObjectGcn {
public:
    radSoundBufferAsyncRequestGcn(radSoundBufferGcn* buffer, int priority);
    virtual ~radSoundBufferAsyncRequestGcn();
    virtual void OnTimerDone(unsigned int elapsedTime, void* userData);
    virtual void Start() = 0;          // 0x1C
    virtual void OnTransferDone() = 0; // 0x20

    void Queue();
    void Transfer(void* source, unsigned int destination, unsigned int length);
    static void ArqCallback(u32 pointerToARQRequest);
    static void Initialize(unsigned int transferBufferSize, radMemoryAllocator allocator);
    static void Terminate();

    static radSoundBufferAsyncRequestGcn* s_pHighPriorityHead; // 0x802A9B58
    static radSoundBufferAsyncRequestGcn* s_pLowPriorityHead;  // 0x802A9B5C
    static char* s_pTransferBuffer;                            // 0x802A9B60
    static char* s_pConvertBuffer;                             // 0x802A9B64
    static unsigned int s_transferSize;                        // 0x802A9B68
    static radMemoryAllocator s_allocator;                     // 0x802A9B6C

    ref<radSoundBufferGcn> m_xBuffer;          // 0x10
    radSoundBufferAsyncRequestGcn* m_pNext;    // 0x14
    ARQRequest m_arqRequest;                   // 0x18 (owner: 0xAAAAAAAA idle, 0xDDDDDDDD done)
    bool m_highPriority;                       // 0x38
    ref<IRefCount> m_xUnknown3C;               // 0x3C (never set)
    ref<IRadTimer> m_xTimer;                   // 0x40
}; // 0x44

class radSoundBufferAsyncLoaderGcn : public IRadFileCompletionCallback,
                                     public radSoundBufferAsyncRequestGcn {
public:
    radSoundBufferAsyncLoaderGcn(radSoundBufferGcn* buffer, IRadFile* file,
                                 unsigned int bufferStartFrame, unsigned int numberOfFrames,
                                 unsigned int fileStartFrame, int priority,
                                 IRadSoundHalBufferLoadCallback* callback);
    virtual ~radSoundBufferAsyncLoaderGcn();
    virtual void AddRef();
    virtual void Release();
    virtual void OnFileOperationsComplete(void* userData);
    virtual void Start();
    virtual void OnTransferDone();

    void ReadBlock();
    void Convert();
    void TransferChannel();

    unsigned int m_fileOffset;    // 0x48 (bytes)
    unsigned int m_bufferOffset;  // 0x4C (bytes per channel)
    unsigned int m_totalBytes;    // 0x50
    unsigned int m_channel;       // 0x54
    bool m_unk58;                 // 0x58
    unsigned int m_blockSize;     // 0x5C
    unsigned int m_bytesLoaded;   // 0x60
    ref<IRadFile> m_xFile;        // 0x64
    ref<IRadSoundHalBufferLoadCallback> m_xCallback; // 0x68
}; // 0x6C

class radSoundBufferAsyncClearerGcn : public radSoundBufferAsyncRequestGcn {
public:
    radSoundBufferAsyncClearerGcn(radSoundBufferGcn* buffer, unsigned int bufferStartFrame,
                                  unsigned int numberOfFrames, int priority,
                                  IRadSoundHalBufferClearCallback* callback);
    virtual ~radSoundBufferAsyncClearerGcn();
    virtual void Start();
    virtual void OnTransferDone();
    virtual void AddRef();
    virtual void Release();

    void TransferBlock();

    unsigned int m_bufferOffset;  // 0x44 (bytes per channel)
    unsigned int m_channel;       // 0x48
    unsigned int m_blockSize;     // 0x4C
    unsigned int m_bytesCleared;  // 0x50
    unsigned int m_totalBytes;    // 0x54 (bytes per channel)
    ref<IRadSoundHalBufferClearCallback> m_xCallback; // 0x58
}; // 0x5C

#endif
