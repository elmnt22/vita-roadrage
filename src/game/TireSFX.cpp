// The TireSFX TU: .text 0x8005ECE0-0x80061D60, .rodata from 0x801FCDE0, .sdata2 0x802AA250-0x802AA288.
// UNIT-NOTE: pure3d/tSafeEntityCaster_tParticleSystem_.cpp (0x80061CF8-0x80061D60) is the tail of
// this TU: the weak tSafeEntityCaster<tParticleSystem>::Cast and tSafeEntityCaster<tShader>::Cast
// (their vtables 0x8020D9DC / 0x8020DA44 are in this TU's .data). The __sinit (header statics) is
// at 0x80061CBC.
#include "game/TireSFX.h"
#include "game/CGameSettings.h"

// This TU never fuses multiply-adds (the project default is -fp_contract on).
#pragma fp_contract off

extern "C" int sprintf(char* buf, const char* fmt, ...);

// TODO(header): MSL math.h sqrtf body
extern "C" {
inline float sqrtf(float x) {
    static const double _half = .5;
    static const double _three = 3.0;
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
}
// end TODO(header)

// TODO(header): Pure3D stand-ins (tRefCounted, tEntity, tShader, particle systems, inventory,
// context, matrix stack, pddi render context / prim stream)
extern "C" void fn_8015A4C0(tRefCounted* obj); // tRefCounted::Release

class tRefCounted {
public:
    virtual ~tRefCounted();
    void AddRef() { m_refCount++; }
    void Release() { fn_8015A4C0(this); }

    int m_refCount; // 0x4
};

class tEntity : public tRefCounted {
public:
    unsigned long long m_uid; // 0x8
};

class pddiShader;

class tShader : public tEntity {
public:
    pddiShader* m_shader; // 0x10
};

class tDrawable : public tEntity {
public:
    virtual void Display(); // 0xC
};

class tEffect : public tDrawable {};

class tParticleSystemInstance : public tEffect {
public:
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void Advance(float deltaTime); // 0x28
};

class tParticleSystem : public tEntity {
public:
    virtual tRefCounted* Clone(int unk); // 0xC
};

extern "C" tParticleSystemInstance* fn_8017E6AC(tRefCounted* clone); // returns clone->m18
extern "C" void fn_80185558(tParticleSystemInstance* system, int unk, float value);
extern "C" void fn_801856F8(tParticleSystemInstance* system);

extern "C" unsigned long long fn_80146F38(const char* name); // tName::MakeUID

class tSafeEntityCasterBase {
public:
    tSafeEntityCasterBase();
    virtual tEntity* Cast(tEntity* entity) = 0;
};

template <class T>
class tSafeEntityCaster : public tSafeEntityCasterBase {
public:
    virtual tEntity* Cast(tEntity* entity) { return dynamic_cast<T*>(entity); }
};

class tInventory {
public:
    virtual void vf08();
    virtual tEntity* Find(tSafeEntityCasterBase* caster, unsigned long long uid); // 0xC

    template <class T>
    T* Find(const char* name) {
        return FindUID<T>(fn_80146F38(name));
    }
    template <class T>
    T* FindUID(unsigned long long uid) {
        tSafeEntityCaster<T> caster;
        return (T*)Find(&caster, uid);
    }
};

class pddiPrimStream;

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
    virtual pddiPrimStream* BeginPrims(pddiShader* shader, int type, int format, int count); // 0x74
    virtual void EndPrims(pddiPrimStream* stream);                                         // 0x78
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0(int enable); // 0xF0
};

class tMatrixStack {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void LoadIdentity();                   // 0x10
    virtual void Push();                           // 0x14
    virtual void Pop();                            // 0x18
    virtual void Multiply(const rmt::Matrix& m);   // 0x1C
    virtual void vf20();
    virtual void RotateY(float angle);             // 0x24
};

struct tContextData {
    tInventory* m_inventory;            // 0x0
    unsigned char m_pad4[0xE8];
    pddiRenderContext* m_renderContext; // 0xEC
};

struct tContext {
    tContextData* m_data; // 0x0
};

extern "C" tContext* fn_801402F0();                             // p3d context accessor
extern "C" tMatrixStack* fn_80143198(tContextData* ctx, int i); // matrix stack accessor

inline tContextData* p3dData() {
    tContextData* data = fn_801402F0()->m_data;
    return data;
}
inline tInventory* p3dInventory() { return p3dData()->m_inventory; }

template <class T>
inline T* p3dFind(const char* name) {
    T* result = p3dInventory()->Find<T>(name);
    return result;
}
inline pddiRenderContext* p3dPddi() {
    pddiRenderContext* pddi = p3dData()->m_renderContext;
    return pddi;
}
inline tMatrixStack* p3dStack() { return fn_80143198(p3dData(), 0); }

// One vertex of the prim stream. size 0x3C
struct pddiPrimVertex {
    rmt::Vector m_coord;      // 0x0
    rmt::Vector m_normal;     // 0xC
    pddiVector2 m_uv;         // 0x18
    unsigned char m_pad20[0x18];
    unsigned int m_colour;    // 0x38 (RGBA)
};

class pddiPrimStream;
extern "C" void fn_800527D0(pddiPrimStream* stream); // next vertex

class pddiPrimStream {
public:
    void Vertex(const rmt::Vector& coord, tColour colour, const pddiVector2& uv) {
        m_verts[m_count].m_coord = coord;
        unsigned int c = (colour.Red() << 24) | (colour.Green() << 16) | (colour.Blue() << 8) | colour.Alpha();
        m_verts[m_count].m_colour = c;
        m_verts[m_count].m_uv = uv;
        fn_800527D0(this);
    }

    unsigned char m_pad0[0x14];
    int m_count;                // 0x14
    pddiPrimVertex m_verts[1];  // 0x18
};
// end TODO(header)

// TODO(header): players / AI players (lbl_8026AA48, lbl_8026AE20) and the vehicle part drawn
// after the skid marks
struct VehiclePart; // vehicle +0x120
extern "C" bool fn_800AC1DC(VehiclePart* part);
extern "C" void fn_800AC2DC(VehiclePart* part);
extern "C" void fn_800AC41C(VehiclePart* part);
struct Vehicle {
    unsigned char m_pad0[0x120];
    VehiclePart* m_part; // 0x120
};
struct AiDriver {
    unsigned char m_pad0[0x60];
    bool m_active; // 0x60
};
struct Player {
    unsigned char m_pad0[0xC];
    Vehicle* m_vehicle; // 0xC
    unsigned char m_pad10[0x20];
};
struct AiPlayer {
    unsigned char m_pad0[0xC];
    Vehicle* m_vehicle; // 0xC
    unsigned char m_pad10[0x24];
    AiDriver* m_driver; // 0x34
    bool IsActive() { return m_driver ? m_driver->m_active : false; }
};
extern "C" Player lbl_8026AA48[2];
extern "C" AiPlayer lbl_8026AE20[2];
// end TODO(header)

// Header-level statics seen in many game TUs (each TU has its own copy).
// TODO(header): unknown 8-byte type whose constructor sets its first word to -1
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id;     // 0x0
    int m_unk4;   // 0x4
};
// end TODO(header)
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2(0.0f, 0.0f, 0.0f);

// TODO(header): header-level constants (Scrooby headers; also at the start of the GUI TUs'
// .rodata). Unused here, but this TU's names are addressed relative to them.
static const char s_languageCodes[] = "EFGUDNISRJ";
static const unsigned int s_unkFlags[8] = {
    0x1, 0x4, 0x20, 0x40, 0x800, 0x1000, 0x2000, 0x4000,
};
static const char s_unkBuffer[256] = {0};
// end TODO(header)

static const char s_waterSpray[] = "watersprayShape";
static const char s_carSmoke[] = "simpsonscar_smokeShape";
static const char s_dirtSpray[] = "Dirtspray_smoke1Shape";
static const char s_grassSpray[] = "Grass_smoke1Shape";
static const char s_skidShaders[3][16] = {"jeff_dirt_skid", "jeff_grass_skid", "jeff_pave_skid"};

inline CGameSettings* GetGameSettings() {
    CGameSettings* settings = &lbl_80269DA4;
    return settings;
}

// ---------------------------------------------------------------------------------------------
// SkidMark
// ---------------------------------------------------------------------------------------------

// 0x8005ECE0
SkidMark::SkidMark() {
    m_maxPoints = 25;
    m_time = 0;
    if (GetGameSettings()->m_unk4 == 4) {
        m_numTracks = 8;
        m_numShaders = 6;
    } else {
        m_numTracks = 16;
        m_numShaders = 12;
    }
    int i;
    m_shaders = new tShader*[m_numShaders];
    for (i = 0; i < m_numShaders; i++) {
        m_shaders[i] = 0;
    }
    m_tracks = new Track[m_numTracks];
    for (i = 0; i < m_numTracks; i++) {
        m_tracks[i].m_head = 0;
        m_tracks[i].m_tail = 0;
        m_tracks[i].m_segment = 0;
        m_tracks[i].m_active = false;
    }
    m_uv[0].u = 0.0f;
    m_uv[0].v = 0.0f;
    m_uv[1].u = 0.0f;
    m_uv[1].v = 1.0f;
    m_uv[2].u = 1.0f;
    m_uv[2].v = 0.0f;
    m_uv[3].u = 1.0f;
    m_uv[3].v = 1.0f;
    m_unk8 = false;
    m_unk9 = false;
    m_unkA = false;
    m_unkB = false;
}

// @rename 0x8005EE88 __ct__Q28SkidMark5TrackFv
// @rename 0x8005EECC __ct__Q28SkidMark5PointFv

// 0x8005EED0
SkidMark::~SkidMark() {
    for (int i = 0; i < m_numShaders; i++) {
        if (m_shaders[i]) {
            m_shaders[i]->Release();
            m_shaders[i] = 0;
        }
    }
    delete[] m_shaders;
    delete[] m_tracks;
}

// 0x8005EF88
// NONMATCHING: frame 0x278 vs 0x298 and the rodata string base is hoisted differently (extra inline temporaries in the original); code otherwise equivalent
void SkidMark::Load() {
    char name[256];
    for (int i = 0; i < lbl_80269DA4.fn_8001825C(); i++) {
        sprintf(name, "%s", s_skidShaders[1]);
        m_shaders[i * 3 + 1] = p3dFind<tShader>(name);
        m_shaders[i * 3 + 1]->AddRef();
        sprintf(name, "%s", s_skidShaders[0]);
        m_shaders[i * 3 + 2] = p3dFind<tShader>(name);
        m_shaders[i * 3 + 2]->AddRef();
        sprintf(name, "%s", s_skidShaders[2]);
        m_shaders[i * 3] = p3dFind<tShader>(name);
        m_shaders[i * 3]->AddRef();
    }
    for (int i = 0; i < 2; i++) {
        if (lbl_8026AE20[i].m_vehicle) {
            sprintf(name, "%s", s_skidShaders[1]);
            m_shaders[(i + 2) * 3 + 1] = p3dFind<tShader>(name);
            m_shaders[(i + 2) * 3 + 1]->AddRef();
            sprintf(name, "%s", s_skidShaders[0]);
            m_shaders[(i + 2) * 3 + 2] = p3dFind<tShader>(name);
            m_shaders[(i + 2) * 3 + 2]->AddRef();
            sprintf(name, "%s", s_skidShaders[2]);
            m_shaders[(i + 2) * 3] = p3dFind<tShader>(name);
            m_shaders[(i + 2) * 3]->AddRef();
        }
    }
}

// 0x8005F304
void SkidMark::Unload() {}

// 0x8005F308
// NONMATCHING: register allocation only (j/end swap in the inner loop)
void SkidMark::Update(int elapsed) {
    m_time += elapsed;
    int fade = m_time / 30;
    m_time %= 30;
    for (int i = 0; i < m_numTracks; i++) {
        if (m_tracks[i].m_tail != m_tracks[i].m_head) {
            int end = Prev(m_tracks[i].m_head);
            for (int j = m_tracks[i].m_tail; j != end; j = Next(j)) {
                int alpha = m_tracks[i].m_points[j].m_colour.Alpha();
                if (alpha != 0) {
                    if (alpha > 0) {
                        m_tracks[i].m_points[j].m_colour.SetAlpha(alpha - fade);
                    } else {
                        m_tracks[i].m_points[j].m_colour.SetAlpha(0);
                    }
                }
            }
        }
    }
}

inline void SetVector(rmt::Vector& dst, const rmt::Vector& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

inline void SetColour(tColour& colour, unsigned int c) { colour.c = c; }

// 0x8005F424
// NONMATCHING: frame 0x38 vs 0x30 (the colour store needs the &m_colour inline, which adds a slot); code identical
void SkidMark::AddPoint(int track, int index, const rmt::Vector& last, const rmt::Vector& pos,
                        float width, float speed, int surface) {
    if (last.z != pos.z) {
        float slope = -1.0f * ((last.x - pos.x) / (last.z - pos.z));
        float d = sqrtf((width * width) / (1.0f + slope * slope));
        m_tracks[track].m_points[index].m_left.x = pos.x + d;
        m_tracks[track].m_points[index].m_right.x = pos.x - d;
        m_tracks[track].m_points[index].m_left.z =
            pos.z + slope * (m_tracks[track].m_points[index].m_left.x - pos.x);
        m_tracks[track].m_points[index].m_right.z =
            pos.z + slope * (m_tracks[track].m_points[index].m_right.x - pos.x);
    } else {
        m_tracks[track].m_points[index].m_left.x = pos.x;
        m_tracks[track].m_points[index].m_right.x = pos.x;
        m_tracks[track].m_points[index].m_left.z = pos.z + width;
        m_tracks[track].m_points[index].m_right.z = pos.z - width;
    }
    m_tracks[track].m_points[index].m_left.y = 0.1f + pos.y;
    m_tracks[track].m_points[index].m_right.y = 0.1f + pos.y;
    m_tracks[track].m_points[index].m_colour.Set(0xFFC8C8C8);
    m_tracks[track].m_points[index].m_segment = m_tracks[track].m_segment;
    m_tracks[track].m_points[index].m_surface = surface;
    m_tracks[track].m_lastSegment = m_tracks[track].m_segment;
}

// 0x8005F654
void SkidMark::Stop(int track) {
    m_tracks[track].m_active = false;
}

// 0x8005F66C
// NONMATCHING: the track==10/11 early-out branches differently (bne body; b ret) and one sdata2 reloc; rest identical
void SkidMark::Add(const rmt::Vector& pos, unsigned int track, int surface, float width, float speed) {
    if (track == 10) {
        return;
    }
    if (track == 11) {
        return;
    }
    if (speed > 0.0f && surface != 3 && surface != 4) {
        if (!m_tracks[track].m_active) {
            m_tracks[track].m_active = true;
            m_tracks[track].m_segment++;
        }
    } else {
        m_tracks[track].m_active = false;
        return;
    }
    if (pos.z == m_tracks[track].m_lastPos.z && pos.x == m_tracks[track].m_lastPos.x) {
        return;
    }
    if (m_tracks[track].m_head != m_tracks[track].m_tail) {
        float dz = m_tracks[track].m_lastPos.z - pos.z;
        float dx = m_tracks[track].m_lastPos.x - pos.x;
        if (sqrtf(dx * dx + dz * dz) < 0.35f) {
            return;
        }
        AddPoint(track, m_tracks[track].m_head, m_tracks[track].m_lastPos, pos, width, speed, surface);
        SetVector(m_tracks[track].m_lastPos, pos);
        m_tracks[track].m_head = (m_tracks[track].m_head + 1 + m_maxPoints) % m_maxPoints;
        if (m_tracks[track].m_head == m_tracks[track].m_tail) {
            m_tracks[track].m_tail = (m_tracks[track].m_tail + 1 + m_maxPoints) % m_maxPoints;
        }
    }
    if (m_tracks[track].m_head == m_tracks[track].m_tail) {
        SetVector(m_tracks[track].m_lastPos, pos);
        AddPoint(track, 0, m_tracks[track].m_lastPos, pos, width, speed, surface);
        m_tracks[track].m_head = (m_tracks[track].m_head + 1 + m_maxPoints) % m_maxPoints;
        if (m_tracks[track].m_head == m_tracks[track].m_tail) {
            m_tracks[track].m_tail = (m_tracks[track].m_tail + 1 + m_maxPoints) % m_maxPoints;
        }
    }
}

// 0x8005F98C
// NONMATCHING: frame 0x210 vs 0x208 (inline temporaries) and register choice for the point/next offsets
void SkidMark::Display() {
    int surface = 0;
    p3dPddi()->vfF0(0);
    pddiShader* shader = m_shaders[0]->m_shader;
    pddiPrimStream* stream = p3dPddi()->BeginPrims(shader, 0, 0x21, 0);
    for (int i = 0; i < m_numTracks; i++) {
        if (m_tracks[i].m_tail != m_tracks[i].m_head) {
            int end = Prev(m_tracks[i].m_head);
            for (int j = m_tracks[i].m_tail; j != end; j = Next(j)) {
                int next = Next(j);
                if (surface != m_tracks[i].m_points[j].m_surface) {
                    surface = m_tracks[i].m_points[j].m_surface;
                    p3dPddi()->EndPrims(stream);
                    shader = m_shaders[m_tracks[i].m_points[j].m_surface]->m_shader;
                    stream = p3dPddi()->BeginPrims(shader, 0, 0x21, 0);
                }
                if (m_tracks[i].m_points[j].m_segment == m_tracks[i].m_points[next].m_segment &&
                    m_tracks[i].m_points[j].m_colour.Alpha() > 0 && m_tracks[i].m_points[next].m_colour.Alpha() > 0) {
                    stream->Vertex(m_tracks[i].m_points[j].m_right, m_tracks[i].m_points[j].m_colour, m_uv[3]);
                    stream->Vertex(m_tracks[i].m_points[j].m_left, m_tracks[i].m_points[j].m_colour, m_uv[0]);
                    stream->Vertex(m_tracks[i].m_points[next].m_left, m_tracks[i].m_points[next].m_colour, m_uv[1]);
                    stream->Vertex(m_tracks[i].m_points[j].m_right, m_tracks[i].m_points[j].m_colour, m_uv[2]);
                    stream->Vertex(m_tracks[i].m_points[next].m_left, m_tracks[i].m_points[next].m_colour, m_uv[0]);
                    stream->Vertex(m_tracks[i].m_points[next].m_right, m_tracks[i].m_points[next].m_colour, m_uv[3]);
                    stream->Vertex(m_tracks[i].m_points[j].m_right, m_tracks[i].m_points[j].m_colour, m_uv[1]);
                    stream->Vertex(m_tracks[i].m_points[next].m_right, m_tracks[i].m_points[next].m_colour, m_uv[0]);
                    stream->Vertex(m_tracks[i].m_points[j].m_left, m_tracks[i].m_points[j].m_colour, m_uv[2]);
                    stream->Vertex(m_tracks[i].m_points[next].m_right, m_tracks[i].m_points[next].m_colour, m_uv[1]);
                    stream->Vertex(m_tracks[i].m_points[next].m_left, m_tracks[i].m_points[next].m_colour, m_uv[2]);
                    stream->Vertex(m_tracks[i].m_points[j].m_left, m_tracks[i].m_points[j].m_colour, m_uv[3]);
                }
            }
        }
    }
    p3dPddi()->EndPrims(stream);
    p3dPddi()->vfF0(1);
    for (int i = 0; i < lbl_80269DA4.fn_8001825C(); i++) {
        if (lbl_8026AA48[i].m_vehicle) {
            VehiclePart* part = lbl_8026AA48[i].m_vehicle->m_part;
            if (part && fn_800AC1DC(part)) {
                fn_800AC2DC(part);
                fn_800AC41C(part);
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        if (lbl_8026AE20[i].IsActive() && lbl_8026AE20[i].m_vehicle) {
            VehiclePart* part = lbl_8026AE20[i].m_vehicle->m_part;
            if (part && fn_800AC1DC(part)) {
                fn_800AC2DC(part);
                fn_800AC41C(part);
            }
        }
    }
}

// ---------------------------------------------------------------------------------------------
// TireSFX
// ---------------------------------------------------------------------------------------------

// 0x800602EC
TireSFX::TireSFX() {
    m_numSmoke = 8;
    m_numWater = 16;
    m_numDirt = 8;
    m_numGrass = 8;
    m_smoke = new Effect[m_numSmoke];
    m_water = new Effect[m_numWater];
    m_grass = new Effect[m_numGrass];
    m_dirt = new Effect[m_numDirt];
}

// @rename 0x80060420 __ct__Q27TireSFX6EffectFv

// 0x80060424
TireSFX::~TireSFX() {
    Unload();
    delete[] m_smoke;
    delete[] m_water;
    delete[] m_dirt;
    delete[] m_grass;
}

// 0x800604C8
void TireSFX::Load() {
    tParticleSystem* system = p3dFind<tParticleSystem>(s_carSmoke);
    m_smoke[0].m_system = 0;
    m_smoke[0].m_instance = p3dFind<tParticleSystemInstance>(s_carSmoke);
    m_smoke[0].m_instance->AddRef();
    fn_80185558(m_smoke[0].m_instance, 5, 0.0f);
    m_smoke[0].m_transform.Identity();
    for (int i = 1; i < m_numSmoke; i++) {
        m_smoke[i].m_system = 0;
        m_smoke[i].m_instance = 0;
    }

    system = p3dFind<tParticleSystem>(s_waterSpray);
    m_water[0].m_system = 0;
    m_water[0].m_instance = p3dFind<tParticleSystemInstance>(s_waterSpray);
    m_water[0].m_instance->AddRef();
    fn_80185558(m_water[0].m_instance, 5, 0.0f);
    m_water[0].m_transform.Identity();
    for (int i = 1; i < m_numWater; i++) {
        m_water[i].m_system = 0;
        m_water[i].m_instance = 0;
    }

    system = p3dFind<tParticleSystem>(s_grassSpray);
    m_grass[0].m_system = 0;
    m_grass[0].m_instance = p3dFind<tParticleSystemInstance>(s_grassSpray);
    m_grass[0].m_instance->AddRef();
    fn_80185558(m_grass[0].m_instance, 5, 0.0f);
    m_grass[0].m_transform.Identity();
    for (int i = 1; i < m_numGrass; i++) {
        m_grass[i].m_system = 0;
        m_grass[i].m_instance = 0;
    }

    system = p3dFind<tParticleSystem>(s_dirtSpray);
    m_dirt[0].m_system = 0;
    m_dirt[0].m_instance = p3dFind<tParticleSystemInstance>(s_dirtSpray);
    m_dirt[0].m_instance->AddRef();
    fn_80185558(m_dirt[0].m_instance, 5, 0.0f);
    m_dirt[0].m_transform.Identity();
    for (int i = 1; i < m_numDirt; i++) {
        m_dirt[i].m_system = 0;
        m_dirt[i].m_instance = 0;
    }
}

// 0x80060968
void TireSFX::Unload() {
    int i;
    for (i = 0; i < m_numSmoke; i++) {
        if (m_smoke[i].m_system) {
            fn_8015A4C0(m_smoke[i].m_system);
            m_smoke[i].m_system = 0;
        }
        if (m_smoke[i].m_instance) {
            fn_8015A4C0(m_smoke[i].m_instance);
            m_smoke[i].m_instance = 0;
        }
    }
    for (i = 0; i < m_numWater; i++) {
        if (m_water[i].m_system) {
            fn_8015A4C0(m_water[i].m_system);
            m_water[i].m_system = 0;
        }
        if (m_water[i].m_instance) {
            fn_8015A4C0(m_water[i].m_instance);
            m_water[i].m_instance = 0;
        }
    }
    for (i = 0; i < m_numGrass; i++) {
        if (m_grass[i].m_system) {
            fn_8015A4C0(m_grass[i].m_system);
            m_grass[i].m_system = 0;
        }
        if (m_grass[i].m_instance) {
            fn_8015A4C0(m_grass[i].m_instance);
            m_grass[i].m_instance = 0;
        }
    }
    for (i = 0; i < m_numDirt; i++) {
        if (m_dirt[i].m_system) {
            fn_8015A4C0(m_dirt[i].m_system);
            m_dirt[i].m_system = 0;
        }
        if (m_dirt[i].m_instance) {
            fn_8015A4C0(m_dirt[i].m_instance);
            m_dirt[i].m_instance = 0;
        }
    }
}

// 0x80060B30
void TireSFX::Update(unsigned int elapsed) {
    int i;
    for (i = 0; i < m_numSmoke; i++) {
        if (m_smoke[i].m_instance) {
            m_smoke[i].m_instance->Advance(elapsed);
        }
    }
    for (i = 0; i < m_numWater; i++) {
        if (m_water[i].m_instance) {
            m_water[i].m_instance->Advance(elapsed);
        }
    }
    for (i = 0; i < m_numGrass; i++) {
        if (m_grass[i].m_instance) {
            m_grass[i].m_instance->Advance(elapsed);
        }
    }
    for (i = 0; i < m_numDirt; i++) {
        if (m_dirt[i].m_instance) {
            m_dirt[i].m_instance->Advance(elapsed);
        }
    }
}

// 0x80060CD4
void TireSFX::UpdateSmoke(const rmt::Matrix& transform, unsigned int index, float amount) {
    if (amount > 0.0f) {
        if (index != 0 && m_smoke[index].m_instance == 0) {
            tParticleSystem* system = p3dFind<tParticleSystem>(s_carSmoke);
            m_smoke[index].m_system = system->Clone(0);
            m_smoke[index].m_system->AddRef();
            m_smoke[index].m_instance = fn_8017E6AC(m_smoke[index].m_system);
            m_smoke[index].m_instance->AddRef();
            m_smoke[index].m_transform.Identity();
        }
        fn_80185558(m_smoke[index].m_instance, 5, 1.0f);
        m_smoke[index].m_transform = transform;
    } else if (m_smoke[index].m_instance) {
        if (index != 0) {
            m_smoke[index].m_system->Release();
            m_smoke[index].m_system = 0;
            m_smoke[index].m_instance->Release();
            m_smoke[index].m_instance = 0;
        } else {
            fn_80185558(m_smoke[index].m_instance, 5, 0.0f);
            fn_801856F8(m_smoke[index].m_instance);
        }
    }
}

// 0x80060F18
void TireSFX::UpdateWater(const rmt::Matrix& transform, unsigned int index, float amount) {
    if (amount > 0.0f &&
        !(m_lastPos[index].x - 0.5f < transform.m[3][0] && transform.m[3][0] < m_lastPos[index].x + 0.5f &&
          m_lastPos[index].y - 0.5f < transform.m[3][1] && transform.m[3][1] < m_lastPos[index].y + 0.5f &&
          m_lastPos[index].z - 0.5f < transform.m[3][2] && transform.m[3][2] < m_lastPos[index].z + 0.5f)) {
        if (index != 0 && m_water[index].m_instance == 0) {
            tParticleSystem* system = p3dFind<tParticleSystem>(s_waterSpray);
            m_water[index].m_system = system->Clone(0);
            m_water[index].m_system->AddRef();
            m_water[index].m_instance = fn_8017E6AC(m_water[index].m_system);
            m_water[index].m_instance->AddRef();
            m_water[index].m_transform.Identity();
        }
        fn_80185558(m_water[index].m_instance, 5, 1.0f);
        m_water[index].m_transform = transform;
    } else if (m_water[index].m_instance) {
        if (index != 0) {
            m_water[index].m_system->Release();
            m_water[index].m_system = 0;
            m_water[index].m_instance->Release();
            m_water[index].m_instance = 0;
        } else {
            fn_80185558(m_water[index].m_instance, 5, 0.0f);
            fn_801856F8(m_water[index].m_instance);
        }
    }
    m_lastPos[index].x = transform.m[3][0];
    m_lastPos[index].y = transform.m[3][1];
    m_lastPos[index].z = transform.m[3][2];
}

// 0x800611E8
void TireSFX::UpdateGrass(const rmt::Matrix& transform, unsigned int index, float amount) {
    if (amount > 0.0f) {
        if (index != 0 && m_grass[index].m_instance == 0) {
            tParticleSystem* system = p3dFind<tParticleSystem>(s_grassSpray);
            m_grass[index].m_system = system->Clone(0);
            m_grass[index].m_system->AddRef();
            m_grass[index].m_instance = fn_8017E6AC(m_grass[index].m_system);
            m_grass[index].m_instance->AddRef();
            m_grass[index].m_transform.Identity();
        }
        fn_80185558(m_grass[index].m_instance, 5, 1.0f);
        m_grass[index].m_transform = transform;
    } else if (m_grass[index].m_instance) {
        if (index != 0) {
            m_grass[index].m_system->Release();
            m_grass[index].m_system = 0;
            m_grass[index].m_instance->Release();
            m_grass[index].m_instance = 0;
        } else {
            fn_80185558(m_grass[index].m_instance, 5, 0.0f);
            fn_801856F8(m_grass[index].m_instance);
        }
    }
}

// 0x8006142C
void TireSFX::UpdateDirt(const rmt::Matrix& transform, unsigned int index, float amount) {
    if (amount > 0.0f) {
        if (index != 0 && m_dirt[index].m_instance == 0) {
            tParticleSystem* system = p3dFind<tParticleSystem>(s_dirtSpray);
            m_dirt[index].m_system = system->Clone(0);
            m_dirt[index].m_system->AddRef();
            m_dirt[index].m_instance = fn_8017E6AC(m_dirt[index].m_system);
            m_dirt[index].m_instance->AddRef();
            m_dirt[index].m_transform.Identity();
        }
        fn_80185558(m_dirt[index].m_instance, 5, 1.0f);
        m_dirt[index].m_transform = transform;
    } else if (m_dirt[index].m_instance) {
        if (index != 0) {
            m_dirt[index].m_system->Release();
            m_dirt[index].m_system = 0;
            m_dirt[index].m_instance->Release();
            m_dirt[index].m_instance = 0;
        } else {
            fn_80185558(m_dirt[index].m_instance, 5, 0.0f);
            fn_801856F8(m_dirt[index].m_instance);
        }
    }
}

// 0x80061670
void TireSFX::Update(const rmt::Matrix& transform, unsigned int wheel, int surface, float amount) {
    int index = wheel % 4 + (wheel / 4) * 2;
    switch (surface) {
    case 0:
        if ((int)wheel < m_numWater) {
            UpdateWater(transform, wheel, 0.0f);
        }
        if (index < m_numGrass) {
            UpdateGrass(transform, index, 0.0f);
        }
        if (index < m_numDirt) {
            UpdateDirt(transform, index, 0.0f);
        }
        if (index < m_numSmoke) {
            UpdateSmoke(transform, index, amount);
        }
        break;
    case 1:
        if ((int)wheel < m_numWater) {
            UpdateWater(transform, wheel, 0.0f);
        }
        if (index < m_numSmoke) {
            UpdateSmoke(transform, index, 0.0f);
        }
        if (index < m_numDirt) {
            UpdateDirt(transform, index, 0.0f);
        }
        if (index < m_numGrass) {
            UpdateGrass(transform, index, amount);
        }
        break;
    case 2:
        if ((int)wheel < m_numWater) {
            UpdateWater(transform, wheel, 0.0f);
        }
        if (index < m_numSmoke) {
            UpdateSmoke(transform, index, 0.0f);
        }
        if (index < m_numGrass) {
            UpdateGrass(transform, index, 0.0f);
        }
        if (index < m_numDirt) {
            UpdateDirt(transform, index, amount);
        }
        break;
    case 3:
        if (index < m_numSmoke) {
            UpdateSmoke(transform, index, 0.0f);
        }
        if (index < m_numGrass) {
            UpdateGrass(transform, index, 0.0f);
        }
        if (index < m_numDirt) {
            UpdateDirt(transform, index, 0.0f);
        }
        if ((int)wheel < m_numWater) {
            UpdateWater(transform, wheel, 1.0f);
        }
        break;
    case 4:
        break;
    }
}

// 0x80061908
// NONMATCHING: register swap (offset/address) in the grass and dirt loops
void TireSFX::Display() {
    int i;
    for (i = 0; i < m_numSmoke; i++) {
        if (m_smoke[i].m_instance) {
            p3dStack()->Push();
            p3dStack()->Multiply(m_smoke[i].m_transform);
            m_smoke[i].m_instance->Display();
            p3dStack()->Pop();
        }
    }
    for (i = 0; i < m_numWater; i++) {
        if (m_water[i].m_instance) {
            p3dStack()->Push();
            p3dStack()->Multiply(m_water[i].m_transform);
            if (i % 4 == 2 || i % 4 == 1) {
                p3dStack()->Push();
                p3dStack()->RotateY(3.1415927f);
                m_water[i].m_instance->Display();
                p3dStack()->Pop();
            } else {
                m_water[i].m_instance->Display();
            }
            p3dStack()->Pop();
        }
    }
    for (i = 0; i < m_numGrass; i++) {
        if (m_grass[i].m_instance) {
            p3dStack()->Push();
            p3dStack()->Multiply(m_grass[i].m_transform);
            m_grass[i].m_instance->Display();
            p3dStack()->Pop();
        }
    }
    for (i = 0; i < m_numDirt; i++) {
        if (m_dirt[i].m_instance) {
            p3dStack()->Push();
            p3dStack()->Multiply(m_dirt[i].m_transform);
            m_dirt[i].m_instance->Display();
            p3dStack()->Pop();
        }
    }
}

// @rename 0x80061CBC __sinit_TireSFX_cpp
// @rename 0x80061CF8 Cast__36tSafeEntityCaster<15tParticleSystem>FP7tEntity
// @rename 0x80061D2C Cast__27tSafeEntityCaster<7tShader>FP7tEntity
