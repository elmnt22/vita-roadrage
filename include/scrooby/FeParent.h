#ifndef SCROOBY_FEPARENT_H
#define SCROOBY_FEPARENT_H

// FeParent: owns a table of child FeEntity objects and finds elements in the subtree by name.
// TU .text 0x8010B50C-0x8010C164 (inside the provisional unit scrooby/FePolygon.cpp; the source
// is src/scrooby/FeParent.cpp). Vtable __vt__8FeParent 0x80247F54: { dtor }.
// Layout as a standalone object: vbptr to FeAllocatesMemory 0x0, vptr 0x4, children 0x8 (size
// 0xC). As a virtual base (FeOwner) it takes 0x10 bytes (CW displacement word at 0xC).

#include "scrooby/FeEntity.h"

// TODO(header): tLinearTable (pure3d-style table of FeEntity children, ctor 0x80114B10, provisional
// unit scrooby/FeResourceTextBible.cpp). The table and its iterator are reference counted.
#ifndef TODO_HEADER_TLINEARTABLE
#define TODO_HEADER_TLINEARTABLE
class tLinearTable : public tRefCounted, public FeAllocatesMemory {
public:
    tLinearTable(); // 0x80114B10

    int m_unk8;            // 0x8 (capacity: 0x10)
    int m_unkC;            // 0xc
    int m_count;           // 0x10
    int m_unk14;           // 0x14
    int m_unk18;           // 0x18
    int m_unk1C;           // 0x1c
    FeEntity* m_unk20;     // 0x20
};
extern "C" void fn_80114F68(tLinearTable* table, FeEntity* entity);    // add
extern "C" void fn_8011505C(tLinearTable* table, FeEntity* entity);    // remove
extern "C" void fn_80114C34(tLinearTable* table, FeEntity* entity);
extern "C" FeEntity* fn_80114E14(tLinearTable* table, tUID uid);       // find by uid

// Iterator over a tLinearTable; constructed with the table (AddRef), destroyed with Release.
// Units that construct one need `// @rename 0x8011492C __ct__20tLinearTableIteratorFP12tLinearTable`
// and `// @rename 0x8011494C __dt__20tLinearTableIteratorFv`.
struct tLinearTableIterator;
extern "C" FeEntity* fn_80114998(tLinearTableIterator* it);                 // First
extern "C" FeEntity* fn_801149FC(tLinearTableIterator* it);                 // Next
struct tLinearTableIterator {
    tLinearTableIterator(tLinearTable* table); // 0x8011492C
    ~tLinearTableIterator();                   // 0x8011494C
    FeEntity* First() { return fn_80114998(this); }
    FeEntity* Next() { return fn_801149FC(this); }

    tLinearTable* m_table; // 0x0
    int m_index;           // 0x4
    tUID m_key;            // 0x8
};
#endif
// end TODO(header)

namespace Scrooby {
class Group;
class Layer;
class Polygon;
class Sprite;
class Text;
class Movie;
class Pure3dObject;
}

class FeParent : public virtual FeAllocatesMemory {
public:
    FeParent();          // 0x8010B50C
    virtual ~FeParent(); // 0x8010B580

    void AddChild(FeEntity* child);    // 0x8010B5D8
    void RemoveChild(FeEntity* child); // 0x8010B5FC
    void fn_8010B620(FeEntity* child);
    FeEntity* GetChild(const char* name); // 0x8010B644
    FeEntity* GetChild(tUID uid);         // 0x8010B684
    FeEntity* GetChild(int index);        // 0x8010B6A8
    int GetChildCount();                  // 0x8010B744

    Scrooby::Group* GetGroup(const char* name);               // 0x8010B750
    Scrooby::Group* GetGroup(tUID uid);                       // 0x8010B790
    Scrooby::Layer* GetLayer(const char* name);               // 0x8010B8C4
    Scrooby::Layer* GetLayer(tUID uid);                       // 0x8010B904
    Scrooby::Polygon* GetPolygon(const char* name);           // 0x8010BA2C
    Scrooby::Polygon* GetPolygon(tUID uid);                   // 0x8010BA6C
    Scrooby::Sprite* GetSprite(const char* name);             // 0x8010BB94
    Scrooby::Sprite* GetSprite(tUID uid);                     // 0x8010BBD4
    Scrooby::Text* GetText(const char* name);                 // 0x8010BD08
    Scrooby::Text* GetText(tUID uid);                         // 0x8010BD48
    Scrooby::Movie* GetMovie(const char* name);               // 0x8010BE7C
    Scrooby::Movie* GetMovie(tUID uid);                       // 0x8010BEBC
    Scrooby::Pure3dObject* GetPure3dObject(const char* name); // 0x8010BFF0
    Scrooby::Pure3dObject* GetPure3dObject(tUID uid);         // 0x8010C030

    // vbptr 0x0
    tLinearTable* m_children; // 0x8
};

#endif
