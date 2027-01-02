#ifndef _ENGINE_GDI_H_
#define _ENGINE_GDI_H_

#ifndef CINTERFACE
#define CINTERFACE
#endif
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include <d3dcaps.h>
#undef DrawText
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "ENGINE_strings.h"
#include "ENGINE_SERVER_TYPES.h"

#define ENGINE_FONT_PAGE_TEXTURE_COUNT 4

#define ENGINE_TEXT_FORMAT_BUFFER_CAPACITY 256
#define ENGINE_FONT_FACE_KEY_CAPACITY 256

struct ENGINE_SPRITE_INSTANCE
{
    dword m_unk_00;
    float m_x;
    float m_y;
    float m_z;
    float m_size;
    dword m_unk_14;
    dword m_color;
    int m_cell;
};

class ENGINE;
extern ENGINE *lpContext;

struct ENGINE_GDIFONT_UV
{
    float m_u0;
    float m_v0;
    float m_u1;
    float m_v1;
};

inline void
SetGlyphAtlasUv(ENGINE_GDIFONT_UV &uv, float u0, float v0, float u1, float v1, float halfWidth, float halfHeight)
{
    uv.m_u0 = u0 + halfWidth;
    uv.m_v0 = v0 + halfHeight;
    uv.m_u1 = u1 + halfWidth;
    uv.m_v1 = v1 + halfHeight;
}

struct ENGINE_GDIFONT_GLYPH
{
    ENGINE_GDIFONT_UV m_uv;
    RECT m_rect;
    int m_textureHandle;
    dword m_page;
};

class FontTexturePage
{
public:
    FontTexturePage();
    ~FontTexturePage();

    void AttachDevice(IDirect3DDevice3 *device);
    int CreatePageTexture(int slot, int width, int height, void *bits);
    int BuildAtlasPage(HDC hdc, int slot, int firstChar, int lastChar, int width, int height);
    int Load(const char *faceName, int pointSize, int flags);
    int Draw(int x, int y, byte *text);
    int DrawGlyph(unsigned char ch, int x, int y);
    dword SetColor(byte red, byte green, byte blue);
    int MeasureText(byte *text);
    int GetRefCount();
    void AddRef();
    void ReleaseRef();

    IDirect3DDevice3 *m_device;
    int m_textureHandle[ENGINE_FONT_PAGE_TEXTURE_COUNT];
    int m_textureBuffer[ENGINE_FONT_PAGE_TEXTURE_COUNT];
    dword m_unk_24;
    int m_clipEnabled;
    RECT m_clipRect;
    dword m_unk_3C;
    int m_flags;
    dword m_color;
    int m_refCount;
    int m_fontHeight;
    ENGINE_GDIFONT_GLYPH m_glyphs[ENGINE_FONT_GLYPH_COUNT];
    int m_atlasWidth;
    int m_atlasHeight;
    ENGINE_GDRAW_VERTEX m_vertices[ENGINE_FONT_VERTEX_COUNT];
    RECT m_glyphRectTemp;
    byte m_unk_2928[0x20];
    char m_faceKey[ENGINE_FONT_FACE_KEY_CAPACITY];
    ENGINE_GDIFONT_UV m_uv;
    dword m_unk_2A58;
    dword m_unk_2A5C;
    int m_maxTextureWidth;
    int m_maxTextureHeight;
    int m_maxTextureSize;
    byte m_unk_2A6C[0x20];
    int m_currentTextureHandle;
};

extern ENGINE_FONT_MANAGER g_fontManager;

extern ENGINE_RENDER_CACHE g_renderCache;
extern char g_textFormatBuffer[ENGINE_TEXT_FORMAT_BUFFER_CAPACITY];

void ENGINE_DrawFormattedText(ENGINE_RENDER_CACHE *font, int x, int y, const char *format, ...);

extern GEOMETRY g_geometryCache;

struct BspNode;

extern SERVER g_server;

#endif
