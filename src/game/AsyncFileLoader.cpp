// UNIT-NOTE: this provisional unit (0x8011C350-0x8011E240) holds the Scrooby utility code, several
// small TUs in a row (boundaries from the 8-byte aligned .sdata starts and from which calls are
// inlined), followed by the start of the XML TU:
//   0x8011C350-0x8011C50C FeTextStyle      .data 0x8024B440-0x8024B470 .sdata 0x802A4C98-0x802A4CE0
//                                          .sdata2 0x802AB550-0x802AB558
//   0x8011C50C-0x8011C5D0 Scrooby::App     .data 0x8024B470-0x8024B4C8 .sdata 0x802A4CE0-0x802A4CE8
//                                          .sbss 0x802A9818
//   0x8011C5D0-0x8011C720 UnicodeChar      (no data; its calls are not inlined by FeString)
//   0x8011C720-0x8011D2F0 FeStringBuffer   .sdata 0x802A4CE8-0x802A4CF0 ("")
//   0x8011D2F0-0x8011D890 FeString + the case-insensitive strcmp 0x8011D7F8 (no data)
//   0x8011D890-0x8011DD8C AsyncFileLoader  .data 0x8024B4C8-0x8024B680 .sdata 0x802A4CF0-0x802A4D18
//                                          .rodata 0x80200EC0-0x80200FC0
//   0x8011DD8C-0x8011DD98 debug output stubs .sdata 0x802A4D18-0x802A4D20 (debug flag)
//   0x8011DD98-0x8011DE4C justification names .sdata 0x802A4D20-0x802A4D48 .sdata2 0x802AB558-0x802AB570
//   0x8011DE4C-0x8011DF58 FeAllocatesMemory allocators .sdata 0x802A4D48-0x802A4D50 (heap ids)
//                                          .bss 0x8029A9C8-0x8029A9F0 (bytes per heap)
//   0x8011DF58-0x8011F438 the XML TUs (src/game/XMLNode.cpp, included first so that its code
//                                          sees only declarations of the code above).
// The adjustor thunks that used to start this unit (0x8011C330-0x8011C350) belong to
// scrooby/FeResourceManager.cpp.
// All of these are built optimised for size like the scrooby/ TUs (stmw/lmw for two saved
// registers): `#pragma optimize_for_size on`.
#pragma optimize_for_size on

// Pairing for the included code:

#include "scrooby/FeStringBuffer.h"
#include "scrooby/FeString.h"
#include "scrooby/UnicodeChar.h"
#include "scrooby/AsyncFileLoader.h"
#include "scrooby/FeTextStyle.h"
#include "scrooby/XMLTree.h"
#include "scrooby/App.h"

// TODO(header): MSL C
extern "C" unsigned long strlen(const char* s);
extern "C" char* strcpy(char* dst, const char* src);
extern "C" char* strcat(char* dst, const char* src);
extern "C" int strcmp(const char* a, const char* b);
extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" int sprintf(char* buf, const char* fmt, ...);
extern "C" char* fn_80100A78(const char* s, const char* find);          // strstr
extern "C" char* fn_80100E74(char* dst, const char* src, unsigned long n); // strncpy
extern "C" unsigned char lbl_801FE6F8[256];                             // __upper_map
inline int msl_toupper(int c) {
    return c == -1 ? -1 : lbl_801FE6F8[(unsigned char)c];
}
// end TODO(header)

// TODO(header): FeApp / FeResourceManager (only what the text style needs; FeResourceManager.h
// can't be included next to scrooby/rVector.h, see there)
class FeApp : public Scrooby::App {};
class FeResourceManager {
public:
    int AddFont(const FeStringBuffer& name, int size); // 0x80117FA0
};
extern "C" FeApp* fn_80104A3C();                         // FeApp::GetInstance (creates it)
extern "C" void fn_80104AD8();                           // FeApp::DeleteInstance
extern "C" FeResourceManager* fn_80105090(FeApp* app);   // FeApp::GetResourceManager
// end TODO(header)

// TODO(header): radcore radFileOpen / radLoadCementLibrary
class IRadCementLibrary {
public:
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void WaitForCompletion() = 0; // +0x24
    virtual void vf28() = 0;
    virtual bool IsOpen() = 0;            // +0x2C
};
extern "C" void fn_801DA96C(IRadFile** file, const char* name, int, int, int, int, int, int);
extern "C" void fn_801DA9AC(IRadCementLibrary** library, const char* name, int, int, int);
// end TODO(header)

// Scrooby heaps and debug output (defined further down, in their own TUs).
extern "C" int lbl_802A4D48;
extern "C" int lbl_802A4D4C;
extern "C" bool lbl_802A4D18;
extern "C" void fn_8011DD8C(const char* message);
extern "C" void fn_8011DD90(bool condition, const char* message);

// ---------------------------------------------------------------------------------------------
// FeTextStyle TU

// @rename 0x8011C350 __ct__11FeTextStyleFPci
FeTextStyle::FeTextStyle(char* data, int size) {
    XMLTree tree;
    int unused1;
    tree.Parse(data, size, "TextStyle");
    tree.Find("Font");
    FeStringBuffer fontName;
    int unused2;
    tree.GetAttribute("data", fontName);
    tree.Find("size");
    int pointSize;
    tree.GetAttribute("value", pointSize);
    m_size = pointSize;
    m_font = fn_80105090(fn_80104A3C())->AddFont(fontName, pointSize);
    tree.Find("Colour");
    int red;
    int green;
    int blue;
    int alpha;
    int unused3[5];
    tree.GetAttribute("red", red);
    tree.GetAttribute("green", green);
    tree.GetAttribute("blue", blue);
    tree.GetAttribute("alpha", alpha);
    m_colour.c = (alpha << 24) | ((red << 16) | (blue | (green << 8)));
}

// @rename 0x8011C4B0 __dt__11FeTextStyleFv
FeTextStyle::~FeTextStyle() {}

// @rename 0x8011C4F0 GetSize__11FeTextStyleFv
float FeTextStyle::GetSize() {
    return m_size;
}

// @rename 0x8011C4F8 GetColour__11FeTextStyleFv
tColour FeTextStyle::GetColour() {
    return m_colour;
}

// @rename 0x8011C504 GetFont__11FeTextStyleFv
int FeTextStyle::GetFont() {
    return m_font;
}

// ---------------------------------------------------------------------------------------------
// Scrooby::App TU

namespace Scrooby {

static App* sInstance;

// @rename 0x8011C50C __ct__Q27Scrooby3AppFv
App::App() {}

// @rename 0x8011C51C __dt__Q27Scrooby3AppFv
App::~App() {}

// @rename 0x8011C568 GetInstance__Q27Scrooby3AppFv
App* App::GetInstance() {
    if (sInstance == 0) {
        sInstance = fn_80104A3C();
    }
    return sInstance;
}

// @rename 0x8011C59C DeleteInstance__Q27Scrooby3AppFv
void App::DeleteInstance() {
    if (sInstance != 0) {
        fn_80104AD8();
        sInstance = 0;
    }
}

} // namespace Scrooby

// ---------------------------------------------------------------------------------------------
// UnicodeChar TU (its own TU: FeString calls these out of line)

#pragma auto_inline off

// @rename 0x8011C5D0 __ct__11UnicodeCharFv
UnicodeChar::UnicodeChar() {
    m_high = 0;
    m_low = 0;
}

// @rename 0x8011C5E0 __ct__11UnicodeCharFUcUc
UnicodeChar::UnicodeChar(unsigned char low, unsigned char high) {
    m_high = high;
    m_low = low;
}

// @rename 0x8011C5EC __ct__11UnicodeCharFi
UnicodeChar::UnicodeChar(int c) {
    m_high = (c >> 8) & 0xFF;
    m_low = c;
}

// @rename 0x8011C5FC __as__11UnicodeCharFRC11UnicodeChar
UnicodeChar& UnicodeChar::operator=(const UnicodeChar& other) {
    m_high = other.m_high;
    m_low = other.m_low;
    return *this;
}

// @rename 0x8011C610 __eq__11UnicodeCharCFRC11UnicodeChar
bool UnicodeChar::operator==(const UnicodeChar& other) const {
    if (*this < other) {
        return false;
    }
    if (other < *this) {
        return false;
    }
    return true;
}

// @rename 0x8011C670 __ne__11UnicodeCharCFRC11UnicodeChar
bool UnicodeChar::operator!=(const UnicodeChar& other) const {
    // operator== inlined (this TU is compiled under auto_inline off here so that the FeString
    // code that follows in this file does not inline the UnicodeChar calls).
    bool equal;
    if (*this < other) {
        equal = false;
    } else if (other < *this) {
        equal = false;
    } else {
        equal = true;
    }
    return !equal;
}

// @rename 0x8011C6DC __lt__11UnicodeCharCFRC11UnicodeChar
bool UnicodeChar::operator<(const UnicodeChar& other) const {
    if (m_low < other.m_low) {
        return true;
    }
    if (m_low > other.m_low) {
        return false;
    }
    if (m_high < other.m_high) {
        return true;
    }
    return false;
}

#pragma auto_inline reset

// ---------------------------------------------------------------------------------------------
// FeStringBuffer TU

// @rename 0x8011C720 __ct__14FeStringBufferFv
FeStringBuffer::FeStringBuffer() : m_length(0), m_grow(16) {
    m_capacity = m_grow;
    m_buffer = (char*)fn_8011DE6C(lbl_802A4D4C, m_capacity);
    strcpy(m_buffer, "");
}

// @rename 0x8011C780 __dt__14FeStringBufferFv
FeStringBuffer::~FeStringBuffer() {
    delete[] m_buffer;
}

// @rename 0x8011C7CC __ct__14FeStringBufferFPCc
FeStringBuffer::FeStringBuffer(const char* str) : m_grow(16) {
    if (str) {
        m_length = strlen(str);
        m_capacity = m_length + 1;
        m_buffer = (char*)fn_8011DE6C(lbl_802A4D4C, m_capacity);
        strcpy(m_buffer, str);
    } else {
        m_buffer = 0;
        m_length = 0;
        m_capacity = 0;
    }
}

// @rename 0x8011C850 __ct__14FeStringBufferFRC14FeStringBuffer
FeStringBuffer::FeStringBuffer(const FeStringBuffer& other) {
    m_grow = other.m_grow;
    m_length = other.m_length;
    m_capacity = other.m_capacity;
    m_buffer = (char*)fn_8011DE6C(lbl_802A4D4C, m_capacity);
    strcpy(m_buffer, other.m_buffer);
}

// @rename 0x8011C8B4 __as__14FeStringBufferFRC14FeStringBuffer
FeStringBuffer& FeStringBuffer::operator=(const FeStringBuffer& other) {
    if (this != &other) {
        char* buffer = (char*)fn_8011DE6C(lbl_802A4D4C, other.m_capacity);
        fn_8011DE4C(m_buffer);
        m_buffer = buffer;
        m_grow = other.m_grow;
        m_length = other.m_length;
        m_capacity = other.m_capacity;
        strcpy(m_buffer, other.m_buffer);
    }
    return *this;
}

// @rename 0x8011C92C __as__14FeStringBufferFPCc
FeStringBuffer& FeStringBuffer::operator=(const char* str) {
    if (str) {
        m_length = strlen(str);
        Grow(m_length);
        strcpy(m_buffer, str);
    } else {
        m_length = 0;
        Grow(m_length);
        m_buffer[0] = 0;
    }
    return *this;
}

// @rename 0x8011C9A4 Grow__14FeStringBufferFUi
void FeStringBuffer::Grow(unsigned int length) {
    if (m_capacity <= length) {
        m_capacity = length + 1;
        if (m_capacity < m_grow) {
            m_capacity = m_grow;
        }
        char* buffer = (char*)fn_8011DE6C(lbl_802A4D4C, m_capacity);
        if (m_buffer) {
            strcpy(buffer, m_buffer);
            delete[] m_buffer;
            m_buffer = 0;
        }
        m_buffer = buffer;
    }
}

// @rename 0x8011CA2C __apl__14FeStringBufferFRC14FeStringBuffer
FeStringBuffer& FeStringBuffer::operator+=(const FeStringBuffer& other) {
    m_length += other.m_length;
    Grow(m_length);
    strcat(m_buffer, other.m_buffer);
    return *this;
}

// @rename 0x8011CADC Append__14FeStringBufferFPCc
FeStringBuffer& FeStringBuffer::Append(const char* str) {
    if (str) {
        m_length += strlen(str);
        Grow(m_length);
        strcat(m_buffer, str);
    }
    return *this;
}

// @rename 0x8011CB94 __apl__14FeStringBufferFc
FeStringBuffer& FeStringBuffer::operator+=(char c) {
    m_length++;
    Grow(m_length);
    m_buffer[m_length - 1] = c;
    m_buffer[m_length] = 0;
    return *this;
}

// @rename 0x8011CC54 __eq__14FeStringBufferCFRC14FeStringBuffer
bool FeStringBuffer::operator==(const FeStringBuffer& other) const {
    if (m_length == other.m_length) {
        return strcmp(m_buffer, other.m_buffer) == 0;
    }
    return false;
}

// @rename 0x8011CCA0 __eq__14FeStringBufferCFPCc
bool FeStringBuffer::operator==(const char* str) const {
    if (str) {
        return strcmp(m_buffer, str) == 0;
    }
    return false;
}

// @rename 0x8011CCE0 __ne__14FeStringBufferCFPCc
bool FeStringBuffer::operator!=(const char* str) const {
    return !(*this == str);
}

// @rename 0x8011CD2C At__14FeStringBufferCFi
char* FeStringBuffer::At(int index) const {
    return m_buffer + index;
}

// @rename 0x8011CD38 Length__14FeStringBufferCFv
int FeStringBuffer::Length() const {
    return m_length;
}

// @rename 0x8011CD40 Reserve__14FeStringBufferFUi
void FeStringBuffer::Reserve(unsigned int length) {
    if (m_capacity <= length) {
        m_capacity = length + 1;
        if (m_capacity < m_grow) {
            m_capacity = m_grow;
        }
        char* buffer = (char*)fn_8011DE6C(lbl_802A4D4C, m_capacity);
        if (m_buffer) {
            strcpy(buffer, m_buffer);
            delete[] m_buffer;
            m_buffer = 0;
        }
        m_buffer = buffer;
    }
}

// @rename 0x8011CDC8 GetBuffer__14FeStringBufferFv
char* FeStringBuffer::GetBuffer() {
    return m_buffer;
}

// @rename 0x8011CDD0 c_str__14FeStringBufferCFv
const char* FeStringBuffer::c_str() const {
    return m_buffer;
}

// @rename 0x8011CDD8 SubString__14FeStringBufferCFii
FeStringBuffer FeStringBuffer::SubString(int start, int length) const {
    char* text = (char*)fn_8011DE6C(lbl_802A4D4C, length + 1);
    fn_80100E74(text, m_buffer + start, length);
    text[length] = 0;
    FeStringBuffer result(text);
    delete[] text;
    return result;
}

// NONMATCHING: 94%: the loop variable gets a different register/stack slot.
// @rename 0x8011CECC Token__14FeStringBufferFc
FeStringBuffer FeStringBuffer::Token(char delimiter) {
    unsigned int pos = 0;
    while (pos < m_length && delimiter != m_buffer[pos]) {
        pos++;
    }
    FeStringBuffer token = SubString(0, pos);
    int rest = m_length - (pos + 1);
    if (rest > 0) {
        *this = SubString(pos + 1, rest);
    } else {
        *this = "";
    }
    return token;
}

// @rename 0x8011D050 Contains__14FeStringBufferCFc
bool FeStringBuffer::Contains(char c) const {
    for (int i = 0; i < Length(); i++) {
        if (c == m_buffer[i]) {
            return true;
        }
    }
    return false;
}

// @rename 0x8011D094 EqualsNoCase__14FeStringBufferCFPCc
bool FeStringBuffer::EqualsNoCase(const char* str) const {
    if (m_length == strlen(str)) {
        return fn_8011D7F8(m_buffer, str) == 0;
    }
    return false;
}

// NONMATCHING: 98%: the target keeps a null check after constructing `result` and has an 8-byte larger frame.
// @rename 0x8011D0F4 Replace__14FeStringBufferFRC14FeStringBufferRC14FeStringBuffer
void FeStringBuffer::Replace(const FeStringBuffer& from, const FeStringBuffer& to) {
    if (from.Length() > Length()) {
        return;
    }
    char* start = m_buffer;
    char* found = fn_80100A78(start, from.m_buffer);
    if (found == 0) {
        return;
    }
    FeStringBuffer result("");
    do {
        *found = 0;
        result.Append(start);
        result += to;
        start = found + from.m_length;
        found = fn_80100A78(start, from.m_buffer);
    } while (found != 0);
    result.Append(start);
    *this = result;
}

// @rename 0x8011D298 ToUpper__14FeStringBufferFv
void FeStringBuffer::ToUpper() {
    for (int i = 0; i < Length(); i++) {
        char* c = m_buffer + i;
        *c = msl_toupper(*c);
    }
}

// ---------------------------------------------------------------------------------------------
// FeString TU

// @rename 0x8011D2F0 __ct__8FeStringFv
FeString::FeString() {
    m_data = 0;
    m_capacity = 0;
}

// @rename 0x8011D300 __ct__8FeStringFRC8FeString
FeString::FeString(const FeString& other) {
    m_data = 0;
    if (this != &other) {
        *this = other;
    }
}

// @rename 0x8011D344 __dt__8FeStringFv
FeString::~FeString() {
    fn_8011DE4C(m_data);
    m_data = 0;
}

// @rename 0x8011D398 __as__8FeStringFRC8FeString
FeString& FeString::operator=(const FeString& other) {
    if (&other == this) {
        return *this;
    }
    int length = other.m_capacity;
    Clear();
    if (length > 0) {
        m_data = (UnicodeChar*)fn_8011DE6C(lbl_802A4D4C, length * 2);
        memset(m_data, 0, length * 2);
        m_capacity = length;
        if (other.m_data) {
            for (int i = 0; i < length; i++) {
                m_data[i] = other.m_data[i];
                if (other.m_data[i] == UnicodeChar(0)) {
                    break;
                }
            }
        }
    }
    return *this;
}

// @rename 0x8011D474 Append__8FeStringFRC11UnicodeChar
void FeString::Append(const UnicodeChar& c) {
    int unused[2]; // stack padding
    int length = Length();
    int capacity = m_capacity;
    int needed = (length + 2) * 2;
    if (capacity < needed) {
        int size = (needed + 1) * 2;
        UnicodeChar* data = (UnicodeChar*)fn_8011DE6C(lbl_802A4D4C, size);
        memset(data, 0, size);
        memcpy(data, m_data, length * 2);
        data[length] = c;
        data[length + 1] = UnicodeChar(0);
        fn_8011DE4C(m_data);
        m_data = 0;
        m_data = data;
        m_capacity = capacity * 2 + 4;
    } else {
        m_data[length] = c;
        m_data[length + 1] = UnicodeChar(0);
    }
}

// @rename 0x8011D57C Clear__8FeStringFv
void FeString::Clear() {
    fn_8011DE4C(m_data);
    m_data = 0;
}

// @rename 0x8011D5B4 c_str__8FeStringCFv
const char* FeString::c_str() const {
    return (const char*)m_data;
}

// @rename 0x8011D5BC Length__8FeStringCFv
int FeString::Length() const {
    if (m_data == 0) {
        return 0;
    }
    int i = 0;
    while (m_data[i] != UnicodeChar(0)) {
        i++;
    }
    return i;
}

inline UnicodeChar ToUnicode(char c) {
    return UnicodeChar((unsigned char)c);
}

// @rename 0x8011D634 Set__8FeStringFPCci
void FeString::Set(const char* string, int length) {
    UnicodeChar unused;
    int pad; // stack padding
    Clear();
    int count;
    if (length == -1) {
        count = strlen(string);
    } else {
        count = length;
    }
    m_data = (UnicodeChar*)fn_8011DE6C(lbl_802A4D4C, (count + 1) * 2);
    memset(m_data, 0, (count + 1) * 2);
    m_capacity = count + 1;
    for (int i = 0; i < count; i++) {
        UnicodeChar ch = ToUnicode(string[i]);
        m_data[i] = ch;
    }
    m_data[count] = UnicodeChar(0);
}

// @rename 0x8011D734 SetUnicode__8FeStringFPCci
void FeString::SetUnicode(const char* text, int size) {
    Clear();
    if (size == -1) {
        for (const short* p = (const short*)text; *p != 0; p++) {
            Append(UnicodeChar(*p));
        }
        Append(UnicodeChar(0));
    } else {
        for (int i = 0; i < size; i += 2) {
            UnicodeChar c(text[i + 1], text[i]);
            Append(c);
        }
    }
}

// NONMATCHING: 99%: two registers are swapped.
// @rename 0x8011D7F8 fn_8011D7F8
extern "C" int fn_8011D7F8(const char* a, const char* b) {
    for (; *a != 0 && *b != 0; a++, b++) {
        char ca = msl_toupper(*a);
        char cb = msl_toupper(*b);
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------------------------
// AsyncFileLoader TU

static bool IsValidFileName(const char* filename);

// @rename 0x8011D890 __ct__15AsyncFileLoaderFv
AsyncFileLoader::AsyncFileLoader()
    : m_refCount(1), m_buffer(0), m_bufferSize(0), m_callback(0), m_busy(false) {}

// @rename 0x8011D8D4 __dt__15AsyncFileLoaderFv
AsyncFileLoader::~AsyncFileLoader() {
    if (m_refCount != 0) {
        m_refCount = 0;
    }
    fn_8011DE4C(m_buffer);
    m_buffer = 0;
}

// NONMATCHING: 97%: register allocation and instruction order.
// @rename 0x8011D948 LoadFile__15AsyncFileLoaderFPCcP23AsyncFileLoaderCallbackPcUi
void AsyncFileLoader::LoadFile(const char* filename, AsyncFileLoaderCallback* callback, char* buffer,
                               unsigned int bufferSize) {
    if (lbl_802A4D18) {
        fn_8011DD8C("AsyncFileLoader::LoadFile( ");
        fn_8011DD8C(filename);
        fn_8011DD8C(" )\n");
    }
    if (!IsValidFileName(filename)) {
        char message[256] = "";
        sprintf(message, "NON 8.3 file on PS2 \"%s\"\n", filename);
        fn_8011DD90(true, message);
    }
    if (m_busy) {
        fn_8011DD90(false, "AsyncFileLoader::Still busy loading a file. Request was ignored!\n");
        return;
    }
    m_busy = true;
    m_callback = callback;
    m_buffer = buffer;
    m_bufferSize = bufferSize;
    fn_801DA96C(&m_file, filename, 0, 0, 1, 0, lbl_802A4D48, 0);
    m_file->AddCompletionCallback(this, 0);
}

// @rename 0x8011DA78 OnFileOperationsComplete__15AsyncFileLoaderFPv
void AsyncFileLoader::OnFileOperationsComplete(void* userData) {
    if (userData == 0) {
        m_size = m_file->GetSize();
        if (m_buffer != 0 && m_bufferSize < m_size) {
            m_busy = false;
            m_file->Release();
            m_callback->OnLoadComplete(0, 0);
        } else {
            if (m_buffer == 0) {
                m_buffer = (char*)fn_8011DE6C(lbl_802A4D48, m_size + 10);
                memset(m_buffer, 0, m_size + 10);
            }
            m_file->ReadAsync(m_buffer, m_size);
            m_file->AddCompletionCallback(this, (void*)1);
        }
    } else {
        m_file->Release();
        m_busy = false;
        char* buffer = m_buffer;
        m_buffer = 0;
        m_bufferSize = 0;
        m_callback->OnLoadComplete(m_size, buffer);
    }
}

// NONMATCHING: 96%: the target narrows the IsOpen() bool (clrlwi r3,r3,24) before passing it to fn_8011DD90.
// @rename 0x8011DBC4 LoadCementLibrary__15AsyncFileLoaderFPCc
void AsyncFileLoader::LoadCementLibrary(const char* filename) {
    IRadCementLibrary* library = 0;
    fn_801DA9AC(&library, filename, 0, 0, 0);
    fn_8011DD90(false, "SCROOBY is not actually registering the cement library asynchronously\n");
    library->WaitForCompletion();
    fn_8011DD90(library->IsOpen(), "SCROOBY could not find the cement file - proceeding from disk\n");
}

// @rename 0x8011DC44 AddRef__15AsyncFileLoaderFv
void AsyncFileLoader::AddRef() {
    m_refCount++;
}

// @rename 0x8011DC54 Release__15AsyncFileLoaderFv
void AsyncFileLoader::Release() {
    m_refCount--;
    if (m_refCount == 0) {
        delete this;
    }
}

// NONMATCHING: 96%: register allocation and the order of the pointer increment.
// @rename 0x8011DCA4 IsValidFileName__FPCc
static bool IsValidFileName(const char* filename) {
    bool extension = false;
    int length = strlen(filename);
    int count = 0;
    for (int i = 0; i < length; i++, filename++) {
        char c = *filename;
        if (c == '/' || c == '\\') {
            if (count > 11) {
                return false;
            }
            extension = false;
            count = 0;
        } else if (c == '.') {
            extension = true;
            if (count > 8) {
                return false;
            }
            count = 0;
        } else if (c == ' ') {
            return false;
        } else {
            count++;
        }
    }
    if (extension == true) {
        if (count > 3) {
            return false;
        }
    } else if (count > 8) {
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------------------------------
// Debug output TU (empty in this build)

extern "C" bool lbl_802A4D18 = true;

// @rename 0x8011DD8C fn_8011DD8C
extern "C" void fn_8011DD8C(const char* message) {}

// @rename 0x8011DD90 fn_8011DD90
extern "C" void fn_8011DD90(bool condition, const char* message) {}

// @rename 0x8011DD94 fn_8011DD94
extern "C" void fn_8011DD94(const char* message) {}

// ---------------------------------------------------------------------------------------------
// Justification names TU

// (its own TU: the case-insensitive compare is called, not inlined)
#pragma dont_inline on

const char* const JUSTIFY_LEFT = "left";
const char* const JUSTIFY_RIGHT = "right";
const char* const JUSTIFY_TOP = "top";
const char* const JUSTIFY_BOTTOM = "bottom";
const char* const JUSTIFY_CENTRE = "centre";

// @rename 0x8011DD98 fn_8011DD98
extern "C" int fn_8011DD98(const char* justification) {
    if (fn_8011D7F8(justification, JUSTIFY_LEFT) == 0) {
        return 0;
    }
    if (fn_8011D7F8(justification, JUSTIFY_RIGHT) == 0) {
        return 1;
    }
    if (fn_8011D7F8(justification, JUSTIFY_TOP) == 0) {
        return 2;
    }
    if (fn_8011D7F8(justification, JUSTIFY_BOTTOM) == 0) {
        return 3;
    }
    if (fn_8011D7F8(justification, JUSTIFY_CENTRE) == 0) {
        return 4;
    }
    return 0;
}

#pragma dont_inline reset

// ---------------------------------------------------------------------------------------------
// FeAllocatesMemory allocators TU

extern "C" int lbl_802A4D48 = 0x15;
extern "C" int lbl_802A4D4C = 0x16;
static unsigned int sAllocated[10];

// @rename 0x8011DE4C fn_8011DE4C
extern "C" void fn_8011DE4C(void* p) {
    delete[] (char*)p;
}

// @rename 0x8011DE6C fn_8011DE6C
extern "C" void* fn_8011DE6C(int heap, unsigned int size) {
    sAllocated[heap] += size;
    return new char[size];
}

// @rename 0x8011DEAC __nw__17FeAllocatesMemoryFUl
void* FeAllocatesMemory::operator new(size_t size) {
    sAllocated[2] += size;
    return new char[size];
}

// @rename 0x8011DEE0 fn_8011DEE0
extern "C" void* fn_8011DEE0(size_t size, int heap) {
    sAllocated[heap] += size;
    return new char[size];
}

// @rename 0x8011DF1C fn_8011DF1C
extern "C" void* fn_8011DF1C(size_t size, int heap) {
    sAllocated[heap] += size;
    return new char[size];
}
