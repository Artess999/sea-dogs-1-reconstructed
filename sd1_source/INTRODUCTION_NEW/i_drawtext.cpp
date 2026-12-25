#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"

long __cdecl IntroDrawText(INTRO_FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                           COLORREF color, char *fmt, ...)
{
    LONG result;
    LONG fontId;
    int glyphSurface;
    HDC textDC;
    int outputSurface;
    int destY;
    int xAligned;
    int destX;
    int yAligned;
    HGDIOBJ previousFont;
    RECT textRect;
    RECT positionRect;
    RECT drawRect;
    int alignRight;
    int renderSurface;
    int alignCenterX;
    int measuredWidth;
    int alignCenterY;
    int measuredHeight;
    int alignBottom;
    RECT srcRect;
    RECT dstRect;
    RECT surfaceRect;
    char formattedText[2048];
    va_list va;

    va_start(va, fmt);
    xAligned = 0;
    yAligned = 0;
    vsprintf(formattedText, fmt, va);
    fontId = font->GetFont(face, size);
    result = fontId;
    if (fontId >= 0)
    {
        font->MeasureFont(fontId, formattedText, &measuredWidth, &measuredHeight);
        result = measuredWidth;
        textRect.left = 0;
        textRect.right = measuredWidth;
        textRect.top = 0;
        textRect.bottom = measuredHeight;
        if (measuredWidth > 0 && measuredHeight > 0)
        {
            renderSurface = (int)font->m_api2d->CreateSprite(&textRect);
            positionRect.right = textRect.right;
            positionRect.top = textRect.top;
            positionRect.left = textRect.left;
            positionRect.bottom = textRect.bottom;
            drawRect = positionRect;
            result = 2 * (textRect.right - textRect.left);
            drawRect.left = 0;
            drawRect.top = 0;
            drawRect.right = result;
            drawRect.bottom = 2 * (textRect.bottom - textRect.top);
            if (result != 0)
            {
                if (drawRect.bottom != 0)
                {
                    glyphSurface = (int)font->m_api2d->CreateSprite(&drawRect);
                    alignCenterX = flags & 1;
                    if (flags & 1)
                    {
                        OffsetRect(&positionRect, (long)(x - textRect.right * 0.5f), 0);
                        xAligned = 1;
                    }
                    alignCenterY = flags & 4;
                    if (flags & 4)
                    {
                        OffsetRect(&positionRect, 0, (long)(y - textRect.bottom * 0.5f));
                        yAligned = 1;
                    }
                    alignRight = flags & 2;
                    if (flags & 2)
                    {
                        OffsetRect(&positionRect, x - textRect.right, 0);
                        xAligned = 1;
                    }
                    alignBottom = flags & 8;
                    if (flags & 8)
                    {
                        OffsetRect(&positionRect, 0, y - textRect.bottom);
                        yAligned = 1;
                    }
                    if (!xAligned)
                        OffsetRect(&positionRect, x, 0);
                    if (!yAligned)
                        OffsetRect(&positionRect, 0, y);
                    font->m_api2d->DrawSpriteBlend(0, glyphSurface, surface, &drawRect, &positionRect, 0);
                    textDC = font->m_api2d->GetSpriteDC(glyphSurface);
                    SetBkMode(textDC, 1);
                    SetTextColor(textDC, color);
                    previousFont = SelectObject(textDC, font->m_fonts[fontId].font);
                    DrawTextA(textDC, formattedText, strlen(formattedText), &drawRect, ((flags2 & 1) ^ 1) | 4);
                    SelectObject(textDC, previousFont);
                    font->m_api2d->ReleaseSpriteDC(glyphSurface, textDC);
                    outputSurface = renderSurface;
                    font->BlendSurfaces(renderSurface, glyphSurface);
                    font->m_api2d->GetSpriteRect(outputSurface, &surfaceRect);
                    destY = y;
                    destX = x;
                    if (alignCenterX)
                        destX = (long)(x - textRect.right * 0.5f);
                    if (alignCenterY)
                        destY = (long)(y - textRect.bottom * 0.5f);
                    if (alignRight)
                        destX -= textRect.right;
                    if (alignBottom)
                        destY -= textRect.bottom;
                    if (outputSurface >= 0)
                    {
                        font->m_api2d->GetSpriteRect(outputSurface, &srcRect);
                        dstRect = srcRect;
                        OffsetRect(&dstRect, destX, destY);
                        font->ClipBlit(surface, &srcRect, &dstRect);
                        font->m_api2d->DrawSpriteBlend(0, surface, outputSurface, &dstRect, &srcRect, 1);
                    }
                    font->m_api2d->ReleaseSprite(outputSurface);
                    return (long)font->m_api2d->ReleaseSprite(glyphSurface);
                }
            }
        }
    }
    return result;
}
