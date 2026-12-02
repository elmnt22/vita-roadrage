// UNIT-NOTE: the tInventory TU: .text 0x8014FD2C-0x8015099C (tInventory ctor, the weak tEntityStore
// dtor emitted right after it, tInventory dtor 0x8014FE14, Find 0x8014FE9C, Store 0x8014FF40, ...);
// .data 0x8024F008-0x8024F10C ("Selected invalid section : %s\n", tInventory vtable 0x8024F0E4,
// tEntityStore vtable 0x8024F0FC).
#include "pure3d/tEntityStore.h"

// 0x8014FD2C
tInventory::tInventory() {
    m_sections = 0;
    m_currentSection = 0;
    m_stackTop = 0;
    m_sectionStack[m_stackTop] = m_currentSection;
    m_unk10 = false;
    fn_80150090(this, "default");
}

// @rename 0x8014FDB0 __dt__12tEntityStoreFv

extern "C" int strcmp(const char* a, const char* b);

// ---------------------------------------------------------------------------------------------
// tInventory TU tail (0x8014FE14-0x8015099C)
// ---------------------------------------------------------------------------------------------

// TODO(header): MSL <typeinfo> (CW RTTI record { name, bases }; typeid(*p) calls 0x800F9BFC)
namespace std {
class type_info {
public:
    const char* name() const { return m_name; }
    bool operator==(const type_info& other) const { return strcmp(m_name, other.m_name) == 0; }

    const char* m_name; // 0x0
    const void* m_bases; // 0x4
};
} // namespace std
// end TODO(header)

// TODO(header): CW va_list (MSL stdarg.h) and vsprintf / debug output
typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char* input_arg_area;
    char* reg_save_area;
} __attribute__((aligned(8))) __va_list[1];
typedef __va_list va_list;
#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(&ap))
#define va_end(ap) ((void)0)
extern "C" int fn_800FDDEC(char* buf, const char* fmt, va_list args); // vsprintf
void fn_8013FDD8(int channel, const char* msg);                       // debug message output
// end TODO(header)

// TODO(header): pure3d tEntityTable (one inventory section; TU pure3d/tFile.cpp, ctor 0x801472E4,
// size 0x30) and its iterator (ctor 0x80146FA4, dtor 0x80146FD0).
class tEntityTable : public tEntity {
public:
    tEntityTable(); // 0x801472E4
    unsigned char m_pad10[0x20];
};
extern "C" void fn_80147868(tEntityTable* table, tEntity* entity); // store
extern "C" void fn_80147954(tEntityTable* table);
extern "C" void fn_80147414(tEntityTable* table); // remove all
extern "C" int fn_801474C0(tEntityTable* table, int unk);

struct tEntityTableIterator {
    unsigned char m_data[0x1c];
};
extern "C" void fn_80146FA4(tEntityTableIterator* it, tEntityTable* table);
extern "C" void fn_80146FD0(tEntityTableIterator* it, int flags);
extern "C" tEntity* fn_80147024(tEntityTableIterator* it, unsigned long long uid);
extern "C" tEntity* fn_80147128(tEntityTableIterator* it);
// end TODO(header)

// TODO(header): the real tInventory layout (tEntityStore.h declares 0x8 / 0xC as pointers and
// stops at 0x58): 0x8 section count, 0xC current section index, 0x14 section stack, 0x58 sections.
struct tInventoryView {
    void* m_vtable;              // 0x0
    int m_refCount;              // 0x4
    int m_count;                 // 0x8
    int m_current;               // 0xC
    bool m_unk10;                // 0x10
    int m_stack[16];             // 0x14
    int m_stackTop;              // 0x54
    tEntityTable* m_tables[256]; // 0x58

    tEntityTable* GetSection(int i) {
        tEntityTable* table = m_tables[i];
        return table;
    }
};
// end TODO(header)

extern "C" int fn_80150794(tInventory* inventory, unsigned long long uid);
extern "C" void* fn_801507E0(tInventory* inventory, int section, tSafeEntityCasterBase* caster,
                             unsigned long long uid);
extern "C" void fn_801508A4(tInventory* inventory);

inline unsigned long long GetUID(tEntity* entity) {
    return *(unsigned long long*)entity->m_uid;
}

// Caster that accepts only objects of the same dynamic type as a given object (vtable 0x8024F084).
class tSafeCasterObj : public tSafeEntityCasterBase {
public:
    tSafeCasterObj(tEntity* obj) : m_obj(obj) {}
    virtual void* Cast(tEntity* entity);

    tEntity* m_obj; // 0x4
};

extern "C" void fn_80150534(const char* fmt, ...);

// 0x8014FE14
tInventory::~tInventory() {
    fn_801508A4(this);
    ((tInventoryView*)this)->m_tables[0]->Release();
}

// 0x8014FE9C
void* tInventory::Find(tSafeEntityCasterBase* caster, unsigned long long uid) {
    tInventoryView* self = (tInventoryView*)this;
    void* result = fn_801507E0(this, self->m_current, caster, uid);
    if (!result && !self->m_unk10) {
        for (int i = 0; i < self->m_count; i++) {
            if (i != self->m_current) {
                result = fn_801507E0(this, i, caster, uid);
                if (result) {
                    return result;
                }
            }
        }
    }
    return result;
}

// 0x8014FF40
void tInventory::Store(tEntity* entity) {
    tInventoryView* self = (tInventoryView*)this;
    tSafeCasterObj caster(entity);
    void* found = fn_801507E0(this, self->m_current, &caster, GetUID(entity));
    if (found) {
        if (found != entity) {
            entity->Release();
        }
        return;
    }
    for (int i = 0; i < self->m_count; i++) {
        if (i != self->m_current) {
            found = fn_801507E0(this, i, &caster, GetUID(entity));
            if (found) {
                i = self->m_count;
            }
        }
    }
    if (found) {
        if (found != entity) {
            entity->Release();
        } else {
            fn_80147868(self->m_tables[self->m_current], entity);
        }
    } else {
        fn_80147868(self->m_tables[self->m_current], entity);
    }
}

// 0x80150060
void tInventory::fn_80150060() {
    tInventoryView* self = (tInventoryView*)this;
    fn_80147954(self->m_tables[self->m_current]);
}

// 0x80150090
extern "C" void fn_80150090(tInventory* inventory, const char* name) {
    tInventoryView* self = (tInventoryView*)inventory;
    if (fn_80150794(inventory, fn_80146F38(name)) == -1) {
        self->m_tables[self->m_count] = new tEntityTable;
        self->m_tables[self->m_count]->AddRef();
        fn_80146EEC(self->m_tables[self->m_count], name);
        self->m_count++;
    }
}

// 0x80150154
extern "C" void fn_80150154(tInventory* inventory, const char* name) {
    tInventoryView* self = (tInventoryView*)inventory;
    int index = fn_80150794(inventory, fn_80146F38(name));
    if (index > 0) {
        self->m_tables[index]->Release();
        self->m_tables[index] = 0;
        if (index == self->m_current) {
            self->m_current = 0;
        }
        for (int i = index; i < 255; i++) {
            self->m_tables[i] = self->m_tables[i + 1];
        }
        if (self->m_current > index) {
            self->m_current--;
        }
        self->m_tables[self->m_count + 1] = 0;
        self->m_count--;
    }
}

// 0x80150290
extern "C" void fn_80150290(tInventory* inventory, unsigned long long uid) {
    tInventoryView* self = (tInventoryView*)inventory;
    int index = fn_80150794(inventory, uid);
    if (index > 0) {
        self->m_tables[index]->Release();
        self->m_tables[index] = 0;
        if (index == self->m_current) {
            self->m_current = 0;
        }
        for (int i = index; i < 255; i++) {
            self->m_tables[i] = self->m_tables[i + 1];
        }
        if (self->m_current > index) {
            self->m_current--;
        }
        self->m_tables[self->m_count + 1] = 0;
        self->m_count--;
    }
}

// 0x801503B8
extern "C" void fn_801503B8(tInventory* inventory, const char* name) {
    tInventoryView* self = (tInventoryView*)inventory;
    int index = fn_80150794(inventory, fn_80146F38(name));
    if (index > 0) {
        fn_80147414(self->m_tables[index]);
    }
}

// 0x80150410
extern "C" int fn_80150410(tInventory* inventory, unsigned long long uid, int unk) {
    tInventoryView* self = (tInventoryView*)inventory;
    int index = fn_80150794(inventory, uid);
    int result = 0;
    if (index > 0) {
        result = fn_801474C0(self->m_tables[index], unk);
    }
    return result;
}

// 0x80150470
extern "C" int fn_80150470(tInventory* inventory, const char* name) {
    tInventoryView* self = (tInventoryView*)inventory;
    if (self->m_current > -1 && GetUID(self->m_tables[self->m_current]) == fn_80146F38(name)) {
        return self->m_current;
    }
    int index = fn_80150794(inventory, fn_80146F38(name));
    if (index >= 0) {
        self->m_current = index;
        return index;
    }
    fn_80150534("Selected invalid section : %s\n", name);
    return -1;
}

// 0x80150534
extern "C" void fn_80150534(const char* fmt, ...) {
    va_list args;
    char buffer[256] = {0};
    va_start(args, fmt);
    fn_800FDDEC(buffer, fmt, args);
    va_end(args);
    fn_8013FDD8(0, buffer);
}

// 0x801505F4
extern "C" int fn_801505F4(tInventory* inventory, unsigned long long uid) {
    tInventoryView* self = (tInventoryView*)inventory;
    if (GetUID(self->m_tables[self->m_current]) == uid) {
        return self->m_current;
    }
    int index = fn_80150794(inventory, uid);
    if (index >= 0) {
        self->m_current = index;
        return index;
    }
    fn_80150534("Selected invalid section : <unknown>\n");
    return -1;
}

// 0x80150674
extern "C" void fn_80150674(tInventory* inventory, const char* name) {
    tInventoryView* self = (tInventoryView*)inventory;
    int section = fn_80150470(inventory, name);
    self->m_stackTop++;
    self->m_stack[self->m_stackTop] = section;
}

// 0x80150754
extern "C" void fn_80150754(tInventory* inventory) {
    tInventoryView* self = (tInventoryView*)inventory;
    self->m_stackTop--;
    self->m_current = self->m_stack[self->m_stackTop];
}

// 0x80150778
extern "C" unsigned long long fn_80150778(tInventory* inventory) {
    tInventoryView* self = (tInventoryView*)inventory;
    return GetUID(self->m_tables[self->m_current]);
}

// 0x80150794
extern "C" int fn_80150794(tInventory* inventory, unsigned long long uid) {
    tInventoryView* self = (tInventoryView*)inventory;
    for (int i = 0; i < self->m_count; i++) {
        if (GetUID(self->m_tables[i]) == uid) {
            return i;
        }
    }
    return -1;
}

// 0x801507E0
extern "C" void* fn_801507E0(tInventory* inventory, int section, tSafeEntityCasterBase* caster,
                             unsigned long long uid) {
    tInventoryView* self = (tInventoryView*)inventory;
    tEntityTableIterator it;
    fn_80146FA4(&it, self->GetSection(section));
    tEntity* entity = fn_80147024(&it, uid);
    while (entity) {
        if (caster->Cast(entity)) {
            fn_80146FD0(&it, -1);
            return entity;
        }
        entity = fn_80147128(&it);
    }
    fn_80146FD0(&it, -1);
    return 0;
}

// 0x801508A4
// NONMATCHING: the loop start pointer is &m_tables[1] computed at run time (li 1; slwi; add) in the
// target; CW folds it to addi here.
extern "C" void fn_801508A4(tInventory* inventory) {
    tInventoryView* self = (tInventoryView*)inventory;
    for (int i = 1; i < self->m_count; i++) {
        self->m_tables[i]->Release();
        self->m_tables[i] = 0;
    }
    self->m_count = 1;
    self->m_current = 0;
}

// 0x80150928
void* tSafeCasterObj::Cast(tEntity* entity) {
    return (typeid(*entity) == typeid(*m_obj)) ? entity : 0;
}

// @rename 0x801472E4 __ct__12tEntityTableFv
