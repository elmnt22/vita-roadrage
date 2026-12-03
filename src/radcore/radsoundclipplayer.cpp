// UNIT-NOTE: radcore/radsoundclipplayer.cpp: .text 0x801F17A4-0x801F2C18, .data 0x80267CE0-0x80268100.
#include "radcore/radsoundclip.h"

// 0x801F17A4
radSoundClipPlayer::radSoundClipPlayer(radMemoryAllocator allocator)
    : radRefCount(0), m_state(radSoundClipPlayerState_NoClip), m_holding(false), m_trim(1.0f) {
    fn_801F799C()->AddRef();
    radMemoryAllocator a = m_thisAllocator;
    radObjectListCreate(&m_xCallbacks.m_p, a);
    m_xVoice = fn_801F9694(m_thisAllocator);
    fn_801F799C()->GetRootTimerList()->CreateTimer(&m_xTimer, 1, this, 0, false, 0);
}

// 0x801F1930
radSoundClipPlayer::~radSoundClipPlayer() {
    if (m_xClip != 0) {
        m_xClip->UnregisterStateChangeCallback(ClipCallback, this);
    }
    fn_801F799C()->Release();
}

// 0x801F1AB0
void radSoundClipPlayer::vf1C() {
    m_xVoice->vf10();
}

// 0x801F1AE0
void radSoundClipPlayer::vf20() {
    m_xVoice->vf14();
}

// 0x801F1B10
void radSoundClipPlayer::SetClip(IRadSoundClip* clip) {
    AddRef();
    StopVoice();
    SetState(radSoundClipPlayerState_Stopped);
    m_xVoice.Get()->SetBuffer(0);
    if (m_xClip != 0) {
        m_xClip->UnregisterStateChangeCallback(ClipCallback, this);
    }
    m_xClip = dynamic_cast<radSoundClip*>(clip);
    if (m_xClip != 0) {
        m_xClip->RegisterStateChangeCallback(ClipCallback, this);
        if (m_xClip->GetState() == radSoundClipState_Ready) {
            OnClipReady();
            SetState(radSoundClipPlayerState_Stopped);
        } else {
            SetState(radSoundClipPlayerState_ClipLoading);
        }
    } else {
        SetState(radSoundClipPlayerState_NoClip);
    }
    Release();
}

// 0x801F1C8C
void radSoundClipPlayer::Release() {
    radRefCount::Release();
}

// 0x801F1CE8
void radSoundClipPlayer::AddRef() {
    radRefCount::AddRef();
}

// 0x801F1CF8
IRadSoundClip* radSoundClipPlayer::GetClip() {
    return m_xClip;
}

// 0x801F1D00
bool radSoundClipPlayer::IsPlaying() {
    return m_state == radSoundClipPlayerState_Playing || m_state == radSoundClipPlayerState_QueuedPlay;
}

// 0x801F1D20
void radSoundClipPlayer::Play(bool hold) {
    if (m_state == radSoundClipPlayerState_Stopped ||
        m_state == radSoundClipPlayerState_ClipLoading ||
        m_state == radSoundClipPlayerState_QueuedPlay) {
        if (hold == true && !m_holding) {
            m_holding = true;
            AddRef();
        } else if (hold == false && m_holding == true) {
            m_holding = false;
            Release();
        }
        if (m_state == radSoundClipPlayerState_Stopped) {
            StartVoice();
            SetState(radSoundClipPlayerState_Playing);
        } else if (m_state == radSoundClipPlayerState_ClipLoading) {
            SetState(radSoundClipPlayerState_QueuedPlay);
        }
    }
}

// 0x801F1E00
void radSoundClipPlayer::Stop() {
    if (m_state == radSoundClipPlayerState_Playing) {
        StopVoice();
        SetState(radSoundClipPlayerState_Stopped);
    } else if (m_state == radSoundClipPlayerState_QueuedPlay) {
        SetState(radSoundClipPlayerState_ClipLoading);
    }
    if (m_holding == true) {
        m_holding = false;
        Release();
    }
}

// 0x801F1E88
void radSoundClipPlayer::SetPositional(bool positional) {
    m_xVoice->vf6C();
}

// 0x801F1EB8
void radSoundClipPlayer::vf60() {
    m_xVoice->vf70();
}

// 0x801F1EE8
void radSoundClipPlayer::SetState(radSoundClipPlayerState state) {
    if (state != m_state) {
        m_state = state;
        AddRef();
        ref<IRadWeakCallbackWrapper> xWrapper;
        for (unsigned int i = 0; i < m_xCallbacks.Get()->GetSize(); i++) {
            xWrapper = (IRadWeakCallbackWrapper*)m_xCallbacks.Get()->GetAt(i);
            ((radSoundClipPlayerCallback)xWrapper->GetWeakCallback())(xWrapper->GetUserData(),
                                                                     state);
            xWrapper = 0;
        }
        Release();
    }
}

// 0x801F2090
radSoundClipPlayerState radSoundClipPlayer::GetState() {
    return m_state;
}

// 0x801F2098
// NONMATCHING: stack slots only (wrapper ref at 0x24, original 0x20)
void radSoundClipPlayer::RegisterStateChangeCallback(radSoundClipPlayerCallback callback,
                                                     void* userData) {
    ref<IRadWeakCallbackWrapper> xWrapper;
    radWeakCallbackWrapperCreate(&xWrapper, 0);
    xWrapper.Get()->SetWeakCallback((void*)callback);
    xWrapper->SetUserData(userData);
    m_xCallbacks->AddObject(xWrapper);
}

// 0x801F2148
void radSoundClipPlayer::UnregisterStateChangeCallback(radSoundClipPlayerCallback callback,
                                                       void* userData) {
    IRadWeakCallbackWrapper* wrapper;
    for (unsigned int i = 0; i < m_xCallbacks.Get()->GetSize(); i++) {
        wrapper = (IRadWeakCallbackWrapper*)m_xCallbacks->GetAt(i);
        if (wrapper->GetWeakCallback() == (void*)callback && wrapper->GetUserData() == userData) {
            m_xCallbacks->RemoveObject(wrapper);
            return;
        }
    }
}

// 0x801F220C
void radSoundClipPlayer::SetMuted(bool muted) {
    m_xVoice->vf44();
}

// 0x801F223C
void radSoundClipPlayer::vf28() {
    m_xVoice->vf48();
}

// 0x801F226C
void radSoundClipPlayer::SetVolume(float volume) {
    m_xVoice->vf34();
}

// 0x801F229C
void radSoundClipPlayer::vf30() {
    m_xVoice->vf38();
}

// 0x801F22CC
void radSoundClipPlayer::SetTrim(float trim) {
    if (m_trim != trim) {
        m_trim = trim;
        if (m_xClip != 0) {
            m_xVoice->SetTrim(m_trim * m_xClip->GetTrim());
        }
    }
}

// 0x801F2340
float radSoundClipPlayer::GetTrim() {
    return m_trim;
}

// 0x801F2348
void radSoundClipPlayer::StartVoice() {
    m_xVoice.Get()->Play();
    m_xTimer->Start();
}

// 0x801F2398
void radSoundClipPlayer::StopVoice() {
    m_xTimer.Get()->Stop();
    m_xVoice->Stop();
    m_xVoice->SetPlaybackPosition(0);
}

// 0x801F2400
// NONMATCHING: stack slots only (inlined SetState wrapper ref at 0x40, original 0x48)
void radSoundClipPlayer::OnClipReady() {
    m_xVoice.Get()->SetBuffer(m_xClip->GetBuffer());
    m_xVoice.Get()->SetTrim(m_trim * m_xClip->GetTrim());
    if (m_state == radSoundClipPlayerState_QueuedPlay) {
        StartVoice();
        SetState(radSoundClipPlayerState_Playing);
    } else {
        SetState(radSoundClipPlayerState_Stopped);
    }
}

// 0x801F26C0
void radSoundClipPlayer::OnTimerDone(unsigned int elapsedTime, void* userData) {
    if (!m_xVoice->IsHardwarePlaying()) {
        Stop();
    }
}

// 0x801F2718
// NONMATCHING: inlined OnClipReady keeps &m_xClip / &m_xVoice in registers (2 extra regs)
void radSoundClipPlayer::ClipCallback(void* userData, int state) {
    if (state == radSoundClipState_Ready) {
        ((radSoundClipPlayer*)userData)->OnClipReady();
    }
}

// 0x801F27FC
void radSoundClipPlayer::SetPitch(float pitch) {
    m_xVoice->vf54();
}

// 0x801F282C
void radSoundClipPlayer::vf40() {
    m_xVoice->vf58();
}

// 0x801F285C
void radSoundClipPlayer::vf44() {
    m_xVoice->vf4C();
}

// 0x801F288C
void radSoundClipPlayer::vf48() {
    m_xVoice->vf50();
}

// 0x801F28BC
void radSoundClipPlayer::vf4C() {
    m_xVoice->vf5C();
}

// 0x801F28EC
void radSoundClipPlayer::vf50() {
    m_xVoice->vf60();
}

// 0x801F291C
void radSoundClipPlayer::vf54() {
    m_xVoice->vf64();
}

// 0x801F294C
void radSoundClipPlayer::vf58() {
    m_xVoice->vf68();
}

// 0x801F297C
void radSoundClipPlayer::SetPosition(const radSoundVector& position) {
    m_xVoice->vf74();
}

// 0x801F29AC
void radSoundClipPlayer::vf68() {
    m_xVoice->vf78();
}

// 0x801F29DC
void radSoundClipPlayer::SetVelocity(const radSoundVector& velocity) {
    m_xVoice->vf7C();
}

// 0x801F2A0C
void radSoundClipPlayer::vf70() {
    m_xVoice->vf80();
}

// 0x801F2A3C
void radSoundClipPlayer::SetOrientation(const radSoundVector& front, const radSoundVector& up) {
    m_xVoice->vf88();
}

// 0x801F2A6C
void radSoundClipPlayer::vf78() {
    m_xVoice->vf88();
}

// 0x801F2A9C
void radSoundClipPlayer::SetMinMaxDistance(float min, float max) {
    m_xVoice->vf8C();
}

// 0x801F2ACC
void radSoundClipPlayer::vf80() {
    m_xVoice->vf90();
}

// 0x801F2AFC
void radSoundClipPlayer::vf84(float value) {
    m_xVoice->vf94();
}

// 0x801F2B2C
void radSoundClipPlayer::vf88() {
    m_xVoice->vf98();
}

// 0x801F2B5C
void radSoundClipPlayer::vf8C(float a, float b) {
    m_xVoice->vf9C();
}

// 0x801F2B8C
void radSoundClipPlayer::vf90() {
    m_xVoice->vfA0();
}

// 0x801F2BBC
IRefCount* radSoundClipPlayer::vf94() {
    return 0;
}

// 0x801F2BC4
IRadSoundClipPlayer* fn_801F2BC4(radMemoryAllocator allocator) {
    return new (allocator) radSoundClipPlayer(allocator);
}

// @rename 0x801F2C08 @4@OnTimerDone__18radSoundClipPlayerFUiPv
// @rename 0x801F2C10 @8@__dt__18radSoundClipPlayerFv
