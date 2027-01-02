#ifndef CINTERFACE
#define CINTERFACE
#endif
#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "g05_gdi.h"

#define ENGINE_FONT_RENDER_STATE_COUNT 3

static void ReleaseFontTextureSlot(int slot)
{
    if (!lpContext || slot < 0 || slot >= (int)(ENGINE_TEXTURE_SLOT_CAPACITY))
    {
        return;
    }
    ENGINE_TEXTURE_ENTRY *entry = &lpContext->m_textureSlots[slot];
    if (entry->m_texture)
    {
        IDirect3DTexture2_Release(entry->m_texture);
        entry->m_texture = 0;
    }
    if (entry->m_surface)
    {
        IDirectDrawSurface4_Release(entry->m_surface);
        entry->m_surface = 0;
    }
    entry->m_data = 0;
    entry->m_name[0] = 0;
    entry->m_lastUsedFrame = -1;
}

ENGINE_FONT_DATA *ENGINE_FONT_MANAGER::GetFont(int index)
{
    if (index < 0 || index >= (int)(ENGINE_FONT_CAPACITY))
        return 0;
    return m_fonts[index];
}

int ENGINE_FONT_MANAGER::LoadFont(const char *name, const char *fileName)
{
    if (!name)
        return INVALID_FONT;
    if (!fileName)
        return INVALID_FONT;

    for (int i = 0; i < (int)(ENGINE_FONT_CAPACITY); ++i)
    {
        if (m_fonts[i] && strcmp(m_fonts[i]->m_fontName, name) == 0)
        {
            ++m_fonts[i]->m_refCount;
            return i;
        }
    }

    int slot;
    for (slot = 0; slot < (int)(ENGINE_FONT_CAPACITY); ++slot)
    {
        if (!m_fonts[slot])
            break;
    }
    if (slot >= (int)(ENGINE_FONT_CAPACITY))
        return INVALID_FONT;

    m_fonts[slot] = new ENGINE_FONT_DATA;
    if (!m_fonts[slot])
        return INVALID_FONT;

    strcpy(m_fonts[slot]->m_fontName, name);
    strcpy(m_fonts[slot]->m_fileName, fileName);

    int handle = lpContext->CreateTexture(m_fonts[slot]->m_fontName);
    m_fonts[slot]->m_textureHandle = handle;
    if (handle < 0)
    {
        delete m_fonts[slot];
        m_fonts[slot] = 0;
        return INVALID_FONT;
    }

    char path[MAX_PATH];
    strcpy(path, "RESOURCE\\TEXTURES\\");
    strcat(path, m_fonts[slot]->m_fileName);

    HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
    {
        ReleaseFontTextureSlot(handle);
        delete m_fonts[slot];
        m_fonts[slot] = 0;
        return INVALID_FONT;
    }

    DWORD fileSize = GetFileSize(file, 0);
    if (fileSize == INVALID_FILE_SIZE || fileSize > sizeof(ENGINE_FONT_DATA))
    {
        CloseHandle(file);
        ReleaseFontTextureSlot(handle);
        delete m_fonts[slot];
        m_fonts[slot] = 0;
        return INVALID_FONT;
    }

    DWORD read;
    if (!ReadFile(file, m_fonts[slot], fileSize, &read, 0) || read != fileSize)
    {
        CloseHandle(file);
        ReleaseFontTextureSlot(handle);
        delete m_fonts[slot];
        m_fonts[slot] = 0;
        return INVALID_FONT;
    }

    CloseHandle(file);
    m_fonts[slot]->m_fontHeight =
        (int)(m_fonts[slot]->m_glyphs[0].bottom * 256.0f - m_fonts[slot]->m_glyphs[0].top * 256.0f);
    m_fonts[slot]->m_refCount = 1;
    m_fonts[slot]->m_spacing = 0;
    return slot;
}

int ENGINE_FONT_MANAGER::DrawGlyphQuad(int fontIndex, float *position, unsigned char ch)
{
    if (fontIndex < 0 || fontIndex >= (int)(ENGINE_FONT_CAPACITY))
        return 0;
    ENGINE_FONT_DATA *font = m_fonts[fontIndex];
    if (!font)
        return 0;

    unsigned char glyphIndex = font->m_charMap[ch];
    if ((int)glyphIndex > font->m_glyphCount)
        return 0;

    m_glyphRect = font->m_glyphs[glyphIndex];

    m_tempRect.left = 0.0f;
    m_tempRect.top = 0.0f;
    m_tempRect.right = 0.0f;
    m_tempRect.bottom = 0.0f;

    m_glyphRect.right = m_glyphRect.right + 0.00390625;
    m_tempRect.right = (m_glyphRect.right - m_glyphRect.left) * m_scaleX * 256.0f;
    m_tempRect.bottom = (m_glyphRect.bottom - m_glyphRect.top) * m_scaleY * 256.0f;

    int roundedWidth = (int)m_tempRect.right;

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

    m_vertices[0].m_x = m_tempRect.left;
    m_vertices[0].m_y = m_tempRect.top;
    m_vertices[0].m_u = m_glyphRect.left;
    m_vertices[0].m_v = m_glyphRect.top;
    m_vertices[1].m_x = m_tempRect.left;
    m_vertices[1].m_y = m_tempRect.bottom;
    m_vertices[1].m_u = m_glyphRect.left;
    m_vertices[1].m_v = m_glyphRect.bottom;
    m_vertices[2].m_x = m_tempRect.right;
    m_vertices[2].m_y = m_tempRect.top;
    m_vertices[2].m_u = m_glyphRect.right;
    m_vertices[2].m_v = m_glyphRect.top;

    m_vertices[3].m_x = m_tempRect.right;
    m_vertices[3].m_y = m_tempRect.top;
    m_vertices[3].m_u = m_glyphRect.right;
    m_vertices[3].m_v = m_glyphRect.top;
    m_vertices[4].m_x = m_tempRect.left;
    m_vertices[4].m_y = m_tempRect.bottom;
    m_vertices[4].m_u = m_glyphRect.left;
    m_vertices[4].m_v = m_glyphRect.bottom;
    m_vertices[5].m_x = m_tempRect.right;
    m_vertices[5].m_y = m_tempRect.bottom;
    m_vertices[5].m_u = m_glyphRect.right;
    m_vertices[5].m_v = m_glyphRect.bottom;

    lpContext->DrawProjectedTriangles((const ENGINE_TL_VERTEX *)m_vertices, m_fonts[fontIndex]->m_textureHandle);
    lpContext->DrawProjectedTriangles((const ENGINE_TL_VERTEX *)&m_vertices[3], m_fonts[fontIndex]->m_textureHandle);

    return roundedWidth;
}

int ENGINE_FONT_MANAGER::MeasureWord(int fontIndex, const char *text)
{
    if (fontIndex < 0 || fontIndex >= (int)(ENGINE_FONT_CAPACITY))
        return 0;
    if (!m_fonts[fontIndex])
        return 0;

    double total = g_f_zero;
    const char *cursor = text;
    while (*cursor && *cursor != ' ')
    {
        const char *current = cursor;
        if (*current == '\r' || *current == '\n')
            return (int)total;

        int glyphIndex = m_fonts[fontIndex]->m_charMap[*current];
        m_glyphRect = m_fonts[fontIndex]->m_glyphs[glyphIndex];
        m_tempRect.left = 0.0f;
        m_tempRect.top = 0.0f;

        float width = (m_glyphRect.right - m_glyphRect.left) * 256.0f;
        m_tempRect.right = width;
        m_tempRect.bottom = (m_glyphRect.bottom - m_glyphRect.top) * 256.0f;

        if (glyphIndex < m_fonts[fontIndex]->m_glyphCount)
            total += (double)width;
        ++cursor;
    }
    return (int)total;
}

int ENGINE_FONT_MANAGER::MeasureText(int fontIndex, const char *text)
{
    if (fontIndex < 0 || fontIndex >= (int)(ENGINE_FONT_CAPACITY))
        return 0;
    if (!m_fonts[fontIndex])
        return 0;

    double total = g_f_zero;
    for (int index = 0; text[index]; ++index)
    {
        int glyphIndex = m_fonts[fontIndex]->m_charMap[text[index]];
        m_glyphRect = m_fonts[fontIndex]->m_glyphs[glyphIndex];
        m_tempRect.left = 0.0f;
        m_tempRect.top = 0.0f;

        float width = (m_glyphRect.right - m_glyphRect.left) * 256.0f + 1.0f;
        m_tempRect.right = width;
        m_tempRect.bottom = (m_glyphRect.bottom - m_glyphRect.top) * 256.0f;

        if (glyphIndex < m_fonts[fontIndex]->m_glyphCount)
            total += (double)width;
    }
    return (int)total;
}

void ENGINE_FONT_MANAGER::DrawText(int fontIndex, float *rect, const char *text, int flags)
{
    if (fontIndex < 0 || fontIndex >= (int)(ENGINE_FONT_CAPACITY))
        return;
    if (!m_fonts[fontIndex])
        return;

    if (flags & 1)
    {
        m_scaleX = (rect[1] - rect[0]) / (float)MeasureText(fontIndex, text);
        m_scaleY = (rect[2] - rect[3]) / (float)m_fonts[fontIndex]->m_fontHeight;
    }
    else
    {
        m_scaleX = 1.0f;
        m_scaleY = 1.0f;
    }

    if (m_fonts[fontIndex])
    {
        int states[ENGINE_FONT_RENDER_STATE_COUNT] = {23, 18, 17};
        int values[ENGINE_FONT_RENDER_STATE_COUNT] = {8, 1, 1};
        int results[ENGINE_FONT_RENDER_STATE_COUNT];
        dword oldValues[ENGINE_FONT_RENDER_STATE_COUNT];
        float pos[4];
        int i;
        for (i = 0; i < (int)(ENGINE_FONT_RENDER_STATE_COUNT); ++i)
            results[i] = lpContext->GetRenderState(states[i], &oldValues[i]);
        for (i = 0; i < (int)(ENGINE_FONT_RENDER_STATE_COUNT); ++i)
            lpContext->SetRenderState(states[i], (dword)values[i]);

        float x = rect[0];
        float y = rect[3];
        const unsigned char *pixelCursor = (const unsigned char *)text;
        while (*pixelCursor)
        {
            pos[0] = x * m_scaleX;
            pos[3] = y;
            int advance = DrawGlyphQuad(fontIndex, pos, *pixelCursor);
            x = x + (float)advance;
            ++pixelCursor;
        }

        for (i = 0; i < (int)(ENGINE_FONT_RENDER_STATE_COUNT); ++i)
        {
            if (!results[i])
                lpContext->SetRenderState(states[i], oldValues[i]);
        }
    }
}

int ENGINE_FONT_MANAGER::WrapText(int fontIndex, void **lineStarts, const char *text)
{
    *lineStarts = m_lineStarts;

    if (fontIndex < 0 || fontIndex >= (int)(ENGINE_FONT_CAPACITY))
        return 0;
    if (!m_fonts[fontIndex])
        return 0;

    float lineOrigin = m_clipRect.left + 1.0f;
    float lineX = lineOrigin;
    int lineCount = 0;
    int charIndex = 0;
    if (*text)
    {
        int *out = m_lineStarts;
        do
        {
            int wordWidth = MeasureWord(fontIndex, text);
            if ((float)wordWidth + lineX >= m_clipRect.right)
            {
                ++lineCount;
                *out++ = charIndex;
                if (lineCount >= (int)(ENGINE_FONT_LINE_START_CAPACITY))
                    return 0;
                lineX = lineOrigin;
            }

            ENGINE_FONT_DATA *font = m_fonts[fontIndex];
            unsigned char glyphIndex = font->m_charMap[*text];
            if ((int)glyphIndex <= font->m_glyphCount)
            {
                float width = (font->m_glyphs[glyphIndex].right - font->m_glyphs[glyphIndex].left) * 256.0f;
                lineX = width + (float)font->m_spacing + lineX;
            }

            ++charIndex;
            text++;
        } while (*text);
    }

    return lineCount;
}
