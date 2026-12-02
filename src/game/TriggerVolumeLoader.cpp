// The TriggerVolumeLoader TU: .text 0x800A86E0-0x800A8CB4 (__sinit 0x800A8C78), .data
// 0x80215C58-0x80215D00.
// UNIT-NOTE: this TU starts at 0x800A86E0 with the constructor (the provisional unit
// pure3d/tChunkHandler_5.cpp, which #includes this file) and ends with its __sinit, the
// provisional unit game/unk_800A8C78.cpp (0x800A8C78-0x800A8CB4, also #includes this file).
#include "game/TriggerVolumeLoader.h"

extern "C" int strcmp(const char* a, const char* b);

// TODO(header): rmt vector helpers (radmath)
extern "C" void fn_801A3E64(rmt::Vector* out, const rmt::Vector* a, const rmt::Vector* b); // CrossProduct
extern "C" void fn_801A3EA0(rmt::Vector* v);                                               // Normalize
// end TODO(header)

// TODO(header): pure3d entity store, inventory, context, chunk file
extern "C" unsigned long long fn_80146F38(const char* name);    // tName::MakeUID
extern "C" void fn_80146EEC(tEntity* entity, const char* name); // tEntity::SetName

class tEntityStore {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void Store(tEntity* entity); // 0x10
};

class tInventory : public tEntityStore {};
extern "C" void fn_80150674(tInventory* inventory, const char* section); // PushSection
extern "C" void fn_80150754(tInventory* inventory);                      // PopSection

struct tContext {
    tInventory* m_inventory; // 0x0
};
extern "C" tContext** fn_801402F0(); // p3d::context
inline tContext* p3dContext() {
    tContext* context = *fn_801402F0();
    return context;
}
inline tContext* p3dCurrentContext() {
    tContext* context = p3dContext();
    return context;
}
inline tInventory* p3dSectionInventory() {
    tInventory* inventory = p3dCurrentContext()->m_inventory;
    return inventory;
}

class tFileStream {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual unsigned char GetUChar();                              // 0x20
    virtual void vf24();
    virtual long GetLong();                                        // 0x28
    virtual void vf2C();
    virtual void GetData(void* buf, unsigned int count, int size); // 0x30
    float GetFloat() {
        long value = GetLong();
        return *(float*)&value;
    }
};

class tChunkFile {
public:
    unsigned char GetUChar() { return m_stream->GetUChar(); }
    long GetLong() { return m_stream->GetLong(); }
    float GetFloat() { return m_stream->GetFloat(); }
    void GetData(void* buf, unsigned int count, int size) { m_stream->GetData(buf, count, size); }
    char* GetPString(char* buf) {
        unsigned char len = GetUChar();
        GetData(buf, len, 1);
        buf[len] = 0;
        return buf;
    }

    unsigned char m_pad0[0x204];
    tFileStream* m_stream; // 0x204
};
// end TODO(header)

// Header-level statics seen in many game TUs (each TU has its own copy).
// TODO(header): unknown 8-byte type whose constructor sets its first word to -1
struct UnkHandle {
    UnkHandle() : m_id(-1) {}
    int m_id;   // 0x0
    int m_unk4; // 0x4
};
// end TODO(header)
static rmt::Vector s_unkVector0(0.0f, 1.0f, 0.0f);
static UnkHandle s_unkHandle;
static rmt::Vector s_unkVector1(0.0f, 0.0f, 0.0f);
static rmt::Vector s_unkVector2(0.0f, 0.0f, 0.0f);

// 0x800A86E0
TriggerVolumeLoader::TriggerVolumeLoader() {}

// 0x800A8728
TriggerVolumeLoader::~TriggerVolumeLoader() {}

// 0x800A879C
// NONMATCHING: the radius / extentY floats get swapped registers (target reads into f28 and copies to f27; CW here coalesces them into f27) and the points array sits 8 bytes higher in the frame; code otherwise identical
int TriggerVolumeLoader::Load(tChunkFile* file, tEntityStore* store) {
    char name[64];
    file->GetPString(name);
    char type[64];
    file->GetPString(type);
    int numPoints = file->GetLong();
    rmt::Vector points[12];
    for (int i = 0; i < numPoints; i++) {
        points[i].x = file->GetFloat();
        points[i].y = file->GetFloat();
        points[i].z = file->GetFloat();
    }
    float radius;
    float extentY = radius = file->GetFloat();
    float x = file->GetFloat();
    float y = file->GetFloat();
    float z = file->GetFloat();

    TriggerVolume* volume;
    if (strcmp(type, "SPHERE") == 0) {
        volume = new SphereTriggerVolume(rmt::Vector(x, y, z), radius);
    } else if (strcmp(type, "RECT") == 0) {
        rmt::Vector axisX;
        rmt::Vector axisY;
        rmt::Vector axisZ;
        axisX.Sub(points[0], points[3]);
        axisX.Scale(0.5f);
        radius = axisX.Magnitude();
        fn_801A3EA0(&axisX);
        axisZ.Sub(points[3], points[2]);
        axisZ.Scale(0.5f);
        float extentZ = axisZ.Magnitude();
        fn_801A3EA0(&axisZ);
        fn_801A3E64(&axisY, &axisZ, &axisX);
        fn_801A3EA0(&axisY);
        volume = new RectTriggerVolume(rmt::Vector(x, y, z), axisX, axisY, axisZ, radius, extentY,
                                       extentZ);
    } else {
        return 1;
    }
    fn_80146EEC(volume, name);
    volume->m_uid = fn_80146F38(name);
    fn_80150674(p3dCurrentContext()->m_inventory, "TriggerVolumes");
    p3dContext()->m_inventory->Store(volume);
    fn_80150754(p3dContext()->m_inventory);
    return 0;
}

// 0x800A8C68
bool TriggerVolumeLoader::CheckChunkID(unsigned int id) {
    return id == 0x1004;
}

// 0x800A8C78

// (merged from pure3d/tChunkHandler_5.cpp)
// @rename 0x800A86E0 __ct__19TriggerVolumeLoaderFv
// (merged from game/unk_800A8C78.cpp)
// @rename 0x800A8C78 __sinit_TriggerVolumeLoader_cpp
