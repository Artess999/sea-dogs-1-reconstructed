#include "MENU.h"
#include "MENU_menu.h"
#include "MENU_2d.h"
#include "MENU_font.h"
#include "MENU_path.h"
#include "MENU_helpers.h"

// 0x10005F00: parse "id,..." and query three icon surfaces.
int __fastcall sub_10005F00(const char * lpAppName, const char * lpKeyName,
                            int a3)
{
    int v5;
    int v8;
    int v7;
    int v6;
    RECT rectA;
    RECT rectB;
    RECT rectC;
    const char * value;

    value = lpFileName->GetKey(lpAppName, lpKeyName);
    sscanf(value, aDDDD_0, &v5, &v8, &v7, &v6);
    dword_1001F770->v07(dword_1001F324[v5].surfaceA, &rectA);
    dword_1001F770->v07(dword_1001F324[v5].surfaceC, &rectB);
    return (int)dword_1001F770->v07(dword_1001F324[v5].surfaceB, &rectC);
}

// 0x10006000: load a five-value layout record and fill the rectangle.
int __fastcall sub_10006000(const char * lpAppName, const char * lpKeyName,
                            int a3, int a4, int a5, int surface, RECT * out)
{
    int type;
    int x1;
    int y1;
    int x2;
    int y2;
    const char * value;

    value = lpFileName->GetKey(lpAppName, lpKeyName);
    if (!strlen(value))
        return 0;
    sscanf(value, aDDDDD_0, &type, &x1, &y1, &x2, &y2);
    x1 += a4;
    y1 += a5;
    x2 += a4;
    y2 += a5;
    if (a3 != -1)
        type = a3;
    return sub_10005FA0(surface, type,
                        (int)((double)x1 * flt_1001F2DC),
                        (int)((double)y1 * flt_1001F320),
                        (int)((double)x2 * flt_1001F2DC),
                        (int)((double)y2 * flt_1001F320),
                        out);
}

// 0x100060F0: request a screen switch.
int __fastcall sub_100060F0(int a1)
{
    int result;

    if (a1 >= 0)
    {
        result = (int)dword_1001EDF4;
        dword_1001F77C = 1;
        dword_1001B7B0 = a1;
        if ((int)dword_1001EDF4 >= 0)
            return dword_1001F4BC[dword_1001EDF4]->Activate();
    }
    return result;
}

// 0x10006400: parse xo/yo/xl/yl/xr/yr layout offsets.
int __fastcall sub_10006400(const char * layout, RECT * rect,
                            int * xOut, int * yOut)
{
    const char * found;
    int center;
    int x;
    int y;
    int valueX;
    int valueY;
    char Buffer[256];

    found = sub_1000EE30(layout, aXo_1);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BA50);
        sscanf(Buffer, aD, &valueX);
        center = rect->right / 2;
        x = (int)((double)valueX * flt_1001F2DC - (double)center);
    }
    else
    {
        x = center;
    }

    found = sub_1000EE30(layout, aYo_1);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BA5C);
        sscanf(Buffer, aD_17, &valueY);
        center = rect->bottom / 2;
        y = (int)((double)valueY * flt_1001F320 - (double)center);
    }
    else
    {
        y = center;
    }

    found = sub_1000EE30(layout, aXl_1);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BA68);
        sscanf(Buffer, aD_18, &valueX);
        x = (int)((double)valueX * flt_1001F2DC);
    }

    found = sub_1000EE30(layout, aYl_1);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BA74);
        sscanf(Buffer, aD_19, &valueY);
        y = (int)((double)valueY * flt_1001F320);
    }

    found = sub_1000EE30(layout, aXr_1);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BA80);
        sscanf(Buffer, aD_20, &valueX);
        x = (int)((double)valueX * flt_1001F2DC - (double)rect->right);
    }

    found = sub_1000EE30(layout, aYr_1);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BA8C);
        sscanf(Buffer, aD_21, &valueY);
        y = (int)((double)valueY * flt_1001F320 - (double)rect->bottom);
        *xOut = x;
        *yOut = y;
        return y;
    }
    *yOut = y;
    *xOut = x;
    return (int)xOut;
}

// 0x10006630: parse a text/image format descriptor.
int __fastcall sub_10006630(const char * app, const char * key, int surface,
                            MENU_UI_SLOT * slot)
{
    MENU_UI_FORMAT_BLOCK * Format = (MENU_UI_FORMAT_BLOCK *)slot;
    int scaleFlag = 1;
    int hasImage = 0;
    int fontSize;
    int red;
    int green;
    int blue;
    int textWidth;
    int textHeight;
    int newSurface;
    dword oldSurface;
    RECT rc;
    RECT textRect;
    RECT imageRect;
    COLORREF color = 40191;
    char fontName[256];
    char fileName[256];
    const char * layout;
    const char * found;
    const char * rest;

    if (!Format)
        return 0;
    memset(Format, 0, 0x1D0);
    Format->surfaces[0] = (dword)-1234;
    layout = lpFileName->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = sub_1000EE30(layout, aFont);
    if (found)
    {
        rest = sub_10011CA0(found, fontName, asc_1001BA9C);
        sscanf(rest, aDD, &fontSize, &scaleFlag);
        if (!scaleFlag && flt_1001F2DC != flt_1001A148)
            fontSize = (int)((double)fontSize /
                             (flt_1001F2DC + flt_1001A244));
    }

    found = sub_1000EE30(layout, aFile);
    if (found)
    {
        sub_10011CA0(found, fileName, asc_1001BAB0);
        newSurface = sub_10011B50(fileName, ReturnedString);
        Format->surfaces[0] = (dword)newSurface;
        dword_1001F770->v07((dword)newSurface, &imageRect);
        hasImage = 1;
    }

    found = sub_1000EE30(layout, aRgb);
    if (found)
    {
        sscanf(found, aDDD, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) |
                ((blue & 0xFF) << 16);
    }

    found = sub_1000EE30(layout, aTxt);
    if (found)
    {
        sub_10011CA0(found, Format->head.text, asc_1001BAD0);
        ArgList->MeasureText(fontName, fontSize, 0, Format->head.text,
                             &textWidth, &textHeight);
        textRect.top = 0;
        textRect.left = 0;
        textRect.right = textWidth;
        textRect.bottom = textHeight;
    }

    found = sub_1000EE30(layout, aRun);
    if (found)
    {
        sub_10011CA0(found, Format->run, asc_1001BADC);
        _strlwr(Format->run);
    }

    found = sub_1000EE30(layout, aRgbfont);
    if (found)
    {
        sscanf(found, aDDD_0, &red, &green, &blue);
        ArgList->m_hasAvg = 1;
        ArgList->m_avgR = red;
        ArgList->m_avgG = green;
        ArgList->m_avgB = blue;
    }

    if (hasImage)
    {
        if (surface >= 0)
        {
            rc = imageRect;
            sub_10006400(layout, &rc, &Format->x, &Format->y);
            OffsetRect(&rc, Format->x, Format->y);
            sub_10012180(surface, (int)Format->surfaces[0], &rc, 1);
        }
    }
    else if (!strlen(Format->head.text))
    {
        return 1;
    }

    rc = textRect;
    sub_10006400(layout, &rc, &Format->x, &Format->y);
    oldSurface = Format->surfaces[0];
    if (strlen(Format->head.text))
    {
        newSurface = sub_10011A70(&rc);
        Format->surfaces[0] = (dword)newSurface;
        if (hasImage)
            sub_10012060(newSurface, (int)oldSurface, 0, 0, 0);
    }
    OffsetRect(&rc, Format->x, Format->y);

    MenuDrawText(ArgList, fontName, fontSize, (int)Format->surfaces[0],
                 0, 0, 0, 0, color, Format->head.text);
    if (surface >= 0)
    {
        MenuDrawText(ArgList, fontName, fontSize, surface,
                     Format->x, Format->y, 0, 0, color,
                     Format->head.text);
    }
    ArgList->m_hasAvg = 0;
    return 1;
}

// 0x10006A40: create a text panel from layout text.
int __fastcall sub_10006A40(const char * app, const char * key, int surface,
                            int a4, int a5, int owner, Menu2D * menu2d)
{
    int scaleFlag = 1;
    int type = -1;
    int shadow = 1;
    int fontSize;
    int red;
    int green;
    int blue;
    int red2;
    int green2;
    int blue2;
    int dxValue;
    int dyValue;
    int xOffset;
    int yOffset;
    RECT rc;
    RECT iconRect;
    char Buffer[256];
    char fontName[256];
    COLORREF color = 13565951;
    COLORREF color2 = 13565951;
    const char * layout;
    const char * found;
    const char * rest;
    MenuTextPanel * panel;
    MENU_TEXT_PANEL_STATE * state;

    layout = lpFileName->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = sub_1000EE30(layout, aFont_2);
    if (found)
    {
        rest = sub_10011CA0(found, fontName, asc_1001BB00);
        sscanf(rest, aDD_2, &fontSize, &scaleFlag);
        if (!scaleFlag && flt_1001F2DC != flt_1001A148)
            fontSize = (int)((double)fontSize /
                             (flt_1001F2DC + flt_1001A244));
    }

    found = sub_1000EE30(layout, aType_0);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BB14);
        sscanf(Buffer, aD_7, &type);
    }

    found = sub_1000EE30(layout, aShadow);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BB24);
        sscanf(Buffer, aD_8, &shadow);
    }

    found = sub_1000EE30(layout, aDx_1);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BB30);
        sscanf(Buffer, aD_9, &dxValue);
        rc.right = (LONG)((double)dxValue *
                          (scaleFlag ? flt_1001F2DC : flt_1001A18C));
    }

    found = sub_1000EE30(layout, aDy_1);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BB3C);
        sscanf(Buffer, aD_10, &dyValue);
        rc.bottom = (LONG)((double)dyValue *
                           (scaleFlag ? flt_1001F320 : flt_1001A18C));
    }

    found = sub_1000EE30(layout, aRgb_1);
    if (found)
    {
        sscanf(found, aDDD_8, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) |
                ((blue & 0xFF) << 16);
    }

    found = sub_1000EE30(layout, aRgb1);
    if (found)
    {
        sscanf(found, aDDD_9, &red2, &green2, &blue2);
        color2 = (red2 & 0xFF) | ((green2 & 0xFF) << 8) |
                 ((blue2 & 0xFF) << 16);
    }

    rc.left = 0;
    rc.top = 0;
    sub_10006400(layout, &rc, &xOffset, &yOffset);
    OffsetRect(&rc, xOffset, yOffset);

    if (type >= 0)
    {
        dword_1001F770->v07(dword_1001EEEC[8 * type], &iconRect);
        sub_10005FA0(surface, type,
                     rc.left - iconRect.right,
                     rc.top - iconRect.bottom,
                     rc.right + iconRect.right,
                     rc.bottom + iconRect.bottom, 0);
    }

    if (shadow)
        sub_10012180(surface, (int)dword_1001DBA0, &rc, 1);

    panel = menu2d->CreateTextPanel(a4, &rc, ArgList, fontName, fontSize,
                                    surface, a5, owner);
    state = (MENU_TEXT_PANEL_STATE *)panel;
    state->shadowColor = (dword)color2;
    state->color = (dword)color;
    return (int)panel;
}

// 0x10006DC0: run 0x10006E10 with a temporary replacement for lpFileName.
int __fastcall sub_10006DC0(MenuPath * path, const char * app,
                            const char * key, int surface,
                            MENU_UI_FORMAT * format, int x, int y,
                            int flags, int draw)
{
    MenuPath * oldPath;
    int result;

    oldPath = lpFileName;
    lpFileName = path;
    result = sub_10006E10(app, key, surface, format, x, y, flags, draw);
    lpFileName = oldPath;
    return result;
}

// 0x10006E10: parse an extended text format descriptor.
int __fastcall sub_10006E10(const char * lpAppName, const char * lpKeyName,
                            int surface, MENU_UI_FORMAT * Format,
                            int a5, int a6, int a7, int a8)
{
    int scaleFlag = 1;
    int red;
    int green;
    int blue;
    int dxValue;
    int dyValue;
    int rawX;
    int rawY;
    int width;
    int height;
    int scaledX;
    int scaledY;
    int finalX;
    int finalY;
    int flags;
    const char * xToken = 0;
    const char * yToken = 0;
    const char * layout;
    const char * found;
    const char * rest;
    char Buffer[256];

    if (!Format)
        return 0;
    memset(Format, 0, 0x174);
    Format->color = 6541055;
    layout = lpFileName->GetKey(lpAppName, lpKeyName);
    if (!strlen(layout))
        return 0;

    found = sub_1000EE30(layout, aFont_0);
    if (found)
    {
        rest = sub_10011CA0(found, Format->fontName, asc_1001BB74);
        sscanf(rest, aDD_0, &Format->fontSize, &scaleFlag);
        if (!scaleFlag && flt_1001F2DC != flt_1001A148)
            Format->fontSize = (int)((double)Format->fontSize /
                                     (flt_1001F2DC + flt_1001A244));
    }

    found = sub_1000EE30(layout, aTxt_0);
    if (found)
    {
        sub_10011CA0(found, Format->text, asc_1001BB88);
        ArgList->MeasureText(Format->fontName, Format->fontSize, a7,
                             Format->text, &width, &height);
        Format->rect.top = 0;
        Format->rect.left = 0;
        Format->rect.right = width;
        Format->rect.bottom = height;
    }

    found = sub_1000EE30(layout, aDx);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BB90);
        sscanf(Buffer, aD_0, &dxValue);
        Format->rect.right = (LONG)((double)dxValue *
                                    (scaleFlag ? flt_1001F2DC : flt_1001A18C));
    }

    found = sub_1000EE30(layout, aDy);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BB9C);
        sscanf(Buffer, aD_1, &dyValue);
        Format->rect.bottom = (LONG)((double)dyValue *
                                     (scaleFlag ? flt_1001F320 : flt_1001A18C));
    }

    found = sub_1000EE30(layout, aXo);
    if (found)
    {
        xToken = found;
        Format->flags |= 1;
    }

    found = sub_1000EE30(layout, aYo);
    if (found)
    {
        yToken = found;
        Format->flags |= 4;
    }

    found = sub_1000EE30(layout, aXl);
    if (found)
        xToken = found;

    found = sub_1000EE30(layout, aYl);
    if (found)
        yToken = found;

    found = sub_1000EE30(layout, aXr);
    if (found)
    {
        xToken = found;
        Format->flags |= 2;
    }

    found = sub_1000EE30(layout, aYr);
    if (found)
    {
        yToken = found;
        Format->flags |= 8;
    }

    found = sub_1000EE30(layout, aRgb_0);
    if (found)
    {
        sscanf(found, aDDD_1, &red, &green, &blue);
        Format->color = (red & 0xFF) | ((green & 0xFF) << 8) |
                        ((blue & 0xFF) << 16);
    }

    found = sub_1000EE30(layout, aRgbfont_0);
    if (found)
    {
        sscanf(found, aDDD_2, &ArgList->m_avgR, &ArgList->m_avgG,
               &ArgList->m_avgB);
        ArgList->m_hasAvg = 1;
    }

    sscanf(xToken, aD_2, &rawX);
    sscanf(yToken, aD_3, &rawY);

    scaledX = (int)((double)(a5 + rawX) *
                    (scaleFlag ? flt_1001F2DC : flt_1001A18C));
    Format->x = scaledX;
    scaledY = (int)((double)(a6 + rawY) *
                    (scaleFlag ? flt_1001F320 : flt_1001A18C));
    Format->y = scaledY;

    finalX = scaledX;
    finalY = scaledY;
    flags = Format->flags;
    if (flags & 1)
        finalX = (int)((double)finalX -
                       (double)Format->rect.right * flt_1001A19C);
    if (flags & 4)
        finalY = (int)((double)finalY -
                       (double)Format->rect.bottom * flt_1001A19C);
    if (flags & 2)
        finalX -= Format->rect.right;
    if (flags & 8)
        finalY -= Format->rect.bottom;
    OffsetRect(&Format->rect, finalX, finalY);

    if (a8)
    {
        MenuDrawText(ArgList, Format->fontName, Format->fontSize, surface,
                     Format->x, Format->y, Format->flags, a7,
                     Format->color, Format->text);
    }
    ArgList->m_hasAvg = 0;
    return 1;
}

// 0x100072E0: create a button from a layout descriptor.
int __fastcall sub_100072E0(const char * app, const char * key, int surface,
                            int a4, int a5, int a6, int callback, int owner,
                            MENU_UI_SLOT * slot, Menu2D * menu2d)
{
    MENU_UI_FORMAT_BLOCK * Format = (MENU_UI_FORMAT_BLOCK *)slot;
    int scaleFlag = 1;
    int fontSize;
    int copyCaption2;
    int styleFlags;
    int dxValue;
    int dyValue;
    int width;
    int height;
    int red;
    int green;
    int blue;
    int image;
    int newSurface;
    int count;
    RECT rc;
    RECT imageRect;
    RECT iconRect;
    RECT localRect;
    COLORREF colors[4];
    char Buffer[256];
    char fileName[256];
    char fontName[256];
    char savedCaption[256];
    const char * layout;
    const char * found;
    const char * rest;
    const char * suffix;
    dword * surfaceSlot;
    COLORREF * colorPtr;
    dword * surfacePtr;
    MenuButton * widget;
    MENU_BUTTON_STATE * state;

    if (!Format)
        return 0;
    copyCaption2 = a5 & 0x80000;
    if (copyCaption2)
        strcpy(savedCaption, Format->head.button.caption2);
    memset(Format, 0, 0x1D0);
    fileName[0] = 0;
    colors[0] = 48639;
    colors[1] = 0xFFFFFF;
    colors[2] = 33510;
    colors[3] = 25780;

    layout = lpFileName->GetKey(app, key);
    if (!strlen(layout))
        return 0;
    Format->type = -1;

    found = sub_1000EE30(layout, aFont_1);
    if (found)
    {
        rest = sub_10011CA0(found, fontName, asc_1001BBF8);
        sscanf(rest, aDD_1, &fontSize, &scaleFlag);
        if (!scaleFlag && flt_1001F2DC != flt_1001A148)
            fontSize = (int)((double)fontSize /
                             (flt_1001F2DC + flt_1001A244));
    }

    found = sub_1000EE30(layout, aFile_0);
    if (found)
    {
        sub_10011CA0(found, fileName, asc_1001BC0C);
        if (strlen(fileName))
        {
            suffix = MenuButtonSuffixes[0];
            surfaceSlot = &Format->surfaces[0];
            do
            {
                sprintf(Buffer, aSSTga, fileName, suffix);
                image = sub_10011B50(Buffer, ReturnedString);
                if (image >= 0)
                {
                    dword_1001F770->v07((dword)image, &imageRect);
                    newSurface = sub_10011A70(&imageRect);
                    *surfaceSlot = (dword)newSurface;
                    sub_10012060(newSurface, image, 0, 0, 0);
                }
                suffix += 20;
                ++surfaceSlot;
            }
            while (suffix < MenuButtonSuffixes[0] + sizeof(MenuButtonSuffixes));
            dword_1001F770->v07(Format->surfaces[0], &imageRect);
        }
    }

    found = sub_1000EE30(layout, aType);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BC24);
        sscanf(Buffer, aD_4, &Format->type);
    }

    found = sub_1000EE30(layout, aTxt1);
    if (found)
        sub_10011CA0(found, Format->head.button.caption2, asc_1001BC34);

    found = sub_1000EE30(layout, aTxt_1);
    if (found)
    {
        sub_10011CA0(found, Format->head.button.caption, asc_1001BC40);
        if (copyCaption2)
            strcpy(Format->head.button.caption, savedCaption);
        if (strlen(Format->head.button.caption) <= 1)
            sprintf(Buffer, aS, Format->head.button.caption);
        else
            sprintf(Buffer, aASa, Format->head.button.caption);
        ArgList->MeasureText(fontName, fontSize, 0, Buffer, &width, &height);
        rc.top = 0;
        rc.left = 0;
        rc.right = width;
        rc.bottom = height;
        if (Format->type >= 0)
        {
            dword_1001F770->v07(dword_1001EEEC[8 * Format->type], &iconRect);
            rc.right += (int)((double)iconRect.right * dbl_1001A248);
            rc.bottom += (int)((double)iconRect.bottom * dbl_1001A248);
        }
    }

    styleFlags = a5 & 0xFFF7FFFF;

    found = sub_1000EE30(layout, aDx_0);
    if (found)
    {
        sscanf(found, aD_5, &dxValue);
        rc.right = (LONG)((double)dxValue *
                          (scaleFlag ? flt_1001F2DC : flt_1001A18C));
    }

    found = sub_1000EE30(layout, aDy_0);
    if (found)
    {
        sscanf(found, aD_6, &dyValue);
        rc.bottom = (LONG)((double)dyValue *
                           (scaleFlag ? flt_1001F320 : flt_1001A18C));
    }

    found = sub_1000EE30(layout, aRun_0);
    if (found)
        sub_10011CA0(found, Format->run, asc_1001BC68);

    found = sub_1000EE30(layout, aRgbn);
    if (found)
    {
        sscanf(found, aDDD_3, &red, &green, &blue);
        colors[0] = (red & 0xFF) | ((green & 0xFF) << 8) |
                    ((blue & 0xFF) << 16);
    }

    found = sub_1000EE30(layout, aRgba);
    if (found)
    {
        sscanf(found, aDDD_4, &red, &green, &blue);
        colors[1] = (red & 0xFF) | ((green & 0xFF) << 8) |
                    ((blue & 0xFF) << 16);
    }

    found = sub_1000EE30(layout, aRgbd);
    if (found)
    {
        sscanf(found, aDDD_5, &red, &green, &blue);
        colors[2] = (red & 0xFF) | ((green & 0xFF) << 8) |
                    ((blue & 0xFF) << 16);
    }

    found = sub_1000EE30(layout, aRgbi);
    if (found)
    {
        sscanf(found, aDDD_6, &red, &green, &blue);
        colors[3] = (red & 0xFF) | ((green & 0xFF) << 8) |
                    ((blue & 0xFF) << 16);
    }

    found = sub_1000EE30(layout, aRgbfont_1);
    if (found)
    {
        sscanf(found, aDDD_7, &red, &green, &blue);
        ArgList->m_hasAvg = 1;
        ArgList->m_avgR = red;
        ArgList->m_avgG = green;
        ArgList->m_avgB = blue;
    }

    if (strlen(fileName))
        rc = imageRect;
    sub_10006400(layout, &rc, &Format->x, &Format->y);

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
            newSurface = sub_10011A70(&localRect);
            *surfacePtr = (dword)newSurface;
            sub_100122E0(newSurface, surface, &localRect, &rc, 0);
        }
        if (strlen(Format->head.text))
        {
            MenuDrawText(ArgList, fontName, fontSize, (int)*surfacePtr,
                         (localRect.right - localRect.left) / 2,
                         (localRect.bottom - localRect.top) / 2 + 1,
                         5, 0, *colorPtr, Format->head.text);
        }
        if (Format->type >= 0)
        {
            sub_10005FA0((int)*surfacePtr, Format->type,
                         localRect.left, localRect.top,
                         localRect.right, localRect.bottom, 0);
        }
        ++colorPtr;
        ++surfacePtr;
        --count;
    }
    while (count);

    widget = menu2d->CreateButton(a4, &rc, styleFlags, a6, callback, owner);
    Format->widget = widget;
    state = (MENU_BUTTON_STATE *)widget;
    for (int i = 0; i < 4; ++i)
    {
        state->surfaces[i] = Format->surfaces[i];
        state->colors[i] = (dword)colors[i];
    }
    ArgList->m_hasAvg = 0;
    return 1;
}

// 0x10007AB0: parse a 0x16C-byte key-control entry.
int __fastcall sub_10007AB0(const char * app, const char * key, void * out)
{
    MENU_CONTROL_FORMAT * Format = (MENU_CONTROL_FORMAT *)out;
    int scaleFlag = 1;
    int valueX;
    int valueY;
    int dxValue;
    int dyValue;
    int rawX;
    int rawY;
    int width;
    int height;
    int red;
    int green;
    int blue;
    int scaledX;
    int scaledY;
    int finalX;
    int finalY;
    int flags;
    const char * xToken = 0;
    const char * yToken = 0;
    const char * layout;
    const char * found;
    const char * rest;
    char Buffer[256];

    memset(Format, 0, 0x16C);
    Format->color = 6541055;
    layout = lpFileName->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = sub_1000EE30(layout, aFont_3);
    if (found)
    {
        rest = sub_10011CA0(found, Format->fontName, asc_1001BCE4);
        sscanf(rest, aDD_3, &Format->fontSize, &scaleFlag);
        if (!scaleFlag && flt_1001F2DC != flt_1001A148)
            Format->fontSize = (int)((double)Format->fontSize /
                                     (flt_1001F2DC + flt_1001A244));
    }

    found = sub_1000EE30(layout, aTxt_2);
    if (found)
    {
        sub_10011CA0(found, Format->text, asc_1001BCF8);
        ArgList->MeasureText(Format->fontName, Format->fontSize, 0,
                             Format->text, &width, &height);
        Format->rect.top = 0;
        Format->rect.left = 0;
        Format->rect.right = width;
        Format->rect.bottom = height;
    }

    found = sub_1000EE30(layout, aDx_2);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BD00);
        sscanf(Buffer, aD_11, &dxValue);
        Format->rect.right = (LONG)((double)dxValue *
                                    (scaleFlag ? flt_1001F2DC : flt_1001A18C));
    }

    found = sub_1000EE30(layout, aDy_2);
    if (found)
    {
        sub_10011CA0(found, Buffer, asc_1001BD0C);
        sscanf(Buffer, aD_12, &dyValue);
        Format->rect.bottom = (LONG)((double)dyValue *
                                     (scaleFlag ? flt_1001F320 : flt_1001A18C));
    }

    found = sub_1000EE30(layout, aXo_0);
    if (found)
    {
        xToken = found;
        Format->flags |= 1;
    }

    found = sub_1000EE30(layout, aYo_0);
    if (found)
    {
        yToken = found;
        Format->flags |= 4;
    }

    found = sub_1000EE30(layout, aXl_0);
    if (found)
        xToken = found;

    found = sub_1000EE30(layout, aYl_0);
    if (found)
        yToken = found;

    found = sub_1000EE30(layout, aXr_0);
    if (found)
    {
        xToken = found;
        Format->flags |= 2;
    }

    found = sub_1000EE30(layout, aYr_0);
    if (found)
    {
        yToken = found;
        Format->flags |= 8;
    }

    found = sub_1000EE30(layout, aRgb_2);
    if (found)
    {
        sscanf(found, aDDD_10, &red, &green, &blue);
        Format->color = (red & 0xFF) | ((green & 0xFF) << 8) |
                        ((blue & 0xFF) << 16);
    }

    found = sub_1000EE30(layout, aCode);
    if (found)
        sscanf(found, aD_13, &Format->code);

    found = sub_1000EE30(layout, aKey);
    if (found)
        sscanf(found, aD_14, &Format->key);

    sscanf(xToken, aD_15, &rawX);
    sscanf(yToken, aD_16, &rawY);

    scaledX = (int)((double)rawX *
                    (scaleFlag ? flt_1001F2DC : flt_1001A18C));
    Format->x = scaledX;
    scaledY = (int)((double)rawY *
                    (scaleFlag ? flt_1001F320 : flt_1001A18C));
    Format->y = scaledY;

    finalX = scaledX;
    finalY = scaledY;
    flags = Format->flags;
    if (flags & 1)
        finalX = (int)((double)finalX -
                       (double)Format->rect.right * flt_1001A19C);
    if (flags & 4)
        finalY = (int)((double)finalY -
                       (double)Format->rect.bottom * flt_1001A19C);
    if (flags & 2)
        finalX -= Format->rect.right;
    if (flags & 8)
        finalY -= Format->rect.bottom;
    OffsetRect(&Format->rect, finalX, finalY);
    return 1;
}

// 0x10007EF0: create an edit box with attached scroll buttons.
int __fastcall sub_10007EF0(const char * app, const char * key, int surface,
                            Menu2D * menu2d, int a5, void * desc,
                            int callback, int owner)
{
    MENU_EDITBOX_LAYOUT * layout = (MENU_EDITBOX_LAYOUT *)desc;
    int selector = -1;
    int v30;
    int v32;
    int v31;
    double offset;
    int xPos;
    int yPos;
    int bottom;
    int top;
    RECT rectA;
    RECT rectB;
    RECT rc;
    RECT rc2;
    RECT box;
    RECT r36;
    RECT r37;
    RECT r38;
    const char * text;
    MenuEditBox * edit;

    text = lpFileName->GetKey(app, key);
    sscanf(text, aDDDDDDDD, &selector, &v30, &v32, &v31);
    dword_1001F770->v07(dword_1001F47C, &rectA);
    dword_1001F770->v07(dword_1001F490, &rectB);

    if (selector == -2)
        offset = (double)flt_1001A254;
    else
        offset = (double)rectA.right + (double)flt_1001A250;

    xPos = (int)((double)v30 * flt_1001F2DC - offset);
    yPos = (int)((double)v32 * flt_1001F320);
    bottom = (int)((double)v31 * flt_1001F320 - (double)flt_1001A250 -
                   (double)rectB.bottom);

    layout->xPos = xPos;
    layout->xPos2 = xPos;
    layout->yPos = yPos;
    layout->bottom = bottom;
    layout->xPos3 = xPos;
    top = yPos + rectA.bottom + 1;
    layout->top = top;
    layout->height = bottom - top;

    box.left = xPos;
    box.top = top;
    box.right = xPos + rectA.right;
    box.bottom = bottom;

    edit = menu2d->CreateEditBox(a5, &box, 10, callback, owner);

    rc = rectA;
    OffsetRect(&rc, layout->xPos, layout->yPos);
    rc2 = rectB;
    OffsetRect(&rc2, layout->xPos2, layout->bottom);
    menu2d->AttachEditBoxButtons(edit, &rc, &rc2, 0, 7);

    if (selector == -1)
    {
        dword_1001F770->v07(dword_1001F354[0].surface0, &r36);
        dword_1001F770->v07(dword_1001F354[0].surface1, &r37);
        dword_1001F770->v07(dword_1001F354[0].surface2, &r38);
    }
    if (selector == -2)
    {
        dword_1001F770->v07(dword_1001F354[1].surface0, &r38);
        dword_1001F770->v07(dword_1001F354[1].surface1, &r37);
        dword_1001F770->v07(dword_1001F354[1].surface2, &r36);
    }
    if (selector >= 0)
    {
        sub_10005FA0(surface, 2, rc.left - 7, rc.top - 7,
                     rc2.right + 7, rc2.bottom + 7, 0);
    }
    return (int)edit;
}
