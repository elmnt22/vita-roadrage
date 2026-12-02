#ifndef PURE3D_TFONT_H
#define PURE3D_TFONT_H

// pure3d tFont: the abstract font (tImageFont derives from it). TU .text from 0x8014910C (the
// first three functions are in the provisional unit pure3d/tFileFTT_2.cpp), .data from
// 0x8024E450 (vtable 0x8024E47C), .sdata2 0x802AB880-0x802AB888 (0.5f, 0.0f).
#include "pure3d/tEntity.h"

// vtable 0x8024E47C
class tFont : public tEntity {
public:
    virtual ~tFont();                                          // 0x80149398
    virtual float GetHeight() = 0;                             // 0x0C
    virtual float GetTextWidth(const unsigned short* text) = 0;  // 0x10
    virtual void vf14() = 0;
    virtual float GetTextHeight(const unsigned short* text) = 0; // 0x18
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void Print(const char* text, int flags);           // 0x2C (0x8014910C)
    virtual void vf30() = 0;
    // Prints a multi-line string; flags 1 = centre each line, 2 = centre vertically.
    virtual void Print(const unsigned short* text, int flags); // 0x34 (0x8014916C)
    virtual void PrintLine(const unsigned short* text) = 0;    // 0x38
    virtual void vf3C() = 0;
    virtual void vf40() = 0;
    virtual void vf44() = 0;
    virtual void vf48() = 0;
    virtual void vf4C() = 0;
    virtual void vf50() = 0;
};

#endif
