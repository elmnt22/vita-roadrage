// UNIT-NOTE: provisional unit = the head of the portable pddi state TU: .text 0x8019E218-0x8019E300
// holds only pddiRenderState::Apply; the TU continues with pddiViewState at 0x8019E300 (next
// round), so the unit end is provisional. Its vtable __vt__15pddiRenderState is .data 0x8025B4D0
// (laid out with the rest of the TU's data, outside this unit's current split). No .bss/.ctors.
#include "pddi/pddiRenderContext.h"

// TODO(header): pddi/pddiState.h (with pddiViewState, next TU)
// The render-context state a pddi state block pushes in one go. vtable 0x8025B4D0. size 0x20
class pddiRenderState {
public:
    virtual void Apply(pddiRenderContext* context);

    int m_cullMode;      // 0x4
    bool m_zBuffer;      // 0x8
    int m_zCompare;      // 0xC
    bool m_zWrite;       // 0x10
    int m_unk14;         // 0x14 (render-context slot 0x140)
    float m_alphaRef;    // 0x18
    bool m_colourWrite[4]; // 0x1C r, g, b, a
};
// end TODO(header)

// 0x8019E218
void pddiRenderState::Apply(pddiRenderContext* context) {
    context->SetCullMode(m_cullMode);
    context->SetColourWrite(m_colourWrite[0], m_colourWrite[1], m_colourWrite[2], m_colourWrite[3]);
    context->EnableZBuffer(m_zBuffer);
    context->SetZCompare(m_zCompare);
    context->SetZWrite(m_zWrite);
    context->vf140(m_unk14);
    context->SetAlphaRef(m_alphaRef);
}
