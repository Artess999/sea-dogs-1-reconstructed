#include "engine_config.h"
#include <windows.h>
#include "game_data.h"
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"

// ---------------------------------------------------------------------------
// API2D wrapper (0x838 bytes).
// ---------------------------------------------------------------------------
INTRO_API2D_WRAPPER::INTRO_API2D_WRAPPER(VAPI *api, dword cookie)
{
    g_wrapperApi = (dword)api;
    m_api = api;
    g_wrapperApi2d = (dword)m_api->GetService(m_api->GetLayerId(), 1);
    g_wrapperSound = (dword)m_api->GetService(m_api->GetLayerId(), 3);
    g_serviceApi = (dword)m_api->GetCoreInterface(0xFFFFFFFF);
    m_curWidget = -1;
    m_widgetCount = 0;
    unk_82C = 0;
    unk_830 = 0;
    unk_08 = 0;
    unk_824 = 0;
    unk_828 = 0;
    m_cookie = (void *)cookie;
}

INTRO_TEXTBOX *INTRO_API2D_WRAPPER::CreateText(dword controlId, RECT *rect, FONT *font, const char *fontName,
                                               int fontSize, dword surface, UI_NOTIFY callback, void *user)
{
    INTRO_TEXTBOX *w = new INTRO_TEXTBOX;
    if (!w)
        return 0;
    w->m_font = font;
    if (!w->Setup(controlId, rect, fontName, fontSize, surface, callback, user))
    {
        w->~INTRO_TEXTBOX();
        operator delete(w);
        return 0;
    }
    m_widgets[m_widgetCount] = w;
    m_widgets[m_widgetCount]->m_type = 2;
    ++m_widgetCount;
    return w;
}

// ---------------------------------------------------------------------------
// Font manager (0x9FD6C bytes).
// ---------------------------------------------------------------------------
FONT::FONT(VAPI *api, API2D *)
{
    RECT r;
    r.left = 0;
    r.top = 0;
    r.right = 5;
    r.bottom = 5;
    m_api = api;
    m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    if (m_api && m_api2d)
    {
        m_path = new LOCALIZED_PATH(g_strFontsIni, g_strResourceIni, g_emptyLang);
        m_tail.m_fontCount = 0;
        m_scale = 1.0f;
        m_surface = m_api2d->CreateSprite(&r);
        m_hdc = m_api2d->GetSpriteDC(m_surface);
        SetMapMode(m_hdc, 1);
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

FONT::~FONT()
{
    int i;
    for (i = 0; i < m_tail.m_fontCount; ++i)
        DeleteObject(m_fonts[i].font);
    m_api2d->ReleaseSpriteDC(m_surface, m_hdc);
    m_api2d->ReleaseSprite(m_surface);
    delete (LOCALIZED_PATH *)m_path;
    m_tail.m_fontCount = 0;
}

int FONT::GetFont(char *faceName, int size)
{
    float sizeMultiplier = 1.0f;
    float scale = m_scale;
    if (!faceName)
        return -1;

    int russianCharset = 0;
    int cWeight = 400;
    char pszFaceName[256];
    strcpy(pszFaceName, faceName);

    ENGINE_CONFIG *info = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (info)
    {
        sscanf(((LOCALIZED_PATH *)m_path)->GetString(info->language, faceName), g_strFormatFontSpec, &sizeMultiplier,
               &cWeight, &russianCharset, pszFaceName);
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

    FONT_ENTRY *entry = &m_fonts[fontIndex];
    entry->font =
        CreateFontA(2 * pixelHeight, 0, 0, 0, cWeight, 0, 0, 0, russianCharset != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    entry->height = pixelHeight;
    strcpy(entry->faceName, faceName);
    entry->bold = 0;
    if (!_strcmpi(_strlwr(entry->faceName), g_strBoldFontName))
        entry->bold = 1;

    HGDIOBJ oldFont = SelectObject(m_hdc, entry->font);
    char glyphText[2];
    glyphText[1] = 0;
    SIZE textSize;
    for (int charCode = 0; charCode < 256; ++charCode)
    {
        glyphText[0] = (char)charCode;
        GetTextExtentPoint32A(m_hdc, glyphText, 1, &textSize);
        m_fonts[fontIndex].glyphs[charCode].cx = textSize.cx;
        if (m_fonts[fontIndex].glyphs[charCode].cx <= 0)
            m_fonts[fontIndex].glyphs[charCode].cx = 5;
    }
    m_fonts[fontIndex].glyphs[10].cx = 0;
    m_fonts[fontIndex].glyphs[13].cx = 0;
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
    int totalWidth = 0;
    if (m_fonts[fontId].bold)
        totalWidth = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(chars); ++i)
    {
        totalWidth += abs(m_fonts[fontId].glyphs[(unsigned char)chars[i]].cx);
    }
    if (outWidth)
        *outWidth = totalWidth >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

int *FONT::MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight)
{
    int totalWidth = 0;
    if (m_fonts[fontId].bold)
        totalWidth = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(str); ++i)
    {
        totalWidth += abs(m_fonts[fontId].glyphs[(unsigned char)str[i]].cx);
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
    if (m_api2d->IsScreenFlipped())
    {
        g_blendBlueShift = 11;
        g_blendGreenMask = 0x3F003F;
        if (!m_hasAvg)
            g_blendTransparentColor = 0;
        else
            g_blendTransparentColor = ((dword)m_avgB >> 3) + 8 * ((m_avgG & 0x1FFFFFFC) + 32 * (m_avgR & 0xFFFFF8));
    }
    else
    {
        g_blendBlueShift = 10;
        g_blendGreenMask = 0x1F001F;
        if (!m_hasAvg)
            g_blendTransparentColor = 0;
        else
            g_blendTransparentColor = ((dword)m_avgB >> 3) + 4 * ((m_avgG & 0x3FFFFFF8) + 32 * (m_avgR & 0x1FFFFF8));
    }

    RECT dstBounds;
    m_api2d->GetSpriteRect(destSurface, &dstBounds);
    g_blendWidth = dstBounds.right;
    g_blendHeight = dstBounds.bottom;
    // The reference pixel loop is hand-written assembly (identical to the
    // INTRODUCTION/TOWN/MENU/RANSACK/STATUS/MAP BlendSurfaces bodies,
    // user-approved 2026-12-25); the __asm block reproduces its EBP frame,
    // register allocation and instruction stream exactly.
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
        and ecx, g_blendTransparentColor
        shl ecx, 10h
        or eax, ecx
        xor ecx, ecx
        test eax, 0FFFFh
        setz cl
        neg cx
        and ecx, g_blendTransparentColor
        or eax, ecx
        xor ecx, ecx
        test ebx, 0FFFF0000h
        setz cl
        neg cx
        and ecx, g_blendTransparentColor
        shl ecx, 10h
        or ebx, ecx
        xor ecx, ecx
        test ebx, 0FFFFh
        setz cl
        neg cx
        and ecx, g_blendTransparentColor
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
        mov cl, g_blendBlueShift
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
