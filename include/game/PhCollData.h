#ifndef GAME_PHCOLLDATA_H
#define GAME_PHCOLLDATA_H

// PhCollData: the contact lists filled by the collision detector (PhCollDetectSub::m_data).
// Implemented in the PhCollDetectSub TU (src/game/PhCollDetectSub.cpp, .text 0x80127F44-0x80128404).
// vtable 0x8024BA84, size 0x2C.

#include "radmath/radmath.hpp"

class PhCollEl;
struct PhContact;

// TODO(header): VoidPList (game/VoidPList.cpp, vtable 0x8024D4EC): growable array of void*
#ifndef GAME_VOIDPLIST_TODO
#define GAME_VOIDPLIST_TODO
class VoidPList {
public:
    VoidPList(int capacity);  // 0x8013F83C
    virtual ~VoidPList();     // 0x8013F894

    unsigned char m_locked;   // 0x4
    unsigned char m_pad5[3];
    int m_count;              // 0x8
    int m_capacity;           // 0xC
    void** m_items;           // 0x10
};
extern "C" void fn_8013F9B4(VoidPList* list, void* item);       // Add
extern "C" void fn_8013FAC4(VoidPList* list);                   // Clear (count = 0)
extern "C" void fn_8013FAD0(VoidPList* list, int index);        // RemoveAt
extern "C" void fn_8013FB98(VoidPList* list, VoidPList* other); // append all of other
#endif
// end TODO(header)

// TODO(header): PhCollisionList (vtable 0x8024BAB8): a VoidPList of PhContact*
#ifndef GAME_PHCOLLISIONLIST_TODO
#define GAME_PHCOLLISIONLIST_TODO
class PhCollisionList : public VoidPList {
public:
    PhCollisionList(int capacity) : VoidPList(capacity) {}
    virtual ~PhCollisionList() {}
    PhContact*& Get(int i) { return (PhContact*&)m_items[i]; }
    int GetCount() { return m_count; }
    void Clear() { fn_8013FAC4(this); }
};
#endif
// end TODO(header)

class PhCollData {
public:
    PhCollData();
    virtual ~PhCollData();
    void fn_80128240();
    void fn_8012827C();
    void fn_801282C4();
    PhContact* fn_8012830C(PhCollEl* el0, rmt::Vector* point0, PhCollEl* el1,
                           rmt::Vector* point1, rmt::Vector* normal, float depth);

    // lbl_802A9854: contacts released by fn_8012827C/fn_801282C4, reused by fn_8012830C
    static PhCollisionList* s_freeContacts;

    PhCollisionList m_list4;  // 0x4 (new contacts)
    PhCollisionList m_list18; // 0x18
};

#endif
