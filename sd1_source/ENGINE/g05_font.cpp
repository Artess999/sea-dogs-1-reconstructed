#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "g05_gdi.h"

// ---------------------------------------------------------------------------
// ENGINE_FONT_MANAGER methods (global g_fontManager, 0x711F78).
// ---------------------------------------------------------------------------

// 0x40D680: get a loaded font by slot index.
ENGINE_FONT_DATA * ENGINE_FONT_MANAGER::GetFont(int index)
{
    if (index < 0 || index >= 0x100)
        return 0;
    return m_fonts[index];
}

// 0x40D6A0: load (or reference) a bitmap font resource.
int ENGINE_FONT_MANAGER::LoadFont(const char * name, const char * fileName)
{
    if (!name || !fileName)
        return -1;

    for (int i = 0; i < 0x100; ++i)
    {
        ENGINE_FONT_DATA * existing = m_fonts[i];
        if (existing && strcmp(existing->m_fontName, name) == 0)
        {
            ++existing->m_refCount;
            return i;
        }
    }

    int slot;
    for (slot = 0; slot < 0x100; ++slot)
    {
        if (!m_fonts[slot])
            break;
    }
    if (slot >= 0x100)
        return -1;

    ENGINE_FONT_DATA * font = new ENGINE_FONT_DATA;
    m_fonts[slot] = font;
    if (!font)
        return -1;

    strcpy(font->m_fontName, name);
    strcpy(font->m_fileName, fileName);

    int handle = lpContext->LoadTextureResource(font->m_fontName);
    font->m_textureHandle = handle;
    if (handle < 0)
    {
        delete font;
        m_fonts[slot] = 0;
        return -1;
    }

    char path[260];
    strcpy(path, aResourceTextur_1);
    strcat(path, font->m_fileName);

    HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0,
                              OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
    {
        delete font;
        m_fonts[slot] = 0;
        return -1;
    }

    DWORD fileSize = GetFileSize(file, 0);
    if (fileSize == 0xFFFFFFFFu)
    {
        CloseHandle(file);
        delete font;
        m_fonts[slot] = 0;
        return -1;
    }

    DWORD read = 0;
    if (!ReadFile(file, font, fileSize, &read, 0))
    {
        CloseHandle(file);
        delete font;
        m_fonts[slot] = 0;
        return -1;
    }

    CloseHandle(file);
    font->m_fontHeight = (int)((double)font->m_glyphs[0].m_y0 * 256.0 -
                               (double)font->m_glyphs[0].m_y1 * 256.0);
    font->m_refCount = 1;
    font->m_spacing = 0;
    return slot;
}

// 0x40D9B0: draw one glyph as two textured triangles.
int ENGINE_FONT_MANAGER::DrawGlyphQuad(int fontIndex, float * position,
                                       unsigned char ch)
{
    if (fontIndex < 0 || fontIndex >= 0x100)
        return 0;
    ENGINE_FONT_DATA * font = m_fonts[fontIndex];
    if (!font)
        return 0;

    unsigned char glyphIndex = font->m_charMap[ch];
    if ((int)glyphIndex > font->m_glyphCount)
        return 0;

    m_tempRect.left = 0.0f;
    m_tempRect.top = 0.0f;
    m_tempRect.right = 0.0f;
    m_tempRect.bottom = 0.0f;

    ENGINE_GLYPH_BOUNDS * bounds = &font->m_glyphs[glyphIndex];
    m_glyphRect.left = bounds->m_x0;
    m_glyphRect.right = bounds->m_x1;
    m_glyphRect.bottom = bounds->m_y0;
    m_glyphRect.top = bounds->m_y1;

    m_glyphRect.right = m_glyphRect.right + 0.00390625f;
    float width = (m_glyphRect.right - m_glyphRect.left) * m_scaleX * 256.0f;
    m_tempRect.right = width;
    m_tempRect.bottom = (m_glyphRect.bottom - m_glyphRect.top) *
                        m_scaleY * 256.0f;

    int roundedWidth = (int)width;

    m_tempRect.Offset(position[0], position[3]);

    if (m_tempRect.left > m_clipRect.right)
        return roundedWidth;
    if (m_tempRect.right < m_clipRect.left)
        return roundedWidth;
    if (m_tempRect.top > m_clipRect.bottom)
        return roundedWidth;
    if (m_tempRect.bottom < m_clipRect.top)
        return roundedWidth;

    if (m_tempRect.top < m_clipRect.top)
    {
        float delta = m_clipRect.top - m_tempRect.top;
        m_tempRect.top = m_clipRect.top;
        m_glyphRect.top = m_glyphRect.top + delta * 0.00390625f;
    }
    if (m_tempRect.bottom > m_clipRect.bottom)
    {
        float delta = m_tempRect.bottom - m_clipRect.bottom;
        m_tempRect.bottom = m_clipRect.bottom;
        m_glyphRect.bottom = m_glyphRect.bottom - delta * 0.00390625f;
    }
    if (m_tempRect.right > m_clipRect.right)
    {
        float delta = m_tempRect.right - m_clipRect.right;
        m_tempRect.right = m_clipRect.right;
        m_glyphRect.right = m_glyphRect.right + delta * 0.00390625f;
    }

    m_glyphRect.Offset(0.0015625f, 0.0015625f);

    float left = m_tempRect.left;
    float right = m_tempRect.right;
    float bottom = m_tempRect.bottom;
    float top = m_tempRect.top;
    float u0 = m_glyphRect.left;
    float v0 = m_glyphRect.top;
    float u1 = m_glyphRect.right;
    float v1 = m_glyphRect.bottom;

    // Triangle 1: (left,top), (left,bottom), (right,top)
    m_vertices[0].m_x = left;  m_vertices[0].m_y = top;
    m_vertices[0].m_u = u0;    m_vertices[0].m_v = v0;
    m_vertices[1].m_x = left;  m_vertices[1].m_y = bottom;
    m_vertices[1].m_u = u0;    m_vertices[1].m_v = v1;
    m_vertices[2].m_x = right; m_vertices[2].m_y = top;
    m_vertices[2].m_u = u1;    m_vertices[2].m_v = v0;

    // Triangle 2: (right,top), (left,bottom), (right,bottom)
    m_vertices[3].m_x = right; m_vertices[3].m_y = top;
    m_vertices[3].m_u = u1;    m_vertices[3].m_v = v0;
    m_vertices[4].m_x = left;  m_vertices[4].m_y = bottom;
    m_vertices[4].m_u = u0;    m_vertices[4].m_v = v1;
    m_vertices[5].m_x = right; m_vertices[5].m_y = bottom;
    m_vertices[5].m_u = u1;    m_vertices[5].m_v = v1;

    ENGINE_G12_RENDERER * g12 = ViewAs<ENGINE_G12_RENDERER>(lpContext);
    g12->DrawProjectedTriangles((const ENGINE_G12_VERTEX *)m_vertices,
                                font->m_textureHandle);
    g12->DrawProjectedTriangles((const ENGINE_G12_VERTEX *)&m_vertices[3],
                                font->m_textureHandle);

    return roundedWidth;
}

// 0x40DD30: measure one word (stops at space, CR, LF or NUL).
int ENGINE_FONT_MANAGER::MeasureWord(int fontIndex, const char * text)
{
    if (fontIndex < 0 || fontIndex >= 0x100)
        return 0;
    ENGINE_FONT_DATA * font = m_fonts[fontIndex];
    if (!font)
        return 0;

    double total = 0.0;
    const unsigned char * p = (const unsigned char *)text;
    while (*p)
    {
        unsigned char c = *p;
        if (c == ' ' || c == '\r' || c == '\n' || c == 0)
            break;

        unsigned char glyphIndex = font->m_charMap[c];
        ENGINE_GLYPH_BOUNDS * bounds = &font->m_glyphs[glyphIndex];
        m_glyphRect.left = bounds->m_x0;
        m_glyphRect.right = bounds->m_x1;
        m_glyphRect.bottom = bounds->m_y0;
        m_glyphRect.top = bounds->m_y1;
        m_tempRect.left = 0.0f;
        m_tempRect.top = 0.0f;

        float width = (m_glyphRect.right - m_glyphRect.left) * 256.0f;
        m_tempRect.right = width;
        m_tempRect.bottom = (m_glyphRect.bottom - m_glyphRect.top) * 256.0f;

        if ((int)glyphIndex < font->m_glyphCount)
            total += (double)width;

        ++p;
    }
    return (int)total;
}

// 0x40DE30: measure a whole string (space included, +1 pixel per glyph).
int ENGINE_FONT_MANAGER::MeasureText(int fontIndex, const char * text)
{
    if (fontIndex < 0 || fontIndex >= 0x100)
        return 0;
    ENGINE_FONT_DATA * font = m_fonts[fontIndex];
    if (!font)
        return 0;

    double total = 0.0;
    const unsigned char * p = (const unsigned char *)text;
    while (*p)
    {
        unsigned char glyphIndex = font->m_charMap[*p];
        ENGINE_GLYPH_BOUNDS * bounds = &font->m_glyphs[glyphIndex];
        m_glyphRect.left = bounds->m_x0;
        m_glyphRect.right = bounds->m_x1;
        m_glyphRect.bottom = bounds->m_y0;
        m_glyphRect.top = bounds->m_y1;
        m_tempRect.left = 0.0f;
        m_tempRect.top = 0.0f;

        float width = (m_glyphRect.right - m_glyphRect.left) * 256.0f + 1.0f;
        m_tempRect.right = width;
        m_tempRect.bottom = (m_glyphRect.bottom - m_glyphRect.top) * 256.0f;

        if ((int)glyphIndex < font->m_glyphCount)
            total += (double)width;

        ++p;
    }
    return (int)total;
}

// 0x40DF20: draw a string scaled into a rectangle.
void ENGINE_FONT_MANAGER::DrawText(int fontIndex, float * rect,
                                   const char * text, int flags)
{
    if (fontIndex < 0 || fontIndex >= 0x100)
        return;
    ENGINE_FONT_DATA * font = m_fonts[fontIndex];
    if (!font)
        return;

    if (flags & 1)
    {
        float width = rect[1] - rect[0];
        int measured = MeasureText(fontIndex, text);
        m_scaleX = (float)((double)width / (double)measured);
        m_scaleY = (float)((double)(rect[2] - rect[3]) /
                           (double)font->m_fontHeight);
    }
    else
    {
        m_scaleX = 1.0f;
        m_scaleY = 1.0f;
    }

    static const int s_states[3] = { 23, 18, 17 };
    static const int s_values[3] = { 8, 1, 1 };

    ENGINE_CONTEXT * g04 = ViewAs<ENGINE_CONTEXT>(lpContext);
    int results[3];
    dword oldValues[3];
    int i;
    for (i = 0; i < 3; ++i)
        results[i] = g04->GetRenderState(s_states[i], &oldValues[i]);
    for (i = 0; i < 3; ++i)
        g04->SetRenderState(s_states[i], (dword)s_values[i]);

    if (text)
    {
        const unsigned char * p = (const unsigned char *)text;
        float x = rect[0];
        float y = rect[3];
        while (*p)
        {
            float pos[4];
            pos[0] = x * m_scaleX;
            pos[3] = y;
            int advance = DrawGlyphQuad(fontIndex, pos, *p);
            x = (float)((double)advance + (double)x);
            ++p;
        }
    }

    for (i = 0; i < 3; ++i)
    {
        if (!results[i])
            g04->SetRenderState(s_states[i], oldValues[i]);
    }
}

// 0x40E0B0: word-wrap a string, writing byte offsets of line starts.
int ENGINE_FONT_MANAGER::WrapText(int fontIndex, void ** lineStarts,
                                  const char * text)
{
    int count = 0;
    *lineStarts = m_lineStarts;

    if (fontIndex < 0 || fontIndex >= 0x100)
        return 0;
    if (!m_fonts[fontIndex])
        return 0;

    const unsigned char * p = (const unsigned char *)text;
    int charIndex = 0;
    float lineOrigin = m_clipRect.left + 1.0f;
    float lineX = lineOrigin;

    if (*p)
    {
        int * out = m_lineStarts;
        do
        {
            int wordWidth = MeasureWord(fontIndex, (const char *)p);
            if ((float)wordWidth + lineX >= m_clipRect.right)
            {
                ++count;
                *out++ = charIndex;
                if (count >= 0x400)
                    return 0;
                lineX = lineOrigin;
            }

            ENGINE_FONT_DATA * font = m_fonts[fontIndex];
            unsigned char glyphIndex = font->m_charMap[*p];
            if ((int)glyphIndex <= font->m_glyphCount)
            {
                ENGINE_GLYPH_BOUNDS * bounds = &font->m_glyphs[glyphIndex];
                float width = (bounds->m_x1 - bounds->m_x0) * 256.0f;
                lineX = width + (float)font->m_spacing + lineX;
            }

            char next = (char)*++p;
            ++charIndex;
            if (!next)
                break;
        }
        while (1);
    }

    return count;
}
