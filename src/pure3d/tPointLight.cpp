// UNIT-NOTE: the tPointLight TU: .text 0x80155ADC-0x80155D3C (ctor, SetPosition, SetAttenuation,
// the hardware update, dtor).
#include "pure3d/tLight.h"

// TODO(header): pddi render context (only what is used)
class pddiRenderContext {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void EnableLight(int handle, bool enable);                          // 0x90
    virtual void vf94();
    virtual void SetLightType(int handle, int type);                            // 0x98
    virtual void vf9C();
    virtual void SetLightColour(int handle, tColour colour);                    // 0xA0
    virtual void vfA4();
    virtual void SetLightPosition(int handle, const rmt::Vector& position);     // 0xA8
    virtual void vfAC();
    virtual void SetLightDirection(int handle, const rmt::Vector& direction);   // 0xB0
    virtual void vfB4();
    virtual void SetLightRange(int handle, float range);                        // 0xB8
    virtual void vfBC();
    virtual void SetLightAttenuation(int handle, float c, float l, float q);    // 0xC0
};
inline pddiRenderContext* p3dPddi() {
    pddiRenderContext* pddi = p3dContext()->GetRenderContext();
    return pddi;
}
// end TODO(header)

// 0x80155ADC
tPointLight::tPointLight() {
    m_position.x = 0.0f;
    m_position.y = 0.0f;
    m_position.z = 1.0f;
    m_range = 1000000.0f;
    m_attenuation[0] = 1.0f;
    m_attenuation[1] = 0.0f;
    m_attenuation[2] = 0.0f;
}

// 0x80155B40
void tPointLight::SetPosition(float x, float y, float z) {
    m_position.x = x;
    m_position.y = y;
    m_position.z = z;
    vf14();
}

// 0x80155B78
void tPointLight::SetAttenuation(float c, float l, float q) {
    m_attenuation[0] = c;
    m_attenuation[1] = l;
    m_attenuation[2] = q;
    vf14();
}

// 0x80155BB0
void tPointLight::vf14() {
    if (m_active) {
        p3dPddi()->EnableLight(m_handle, m_enabled);
        p3dPddi()->SetLightType(m_handle, 1);
        p3dPddi()->SetLightColour(m_handle, m_colour);
        p3dPddi()->SetLightPosition(m_handle, m_position);
        p3dPddi()->SetLightAttenuation(m_handle, m_attenuation[0], m_attenuation[1], m_attenuation[2]);
        p3dPddi()->SetLightRange(m_handle, m_range);
    }
}

// 0x80155CD8
tPointLight::~tPointLight() {}
