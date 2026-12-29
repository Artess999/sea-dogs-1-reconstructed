// UI format / control creation helpers.
#include <windows.h>
#include "ui_types.h"
#include <stdio.h>
#include <string.h>
#include "MAP.h"

// ref 0x1001bb20
double g_unk_1bb20 = 1.2;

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
    int centerX;
    int valueY;
    int centerY;
    int x;
    int y;
    char Buffer[256];
    const char *found;

    found = MapFindToken(layout, "xo:");
    if (found)
    {
        MapSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueX);
        centerX = rect->right / 2;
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
        centerY = rect->bottom / 2;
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
    int fontSize;
    int red, green, blue;
    int width, height;
    int image;
    int newSurface;
    COLORREF color = 40191;
    char fontName[256];
    char fileName[256];
    RECT imageRect;
    RECT textRect;
    RECT rc;
    const char *layout;
    const char *found;
    const char *rest;
    int oldSurface;
    UI_FORMAT_BLOCK *formatBlock;

    if (!out)
        return 0;
    formatBlock = (UI_FORMAT_BLOCK *)out;
    memset(formatBlock, 0, 0x1D0);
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
            denom += g_unk_1bb1c;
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
            rc = imageRect;
            MapLayoutPositions(layout, &rc, &formatBlock->x, &formatBlock->y);
            OffsetRect(&rc, formatBlock->x, formatBlock->y);
            MapBlitRect(surface, formatBlock->surfaces[0], &rc, 1);
        }
    }
    else if (!strlen(formatBlock->head.text))
    {
        return 1;
    }

    rc = textRect;
    MapLayoutPositions(layout, &rc, &formatBlock->x, &formatBlock->y);
    oldSurface = formatBlock->surfaces[0];
    if (strlen(formatBlock->head.text))
    {
        newSurface = MapCreateSurface(&rc);
        formatBlock->surfaces[0] = newSurface;
        if (hasImage)
            MapBlitImage(newSurface, oldSurface, 0, 0, 0);
    }
    OffsetRect(&rc, formatBlock->x, formatBlock->y);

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
    int fontSize;
    int color = 0xCEFFFF;
    int color2 = 0xCEFFFF;
    int dxValue;
    int dyValue;
    int xOffset;
    int yOffset;
    char fontName[256];
    char token[256];
    RECT rc;
    RECT imageRect;
    const char *layout;
    const char *found;
    const char *rest;
    CEdit *panel;
    UI_TEXT_PANEL_STATE *state;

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
            denom += g_unk_1bb1c;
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
        rc.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : g_oneFloat));
    }

    found = MapFindToken(layout, "dy:");
    if (found)
    {
        MapSplitToken(found, token, "\"");
        sscanf(token, "%d", &dyValue);
        rc.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : g_oneFloat));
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
        color2 = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    rc.left = 0;
    rc.top = 0;
    MapLayoutPositions(layout, &rc, &xOffset, &yOffset);
    OffsetRect(&rc, xOffset, yOffset);

    if (type >= 0)
    {
        g_api2d->GetSpriteRect(g_typeIcons[type].surface, &imageRect);
        MapFillRect(surface, type, rc.left - imageRect.right, rc.top - imageRect.bottom, rc.right + imageRect.right,
                    rc.bottom + imageRect.bottom, 0);
    }

    if (shadow)
        MapBlitRect(surface, g_shadowTexture, &rc, 1);

    panel = r2d->CreateTextPanel(id, &rc, g_font, fontName, fontSize, surface, callback, owner);
    state = (UI_TEXT_PANEL_STATE *)panel;
    state->shadowColor = (dword)color2;
    state->color = (dword)color;
    return panel;
}

int __fastcall MapCreateButton(const char *app, const char *key, int surface, int id, int options, int flags,
                               UI_NOTIFY callback, dword owner, void *slot, UI_2D *r2d)
{
    int scaleFlag = 1;
    int fontSize;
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
    // Reference frame reserves five 4-byte entries for the button colours;
    // only the four states are initialised and used.
    COLORREF colors[5];
    RECT rc;
    RECT imageRect;
    RECT iconRect;
    RECT localRect;
    const char *layout;
    const char *found;
    const char *rest;
    const char *suffix;
    int *surfaceSlot;
    int count;
    int i;
    CButton *widget;
    UI_BUTTON_STATE *buttonState;
    UI_FORMAT_BLOCK *formatBlock;

    if (!slot)
        return 0;
    formatBlock = (UI_FORMAT_BLOCK *)slot;
    copyCaption2 = options & 0x80000;
    if (copyCaption2)
        strcpy(savedCaption, formatBlock->head.button.caption2);
    memset(formatBlock, 0, 0x1D0);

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
            denom += g_unk_1bb1c;
            fontSize = (int)((double)fontSize / denom);
        }
    }

    found = MapFindToken(layout, "file:\"");
    if (found)
    {
        MapSplitToken(found, fileName, "\"");
        if (strlen(fileName))
        {
            suffix = g_buttonSuffixes[0];
            surfaceSlot = &formatBlock->surfaces[0];
            do
            {
                sprintf(Buffer, "%s%s.tga", fileName, suffix);
                image = MapLoadImage(Buffer, ReturnedString);
                if (image >= 0)
                {
                    g_api2d->GetSpriteRect((dword)image, &imageRect);
                    stateSurface = MapCreateSurface(&imageRect);
                    *surfaceSlot = stateSurface;
                    MapBlitImage(stateSurface, image, 0, 0, 0);
                }
                ++surfaceSlot;
                suffix += 20;
            } while ((int)suffix < (int)(g_buttonSuffixes[0] + sizeof(g_buttonSuffixes)));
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
        rc.top = 0;
        rc.left = 0;
        rc.right = width;
        rc.bottom = height;
        if (formatBlock->type >= 0)
        {
            g_api2d->GetSpriteRect(g_typeIcons[formatBlock->type].surface, &iconRect);
            rc.right += (int)((double)iconRect.right * g_unk_1bb20);
            rc.bottom += (int)((double)iconRect.bottom * g_unk_1bb20);
        }
    }

    options &= 0xFFF7FFFF;

    found = MapFindToken(layout, "dx:");
    if (found)
    {
        sscanf(found, "%d", &dxValue);
        rc.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : g_oneFloat));
    }

    found = MapFindToken(layout, "dy:");
    if (found)
    {
        sscanf(found, "%d", &dyValue);
        rc.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : g_oneFloat));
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
        rc = imageRect;
    MapLayoutPositions(layout, &rc, &formatBlock->x, &formatBlock->y);

    rc.bottom = rc.bottom + 1;
    localRect.left = rc.left;
    localRect.top = rc.top;
    localRect.right = rc.right;
    localRect.bottom = rc.bottom;
    OffsetRect(&rc, formatBlock->x, formatBlock->y);

    for (count = 0; count < 4; ++count)
    {
        if (!strlen(fileName))
        {
            stateSurface = MapCreateSurface(&localRect);
            formatBlock->surfaces[count] = stateSurface;
            MapBlitRects(stateSurface, surface, &localRect, &rc, 0);
        }
        if (strlen(formatBlock->head.button.caption))
        {
            MapDrawText(g_font, fontName, fontSize, formatBlock->surfaces[count],
                        (int)((localRect.right - localRect.left) / 2),
                        (int)((localRect.bottom - localRect.top) / 2 + 1), 5, 0, colors[count],
                        formatBlock->head.button.caption);
        }
        if (formatBlock->type >= 0)
        {
            MapFillRect(formatBlock->surfaces[count], formatBlock->type, localRect.left, localRect.top, localRect.right,
                        localRect.bottom, 0);
        }
    }

    widget = r2d->CreateButton(id, &rc, options, flags, callback, owner);
    formatBlock->widget = widget;
    buttonState = (UI_BUTTON_STATE *)widget;
    for (i = 0; i < 4; ++i)
    {
        buttonState->surfaces[i] = formatBlock->surfaces[i];
        buttonState->colors[i] = (dword)colors[i];
    }

    g_font->m_hasAvg = 0;
    return 1;
}

CScrollBar *__fastcall MapCreateTextBox(const char *app, const char *key, int surface, UI_2D *r2d, int id, void *desc,
                                        UI_NOTIFY callback, dword owner)
{
    int type, x1, y1, x2, y2, x3, y3, height;
    type = -1;
    sscanf(g_path->GetKey(app, key), "%d,%d,%d,%d,%d,%d,%d,%d", &type, &x1, &y1, &x2, &y2, &x3, &y3, &height);

    MAP_EDITBOX_LAYOUT *layout = (MAP_EDITBOX_LAYOUT *)desc;
    layout->x1 = (int)(x1 * g_uiScaleX - g_editBoxScrollWidth);
    layout->y1 = (int)(y1 * g_uiScaleY);
    layout->x2 = (int)(x2 * g_uiScaleX - g_editBoxScrollWidth);
    layout->y2 = (int)(y2 * g_uiScaleY);
    layout->x3 = (int)(x3 * g_uiScaleX - g_editBoxScrollWidth);
    layout->y3 = (int)(y3 * g_uiScaleY);
    layout->height = (int)(height * g_uiScaleY);

    RECT box;
    box.left = layout->x3;
    box.top = layout->y3;
    box.right = layout->x3 + 22;
    box.bottom = layout->y3 + layout->height;
    CScrollBar *edit = r2d->CreateEditBox(id, &box, 10, callback, owner);

    RECT rectUp;
    RECT rectDown;
    g_api2d->GetSpriteRect(g_scrollUpTex[0], &rectUp);
    OffsetRect(&rectUp, layout->x1, layout->y1);
    g_api2d->GetSpriteRect(g_scrollDownTex[0], &rectDown);
    OffsetRect(&rectDown, layout->x2, layout->y2);
    r2d->AttachEditBoxButtons(edit, &rectUp, &rectDown, 0, 7);

    if (type == -1)
    {
        RECT unusedRect1;
        RECT unusedRect2;
        RECT unusedRect3;
        g_api2d->GetSpriteRect(g_unk_100555A0, &unusedRect1);
        g_api2d->GetSpriteRect(g_unk_100555A4, &unusedRect2);
        g_api2d->GetSpriteRect(g_unk_100555A8, &unusedRect3);
    }
    if (type >= 0)
    {
        MapFillRect(surface, 2, rectUp.left - 7, rectUp.top - 7, rectDown.right + 7, rectDown.bottom + 7, 0);
    }
    return edit;
}
