#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "g05_gdi.h"

// ---------------------------------------------------------------------------
// Shared render scratch vertex (same layout as G12's ENGINE_G12_VERTEX) and
// area accumulator.  Both are owned by other translation units.
// ---------------------------------------------------------------------------
extern ENGINE_G12_VERTEX g_screenVertices[256]; // 0x44FF58 (g12_math.cpp)
extern float dword_44D5CC;                      // 0x44D5CC (g04_data.cpp)

static int g_lastGamma = 1;                     // 0x436EA8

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
void ENGINE_CONTEXT::DrawSpriteQuads(int unused, int textureId,
                                           int gridWidth, int gridHeight,
                                           int count,
                                           ENGINE_SPRITE_INSTANCE * sprites)
{
    (void)unused;

    float invW = 1.0f / (float)gridWidth;
    float invH = 1.0f / (float)gridHeight;

    ((ENGINE_CONTEXT *)lpContext)->BindTexture(textureId, 0);

    ENGINE_RENDERER * renderer = m_renderer;
    renderer->m_vtable->m_setRenderState(renderer, 0x16, 1);

    if (count > 0)
    {
        for (int i = 0; i < count; ++i)
        {
            ENGINE_SPRITE_INSTANCE * sprite = &sprites[i];

            int cell = sprite->m_cell;
            float u0 = (float)(cell % gridWidth) * invW;
            float v0 = (float)(cell / gridWidth) * invH;
            float u1 = u0 + invW;
            float v1 = v0 + invH;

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

            if (!((float)m_screenWidth > x0 && x1 >= 0.0f &&
                  y0 < m_clipBottom && y1 >= m_clipTop))
                continue;

            if (x0 < m_clipLeft)
            {
                u0 = (m_clipLeft + 0.5f - x0) * invW * 0.5f / half + u0;
                x0 = m_clipLeft + 0.5f;
            }
            if (y0 < m_clipTop)
            {
                v0 = (m_clipTop + 0.5f - y0) * invH * 0.5f / half + v0;
                y0 = m_clipTop + 0.5f;
            }
            if (x1 > m_clipRight)
            {
                u1 = u1 - (x1 - m_clipRight + 0.5f) * invW * 0.5f / half;
                x1 = m_clipRight - 0.5f;
            }
            if (y1 > m_clipBottom)
            {
                v1 = v1 - (y1 - m_clipBottom + 0.5f) * invH * 0.5f / half;
                y1 = m_clipBottom - 0.5f;
            }

            ENGINE_G12_VERTEX * vtx = g_screenVertices;
            for (int v = 0; v < 6; ++v)
            {
                vtx[v].z = z;
                vtx[v].rhw = w;
                vtx[v].color0 = color;
                vtx[v].color1 = 0xFF000000;
            }

            // First triangle: top-left, top-right, bottom-right.
            vtx[0].x = x0; vtx[0].y = y0; vtx[0].u = u0; vtx[0].v = v0;
            vtx[1].x = x1; vtx[1].y = y0; vtx[1].u = u1; vtx[1].v = v0;
            vtx[2].x = x1; vtx[2].y = y1; vtx[2].u = u1; vtx[2].v = v1;
            // Second triangle: top-left, bottom-right, bottom-left.
            vtx[3].x = x0; vtx[3].y = y0; vtx[3].u = u0; vtx[3].v = v0;
            vtx[4].x = x1; vtx[4].y = y1; vtx[4].u = u1; vtx[4].v = v1;
            vtx[5].x = x0; vtx[5].y = y1; vtx[5].u = u0; vtx[5].v = v1;

            float area = (x1 - x0) * (y1 - y0);
            if (dword_44D5CC < 240000.0f || area < 4800.0f)
                SendEntityCommand((dword)g_screenVertices, 6, (dword)textureId);
            dword_44D5CC += area;
        }
    }

    renderer = m_renderer;
    renderer->m_vtable->m_setRenderState(renderer, 0x16, 3);
}

// ---------------------------------------------------------------------------
// 0x40C790: rebuild and upload the gamma ramp when the gamma value changes.
// ---------------------------------------------------------------------------
int ENGINE_CONTEXT::SetGamma(float gamma)
{
    if (gamma == 1.0f && g_lastGamma == 1)
        return 0;

    g_lastGamma = (int)gamma;
    double inv = 1.0 / (double)gamma;

    word ramp[3 * 256];
    for (int i = 0; i < 256; ++i)
    {
        double value = pow((double)i * 0.00392156862745098, inv) * 65535.0;
        word entry = (word)(int)value;
        ramp[i] = entry;
        ramp[256 + i] = entry;
        ramp[512 + i] = entry;
    }

    ENGINE_RENDERER * device = m_gammaDevice;
    return device->m_vtable->m_setGammaRamp(device, 0, ramp);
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
    m_unk24 = 0;
    m_unk3C = 0;

    for (int i = 0; i < 4; ++i)
    {
        m_textureHandle[i] = 0xFFFFFFFF;
        m_textureBuffer[i] = -1;
    }

    m_unk2A58 = 0;
    m_unk2A5C = 0;
    m_surfaceWidth = -1;
    m_surfaceHeight = -1;
    m_maxTextureSize = -1;
}

// 0x40C8A0
FontTexturePage::~FontTexturePage()
{
    for (int i = 0; i < 4; ++i)
    {
        if (m_textureBuffer[i] >= 0)
            ((ENGINE_CONTEXT *)lpContext)->FreeTexture(m_textureBuffer[i]);
    }
}

// 0x40C8D0
void FontTexturePage::AttachDevice(void * device)
{
    ENGINE_RENDERER * renderer = (ENGINE_RENDERER *)device;
    m_device = renderer;

    memset(m_glyphs, 0, 0x2800);
    memset(m_vertices, 0, 0xC0);

    for (int i = 0; i < 6; ++i)
    {
        m_vertices[i].m_a = 0.9999899864196777f;
        m_vertices[i].m_b = 0.5f;
        m_vertices[i].m_rgb = m_color;
        m_vertices[i].m_alpha = 0xFF000000;
        m_vertices[i].m_u = 0.0f;
        m_vertices[i].m_v = 0.0f;
    }

    if (renderer)
    {
        dword desc1[0x3F];
        dword desc2[0x3F];
        memset(desc1, 0, sizeof(desc1));
        memset(desc2, 0, sizeof(desc2));
        desc1[0] = 0xFC;
        desc2[0] = 0xFC;

        int result = renderer->m_vtable->m_getMode(renderer, desc1, desc2);
        if (result == 0)
        {
            m_surfaceWidth = (int)desc1[45];
            m_surfaceHeight = (int)desc1[46];
            m_maxTextureSize = m_surfaceWidth;
            if (m_surfaceWidth > m_surfaceHeight)
                m_maxTextureSize = m_surfaceHeight;
        }
    }
}

// 0x40C9B0: build one engine texture from a 32-bit GDI DIB.
int FontTexturePage::CreatePageTexture(int slot, int width, int height,
                                      void * bits)
{
    char name[256];
    wsprintfA(name, aSrD, m_faceKey, slot);

    ENGINE_CONTEXT * g03 = (ENGINE_CONTEXT *)lpContext;
    ENGINE_CONTEXT * g04 = (ENGINE_CONTEXT *)lpContext;
    int result = g03->CreateTextureResource(name, 1, width, height, 2,
                                             &m_textureBuffer[slot]);
    m_textureHandle[slot] = (dword)result;
    if (result < 0)
    {
        if (m_textureBuffer[slot] >= 0)
            g04->FreeTexture(m_textureBuffer[slot]);
        m_textureBuffer[slot] = -1;
        return -1;
    }

    dword w = 0;
    dword h = 0;
    dword format = 0;
    void * lockBits = g04->GetTextureInfo(m_textureBuffer[slot],
                                           &w, &h, &format);
    if (!lockBits)
    {
        g04->FreeTexture(m_textureBuffer[slot]);
        m_textureBuffer[slot] = -1;
        return -1;
    }

    int italic = ((m_flags & 0xFF) >> 2) & 1;
    word * destBase = (word *)lockBits;
    const byte * srcBase = (const byte *)bits;

    int pixelToggle = 1;
    int rowToggle = 1;
    for (int row = 0; row < (int)h; ++row)
    {
        word * dest = destBase;
        for (int col = 0; col < (int)w; ++col)
        {
            const byte * src = srcBase + 4 * (col + w * row);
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
        destBase += (int)w;
    }

    g04->TextureSlotUnused(m_textureBuffer[slot]);
    g04->BindTextureSlot((int)m_textureHandle[slot], m_textureBuffer[slot]);
    g03->BindTexture((int)m_textureHandle[slot], 0);
    return (int)m_textureHandle[slot];
}

// 0x40CB70: render a contiguous range of characters into a DIB and create the
// atlas page texture from it.
int FontTexturePage::BuildAtlasPage(HDC hdc, int slot, int firstChar,
                                   int lastChar, int width, int height)
{
    BITMAPINFO pbmi;
    memset(&pbmi, 0, sizeof(BITMAPINFOHEADER));
    pbmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    pbmi.bmiHeader.biWidth = width;
    pbmi.bmiHeader.biHeight = -height;
    pbmi.bmiHeader.biPlanes = 1;
    pbmi.bmiHeader.biBitCount = 32;
    pbmi.bmiHeader.biCompression = BI_RGB;

    void * ppvBits = 0;
    HGDIOBJ hBitmap = CreateDIBSection(hdc, &pbmi, DIB_RGB_COLORS,
                                       &ppvBits, 0, 0);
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
        for (int c = startChar; c <= endChar; ++c)
        {
            ch = (char)c;
            SIZE size;
            GetTextExtentPoint32A(hdc, &ch, 1, &size);

            if (size.cx + x + 2 > width)
            {
                x = 0;
                y += size.cy + 2;
            }
            ExtTextOutA(hdc, x, y, 2, 0, &ch, 1, 0);

            ENGINE_GDIFONT_GLYPH * glyph = &m_glyphs[(unsigned char)c];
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
        for (int c = startChar; c <= endChar; ++c)
            m_glyphs[(unsigned char)c].m_textureHandle = (dword)handle;
    }
    return 1;
}

// 0x40CDD0: create the GDI font and build its glyph atlas pages.
int FontTexturePage::Load(const char * faceName, int pointSize, int flags)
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
    HFONT font = CreateFontA(height, 0, 0, 0, weight, italic, 0, 0,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, faceName);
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
    for (int c = 32; c < 256; ++c)
    {
        str[0] = (char)c;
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

    wsprintfA(m_faceKey, aSDD_0, faceName, pointSize, flags);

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
int FontTexturePage::Draw(int a2, int dy, byte * a4)
{
    ENGINE_CONTEXT * g03 = (ENGINE_CONTEXT *)lpContext;
    g03->BindTexture((int)m_textureHandle[0], 0);
    m_currentTextureHandle = m_textureHandle[0];

    static const dword s_renderStates[6] =
        { 0x16, 0x0F, 0x18, 0x19, 0x07, 0x1B };
    static const dword s_stageStates[7] =
        { 0x01, 0x02, 0x03, 0x04, 0x05, 0x11, 0x10 };

    dword oldRenderStates[6];
    dword oldStageStates[7];

    ENGINE_RENDERER * renderer = m_device;
    int i;
    for (i = 0; i < 6; ++i)
    {
        renderer->m_vtable->m_getRenderState(renderer, (int)s_renderStates[i],
                                             (int *)&oldRenderStates[i]);
    }

    renderer->m_vtable->m_setRenderState(renderer, 0x16, 1);
    renderer->m_vtable->m_setRenderState(renderer, 0x0F, 0);
    renderer->m_vtable->m_setRenderState(renderer, 0x1B, 1);
    renderer->m_vtable->m_setRenderState(renderer, 0x07, 0);

    for (i = 0; i < 7; ++i)
    {
        renderer->m_vtable->m_getTextureStageState(renderer, 0,
                                                   (int)s_stageStates[i],
                                                   (int *)&oldStageStates[i]);
    }

    renderer->m_vtable->m_setTextureStageState(renderer, 0, 1, 4);
    renderer->m_vtable->m_setTextureStageState(renderer, 0, 2, 2);
    renderer->m_vtable->m_setTextureStageState(renderer, 0, 3, 0);
    renderer->m_vtable->m_setRenderState(renderer, 0x13, 6);
    renderer->m_vtable->m_setRenderState(renderer, 0x14, 5);

    int advance = 0;
    if (a4 && *a4)
    {
        const unsigned char * p = (const unsigned char *)a4;
        for (; *p; ++p)
            advance += DrawGlyph(*p, a2 + advance, dy);
    }

    for (i = 0; i < 7; ++i)
    {
        renderer->m_vtable->m_setTextureStageState(renderer, 0,
                                                   (int)s_stageStates[i],
                                                   (int)oldStageStates[i]);
    }
    for (i = 0; i < 6; ++i)
    {
        renderer->m_vtable->m_setRenderState(renderer, (int)s_renderStates[i],
                                             (int)oldRenderStates[i]);
    }
    return advance;
}

// 0x40D210: draw one glyph and return the clipped advance width.
int FontTexturePage::DrawGlyph(unsigned char ch, int x, int y)
{
    if (!m_device || ch < 0x20 || ch >= 0x100)
        return 0;

    ENGINE_GDIFONT_GLYPH * glyph = &m_glyphs[ch];
    if (m_currentTextureHandle != glyph->m_textureHandle)
    {
        ((ENGINE_CONTEXT *)lpContext)->BindTexture((int)glyph->m_textureHandle, 0);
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
    float u0 = m_uv.m_u0;
    float v0 = m_uv.m_v0;
    float u1 = m_uv.m_u1;
    float v1 = m_uv.m_v1;

    // Triangle 1: (left, top), (left, bottom), (right, top)
    m_vertices[0].m_x = left;  m_vertices[0].m_y = top;
    m_vertices[0].m_u = u0;    m_vertices[0].m_v = v0;
    m_vertices[1].m_x = left;  m_vertices[1].m_y = bottom;
    m_vertices[1].m_u = u0;    m_vertices[1].m_v = v1;
    m_vertices[2].m_x = right; m_vertices[2].m_y = top;
    m_vertices[2].m_u = u1;    m_vertices[2].m_v = v0;

    // Triangle 2: (right, top), (left, bottom), (right, bottom)
    m_vertices[3].m_x = right; m_vertices[3].m_y = top;
    m_vertices[3].m_u = u1;    m_vertices[3].m_v = v0;
    m_vertices[4].m_x = left;  m_vertices[4].m_y = bottom;
    m_vertices[4].m_u = u0;    m_vertices[4].m_v = v1;
    m_vertices[5].m_x = right; m_vertices[5].m_y = bottom;
    m_vertices[5].m_u = u1;    m_vertices[5].m_v = v1;

    ENGINE_RENDERER * renderer = m_device;
    renderer->m_vtable->m_drawPrimitive(renderer, 4, 0x1C4,
                                        m_vertices, 6, 28);

    return m_glyphRectTemp.right - m_glyphRectTemp.left;
}

// 0x40D4D0: set the text colour for the six vertices.
dword FontTexturePage::SetColor(byte r, byte g, byte b)
{
    dword color = 0xFF000000u;
    color |= ((dword)(r & 0xFF)) << 16;
    color |= ((dword)(g & 0xFF)) << 8;
    color |= ((dword)(b & 0xFF));
    m_color = color;
    for (int i = 0; i < 6; ++i)
        m_vertices[i].m_rgb = color;
    return (dword)(&m_unk2928[0]);
}

// 0x40D520: width of text with the GDI atlas font.
int FontTexturePage::MeasureText(byte * text)
{
    int total = 0;
    if (!text)
        return 0;
    const unsigned char * p = (const unsigned char *)text;
    while (*p)
    {
        unsigned char ch = *p++;
        if (ch >= 0x20 && ch < 0x100)
        {
            ENGINE_GDIFONT_GLYPH * glyph = &m_glyphs[ch];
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
