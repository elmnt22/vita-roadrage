#ifndef GAME_PEDESTRIANDIALOG_H
#define GAME_PEDESTRIANDIALOG_H

// The pedestrianDialog TU: .text 0x800744C4-0x800749F4, .data 0x8020FBF8-0x8020FDC8 (RTTI, the
// pedestrianDialog / IPedestrianDialog vtables, then the linker-zeroed duplicates of the IVoiceDialog /
// IRefCount / GlobalSoundCallback vtables). Size 0x7C (voiceDialogManager news it).

#include "game/GlobalSound.h"
#include "game/IVoiceDialog.h"

class IPedestrianDialog : public IVoiceDialog {
public:
    virtual void vf38() = 0; // 0x38
    virtual void vf3C() = 0; // 0x3C
    virtual void vf40() = 0; // 0x40
    virtual void vf44() = 0; // 0x44
};

class pedestrianDialog : public GlobalSoundCallback, public IPedestrianDialog {
public:
    pedestrianDialog(const char* name, DialogCallback* callback, int unk24, radMemoryAllocator allocator);
    virtual ~pedestrianDialog();
    virtual void AddRef();
    virtual void Release();
    virtual void vf10(int event);
    virtual void vf14(int event);
    virtual void GetCallback(DialogCallback** out);
    virtual void vf18();
    virtual const char* GetName();
    virtual int GetType();
    virtual void SetCallback(DialogCallback* callback);
    virtual void ClearCallback();
    virtual void vf30();
    virtual void GetQueue(DialogQueue** out);
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();

    virtual void fn_slot0();

    int m_unk8;                   // 0x8
    int m_unkC;                   // 0xC
    int m_unk10;                  // 0x10
    DialogCallback* m_callback;   // 0x14
    DialogQueue* m_queue1;        // 0x18
    DialogQueue* m_queue2;        // 0x1C
    GlobalSound* m_globalSound;   // 0x20
    int m_unk24;                  // 0x24
    int m_unk28;                  // 0x28
    int m_unk2C;                  // 0x2C
    voiceDialogManager* m_manager; // 0x30
    unsigned int m_refCount;      // 0x34
    bool m_unk38;                 // 0x38
    char m_name[64];              // 0x39
};

#endif
