// Font manager and text drawing.
#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "MAP.h"

static dword g_blendSrcPitch = 0;
static dword g_blendDstPitch = 0;
static dword g_blendAverage = 0;
static byte g_blendShift = 0;
static dword g_blendMask = 0;
static dword g_blendWidth = 0;
static dword g_blendHeight = 0;
static dword g_blendRow = 0;
static dword g_blendCol = 0;
static dword g_blendP0 = 0;
static dword g_blendP1 = 0;

// ---------------------------------------------------------------------------
// Font manager (0x9FD6C bytes).
// ---------------------------------------------------------------------------
FONT::FONT(VAPI *api, API2D *)
{
    RECT rc = {0, 0, 5, 5};
    m_api = api;
    m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    if (m_api && m_api2d)
    {
        m_path = new LOCALIZED_PATH("fonts.ini", "RESOURCE\\INI\\", g_fontLang);
        m_tail.m_fontCount = 0;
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
        OutputDebugStringA("ERROR: Newfont - API || API2D == NULL\x0a");
    }
}

FONT::~FONT()
{
    for (int i = 0; i < m_tail.m_fontCount; ++i)
        DeleteObject(m_fonts[i].font);
    m_api2d->ReleaseSpriteDC(m_surface, m_hdc);
    m_api2d->ReleaseSprite(m_surface);
    delete (LOCALIZED_PATH *)m_path;
    m_tail.m_fontCount = 0;
}

int FONT::GetFont(char *faceName, int size)
{
    float fontScale = 1.0f;
    float scale = m_scale;
    if (!faceName)
        return INVALID_FONT;

    int charsetFlag = 0;
    int cWeight = 400;
    char pszFaceName[256];
    strcpy(pszFaceName, faceName);

    ENGINE_CONFIG *info = reinterpret_cast<ENGINE_CONFIG *>(m_api->GetGameConfig());
    if (info)
    {
        sscanf(((LOCALIZED_PATH *)m_path)->GetKey(info->language, faceName), "%f,%d,%d,%s", &fontScale, &cWeight,
               &charsetFlag, pszFaceName);
    }

    int height = (int)(size * scale * fontScale);
    int index = 0;
    if (m_tail.m_fontCount > 0)
    {
        for (; index < m_tail.m_fontCount; ++index)
        {
            if (m_fonts[index].height == height && _strcmpi(faceName, m_fonts[index].faceName) == 0)
                return index;
        }
    }

    FONT_ENTRY *entry = &m_fonts[index];
    entry->font =
        CreateFontA(2 * height, 0, 0, 0, cWeight, 0, 0, 0, charsetFlag != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    entry->height = height;
    strcpy(entry->faceName, faceName);
    entry->bold = 0;
    if (!_strcmpi(_strlwr(entry->faceName), "seadogs"))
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
    m_tail.m_fontCount = m_tail.m_fontCount + 1;
    return index;
}

int FONT::GetFontId(const char *faceName, int size)
{
    return GetFont((char *)faceName, size);
}

int *FONT::MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight)
{
    int width = 0;
    if (m_fonts[fontId].bold)
        width = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(str); ++i)
    {
        unsigned char ch = (unsigned char)str[i];
        int cx = m_fonts[fontId].glyphs[ch].cx;
        width += abs(cx);
    }
    if (outWidth)
        *outWidth = width >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

int *FONT::MeasureText(char *faceName, int size, int flags, const char *chars, int *outWidth, int *outHeight)
{
    int fontId = GetFont(faceName, size);
    int width = 0;
    if (m_fonts[fontId].bold)
        width = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(chars); ++i)
    {
        unsigned char ch = (unsigned char)chars[i];
        int cx = m_fonts[fontId].glyphs[ch].cx;
        width += abs(cx);
    }
    if (outWidth)
        *outWidth = width >> 1;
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
    g_blendAverage = 0;
    if (m_api2d->IsScreenFlipped())
    {
        g_blendShift = 11;
        g_blendMask = 0x3F003F;
        if (!m_hasAvg)
            g_blendAverage = 0;
        else
            g_blendAverage = (m_avgB >> 3) + 8 * ((m_avgG & 0x1FFFFFFC) + 32 * (m_avgR & 0xFFFFF8));
    }
    else
    {
        g_blendShift = 10;
        g_blendMask = 0x1F001F;
        if (!m_hasAvg)
            g_blendAverage = 0;
        else
            g_blendAverage = (m_avgB >> 3) + 4 * ((m_avgG & 0x3FFFFFF8) + 32 * (m_avgR & 0x1FFFFF8));
    }

    RECT dstBounds;
    m_api2d->GetSpriteRect(destSurface, &dstBounds);
    g_blendWidth = dstBounds.right;
    g_blendHeight = dstBounds.bottom;
    // The reference pixel loop is hand-written assembly (identical to the
    // INTRODUCTION/MENU/TOWN/RANSACK/STATUS BlendSurfaces bodies); the __asm
    // block reproduces its EBP frame, register allocation and instruction
    // stream exactly.
    __asm
        {
        mov g_blendRow, 0
        mov esi, srcPixels
        mov edi, dstPixels
        mov edx, g_blendSrcPitch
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
        and ecx, g_blendAverage
        shl ecx, 10h
        or eax, ecx
        xor ecx, ecx
        test eax, 0FFFFh
        setz cl
        neg cx
        and ecx, g_blendAverage
        or eax, ecx
        xor ecx, ecx
        test ebx, 0FFFF0000h
        setz cl
        neg cx
        and ecx, g_blendAverage
        shl ecx, 10h
        or ebx, ecx
        xor ecx, ecx
        test ebx, 0FFFFh
        setz cl
        neg cx
        and ecx, g_blendAverage
        or ebx, ecx
        mov g_blendP0, eax
        mov g_blendP1, ebx
        and eax, 1F001Fh
        and ebx, 1F001Fh
        xor ecx, ecx
        add eax, ebx
        mov ch, al
        shr eax, 10h
        add ch, al
        shr ch, 2
        mov cl, g_blendShift
        mov eax, g_blendP0
        mov ebx, g_blendP1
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
        mov eax, g_blendP0
        mov ebx, g_blendP1
        shr eax, 5
        shr ebx, 5
        and eax, g_blendMask
        and ebx, g_blendMask
        add eax, ebx
        mov ebx, eax
        shr eax, 10h
        add ebx, eax
        shr ebx, 2
        and ebx, g_blendMask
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
        add edi, g_blendDstPitch
        inc g_blendRow
        mov eax, g_blendHeight
        add esi, edx
        cmp eax, g_blendRow
        ja blend_outer
        }
    m_api2d->UnlockSprite(destSurface, dstPixels);
    m_api2d->UnlockSprite(srcSurface, srcPixels);
}

void FONT::ClipBlit(int surface, RECT *sourceRect, RECT *destRect)
{
    if (surface < 0)
        return;
    RECT bounds;
    m_api2d->GetSpriteRect(surface, &bounds);
    int destLeft = destRect->left;
    int destTop = destRect->top;
    int destWidth = destRect->right - destRect->left;
    int destHeight = destRect->bottom - destRect->top;
    int sourceRight = sourceRect->right;
    int sourceLeft = sourceRect->left;
    float scaleX = (float)destWidth / (float)(sourceRight - sourceLeft);
    int sourceTop = sourceRect->top;
    int sourceBottom = sourceRect->bottom;
    float scaleY = (float)destHeight / (float)(sourceBottom - sourceTop);
    if (destLeft < 0)
    {
        destRect->left = 0;
        sourceRect->left = (long)(sourceLeft - destLeft * scaleX);
    }
    if (destTop < 0)
    {
        destRect->top = 0;
        sourceRect->top = (long)(sourceTop - destTop * scaleY);
    }
    if (destWidth + destLeft > bounds.right)
    {
        destRect->right = bounds.right;
        sourceRect->right = (long)(sourceRight - (destLeft + destWidth - bounds.right) * scaleX);
    }
    if (destTop + destHeight > bounds.bottom)
    {
        destRect->bottom = bounds.bottom;
        sourceRect->bottom = (long)(sourceBottom - (destTop + destHeight - bounds.bottom) * scaleY);
    }
}

// ---------------------------------------------------------------------------
// Text drawing (0x1000D840).
// ---------------------------------------------------------------------------
long __cdecl MapDrawText(FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                         COLORREF color, const char *fmt, ...)
{
    int fontId;
    int drawSurface;
    HDC hdc;
    int blendedImage;
    int drawY;
    int hasXOffset;
    int drawX;
    int hasYOffset;
    HGDIOBJ oldFont;
    RECT textRect;
    RECT placedRect;
    RECT scaledRect;
    int alignRight;
    int textSurface;
    int alignCenterX;
    int width;
    int alignCenterY;
    int hgt;
    int alignBottom;
    RECT imageRect;
    RECT targetRect;
    RECT surfaceRect;
    char formattedText[2048];
    va_list va;

    va_start(va, fmt);
    hasXOffset = 0;
    hasYOffset = 0;
    vsprintf(formattedText, fmt, va);
    fontId = font->GetFont(face, size);
    if (fontId >= 0)
    {
        font->MeasureFont(fontId, formattedText, &width, &hgt);
        textRect.left = 0;
        textRect.right = width;
        textRect.top = 0;
        textRect.bottom = hgt;
        if (width > 0 && hgt > 0)
        {
            textSurface = (int)font->m_api2d->CreateSprite(&textRect);
            scaledRect = textRect;
            placedRect = textRect;
            scaledRect.right = scaledRect.right - scaledRect.left;
            scaledRect.left = 0;
            scaledRect.bottom = scaledRect.bottom - scaledRect.top;
            scaledRect.top = 0;
            scaledRect.right += scaledRect.right;
            scaledRect.bottom += scaledRect.bottom;
            if (scaledRect.right != 0)
            {
                if (scaledRect.bottom != 0)
                {
                    drawSurface = (int)font->m_api2d->CreateSprite(&scaledRect);
                    alignCenterX = flags & 1;
                    if ((flags & 1) != 0)
                    {
                        OffsetRect(&placedRect, (LONG)(x - textRect.right * g_half), 0);
                        hasXOffset = 1;
                    }
                    alignCenterY = flags & 4;
                    if ((flags & 4) != 0)
                    {
                        OffsetRect(&placedRect, 0, (LONG)(y - textRect.bottom * g_half));
                        hasYOffset = 1;
                    }
                    alignRight = flags & 2;
                    if ((flags & 2) != 0)
                    {
                        OffsetRect(&placedRect, x - textRect.right, 0);
                        hasXOffset = 1;
                    }
                    alignBottom = flags & 8;
                    if ((flags & 8) != 0)
                    {
                        OffsetRect(&placedRect, 0, y - textRect.bottom);
                        hasYOffset = 1;
                    }
                    if (!hasXOffset)
                        OffsetRect(&placedRect, x, 0);
                    if (!hasYOffset)
                        OffsetRect(&placedRect, 0, y);
                    font->m_api2d->DrawSpriteBlend(0, drawSurface, surface, &scaledRect, &placedRect, 0);
                    hdc = font->m_api2d->GetSpriteDC(drawSurface);
                    SetBkMode(hdc, 1);
                    SetTextColor(hdc, color);
                    oldFont = SelectObject(hdc, font->m_fonts[fontId].font);
                    DrawTextA(hdc, formattedText, strlen(formattedText), &scaledRect, ((flags2 & 1) == 0) | 4);
                    SelectObject(hdc, oldFont);
                    font->m_api2d->ReleaseSpriteDC(drawSurface, hdc);
                    blendedImage = textSurface;
                    font->BlendSurfaces(textSurface, drawSurface);
                    font->m_api2d->GetSpriteRect(blendedImage, &surfaceRect);
                    drawY = y;
                    drawX = x;
                    if (alignCenterX)
                        drawX = (LONG)(x - textRect.right * g_half);
                    if (alignCenterY)
                        drawY = (LONG)(y - textRect.bottom * g_half);
                    if (alignRight)
                        drawX -= textRect.right;
                    if (alignBottom)
                        drawY -= textRect.bottom;
                    if (blendedImage >= 0)
                    {
                        font->m_api2d->GetSpriteRect(blendedImage, &imageRect);
                        targetRect = imageRect;
                        OffsetRect(&targetRect, drawX, drawY);
                        font->ClipBlit(surface, &imageRect, &targetRect);
                        font->m_api2d->DrawSpriteBlend(0, surface, blendedImage, &targetRect, &imageRect, 1);
                    }
                    font->m_api2d->ReleaseSprite(blendedImage);
                    return (long)font->m_api2d->ReleaseSprite(drawSurface);
                }
            }
        }
    }
}
