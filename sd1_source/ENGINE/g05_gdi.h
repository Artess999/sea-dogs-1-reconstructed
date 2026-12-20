#ifndef _G05_GDI_H_
#define _G05_GDI_H_

#include <windows.h>
#undef DrawText
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "ENGINE_strings.h"
#include "ENGINE_SERVER_TYPES.h"

// ---------------------------------------------------------------------------
// Engine 2D renderer interface.
//
// The engine context keeps a renderer object at +0x9C17C (and a second one at
// +0x90174 used for the gamma ramp).  Its vtable slots used by this group:
//   0x0C  get display mode / surface descriptors
//   0x10  set gamma ramp
//   0x54  get render state
//   0x58  set render state
//   0x70  draw primitive list
//   0x9C  get texture stage state
//   0xA0  set texture stage state
// ---------------------------------------------------------------------------
struct ENGINE_RENDERER;

struct ENGINE_RENDERER_VTABLE
{
    void (__stdcall *m_slot00)();
    void (__stdcall *m_slot04)();
    void (__stdcall *m_slot08)();
    int  (__stdcall *m_getMode)(void * device, void * desc1, void * desc2);
    int  (__stdcall *m_setGammaRamp)(void * device, int flags, void * ramp);
    void (__stdcall *m_slot14_50[16])();
    int  (__stdcall *m_getRenderState)(void * device, int state, int * value);
    int  (__stdcall *m_setRenderState)(void * device, int state, int value);
    void (__stdcall *m_slot5C_6C[5])();
    int  (__stdcall *m_drawPrimitive)(void * device, int type, int flags,
                                      void * vertices, int count, int stride);
    void (__stdcall *m_slot74_98[10])();
    int  (__stdcall *m_getTextureStageState)(void * device, int stage,
                                             int type, int * value);
    int  (__stdcall *m_setTextureStageState)(void * device, int stage,
                                             int type, int value);
};

struct ENGINE_RENDERER
{
    ENGINE_RENDERER_VTABLE * m_vtable;   // +0x00
};

// Display-caps view returned by the context's GetRendererCaps (0x426220).
struct ENGINE_DISPLAY_CAPS
{
    byte  m_pad_000[0x54];
    dword m_bitCount;       // +0x54
    dword m_redMask;        // +0x58
    dword m_greenMask;      // +0x5C
};

// Sprite instance consumed by DrawSpriteQuads (0x20 bytes).
struct ENGINE_SPRITE_INSTANCE
{
    dword m_unk00;      // +0x00
    float m_x;          // +0x04
    float m_y;          // +0x08
    float m_z;          // +0x0C
    float m_size;       // +0x10
    dword m_unk14;      // +0x14
    dword m_color;      // +0x18
    int   m_cell;       // +0x1C
};

// Transformed vertex written into the sprite scratch buffer is the shared
// 0x20-byte rendered vertex (ENGINE_G12_VERTEX in g12_math.h).

// Engine 2D context (the object referenced by the lpContext global).  Only the
// offsets used by the 2D core are named; the rest is padding.
struct _DDSURFACEDESC2;
typedef struct _DDSURFACEDESC2 DDSURFACEDESC2;
class ENGINE_CONTEXT;
extern ENGINE_CONTEXT * lpContext;

// Shared scratch vertices (0x44FF58, G12) and area accumulator (0x44D5CC, G04)
// are declared extern inside g05_gdi.cpp.

// ---------------------------------------------------------------------------
// GDI bitmap font atlas (the big object allocated by 0x408580, size 0x2A90).
// ---------------------------------------------------------------------------
struct ENGINE_GDIFONT_GLYPH
{
    float m_u0;             // +0x00
    float m_v0;             // +0x04
    float m_u1;             // +0x08
    float m_v1;             // +0x0C
    RECT  m_rect;           // +0x10
    dword m_textureHandle;  // +0x20
    dword m_page;           // +0x24
};

// Vertex used by the GDI atlas (0x20 bytes).  a/b are the per-vertex scalar
// values initialized by the constructor; rgb/alpha are the vertex colour.

struct ENGINE_GDIFONT_UV
{
    float m_u0;             // +0x00
    float m_v0;             // +0x04
    float m_u1;             // +0x08
    float m_v1;             // +0x0C
};

class FontTexturePage
{
public:
    FontTexturePage();
    ~FontTexturePage();

    void AttachDevice(void * device);
    int CreatePageTexture(int slot, int width, int height, void * bits);
    int BuildAtlasPage(HDC hdc, int slot, int firstChar, int lastChar,
                       int width, int height);
    int Load(const char * faceName, int pointSize, int flags);
    int Draw(int a2, int dy, byte * a4);
    int DrawGlyph(unsigned char ch, int x, int y);
    dword SetColor(byte r, byte g, byte b);
    int MeasureText(byte * text);
    int GetRefCount();
    void AddRef();
    void ReleaseRef();

    ENGINE_RENDERER * m_device;                 // +0x0000
    dword m_textureHandle[4];                   // +0x0004
    int   m_textureBuffer[4];                   // +0x0014
    dword m_unk24;                              // +0x0024
    int   m_clipEnabled;                        // +0x0028
    RECT  m_clipRect;                           // +0x002C
    dword m_unk3C;                              // +0x003C
    int   m_flags;                              // +0x0040
    dword m_color;                              // +0x0044
    int   m_refCount;                           // +0x0048
    int   m_fontHeight;                         // +0x004C
    ENGINE_GDIFONT_GLYPH m_glyphs[256];         // +0x0050
    int   m_atlasWidth;                         // +0x2850
    int   m_atlasHeight;                        // +0x2854
    ENGINE_GDRAW_VERTEX m_vertices[6];          // +0x2858
    RECT  m_glyphRectTemp;                      // +0x2918
    byte  m_unk2928[0x20];                      // +0x2928
    char  m_faceKey[0x100];                     // +0x2948
    ENGINE_GDIFONT_UV m_uv;                     // +0x2A48
    dword m_unk2A58;                            // +0x2A58
    dword m_unk2A5C;                            // +0x2A5C
    int   m_surfaceWidth;                       // +0x2A60
    int   m_surfaceHeight;                      // +0x2A64
    int   m_maxTextureSize;                     // +0x2A68
    byte  m_unk2A6C[0x20];                      // +0x2A6C
    dword m_currentTextureHandle;               // +0x2A8C
};

// ---------------------------------------------------------------------------
// Font manager (global object at 0x711F78, vtable 0x431340).
// Layout matches the shipped object; the vertex scratch block at +0x404
// doubles as the six per-vertex colour records initialised by the constructor.
// ---------------------------------------------------------------------------

extern ENGINE_FONT_MANAGER g_fontManager;

// ---------------------------------------------------------------------------
// Small bitmap font object (global at 0x7C77A8).
// ---------------------------------------------------------------------------

extern ENGINE_RENDER_CACHE g_renderCache;
extern char g_textFormatBuffer[256];

void ENGINE_DrawFormattedText(ENGINE_RENDER_CACHE * font, int x, int y,
                              const char * format, ...);

// ---------------------------------------------------------------------------
// Geometry cache (global object at 0x7C9388).
// ---------------------------------------------------------------------------
 // 0x28 bytes

 // 0x28 bytes

 // 0x94 bytes; variable-length data follows

 // 0x2C bytes

 // 0x13C bytes

extern ENGINE_CACHE g_geometryCache;

// ---------------------------------------------------------------------------
// Minimal views of the other groups' canonical classes (only the methods
// called by G05; the definitions live in the owner translation units).
// ---------------------------------------------------------------------------
struct _DDSURFACEDESC2
{
    byte m_pad_000[0x54];
    dword m_bitCount;       // +0x54
    dword m_redMask;        // +0x58
    dword m_greenMask;      // +0x5C
};

struct BspNode;

extern SERVER g_server;

#endif
