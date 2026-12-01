// The pedestrianDialog TU: .text 0x800744C4-0x800749F4, .data 0x8020FBF8-0x8020FDC8.
#include "game/pedestrianDialog.h"

extern "C" char* strcpy(char* dst, const char* src);

// @data 0x80205BA0 __vt__19GlobalSoundCallback
// @data 0x80205F64 __vt__9IRefCount
// @data 0x8020F80C __vt__12IVoiceDialog
// @data 0x8020FD2C __vt__17IPedestrianDialog

// 0x800744C4
pedestrianDialog::pedestrianDialog(const char* name, DialogCallback* callback, int unk24, radMemoryAllocator allocator) {
    m_callback = callback;
    m_unk24 = unk24;
    m_refCount = 1;
    strcpy(m_name, name);
    m_manager = fn_8007117C(allocator);
    m_manager->AddRef();
    GlobalSound::GetInstance(&m_globalSound, this, allocator);
}

// 0x80074588
pedestrianDialog::~pedestrianDialog() {
    fn_80070918(m_manager, &m_unk10, &m_queue2, &m_queue1, &m_globalSound, m_unk24);
    m_manager = 0;
}

// 0x8007460C
void pedestrianDialog::AddRef() {
    m_refCount++;
}

// 0x8007461C
void pedestrianDialog::Release() {
    m_refCount--;
    if (m_refCount == 0) {
        delete this;
    }
}

// 0x8007466C
void pedestrianDialog::vf18() {
    fn_80072058(m_queue2);
}

// 0x80074690
void pedestrianDialog::GetCallback(DialogCallback** out) {
    *out = m_callback;
}

// 0x8007469C
const char* pedestrianDialog::GetName() {
    return m_name;
}

// 0x800746A4
int pedestrianDialog::GetType() {
    return 3;
}

// 0x800746AC
void pedestrianDialog::GetQueue(DialogQueue** out) {
    if (m_queue1 != 0) {
        m_queue1->AddRef();
    }
    *out = m_queue1;
}

// 0x80074704
void pedestrianDialog::fn_slot0() {
    fn_800709E8(m_manager, &m_unkC, &m_unk8, &m_unk28, this, 3, m_name);
}

// 0x8007474C
void pedestrianDialog::vf30() {
    fn_80070C70(m_manager, &m_unkC, &m_unk8, &m_unk28, this, &m_unk10, &m_unk38, &m_queue1, 3,
                &m_queue2, m_callback);
}

// 0x800747B0
void pedestrianDialog::vf10(int event) {
    unsigned int id = fn_800706D4(m_manager);
    fn_80070E00(m_manager, this, event, m_unk38, m_queue1, m_queue2, 0, id);
}

// 0x8007481C
void pedestrianDialog::vf14(int event) {
    if (m_unk38) {
        fn_8007329C(m_queue2, this, event);
    }
}

// 0x80074860
void pedestrianDialog::SetCallback(DialogCallback* callback) {
    m_callback = callback;
}

// 0x80074868
void pedestrianDialog::vf38() {
    if (m_unk38) {
        fn_80072E40(m_queue2, this);
    }
}

// 0x800748A8
void pedestrianDialog::vf3C() {
    if (m_unk38) {
        fn_80072ED8(m_queue2, this);
    }
}

// 0x800748E8
void pedestrianDialog::vf40() {
    if (m_unk38) {
        fn_80072F70(m_queue2, this);
    }
}

// 0x80074928
void pedestrianDialog::vf44() {
    if (m_unk38) {
        fn_80073008(m_queue2, this);
    }
}

// 0x80074968
void pedestrianDialog::ClearCallback() {
    m_callback = 0;
}

// IPedestrianDialog-in-pedestrianDialog thunks:
// @rename 0x80074974 @4@Release__16pedestrianDialogFv
// @rename 0x8007497C @4@AddRef__16pedestrianDialogFv
// @rename 0x80074984 @4@GetQueue__16pedestrianDialogFPP11DialogQueue
// @rename 0x8007498C @4@vf30__16pedestrianDialogFv
// @rename 0x80074994 @4@GetCallback__16pedestrianDialogFPP14DialogCallback
// @rename 0x8007499C @4@GetType__16pedestrianDialogFv
// @rename 0x800749A4 @4@GetName__16pedestrianDialogFv
// @rename 0x800749AC @4@ClearCallback__16pedestrianDialogFv
// @rename 0x800749B4 @4@SetCallback__16pedestrianDialogFP14DialogCallback
// @rename 0x800749BC @4@vf18__16pedestrianDialogFv
// @rename 0x800749C4 @4@vf14__16pedestrianDialogFi
// @rename 0x800749CC @4@vf10__16pedestrianDialogFi
// @rename 0x800749D4 @4@vf44__16pedestrianDialogFv
// @rename 0x800749DC @4@vf40__16pedestrianDialogFv
// @rename 0x800749E4 @4@vf3C__16pedestrianDialogFv
// @rename 0x800749EC @4@vf38__16pedestrianDialogFv
