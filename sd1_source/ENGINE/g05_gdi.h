#ifndef _G05_GDI_H_
#define _G05_GDI_H_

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

struct ENGINE_RENDERER;

struct ENGINE_RENDERER_VTABLE
{
    void(__stdcall *m_slot00)();
    void(__stdcall *m_slot04)();
    void(__stdcall *m_slot08)();
    int(__stdcall *m_getMode)(void *device, void *desc1, void *desc2);
    int(__stdcall *m_setGammaRamp)(void *device, int flags, void *ramp);
    void(__stdcall *m_slot14_50[16])();
    int(__stdcall *m_getRenderState)(void *device, int state, int *value);
    int(__stdcall *m_setRenderState)(void *device, int state, int value);
    void(__stdcall *m_slot5C_6C[5])();
    int(__stdcall *m_drawPrimitive)(void *device, int type, int flags, void *vertices, int count, int stride);
    void(__stdcall *m_slot74_98[10])();
    int(__stdcall *m_getTextureStageState)(void *device, int stage, int type, int *value);
    int(__stdcall *m_setTextureStageState)(void *device, int stage, int type, int value);
};

struct ENGINE_RENDERER
{
    ENGINE_RENDERER_VTABLE *m_vtable;
};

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
    int m_textureHandle[4];
    int m_textureBuffer[4];
    dword m_unk_24;
    int m_clipEnabled;
    RECT m_clipRect;
    dword m_unk_3C;
    int m_flags;
    dword m_color;
    int m_refCount;
    int m_fontHeight;
    ENGINE_GDIFONT_GLYPH m_glyphs[256];
    int m_atlasWidth;
    int m_atlasHeight;
    ENGINE_GDRAW_VERTEX m_vertices[6];
    RECT m_glyphRectTemp;
    byte m_unk_2928[0x20];
    char m_faceKey[0x100];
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
extern char g_textFormatBuffer[256];

void ENGINE_DrawFormattedText(ENGINE_RENDER_CACHE *font, int x, int y, const char *format, ...);

extern GEOMETRY g_geometryCache;

struct BspNode;

extern SERVER g_server;

#endif
