// UNIT-NOTE: the tSpotLight TU: .text 0x8015B94C-0x8015BCD8 (ctor, setters, the hardware update,
// the implicit dtor), .data 0x80250D98-0x80250E08.
#include "pure3d/tLight.h"

// TODO(header): pddi render context (only what is used; same block as tPointLight.cpp)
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
    virtual void vfC4();
    virtual void SetLightCone(int handle, float a, float b, float c);           // 0xC8
};
inline pddiRenderContext* p3dPddi() {
    pddiRenderContext* pddi = p3dContext()->GetRenderContext();
    return pddi;
}
// end TODO(header)

// TODO(header): tSpotLight's real layout (tLight.h only has m_pad1C[0x3C]); this view is used until
// tLight.h declares the fields.
struct tSpotLightFields {
    unsigned char m_base[0x1C]; // tLight
    unsigned int m_unk1C;    // 0x1C
    rmt::Vector m_direction; // 0x20
    rmt::Vector m_position;  // 0x2C
    float m_attenuation[3];  // 0x38 constant, linear, quadratic
    float m_range;           // 0x44
    float m_cone[3];         // 0x48 phi (PI/2), theta (PI/4), falloff
};
#define Fields(light) ((tSpotLightFields*)(light))
// end TODO(header)

// 0x8015B94C
tSpotLight::tSpotLight() {
    Fields(this)->m_direction.x = 0.0f;
    Fields(this)->m_direction.y = 0.0f;
    Fields(this)->m_direction.z = 1.0f;
    Fields(this)->m_position.x = 0.0f;
    Fields(this)->m_position.y = 0.0f;
    Fields(this)->m_position.z = 1.0f;
    Fields(this)->m_attenuation[0] = 1.0f;
    Fields(this)->m_attenuation[1] = 0.0f;
    Fields(this)->m_attenuation[2] = 0.0f;
    Fields(this)->m_range = 1000000.0f;
    Fields(this)->m_cone[0] = 1.5707964f;
    Fields(this)->m_cone[1] = 0.7853982f;
    Fields(this)->m_cone[2] = 1.0f;
    vf14();
}

// 0x8015B9EC
extern "C" void fn_8015B9EC(tSpotLight* light, float x, float y, float z) {
    Fields(light)->m_direction.x = x;
    Fields(light)->m_direction.y = y;
    Fields(light)->m_direction.z = z;
    light->vf14();
}

// 0x8015BA24
extern "C" void fn_8015BA24(tSpotLight* light, float x, float y, float z) {
    Fields(light)->m_position.x = x;
    Fields(light)->m_position.y = y;
    Fields(light)->m_position.z = z;
    light->vf14();
}

// 0x8015BA5C
extern "C" void fn_8015BA5C(tSpotLight* light, float v) {
    Fields(light)->m_range = v;
    light->vf14();
}

// 0x8015BA8C
extern "C" void fn_8015BA8C(tSpotLight* light, float a, float b, float c) {
    Fields(light)->m_attenuation[0] = a;
    Fields(light)->m_attenuation[1] = b;
    Fields(light)->m_attenuation[2] = c;
    light->vf14();
}

// 0x8015BAC4
extern "C" void fn_8015BAC4(tSpotLight* light, float a, float b, float c) {
    Fields(light)->m_cone[0] = a;
    Fields(light)->m_cone[1] = b;
    Fields(light)->m_cone[2] = c;
    light->vf14();
}

// 0x8015BAFC
void tSpotLight::vf14() {
    if (m_active) {
        p3dPddi()->EnableLight(m_handle, m_enabled);
        p3dPddi()->SetLightType(m_handle, 2);
        p3dPddi()->SetLightColour(m_handle, m_colour);
        p3dPddi()->SetLightDirection(m_handle, Fields(this)->m_direction);
        p3dPddi()->SetLightPosition(m_handle, Fields(this)->m_position);
        p3dPddi()->SetLightAttenuation(m_handle, Fields(this)->m_attenuation[0], Fields(this)->m_attenuation[1], Fields(this)->m_attenuation[2]);
        p3dPddi()->SetLightRange(m_handle, Fields(this)->m_range);
        p3dPddi()->SetLightCone(m_handle, Fields(this)->m_cone[0], Fields(this)->m_cone[1], Fields(this)->m_cone[2]);
    }
}

// @rename 0x8015BC74 __dt__10tSpotLightFv
