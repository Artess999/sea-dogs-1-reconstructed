#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "RANSACK_2d.h"
#include "RANSACK_path.h"

// ---------------------------------------------------------------------------
// Font manager (0x9FD6C bytes).
// ---------------------------------------------------------------------------
RansackFont::RansackFont(VAPI *api, API2D *)
{
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 5;
    rc.bottom = 5;

    m_api = api;
    m_api2d = reinterpret_cast<API2D *>(m_api->GetService(m_api->GetLayerId(), 1));
    if (m_api && m_api2d)
    {
        m_path = new RansackPath(g_strFontsIni, g_strResourceIni, g_fontLanguage);
        m_tail.fontCount = 0;
        m_scale = 1.0f;
        m_surface = m_api2d->CreateSprite(&rc);
        m_hdc = m_api2d->GetSpriteDC(m_surface);
        SetMapMode(m_hdc, MM_TEXT);
        unk_18 = 0x74;
        unk_1C = 0x45;
        unk_20 = 0x16;
        m_hasAvg = 0;
    }
    else
    {
        OutputDebugStringA(g_strErrorNewfontApiApi2dNull);
    }
}

RansackFont::~RansackFont()
{
    for (int i = 0; i < m_tail.fontCount; ++i)
        DeleteObject(m_fonts[i].font);
    m_api2d->ReleaseSpriteDC(m_surface, m_hdc);
    m_api2d->ReleaseSprite(m_surface);
    delete m_path;
    m_tail.fontCount = 0;
}

int RansackFont::GetFont(char *faceName, int size)
{
    float fontScale = 1.0f;
    float scale = m_scale;
    if (!faceName)
        return -1;

    int charsetFlag = 0;
    int cWeight = 400;
    char pszFaceName[256];
    strcpy(pszFaceName, faceName);

    ENGINE_CONFIG *info = reinterpret_cast<ENGINE_CONFIG *>(m_api->GetGameConfig());
    if (info)
    {
        sscanf(m_path->GetKey(info->language, faceName), g_strFormatFontSpec, &fontScale, &cWeight, &charsetFlag,
               pszFaceName);
    }

    int height = (int)(size * scale * fontScale);
    int index = 0;
    if (m_tail.fontCount > 0)
    {
        for (; index < m_tail.fontCount; ++index)
        {
            if (m_fonts[index].height == height && _strcmpi(faceName, m_fonts[index].faceName) == 0)
                return index;
        }
    }

    RANSACK_FONT_ENTRY *entry = &m_fonts[index];
    entry->font =
        CreateFontA(2 * height, 0, 0, 0, cWeight, 0, 0, 0, charsetFlag != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    entry->height = height;
    strcpy(entry->faceName, faceName);
    entry->bold = 0;
    if (!_strcmpi(_strlwr(entry->faceName), g_strBoldFontName))
        entry->bold = 1;

    HGDIOBJ oldFont = SelectObject(m_hdc, entry->font);
    char letter[2];
    letter[1] = 0;
    SIZE sz;
    for (int ch = 0; ch < 256; ++ch)
    {
        letter[0] = (char)ch;
        GetTextExtentPoint32A(m_hdc, letter, 1, &sz);
        m_fonts[index].glyphs[ch].cx = sz.cx;
        if (m_fonts[index].glyphs[ch].cx <= 0)
            m_fonts[index].glyphs[ch].cx = 5;
    }
    m_fonts[index].glyphs[10].cx = 0;
    m_fonts[index].glyphs[13].cx = 0;
    SelectObject(m_hdc, oldFont);
    m_tail.fontCount = m_tail.fontCount + 1;
    return index;
}

int RansackFont::GetFontId(const char *faceName, int size)
{
    return GetFont((char *)faceName, size);
}

int *RansackFont::MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight)
{
    int width = 0;
    if (m_fonts[fontId].bold)
        width = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(str); ++i)
    {
        unsigned char c = (unsigned char)str[i];
        int cx = m_fonts[fontId].glyphs[c].cx;
        width += abs(cx);
    }
    if (outWidth)
        *outWidth = width >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

int *RansackFont::MeasureText(char *faceName, int size, int, const char *chars, int *outWidth, int *outHeight)
{
    int fontId = GetFont(faceName, size);
    int width = 0;
    if (m_fonts[fontId].bold)
        width = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(chars); ++i)
    {
        unsigned char c = (unsigned char)chars[i];
        int cx = m_fonts[fontId].glyphs[c].cx;
        width += abs(cx);
    }
    if (outWidth)
        *outWidth = width >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

void RansackFont::BlendSurfaces(int destSurface, int sourceSurface)
{
    dword *srcPixels = (dword *)m_api2d->LockSprite(sourceSurface);
    g_srcPitch = m_api2d->GetSpriteRect(sourceSurface, 0);
    WORD *dstPixels = (WORD *)m_api2d->LockSprite(destSurface);
    g_dstPitch = m_api2d->GetSpriteRect(destSurface, 0);
    g_blendFillColor = 0;
    if (m_api2d->IsScreenFlipped())
    {
        g_blendShift[0] = 11;
        g_blendGreenMask = 0x3F003F;
        if (!m_hasAvg)
            g_blendFillColor = 0;
        else
            g_blendFillColor = ((dword)m_avgB >> 3) + 8 * ((m_avgG & 0x1FFFFFFC) + 32 * (m_avgR & 0xFFFFF8));
    }
    else
    {
        g_blendShift[0] = 10;
        g_blendGreenMask = 0x1F001F;
        if (!m_hasAvg)
            g_blendFillColor = 0;
        else
            g_blendFillColor = ((dword)m_avgB >> 3) + 4 * ((m_avgG & 0x3FFFFFF8) + 32 * (m_avgR & 0x1FFFFF8));
    }

    RECT dstBounds;
    m_api2d->GetSpriteRect(destSurface, &dstBounds);
    g_blendWidth = dstBounds.right;
    g_blendHeight = dstBounds.bottom;
    // The reference pixel loop is hand-written assembly (identical to the
    // INTRODUCTION/TOWN/MENU/STATUS/MAP BlendSurfaces bodies); the __asm
    // block reproduces its EBP frame, register allocation and instruction
    // stream exactly.
    __asm
        {
        mov g_blendRow, 0
        mov esi, srcPixels
        mov edi, dstPixels
        mov edx, g_srcPitch
    blend_outer:
        push edi
        push esi
        mov dword ptr g_blendCol, 0
    blend_inner:
        mov eax, dword ptr [esi]
        mov ebx, dword ptr [esi+edx]
        mov ecx, eax
        or ecx, ebx
        jz blend_skip
        xor ecx, ecx
        test eax, 0FFFF0000h
        setz cl
        neg cx
        and ecx, g_blendFillColor
        shl ecx, 10h
        or eax, ecx
        xor ecx, ecx
        test eax, 0FFFFh
        setz cl
        neg cx
        and ecx, g_blendFillColor
        or eax, ecx
        xor ecx, ecx
        test ebx, 0FFFF0000h
        setz cl
        neg cx
        and ecx, g_blendFillColor
        shl ecx, 10h
        or ebx, ecx
        xor ecx, ecx
        test ebx, 0FFFFh
        setz cl
        neg cx
        and ecx, g_blendFillColor
        or ebx, ecx
        mov g_blendPixel0, eax
        mov g_blendPixel1, ebx
        and eax, 1F001Fh
        and ebx, 1F001Fh
        xor ecx, ecx
        add eax, ebx
        mov ch, al
        shr eax, 10h
        add ch, al
        shr ch, 2
        mov cl, g_blendShift
        mov eax, g_blendPixel0
        mov ebx, g_blendPixel1
        shr eax, cl
        shr ebx, cl
        and eax, 1F001Fh
        and ebx, 1F001Fh
        add eax, ebx
        mov bl, al
        shr eax, 10h
        add bl, al
        xor bh, bh
        shr bl, 2
        shl ebx, cl
        mov cl, ch
        xor ch, ch
        or ecx, ebx
        mov eax, g_blendPixel0
        mov ebx, g_blendPixel1
        shr eax, 5
        shr ebx, 5
        and eax, g_blendGreenMask
        and ebx, g_blendGreenMask
        add eax, ebx
        mov ebx, eax
        shr eax, 10h
        add ebx, eax
        shr ebx, 2
        and ebx, g_blendGreenMask
        shl ebx, 5
        or ecx, ebx
    blend_skip:
        add esi, 4
        mov word ptr [edi], cx
        mov eax, g_blendWidth
        add edi, 2
        inc g_blendCol
        cmp eax, g_blendCol
        ja blend_inner
        pop esi
        pop edi
        add esi, edx
        add edi, g_dstPitch
        inc g_blendRow
        mov eax, g_blendHeight
        add esi, edx
        cmp eax, g_blendRow
        ja blend_outer
        }
    m_api2d->UnlockSprite(destSurface, dstPixels);
    m_api2d->UnlockSprite(sourceSurface, srcPixels);
}

void RansackFont::ClipBlit(int surface, RECT *srcRect, RECT *dstRect)
{
    if (surface < 0)
        return;

    RECT bounds;
    m_api2d->GetSpriteRect(surface, &bounds);
    int destLeft = dstRect->left;
    int destTop = dstRect->top;
    int destWidth = dstRect->right - dstRect->left;
    int destHeight = dstRect->bottom - dstRect->top;
    int srcRight = srcRect->right;
    int srcLeft = srcRect->left;
    float scaleX = (float)destWidth / (float)(srcRight - srcLeft);
    int srcBottom = srcRect->bottom;
    int srcTop = srcRect->top;
    float scaleY = (float)destHeight / (float)(srcBottom - srcTop);
    if (destLeft < 0)
    {
        dstRect->left = 0;
        srcRect->left = (long)(srcLeft - destLeft * scaleX);
    }
    if (destTop < 0)
    {
        dstRect->top = 0;
        srcRect->top = (long)(srcTop - destTop * scaleY);
    }
    if (destWidth + destLeft > bounds.right)
    {
        dstRect->right = bounds.right;
        srcRect->right = (long)(srcRight - (destLeft + destWidth - bounds.right) * scaleX);
    }
    if (destTop + destHeight > bounds.bottom)
    {
        dstRect->bottom = bounds.bottom;
        srcRect->bottom = (long)(srcBottom - (destTop + destHeight - bounds.bottom) * scaleY);
    }
}

// ---------------------------------------------------------------------------
// Text drawing (0x1000D840).
// ---------------------------------------------------------------------------
long __cdecl RansackDrawText(RansackFont *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                             COLORREF color, const char *fmt, ...)
{
    int fontId;
    int scratchSurface;
    HDC hdc;
    int compositeSurface;
    int drawY;
    int xAligned;
    int drawX;
    int yAligned;
    HGDIOBJ oldFont;
    RECT measuredRect;
    RECT textRect;
    RECT renderRect;
    int alignRight;
    int renderSurface;
    int centerHorizontally;
    int w;
    int centerVertically;
    int hgt;
    int alignBottom;
    RECT sourceRect;
    RECT destRect;
    RECT surfaceRect;
    char chText[2048];
    va_list va;

    va_start(va, fmt);
    xAligned = 0;
    yAligned = 0;
    vsprintf(chText, fmt, va);
    fontId = font->GetFont(face, size);
    if (fontId >= 0)
    {
        font->MeasureFont(fontId, chText, &w, &hgt);
        measuredRect.left = 0;
        measuredRect.right = w;
        measuredRect.top = 0;
        measuredRect.bottom = hgt;
        if (w > 0 && hgt > 0)
        {
            renderSurface = (int)font->m_api2d->CreateSprite(&measuredRect);
            renderRect = measuredRect;
            textRect = measuredRect;
            renderRect.right = renderRect.right - renderRect.left;
            renderRect.left = 0;
            renderRect.bottom = renderRect.bottom - renderRect.top;
            renderRect.top = 0;
            renderRect.right += renderRect.right;
            renderRect.bottom += renderRect.bottom;
            if (renderRect.right != 0)
            {
                if (renderRect.bottom != 0)
                {
                    scratchSurface = (int)font->m_api2d->CreateSprite(&renderRect);
                    centerHorizontally = flags & 1;
                    if ((flags & 1) != 0)
                    {
                        OffsetRect(&textRect, (LONG)(x - measuredRect.right * 0.5f), 0);
                        xAligned = 1;
                    }
                    centerVertically = flags & 4;
                    if ((flags & 4) != 0)
                    {
                        OffsetRect(&textRect, 0, (LONG)(y - measuredRect.bottom * 0.5f));
                        yAligned = 1;
                    }
                    alignRight = flags & 2;
                    if ((flags & 2) != 0)
                    {
                        OffsetRect(&textRect, x - measuredRect.right, 0);
                        xAligned = 1;
                    }
                    alignBottom = flags & 8;
                    if ((flags & 8) != 0)
                    {
                        OffsetRect(&textRect, 0, y - measuredRect.bottom);
                        yAligned = 1;
                    }
                    if (!xAligned)
                        OffsetRect(&textRect, x, 0);
                    if (!yAligned)
                        OffsetRect(&textRect, 0, y);
                    font->m_api2d->DrawSpriteBlend(0, scratchSurface, surface, &renderRect, &textRect, 0);
                    hdc = font->m_api2d->GetSpriteDC(scratchSurface);
                    SetBkMode(hdc, 1);
                    SetTextColor(hdc, color);
                    oldFont = SelectObject(hdc, font->m_fonts[fontId].font);
                    DrawTextA(hdc, chText, strlen(chText), &renderRect, ((flags2 & 1) == 0) | 4);
                    SelectObject(hdc, oldFont);
                    font->m_api2d->ReleaseSpriteDC(scratchSurface, hdc);
                    compositeSurface = renderSurface;
                    font->BlendSurfaces(renderSurface, scratchSurface);
                    font->m_api2d->GetSpriteRect(compositeSurface, &surfaceRect);
                    drawY = y;
                    drawX = x;
                    if (centerHorizontally)
                        drawX = (LONG)(x - measuredRect.right * 0.5f);
                    if (centerVertically)
                        drawY = (LONG)(y - measuredRect.bottom * 0.5f);
                    if (alignRight)
                        drawX -= measuredRect.right;
                    if (alignBottom)
                        drawY -= measuredRect.bottom;
                    if (compositeSurface >= 0)
                    {
                        font->m_api2d->GetSpriteRect(compositeSurface, &sourceRect);
                        destRect = sourceRect;
                        OffsetRect(&destRect, drawX, drawY);
                        font->ClipBlit(surface, &sourceRect, &destRect);
                        font->m_api2d->DrawSpriteBlend(0, surface, compositeSurface, &destRect, &sourceRect, 1);
                    }
                    font->m_api2d->ReleaseSprite(compositeSurface);
                    return (long)font->m_api2d->ReleaseSprite(scratchSurface);
                }
            }
        }
    }
}
