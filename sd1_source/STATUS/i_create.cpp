#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "STATUS.h"
#include "ui_2d.h"

void __fastcall STATUS_GetIniRect(const char *app, const char *key, int flags, int dx, int dy, int surface, RECT *out)
{
    const char *iniValue = g_path->GetString(app, key);
    if (strlen(iniValue))
    {
        int ignored;
        int left;
        int right;
        int top;
        int bottom;
        sscanf(iniValue, "%d,%d,%d,%d,%d", &ignored, &left, &top, &right, &bottom);
        left += dx;
        top += dy;
        right += dx;
        bottom += dy;
        if (out)
        {
            out->left = (int)(left * g_scaleXBase);
            out->right = (int)(right * g_scaleXBase);
            out->top = (int)(top * g_scaleYBase);
            out->bottom = (int)(bottom * g_scaleYBase);
        }
    }
}

void __fastcall STATUS_ParseRect(const char *value, RECT *rect, int *outX, int *outY)
{
    int coordY = 0;
    int centerX = rect->right / 2;
    int centerY = rect->bottom / 2;
    int coordX = 0;
    int resultX;
    int resultY;
    char buffer[256];
    const char *mark;

    mark = FindMarker(value, "xo:");
    if (mark)
    {
        STATUS_CutToken(mark, buffer, ",");
        sscanf(buffer, "%d", &coordX);
        resultX = (int)(coordX * g_scaleXBase - centerX);
    }
    else
    {
        resultX = centerX;
    }
    mark = FindMarker(value, "yo:");
    if (mark)
    {
        STATUS_CutToken(mark, buffer, ",");
        sscanf(buffer, "%d", &coordY);
        resultY = (int)(coordY * g_scaleYBase - centerY);
    }
    else
    {
        resultY = centerY;
    }
    mark = FindMarker(value, "xl:");
    if (mark)
    {
        STATUS_CutToken(mark, buffer, ",");
        sscanf(buffer, "%d", &coordX);
        resultX = (int)(coordX * g_scaleXBase);
    }
    mark = FindMarker(value, "yl:");
    if (mark)
    {
        STATUS_CutToken(mark, buffer, ",");
        sscanf(buffer, "%d", &coordY);
        resultY = (int)(coordY * g_scaleYBase);
    }
    mark = FindMarker(value, "xr:");
    if (mark)
    {
        STATUS_CutToken(mark, buffer, ",");
        sscanf(buffer, "%d", &coordX);
        resultX = (int)(coordX * g_scaleXBase - rect->right);
    }
    mark = FindMarker(value, "yr:");
    if (mark)
    {
        STATUS_CutToken(mark, buffer, ",");
        sscanf(buffer, "%d", &coordY);
        resultY = (int)(coordY * g_scaleYBase - rect->bottom);
    }
    *outX = resultX;
    *outY = resultY;
}

int __fastcall STATUS_CreateText(const char *app, const char *key, int surface, STATUS_ITEM_DESC *desc)
{
    int alreadyScaled = 1;
    int hasImage = 0;
    int color = 40191;
    int fontSize = 0;
    int red, green, blue;
    int textWidth;
    int textHeight;
    RECT workRect;
    RECT textRect = {0, 0, 0, 0};
    RECT imageRect = {0, 0, 0, 0};
    char fontName[256];
    char token[256];
    const char *formatString;
    const char *mark;

    if (!desc)
        return 0;
    memset(desc, 0, sizeof(UI_FORMAT_BLOCK));
    desc->m_surfaces[0] = -1234;
    formatString = g_path->GetString(app, key);
    if (!strlen(formatString))
        return 0;

    mark = FindMarker(formatString, "font:\"");
    if (mark)
    {
        const char *rest = STATUS_CutToken(mark, fontName, ",");
        sscanf(rest, "%d,%d", &fontSize, &alreadyScaled);
        if (!alreadyScaled && g_scaleXBase != g_zeroFloat)
        {
            float scale = g_scaleXBase;
            scale += g_fontScaleBias;
            fontSize = (int)((double)fontSize / scale);
        }
    }
    mark = FindMarker(formatString, "file:\"");
    if (mark)
    {
        STATUS_CutToken(mark, token, "\"");
        int handle = LoadCachedImage(token, g_texturePath);
        desc->m_surfaces[0] = handle;
        g_api2d->GetSpriteRect(handle, &imageRect);
        hasImage = 1;
    }
    mark = FindMarker(formatString, "rgb:\"");
    if (mark)
    {
        sscanf(mark, "%d,%d,%d", &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(formatString, "txt:\"");
    if (mark)
    {
        STATUS_CutToken(mark, desc->m_text, "\"");
        g_uiFont->MeasureText(fontName, fontSize, 0, desc->m_text, &textWidth, &textHeight);
        textRect.top = 0;
        textRect.left = 0;
        textRect.right = textWidth;
        textRect.bottom = textHeight;
    }
    mark = FindMarker(formatString, "run:\"");
    if (mark)
    {
        STATUS_CutToken(mark, desc->m_fontName, "\"");
        _strlwr(desc->m_fontName);
    }
    mark = FindMarker(formatString, "rgbfont:\"");
    if (mark)
    {
        sscanf(mark, "%d,%d,%d", &red, &green, &blue);
        g_uiFont->m_hasAvg = 1;
        g_uiFont->m_avgR = red;
        g_uiFont->m_avgG = green;
        g_uiFont->m_avgB = blue;
    }
    if (hasImage)
    {
        if (surface >= 0)
        {
            workRect = imageRect;
            STATUS_ParseRect(formatString, &workRect, &desc->m_dx, &desc->m_dy);
            OffsetRect(&workRect, desc->m_dx, desc->m_dy);
            BlitImageRect(surface, desc->m_surfaces[0], &workRect, 1);
        }
    }
    else if (!strlen(desc->m_text))
    {
        return 1;
    }

    workRect = textRect;
    STATUS_ParseRect(formatString, &workRect, &desc->m_dx, &desc->m_dy);
    int oldSurface = desc->m_surfaces[0];
    if (strlen(desc->m_text))
    {
        int newSurface = CreateSurface(&workRect);
        desc->m_surfaces[0] = newSurface;
        if (hasImage)
            BlitImageAuto(newSurface, oldSurface, 0, 0, 0);
    }
    OffsetRect(&workRect, desc->m_dx, desc->m_dy);
    STATUS_DrawText(g_uiFont, fontName, fontSize, desc->m_surfaces[0], 0, 0, 0, 0, color, desc->m_text);
    if (surface >= 0)
        STATUS_DrawText(g_uiFont, fontName, fontSize, surface, desc->m_dx, desc->m_dy, 0, 0, color, desc->m_text);
    g_uiFont->m_hasAvg = 0;
    return 1;
}

CEdit *__fastcall STATUS_CreateEdit(const char *app, const char *key, int surface, int id, int callback, void *thisArg,
                                    UI_2D *wrapper)
{
    int alreadyScaled = 1;
    int typeIndex = -1;
    int hasShadow = 1;
    int fontSize = 0;
    int textColor = 13565951;
    int altColor = 13565951;
    int dxValue;
    int dyValue;
    int offsetX;
    int offsetY;
    float scale;
    RECT rect = {0, 0, 0, 0};
    RECT typeRect;
    char token[256];
    char fontName[256];
    const char *formatString;
    const char *mark;

    formatString = g_path->GetString(app, key);
    if (!strlen(formatString))
        return 0;

    mark = FindMarker(formatString, "font:\"");
    if (mark)
    {
        const char *rest = STATUS_CutToken(mark, fontName, ",");
        sscanf(rest, "%d,%d", &fontSize, &alreadyScaled);
        if (!alreadyScaled && g_scaleXBase != g_zeroFloat)
        {
            scale = g_scaleXBase;
            scale += g_fontScaleBias;
            fontSize = (int)((double)fontSize / scale);
        }
    }
    mark = FindMarker(formatString, "type:");
    if (mark)
    {
        STATUS_CutToken(mark, token, ",");
        sscanf(token, "%d", &typeIndex);
    }
    mark = FindMarker(formatString, "shadow:");
    if (mark)
    {
        STATUS_CutToken(mark, token, ",");
        sscanf(token, "%d", &hasShadow);
    }
    mark = FindMarker(formatString, "dx:");
    if (mark)
    {
        STATUS_CutToken(mark, token, "\"");
        sscanf(token, "%d", &dxValue);
        scale = alreadyScaled ? g_scaleXBase : g_oneFloat;
        rect.right = (int)(dxValue * scale);
    }
    mark = FindMarker(formatString, "dy:");
    if (mark)
    {
        STATUS_CutToken(mark, token, "\"");
        sscanf(token, "%d", &dyValue);
        scale = alreadyScaled ? g_scaleYBase : g_oneFloat;
        rect.bottom = (int)(dyValue * scale);
    }
    mark = FindMarker(formatString, "rgb:\"");
    if (mark)
    {
        int red, green, blue;
        sscanf(mark, "%d,%d,%d", &red, &green, &blue);
        textColor = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(formatString, "rgb1:\"");
    if (mark)
    {
        int blue, green, red;
        sscanf(mark, "%d,%d,%d", &blue, &green, &red);
        altColor = (blue & 0xFF) | ((green & 0xFF) << 8) | ((red & 0xFF) << 16);
    }
    rect.left = 0;
    rect.top = 0;
    STATUS_ParseRect(formatString, &rect, &offsetX, &offsetY);
    OffsetRect(&rect, offsetX, offsetY);
    if (typeIndex >= 0)
        g_api2d->GetSpriteRect(g_typeImages[typeIndex][0], &typeRect);
    if (hasShadow)
        BlitImageRect(surface, g_textureTrans, &rect, 1);
    CEdit *edit =
        wrapper->CreateTextPanel(id, &rect, g_uiFont, fontName, fontSize, surface, (UI_NOTIFY)callback, (dword)thisArg);
    edit->m_color = textColor;
    edit->m_shadowColor = altColor;
    return edit;
}

int __fastcall STATUS_CreateLabel(const char *app, const char *key, int surface, STATUS_LABEL_DESC *desc, int baseX,
                                  int baseY, int textFlags, int drawNow)
{
    const char *xMarker = 0;
    const char *yMarker = 0;
    int alreadyScaled = 1;
    int dyValue = 0, dxValue = 0, textWidth = 0, markerX = 0, textHeight = 0, markerY = 0;
    char token[256];
    const char *formatString;
    const char *mark;

    if (!desc)
        return 0;
    memset(desc, 0, sizeof(UI_FORMAT));
    desc->m_color = 6541055;
    formatString = g_path->GetString(app, key);
    if (!strlen(formatString))
        return 0;

    mark = FindMarker(formatString, "font:\"");
    if (mark)
    {
        const char *rest = STATUS_CutToken(mark, desc->m_fontName, ",");
        sscanf(rest, "%d,%d", &desc->m_fontSize, &alreadyScaled);
        float scale = g_fontScaleBias + g_scaleXBase;
        if (!alreadyScaled && g_scaleXBase != g_zeroFloat)
            desc->m_fontSize = (int)((double)desc->m_fontSize / scale);
    }
    mark = FindMarker(formatString, "txt:\"");
    if (mark)
    {
        STATUS_CutToken(mark, desc->m_text, "\"");
        g_uiFont->MeasureText(desc->m_fontName, desc->m_fontSize, textFlags, desc->m_text, &textWidth, &textHeight);
        desc->m_rect.top = 0;
        desc->m_rect.left = 0;
        desc->m_rect.right = textWidth;
        desc->m_rect.bottom = textHeight;
    }
    mark = FindMarker(formatString, "dx:");
    if (mark)
    {
        STATUS_CutToken(mark, token, "\"");
        sscanf(token, "%d", &dxValue);
        desc->m_rect.right = (int)((alreadyScaled ? g_scaleXBase : g_oneFloat) * dxValue);
    }
    mark = FindMarker(formatString, "dy:");
    if (mark)
    {
        STATUS_CutToken(mark, token, "\"");
        sscanf(token, "%d", &dyValue);
        desc->m_rect.bottom = (int)((alreadyScaled ? g_scaleYBase : g_oneFloat) * dyValue);
    }
    mark = FindMarker(formatString, "xo:");
    if (mark)
    {
        xMarker = mark;
        desc->m_flags |= 1;
    }
    mark = FindMarker(formatString, "yo:");
    if (mark)
    {
        yMarker = mark;
        desc->m_flags |= 4;
    }
    mark = FindMarker(formatString, "xl:");
    if (mark)
        xMarker = mark;
    mark = FindMarker(formatString, "yl:");
    if (mark)
        yMarker = mark;
    mark = FindMarker(formatString, "xr:");
    if (mark)
    {
        xMarker = mark;
        desc->m_flags |= 2;
    }
    mark = FindMarker(formatString, "yr:");
    if (mark)
    {
        yMarker = mark;
        desc->m_flags |= 8;
    }
    mark = FindMarker(formatString, "rgb:\"");
    if (mark)
    {
        int red, green, blue;
        sscanf(mark, "%d,%d,%d", &red, &green, &blue);
        desc->m_color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(formatString, "rgbfont:\"");
    if (mark)
    {
        sscanf(mark, "%d,%d,%d", &g_uiFont->m_avgR, &g_uiFont->m_avgG, &g_uiFont->m_avgB);
        g_uiFont->m_hasAvg = 1;
    }
    if (xMarker)
    {
        sscanf(xMarker, "%d", &markerX);
    }
    if (yMarker)
    {
        sscanf(yMarker, "%d", &markerY);
    }
    desc->m_x = (int)((alreadyScaled ? g_scaleXBase : g_oneFloat) * (baseX + markerX));
    desc->m_y = (int)((alreadyScaled ? g_scaleYBase : g_oneFloat) * (baseY + markerY));
    int flags = desc->m_flags;
    int drawX = desc->m_x;
    int drawY = desc->m_y;
    if (flags & 1)
        drawX = (int)((double)drawX - desc->m_rect.right * g_half);
    if (flags & 4)
        drawY = (int)((double)drawY - desc->m_rect.bottom * g_half);
    if (flags & 2)
        drawX -= desc->m_rect.right;
    if (flags & 8)
        drawY -= desc->m_rect.bottom;
    OffsetRect(&desc->m_rect, drawX, drawY);
    if (drawNow)
        STATUS_DrawText(g_uiFont, desc->m_fontName, desc->m_fontSize, surface, desc->m_x, desc->m_y, desc->m_flags,
                        textFlags, desc->m_color, desc->m_text);
    g_uiFont->m_hasAvg = 0;
    return 1;
}

int __fastcall STATUS_CreateButton(const char *app, const char *key, int surface, int id, int stateFlags,
                                   int buttonFlags, int callback, void *thisArg, STATUS_ITEM_DESC *desc, UI_2D *wrapper)
{
    int fontSize = 0;
    int alreadyScaled = 1;
    int red, green, blue;
    int dxValue, dyValue;
    int textWidth, textHeight;
    int i;
    RECT rect = {0, 0, 0, 0};
    RECT imageRect = {0, 0, 0, 0};
    char buffer[256];
    char fontName[256];
    char fileName[256];
    char savedAltText[256];
    const char *formatString;
    const char *mark;

    if (!desc)
        return 0;
    if (stateFlags & 0x80000)
        strcpy(savedAltText, desc->m_altText);
    memset(desc, 0, sizeof(UI_FORMAT_BLOCK));
    fileName[0] = 0;
    int colors[5];
    colors[0] = 48639;
    colors[1] = 0xFFFFFF;
    colors[2] = 33510;
    colors[3] = 25780;
    formatString = g_path->GetString(app, key);
    if (!strlen(formatString))
        return 0;

    desc->m_type = -1;
    mark = FindMarker(formatString, "font:\"");
    if (mark)
    {
        const char *rest = STATUS_CutToken(mark, fontName, ",");
        sscanf(rest, "%d,%d", &fontSize, &alreadyScaled);
        if (!alreadyScaled && g_scaleXBase != g_zeroFloat)
        {
            float scale = g_scaleXBase;
            scale += g_fontScaleBias;
            fontSize = (int)((double)fontSize / scale);
        }
    }
    mark = FindMarker(formatString, "file:\"");
    if (mark)
    {
        STATUS_CutToken(mark, fileName, "\"");
        if (strlen(fileName))
        {
            for (i = 0; i < UI_BUTTON_SUFFIX_COUNT; ++i)
            {
                char *suffix = g_stateSuffixes[i];
                sprintf(buffer, "%s%s.tga", fileName, suffix);
                int handle = LoadCachedImage(buffer, g_texturePath);
                if (handle >= 0)
                {
                    g_api2d->GetSpriteRect(handle, &imageRect);
                    int surf = CreateSurface(&imageRect);
                    desc->m_surfaces[i] = surf;
                    BlitImageAuto(surf, handle, 0, 0, 0);
                }
            }
            g_api2d->GetSpriteRect(desc->m_surfaces[0], &imageRect);
        }
    }
    mark = FindMarker(formatString, "type:");
    if (mark)
    {
        STATUS_CutToken(mark, buffer, ",");
        sscanf(buffer, "%d", &desc->m_type);
    }
    mark = FindMarker(formatString, "txt1:\"");
    if (mark)
        STATUS_CutToken(mark, desc->m_altText, "\"");
    mark = FindMarker(formatString, "txt:\"");
    if (mark)
    {
        STATUS_CutToken(mark, desc->m_text, "\"");
        if (stateFlags & 0x80000)
            strcpy(desc->m_text, savedAltText);
        if (strlen(desc->m_text) > 1)
            sprintf(buffer, "A%sA", desc->m_text);
        else
            sprintf(buffer, "%s", desc->m_text);
        g_uiFont->MeasureText(fontName, fontSize, 0, buffer, &textWidth, &textHeight);
        rect.top = 0;
        rect.left = 0;
        rect.right = textWidth;
        rect.bottom = textHeight;
        if (desc->m_type >= 0)
        {
            RECT typeRect;
            g_api2d->GetSpriteRect(g_typeImages[desc->m_type][0], &typeRect);
            rect.right += (int)((double)typeRect.right * g_typeIconScale);
            rect.bottom += (int)((double)typeRect.bottom * g_typeIconScale);
        }
    }
    stateFlags &= 0xFFF7FFFF;
    mark = FindMarker(formatString, "dx:");
    if (mark)
    {
        sscanf(mark, "%d", &dxValue);
        rect.right = (int)((alreadyScaled ? g_scaleXBase : g_oneFloat) * dxValue);
    }
    mark = FindMarker(formatString, "dy:");
    if (mark)
    {
        sscanf(mark, "%d", &dyValue);
        rect.bottom = (int)((alreadyScaled ? g_scaleYBase : g_oneFloat) * dyValue);
    }
    mark = FindMarker(formatString, "run:\"");
    if (mark)
        STATUS_CutToken(mark, desc->m_fontName, "\"");
    mark = FindMarker(formatString, "rgbn:\"");
    if (mark)
    {
        sscanf(mark, "%d,%d,%d", &red, &green, &blue);
        colors[0] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(formatString, "rgba:\"");
    if (mark)
    {
        sscanf(mark, "%d,%d,%d", &red, &green, &blue);
        colors[1] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(formatString, "rgbd:\"");
    if (mark)
    {
        sscanf(mark, "%d,%d,%d", &red, &green, &blue);
        colors[2] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(formatString, "rgbi:\"");
    if (mark)
    {
        sscanf(mark, "%d,%d,%d", &red, &green, &blue);
        colors[3] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(formatString, "rgbfont:\"");
    if (mark)
    {
        sscanf(mark, "%d,%d,%d", &red, &green, &blue);
        g_uiFont->m_hasAvg = 1;
        g_uiFont->m_avgR = red;
        g_uiFont->m_avgG = green;
        g_uiFont->m_avgB = blue;
    }
    if (strlen(fileName))
        rect = imageRect;
    STATUS_ParseRect(formatString, &rect, &desc->m_dx, &desc->m_dy);
    RECT surfaceRect;
    rect.bottom++;
    surfaceRect.left = rect.left;
    surfaceRect.top = rect.top;
    surfaceRect.right = rect.right;
    surfaceRect.bottom = rect.bottom;
    OffsetRect(&rect, desc->m_dx, desc->m_dy);

    for (i = 0; i < (int)(STATUS_ITEM_SURFACE_COUNT); ++i)
    {
        if (!strlen(fileName))
        {
            int surf = CreateSurface(&surfaceRect);
            desc->m_surfaces[i] = surf;
            DrawImageRaw(surf, surface, &surfaceRect, &rect, 0);
        }
        if (strlen(desc->m_text))
            STATUS_DrawText(g_uiFont, fontName, fontSize, desc->m_surfaces[i],
                            (surfaceRect.right - surfaceRect.left) / 2, (surfaceRect.bottom - surfaceRect.top) / 2 + 1,
                            5, 0, colors[i], desc->m_text);
    }
    CButton *button = wrapper->CreateButton(id, &rect, stateFlags, buttonFlags, (UI_NOTIFY)callback, (dword)thisArg);
    desc->m_control = button;
    for (i = 0; i < (int)(UI_CONTROL_BUTTON_SURFACE_COUNT); ++i)
    {
        button->m_btnSurfaces[i] = desc->m_surfaces[i];
        button->m_btnColors[i] = colors[i];
    }
    g_uiFont->m_hasAvg = 0;
    return 1;
}
