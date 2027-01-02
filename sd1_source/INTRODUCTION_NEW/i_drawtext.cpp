#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"

long __cdecl IntroDrawText(FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                           COLORREF color, char *fmt, ...)
{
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

    if (!font || !fmt)
    {
        return 0;
    }
    va_start(va, fmt);
    xAligned = 0;
    yAligned = 0;
    _vsnprintf(formattedText, sizeof(formattedText), fmt, va);
    formattedText[sizeof(formattedText) - 1] = 0;
    va_end(va);
    fontId = font->GetFont(face, size);
    if (fontId >= 0)
    {
        font->MeasureFont(fontId, formattedText, &measuredWidth, &measuredHeight);
        textRect.left = 0;
        textRect.right = measuredWidth;
        textRect.top = 0;
        textRect.bottom = measuredHeight;
        if (measuredWidth > 0 && measuredHeight > 0)
        {
            renderSurface = (int)font->m_api2d->CreateSprite(&textRect);
            drawRect = textRect;
            positionRect = textRect;
            drawRect.right = drawRect.right - drawRect.left;
            drawRect.left = 0;
            drawRect.bottom = drawRect.bottom - drawRect.top;
            drawRect.top = 0;
            drawRect.right += drawRect.right;
            drawRect.bottom += drawRect.bottom;
            if (drawRect.right != 0)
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
    return 0;
}
