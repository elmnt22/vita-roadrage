// The FeProjectChunkHandler TU: .text 0x80105C2C-0x8010788C, .rodata 0x801FEE80-0x80200690
// (zero templates of the local name buffers), .data vtable 0x802466F0.
#pragma optimize_for_size on
#pragma fp_contract off
#include "scrooby/FeProjectChunkHandler.h"
#include "scrooby/FeGroup.h"
#include "scrooby/FeLayer.h"
#include "scrooby/FePolygon.h"
#include "scrooby/FePure3dObject.h"
#include "scrooby/FeSprite.h"
#include "scrooby/FeText.h"
#include "scrooby/FeResourceUser.h"
#include "scrooby/FeScreenResolution.h"
#include "scrooby/Screen.h"

// TODO(header): pure3d chunk file / file stream (as in src/game/CameraChainLoader.cpp)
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

    int m_unk4;            // 0x4
    const char* m_fileName; // 0x8
};

extern "C" bool fn_80142984(tChunkFile* file); // ChunksRemaining
extern "C" int fn_80142A00(tChunkFile* file);  // BeginChunk
extern "C" void fn_80142C04(tChunkFile* file); // EndChunk

class tChunkFile {
public:
    bool ChunksRemaining() { return fn_80142984(this); }
    int BeginChunk() { return fn_80142A00(this); }
    void EndChunk() { fn_80142C04(this); }
    unsigned char GetUChar() { return m_stream->GetUChar(); }
    long GetLong() { return m_stream->GetLong(); }
    float GetFloat() { return m_stream->GetFloat(); }
    void GetData(void* buf, unsigned int count, int size) { m_stream->GetData(buf, count, size); }
    void GetPString(char* buf) {
        unsigned char len = GetUChar();
        GetData(buf, len, 1);
        buf[len] = 0;
    }

    unsigned char m_pad0[0x204];
    tFileStream* m_stream; // 0x204
};
// end TODO(header)

// TODO(header): the Scrooby string with a grow size (out of line at 0x8011C720..; called FeString
// in scrooby/FeScreen.h, which clashes with scrooby/FeString.h)
extern "C" void fn_8011C7CC(void* s, const char* str);   // ctor
extern "C" void fn_8011CADC(void* s, const char* str);   // append
extern "C" const char* fn_8011CDD0(const void* s);       // c_str
class FeGrowString {
public:
    FeGrowString(const char* str) { fn_8011C7CC(this, str); }
    ~FeGrowString(); // 0x8011C780
    void Append(const char* str) { fn_8011CADC(this, str); }
    const char* c_str() const { return fn_8011CDD0(this); }

    char* m_buffer;  // 0x0
    int m_length;    // 0x4
    int m_capacity;  // 0x8
    int m_grow;      // 0xC
};
// end TODO(header)

// TODO(header): Scrooby::Project / Scrooby::Page / Scrooby::ResourceManagerCallback interfaces
namespace Scrooby {
class Project {
public:
    virtual void vf08();
};
class Page : public virtual Drawable {
public:
    virtual void vf08();
};
class ResourceManagerCallback {
public:
    virtual void vf08();
};
} // namespace Scrooby
// end TODO(header)

// TODO(header): FeProject (scrooby/FeProject.cpp, ctor 0x8010CE20; vtable __vt__9FeProject).
// Layout: FeParent 0x0, FeEntity 0x10, Scrooby::ResourceManagerCallback 0x2C, vbptr to
// Scrooby::Project 0x30, strings from 0x34, ...; size 0x2D0.
class FeProject : public FeParent,
                  public FeEntity,
                  public Scrooby::ResourceManagerCallback,
                  public virtual Scrooby::Project {
public:
    FeProject(const char* fileName); // 0x8010CE20

    void AddPage(FePage* page);                // 0x8010D1CC (meaning guessed)
    void fn_8010D42C(const char* string);
    void fn_8010D450(const char* string);
    void fn_8010D474(const char* string);

    FeGrowString m_unk34; // 0x34
    FeGrowString m_unk44; // 0x44
    FeGrowString m_path;  // 0x54 (directory of the project file; meaning guessed)
};
// end TODO(header)

// TODO(header): FePage (scrooby/FePage.cpp, ctor 0x8010AA6C): an FeOwner with the page resources
// (FeResourceUser at 0x9C); size 0xF8.
class FePage : public virtual Scrooby::Page, public FeOwner, public FeResourceUser {
public:
    FePage(const char* name, FeProject* project); // 0x8010AA6C
    virtual void GetBoundingBoxSize(int& width, int& height);
    virtual void GetBoundingBox(int& x1, int& y1, int& x2, int& y2);

    unsigned char m_padB8[0x1C];
};
// end TODO(header)

// TODO(header): FeScreen (scrooby/FeScreen.h; not included because its FeString stand-in clashes
// with scrooby/FeString.h). Size 0xE0.
class FeScreen : public virtual Scrooby::Screen, public FeOwner {
public:
    FeScreen(const char* name, FeProject* project); // 0x80111A38
    FePage* AddPage(const char* name);              // 0x80111D14
    virtual void GetBoundingBoxSize(int& width, int& height);
    virtual void GetBoundingBox(int& x1, int& y1, int& x2, int& y2);
    virtual void fn_80111E6C();
    virtual Scrooby::Page* GetPage(tUID uid);
    virtual Scrooby::Page* GetPage(const char* name);
    virtual Scrooby::Page* GetPage(int index);
    virtual int GetNumberOfPages();

    FeProject* m_project;           // 0xA0
    unsigned char m_padA4[0x10];    // 0xA4 (file name string)
};
// end TODO(header)

// TODO(header): the Scrooby core objects (fn_80104A3C instance getter)
extern "C" void* fn_80104A3C();
extern "C" void* fn_80105090(void* app);
extern "C" void fn_801051F4(void* app, Scrooby::Project* project);
extern "C" void fn_8011B630(void* loader, const char* path);
// end TODO(header)

namespace Scrooby {

// 0x80105C2C
FeProjectChunkHandler::FeProjectChunkHandler() : tSimpleChunkHandler(0x18000) {
    m_project = 0;
    m_page = 0;
}

// 0x80105C98
// NONMATCHING: stack frame 8 bytes smaller than target (local layout); code otherwise equal
FeGroup* FeProjectChunkHandler::LoadGroup(tChunkFile* file) {
    char name[256];
    file->GetPString(name);
    FeGroup* group = new FeGroup(name);
    file->GetLong();
    file->GetLong();
    while (file->ChunksRemaining()) {
        FeDrawable* child = 0;
        switch (file->BeginChunk()) {
        case 0x18004:
            child = LoadGroup(file);
            break;
        case 0x18006:
            child = LoadSprite(file);
            break;
        case 0x18007:
            child = LoadText(file);
            break;
        case 0x18009:
            child = LoadPolygon(file);
            break;
        case 0x18008:
            child = LoadPure3dObject(file);
            break;
        case 0x18005:
            child = LoadMovie(file);
            break;
        }
        file->EndChunk();
        child->fn_80108280(group);
        group->FeParent::AddChild(child);
    }
    return group;
}

// 0x80105E5C
// NONMATCHING: stack frame/local offsets differ
tEntity* FeProjectChunkHandler::LoadObject(tChunkFile* file, tEntityStore* store) {
    m_project = new FeProject(file->m_stream->m_fileName);
    char name[256] = "";
    file->GetPString(name);
    m_project->SetName(name);
    file->GetLong();
    int width = file->GetLong();
    int height = file->GetLong();
    FeScreenResolution::GetInstance()->SetResolution(width, height);
    char unused[256];
    file->GetPString(unused);
    char string2[256];
    file->GetPString(string2);
    m_project->fn_8010D450(string2);
    char string3[256];
    file->GetPString(string3);
    m_project->fn_8010D474(string3);
    char string4[256];
    file->GetPString(string4);
    m_project->fn_8010D42C(string4);
    FeGrowString path(m_project->m_path.c_str());
    path.Append(string3);
    fn_8011B630(fn_80105090(fn_80104A3C()), path.c_str());
    while (file->ChunksRemaining()) {
        unsigned int id = file->BeginChunk();
        if (id == 0x18001) {
            m_project->AddChild(LoadScreen(file));
        } else if (id == 0x18002) {
            m_project->AddPage(LoadPage(file));
        }
        file->EndChunk();
    }
    fn_801051F4(fn_80104A3C(), m_project);
    m_project = 0;
    return 0;
}

// 0x80106188
// NONMATCHING: stack frame 0x10 smaller; register swap around SetVisible
FeLayer* FeProjectChunkHandler::LoadLayer(tChunkFile* file) {
    char name[256] = "";
    file->GetPString(name);
    FeLayer* layer = new FeLayer(name);
    file->GetLong();
    layer->SetVisible(file->GetLong() != 0);
    file->GetLong();
    file->GetLong();
    while (file->ChunksRemaining()) {
        FeDrawable* child = 0;
        switch (file->BeginChunk()) {
        case 0x18004:
            child = LoadGroup(file);
            break;
        case 0x18006:
            child = LoadSprite(file);
            break;
        case 0x18007:
            child = LoadText(file);
            break;
        case 0x18009:
            child = LoadPolygon(file);
            break;
        case 0x18008:
            child = LoadPure3dObject(file);
            break;
        case 0x18005:
            child = LoadMovie(file);
            break;
        }
        file->EndChunk();
        child->fn_80108280(layer);
        layer->FeParent::AddChild(child);
    }
    return layer;
}

// 0x801063C0
FeDrawable* FeProjectChunkHandler::LoadMovie(tChunkFile* file) {
    return 0;
}

// 0x801063C8
// NONMATCHING: stack frame 0x30 smaller (local buffer layout)
FePage* FeProjectChunkHandler::LoadPage(tChunkFile* file) {
    char name[256] = "";
    file->GetPString(name);
    FePage* page = new FePage(name, m_project);
    m_page = page;
    file->GetLong();
    file->GetLong();
    file->GetLong();
    while (file->ChunksRemaining()) {
        switch (file->BeginChunk()) {
        case 0x18003: {
            FeLayer* layer = LoadLayer(file);
            layer->fn_80108280(page);
            page->FeParent::AddChild(layer);
            break;
        }
        case 0x18100: {
            char imageName[256] = "";
            char imageFile[256] = "";
            file->GetPString(imageName);
            file->GetLong();
            file->GetPString(imageFile);
            m_page->AddImage(imageName, imageFile);
            break;
        }
        case 0x18102: {
            char styleName[256] = "";
            char styleFile[256] = "";
            file->GetPString(styleName);
            file->GetLong();
            file->GetPString(styleFile);
            m_page->AddTextStyle(styleName, styleFile);
            break;
        }
        case 0x18103: {
            char bibleName[256] = "";
            char bibleFile[256] = "";
            file->GetPString(bibleName);
            file->GetLong();
            file->GetPString(bibleFile);
            m_page->AddTextBible(bibleName, bibleFile);
            break;
        }
        case 0x18101: {
            char p3dName[256] = "";
            char p3dFile[256] = "";
            char inventory[256] = "";
            char camera[256] = "";
            char animation[256] = "";
            file->GetPString(p3dName);
            file->GetLong();
            file->GetPString(p3dFile);
            file->GetPString(inventory);
            file->GetPString(camera);
            file->GetPString(animation);
            m_page->AddPure3dFile(p3dName, p3dFile, inventory, animation, camera);
            break;
        }
        }
        file->EndChunk();
    }
    m_page = 0;
    return page;
}

// 0x80106A94
// NONMATCHING: stack frame and register allocation of loop counters differ
FePolygon* FeProjectChunkHandler::LoadPolygon(tChunkFile* file) {
    char name[256] = "";
    file->GetPString(name);
    FePolygon* polygon = new FePolygon(name);
    file->GetLong();
    file->GetLong();
    unsigned int count = file->GetLong();
    polygon->SetNumOfVertices(count);
    unsigned int i;
    for (i = 0; i < count; i++) {
        float x = file->GetFloat();
        float y = file->GetFloat();
        file->GetLong();
        polygon->SetVertexLocationValue(i, x, y);
    }
    for (i = 0; i < count; i++) {
        tColour colour;
        colour.c = file->GetLong();
        polygon->SetVertexColourValue(i, colour.Red(), colour.Green(), colour.Blue());
        polygon->SetVertexAlphaValue(i, colour.Alpha() / 255.0f);
    }
    return polygon;
}

// 0x80106CA8
// NONMATCHING: stack frame/local offsets differ
FePure3dObject* FeProjectChunkHandler::LoadPure3dObject(tChunkFile* file) {
    char name[256] = "";
    file->GetPString(name);
    file->GetLong();
    int x = file->GetLong();
    int y = file->GetLong();
    FePure3dObject* object = new FePure3dObject(name, x, y);
    int width = file->GetLong();
    object->SetBoundingBoxSize(width, file->GetLong());
    int hJustify = file->GetLong();
    object->SetVerticalJustification(file->GetLong());
    object->SetHorizontalJustification(hJustify);
    tColour colour;
    file->GetData(&colour, 4, 1);
    object->fn_80108264(colour);
    file->GetLong();
    file->GetLong();
    char p3dName[256] = "";
    file->GetPString(p3dName);
    object->AddPure3dFile(m_page->GetPure3dFile(p3dName));
    return object;
}

// 0x80106F5C
// NONMATCHING: stack frame 4 bytes smaller (local layout); code otherwise equal
FeScreen* FeProjectChunkHandler::LoadScreen(tChunkFile* file) {
    char name[256] = "";
    file->GetPString(name);
    FeScreen* screen = new FeScreen(name, m_project);
    file->GetLong();
    unsigned int count = file->GetLong();
    while (count != 0) {
        file->GetPString(name);
        screen->AddPage(name);
        count--;
    }
    while (file->ChunksRemaining()) {
        switch (file->BeginChunk()) {
        case 0x18002: {
            FePage* page = LoadPage(file);
            page->fn_80108280(screen);
            screen->FeParent::AddChild(page);
            break;
        }
        }
        file->EndChunk();
    }
    return screen;
}

// 0x80107108
// NONMATCHING: stack frame/local offsets differ
FeSprite* FeProjectChunkHandler::LoadSprite(tChunkFile* file) {
    char name[256] = "";
    file->GetPString(name);
    file->GetLong();
    int x = file->GetLong();
    int y = file->GetLong();
    FeSprite* sprite = new FeSprite(name, x, y);
    int width = file->GetLong();
    sprite->SetBoundingBoxSize(width, file->GetLong());
    int hJustify = file->GetLong();
    sprite->SetVerticalJustification(file->GetLong());
    sprite->SetHorizontalJustification(hJustify);
    tColour colour;
    file->GetData(&colour, 4, 1);
    colour.Set(colour.Green(), colour.Red(), colour.Alpha(), colour.Blue());
    sprite->fn_80108264(colour);
    file->GetLong();
    file->GetLong();
    unsigned int count = file->GetLong();
    for (unsigned int i = 0; i < count; i++) {
        char imageName[256] = "";
        file->GetPString(imageName);
        sprite->AddImage(m_page->GetImage(imageName));
    }
    return sprite;
}

// 0x80107404
// NONMATCHING: stack frame/local offsets differ
FeText* FeProjectChunkHandler::LoadText(tChunkFile* file) {
    char name[256] = "";
    file->GetPString(name);
    file->GetLong();
    int x = file->GetLong();
    int y = file->GetLong();
    FeText* text = new FeText(name, x, y);
    int width = file->GetLong();
    text->SetBoundingBoxSize(width, file->GetLong());
    int hJustify = file->GetLong();
    text->SetVerticalJustification(file->GetLong());
    text->SetHorizontalJustification(hJustify);
    tColour colour;
    file->GetData(&colour, 4, 1);
    text->fn_80108264(colour);
    file->GetLong();
    file->GetLong();
    char styleName[256] = "";
    file->GetPString(styleName);
    FePage* page = m_page;
    text->SetTextStyle(page->GetTextStyle(styleName));
    while (file->ChunksRemaining()) {
        switch (file->BeginChunk()) {
        case 0x1800B: {
            char bibleName[256];
            char key[256];
            file->GetPString(bibleName);
            file->GetPString(key);
            text->AddTextBibleString(page->GetTextBible(bibleName), key);
            break;
        }
        case 0x1800C: {
            char string[256] = "";
            file->GetPString(string);
            text->AddHardCodedString(string);
            break;
        }
        }
        file->EndChunk();
    }
    return text;
}

// 0x80107810
FeProjectChunkHandler::~FeProjectChunkHandler() {
}

} // namespace Scrooby
