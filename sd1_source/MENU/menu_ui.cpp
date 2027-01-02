#include "MENU.h"
#include "ui_types.h"
#include "MENU_menu.h"
#include "w_controls.h"
#include "MENU_2d.h"
#include "MENU_font.h"
#include "MENU_path.h"
#include "MENU_helpers.h"

int __fastcall QueryIconSurfaceRects(const char *lpAppName, const char *lpKeyName, int)
{
    int iconSetIndex;
    int field2;
    int field3;
    int field4;
    RECT rectA;
    RECT rectB;
    RECT rectC;

    sscanf(g_menuPath->GetKey(lpAppName, lpKeyName), "%d,%d,%d,%d", &iconSetIndex, &field2, &field3, &field4);
    g_api2d->GetSpriteRect(g_iconSets[iconSetIndex].surfaceA, &rectA);
    g_api2d->GetSpriteRect(g_iconSets[iconSetIndex].surfaceC, &rectB);
    return (int)g_api2d->GetSpriteRect(g_iconSets[iconSetIndex].surfaceB, &rectC);
}

void __fastcall LoadLayoutRect(const char *lpAppName, const char *lpKeyName, int forcedType, int offsetX, int offsetY,
                               int surface, RECT *out)
{
    const char *text = g_menuPath->GetKey(lpAppName, lpKeyName);
    if (!strlen(text))
        return;
    int bottom;
    int right;
    int top;
    int left;
    int type;
    sscanf(text, "%d,%d,%d,%d,%d", &type, &left, &top, &right, &bottom);
    left += offsetX;
    top += offsetY;
    right += offsetX;
    bottom += offsetY;
    if (forcedType != -1)
        type = forcedType;
    FillScaledRect(surface, type, (int)(left * g_uiScaleX), (int)(top * g_uiScaleY), (int)(right * g_uiScaleX),
                   (int)(bottom * g_uiScaleY), out);
}

int __fastcall RequestScreenSwitch(int screenIndex)
{
    if (screenIndex < 0)
    {
        return 0;
    }
    g_screenSwitchPending = 1;
    g_pendingScreen = screenIndex;
    if (g_currentScreen >= 0)
    {
        return g_screenWindows[g_currentScreen]->Activate();
    }
    return 1;
}

int __fastcall ParseLayoutPosition(const char *layout, RECT *rect, int *xOut, int *yOut)
{
    const char *found;
    int valueX = 0;
    int valueY = 0;
    int centerX = rect->right / 2;
    int centerY = rect->bottom / 2;
    int x;
    int y;
    char Buffer[256];

    found = FindLayoutToken(layout, "xo:");
    if (found)
    {
        CopyToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueX);
        x = (int)(valueX * g_uiScaleX - centerX);
    }
    else
    {
        x = centerX;
    }

    found = FindLayoutToken(layout, "yo:");
    if (found)
    {
        CopyToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueY);
        y = (int)(valueY * g_uiScaleY - centerY);
    }
    else
    {
        y = centerY;
    }

    found = FindLayoutToken(layout, "xl:");
    if (found)
    {
        CopyToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueX);
        x = (int)(valueX * g_uiScaleX);
    }

    found = FindLayoutToken(layout, "yl:");
    if (found)
    {
        CopyToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueY);
        y = (int)(valueY * g_uiScaleY);
    }

    found = FindLayoutToken(layout, "xr:");
    if (found)
    {
        CopyToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueX);
        x = (int)(valueX * g_uiScaleX - rect->right);
    }

    found = FindLayoutToken(layout, "yr:");
    if (found)
    {
        CopyToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueY);
        y = (int)(valueY * g_uiScaleY - rect->bottom);
        *xOut = x;
        *yOut = y;
        return y;
    }
    *xOut = x;
    *yOut = y;
    return (int)xOut;
}

int __fastcall ParseTextFormatSlot(const char *app, const char *key, int surface, MENU_UI_SLOT *slot)
{
    UI_FORMAT_BLOCK *formatBlock = (UI_FORMAT_BLOCK *)slot;
    int scaleFlag = 1;
    int hasImage = 0;
    int fontSize = 0;
    int red;
    int green;
    int blue;
    int textWidth;
    int textHeight;
    int newSurface;
    int oldSurface;
    RECT rect = {0, 0, 0, 0};
    RECT textRect = {0, 0, 0, 0};
    RECT imageRect = {0, 0, 0, 0};
    COLORREF color = 40191;
    char fontName[256];
    char fileName[256];
    const char *layout;
    const char *found;
    const char *rest;

    if (!formatBlock)
        return 0;
    memset(formatBlock, 0, sizeof(UI_FORMAT_BLOCK));
    formatBlock->surfaces[0] = -1234;
    layout = g_menuPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = FindLayoutToken(layout, "font:\"");
    if (found)
    {
        rest = CopyToken(found, fontName, ",");
        sscanf(rest, "%d,%d", &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_fontSizeAdjust;
            fontSize = (int)((double)fontSize / denom);
        }
    }

    found = FindLayoutToken(layout, "file:\"");
    if (found)
    {
        CopyToken(found, fileName, "\"");
        newSurface = LoadImageCached(fileName, g_pathPrefix);
        formatBlock->surfaces[0] = newSurface;
        g_api2d->GetSpriteRect((dword)newSurface, &imageRect);
        hasImage = 1;
    }

    found = FindLayoutToken(layout, "rgb:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, "txt:\"");
    if (found)
    {
        CopyToken(found, formatBlock->head.text, "\"");
        g_menuFont->MeasureText(fontName, fontSize, 0, formatBlock->head.text, &textWidth, &textHeight);
        textRect.top = 0;
        textRect.left = 0;
        textRect.right = textWidth;
        textRect.bottom = textHeight;
    }

    found = FindLayoutToken(layout, "run:\"");
    if (found)
    {
        CopyToken(found, formatBlock->run, "\"");
        _strlwr(formatBlock->run);
    }

    found = FindLayoutToken(layout, "rgbfont:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        g_menuFont->m_hasAvg = 1;
        g_menuFont->m_avgR = red;
        g_menuFont->m_avgG = green;
        g_menuFont->m_avgB = blue;
    }

    if (hasImage)
    {
        if (surface >= 0)
        {
            rect = imageRect;
            ParseLayoutPosition(layout, &rect, &formatBlock->x, &formatBlock->y);
            OffsetRect(&rect, formatBlock->x, formatBlock->y);
            DrawImageRect(surface, formatBlock->surfaces[0], &rect, 1);
        }
    }
    else if (!strlen(formatBlock->head.text))
    {
        return 1;
    }

    rect = textRect;
    ParseLayoutPosition(layout, &rect, &formatBlock->x, &formatBlock->y);
    oldSurface = formatBlock->surfaces[0];
    if (strlen(formatBlock->head.text))
    {
        newSurface = CreateTrackedSurface(&rect);
        formatBlock->surfaces[0] = newSurface;
        if (hasImage)
            DrawImageAt(newSurface, oldSurface, 0, 0, 0);
    }
    OffsetRect(&rect, formatBlock->x, formatBlock->y);

    MenuDrawText(g_menuFont, fontName, fontSize, formatBlock->surfaces[0], 0, 0, 0, 0, color, formatBlock->head.text);
    if (surface >= 0)
    {
        MenuDrawText(g_menuFont, fontName, fontSize, surface, formatBlock->x, formatBlock->y, 0, 0, color,
                     formatBlock->head.text);
    }
    g_menuFont->m_hasAvg = 0;
    return 1;
}

int __fastcall CreateLayoutTextPanel(const char *app, const char *key, int surface, int id, int callback, int owner,
                                     UI_2D *menu2d)
{
    int scaleFlag = 1;
    int type = -1;
    int shadow = 1;
    int fontSize = 0;
    int color = 0xCEFFFF;
    int shadowColor = 0xCEFFFF;
    int dxValue;
    int dyValue;
    int xOffset;
    int yOffset;
    float scale;
    char fontName[256];
    char Buffer[256];
    RECT rect = {0, 0, 0, 0};
    RECT iconRect;
    const char *layout;
    const char *found;
    const char *rest;
    CEdit *panel;

    layout = g_menuPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = FindLayoutToken(layout, "font:\"");
    if (found)
    {
        rest = CopyToken(found, fontName, ",");
        sscanf(rest, "%d,%d", &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_fontSizeAdjust;
            fontSize = (int)(fontSize / denom);
        }
    }

    found = FindLayoutToken(layout, "type:");
    if (found)
    {
        CopyToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &type);
    }

    found = FindLayoutToken(layout, "shadow:");
    if (found)
    {
        CopyToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &shadow);
    }

    found = FindLayoutToken(layout, "dx:");
    if (found)
    {
        CopyToken(found, Buffer, "\"");
        sscanf(Buffer, "%d", &dxValue);
        scale = scaleFlag ? g_uiScaleX : g_oneFloat;
        rect.right = (LONG)(dxValue * scale);
    }

    found = FindLayoutToken(layout, "dy:");
    if (found)
    {
        CopyToken(found, Buffer, "\"");
        sscanf(Buffer, "%d", &dyValue);
        scale = scaleFlag ? g_uiScaleY : g_oneFloat;
        rect.bottom = (LONG)(dyValue * scale);
    }

    found = FindLayoutToken(layout, "rgb:\"");
    if (found)
    {
        int red, green, blue;
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, "rgb1:\"");
    if (found)
    {
        int red, green, blue;
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        shadowColor = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    rect.left = 0;
    rect.top = 0;
    ParseLayoutPosition(layout, &rect, &xOffset, &yOffset);
    OffsetRect(&rect, xOffset, yOffset);

    if (type >= 0)
    {
        g_api2d->GetSpriteRect(g_typeIconSurfaces[type][0], &iconRect);
        FillScaledRect(surface, type, rect.left - iconRect.right, rect.top - iconRect.bottom,
                       rect.right + iconRect.right, rect.bottom + iconRect.bottom, 0);
    }

    if (shadow)
        DrawImageRect(surface, (int)g_textShadowImage, &rect, 1);

    panel =
        menu2d->CreateTextPanel(id, &rect, g_menuFont, fontName, fontSize, surface, (UI_NOTIFY)callback, (dword)owner);
    panel->m_shadowColor = (dword)shadowColor;
    panel->m_color = (dword)color;
    return (int)panel;
}

int __fastcall ParseTextFormatWithPath(LOCALIZED_PATH *path, const char *app, const char *key, int surface,
                                       UI_FORMAT *format, int x, int y, int flags, int draw)
{
    LOCALIZED_PATH *oldPath;
    int result;

    oldPath = g_menuPath;
    g_menuPath = path;
    result = ParseTextFormat(app, key, surface, format, x, y, flags, draw);
    g_menuPath = oldPath;
    return result;
}

int __fastcall ParseTextFormat(const char *lpAppName, const char *lpKeyName, int surface, UI_FORMAT *formatDesc,
                               int offsetX, int offsetY, int textFlags, int draw)
{
    const char *xToken = 0;
    const char *yToken = 0;
    int scaleFlag = 1;
    int finalX;
    int finalY;
    int dxValue;
    int dyValue;
    int rawX;
    int rawY;
    int width;
    int height;
    const char *layout;
    const char *found;
    const char *rest;
    char Buffer[256];

    if (!formatDesc)
        return 0;
    memset(formatDesc, 0, sizeof(UI_FORMAT));
    formatDesc->color = 6541055;
    layout = g_menuPath->GetKey(lpAppName, lpKeyName);
    if (!strlen(layout))
        return 0;

    found = FindLayoutToken(layout, "font:\"");
    if (found)
    {
        rest = CopyToken(found, formatDesc->fontName, ",");
        sscanf(rest, "%d,%d", &formatDesc->fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_fontSizeAdjust;
            formatDesc->fontSize = (int)(formatDesc->fontSize / denom);
        }
    }

    found = FindLayoutToken(layout, "txt:\"");
    if (found)
    {
        CopyToken(found, formatDesc->text, "\"");
        g_menuFont->MeasureText(formatDesc->fontName, formatDesc->fontSize, textFlags, formatDesc->text, &width,
                                &height);
        formatDesc->rect.top = 0;
        formatDesc->rect.left = 0;
        formatDesc->rect.right = width;
        formatDesc->rect.bottom = height;
    }

    found = FindLayoutToken(layout, "dx:");
    if (found)
    {
        CopyToken(found, Buffer, "\"");
        sscanf(Buffer, "%d", &dxValue);
        formatDesc->rect.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : g_oneFloat));
    }

    found = FindLayoutToken(layout, "dy:");
    if (found)
    {
        CopyToken(found, Buffer, "\"");
        sscanf(Buffer, "%d", &dyValue);
        formatDesc->rect.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : g_oneFloat));
    }

    found = FindLayoutToken(layout, "xo:");
    if (found)
    {
        xToken = found;
        formatDesc->flags |= 1;
    }

    found = FindLayoutToken(layout, "yo:");
    if (found)
    {
        yToken = found;
        formatDesc->flags |= 4;
    }

    found = FindLayoutToken(layout, "xl:");
    if (found)
        xToken = found;

    found = FindLayoutToken(layout, "yl:");
    if (found)
        yToken = found;

    found = FindLayoutToken(layout, "xr:");
    if (found)
    {
        xToken = found;
        formatDesc->flags |= 2;
    }

    found = FindLayoutToken(layout, "yr:");
    if (found)
    {
        yToken = found;
        formatDesc->flags |= 8;
    }

    found = FindLayoutToken(layout, "rgb:\"");
    if (found)
    {
        int red;
        int green;
        int blue;
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        formatDesc->color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, "rgbfont:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &g_menuFont->m_avgR, &g_menuFont->m_avgG, &g_menuFont->m_avgB);
        g_menuFont->m_hasAvg = 1;
    }

    sscanf(xToken, "%d", &rawX);
    sscanf(yToken, "%d", &rawY);

    formatDesc->x = (int)((offsetX + rawX) * (scaleFlag ? g_uiScaleX : g_oneFloat));
    formatDesc->y = (int)((offsetY + rawY) * (scaleFlag ? g_uiScaleY : g_oneFloat));

    finalX = formatDesc->x;
    finalY = formatDesc->y;
    if (formatDesc->flags & 1)
        finalX = (int)(finalX - formatDesc->rect.right * 0.5f);
    if (formatDesc->flags & 4)
        finalY = (int)(finalY - formatDesc->rect.bottom * 0.5f);
    if (formatDesc->flags & 2)
        finalX -= formatDesc->rect.right;
    if (formatDesc->flags & 8)
        finalY -= formatDesc->rect.bottom;
    OffsetRect(&formatDesc->rect, finalX, finalY);

    if (draw)
    {
        MenuDrawText(g_menuFont, formatDesc->fontName, formatDesc->fontSize, surface, formatDesc->x, formatDesc->y,
                     formatDesc->flags, textFlags, formatDesc->color, formatDesc->text);
    }
    g_menuFont->m_hasAvg = 0;
    return 1;
}

int __fastcall CreateLayoutButton(const char *app, const char *key, int surface, int id, int style, int flags,
                                  int callback, int owner, MENU_UI_SLOT *slot, UI_2D *menu2d)
{
    int scaleFlag = 1;
    int fontSize = 0;
    int copyCaption2;
    int red;
    int green;
    int blue;
    int width;
    int height;
    int dxValue;
    int dyValue;
    int image;
    int newSurface;
    char Buffer[256];
    char fontName[256];
    char fileName[256];
    char savedCaption[256];
    COLORREF colors[5];
    RECT rect = {0, 0, 0, 0};
    RECT imageRect = {0, 0, 0, 0};
    RECT iconRect;
    RECT localRect = {0, 0, 0, 0};
    const char *layout;
    const char *found;
    const char *rest;
    int buttonSurfaceIndex;
    int i;
    CButton *widget;
    UI_FORMAT_BLOCK *formatBlock;

    if (!slot)
        return 0;
    formatBlock = (UI_FORMAT_BLOCK *)slot;
    copyCaption2 = style & 0x80000;
    if (copyCaption2)
        strcpy(savedCaption, formatBlock->head.button.caption2);
    memset(formatBlock, 0, sizeof(UI_FORMAT_BLOCK));
    fileName[0] = 0;
    colors[0] = 48639;
    colors[1] = 0xFFFFFF;
    colors[2] = 33510;
    colors[3] = 25780;

    layout = g_menuPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;
    formatBlock->type = -1;

    found = FindLayoutToken(layout, "font:\"");
    if (found)
    {
        rest = CopyToken(found, fontName, ",");
        sscanf(rest, "%d,%d", &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_fontSizeAdjust;
            fontSize = (int)((double)fontSize / denom);
        }
    }

    found = FindLayoutToken(layout, "file:\"");
    if (found)
    {
        CopyToken(found, fileName, "\"");
        if (strlen(fileName))
        {
            for (i = 0; i < (int)(UI_BUTTON_SUFFIX_COUNT); ++i)
            {
                sprintf(Buffer, "%s%s.tga", fileName, MenuButtonSuffixes[i]);
                image = LoadImageCached(Buffer, g_pathPrefix);
                if (image >= 0)
                {
                    g_api2d->GetSpriteRect((dword)image, &imageRect);
                    newSurface = CreateTrackedSurface(&imageRect);
                    formatBlock->surfaces[i] = newSurface;
                    DrawImageAt(newSurface, image, 0, 0, 0);
                }
            }
            g_api2d->GetSpriteRect(formatBlock->surfaces[0], &imageRect);
        }
    }

    found = FindLayoutToken(layout, "type:");
    if (found)
    {
        CopyToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &formatBlock->type);
    }

    found = FindLayoutToken(layout, "txt1:\"");
    if (found)
        CopyToken(found, formatBlock->head.button.caption2, "\"");

    found = FindLayoutToken(layout, "txt:\"");
    if (found)
    {
        CopyToken(found, formatBlock->head.button.caption, "\"");
        if (copyCaption2)
            strcpy(formatBlock->head.button.caption, savedCaption);
        if (strlen(formatBlock->head.button.caption) > 1)
            sprintf(Buffer, "A%sA", formatBlock->head.button.caption);
        else
            sprintf(Buffer, "%s", formatBlock->head.button.caption);
        g_menuFont->MeasureText(fontName, fontSize, 0, Buffer, &width, &height);
        rect.top = 0;
        rect.left = 0;
        rect.right = width;
        rect.bottom = height;
        if (formatBlock->type >= 0)
        {
            g_api2d->GetSpriteRect(g_typeIconSurfaces[formatBlock->type][0], &iconRect);
            rect.right += (int)((double)iconRect.right * g_iconPaddingScale);
            rect.bottom += (int)((double)iconRect.bottom * g_iconPaddingScale);
        }
    }

    style &= 0xFFF7FFFF;

    found = FindLayoutToken(layout, "dx:");
    if (found)
    {
        sscanf(found, "%d", &dxValue);
        rect.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : g_oneFloat));
    }

    found = FindLayoutToken(layout, "dy:");
    if (found)
    {
        sscanf(found, "%d", &dyValue);
        rect.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : g_oneFloat));
    }

    found = FindLayoutToken(layout, "run:\"");
    if (found)
        CopyToken(found, formatBlock->run, "\"");

    found = FindLayoutToken(layout, "rgbn:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        colors[0] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, "rgba:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        colors[1] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, "rgbd:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        colors[2] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, "rgbi:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        colors[3] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, "rgbfont:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        g_menuFont->m_hasAvg = 1;
        g_menuFont->m_avgR = red;
        g_menuFont->m_avgG = green;
        g_menuFont->m_avgB = blue;
    }

    if (strlen(fileName))
        rect = imageRect;
    ParseLayoutPosition(layout, &rect, &formatBlock->x, &formatBlock->y);

    rect.bottom = rect.bottom + 1;
    localRect.left = rect.left;
    localRect.top = rect.top;
    localRect.right = rect.right;
    localRect.bottom = rect.bottom;
    OffsetRect(&rect, formatBlock->x, formatBlock->y);

    for (buttonSurfaceIndex = 0; buttonSurfaceIndex < UI_FORMAT_SURFACE_COUNT; ++buttonSurfaceIndex)
    {
        if (!strlen(fileName))
        {
            newSurface = CreateTrackedSurface(&localRect);
            formatBlock->surfaces[buttonSurfaceIndex] = newSurface;
            BlitClipped(newSurface, surface, &localRect, &rect, 0);
        }
        if (strlen(formatBlock->head.button.caption))
        {
            MenuDrawText(g_menuFont, fontName, fontSize, formatBlock->surfaces[buttonSurfaceIndex],
                         (int)((localRect.right - localRect.left) / 2),
                         (int)((localRect.bottom - localRect.top) / 2 + 1), 5, 0, colors[buttonSurfaceIndex],
                         formatBlock->head.button.caption);
        }
        if (formatBlock->type >= 0)
        {
            FillScaledRect(formatBlock->surfaces[buttonSurfaceIndex], formatBlock->type, localRect.left, localRect.top,
                           localRect.right, localRect.bottom, 0);
        }
    }

    widget = menu2d->CreateButton(id, &rect, style, flags, (UI_NOTIFY)callback, (dword)owner);
    formatBlock->widget = widget;
    for (i = 0; i < UI_CONTROL_BUTTON_SURFACE_COUNT; ++i)
    {
        widget->m_btnSurfaces[i] = formatBlock->surfaces[i];
        widget->m_btnColors[i] = (dword)colors[i];
    }
    g_menuFont->m_hasAvg = 0;
    return 1;
}

int __fastcall ParseControlEntry(const char *app, const char *key, void *out)
{
    MENU_CONTROL_ENTRY *controlFormat = (MENU_CONTROL_ENTRY *)out;
    const char *xToken = 0;
    const char *yToken = 0;
    int scaleFlag = 1;
    int finalX;
    int finalY;
    int dxValue;
    int dyValue;
    int rawX;
    int rawY;
    int width;
    int height;
    int flags;
    const char *layout;
    const char *found;
    const char *rest;
    char Buffer[256];

    memset(controlFormat, 0, sizeof(MENU_CONTROL_ENTRY));
    controlFormat->color = 6541055;
    layout = g_menuPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = FindLayoutToken(layout, "font:\"");
    if (found)
    {
        rest = CopyToken(found, controlFormat->fontName, ",");
        sscanf(rest, "%d,%d", &controlFormat->fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_fontSizeAdjust;
            controlFormat->fontSize = (int)((double)controlFormat->fontSize / denom);
        }
    }

    found = FindLayoutToken(layout, "txt:\"");
    if (found)
    {
        CopyToken(found, controlFormat->text, "\"");
        g_menuFont->MeasureText(controlFormat->fontName, controlFormat->fontSize, 0, controlFormat->text, &width,
                                &height);
        controlFormat->rect.top = 0;
        controlFormat->rect.left = 0;
        controlFormat->rect.right = width;
        controlFormat->rect.bottom = height;
    }

    found = FindLayoutToken(layout, "dx:");
    if (found)
    {
        CopyToken(found, Buffer, "\"");
        sscanf(Buffer, "%d", &dxValue);
        controlFormat->rect.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : g_oneFloat));
    }

    found = FindLayoutToken(layout, "dy:");
    if (found)
    {
        CopyToken(found, Buffer, "\"");
        sscanf(Buffer, "%d", &dyValue);
        controlFormat->rect.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : g_oneFloat));
    }

    found = FindLayoutToken(layout, "xo:");
    if (found)
    {
        xToken = found;
        controlFormat->flags |= 1;
    }

    found = FindLayoutToken(layout, "yo:");
    if (found)
    {
        yToken = found;
        controlFormat->flags |= 4;
    }

    found = FindLayoutToken(layout, "xl:");
    if (found)
        xToken = found;

    found = FindLayoutToken(layout, "yl:");
    if (found)
        yToken = found;

    found = FindLayoutToken(layout, "xr:");
    if (found)
    {
        xToken = found;
        controlFormat->flags |= 2;
    }

    found = FindLayoutToken(layout, "yr:");
    if (found)
    {
        yToken = found;
        controlFormat->flags |= 8;
    }

    found = FindLayoutToken(layout, "rgb:\"");
    if (found)
    {
        int red;
        int green;
        int blue;
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        controlFormat->color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, "code:");
    if (found)
        sscanf(found, "%d", &controlFormat->code);

    found = FindLayoutToken(layout, "key:");
    if (found)
        sscanf(found, "%d", &controlFormat->keyIndex);

    sscanf(xToken, "%d", &rawX);
    sscanf(yToken, "%d", &rawY);

    controlFormat->x = (int)(rawX * (scaleFlag ? g_uiScaleX : g_oneFloat));
    controlFormat->y = (int)(rawY * (scaleFlag ? g_uiScaleY : g_oneFloat));
    finalX = controlFormat->x;
    finalY = controlFormat->y;
    flags = controlFormat->flags;
    if (flags & 1)
        finalX = (int)((double)finalX - controlFormat->rect.right * 0.5f);
    if (flags & 4)
        finalY = (int)((double)finalY - controlFormat->rect.bottom * 0.5f);
    if (flags & 2)
        finalX -= controlFormat->rect.right;
    if (flags & 8)
        finalY -= controlFormat->rect.bottom;
    OffsetRect(&controlFormat->rect, finalX, finalY);
    return 1;
}

int __fastcall CreateLayoutEditBox(const char *app, const char *key, int surface, UI_2D *menu2d, int id, void *desc,
                                   int callback, int owner)
{
    int selector = -1;
    int xCoord = 0;
    int yCoord = 0;
    int bottomCoord = 0;
    int xPos;
    int bottom;
    int top;
    RECT rectA;
    RECT rectB;
    RECT box;
    RECT scrollUpRect;
    RECT scrollDownRect;
    CScrollBar *edit;
    UI_EDITBOX_LAYOUT *layout;

    layout = reinterpret_cast<UI_EDITBOX_LAYOUT *>(desc);
    sscanf(g_menuPath->GetKey(app, key), "%d,%d,%d,%d", &selector, &xCoord, &yCoord, &bottomCoord);
    g_api2d->GetSpriteRect(g_scrollUpNormal, &rectA);
    g_api2d->GetSpriteRect(g_scrollDownNormal, &rectB);

    float offset;
    if (selector == -2)
        offset = g_editBoxLeftMargin;
    else
        offset = rectA.right + g_editBoxMargin;

    xPos = (int)(xCoord * g_uiScaleX - offset);
    layout->xPos = xPos;
    layout->yPos = (int)(yCoord * g_uiScaleY);
    layout->xPos2 = xPos;
    bottom = (int)(bottomCoord * g_uiScaleY - g_editBoxMargin - rectB.bottom);
    layout->bottom = bottom;
    layout->xPos3 = xPos;
    top = layout->yPos + (rectA.bottom + 1);
    layout->top = top;
    layout->height = bottom - top;

    box.left = xPos;
    box.top = top;
    box.right = xPos + rectA.right;
    box.bottom = top + layout->height;

    edit = menu2d->CreateEditBox(id, &box, 10, (UI_NOTIFY)callback, (dword)owner);

    scrollUpRect = rectA;
    OffsetRect(&scrollUpRect, layout->xPos, layout->yPos);
    scrollDownRect = rectB;
    OffsetRect(&scrollDownRect, layout->xPos2, layout->bottom);
    menu2d->AttachEditBoxButtons(edit, &scrollUpRect, &scrollDownRect, 0, 7);

    if (selector == -1)
    {
        RECT upRect, downRect, vlineRect;
        g_api2d->GetSpriteRect(g_scrollSurfaceSets[0].surface0, &upRect);
        g_api2d->GetSpriteRect(g_scrollSurfaceSets[0].surface1, &downRect);
        g_api2d->GetSpriteRect(g_scrollSurfaceSets[0].surface2, &vlineRect);
    }
    if (selector == -2)
    {
        RECT upRect, downRect, vlineRect;
        g_api2d->GetSpriteRect(g_scrollSurfaceSets[1].surface0, &upRect);
        g_api2d->GetSpriteRect(g_scrollSurfaceSets[1].surface1, &downRect);
        g_api2d->GetSpriteRect(g_scrollSurfaceSets[1].surface2, &vlineRect);
    }
    if (selector >= 0)
    {
        FillScaledRect(surface, 2, scrollUpRect.left - 7, scrollUpRect.top - 7, scrollDownRect.right + 7,
                       scrollDownRect.bottom + 7, 0);
    }
    return (int)edit;
}
