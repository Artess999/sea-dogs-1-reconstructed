// UI format / control creation helpers.
#include <windows.h>
#include "ui_types.h"
#include <stdio.h>
#include <string.h>
#include "MAP.h"

void __fastcall MapLoadLayoutRect(const char * app, const char * key, int id,
                                  int dx, int dy, int image, RECT * out)
{
    const char * text = g_path->GetKey(app, key);
    if (!strlen(text))
        return;
    int a, b, c, d, e;
    sscanf(text, aDDDDD, &e, &d, &c, &b, &a);
    d += dx;
    c += dy;
    b += dx;
    a += dy;
    if (id != -1)
        e = id;
    MapFillRect(image, e,
                (int)(d * g_uiScaleX),
                (int)(c * g_uiScaleY),
                (int)(b * g_uiScaleX),
                (int)(a * g_uiScaleY), out);
}

int __fastcall MapLayoutPositions(const char * layout, RECT * rect,
                                  int * xOut, int * yOut)
{
    int x = 0;
    int y = 0;
    int center = 0;
    int valueX = 0;
    int valueY = 0;
    char Buffer[256];
    const char * found;

    found = MapFindToken(layout, aXo);
    if (found)
    {
        MapSplitToken(found, Buffer, sz_1001f00c);
        sscanf(Buffer, aD_46, &valueX);
        center = rect->right / 2;
        x = (int)((double)valueX * g_uiScaleX - (double)center);
    }
    else
    {
        x = center;
    }

    found = MapFindToken(layout, aYo);
    if (found)
    {
        MapSplitToken(found, Buffer, sz_1001f018);
        sscanf(Buffer, aD_47, &valueY);
        center = rect->bottom / 2;
        y = (int)((double)valueY * g_uiScaleY - (double)center);
    }
    else
    {
        y = center;
    }

    found = MapFindToken(layout, aXl);
    if (found)
    {
        MapSplitToken(found, Buffer, sz_1001f024);
        sscanf(Buffer, aD_48, &valueX);
        x = (int)((double)valueX * g_uiScaleX);
    }

    found = MapFindToken(layout, aYl);
    if (found)
    {
        MapSplitToken(found, Buffer, sz_1001f030);
        sscanf(Buffer, aD_49, &valueY);
        y = (int)((double)valueY * g_uiScaleY);
    }

    found = MapFindToken(layout, aXr);
    if (found)
    {
        MapSplitToken(found, Buffer, sz_1001f03c);
        sscanf(Buffer, aD_50, &valueX);
        x = (int)((double)valueX * g_uiScaleX - rect->right);
    }

    found = MapFindToken(layout, aYr);
    if (found)
    {
        MapSplitToken(found, Buffer, sz_1001f048);
        sscanf(Buffer, aD_51, &valueY);
        y = (int)((double)valueY * g_uiScaleY - rect->bottom);
        *xOut = x;
        *yOut = y;
        return y;
    }

    *yOut = y;
    *xOut = x;
    return (int)xOut;
}

int __fastcall MapParseFormat(const char * app, const char * key,
                              int surface, void * out)
{
    int scaleFlag = 1;
    int hasImage = 0;
    int fontSize = 0;
    int red, green, blue;
    int width = 0, height = 0;
    int image;
    int newSurface;
    COLORREF color = 40191;
    char fontName[256];
    char fileName[256];
    RECT imageRect;
    RECT textRect;
    RECT rc;
    const char * layout;
    const char * found;
    const char * rest;
    dword oldSurface;
    UI_FORMAT_BLOCK * Format;

    if (!out)
        return 0;
    Format = (UI_FORMAT_BLOCK *)out;
    memset(Format, 0, 0x1D0);
    Format->surfaces[0] = (dword)-1234;

    layout = g_path->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = MapFindToken(layout, aFont);
    if (found)
    {
        rest = MapSplitToken(found, fontName, sz_1001f058);
        sscanf(rest, aDD_1, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = MapFindToken(layout, aFile);
    if (found)
    {
        MapSplitToken(found, fileName, sz_1001f06c);
        image = MapLoadImage(fileName, ReturnedString);
        Format->surfaces[0] = (dword)image;
        g_api2d->v07((dword)image, &imageRect);
        hasImage = 1;
    }

    found = MapFindToken(layout, aRgb);
    if (found)
    {
        sscanf(found, aDDD_0, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, aTxt);
    if (found)
    {
        MapSplitToken(found, Format->head.text, sz_1001f08c);
        g_font->MeasureText(fontName, fontSize, 0, Format->head.text,
                            &width, &height);
        textRect.left = 0;
        textRect.top = 0;
        textRect.right = width;
        textRect.bottom = height;
    }

    found = MapFindToken(layout, aRun);
    if (found)
    {
        MapSplitToken(found, Format->run, sz_1001f098);
        _strlwr(Format->run);
    }

    found = MapFindToken(layout, aRgbfont);
    if (found)
    {
        sscanf(found, aDDD_1, &red, &green, &blue);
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
            MapLayoutPositions(layout, &rc, &Format->x, &Format->y);
            OffsetRect(&rc, Format->x, Format->y);
            MapBlitRect(surface, (int)Format->surfaces[0], &rc, 1);
        }
    }
    else if (!strlen(Format->head.text))
    {
        return 1;
    }

    rc = textRect;
    MapLayoutPositions(layout, &rc, &Format->x, &Format->y);
    oldSurface = Format->surfaces[0];
    if (strlen(Format->head.text))
    {
        newSurface = MapCreateSurface(&rc);
        Format->surfaces[0] = (dword)newSurface;
        if (hasImage)
            MapBlitImage(newSurface, (int)oldSurface, 0, 0, 0);
    }
    OffsetRect(&rc, Format->x, Format->y);

    MapDrawText(g_font, fontName, fontSize, (int)Format->surfaces[0],
                0, 0, 0, 0, color, Format->head.text);
    if (surface >= 0)
    {
        MapDrawText(g_font, fontName, fontSize, surface,
                    Format->x, Format->y, 0, 0, color, Format->head.text);
    }

    g_font->m_hasAvg = 0;
    return 1;
}

CEdit * __fastcall MapCreateText(const char * app, const char * key,
                               int surface, int a4, MAP_NOTIFY callback, dword owner,
                               MAP_2D * r2d)
{
    int scaleFlag = 1;
    int type = -1;
    int shadow = 1;
    int fontSize = 0;
    int color = 0xCEFFFF;
    int color2 = 0xCEFFFF;
    int dxValue = 0;
    int dyValue = 0;
    int xOffset;
    int yOffset;
    int red, green, blue;
    float scale;
    char fontName[256];
    char token[256];
    RECT rc;
    RECT imageRect;
    const char * layout;
    const char * found;
    const char * rest;
    CEdit * panel;
    UI_TEXT_PANEL_STATE * state;

    layout = g_path->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = MapFindToken(layout, aFont_0);
    if (found)
    {
        rest = MapSplitToken(found, fontName, sz_1001f0bc);
        sscanf(rest, aDD_2, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = MapFindToken(layout, aType);
    if (found)
    {
        MapSplitToken(found, token, sz_1001f0d0);
        sscanf(token, aD_11, &type);
    }

    found = MapFindToken(layout, aShadow);
    if (found)
    {
        MapSplitToken(found, token, sz_1001f0e0);
        sscanf(token, aD_12, &shadow);
    }

    found = MapFindToken(layout, aDx);
    if (found)
    {
        MapSplitToken(found, token, sz_1001f0ec);
        sscanf(token, aD_13, &dxValue);
        scale = scaleFlag ? g_uiScaleX : 1.0f;
        rc.right = (LONG)((double)dxValue * scale);
    }

    found = MapFindToken(layout, aDy);
    if (found)
    {
        MapSplitToken(found, token, sz_1001f0f8);
        sscanf(token, aD_14, &dyValue);
        scale = scaleFlag ? g_uiScaleY : 1.0f;
        rc.bottom = (LONG)((double)dyValue * scale);
    }

    found = MapFindToken(layout, aRgb_0);
    if (found)
    {
        sscanf(found, aDDD_2, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, aRgb1);
    if (found)
    {
        sscanf(found, aDDD_3, &red, &green, &blue);
        color2 = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    rc.left = 0;
    rc.top = 0;
    MapLayoutPositions(layout, &rc, &xOffset, &yOffset);
    OffsetRect(&rc, xOffset, yOffset);

    if (type >= 0)
    {
        g_api2d->v07(g_typeIcons[type].surface, &imageRect);
        MapFillRect(surface, type,
                    rc.left - imageRect.right,
                    rc.top - imageRect.bottom,
                    rc.right + imageRect.right,
                    rc.bottom + imageRect.bottom, 0);
    }

    if (shadow)
        MapBlitRect(surface, g_unk_10020774, &rc, 1);

    panel = r2d->CreateTextPanel(a4, &rc, g_font, fontName, fontSize,
                                 surface, callback, owner);
    state = (UI_TEXT_PANEL_STATE *)panel;
    state->shadowColor = (dword)color2;
    state->color = (dword)color;
    return panel;
}

int __fastcall MapCreateButton(const char * app, const char * key,
                               int surface, int a4, int a5, int a6,
                               MAP_NOTIFY callback, dword owner, void * slot,
                               MAP_2D * r2d)
{
    int scaleFlag = 1;
    int fontSize = 0;
    int copyCaption2;
    int red, green, blue;
    int width = 0, height = 0;
    int dxValue, dyValue;
    int styleFlags;
    int image;
    int stateSurface;
    char Buffer[256];
    char fontName[256];
    char fileName[256];
    char savedCaption[256];
    COLORREF colors[4];
    RECT rc;
    RECT imageRect;
    RECT iconRect;
    RECT localRect;
    const char * layout;
    const char * found;
    const char * rest;
    char * suffix;
    dword * surfaceSlot;
    COLORREF * colorPtr;
    dword * surfacePtr;
    int count;
    int i;
    CButton * widget;
    UI_BUTTON_STATE * buttonState;
    UI_FORMAT_BLOCK * Format;

    if (!slot)
        return 0;
    Format = (UI_FORMAT_BLOCK *)slot;
    copyCaption2 = a5 & 0x80000;
    if (copyCaption2)
        strcpy(savedCaption, Format->head.button.caption2);
    memset(Format, 0, 0x1D0);

    fileName[0] = 0;
    colors[0] = 48639;
    colors[1] = 0xFFFFFF;
    colors[2] = 33510;
    colors[3] = 25780;

    layout = g_path->GetKey(app, key);
    if (!strlen(layout))
        return 0;
    Format->type = -1;

    found = MapFindToken(layout, aFont_1);
    if (found)
    {
        rest = MapSplitToken(found, fontName, sz_1001f1b4);
        sscanf(rest, aDD_3, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = MapFindToken(layout, aFile_0);
    if (found)
    {
        MapSplitToken(found, fileName, sz_1001f1c8);
        if (strlen(fileName))
        {
            suffix = g_buttonSuffixes[0];
            surfaceSlot = &Format->surfaces[0];
            do
            {
                sprintf(Buffer, aSSTga, fileName, suffix);
                image = MapLoadImage(Buffer, ReturnedString);
                if (image >= 0)
                {
                    g_api2d->v07((dword)image, &imageRect);
                    stateSurface = MapCreateSurface(&imageRect);
                    *surfaceSlot = (dword)stateSurface;
                    MapBlitImage(stateSurface, image, 0, 0, 0);
                }
                suffix += 20;
                ++surfaceSlot;
            }
            while (suffix < g_buttonSuffixes[0] + sizeof(g_buttonSuffixes));
            g_api2d->v07(Format->surfaces[0], &imageRect);
        }
    }

    found = MapFindToken(layout, aType_0);
    if (found)
    {
        MapSplitToken(found, Buffer, sz_1001f1e0);
        sscanf(Buffer, aD_15, &Format->type);
    }

    found = MapFindToken(layout, aTxt1);
    if (found)
        MapSplitToken(found, Format->head.button.caption2, sz_1001f1f0);

    found = MapFindToken(layout, aTxt_0);
    if (found)
    {
        MapSplitToken(found, Format->head.button.caption, sz_1001f1fc);
        if (copyCaption2)
            strcpy(Format->head.button.caption, savedCaption);
        if (strlen(Format->head.button.caption) <= 1)
            sprintf(Buffer, aS_12, Format->head.button.caption);
        else
            sprintf(Buffer, aASa, Format->head.button.caption);
        g_font->MeasureText(fontName, fontSize, 0, Buffer, &width, &height);
        rc.left = 0;
        rc.top = 0;
        rc.right = width;
        rc.bottom = height;
        if (Format->type >= 0)
        {
            g_api2d->v07(g_typeIcons[Format->type].surface, &iconRect);
            rc.right += (int)((double)iconRect.right * 1.2);
            rc.bottom += (int)((double)iconRect.bottom * 1.2);
        }
    }

    styleFlags = a5 & 0xFFF7FFFF;

    found = MapFindToken(layout, aDx_0);
    if (found)
    {
        sscanf(found, aD_16, &dxValue);
        rc.right = (LONG)((double)dxValue *
                          (scaleFlag ? g_uiScaleX : 1.0f));
    }

    found = MapFindToken(layout, aDy_0);
    if (found)
    {
        sscanf(found, aD_17, &dyValue);
        rc.bottom = (LONG)((double)dyValue *
                           (scaleFlag ? g_uiScaleY : 1.0f));
    }

    found = MapFindToken(layout, aRun_0);
    if (found)
        MapSplitToken(found, Format->run, sz_1001f224);

    found = MapFindToken(layout, aRgbn);
    if (found)
    {
        sscanf(found, aDDD_4, &red, &green, &blue);
        colors[0] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, aRgba);
    if (found)
    {
        sscanf(found, aDDD_5, &red, &green, &blue);
        colors[1] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, aRgbd);
    if (found)
    {
        sscanf(found, aDDD_6, &red, &green, &blue);
        colors[2] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, aRgbi);
    if (found)
    {
        sscanf(found, aDDD_7, &red, &green, &blue);
        colors[3] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, aRgbfont_0);
    if (found)
    {
        sscanf(found, aDDD_8, &red, &green, &blue);
        g_font->m_hasAvg = 1;
        g_font->m_avgR = red;
        g_font->m_avgG = green;
        g_font->m_avgB = blue;
    }

    if (strlen(fileName))
        rc = imageRect;
    MapLayoutPositions(layout, &rc, &Format->x, &Format->y);

    localRect.left = rc.left;
    localRect.top = rc.top;
    localRect.right = rc.right;
    localRect.bottom = rc.bottom + 1;
    rc.bottom = localRect.bottom;
    OffsetRect(&rc, Format->x, Format->y);

    surfacePtr = &Format->surfaces[0];
    colorPtr = colors;
    count = 4;
    do
    {
        if (!strlen(fileName))
        {
            stateSurface = MapCreateSurface(&localRect);
            *surfacePtr = (dword)stateSurface;
            MapBlitRects(stateSurface, surface, &localRect, &rc, 0);
        }
        if (strlen(Format->head.button.caption))
        {
            MapDrawText(g_font, fontName, fontSize, (int)*surfacePtr,
                        (int)((localRect.right - localRect.left) / 2),
                        (int)((localRect.bottom - localRect.top) / 2 + 1),
                        5, 0, *colorPtr, Format->head.button.caption);
        }
        if (Format->type >= 0)
        {
            MapFillRect((int)*surfacePtr, Format->type, localRect.left,
                        localRect.top, localRect.right,
                        localRect.bottom, 0);
        }
        ++colorPtr;
        ++surfacePtr;
        --count;
    }
    while (count);

    widget = r2d->CreateButton(a4, &rc, styleFlags, a6, callback, owner);
    Format->widget = widget;
    buttonState = (UI_BUTTON_STATE *)widget;
    for (i = 0; i < 4; ++i)
    {
        buttonState->surfaces[i] = Format->surfaces[i];
        buttonState->colors[i] = (dword)colors[i];
    }

    g_font->m_hasAvg = 0;
    return 1;
}

CScrollBar * __fastcall MapCreateTextBox(const char * app, const char * key,
                                         int surface, MAP_2D * r2d, int a5,
                                         void * desc, MAP_NOTIFY callback,
                                         dword owner)
{
    int values[8];
    int xPos, yPos, xPos2, yPos2, left, top, right, bottom;
    RECT rectUp;
    RECT rectDown;
    RECT tmp1;
    RECT tmp2;
    RECT tmp3;
    char * text;
    CScrollBar * edit;

    for (int i = 0; i < 8; ++i)
        values[i] = -1;
    text = g_path->GetKey(app, key);
    sscanf(text, aDDDDDDDD, &values[0], &values[1], &values[2], &values[3],
           &values[4], &values[5], &values[6], &values[7]);

    xPos = (int)(values[1] * g_uiScaleX - 22.0f);
    yPos = (int)(values[2] * g_uiScaleY);
    xPos2 = (int)(values[3] * g_uiScaleX - 22.0f);
    yPos2 = (int)(values[4] * g_uiScaleY);
    left = (int)(values[5] * g_uiScaleX - 22.0f);
    top = (int)(values[6] * g_uiScaleY);
    bottom = (int)(values[6] * g_uiScaleY) + (int)(values[7] * g_uiScaleY);
    (void)xPos2;
    (void)yPos2;

    MAP_EDITBOX_LAYOUT * layout = (MAP_EDITBOX_LAYOUT *)desc;
    layout->x1 = xPos;
    layout->y1 = yPos;
    layout->x2 = xPos2;
    layout->y2 = yPos2;
    layout->x3 = left;
    layout->y3 = (int)(values[6] * g_uiScaleY);
    layout->height = (int)(values[7] * g_uiScaleY);

    RECT box;
    box.left = left;
    box.top = top;
    box.right = left + 22;
    box.bottom = bottom;
    edit = r2d->CreateEditBox(a5, &box, 10, callback, owner);

    g_api2d->v07(g_scrollUpTex[0], &rectUp);
    OffsetRect(&rectUp, layout->x1, layout->y1);
    g_api2d->v07(g_scrollDownTex[0], &rectDown);
    OffsetRect(&rectDown, layout->x2, layout->y2);
    r2d->AttachEditBoxButtons(edit, &rectUp, &rectDown, 0, 7);

    if (values[0] == -1)
    {
        g_api2d->v07(g_unk_100555A0, &tmp1);
        g_api2d->v07(g_unk_100555A4, &tmp2);
        g_api2d->v07(g_unk_100555A8, &tmp3);
    }
    if (values[0] >= 0)
    {
        MapFillRect(surface, 2, rectUp.left - 7, rectUp.top - 7,
                    rectDown.right + 7, rectDown.bottom + 7, 0);
    }
    return edit;
}
