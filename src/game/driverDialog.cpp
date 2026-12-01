// The driverDialog TU: .text 0x80073470-0x800739BC, .data 0x8020F6C8-0x8020F860.
#include "game/driverDialog.h"

extern "C" char* strcpy(char* dst, const char* src);

// @data 0x80205BA0 __vt__19GlobalSoundCallback
// @data 0x80205F64 __vt__9IRefCount
// @data 0x8020F80C __vt__12IVoiceDialog
// @data 0x8020F7D4 __vt__13IDriverDialog

// 0x80073470
driverDialog::driverDialog(const char* name, DialogCallback* callback, int unk24, radMemoryAllocator allocator) {
    m_callback = callback;
    m_unk24 = unk24;
    m_refCount = 1;
    m_unk38 = false;
    strcpy(m_name, name);
    m_manager = fn_8007117C(allocator);
    m_manager->AddRef();
    GlobalSound::GetInstance(&m_globalSound, this, allocator);
}

// 0x8007353C
driverDialog::~driverDialog() {
    fn_80070918(m_manager, &m_unk10, &m_queue2, &m_queue1, &m_globalSound, m_unk24);
    m_manager = 0;
}

// 0x800735C0
void driverDialog::AddRef() {
    m_refCount++;
}

// 0x800735D0
void driverDialog::Release() {
    m_refCount--;
    if (m_refCount == 0) {
        delete this;
    }
}

// 0x80073620
void driverDialog::vf18() {
    fn_80072058(m_queue2);
}

// 0x80073644
void driverDialog::GetCallback(DialogCallback** out) {
    *out = m_callback;
}

// 0x80073650
const char* driverDialog::GetName() {
    return m_name;
}

// 0x80073658
int driverDialog::GetType() {
    return 1;
}

// 0x80073660
void driverDialog::GetQueue(DialogQueue** out) {
    if (m_queue1 != 0) {
        m_queue1->AddRef();
    }
    *out = m_queue1;
}

// 0x800736B8
void driverDialog::fn_slot0() {
    fn_800709E8(m_manager, &m_unkC, &m_unk8, &m_unk28, this, 1, m_name);
}

// 0x80073700
void driverDialog::vf30() {
    fn_80070C70(m_manager, &m_unkC, &m_unk8, &m_unk28, this, &m_unk10, &m_unk38, &m_queue1, 1,
                &m_queue2, m_callback);
}

// 0x80073764
void driverDialog::vf10(int event) {
    unsigned int id = fn_800706D4(m_manager);
    fn_80070E00(m_manager, this, event, m_unk38, m_queue1, m_queue2, 0, id);
}

// 0x800737D0
bool driverDialog::fn_800737D0(int event, int mode, unsigned int id) {
    return fn_80070E00(m_manager, this, event, m_unk38, m_queue1, m_queue2, mode, id);
}

// 0x80073820
bool driverDialog::fn_80073820(int event, IVoiceDialog* first, IVoiceDialog* second,
                               unsigned int id) {
    const char* file1 = 0;
    const char* file2 = 0;
    int a = 0;
    unsigned int volume1 = 0;
    unsigned int volume2 = 0;
    int b = 0;
    int c = 0;
    if (fn_800719BC(m_queue1, event, &file1, &file2, &a, &volume1, &volume2, &b, &c)) {
        fn_80071CE4(m_queue2, first, event, file1, a, 1, volume1, b, id);
        fn_80071CE4(m_queue2, second, event, file2, a, 2, volume2, c, id);
        return true;
    }
    return false;
}

// 0x80073904
void driverDialog::vf14(int event) {
    if (m_unk38) {
        fn_8007329C(m_queue2, this, event);
    }
}

// 0x80073948
void driverDialog::SetCallback(DialogCallback* callback) {
    m_callback = callback;
}

// 0x80073950
void driverDialog::ClearCallback() {
    m_callback = 0;
}

// IDriverDialog-in-driverDialog thunks:
// @rename 0x8007395C @4@Release__12driverDialogFv
// @rename 0x80073964 @4@AddRef__12driverDialogFv
// @rename 0x8007396C @4@GetQueue__12driverDialogFPP11DialogQueue
// @rename 0x80073974 @4@vf30__12driverDialogFv
// @rename 0x8007397C @4@GetCallback__12driverDialogFPP14DialogCallback
// @rename 0x80073984 @4@GetType__12driverDialogFv
// @rename 0x8007398C @4@GetName__12driverDialogFv
// @rename 0x80073994 @4@ClearCallback__12driverDialogFv
// @rename 0x8007399C @4@SetCallback__12driverDialogFP14DialogCallback
// @rename 0x800739A4 @4@vf18__12driverDialogFv
// @rename 0x800739AC @4@vf14__12driverDialogFi
// @rename 0x800739B4 @4@vf10__12driverDialogFi
