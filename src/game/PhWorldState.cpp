// UNIT-NOTE: one small TU: .text 0x80139624-0x80139708 (ctor, dtor), .data 0x8024CFF4-0x8024D010
// ("PhWorldState" + vtable), .sdata __RTTI__12PhWorldState. Physics library (GC/1.2.5n).
#include "game/PhWorldState.h"

// TODO(header): PhBasicObjState (game/PhParticle.cpp TU; vtable 0x8024C774, dtor 0x80132DCC)
class PhBasicObjState {
public:
    virtual ~PhBasicObjState();
};
// end TODO(header)

// 0x80139624
PhWorldState::PhWorldState() {
    m_time = 0.0f;
    m_count = 0;
    m_states = 0;
}

// 0x80139648
PhWorldState::~PhWorldState() {
    if (m_states) {
        for (int i = 0; i < m_count; i++) {
            delete m_states[i];
        }
        delete m_states;
    }
}
