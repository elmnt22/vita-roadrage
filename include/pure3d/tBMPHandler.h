#ifndef PURE3D_TBMPHANDLER_H
#define PURE3D_TBMPHANDLER_H

// pure3d tBMPHandler: the image handler for Windows ".bmp" files (1/4/8/24 bpp accepted, 4/8/24
// actually decoded, no compression). TU .text 0x80140F64-0x80141AF4 (head of the provisional unit
// pure3d/tCamera.cpp), .data 0x8024DD20-0x8024DE40 (message, RTTI glue, vtable 0x8024DDEC),
// .sdata "bmp" 0x802A5600.
#include "pure3d/tRefCounted.h"
#include "pure3d/tFile.h"

// TODO(header): pure3d tFileHandler / tImageHandler / tImageHandler::Builder (image handler TU,
// tImageHandler ctor 0x8014F7B8, vtable 0x8024ED4C). pure3d/tIPUHandler.h and game/SimpleLoad.h
// carry other unguarded stand-ins of the same classes; don't include them together with this one.
#ifndef PURE3D_TIMAGEHANDLER_A_TODO
#define PURE3D_TIMAGEHANDLER_A_TODO
class tFileHandler : public tRefCounted {
public:
    virtual ~tFileHandler() {}
};

class tColour;

class tImageHandler : public tFileHandler {
public:
    // Receives the decoded image row by row.
    class Builder {
    public:
        virtual void BeginImage(int width, int height, int bpp, int unk, tColour* palette); // 0x08
        virtual void AddRow32(void* row);  // 0x0C 32-bit pixels
        virtual void AddRow8(void* row);   // 0x10 palette indices
        virtual void vf14();
        virtual void vf18();
        virtual void vf1C();
        virtual void vf20();
        virtual void vf24();
        virtual void vf28();
        virtual void vf2C();
        virtual void EndImage();           // 0x30
    };

    tImageHandler(); // 0x8014F7B8
    virtual ~tImageHandler() {}
    virtual void vf0C();                                       // 0x8014EB80
    virtual void vf10();                                       // 0x8014EC14
    virtual int vf14() = 0;                                    // 0x14
    virtual int vf18() = 0;                                    // 0x18
    virtual const char* GetExtension() = 0;                    // 0x1C
    virtual bool CheckFormat(int format) = 0;                  // 0x20
    virtual void LoadImage(tFile* file, Builder* builder) = 0; // 0x24
    virtual int vf28() = 0;                                    // 0x28
    virtual void SetFormat(int format) { m_format = format; }  // 0x2C (weak 0x8000E484)
    virtual int GetFormat() { return m_format; }               // 0x30 (weak 0x8000E48C)
    virtual void SetFlag(bool flag) { m_flag = flag; }         // 0x34 (weak 0x8000E47C)
    virtual bool GetFlag() { return m_flag; }                  // 0x38 (weak 0x80141AEC)

    int m_format; // 0x8
    bool m_flag;  // 0xC
};
#endif
// end TODO(header)

// vtable 0x8024DDEC
class tBMPHandler : public tImageHandler {
public:
    virtual ~tBMPHandler();
    virtual int vf18() { return 0; }
    virtual int vf14() { return 1; }
    virtual const char* GetExtension() { return "bmp"; }
    virtual bool CheckFormat(int format);
    virtual void LoadImage(tFile* file, Builder* builder);
    virtual int vf28();
};

#endif
