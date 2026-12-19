#ifndef _G05_GDI_H_
#define _G05_GDI_H_

#include <windows.h>
#undef DrawText
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "ENGINE_strings.h"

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

class ENGINE_CONTEXT
{
public:
    byte m_pad_000000[0x90174];                 // +0x000000
    ENGINE_RENDERER * m_gammaDevice;            // +0x90174
    byte m_pad_90178[0x9C17C - 0x90178];        // +0x90178
    ENGINE_RENDERER * m_renderer;               // +0x9C17C
    byte m_pad_9C180[0x9C374 - 0x9C180];        // +0x9C180
    float m_screenCenterX;                      // +0x9C374
    float m_screenCenterY;                      // +0x9C378
    float m_clipLeft;                           // +0x9C37C
    float m_clipRight;                          // +0x9C380
    float m_clipTop;                            // +0x9C384
    float m_clipBottom;                         // +0x9C388
    float m_projectionScale;                    // +0x9C38C
    byte m_pad_9C390[0x9C3F0 - 0x9C390];        // +0x9C390
    int   m_screenWidth;                        // +0x9C3F0
    int   m_screenHeight;                       // +0x9C3F4
    byte m_pad_9C3F8[0x9C40C - 0x9C3F8];        // +0x9C3F8
    float m_cameraX;                            // +0x9C40C
    float m_cameraY;                            // +0x9C410
    float m_cameraZ;                            // +0x9C414
    byte m_pad_9C418[0x9C458 - 0x9C418];        // +0x9C418
    float m_viewRow0[3];                        // +0x9C458
    float m_viewRow1[3];                        // +0x9C464
    float m_viewRow2[3];                        // +0x9C470

    // G05 methods (reference 0x40C2F0, 0x40C790).
    int SetGamma(float gamma);
    void DrawSpriteQuads(int unused, int textureId, int gridWidth,
                         int gridHeight, int count,
                         ENGINE_SPRITE_INSTANCE * sprites);

    // Context helpers implemented by the other engine units; the reference
    // addresses are noted in the implementation file.
    dword SendEntityCommand(dword a2, int a3, dword a4);

    // Render-context texture methods (G03 owner).
    int CreateTextureResource(const char * name, int unused, int width,
                              int height, int format, int * outDataIndex);
    int LoadTextureResource(const char * fileName);
    int BindTexture(int texIndex, int stage);
    DDSURFACEDESC2 * GetTextureDesc(int index);

    // Render-context sprite/texture/state methods (G04 owner).
    char * CreateSprite(int * outIndex, const RECT * rect);
    int GetSpriteLineSize(int index);
    void DrawSpriteBlend(int destId, int srcId, RECT * destRect,
                         RECT * srcRect, int flags);
    void FreeTexture(int index);
    void ReleaseSprite(int index);
    void SetSpriteSystemLocked(int index, int locked);
    void * LockSprite(int index);
    int UnlockSprite(int index, int unused);
    void * GetTextureInfo(int index, dword * outA, dword * outB,
                          dword * outC);
    void TextureSlotUnused(int x);
    int BindTextureSlot(int slot, int textureIndex);
    char * SetRenderState(int state, dword value);
    int GetRenderState(int state, dword * out);
};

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
struct ENGINE_GDRAW_VERTEX
{
    float m_x;              // +0x00
    float m_y;              // +0x04
    float m_a;              // +0x08
    float m_b;              // +0x0C
    dword m_rgb;            // +0x10
    dword m_alpha;          // +0x14
    float m_u;              // +0x18
    float m_v;              // +0x1C
};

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
struct ENGINE_GLYPH_BOUNDS
{
    float m_x0;             // +0x00
    float m_x1;             // +0x04
    float m_y0;             // +0x08
    float m_y1;             // +0x0C
};

struct ENGINE_FONT_DATA
{
    int m_glyphCount;                       // +0x0000
    ENGINE_GLYPH_BOUNDS m_glyphs[256];      // +0x0004 .. +0x1003
    byte m_charMap[256];                    // +0x1004
    char m_fontName[260];                   // +0x1104
    char m_fileName[260];                   // +0x1208
    int m_textureHandle;                    // +0x130C
    int m_refCount;                         // +0x1310
    int m_fontHeight;                       // +0x1314
    int m_spacing;                          // +0x1318
};

class ENGINE_FONT_MANAGER
{
public:
    virtual ~ENGINE_FONT_MANAGER();

    ENGINE_FONT_DATA * GetFont(int index);
    int LoadFont(const char * name, const char * fileName);
    int DrawGlyphQuad(int fontIndex, float * position, unsigned char ch);
    int MeasureWord(int fontIndex, const char * text);
    int MeasureText(int fontIndex, const char * text);
    void DrawText(int fontIndex, float * rect, const char * text, int flags);
    int WrapText(int fontIndex, void ** lineStarts, const char * text);

    ENGINE_FONT_DATA * m_fonts[256];        // +0x0004
    ENGINE_GDRAW_VERTEX m_vertices[6];      // +0x0404
    RECT_F m_tempRect;                      // +0x04C4
    RECT_F m_glyphRect;                     // +0x04D4
    RECT_F m_clipRect;                      // +0x04E4
    int m_lineStarts[0x400];                // +0x04F4
    float m_scaleX;                         // +0x14F4
    float m_scaleY;                         // +0x14F8
    dword m_unk_14FC;                       // +0x14FC
};

extern ENGINE_FONT_MANAGER g_fontManager;

// ---------------------------------------------------------------------------
// Small bitmap font object (global at 0x7C77A8).
// ---------------------------------------------------------------------------
struct ENGINE_FONT_COLOR_ENTRY
{
    byte m_bytes[6];        // +0x00 .. +0x05
    byte m_handleBytes[4];  // +0x06 .. +0x09 (unaligned dword texture index)

    int GetHandle() const
    {
        int h;
        memcpy(&h, m_handleBytes, 4);
        return h;
    }
    void SetHandle(int h)
    {
        memcpy(m_handleBytes, &h, 4);
    }
};

class ENGINE_RENDER_CACHE
{
public:
    ENGINE_RENDER_CACHE();
    ~ENGINE_RENDER_CACHE();
    int Load(const void * data);
    int AddColor(unsigned char r, unsigned char g, unsigned char b,
                 unsigned char a, unsigned char c, unsigned char d);
    int ResetColors();

    ENGINE_FONT_COLOR_ENTRY m_entries[4];   // +0x0000
    int m_colorCount;                       // +0x0028
    int m_loaded;                           // +0x002C
    int m_header[5];                        // +0x0030
    RECT m_glyphRects[256];                 // +0x0044
    const void * m_pixelData;               // +0x1044
    int m_currentHandle;                    // +0x1048
    int m_lineHeight;                       // +0x104C
    int m_targetLayer;                      // +0x1050
    byte m_maxComponent;                    // +0x1054
    byte m_pad_1055[3];                     // +0x1055
};

extern ENGINE_RENDER_CACHE g_renderCache;
extern char g_textFormatBuffer[256];

void ENGINE_DrawFormattedText(ENGINE_RENDER_CACHE * font, int x, int y,
                              const char * format, ...);

// ---------------------------------------------------------------------------
// Geometry cache (global object at 0x7C9388).
// ---------------------------------------------------------------------------
struct ENGINE_GEOM_VERTEX
{
    float m_x;              // +0x00
    float m_y;              // +0x04
    float m_z;              // +0x08
    float m_u;              // +0x0C
    float m_v;              // +0x10
    dword m_color;          // +0x14 (0x00FFFFFF)
    dword m_unk18;          // +0x18
    float m_nx;             // +0x1C
    float m_ny;             // +0x20
    float m_nz;             // +0x24
}; // 0x28 bytes

struct ENGINE_GEOM_MATERIAL
{
    dword m_unk[9];         // +0x00 .. +0x23
    int m_subRecordCount;   // +0x24
}; // 0x28 bytes

struct ENGINE_GEOM_SUBMESH
{
    dword m_skinCount;      // +0x00
    dword m_textureHandle;  // +0x04
    dword m_vertexCount;    // +0x08
    dword m_indexCount;     // +0x0C
    dword m_field10;        // +0x10
    dword m_field14;        // +0x14
    dword m_field18;        // +0x18
    dword m_field1C;        // +0x1C
    dword m_flags;          // +0x20
    dword m_field24;        // +0x24
    ENGINE_GEOM_MATERIAL m_material; // +0x28 .. +0x4F
    void * m_subRecords;    // +0x50
    byte m_zero54[0x40];    // +0x54 .. +0x93
}; // 0x94 bytes; variable-length data follows

struct ENGINE_GEOM_SUBHDR
{
    dword m_field00;        // +0x00
    dword m_field04;        // +0x04
    dword m_field08;        // +0x08
    float m_scale;          // +0x0C
    dword m_field10;        // +0x10
    dword m_materialIndex;  // +0x14
    dword m_vertexCount;    // +0x18
    dword m_indexCount;     // +0x1C
    dword m_flags;          // +0x20
    dword m_skinCount;      // +0x24
    dword m_field28;        // +0x28
}; // 0x2C bytes

struct ENGINE_GEOM_PART
{
    dword m_submeshCount;                   // +0x00
    dword m_maxSkinCount;                   // +0x04
    dword m_totalSize;                      // +0x08
    ENGINE_GEOM_SUBMESH * m_submeshes[1];   // +0x0C (trailing variable array)

    ENGINE_GEOM_SUBMESH ** Submeshes()
    {
        return m_submeshes;
    }
    byte * DataStart()
    {
        return (byte *)(&m_submeshes[m_submeshCount]);
    }
};

union ENGINE_GEOM_EXTRA
{
    LONG m_offset;
    void * m_pointer;
};

struct ENGINE_GEOM_RECORD
{
    int m_field00;          // +0x0000 (record 0: cache count)
    int m_field04;          // +0x0004 (record 0: cache total)
    int m_field08;          // +0x0008 (part selector, unused after reset)
    int m_field0C;          // +0x000C
    float m_extentX;        // +0x0010
    float m_extentY;        // +0x0014
    float m_extentZ;        // +0x0018
    float m_minX;           // +0x001C
    float m_minY;           // +0x0020
    float m_minZ;           // +0x0024
    float m_radius;         // +0x0028
    int m_partCount;        // +0x002C
    ENGINE_GEOM_PART * m_parts[4]; // +0x0030 .. +0x003F
    ENGINE_GEOM_EXTRA m_extra;     // +0x0040
    char m_fileName[0xF8];  // +0x0044 .. +0x013B
}; // 0x13C bytes

class ENGINE_CACHE
{
public:
    int LoadFile(const char * fileName, long pos);

    ENGINE_GEOM_RECORD m_records[0x1000];   // +0x0000 (record 0 overlaps header)
};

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


class G04_CACHE
{
public:
    double ComputeAnimation(int index, float time);
};

struct ENGINE_G12_VERTEX
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float rhw;              // +0x0C
    dword color0;           // +0x10
    dword color1;           // +0x14
    float u;                // +0x18
    float v;                // +0x1C
};

class ENGINE_G12_RENDERER
{
public:
    void DrawProjectedTriangles(const ENGINE_G12_VERTEX * verts,
                                int textureId);
};

struct BspNode;
class EngineGeometry
{
public:
    BspNode * LoadGeometry(int index, HANDLE hFile);
};

class SERVER
{
public:
    void NotifyExclusiveLayer();
};

extern SERVER g_server;

#endif
