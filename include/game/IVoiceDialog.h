#ifndef GAME_IVOICEDIALOG_H
#define GAME_IVOICEDIALOG_H

// The voice dialog interfaces implemented by driverDialog, passengerDialog and pedestrianDialog
// (all pure, no code of their own). The slots are named by their offset in the IVoiceDialog
// vtable where the behaviour is not evident.

#include "game/duckInfo.h" // IRefCount, radMemoryAllocator

class DialogQueue;

// TODO(header): DialogCallback (no code of its own; DriverDialogCallback and
// PassengerDialogCallback implement it). Notified when a dialog line starts / finishes.
#ifndef GAME_DIALOGCALLBACK_TODO_DECLARED
#define GAME_DIALOGCALLBACK_TODO_DECLARED
class DialogCallback {
public:
    virtual ~DialogCallback() {}
    virtual void vf0C(int event) = 0; // 0xC: the line started
    virtual void vf10(int event) = 0; // 0x10: the line finished
};
#endif
// end TODO(header)

class IVoiceDialog : public IRefCount {
public:
    virtual void vf10(int event) = 0;            // 0x10: play the dialog for an event
    virtual void vf14(int event) = 0;            // 0x14: queue the dialog for an event
    virtual void vf18() = 0;                     // 0x18
    virtual void SetCallback(DialogCallback* callback) = 0; // 0x1C
    virtual void ClearCallback() = 0;                       // 0x20
    virtual const char* GetName() = 0;           // 0x24
    virtual int GetType() = 0;                   // 0x28: 1 driver, 2 passenger, 3 pedestrian
    virtual void GetCallback(DialogCallback** out) = 0;     // 0x2C
    virtual void vf30() = 0;                     // 0x30
    virtual void GetQueue(DialogQueue** out) = 0; // 0x34 (AddRefs the queue)
};

class IDriverDialog : public IVoiceDialog {};

// TODO(header): voiceDialogManager / DialogQueue (game/voiceDialogManager.cpp and
// game/DialogQueue.cpp). Only what the dialogs use; their methods are called by fn_ name.
#ifndef GAME_VOICEDIALOGMANAGER_TODO_DECLARED
#define GAME_VOICEDIALOGMANAGER_TODO_DECLARED
class GlobalSound;

class voiceDialogManager : public IRefCount {};

class DialogQueue : public IRefCount {};

extern "C" voiceDialogManager* fn_8007117C(radMemoryAllocator allocator); // GetInstance
extern "C" unsigned int fn_800706D4(voiceDialogManager* self);           // next request id
extern "C" void fn_80070918(voiceDialogManager* self, int* a, DialogQueue** queue2,
                            DialogQueue** queue1, GlobalSound** globalSound, int unk);
extern "C" void fn_800709E8(voiceDialogManager* self, int* a, int* b, int* c, IVoiceDialog* dialog,
                            int type, const char* name);
extern "C" void fn_80070C70(voiceDialogManager* self, int* a, int* b, int* c, IVoiceDialog* dialog,
                            int* d, bool* e, DialogQueue** queue1, int type, DialogQueue** queue2,
                            DialogCallback* callback);
extern "C" bool fn_80070E00(voiceDialogManager* self, IVoiceDialog* dialog, int event, bool flag,
                            DialogQueue* queue1, DialogQueue* queue2, int mode, unsigned int id);

extern "C" bool fn_800719BC(DialogQueue* self, int event, const char** file1, const char** file2,
                            int* a, unsigned int* volume1, unsigned int* volume2, int* b, int* c);
extern "C" void fn_80071CE4(DialogQueue* self, IVoiceDialog* dialog, int event, const char* file,
                            int a, int index, unsigned int volume, int b, unsigned int id);
extern "C" void fn_80072058(DialogQueue* self);
extern "C" void fn_80072E40(DialogQueue* self, IVoiceDialog* dialog);
extern "C" void fn_80072ED8(DialogQueue* self, IVoiceDialog* dialog);
extern "C" void fn_80072F70(DialogQueue* self, IVoiceDialog* dialog);
extern "C" void fn_80073008(DialogQueue* self, IVoiceDialog* dialog);
extern "C" void fn_8007329C(DialogQueue* self, IVoiceDialog* dialog, int event);
#endif
// end TODO(header)

#endif
