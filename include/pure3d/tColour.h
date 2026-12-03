#ifndef PURE3D_TCOLOUR_H
#define PURE3D_TCOLOUR_H

// pure3d tColour: a packed A8R8G8B8 colour (c = b | g << 8 | r << 16 | a << 24), the same thing
// as pddiColour. The default ctor is a weak empty function (0x8010C29C, first emitted by an
// earlier TU); declaring it out of line keeps users from emitting their own copy, and arrays of
// tColour are built with __construct_array, as in the target.
//
// Older TODO(header) copies (game/SkidMark.h, pure3d/tChannel.h, src/pure3d/tSprite.cpp, ...) use
// the same inner guard P3D_TCOLOUR_TODO; whichever comes first wins until they include this file.
#ifndef P3D_TCOLOUR_TODO
#define P3D_TCOLOUR_TODO
class tColour {
public:
    tColour(); // weak 0x8010C29C (empty)
    tColour(unsigned int v) : c(v) {}
    tColour(int r, int g, int b, int a = 255) { c = b | (g << 8) | (r << 16) | (a << 24); }

    int Alpha() const { return c >> 24; }
    int Red() const { return (c >> 16) & 0xFF; }
    int Green() const { return (c >> 8) & 0xFF; }
    int Blue() const { return c & 0xFF; }
    void Set(int r, int g, int b, int a = 255) { c = b | (g << 8) | (r << 16) | (a << 24); }
    void SetAlpha(int a) { c = (c & 0xFFFFFF) | (a << 24); }

    unsigned int c; // 0x0
};
#endif

#endif
