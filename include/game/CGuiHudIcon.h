#ifndef GAME_CGUIHUDICON_H
#define GAME_CGUIHUDICON_H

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

// TODO(header): pure3d tRefCounted / tDrawable / tFrameController (only what is used here)
#ifndef PURE3D_HUD_TYPES_DECLARED
#define PURE3D_HUD_TYPES_DECLARED
class tHudRefCounted {
public:
    virtual ~tHudRefCounted();
    int m_refCount; // 0x4
};
class tDrawable : public tHudRefCounted {
public:
    virtual void Display(); // vtable +0xC
};
class tFrameController : public tHudRefCounted {
public:
    virtual void Advance(float deltaTime, bool update);   // vtable +0xC
    virtual void vf10();
    virtual void vf14();
    virtual void SetFrame(float frame);                    // vtable +0x18
};
extern "C" void fn_8015A4C0(tHudRefCounted* obj); // tRefCounted::Release
#endif
// end TODO(header)

// A 3D HUD icon (drawable + animation controller), drawn by the HUD windows.
// size 0x28
class CGuiHudIcon : public IRenderable {
public:
    CGuiHudIcon(tDrawable* drawable, tFrameController* controller);
    virtual ~CGuiHudIcon();
    void Update(unsigned int elapsedMs);
    virtual void Display();

    tDrawable* m_drawable;            // 0x4
    tFrameController* m_controller;   // 0x8
    bool m_animate;                   // 0xC
    bool m_visible;                   // 0xD
    float m_time;                     // 0x10
    float m_x;                        // 0x14
    float m_y;                        // 0x18
    float m_z;                        // 0x1C
    float m_scale;                    // 0x20
    float m_speed;                    // 0x24
};

#endif
