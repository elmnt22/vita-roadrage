// FeResourceUser TU: .text 0x801112DC-0x80111A38, .data 0x802492D0-0x80249358,
// .sdata 0x802A4840-0x802A4868. Compiled as part of the provisional unit scrooby/FeScreen.cpp
// (which #includes this file) until the coordinator gives it its own unit.

// TODO(flags): scrooby/ TUs are built optimised for size (-O4,s gives the stmw/lmw prologues).
#pragma optimize_for_size on

#include "scrooby/FeResourceUser.h"
#include "scrooby/FeResourceEntry.h"

// TODO(header): Scrooby string class (out of line in the provisional unit game/AsyncFileLoader.cpp,
// 0x8011C720..; buffer, length, capacity, grow size 0x10). Name unknown; not the 8-byte FeString of
// scrooby/FeString.h (0x8011D2F0..), hence the different stand-in name.
#ifndef TODO_HEADER_FESTRINGBUFFER
#define TODO_HEADER_FESTRINGBUFFER
extern "C" int fn_8011D7F8(const char* a, const char* b); // string compare (0 = equal)
class FeStringBuffer;
extern "C" void fn_8011C720(FeStringBuffer* s); // FeStringBuffer()

class FeStringBuffer {
public:
    FeStringBuffer() { fn_8011C720(this); }
    FeStringBuffer(const char* str);            // 0x8011C7CC
    ~FeStringBuffer();                          // 0x8011C780
    void operator=(const char* str);            // 0x8011C92C
    void Append(const char* str);               // 0x8011CADC
    bool operator==(const char* str) const;     // 0x8011CCA0
    char* GetBuffer();                          // 0x8011CDC8
    const char* c_str() const;                  // 0x8011CDD0
    void ToUpper();                             // 0x8011D298 (guessed)

    char* m_buffer;  // 0x0
    int m_length;    // 0x4
    int m_capacity;  // 0x8
    int m_grow;      // 0xC
};
#endif
// end TODO(header)

// TODO(header): FeApp / FeResourceManager (FeApp::GetInstance 0x80104A3C, GetResourceManager
// 0x80105090; FeResourceManager unit scrooby/FeResourceManager.cpp)
#ifndef TODO_HEADER_FEAPP
#define TODO_HEADER_FEAPP
class FeApp;
class FeResourceManager;
extern "C" FeApp* fn_80104A3C();                                // FeApp::GetInstance
extern "C" FeResourceManager* fn_80105090(FeApp* app);          // FeApp::GetResourceManager
extern "C" void fn_801051F4(FeApp* app, void* project);         // FeApp: project loaded
extern "C" int fn_80118708(FeResourceManager* rm, const FeStringBuffer& file); // load image
extern "C" int fn_801189E8(FeResourceManager* rm, const FeStringBuffer& file); // load text bible
extern "C" int fn_80118D6C(FeResourceManager* rm, const FeStringBuffer& file); // load text style
extern "C" int fn_80119054(FeResourceManager* rm, const FeStringBuffer& file); // load movie clip
extern "C" int fn_80119334(FeResourceManager* rm, const FeStringBuffer& file, const FeStringBuffer& name,
                           const FeStringBuffer& inventory, const FeStringBuffer& animation,
                           const FeStringBuffer& camera); // load Pure3D file
#endif
// end TODO(header)

// TODO(header): tLinearTableIterator::Find (see scrooby/FeParent.h)
extern "C" FeEntity* fn_801149CC(tLinearTableIterator* it, tUID uid); // find by uid
// end TODO(header)

// 0x801112DC
FeResourceUser::FeResourceUser()
    : m_images(0), m_textStyles(0), m_textBibles(0), m_movieClips(0), m_pure3dFiles(0) {}

// 0x80111304
FeResourceUser::~FeResourceUser() {
    if (m_images) {
        fn_8015A4C0(m_images);
    }
    if (m_textBibles) {
        fn_8015A4C0(m_textBibles);
    }
    if (m_textStyles) {
        fn_8015A4C0(m_textStyles);
    }
    if (m_movieClips) {
        fn_8015A4C0(m_movieClips);
    }
    if (m_pure3dFiles) {
        fn_8015A4C0(m_pure3dFiles);
    }
}

// 0x801113A4
// NONMATCHING: matches once FeAllocatesMemory::operator new(size_t, int) (0x8011DEE0) is declared
// out of line in scrooby/FeAllocatesMemory.h; the inline wrapper there moves the heap load.
void FeResourceUser::AddImage(const char* name, const char* filename) {
    if (m_images == 0) {
        m_images = new (lbl_802A4D4C) tLinearTable();
        m_images->AddRef();
    }
    int resource = fn_80118708(fn_80105090(fn_80104A3C()), filename);
    FeResourceEntry* entry = new (lbl_802A4D4C) FeResourceEntry(name, resource);
    fn_80114F68(m_images, entry);
}

// 0x80111468
// NONMATCHING: matches once FeAllocatesMemory::operator new(size_t, int) (0x8011DEE0) is declared
// out of line in scrooby/FeAllocatesMemory.h; the inline wrapper there moves the heap load.
void FeResourceUser::AddTextBible(const char* name, const char* filename) {
    if (m_textBibles == 0) {
        m_textBibles = new (lbl_802A4D4C) tLinearTable();
        m_textBibles->AddRef();
    }
    int resource = fn_801189E8(fn_80105090(fn_80104A3C()), filename);
    FeResourceEntry* entry = new (lbl_802A4D4C) FeResourceEntry(name, resource);
    fn_80114F68(m_textBibles, entry);
}

// 0x8011152C
// NONMATCHING: matches once FeAllocatesMemory::operator new(size_t, int) (0x8011DEE0) is declared
// out of line in scrooby/FeAllocatesMemory.h; the inline wrapper there moves the heap load.
void FeResourceUser::AddTextStyle(const char* name, const char* filename) {
    if (m_textStyles == 0) {
        m_textStyles = new (lbl_802A4D4C) tLinearTable();
        m_textStyles->AddRef();
    }
    int resource = fn_80118D6C(fn_80105090(fn_80104A3C()), filename);
    FeResourceEntry* entry = new (lbl_802A4D4C) FeResourceEntry(name, resource);
    fn_80114F68(m_textStyles, entry);
}

// 0x801115F0
// NONMATCHING: matches once FeAllocatesMemory::operator new(size_t, int) (0x8011DEE0) is declared
// out of line in scrooby/FeAllocatesMemory.h; the inline wrapper there moves the heap load.
void FeResourceUser::AddMovieClip(const char* name, const char* filename) {
    if (m_movieClips == 0) {
        m_movieClips = new (lbl_802A4D4C) tLinearTable();
        m_movieClips->AddRef();
    }
    int resource = fn_80119054(fn_80105090(fn_80104A3C()), filename);
    FeResourceEntry* entry = new (lbl_802A4D4C) FeResourceEntry(name, resource);
    fn_80114F68(m_movieClips, entry);
}

// 0x801116B4
// NONMATCHING: matches once FeAllocatesMemory::operator new(size_t, int) (0x8011DEE0) is declared
// out of line in scrooby/FeAllocatesMemory.h; the inline wrapper there moves the heap load.
void FeResourceUser::AddPure3dFile(const char* name, const char* filename, const char* inventory,
                                   const char* animation, const char* camera) {
    if (m_pure3dFiles == 0) {
        m_pure3dFiles = new (lbl_802A4D4C) tLinearTable();
        m_pure3dFiles->AddRef();
    }
    int resource = fn_80119334(fn_80105090(fn_80104A3C()), filename, name, inventory, animation,
                               camera);
    FeResourceEntry* entry = new (lbl_802A4D4C) FeResourceEntry(name, resource);
    fn_80114F68(m_pure3dFiles, entry);
}

// 0x801117F4
int FeResourceUser::GetImage(const char* name) {
    tLinearTableIterator it(m_images);
    FeResourceEntry* entry = dynamic_cast<FeResourceEntry*>(fn_801149CC(&it, FeEntity::MakeUID(name)));
    int resource = entry->GetResource();
    return resource;
}

// 0x80111868
int FeResourceUser::GetTextStyle(const char* name) {
    tLinearTableIterator it(m_textStyles);
    FeResourceEntry* entry = dynamic_cast<FeResourceEntry*>(fn_801149CC(&it, FeEntity::MakeUID(name)));
    int resource = entry->GetResource();
    return resource;
}

// 0x801118DC
int FeResourceUser::GetTextBible(const char* name) {
    tLinearTableIterator it(m_textBibles);
    FeResourceEntry* entry = dynamic_cast<FeResourceEntry*>(fn_801149CC(&it, FeEntity::MakeUID(name)));
    int resource = entry->GetResource();
    return resource;
}

// 0x80111950
int FeResourceUser::GetMovieClip(const char* name) {
    tLinearTableIterator it(m_movieClips);
    FeResourceEntry* entry = dynamic_cast<FeResourceEntry*>(fn_801149CC(&it, FeEntity::MakeUID(name)));
    int resource = entry->GetResource();
    return resource;
}

// 0x801119C4
int FeResourceUser::GetPure3dFile(const char* name) {
    tLinearTableIterator it(m_pure3dFiles);
    FeResourceEntry* entry = dynamic_cast<FeResourceEntry*>(fn_801149CC(&it, FeEntity::MakeUID(name)));
    int resource = entry->GetResource();
    return resource;
}
