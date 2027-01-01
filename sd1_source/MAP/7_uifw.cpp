#include <windows.h>
#include "ui_types.h"
#include <stdio.h>
#include <string.h>
#include "MAP.h"

double g_typeIconScale = 1.2;

void __fastcall MapLoadLayoutRect(const char *app, const char *key, int id, int dx, int dy, int image, RECT *out)
{
    const char *text = g_path->GetKey(app, key);
    if (!strlen(text))
        return;
    int bottom, right, top, left, itemId;
    sscanf(text, "%d,%d,%d,%d,%d", &itemId, &left, &top, &right, &bottom);
    left += dx;
    top += dy;
    right += dx;
    bottom += dy;
    if (id != -1)
        itemId = id;
    MapFillRect(image, itemId, (int)(left * g_uiScaleX), (int)(top * g_uiScaleY), (int)(right * g_uiScaleX),
                (int)(bottom * g_uiScaleY), out);
}

int __fastcall MapLayoutPositions(const char *layout, RECT *rect, int *xOut, int *yOut)
{
    int valueX;
    int centerX = rect->right / 2;
    int valueY;
    int centerY = rect->bottom / 2;
    int x;
    int y;
    char Buffer[256];
    const char *found;

    found = MapFindToken(layout, "xo:");
    if (found)
    {
        MapSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueX);
        x = (int)(valueX * g_uiScaleX - centerX);
    }
    else
    {
        x = centerX;
    }

    found = MapFindToken(layout, "yo:");
    if (found)
    {
        MapSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueY);
        y = (int)(valueY * g_uiScaleY - centerY);
    }
    else
    {
        y = centerY;
    }

    found = MapFindToken(layout, "xl:");
    if (found)
    {
        MapSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueX);
        x = (int)(valueX * g_uiScaleX);
    }

    found = MapFindToken(layout, "yl:");
    if (found)
    {
        MapSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueY);
        y = (int)(valueY * g_uiScaleY);
    }

    found = MapFindToken(layout, "xr:");
    if (found)
    {
        MapSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueX);
        x = (int)(valueX * g_uiScaleX - rect->right);
    }

    found = MapFindToken(layout, "yr:");
    if (found)
    {
        MapSplitToken(found, Buffer, ",");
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

int __fastcall MapParseFormat(const char *app, const char *key, int surface, void *out)
{
    int scaleFlag = 1;
    int hasImage = 0;
    int fontSize = 0;
    int red, green, blue;
    int width, height;
    int image;
    int newSurface;
    COLORREF color = 40191;
    char fontName[256];
    char fileName[256];
    RECT imageRect = {0, 0, 0, 0};
    RECT textRect = {0, 0, 0, 0};
    RECT rect = {0, 0, 0, 0};
    const char *layout;
    const char *found;
    const char *rest;
    int oldSurface;
    UI_FORMAT_BLOCK *formatBlock;

    if (!out)
        return 0;
    formatBlock = (UI_FORMAT_BLOCK *)out;
    memset(formatBlock, 0, sizeof(UI_FORMAT_BLOCK));
    formatBlock->surfaces[0] = -1234;

    layout = g_path->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = MapFindToken(layout, "font:\"");
    if (found)
    {
        rest = MapSplitToken(found, fontName, ",");
        sscanf(rest, "%d,%d", &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_fontScaleBias;
            fontSize = (int)((double)fontSize / denom);
        }
    }

    found = MapFindToken(layout, "file:\"");
    if (found)
    {
        MapSplitToken(found, fileName, "\"");
        image = MapLoadImage(fileName, ReturnedString);
        formatBlock->surfaces[0] = image;
        g_api2d->GetSpriteRect((dword)image, &imageRect);
        hasImage = 1;
    }

    found = MapFindToken(layout, "rgb:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, "txt:\"");
    if (found)
    {
        MapSplitToken(found, formatBlock->head.text, "\"");
        g_font->MeasureText(fontName, fontSize, 0, formatBlock->head.text, &width, &height);
        textRect.top = 0;
        textRect.left = 0;
        textRect.right = width;
        textRect.bottom = height;
    }

    found = MapFindToken(layout, "run:\"");
    if (found)
    {
        MapSplitToken(found, formatBlock->run, "\"");
        _strlwr(formatBlock->run);
    }

    found = MapFindToken(layout, "rgbfont:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        g_font->m_hasAvg = 1;
        g_font->m_avgR = red;
        g_font->m_avgG = green;
        g_font->m_avgB = blue;
    }

    if (hasImage)
    {
        if (surface >= 0)
        {
            rect = imageRect;
            MapLayoutPositions(layout, &rect, &formatBlock->x, &formatBlock->y);
            OffsetRect(&rect, formatBlock->x, formatBlock->y);
            MapBlitRect(surface, formatBlock->surfaces[0], &rect, 1);
        }
    }
    else if (!strlen(formatBlock->head.text))
    {
        return 1;
    }

    rect = textRect;
    MapLayoutPositions(layout, &rect, &formatBlock->x, &formatBlock->y);
    oldSurface = formatBlock->surfaces[0];
    if (strlen(formatBlock->head.text))
    {
        newSurface = MapCreateSurface(&rect);
        formatBlock->surfaces[0] = newSurface;
        if (hasImage)
            MapBlitImage(newSurface, oldSurface, 0, 0, 0);
    }
    OffsetRect(&rect, formatBlock->x, formatBlock->y);

    MapDrawText(g_font, fontName, fontSize, formatBlock->surfaces[0], 0, 0, 0, 0, color, formatBlock->head.text);
    if (surface >= 0)
    {
        MapDrawText(g_font, fontName, fontSize, surface, formatBlock->x, formatBlock->y, 0, 0, color,
                    formatBlock->head.text);
    }

    g_font->m_hasAvg = 0;
    return 1;
}

CEdit *__fastcall MapCreateText(const char *app, const char *key, int surface, int id, UI_NOTIFY callback, dword owner,
                                UI_2D *r2d)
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
    char fontName[256];
    char token[256];
    RECT rect = {0, 0, 0, 0};
    RECT imageRect = {0, 0, 0, 0};
    const char *layout;
    const char *found;
    const char *rest;
    CEdit *panel;

    layout = g_path->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = MapFindToken(layout, "font:\"");
    if (found)
    {
        rest = MapSplitToken(found, fontName, ",");
        sscanf(rest, "%d,%d", &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_fontScaleBias;
            fontSize = (int)((double)fontSize / denom);
        }
    }

    found = MapFindToken(layout, "type:");
    if (found)
    {
        MapSplitToken(found, token, ",");
        sscanf(token, "%d", &type);
    }

    found = MapFindToken(layout, "shadow:");
    if (found)
    {
        MapSplitToken(found, token, ",");
        sscanf(token, "%d", &shadow);
    }

    found = MapFindToken(layout, "dx:");
    if (found)
    {
        MapSplitToken(found, token, "\"");
        sscanf(token, "%d", &dxValue);
        rect.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : g_oneFloat));
    }

    found = MapFindToken(layout, "dy:");
    if (found)
    {
        MapSplitToken(found, token, "\"");
        sscanf(token, "%d", &dyValue);
        rect.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : g_oneFloat));
    }

    found = MapFindToken(layout, "rgb:\"");
    if (found)
    {
        int red, green, blue;
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, "rgb1:\"");
    if (found)
    {
        int red, green, blue;
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        shadowColor = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    rect.left = 0;
    rect.top = 0;
    MapLayoutPositions(layout, &rect, &xOffset, &yOffset);
    OffsetRect(&rect, xOffset, yOffset);

    if (type >= 0)
    {
        g_api2d->GetSpriteRect(g_typeIcons[type].surface, &imageRect);
        MapFillRect(surface, type, rect.left - imageRect.right, rect.top - imageRect.bottom,
                    rect.right + imageRect.right, rect.bottom + imageRect.bottom, 0);
    }

    if (shadow)
        MapBlitRect(surface, g_shadowTexture, &rect, 1);

    panel = r2d->CreateTextPanel(id, &rect, g_font, fontName, fontSize, surface, callback, owner);
    panel->m_shadowColor = (dword)shadowColor;
    panel->m_color = (dword)color;
    return panel;
}

int __fastcall MapCreateButton(const char *app, const char *key, int surface, int id, int options, int flags,
                               UI_NOTIFY callback, dword owner, void *slot, UI_2D *r2d)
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
    int stateSurface;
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
    copyCaption2 = options & 0x80000;
    if (copyCaption2)
        strcpy(savedCaption, formatBlock->head.button.caption2);
    memset(formatBlock, 0, sizeof(UI_FORMAT_BLOCK));

    fileName[0] = 0;
    colors[0] = 48639;
    colors[1] = 0xFFFFFF;
    colors[2] = 33510;
    colors[3] = 25780;

    layout = g_path->GetKey(app, key);
    if (!strlen(layout))
        return 0;
    formatBlock->type = -1;

    found = MapFindToken(layout, "font:\"");
    if (found)
    {
        rest = MapSplitToken(found, fontName, ",");
        sscanf(rest, "%d,%d", &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_fontScaleBias;
            fontSize = (int)((double)fontSize / denom);
        }
    }

    found = MapFindToken(layout, "file:\"");
    if (found)
    {
        MapSplitToken(found, fileName, "\"");
        if (strlen(fileName))
        {
            for (i = 0; i < (int)(UI_BUTTON_SUFFIX_COUNT); ++i)
            {
                sprintf(Buffer, "%s%s.tga", fileName, g_buttonSuffixes[i]);
                image = MapLoadImage(Buffer, ReturnedString);
                if (image >= 0)
                {
                    g_api2d->GetSpriteRect((dword)image, &imageRect);
                    stateSurface = MapCreateSurface(&imageRect);
                    formatBlock->surfaces[i] = stateSurface;
                    MapBlitImage(stateSurface, image, 0, 0, 0);
                }
            }
            g_api2d->GetSpriteRect(formatBlock->surfaces[0], &imageRect);
        }
    }

    found = MapFindToken(layout, "type:");
    if (found)
    {
        MapSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &formatBlock->type);
    }

    found = MapFindToken(layout, "txt1:\"");
    if (found)
        MapSplitToken(found, formatBlock->head.button.caption2, "\"");

    found = MapFindToken(layout, "txt:\"");
    if (found)
    {
        MapSplitToken(found, formatBlock->head.button.caption, "\"");
        if (copyCaption2)
            strcpy(formatBlock->head.button.caption, savedCaption);
        if (strlen(formatBlock->head.button.caption) > 1)
            sprintf(Buffer, "A%sA", formatBlock->head.button.caption);
        else
            sprintf(Buffer, "%s", formatBlock->head.button.caption);
        g_font->MeasureText(fontName, fontSize, 0, Buffer, &width, &height);
        rect.top = 0;
        rect.left = 0;
        rect.right = width;
        rect.bottom = height;
        if (formatBlock->type >= 0)
        {
            g_api2d->GetSpriteRect(g_typeIcons[formatBlock->type].surface, &iconRect);
            rect.right += (int)((double)iconRect.right * g_typeIconScale);
            rect.bottom += (int)((double)iconRect.bottom * g_typeIconScale);
        }
    }

    options &= 0xFFF7FFFF;

    found = MapFindToken(layout, "dx:");
    if (found)
    {
        sscanf(found, "%d", &dxValue);
        rect.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : g_oneFloat));
    }

    found = MapFindToken(layout, "dy:");
    if (found)
    {
        sscanf(found, "%d", &dyValue);
        rect.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : g_oneFloat));
    }

    found = MapFindToken(layout, "run:\"");
    if (found)
        MapSplitToken(found, formatBlock->run, "\"");

    found = MapFindToken(layout, "rgbn:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        colors[0] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, "rgba:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        colors[1] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, "rgbd:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        colors[2] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, "rgbi:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        colors[3] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, "rgbfont:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        g_font->m_hasAvg = 1;
        g_font->m_avgR = red;
        g_font->m_avgG = green;
        g_font->m_avgB = blue;
    }

    if (strlen(fileName))
        rect = imageRect;
    MapLayoutPositions(layout, &rect, &formatBlock->x, &formatBlock->y);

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
            stateSurface = MapCreateSurface(&localRect);
            formatBlock->surfaces[buttonSurfaceIndex] = stateSurface;
            MapBlitRects(stateSurface, surface, &localRect, &rect, 0);
        }
        if (strlen(formatBlock->head.button.caption))
        {
            MapDrawText(g_font, fontName, fontSize, formatBlock->surfaces[buttonSurfaceIndex],
                        (int)((localRect.right - localRect.left) / 2),
                        (int)((localRect.bottom - localRect.top) / 2 + 1), 5, 0, colors[buttonSurfaceIndex],
                        formatBlock->head.button.caption);
        }
        if (formatBlock->type >= 0)
        {
            MapFillRect(formatBlock->surfaces[buttonSurfaceIndex], formatBlock->type, localRect.left, localRect.top,
                        localRect.right, localRect.bottom, 0);
        }
    }

    widget = r2d->CreateButton(id, &rect, options, flags, callback, owner);
    formatBlock->widget = widget;
    for (i = 0; i < UI_CONTROL_BUTTON_SURFACE_COUNT; ++i)
    {
        widget->m_btnSurfaces[i] = formatBlock->surfaces[i];
        widget->m_btnColors[i] = (dword)colors[i];
    }

    g_font->m_hasAvg = 0;
    return 1;
}

CScrollBar *__fastcall MapCreateTextBox(const char *app, const char *key, int surface, UI_2D *r2d, int id, void *desc,
                                        UI_NOTIFY callback, dword owner)
{
    int type, scrollUpX, scrollUpY, scrollDownX, scrollDownY, editBoxX, editBoxY, height;
    type = -1;
    sscanf(g_path->GetKey(app, key), "%d,%d,%d,%d,%d,%d,%d,%d", &type, &scrollUpX, &scrollUpY, &scrollDownX,
           &scrollDownY, &editBoxX, &editBoxY, &height);

    MAP_EDITBOX_LAYOUT *layout = (MAP_EDITBOX_LAYOUT *)desc;
    layout->scrollUpX = (int)(scrollUpX * g_uiScaleX - g_editBoxScrollWidth);
    layout->scrollUpY = (int)(scrollUpY * g_uiScaleY);
    layout->scrollDownX = (int)(scrollDownX * g_uiScaleX - g_editBoxScrollWidth);
    layout->scrollDownY = (int)(scrollDownY * g_uiScaleY);
    layout->editBoxX = (int)(editBoxX * g_uiScaleX - g_editBoxScrollWidth);
    layout->editBoxY = (int)(editBoxY * g_uiScaleY);
    layout->height = (int)(height * g_uiScaleY);

    RECT box;
    box.left = layout->editBoxX;
    box.top = layout->editBoxY;
    box.right = layout->editBoxX + 22;
    box.bottom = layout->editBoxY + layout->height;
    CScrollBar *edit = r2d->CreateEditBox(id, &box, 10, callback, owner);

    RECT rectUp;
    RECT rectDown;
    g_api2d->GetSpriteRect(g_scrollUpTex[0], &rectUp);
    OffsetRect(&rectUp, layout->scrollUpX, layout->scrollUpY);
    g_api2d->GetSpriteRect(g_scrollDownTex[0], &rectDown);
    OffsetRect(&rectDown, layout->scrollDownX, layout->scrollDownY);
    r2d->AttachEditBoxButtons(edit, &rectUp, &rectDown, 0, 7);

    if (type == -1)
    {
        RECT spriteRectA;
        RECT spriteRectB;
        RECT spriteRectC;
        g_api2d->GetSpriteRect(g_unk_100555A0, &spriteRectA);
        g_api2d->GetSpriteRect(g_unk_100555A4, &spriteRectB);
        g_api2d->GetSpriteRect(g_unk_100555A8, &spriteRectC);
    }
    if (type >= 0)
    {
        MapFillRect(surface, 2, rectUp.left - 7, rectUp.top - 7, rectDown.right + 7, rectDown.bottom + 7, 0);
    }
    return edit;
}
