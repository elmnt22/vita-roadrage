#ifndef SCROOBY_FEENTITY_H
#define SCROOBY_FEENTITY_H

// NOTE for scrooby/ sources: the Scrooby library was built optimised for size (2-register saves
// use stmw/lmw) and without fused multiply-add. Start every scrooby .cpp with
// `#pragma optimize_for_size on` and `#pragma fp_contract off` (until configure.py
// gives scrooby/ its own flags); with it FeEntity matched at once.

// FeEntity: named, reference-counted base of the Scrooby implementation objects.
// TU .text 0x80108AB0-0x80108C48 (provisional unit scrooby/FeGroup.cpp), .data 0x80246900-
// 0x80246970 (vtable __vt__8FeEntity 0x80246940: { dtor }).
// Layout: tRefCounted 0x0-0x8, vbptr to FeAllocatesMemory 0x8, uid 0x10, name 0x18; size 0x1C.

#include "scrooby/FeAllocatesMemory.h"

// Other Scrooby headers carry a FeEntity stand-in under this guard; this header replaces it.
#ifndef TODO_HEADER_FEENTITY
#define TODO_HEADER_FEENTITY
#endif

// TODO(header): pure3d tRefCounted (ctor __ct__11tRefCountedFv, dtor __dt__11tRefCountedFv)
#ifndef PURE3D_TREFCOUNTED_TODO
#define PURE3D_TREFCOUNTED_TODO
class tRefCounted {
public:
    tRefCounted();
    virtual ~tRefCounted();
    void AddRef() { m_refCount++; }
    int m_refCount; // 0x4
};
extern "C" void fn_8015A4C0(tRefCounted* obj); // tRefCounted::Release
#endif
// end TODO(header)

typedef unsigned long long tUID;

class FeEntity : public tRefCounted, public virtual FeAllocatesMemory {
public:
    FeEntity();          // 0x80108AB0
    virtual ~FeEntity(); // 0x80108B10

    void SetName(const char* name);        // 0x80108B7C (also sets the uid)
    static tUID MakeUID(const char* name); // 0x80108BF0 (uid = uid * 65599 ^ c)

    const char* GetName() const { return m_name; }
    tUID GetUID() const { return m_uid; }

    // vbptr 0x8
    tUID m_uid;   // 0x10
    char* m_name; // 0x18
};

#endif
