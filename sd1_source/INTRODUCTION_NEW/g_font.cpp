#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "INTRODUCTION_NEW.h"
#include "api2d.h"
#include "engine_config.h"
#include "font_blend.h"
#include "game_data.h"

UI_2D::UI_2D(VAPI *api, void *cookie)
{
    g_wrapperApi = (dword)api;
    m_api = api;
    g_wrapperApi2d = (dword)m_api->GetService(m_api->GetLayerId(), 1);
    g_wrapperSound = (dword)m_api->GetService(m_api->GetLayerId(), 3);
    g_serviceApi = (dword)m_api->GetCoreInterface(-1);
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
    m_modal = 0;
    m_closeFlag = 0;
    m_viewportX = 0;
    m_viewportY = 0;
    m_callback = (UI_NOTIFY)cookie;
}

CEdit *UI_2D::CreateTextPanel(int controlId, RECT *rect, FONT *font, const char *fontName, int fontSize, int surface,
                              UI_NOTIFY callback, dword user)
{
    CEdit *editBox = new CEdit;
    if (!editBox)
        return 0;
    editBox->m_font = font;
    if (!editBox->Setup(controlId, rect, fontName, fontSize, surface, callback, (dword)user))
    {
        editBox->~CEdit();
        operator delete(editBox);
        return 0;
    }
    m_widgets[m_widgetCount] = editBox;
    m_widgets[m_widgetCount]->m_type = 2;
    ++m_widgetCount;
    return editBox;
}

FONT::FONT(VAPI *api, API2D *)
{
    RECT spriteRect;
    spriteRect.left = 0;
    spriteRect.top = 0;
    spriteRect.right = 5;
    spriteRect.bottom = 5;
    m_api = api;
    m_api2d = 0;
    m_path = 0;
    m_hasAvg = 0;
    m_tail.m_fontCount = 0;
    m_scale = 1.0f;
    if (m_api)
    {
        m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    }
    if (m_api && m_api2d)
    {
        m_path = new LOCALIZED_PATH("fonts.ini", "RESOURCE\\INI\\", g_emptyLang);
        m_surface = m_api2d->CreateSprite(&spriteRect);
        m_hdc = m_api2d->GetSpriteDC(m_surface);
        SetMapMode(m_hdc, 1);
        unk_18 = 0x74;
        unk_1C = 0x45;
        unk_20 = 0x16;
    }
    else
    {
        OutputDebugStringA("ERROR: Newfont - API || API2D == NULL\n");
    }
}

FONT::~FONT()
{
    int i;
    for (i = 0; i < m_tail.m_fontCount; ++i)
        DeleteObject(m_fonts[i].font);
    if (m_api2d)
    {
        m_api2d->ReleaseSpriteDC(m_surface, m_hdc);
        m_api2d->ReleaseSprite(m_surface);
    }
    delete (LOCALIZED_PATH *)m_path;
    m_tail.m_fontCount = 0;
}

int FONT::GetFont(char *faceName, int size)
{
    float sizeMultiplier = 1.0f;
    float scale = m_scale;
    if (!faceName)
        return INVALID_FONT;

    int russianCharset = 0;
    int cWeight = 400;
    char pszFaceName[FONT_FACE_NAME_CAPACITY];
    strncpy(pszFaceName, faceName, FONT_FACE_NAME_CAPACITY - 1);
    pszFaceName[FONT_FACE_NAME_CAPACITY - 1] = 0;

    ENGINE_CONFIG *info = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (info && m_path)
    {
        sscanf(
            ((LOCALIZED_PATH *)m_path)->GetString(info->language, faceName),
            "%f,%d,%d,%255s",
            &sizeMultiplier,
            &cWeight,
            &russianCharset,
            pszFaceName);
    }

    int pixelHeight = (int)(size * scale * sizeMultiplier);
    int fontIndex = 0;
    if (m_tail.m_fontCount > 0)
    {
        for (; fontIndex < m_tail.m_fontCount; ++fontIndex)
        {
            if (m_fonts[fontIndex].height == pixelHeight && _strcmpi(faceName, m_fonts[fontIndex].faceName) == 0)
                return fontIndex;
        }
    }
    if (m_tail.m_fontCount >= FONT_CAPACITY)
    {
        return INVALID_FONT;
    }

    FONT_ENTRY *entry = &m_fonts[fontIndex];
    entry->font =
        CreateFontA(2 * pixelHeight, 0, 0, 0, cWeight, 0, 0, 0, russianCharset != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    entry->height = pixelHeight;
    strncpy(entry->faceName, faceName, FONT_FACE_NAME_CAPACITY - 1);
    entry->faceName[FONT_FACE_NAME_CAPACITY - 1] = 0;
    entry->bold = 0;
    if (!_strcmpi(_strlwr(entry->faceName), "seadogs"))
        entry->bold = 1;

    HGDIOBJ oldFont = SelectObject(m_hdc, entry->font);
    char glyphText[2];
    glyphText[1] = 0;
    SIZE textSize;
    for (int charCode = 0; charCode < FONT_CHAR_COUNT; ++charCode)
    {
        glyphText[0] = (char)charCode;
        GetTextExtentPoint32A(m_hdc, glyphText, 1, &textSize);
        unsigned int glyphWidth = textSize.cx;
        if (glyphWidth == 0)
        {
            glyphWidth = 5;
        }
        SetGlyphWidth(fontIndex, charCode, glyphWidth);
    }
    SetGlyphWidth(fontIndex, 10, 0);
    SetGlyphWidth(fontIndex, 13, 0);
    SelectObject(m_hdc, oldFont);
    m_tail.m_fontCount = m_tail.m_fontCount + 1;
    return fontIndex;
}

int FONT::FitFont(char *faceName, int size)
{
    return GetFont(faceName, size);
}

int FONT::GetFontId(const char *faceName, int size)
{
    return GetFont((char *)faceName, size);
}

int *FONT::MeasureText(char *faceName, int size, int flags, const char *chars, int *outWidth, int *outHeight)
{
    int fontId = GetFont(faceName, size);
    return MeasureFont(fontId, chars, outWidth, outHeight);
}

int *FONT::MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight)
{
    if (fontId < 0 || fontId >= m_tail.m_fontCount || fontId >= FONT_CAPACITY || !str)
    {
        if (outWidth)
        {
            *outWidth = 0;
        }
        if (outHeight)
        {
            *outHeight = 0;
        }
        return 0;
    }
    int totalWidth = 0;
    if (m_fonts[fontId].bold)
        totalWidth = 2 * (int)GetGlyphWidth(fontId, 65);
    for (unsigned int i = 0; i < strlen(str); ++i)
    {
        totalWidth += (int)GetGlyphWidth(fontId, (unsigned char)str[i]);
    }
    if (outWidth)
        *outWidth = totalWidth >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

void FONT::BlendSurfaces(int destSurface, int srcSurface)
{
    dword *srcPixels = (dword *)m_api2d->LockSprite(srcSurface);
    g_blendSrcPitch = m_api2d->GetSpriteRect(srcSurface, 0);
    WORD *dstPixels = (WORD *)m_api2d->LockSprite(destSurface);
    g_blendDstPitch = m_api2d->GetSpriteRect(destSurface, 0);
    g_blendTransparentColor = 0;
    bool rgb565 = m_api2d->IsScreenFlipped() != 0;
    if (rgb565)
    {
        g_blendBlueShift = 11;
        g_blendGreenMask = 0x3F003F;
        if (!m_hasAvg)
            g_blendTransparentColor = 0;
        else
            g_blendTransparentColor = (m_avgB >> 3) + 8 * ((m_avgG & 0x1FFFFFFC) + 32 * (m_avgR & 0xFFFFF8));
    }
    else
    {
        g_blendBlueShift = 10;
        g_blendGreenMask = 0x1F001F;
        if (!m_hasAvg)
            g_blendTransparentColor = 0;
        else
            g_blendTransparentColor = (m_avgB >> 3) + 4 * ((m_avgG & 0x3FFFFFF8) + 32 * (m_avgR & 0x1FFFFF8));
    }

    RECT dstBounds;
    m_api2d->GetSpriteRect(destSurface, &dstBounds);
    g_blendWidth = dstBounds.right;
    g_blendHeight = dstBounds.bottom;
    dword sourcePitchWords = g_blendSrcPitch >> 1;
    dword destinationPitchWords = g_blendDstPitch >> 1;
    word *sourceWords = reinterpret_cast<word *>(srcPixels);
    word *destinationWords = reinterpret_cast<word *>(dstPixels);
    for (dword row = 0; row < g_blendHeight; ++row)
    {
        word *topRow = sourceWords + (row * 2) * sourcePitchWords;
        word *bottomRow = topRow + sourcePitchWords;
        word *destinationRow = destinationWords + row * destinationPitchWords;
        for (dword column = 0; column < g_blendWidth; ++column)
        {
            destinationRow[column] = BlendFontPixel2x2(
                topRow[column * 2],
                topRow[column * 2 + 1],
                bottomRow[column * 2],
                bottomRow[column * 2 + 1],
                (word)g_blendTransparentColor,
                rgb565);
        }
    }
    m_api2d->UnlockSprite(destSurface, dstPixels);
    m_api2d->UnlockSprite(srcSurface, srcPixels);
}

void FONT::ClipBlit(int surface, RECT *srcRect, RECT *destRect)
{
    if ((int)surface < 0)
        return;
    RECT bounds;
    m_api2d->GetSpriteRect(surface, &bounds);
    int destLeft = destRect->left;
    int destTop = destRect->top;
    int destWidth = destRect->right - destRect->left;
    int destHeight = destRect->bottom - destRect->top;
    float scaleX = (float)destWidth / (float)(srcRect->right - srcRect->left);
    float scaleY = (float)destHeight / (float)(srcRect->bottom - srcRect->top);
    if (destLeft < 0)
    {
        destRect->left = 0;
        srcRect->left = (long)(srcRect->left - destLeft * scaleX);
    }
    if (destTop < 0)
    {
        destRect->top = 0;
        srcRect->top = (long)(srcRect->top - destTop * scaleY);
    }
    if (destWidth + destLeft > bounds.right)
    {
        int excessWidth = destWidth - bounds.right;
        destRect->right = bounds.right;
        srcRect->right = (long)(srcRect->right - (destLeft + excessWidth) * scaleX);
    }
    if (destTop + destHeight > bounds.bottom)
    {
        int excessHeight = destHeight - bounds.bottom;
        destRect->bottom = bounds.bottom;
        srcRect->bottom = (long)(srcRect->bottom - (destTop + excessHeight) * scaleY);
    }
}
