#ifndef GAME_DRIVERDIALOG_H
#define GAME_DRIVERDIALOG_H

// The driverDialog TU: .text 0x80073470-0x800739BC, .data 0x8020F6C8-0x8020F860 (RTTI, the
// driverDialog / IDriverDialog / IVoiceDialog vtables). Size 0x7C (voiceDialogManager news it).

#include "game/GlobalSound.h"
#include "game/IVoiceDialog.h"

class driverDialog : public GlobalSoundCallback, public IDriverDialog {
public:
    driverDialog(const char* name, DialogCallback* callback, int unk24, radMemoryAllocator allocator);
    virtual ~driverDialog();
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

    virtual void fn_slot0();

    bool fn_800737D0(int event, int mode, unsigned int id);
    bool fn_80073820(int event, IVoiceDialog* first, IVoiceDialog* second, unsigned int id);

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
