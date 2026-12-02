// The FeTextBibleTable TU (the per-language XLAT string table): .text 0x8011513C-0x80115628,
// .data 0x8024A318-0x8024A348, .sdata 0x802A4A00-0x802A4A10, .rodata 0x80200690.
#include "scrooby/FeResourceTextBible.h"

extern "C" unsigned long strlen(const char* s);

// TODO(header): FeString (scrooby/FeString.h) member at 0x8011D734: set from a UTF-16 string
extern "C" void fn_8011D734(FeString* string, const void* text, int length);
// end TODO(header)

// From a shared Scrooby header (the same pair follows the FeEntity vtable); kept by being extern.
extern const char FeTextBibleTable_sTextBibleString[] = "textbiblestring";
extern const char FeTextBibleTable_sHardCodedString[] = "hardcodedstring";

static const char sLanguageLetters[] = "EFGUDNISRJ";
static char sSuffix[] = "x";
static char sMagic[] = "XLAT";

static inline unsigned int ReadLE32(const unsigned char* p, int offset) {
    unsigned int value = (p[offset + 3] << 8) + p[offset + 2];
    value <<= 8;
    value += p[offset + 1];
    value <<= 8;
    value += p[offset];
    return value;
}

static inline unsigned int Hash(const char* key, unsigned int size) {
    unsigned int hash = 0;
    while (*key != 0) {
        hash = (*key + (hash << 6)) % size;
        key++;
    }
    return hash;
}

// 0x8011513C
void FeTextBibleTable::fn_8011513C() {}

// 0x80115140
unsigned int FeTextBibleTable::Find(const char* key) {
    return Hash(key, ReadLE32(m_buffers[m_current], 4));
}

// 0x801151AC
bool FeTextBibleTable::IsLoaded() {
    if (m_buffers[m_current] == 0) {
        return false;
    }
    return true;
}

// 0x801151D4
const char* FeTextBibleTable::GetSuffix() {
    sSuffix[0] = sLanguageLetters[m_language];
    return sSuffix;
}

// 0x801151F4
// NONMATCHING: the frame is 0x28 vs 0x30, and the li of the magic is scheduled after the addi of the data; logic identical
int FeTextBibleTable::SetBuffer(void* buffer) {
    if (buffer != 0) {
        const char* data = (const char*)buffer;
        const char* magic = sMagic;
        int match = true;
        int i;
        for (i = 0; i < (int)strlen(sMagic); i++, data++, magic++) {
            if (*magic != *data) {
                match = false;
            }
        }
        if (match) {
            m_buffers[0] = (unsigned char*)buffer;
        }
        Swap();
        return 0;
    }
    return -1;
}

// 0x80115290
void FeTextBibleTable::SetLanguage(int language) {
    m_language = language;
}

// 0x80115298
// NONMATCHING: register allocation and FeString temp slots (0x24/0x1C vs 0x28/0x20); logic identical
FeString FeTextBibleTable::GetString(unsigned int hash) {
    int start = m_current;
    do {
        unsigned char* buffer = m_buffers[m_current];
        if (buffer != 0) {
            unsigned int count = ReadLE32(buffer, 8);
            Entry* entries = (Entry*)(buffer + 0xC);
            unsigned int high = count - 1;
            unsigned int low = 0;
            unsigned int mid = high >> 1;
            bool found = false;
            int index = -1;
            if (hash == entries[high].m_hash) {
                index = high;
                found = true;
            } else if (hash == entries[0].m_hash) {
                found = true;
                index = 0;
            }
            while (!found && high - low > 1) {
                unsigned int value = entries[mid].m_hash;
                if (value > hash) {
                    high = mid;
                }
                if (value < hash) {
                    low = mid;
                }
                if (value == hash) {
                    found = true;
                    index = mid;
                }
                mid = (high + low) >> 1;
            }
            if (found) {
                const unsigned char* text = m_buffers[m_current] + entries[index].m_offset;
                FeString s;
                fn_8011D734(&s, text, -1);
                return s;
            }
        }
        m_current = (m_current + 1) % 4;
    } while (m_current != start);
    FeString s;
    s = " -NO TRANS-";
    return s;
}

static inline unsigned int Swap32(unsigned int x) {
    unsigned int value = ((x & 0xFF) << 8) | ((x >> 8) & 0xFF);
    value <<= 8;
    value |= (x >> 16) & 0xFF;
    value <<= 8;
    value |= x >> 24;
    return value;
}

static inline void WriteLE32(unsigned char* p, int offset, unsigned int value) {
    p[offset] = value;
    p[offset + 1] = value >> 8;
    p[offset + 2] = value >> 16;
    p[offset + 3] = value >> 24;
}

// 0x80115448
// NONMATCHING: register allocation and the scheduling of the byte stores; logic identical
void FeTextBibleTable::Swap() {
    unsigned char* buffer = m_buffers[m_current];
    Entry* entries = (Entry*)(buffer + 0xC);
    if (entries == 0) {
        return;
    }
    unsigned int count = Swap32(ReadLE32(buffer, 8));
    WriteLE32(buffer, 8, count);
    buffer = m_buffers[m_current];
    WriteLE32(buffer, 4, Swap32(ReadLE32(buffer, 4)));
    for (unsigned int i = 0; i < count; i++) {
        entries[i].m_hash = Swap32(entries[i].m_hash);
        entries[i].m_offset = Swap32(entries[i].m_offset);
    }
    m_swapped = true;
}

// 0x801155B8
FeTextBibleTable::FeTextBibleTable() {
    m_language = 0;
    m_current = 0;
    m_swapped = false;
    for (int i = 0; i < 4; i++) {
        m_buffers[i] = 0;
    }
}

// 0x801155E8
FeTextBibleTable::~FeTextBibleTable() {}
