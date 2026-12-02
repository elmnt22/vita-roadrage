// UNIT-NOTE: the tIPUHandler TU: .text 0x8015099C-0x80150CD8, .data 0x8024F10C-0x8024F1D8, .sdata
// "ipu".
#include "pure3d/tIPUHandler.h"

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);

// TODO(header): tFile slots 0x10 / 0x14 return the stream size / position (tFile.h declares them
// as void vf10/vf14). Stand-in with the same vtable layout, used through a cast.
class tIPUFile {
public:
    virtual ~tIPUFile();
    virtual void vf0C();
    virtual int GetSize();                                         // 0x10
    virtual int GetPosition();                                     // 0x14
    virtual void vf18();
    virtual void vf1C();
    virtual unsigned char GetUChar();                              // 0x20
    virtual unsigned short GetUWord();                             // 0x24
    virtual long GetLong();                                        // 0x28
    virtual void vf2C();
    virtual void GetData(void* buf, unsigned int count, int size); // 0x30
};
// end TODO(header)

// The 16-byte IPU file header (copied in front of the payload).
struct IPUHeader {
    long m_magic;          // 0x0
    long m_size;           // 0x4
    short m_width;         // 0x8
    short m_height;        // 0xA
    long m_frames;         // 0xC
};

// 0x8015099C
static bool LoadIPU(tIPUFile* file, tImageHandler::Builder* builder, int size) {
    file->GetPosition();
    IPUHeader header;
    header.m_magic = file->GetLong();
    header.m_size = file->GetLong();
    header.m_width = file->GetUWord();
    header.m_height = file->GetUWord();
    header.m_frames = file->GetLong();
    builder->vf08(header.m_width, header.m_height, 32, 0, 0);
    int length = file->GetSize() - file->GetPosition();
    if (size != -1) {
        length = size;
    }
    char* data = new char[length + 100];
    if (!data) {
        return false;
    }
    memcpy(data, &header, sizeof(header));
    file->GetData(data + sizeof(header), length - sizeof(header), 1);
    builder->vf20(0, data, length);
    builder->vf30();
    return true;
}

// 0x80150B50
tIPUHandler::tIPUHandler() {}

// 0x80150B8C
int tIPUHandler::vf14() {
    return 1;
}

// 0x80150B94
bool tIPUHandler::CheckFormat(int format) {
    return format == 4;
}

// 0x80150BA4
bool tIPUHandler::LoadImage(tFile* file, Builder* builder) {
    builder->vf2C(9);
    int size = builder->vf28();
    builder->vf24(-1);
    return LoadIPU((tIPUFile*)file, builder, size);
}

// 0x80150C3C
int tIPUHandler::vf28() {
    return 0;
}

// @rename 0x80150C44 __dt__11tIPUHandlerFv
// @rename 0x80150CC8 GetExtension__11tIPUHandlerFv
// @rename 0x80150CD0 vf18__11tIPUHandlerFv
