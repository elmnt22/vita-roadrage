#ifndef GAME_DRAWPASSENGER_H
#define GAME_DRAWPASSENGER_H

// TODO(header): IRenderable (vtable 0x80205A94; weak dtor 0x800174E4 lives in GameLoopInfo)
#ifndef GAME_IRENDERABLE_DECLARED
#define GAME_IRENDERABLE_DECLARED
class IRenderable {
public:
    virtual ~IRenderable() {}
    virtual void Display() = 0;
};
#endif
// end TODO(header)

class Vehicle;

// Draws the player's passenger vehicle (or the vehicle it is attached to) with its shadow.
// vtable 0x8020C500. size 0x8
class DrawPassenger : public IRenderable {
public:
    virtual ~DrawPassenger();
    virtual void Display();

    Vehicle* m_vehicle; // 0x4
};

#endif
