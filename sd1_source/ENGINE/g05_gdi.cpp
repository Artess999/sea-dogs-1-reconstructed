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
extern const float g_f_zero;                     // 0x4312A0 (g12_math.cpp)
extern const float g_f_half;                     // 0x43130C (g12_math.cpp)
extern float g_depthFogScale;                    // 0x437404 (g04 owner)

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
    float invWidth = 1.0f / (float)gridWidth;
    float invHeight = 1.0f / (float)gridHeight;

    BindTexture(textureId, 0);
    m_renderer->m_vtable->m_setRenderState(m_renderer, D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);

    if (count > 0)
    {
        for (int i = 0; i < count; ++i)
        {
            ENGINE_SPRITE_INSTANCE *sprite = &sprites[i];
            int cell = sprite->m_cell;
            float texU0 = (float)(cell % gridWidth) * invWidth;
            float texV0 = (float)(cell / gridWidth) * invHeight;
            float texU1 = texU0 + invWidth;
            float texV1 = texV0 + invHeight;

            float dz = sprite->m_z - m_cameraZ;
            float dy = sprite->m_y - m_cameraY;
            float dx = sprite->m_x - m_cameraX;
            float tx = dy * m_viewRow0[1];
            tx += dx * m_viewRow0[0];
            tx += dz * m_viewRow0[2];
            float ty = dy * m_viewRow1[1];
            ty += dx * m_viewRow1[0];
            ty += dz * m_viewRow1[2];
            float tz = dy * m_viewRow2[1];
            tz += dx * m_viewRow2[0];
            tz += dz * m_viewRow2[2];
            if (tz < g_f_zero)
                continue;

            float halfWidth = sprite->m_size;
            halfWidth *= m_projScale;
            halfWidth *= g_f_half;
            halfWidth /= tz;
            g_screenVertices[0].u = texU0;
            g_screenVertices[0].v = texV0;
            g_screenVertices[0].color0 = sprite->m_color;
            g_screenVertices[0].color1 = 0xFF000000;
            g_screenVertices[0].x = tx * m_projScale / tz + m_screenCenterX - halfWidth;
            g_screenVertices[0].y = m_screenCenterY - ty * m_projScale / tz - halfWidth;
            g_screenVertices[0].z = g_depthFogScale / tz;
            g_screenVertices[0].rhw = 1.0f / tz;

            g_screenVertices[2] = g_screenVertices[0];
            g_screenVertices[2].x = tx * m_projScale / tz + m_screenCenterX + halfWidth;
            g_screenVertices[2].y = m_screenCenterY - ty * m_projScale / tz + halfWidth;
            g_screenVertices[2].u = texU1;
            g_screenVertices[2].v = texV1;

            if ((float)m_screenWidth > g_screenVertices[0].x && g_screenVertices[2].x >= g_f_zero
                && g_screenVertices[0].y < m_clipBottom && g_screenVertices[2].y >= m_clipTop)
            {
                if (g_screenVertices[0].x < m_clipLeft)
                {
                    float newX = m_clipLeft;
                    newX += g_f_half;
                    float newU = newX - g_screenVertices[0].x;
                    newU *= invWidth;
                    newU *= g_f_half;
                    newU /= halfWidth;
                    newU += texU0;
                    g_screenVertices[0].u = newU;
                    g_screenVertices[0].x = newX;
                }
                if (g_screenVertices[0].y < m_clipTop)
                {
                    float newY = m_clipTop;
                    newY += g_f_half;
                    float newV = newY - g_screenVertices[0].y;
                    newV *= invHeight;
                    newV *= g_f_half;
                    newV /= halfWidth;
                    newV += texV0;
                    g_screenVertices[0].v = newV;
                    g_screenVertices[0].y = newY;
                }

                for (int j = 1; j < 6; ++j)
                {
                    if (j != 2)
                        g_screenVertices[j] = g_screenVertices[0];
                }

                if (g_screenVertices[2].x > m_clipRight)
                {
                    float newU = g_screenVertices[2].x - m_clipRight;
                    newU += g_f_half;
                    newU *= invWidth;
                    newU *= g_f_half;
                    newU /= halfWidth;
                    g_screenVertices[2].u = texU1 - newU;
                    g_screenVertices[2].x = m_clipRight - g_f_half;
                }
                if (g_screenVertices[2].y > m_clipBottom)
                {
                    float newV = g_screenVertices[2].y - m_clipBottom;
                    newV += g_f_half;
                    newV *= invHeight;
                    newV *= g_f_half;
                    newV /= halfWidth;
                    g_screenVertices[2].v = texV1 - newV;
                    g_screenVertices[2].y = m_clipBottom - g_f_half;
                }

                g_screenVertices[1].x = g_screenVertices[2].x;
                g_screenVertices[1].u = g_screenVertices[2].u;
                g_screenVertices[4] = g_screenVertices[2];
                g_screenVertices[5].y = g_screenVertices[2].y;
                g_screenVertices[5].v = g_screenVertices[2].v;

                float area =
                    (g_screenVertices[2].y - g_screenVertices[0].y) * (g_screenVertices[2].x - g_screenVertices[0].x)
                    - (g_screenVertices[1].y - g_screenVertices[0].y) * (g_screenVertices[2].x - g_screenVertices[0].x);
                if (g_accumulatedArea < 240000.0f)
                    SendEntityCommand((dword)g_screenVertices, 6, (dword)textureId);
                else if (area < 4800.0f)
                    SendEntityCommand((dword)g_screenVertices, 6, (dword)textureId);
                g_accumulatedArea += area;
            }
        }
    }

    m_renderer->m_vtable->m_setRenderState(m_renderer, D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);
}

// ---------------------------------------------------------------------------
// 0x40C790: rebuild and upload the gamma ramp when the gamma value changes.
// ---------------------------------------------------------------------------
void ENGINE::SetGamma(float gamma)
{
    if (gamma == 1.0f && g_lastGamma == 1.0f)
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
        m_textureHandle[i] = INVALID_TEXTURE;
        m_textureBuffer[i] = INVALID_TEXTURE;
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

    int result = lpContext->CreateTexture(name, 1, width, height, 2, &m_textureBuffer[slot]);
    m_textureHandle[slot] = (dword)result;
    if (result < 0)
    {
        if (m_textureBuffer[slot] >= 0)
            lpContext->FreeTexture(m_textureBuffer[slot]);
        m_textureBuffer[slot] = INVALID_TEXTURE;
        return INVALID_TEXTURE;
    }

    dword textureWidth;
    dword textureHeight;
    dword format;
    word *destBase = (word *)lpContext->GetTextureInfo(m_textureBuffer[slot], &textureWidth, &textureHeight, &format);
    if (!destBase)
    {
        lpContext->FreeTexture(m_textureBuffer[slot]);
        m_textureBuffer[slot] = INVALID_TEXTURE;
        return INVALID_TEXTURE;
    }

    int italic;
    if (((m_flags & 0xFFu) >> 2) & 1)
        italic = 1;
    else
        italic = 0;
    const byte *srcBase = (const byte *)bits;

    int pixelToggle = 1;
    int rowToggle = 1;
    for (int row = 0; row < (int)textureHeight; ++row)
    {
        for (int col = 0; col < (int)textureWidth; ++col)
        {
            const byte *src = srcBase + 4 * (col + textureWidth * row);
            if (*(const dword *)src == 0)
                destBase[col] = 0xF000;
            else
                destBase[col] = (word)((~((word)src[0] << 8)) | 0x0FFF);
            if (italic && pixelToggle)
                destBase[col] = 0xF000;
            pixelToggle = !pixelToggle;
        }
        pixelToggle = (rowToggle != 0);
        rowToggle = !rowToggle;
        destBase += (int)textureWidth;
    }

    lpContext->TextureSlotUnused(m_textureBuffer[slot]);
    lpContext->BindTextureSlot((int)m_textureHandle[slot], m_textureBuffer[slot]);
    lpContext->BindTexture((int)m_textureHandle[slot], 0);
    return (int)m_textureHandle[slot];
}

// 0x40CB70: render a contiguous range of characters into a DIB and create the
// atlas page texture from it.
int FontTexturePage::BuildAtlasPage(HDC hdc, int slot, int firstChar, int lastChar, int width, int height)
{
    char str[2];
    SIZE size;
    BITMAPINFO pbmi;
    memset(&pbmi, 0, sizeof(BITMAPINFOHEADER));
    pbmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    pbmi.bmiHeader.biWidth = width;
    pbmi.bmiHeader.biHeight = -height;
    pbmi.bmiHeader.biPlanes = 1;
    pbmi.bmiHeader.biCompression = BI_RGB;
    pbmi.bmiHeader.biBitCount = 32;

    void *ppvBits;
    HGDIOBJ hBitmap = CreateDIBSection(hdc, &pbmi, DIB_RGB_COLORS, &ppvBits, 0, 0);
    HGDIOBJ hOld = SelectObject(hdc, hBitmap);

    int x = 0;
    int y = 0;

    float fHeight = (float)height;
    float halfH = g_f_half / fHeight;
    float fWidth = (float)width;
    float halfW = g_f_half / fWidth;

    unsigned int start = (unsigned int)firstChar & 0xFF;
    unsigned int last = (unsigned int)lastChar & 0xFF;
    unsigned int first = start;

    if (first <= last)
    {
        for (; first <= last; ++first)
        {
            str[0] = (char)first;
            GetTextExtentPoint32A(hdc, str, 1, &size);

            if ((unsigned int)(size.cx + x + 2) > (unsigned int)width)
            {
                x = 0;
                y += size.cy + 2;
            }
            ExtTextOutA(hdc, x, y, 2, 0, str, 1, 0);

            m_glyphs[first].m_page = (dword)slot;
            m_glyphs[first].m_rect.left = 0;
            m_glyphs[first].m_rect.top = 0;
            m_glyphs[first].m_rect.right = size.cx;
            m_glyphs[first].m_rect.bottom = size.cy;
            // The reference offsets v0 by half the width and u1 by half the
            // height; preserve the original swap.
            m_glyphs[first].m_uv.m_u0 = (float)x / fWidth + halfW;
            m_glyphs[first].m_uv.m_v0 = (float)y / fHeight + halfW;
            m_glyphs[first].m_uv.m_u1 = (float)(x + size.cx) / fWidth + halfH;
            m_glyphs[first].m_uv.m_v1 = (float)(y + size.cy) / fHeight + halfH;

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
    if (start <= last)
    {
        for (unsigned int i = start; i <= last; ++i)
            m_glyphs[i].m_textureHandle = (dword)handle;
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

    int italic;
    if ((byte)flags & 1)
        italic = 1;
    else
        italic = 0;
    int weight;
    if (flags & 2)
        weight = 700;
    else
        weight = 0;
    HFONT font = CreateFontA(height, 0, 0, 0, weight, italic, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, VARIABLE_PITCH, faceName);
    if (!font)
        return 0;

    HGDIOBJ oldFont = SelectObject(dc, font);
    SetTextColor(dc, 0xFFFFFF);
    SetBkColor(dc, 0);
    SetTextAlign(dc, TA_LEFT | TA_TOP);

    unsigned int areaSum = 0;
    SIZE size;
    char str[2];
    str[1] = 0;
    ZeroMemory(&size, sizeof(size));
    for (int charCode = 32; charCode < 256; ++charCode)
    {
        str[0] = (char)charCode;
        GetTextExtentPoint32A(dc, str, 1, &size);
        areaSum += size.cx * size.cy;
    }

    int side = (int)(floor(sqrt((double)(int)areaSum)) + g_d_one);

    unsigned int factor = (unsigned int)side;
    unsigned int bit = 0x80000000u;
    int bitIndex;
    for (bitIndex = 0; bitIndex < 32; ++bitIndex)
    {
        if ((factor & bit) != 0)
        {
            if (bit < factor)
                factor = bit * 2;
            else
                factor = bit;
            break;
        }
        bit >>= 1;
    }

    wsprintfA(m_faceKey, g_strFormatStringIntIntAlt, faceName, pointSize, flags);

    if (m_maxTextureSize > 0)
    {
        if (factor > (unsigned int)m_maxTextureSize)
        {
            m_atlasWidth = m_maxTextureSize;
            m_atlasHeight = m_maxTextureSize;

            int page = 0;
            unsigned int startChar = 32;
            while (startChar != 0)
            {
                if (page >= 4)
                {
                    SelectObject(dc, oldFont);
                    DeleteDC(dc);
                    DeleteObject(font);
                    return 0;
                }

                unsigned int limit = m_maxTextureSize;
                unsigned int x = 0;
                unsigned int y = 0;
                bool overflow = false;
                int start = startChar;
                unsigned int current = startChar & 0xFF;

                while (current <= 0xFF)
                {
                    char ch = (char)current;
                    SIZE extent;
                    GetTextExtentPoint32A(dc, &ch, 1, &extent);

                    if (extent.cy + 1 + y > limit)
                    {
                        startChar = current;
                        overflow = true;
                        break;
                    }
                    if (extent.cx + 1 + x > limit)
                    {
                        y = extent.cy + 2 + y;
                        x = 0;
                    }
                    ++current;
                    x = x + 2 + extent.cx;
                }
                if (!overflow)
                    startChar = 0;
                BuildAtlasPage(dc, page, start, 0xFF, m_maxTextureSize, m_maxTextureSize);
                ++page;
            }
        }
        else
        {
            BuildAtlasPage(dc, 0, 0x20, 0xFF, (int)factor, (int)factor);
            m_atlasWidth = (int)factor;
            m_atlasHeight = (int)factor;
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

    static const D3DRENDERSTATETYPE s_renderStates[6] = {D3DRENDERSTATE_CULLMODE, D3DRENDERSTATE_ALPHATESTENABLE,
                                                         D3DRENDERSTATE_ALPHAREF, D3DRENDERSTATE_ALPHAFUNC,
                                                         D3DRENDERSTATE_ZENABLE,  D3DRENDERSTATE_ALPHABLENDENABLE};
    static const D3DTEXTURESTAGESTATETYPE s_stageStates[7] = {D3DTSS_COLOROP,  D3DTSS_COLORARG1, D3DTSS_COLORARG2,
                                                              D3DTSS_ALPHAOP,  D3DTSS_ALPHAARG1, D3DTSS_MINFILTER,
                                                              D3DTSS_MAGFILTER};

    DWORD oldRenderStates[6];
    DWORD oldStageStates[7];

    int i;
    for (i = 0; i < 6; ++i)
    {
        m_device->lpVtbl->GetRenderState(m_device, s_renderStates[i], &oldRenderStates[i]);
    }

    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHATESTENABLE, 0);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ALPHABLENDENABLE, 1);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_ZENABLE, 0);

    for (i = 0; i < 7; ++i)
    {
        m_device->lpVtbl->GetTextureStageState(m_device, 0, s_stageStates[i], &oldStageStates[i]);
    }

    m_device->lpVtbl->SetTextureStageState(m_device, 0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    m_device->lpVtbl->SetTextureStageState(m_device, 0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    m_device->lpVtbl->SetTextureStageState(m_device, 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_SRCBLEND, D3DBLEND_INVSRCALPHA);
    m_device->lpVtbl->SetRenderState(m_device, D3DRENDERSTATE_DESTBLEND, D3DBLEND_SRCALPHA);

    int advance = 0;
    while (*text)
    {
        advance += DrawGlyph(*text, x + advance, y);
        ++text;
    }

    for (i = 0; i < 7; ++i)
    {
        m_device->lpVtbl->SetTextureStageState(m_device, 0, s_stageStates[i], oldStageStates[i]);
    }
    for (i = 0; i < 6; ++i)
    {
        m_device->lpVtbl->SetRenderState(m_device, s_renderStates[i], oldRenderStates[i]);
    }
    return advance;
}

// 0x40D210: draw one glyph and return the clipped advance width.
int FontTexturePage::DrawGlyph(unsigned char ch, int x, int y)
{
    if (!m_device || ch < 0x20 || ch >= 0x100)
        return 0;

    if (m_currentTextureHandle != m_glyphs[ch].m_textureHandle)
    {
        lpContext->BindTexture((int)m_glyphs[ch].m_textureHandle, 0);
        m_currentTextureHandle = m_glyphs[ch].m_textureHandle;
    }

    m_uv = m_glyphs[ch].m_uv;
    m_glyphRectTemp = m_glyphs[ch].m_rect;
    OffsetRect(&m_glyphRectTemp, x, y);

    if (m_clipEnabled)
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

    // Triangle 1: (left, top), (left, bottom), (right, top)
    m_vertices[0].m_x = (float)m_glyphRectTemp.left;
    m_vertices[0].m_y = (float)m_glyphRectTemp.top;
    m_vertices[1].m_x = (float)m_glyphRectTemp.left;
    m_vertices[1].m_y = (float)m_glyphRectTemp.bottom;
    m_vertices[2].m_x = (float)m_glyphRectTemp.right;
    m_vertices[2].m_y = (float)m_glyphRectTemp.top;

    // Triangle 2: (right, top), (left, bottom), (right, bottom)
    m_vertices[3].m_x = (float)m_glyphRectTemp.right;
    m_vertices[3].m_y = (float)m_glyphRectTemp.top;
    m_vertices[4].m_x = (float)m_glyphRectTemp.left;
    m_vertices[4].m_y = (float)m_glyphRectTemp.bottom;
    m_vertices[5].m_x = (float)m_glyphRectTemp.right;
    m_vertices[5].m_y = (float)m_glyphRectTemp.bottom;

    m_vertices[0].m_u = m_uv.m_u0;
    m_vertices[0].m_v = m_uv.m_v0;
    m_vertices[1].m_u = m_uv.m_u0;
    m_vertices[1].m_v = m_uv.m_v1;
    m_vertices[2].m_u = m_uv.m_u1;
    m_vertices[2].m_v = m_uv.m_v0;
    m_vertices[3].m_u = m_uv.m_u1;
    m_vertices[3].m_v = m_uv.m_v0;
    m_vertices[4].m_u = m_uv.m_u0;
    m_vertices[4].m_v = m_uv.m_v1;
    m_vertices[5].m_u = m_uv.m_u1;
    m_vertices[5].m_v = m_uv.m_v1;

    ENGINE_RENDERER *renderer = ViewAs<ENGINE_RENDERER>(m_device);
    renderer->m_vtable->m_drawPrimitive(renderer, 4, 0x1C4, m_vertices, 6, 28);

    return m_glyphRectTemp.right - m_glyphRectTemp.left;
}

// 0x40D520: width of text with the GDI atlas font.
int FontTexturePage::MeasureText(byte *text)
{
    int total = 0;
    for (int i = 0; text[i]; i++)
    {
        if (text[i] >= 0x20 && text[i] < 0x100)
            total += m_glyphs[text[i]].m_rect.right - m_glyphs[text[i]].m_rect.left;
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
