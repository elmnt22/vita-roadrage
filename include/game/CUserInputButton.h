#ifndef GAME_CUSERINPUTBUTTON_H
#define GAME_CUSERINPUTBUTTON_H

// TODO(header): IRefCount / ref<T> (radcore). Same definitions as the TODO block in
// game/CGameControllerSystem.h; guarded so both can be included until the real radcore
// headers exist (the CGameControllerSystem.h copy should get the same guard).
#ifndef TODO_HEADER_RADCORE_REF
#define TODO_HEADER_RADCORE_REF
struct IRefCount {
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

template <class T>
class ref {
public:
    ref() : m_p(0) {
        if (m_p) {
            m_p->AddRef();
        }
    }
    ~ref() {
        if (m_p) {
            T* p = m_p;
            m_p = 0;
            p->Release();
        }
    }
    T* m_p; // 0x0
};
#endif
// end TODO(header)

// One input button/axis of a CUserController (created in a loop in fn_8000755C).
// size 0x24
class CUserInputButton {
public:
    // Inlined in CUserController (fn_8000755C); not yet verified against a match.
    CUserInputButton(int index)
        : m_unk4(0), m_unk8(0.0f), m_unkC(0.0f), m_unk10(1.0f), m_unk14(0.0f), m_unk18(0.0f),
          m_index(index) {}
    virtual ~CUserInputButton();

    unsigned char m_unk4; // 0x04
    float m_unk8;         // 0x08
    float m_unkC;         // 0x0C
    float m_unk10;        // 0x10
    float m_unk14;        // 0x14
    float m_unk18;        // 0x18
    int m_index;          // 0x1C
    ref<IRefCount> m_unk20; // 0x20
};

#endif
