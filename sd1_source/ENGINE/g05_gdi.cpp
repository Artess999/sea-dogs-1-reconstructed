#ifndef CINTERFACE
#define CINTERFACE
#endif
#pragma optimize("w", off)
#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "g05_gdi.h"
#pragma optimize("w", on)

// ---------------------------------------------------------------------------
// Shared render scratch vertex (same layout as G12's ENGINE_G12_VERTEX) and
// area accumulator.  Both are owned by other translation units.
// ---------------------------------------------------------------------------
extern ENGINE_G12_VERTEX g_screenVertices[256];  // 0x44FF58 (g12_math.cpp)
extern float g_accumulatedArea;                  // 0x44D5CC (g04_data.cpp)
extern const double g_d_one;                     // 0x4312D0 (g12_math.cpp)
extern const float g_f_one_1;                    // 0x4312DC (g12_math.cpp)

static int g_lastGamma = 1;  // 0x436EA8

// 0x40D4D0: set the text colour for the six vertices.  The reference code
// keeps the m_color load aliased across the vertex loop (/Ow does not apply).
#pragma optimize("w", off)

dword FontTexturePage::SetColor(byte red, byte green, byte blue)
{
    dword color = 0xFF000000u;
    color |= ((dword)(red & 0xFF)) << 16;
    color |= ((dword)(green & 0xFF)) << 8;
    color |= ((dword)(blue & 0xFF));
    m_color = color;
    dword *vertexColor = &m_vertices[0].m_diffuse;
    for (int i = 0; i < 6; ++i)
    {
        *vertexColor = m_color;
        vertexColor += sizeof(ENGINE_GDRAW_VERTEX) / sizeof(dword);
    }
    return (dword)vertexColor;
}

#pragma optimize("w", on)

// ---------------------------------------------------------------------------
// RECT_F::Offset (0x40EC20): add (dx, dy) to the rectangle.
// The reference adds dy to top (+0x0C) before bottom (+0x08).
// ---------------------------------------------------------------------------
void RECT_F::Offset(float dx, float dy)
{
    left = left + dx;
    right = right + dx;
    top = top + dy;
    bottom = bottom + dy;
}

// ---------------------------------------------------------------------------
// 0x40C2F0: project and submit a batch of textured sprite quads.
// ---------------------------------------------------------------------------
void ENGINE::DrawSpriteQuads(int, int textureId, int gridWidth, int gridHeight, int count,
                             ENGINE_SPRITE_INSTANCE *sprites)
{
    float invW = 1.0f / (float)gridWidth;
    float invH = 1.0f / (float)gridHeight;

    lpContext->BindTexture(textureId, 0);

    ENGINE_RENDERER *renderer = m_renderer;
    renderer->m_vtable->m_setRenderState(renderer, D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);

    if (count > 0)
    {
        for (int i = 0; i < count; ++i)
        {
            ENGINE_SPRITE_INSTANCE *sprite = &sprites[i];

            int cell = sprite->m_cell;
            float texU0 = (float)(cell % gridWidth) * invW;
            float texV0 = (float)(cell / gridWidth) * invH;
            float texU1 = texU0 + invW;
            float texV1 = texV0 + invH;

            float dx = sprite->m_x - m_cameraX;
            float dy = sprite->m_y - m_cameraY;
            float dz = sprite->m_z - m_cameraZ;

            float px = dx * m_viewRow0[0] + dy * m_viewRow0[1] + dz * m_viewRow0[2];
            float py = dx * m_viewRow1[0] + dy * m_viewRow1[1] + dz * m_viewRow1[2];
            float depth = dx * m_viewRow2[0] + dy * m_viewRow2[1] + dz * m_viewRow2[2];

            if (depth < 0.0f)
                continue;

            float half = sprite->m_size * m_projectionScale * 0.5f / depth;
            float sx = px * m_projectionScale / depth + m_screenCenterX;
            float sy = m_screenCenterY - py * m_projectionScale / depth;

            float x0 = sx - half;
            float y0 = sy - half;
            float x1 = sx + half;
            float y1 = sy + half;

            float z = 0.02f / depth;
            float w = 1.0f / depth;
            dword color = sprite->m_color;

            if (!((float)m_screenWidth > x0 && x1 >= 0.0f && y0 < m_clipBottom && y1 >= m_clipTop))
                continue;

            if (x0 < m_clipLeft)
            {
                texU0 = (m_clipLeft + 0.5f - x0) * invW * 0.5f / half + texU0;
                x0 = m_clipLeft + 0.5f;
            }
            if (y0 < m_clipTop)
            {
                texV0 = (m_clipTop + 0.5f - y0) * invH * 0.5f / half + texV0;
                y0 = m_clipTop + 0.5f;
            }
            if (x1 > m_clipRight)
            {
                texU1 = texU1 - (x1 - m_clipRight + 0.5f) * invW * 0.5f / half;
                x1 = m_clipRight - 0.5f;
            }
            if (y1 > m_clipBottom)
            {
                texV1 = texV1 - (y1 - m_clipBottom + 0.5f) * invH * 0.5f / half;
                y1 = m_clipBottom - 0.5f;
            }

            ENGINE_G12_VERTEX *vtx = g_screenVertices;
            for (int vertexIndex = 0; vertexIndex < 6; ++vertexIndex)
            {
                vtx[vertexIndex].z = z;
                vtx[vertexIndex].rhw = w;
                vtx[vertexIndex].color0 = color;
                vtx[vertexIndex].color1 = 0xFF000000;
            }

            // First triangle: top-left, top-right, bottom-right.
            vtx[0].x = x0;
            vtx[0].y = y0;
            vtx[0].u = texU0;
            vtx[0].v = texV0;
            vtx[1].x = x1;
            vtx[1].y = y0;
            vtx[1].u = texU1;
            vtx[1].v = texV0;
            vtx[2].x = x1;
            vtx[2].y = y1;
            vtx[2].u = texU1;
            vtx[2].v = texV1;
            // Second triangle: top-left, bottom-right, bottom-left.
            vtx[3].x = x0;
            vtx[3].y = y0;
            vtx[3].u = texU0;
            vtx[3].v = texV0;
            vtx[4].x = x1;
            vtx[4].y = y1;
            vtx[4].u = texU1;
            vtx[4].v = texV1;
            vtx[5].x = x0;
            vtx[5].y = y1;
            vtx[5].u = texU0;
            vtx[5].v = texV1;

            float area = (x1 - x0) * (y1 - y0);
            if (g_accumulatedArea < 240000.0f || area < 4800.0f)
                SendEntityCommand((dword)g_screenVertices, 6, (dword)textureId);
            g_accumulatedArea += area;
        }
    }

    renderer = m_renderer;
    renderer->m_vtable->m_setRenderState(renderer, D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);
}

// ---------------------------------------------------------------------------
// 0x40C790: rebuild and upload the gamma ramp when the gamma value changes.
// ---------------------------------------------------------------------------
void ENGINE::SetGamma(float gamma)
{
    if (gamma == g_f_one_1 && g_lastGamma == g_f_one_1)
        return;

    g_lastGamma = (int)gamma;
    double inv = g_d_one / (double)gamma;

    word ramp[3 * 256];
    for (int i = 0; i < 256; ++i)
    {
        double value = pow((double)i * 0.00392156862745098, inv) * 65535.0;
        word entry = (word)(int)value;
        ramp[i] = entry;
        ramp[256 + i] = entry;
        ramp[512 + i] = entry;
    }

    ENGINE_RENDERER *device = m_gammaDevice;
    device->m_vtable->m_setGammaRamp(device, 0, ramp);
}

// ---------------------------------------------------------------------------
// ENGINE_GDIFONT: GDI font atlas builder / measuring / drawing.
// ---------------------------------------------------------------------------

// 0x40C850
FontTexturePage::FontTexturePage()
{
    m_device = 0;
    m_color = 0x00FFFFFF;
    m_clipEnabled = 0;
    m_refCount = 0;

    for (int i = 0; i < 4; ++i)
    {
        m_textureHandle[i] = 0xFFFFFFFF;
        m_textureBuffer[i] = -1;
    }

    m_unk_2A5C = 0;
    m_unk_2A58 = 0;
    m_unk_24 = 0;
    m_maxTextureWidth = -1;
    m_maxTextureHeight = -1;
    m_maxTextureSize = -1;
}

// 0x40C8A0
FontTexturePage::~FontTexturePage()
{
    for (int i = 0; i < 4; ++i)
    {
        if (m_textureBuffer[i] >= 0)
            lpContext->FreeTexture(m_textureBuffer[i]);
    }
}

// 0x40C8D0
void FontTexturePage::AttachDevice(IDirect3DDevice3 *device)
{
    m_device = device;

    memset(m_glyphs, 0, 0x2800);
    memset(m_vertices, 0, 0xC0);

    for (int i = 0; i < 6; ++i)
    {
        m_vertices[i].m_rhw = 0.5f;
        m_vertices[i].m_z = 0.9999899864196777f;
        m_vertices[i].m_u = 0.0f;
        m_vertices[i].m_v = 0.0f;
        m_vertices[i].m_specular = 0xFF000000;
        m_vertices[i].m_diffuse = m_color;
    }

    if (m_device)
    {
        D3DDEVICEDESC desc1;
        D3DDEVICEDESC desc2;
        memset(&desc1, 0, sizeof(desc1));
        memset(&desc2, 0, sizeof(desc2));
        desc1.dwSize = sizeof(desc1);
        desc2.dwSize = sizeof(desc2);

        if (m_device->lpVtbl->GetCaps(m_device, &desc1, &desc2) == 0)
        {
            m_maxTextureWidth = (int)desc1.dwMaxTextureWidth;
            m_maxTextureHeight = (int)desc1.dwMaxTextureHeight;
            m_maxTextureSize = m_maxTextureWidth;
            if (m_maxTextureWidth > m_maxTextureHeight)
                m_maxTextureSize = m_maxTextureHeight;
        }
    }
}

// 0x40C9B0: build one engine texture from a 32-bit GDI DIB.
int FontTexturePage::CreatePageTexture(int slot, int width, int height, void *bits)
{
    char name[256];
    wsprintfA(name, g_strFormatStringInt, m_faceKey, slot);

    ENGINE *g03 = ViewAs<ENGINE>(lpContext);
    ENGINE *g04 = ViewAs<ENGINE>(lpContext);
    int result = g03->CreateTexture(name, 1, width, height, 2, &m_textureBuffer[slot]);
    m_textureHandle[slot] = (dword)result;
    if (result < 0)
    {
        if (m_textureBuffer[slot] >= 0)
            g04->FreeTexture(m_textureBuffer[slot]);
        m_textureBuffer[slot] = -1;
        return -1;
    }

    dword textureWidth = 0;
    dword textureHeight = 0;
    dword format = 0;
    void *lockBits = g04->GetTextureInfo(m_textureBuffer[slot], &textureWidth, &textureHeight, &format);
    if (!lockBits)
    {
        g04->FreeTexture(m_textureBuffer[slot]);
        m_textureBuffer[slot] = -1;
        return -1;
    }

    int italic = ((m_flags & 0xFF) >> 2) & 1;
    word *destBase = (word *)lockBits;
    const byte *srcBase = (const byte *)bits;

    int pixelToggle = 1;
    int rowToggle = 1;
    for (int row = 0; row < (int)textureHeight; ++row)
    {
        word *dest = destBase;
        for (int col = 0; col < (int)textureWidth; ++col)
        {
            const byte *src = srcBase + 4 * (col + textureWidth * row);
            dword pixel;
            memcpy(&pixel, src, 4);
            word value;
            if (pixel)
            {
                word shifted = (word)((word)src[0] << 8);
                value = (word)((~shifted) | 0x0FFF);
            }
            else
            {
                value = 0xF000;
            }
            if (italic && pixelToggle)
                value = 0xF000;
            *dest++ = value;
            pixelToggle = !pixelToggle;
        }
        pixelToggle = rowToggle;
        rowToggle = !rowToggle;
        destBase += (int)textureWidth;
    }

    g04->TextureSlotUnused(m_textureBuffer[slot]);
    g04->BindTextureSlot((int)m_textureHandle[slot], m_textureBuffer[slot]);
    g03->BindTexture((int)m_textureHandle[slot], 0);
    return (int)m_textureHandle[slot];
}

// 0x40CB70: render a contiguous range of characters into a DIB and create the
// atlas page texture from it.
int FontTexturePage::BuildAtlasPage(HDC hdc, int slot, int firstChar, int lastChar, int width, int height)
{
    BITMAPINFO pbmi;
    memset(&pbmi, 0, sizeof(BITMAPINFOHEADER));
    pbmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    pbmi.bmiHeader.biWidth = width;
    pbmi.bmiHeader.biHeight = -height;
    pbmi.bmiHeader.biPlanes = 1;
    pbmi.bmiHeader.biBitCount = 32;
    pbmi.bmiHeader.biCompression = BI_RGB;

    void *ppvBits = 0;
    HGDIOBJ hBitmap = CreateDIBSection(hdc, &pbmi, DIB_RGB_COLORS, &ppvBits, 0, 0);
    HGDIOBJ hOld = SelectObject(hdc, hBitmap);

    float fWidth = (float)width;
    float fHeight = (float)height;
    float halfW = 0.5f / fWidth;
    float halfH = 0.5f / fHeight;

    int x = 0;
    int y = 0;
    int startChar = firstChar & 0xFF;
    int endChar = lastChar & 0xFF;

    if (startChar <= endChar)
    {
        char ch = (char)startChar;
        for (int charCode = startChar; charCode <= endChar; ++charCode)
        {
            ch = (char)charCode;
            SIZE size;
            GetTextExtentPoint32A(hdc, &ch, 1, &size);

            if (size.cx + x + 2 > width)
            {
                x = 0;
                y += size.cy + 2;
            }
            ExtTextOutA(hdc, x, y, 2, 0, &ch, 1, 0);

            ENGINE_GDIFONT_GLYPH *glyph = &m_glyphs[(unsigned char)charCode];
            glyph->m_page = (dword)slot;
            glyph->m_rect.left = 0;
            glyph->m_rect.top = 0;
            glyph->m_rect.right = size.cx;
            glyph->m_rect.bottom = size.cy;
            glyph->m_u0 = (float)x / fWidth + halfW;
            glyph->m_v0 = (float)y / fHeight + halfH;
            glyph->m_u1 = (float)(x + size.cx) / fWidth + halfW;
            glyph->m_v1 = (float)(y + size.cy) / fHeight + halfH;

            x += size.cx + 1;
        }
    }

    SelectObject(hdc, hOld);
    int handle = CreatePageTexture(slot, width, height, ppvBits);
    if (handle < 0)
    {
        DeleteObject(hBitmap);
        return 0;
    }

    DeleteObject(hBitmap);
    if (startChar <= endChar)
    {
        for (int charCode = startChar; charCode <= endChar; ++charCode)
            m_glyphs[(unsigned char)charCode].m_textureHandle = (dword)handle;
    }
    return 1;
}

// 0x40CDD0: create the GDI font and build its glyph atlas pages.
int FontTexturePage::Load(const char *faceName, int pointSize, int flags)
{
    m_flags = flags;
    m_fontHeight = pointSize;

    HDC dc = CreateCompatibleDC(0);
    SetMapMode(dc, MM_TEXT);

    int height = -MulDiv(pointSize, 96, 72);
    m_fontHeight = height;
    if (height < 0)
        m_fontHeight = -height;

    int weight = (flags & 2) ? 700 : 0;
    int italic = flags & 1;
    HFONT font = CreateFontA(height, 0, 0, 0, weight, italic, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, faceName);
    if (!font)
        return 0;

    HGDIOBJ oldFont = SelectObject(dc, font);
    SetTextColor(dc, 0xFFFFFF);
    SetBkColor(dc, 0);
    SetTextAlign(dc, TA_LEFT | TA_TOP);

    int areaSum = 0;
    SIZE size;
    char str[2];
    str[1] = 0;
    for (int charCode = 32; charCode < 256; ++charCode)
    {
        str[0] = (char)charCode;
        GetTextExtentPoint32A(dc, str, 1, &size);
        areaSum += size.cx * size.cy;
    }

    int side = (int)(floor(sqrt((double)areaSum)) + 1.0);

    unsigned int factor = (unsigned int)side;
    unsigned int bit = 0x80000000u;
    int bitIndex = 0;
    while ((factor & bit) == 0)
    {
        bit >>= 1;
        ++bitIndex;
        if (bitIndex >= 32)
            break;
    }
    if (bitIndex < 32)
    {
        if (bit < factor)
            factor = bit * 2;
        else
            factor = bit;
    }

    wsprintfA(m_faceKey, g_strFormatStringIntIntAlt, faceName, pointSize, flags);

    int limit = m_maxTextureSize;
    if (limit <= 0)
    {
        memset(m_glyphs, 0, 0x500);
        SelectObject(dc, oldFont);
        DeleteDC(dc);
        DeleteObject(font);
        return 1;
    }

    if ((int)factor <= limit)
    {
        BuildAtlasPage(dc, 0, 0x20, 0xFF, (int)factor, (int)factor);
        m_atlasWidth = (int)factor;
        m_atlasHeight = (int)factor;
    }
    else
    {
        m_atlasWidth = limit;
        m_atlasHeight = limit;

        int page = 0;
        int startChar = 32;
        bool success = false;
        while (page < 4)
        {
            int current = startChar & 0xFF;
            int start = startChar;
            int x = 0;
            int y = 0;
            int nextStart = 0;

            if (current <= 0xFF)
            {
                for (;;)
                {
                    char ch = (char)current;
                    GetTextExtentPoint32A(dc, &ch, 1, &size);

                    if (y + size.cy + 1 > limit)
                    {
                        nextStart = current;
                        break;
                    }
                    if (size.cx + x + 1 > limit)
                    {
                        x = 0;
                        y += size.cy + 2;
                    }
                    ++current;
                    x += size.cx + 2;
                    if (current > 0xFF)
                    {
                        nextStart = 0;
                        break;
                    }
                }
            }

            BuildAtlasPage(dc, page, start, 0xFF, limit, limit);
            ++page;
            if (nextStart == 0)
            {
                success = true;
                break;
            }
            startChar = nextStart;
        }

        if (!success)
        {
            SelectObject(dc, oldFont);
            DeleteDC(dc);
            DeleteObject(font);
            return 0;
        }
    }

    memset(m_glyphs, 0, 0x500);
    SelectObject(dc, oldFont);
    DeleteDC(dc);
    DeleteObject(font);
    return 1;
}

// 0x40D0B0: draw a text string with the GDI atlas font.
int FontTexturePage::Draw(int x, int y, byte *text)
{
    ENGINE *g03 = ViewAs<ENGINE>(lpContext);
    g03->BindTexture((int)m_textureHandle[0], 0);
    m_currentTextureHandle = m_textureHandle[0];

    static const dword s_renderStates[6] = {D3DRENDERSTATE_CULLMODE, D3DRENDERSTATE_ALPHATESTENABLE,
                                            D3DRENDERSTATE_ALPHAREF, D3DRENDERSTATE_ALPHAFUNC,
                                            D3DRENDERSTATE_ZENABLE,  D3DRENDERSTATE_ALPHABLENDENABLE};
    static const dword s_stageStates[7] = {D3DTSS_COLOROP,   D3DTSS_COLORARG1, D3DTSS_COLORARG2, D3DTSS_ALPHAOP,
                                           D3DTSS_ALPHAARG1, D3DTSS_MINFILTER, D3DTSS_MAGFILTER};

    int oldRenderStates[6];
    int oldStageStates[7];

    ENGINE_RENDERER *renderer = ViewAs<ENGINE_RENDERER>(m_device);
    int i;
    for (i = 0; i < 6; ++i)
    {
        renderer->m_vtable->m_getRenderState(renderer, (int)s_renderStates[i], &oldRenderStates[i]);
    }

    renderer->m_vtable->m_setRenderState(renderer, D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
    renderer->m_vtable->m_setRenderState(renderer, D3DRENDERSTATE_ALPHATESTENABLE, 0);
    renderer->m_vtable->m_setRenderState(renderer, D3DRENDERSTATE_ALPHABLENDENABLE, 1);
    renderer->m_vtable->m_setRenderState(renderer, D3DRENDERSTATE_ZENABLE, 0);

    for (i = 0; i < 7; ++i)
    {
        renderer->m_vtable->m_getTextureStageState(renderer, 0, (int)s_stageStates[i], &oldStageStates[i]);
    }

    renderer->m_vtable->m_setTextureStageState(renderer, 0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    renderer->m_vtable->m_setTextureStageState(renderer, 0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    renderer->m_vtable->m_setTextureStageState(renderer, 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    renderer->m_vtable->m_setRenderState(renderer, D3DRENDERSTATE_SRCBLEND, D3DBLEND_INVSRCALPHA);
    renderer->m_vtable->m_setRenderState(renderer, D3DRENDERSTATE_DESTBLEND, D3DBLEND_SRCALPHA);

    int advance = 0;
    if (text && *text)
    {
        const unsigned char *p = (const unsigned char *)text;
        for (; *p; ++p)
            advance += DrawGlyph(*p, x + advance, y);
    }

    for (i = 0; i < 7; ++i)
    {
        renderer->m_vtable->m_setTextureStageState(renderer, 0, (int)s_stageStates[i], oldStageStates[i]);
    }
    for (i = 0; i < 6; ++i)
    {
        renderer->m_vtable->m_setRenderState(renderer, (int)s_renderStates[i], oldRenderStates[i]);
    }
    return advance;
}

// 0x40D210: draw one glyph and return the clipped advance width.
int FontTexturePage::DrawGlyph(unsigned char ch, int x, int y)
{
    if (!m_device || ch < 0x20 || ch >= 0x100)
        return 0;

    ENGINE_GDIFONT_GLYPH *glyph = &m_glyphs[ch];
    if (m_currentTextureHandle != glyph->m_textureHandle)
    {
        lpContext->BindTexture((int)glyph->m_textureHandle, 0);
        m_currentTextureHandle = glyph->m_textureHandle;
    }

    m_uv.m_u0 = glyph->m_u0;
    m_uv.m_v0 = glyph->m_v0;
    m_uv.m_u1 = glyph->m_u1;
    m_uv.m_v1 = glyph->m_v1;

    m_glyphRectTemp = glyph->m_rect;
    OffsetRect(&m_glyphRectTemp, x, y);

    bool clip = (m_clipEnabled != 0);
    if (clip)
    {
        if (m_glyphRectTemp.right < m_clipRect.left)
            return 0;
        if (m_glyphRectTemp.left > m_clipRect.right)
            return 0;
        if (m_glyphRectTemp.bottom < m_clipRect.top)
            return 0;
        if (m_glyphRectTemp.top > m_clipRect.bottom)
            return 0;

        if (m_glyphRectTemp.left < m_clipRect.left)
        {
            int delta = m_clipRect.left - m_glyphRectTemp.left;
            m_glyphRectTemp.left = m_clipRect.left;
            m_uv.m_u0 = m_uv.m_u0 + (float)delta / (float)m_atlasWidth;
        }
        if (m_glyphRectTemp.top < m_clipRect.top)
        {
            int delta = m_clipRect.top - m_glyphRectTemp.top;
            m_glyphRectTemp.top = m_clipRect.top;
            m_uv.m_v0 = m_uv.m_v0 + (float)delta / (float)m_atlasHeight;
        }
        if (m_glyphRectTemp.right > m_clipRect.right)
        {
            int delta = m_clipRect.right - m_glyphRectTemp.right;
            m_glyphRectTemp.right = m_clipRect.right;
            m_uv.m_u1 = m_uv.m_u1 + (float)delta / (float)m_atlasWidth;
        }
        if (m_glyphRectTemp.bottom > m_clipRect.bottom)
        {
            int delta = m_clipRect.bottom - m_glyphRectTemp.bottom;
            m_glyphRectTemp.bottom = m_clipRect.bottom;
            m_uv.m_v1 = m_uv.m_v1 + (float)delta / (float)m_atlasHeight;
        }
    }

    float left = (float)m_glyphRectTemp.left;
    float top = (float)m_glyphRectTemp.top;
    float right = (float)m_glyphRectTemp.right;
    float bottom = (float)m_glyphRectTemp.bottom;
    float texU0 = m_uv.m_u0;
    float texV0 = m_uv.m_v0;
    float texU1 = m_uv.m_u1;
    float texV1 = m_uv.m_v1;

    // Triangle 1: (left, top), (left, bottom), (right, top)
    m_vertices[0].m_x = left;
    m_vertices[0].m_y = top;
    m_vertices[0].m_u = texU0;
    m_vertices[0].m_v = texV0;
    m_vertices[1].m_x = left;
    m_vertices[1].m_y = bottom;
    m_vertices[1].m_u = texU0;
    m_vertices[1].m_v = texV1;
    m_vertices[2].m_x = right;
    m_vertices[2].m_y = top;
    m_vertices[2].m_u = texU1;
    m_vertices[2].m_v = texV0;

    // Triangle 2: (right, top), (left, bottom), (right, bottom)
    m_vertices[3].m_x = right;
    m_vertices[3].m_y = top;
    m_vertices[3].m_u = texU1;
    m_vertices[3].m_v = texV0;
    m_vertices[4].m_x = left;
    m_vertices[4].m_y = bottom;
    m_vertices[4].m_u = texU0;
    m_vertices[4].m_v = texV1;
    m_vertices[5].m_x = right;
    m_vertices[5].m_y = bottom;
    m_vertices[5].m_u = texU1;
    m_vertices[5].m_v = texV1;

    ENGINE_RENDERER *renderer = ViewAs<ENGINE_RENDERER>(m_device);
    renderer->m_vtable->m_drawPrimitive(renderer, 4, 0x1C4, m_vertices, 6, 28);

    return m_glyphRectTemp.right - m_glyphRectTemp.left;
}

// 0x40D520: width of text with the GDI atlas font.
int FontTexturePage::MeasureText(byte *text)
{
    int total = 0;
    if (!text)
        return 0;
    const unsigned char *p = (const unsigned char *)text;
    while (*p)
    {
        unsigned char ch = *p++;
        if (ch >= 0x20 && ch < 0x100)
        {
            ENGINE_GDIFONT_GLYPH *glyph = &m_glyphs[ch];
            total += glyph->m_rect.right - glyph->m_rect.left;
        }
    }
    return total;
}

// 0x40D560 / 0x40D570 / 0x40D580: reference counter accessors.
int FontTexturePage::GetRefCount()
{
    return m_refCount;
}

void FontTexturePage::AddRef()
{
    ++m_refCount;
}

void FontTexturePage::ReleaseRef()
{
    --m_refCount;
}
