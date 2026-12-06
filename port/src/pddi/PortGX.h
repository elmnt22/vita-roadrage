// The port's renderer core (port/src/pddi): the GX state the GameCube pddi code sets, kept in a
// GfxState block, and the draw entry points that hand geometry plus that block to port/gfx.h.
//
// Only *state* goes through the GX function names (gx_state.cpp implements GXSetTevOrder,
// GXSetChanCtrl, GXSetBlendMode, ... as plain stores), so the GameCube shaders (SimpleShader.cpp,
// ShadowShader.cpp, gcLightMapShader.cpp, gcErrorShader.cpp) compile unchanged. Geometry never
// does: prim buffers are converted to GfxMesh objects once, when they are created or loaded
// (gcContext.cpp), and immediate-mode prims are gathered and drawn in one call.
//
// Built with the decompiled code's flags (C++98, the game's ABI).
#ifndef PORT_PDDI_PORTGX_H
#define PORT_PDDI_PORTGX_H

#include "port/gfx.h"

extern GfxState g_portGX;

// The colour / depth GXSetCopyClear set (what the frame is cleared to after a swap).
extern unsigned char g_portClearColour[4];
extern float g_portClearDepth;

// Draws with the current GX state. gxPrim is a GX primitive (GX_TRIANGLES, GX_TRIANGLESTRIP,
// GX_TRIANGLEFAN, GX_QUADS, GX_LINES, GX_LINESTRIP, GX_POINTS); strips, fans, quads and line
// strips are turned into lists.
void PortGXDraw(int gxPrim, const GfxVertex* verts, int numVerts);
void PortGXDrawMesh(GfxMesh* mesh);

// Builds a static mesh from vertices in GX primitive order (as PortGXDraw takes them).
GfxMesh* PortGXCreateMesh(int gxPrim, const GfxVertex* verts, int numVerts);

// Index list (into verts) that turns a GX primitive into the gfx list type; returns the
// gfx primitive. The caller frees *indices with delete[] (0 when the vertices are already a list).
int PortGXToList(int gxPrim, int numVerts, unsigned short** indices, int* numIndices);

// The EFB alpha plane (gx_state.cpp, "EFB destination alpha"). PortGXTakeAlphaCopy: 1 when the
// last GXCopyTex copied the alpha plane to `bits` (gcTexture::Unlock asks; it answers once).
// PortGXMarkAlphaPlane: whether `tex` holds such a copy (sampling it becomes a stencil test).
int PortGXTakeAlphaCopy(const void* bits);
void PortGXMarkAlphaPlane(GfxTexture* tex, int isPlane);

// Widescreen: records the bounds of a small mesh just built (to place 2D draws of it).
void PortGXNoteMesh(GfxMesh* mesh, const GfxVertex* verts, int numVerts);

// Starts a frame: clears to the copy-clear colour.
void PortGXBeginFrame();

// Prewarm (gcDisplay.cpp): textures and prim buffers loaded but never drawn are decoded / built
// on the main thread in the frame's spare time instead of at their first draw (which made the
// first race frame ~200 ms and streamed-in scenery hitch 50-100 ms). An object made or changed
// is "fresh" until the outermost tLoadManager::LoadNow returns (only then is it complete: a
// loader may yield half-way and fill a mem image through its pointer); then it is "ready".
// kind: 0 gcTexture, 1 gcPrimBuffer. The prewarm functions return 0 when nothing was to be done.
void PortPrewarmAdd(int kind, void* obj);
void PortPrewarmRemove(int kind, void* obj);
int PortTexturePrewarm(void* texture);   // gcTexture.cpp
void PortTextureEvict(void);             // gcTexture.cpp: once a frame, frees long-unused GPU copies when low
int PortPrimBufferPrewarm(void* buffer); // gcContext.cpp
void PortPrewarmDrainBig(void);          // a first draw: build a large queue at once
extern "C" void PortPrewarmLoadBegin(void);
extern "C" void PortPrewarmLoadEnd(void);

#endif
