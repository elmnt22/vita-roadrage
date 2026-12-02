#ifndef PURE3D_TIPUHANDLER_H
#define PURE3D_TIPUHANDLER_H

// pure3d tIPUHandler: the image handler for GameCube ".ipu" images. TU .text 0x8015099C-0x80150CD8
// (tail of the provisional unit pure3d/tIPUHandler.cpp), .data 0x8024F10C-0x8024F1D8 (RTTI glue,
// vtable 0x8024F184), .sdata "ipu" 0x802A5990.
#include "pure3d/tRefCounted.h"
#include "pure3d/tFile.h"

// TODO(header): pure3d tFileHandler / tImageHandler / tImageHandler::Builder (image handler TU,
// tImageHandler ctor 0x8014F7B8, vtable 0x8024ED4C). Slot names are unknown.
class tFileHandler : public tRefCounted {
public:
    virtual ~tFileHandler() {}
};

class tImageHandler : public tFileHandler {
public:
    class Builder {
    public:
        virtual void vf08(int width, int height, int bpp, int unk0, int unk1); // 0x8
        virtual void vf0C();
        virtual void vf10();
        virtual void vf14();
        virtual void vf18();
        virtual void vf1C();
        virtual void vf20(int unk, void* data, int size); // 0x20
        virtual void vf24(int unk);                       // 0x24
        virtual int vf28();                               // 0x28
        virtual void vf2C(int format);                    // 0x2C
        virtual void vf30();                              // 0x30
    };

    tImageHandler(); // 0x8014F7B8
    virtual ~tImageHandler() {}
    virtual void vf0C();                                  // 0x8014EB80
    virtual void vf10();                                  // 0x8014EC14
    virtual int vf14() = 0;                               // 0x14
    virtual int vf18() = 0;                               // 0x18
    virtual const char* GetExtension() = 0;               // 0x1C
    virtual bool CheckFormat(int format) = 0;             // 0x20
    virtual bool LoadImage(tFile* file, Builder* builder) = 0; // 0x24
    virtual int vf28();                                   // 0x28 (0x8014F680)
};
// end TODO(header)

// vtable 0x8024F184
class tIPUHandler : public tImageHandler {
public:
    tIPUHandler();
    virtual ~tIPUHandler() {}
    virtual int vf14();
    virtual int vf18() { return 0; }
    virtual const char* GetExtension() { return "ipu"; }
    virtual bool CheckFormat(int format);
    virtual bool LoadImage(tFile* file, Builder* builder);
    virtual int vf28();
};

#endif
