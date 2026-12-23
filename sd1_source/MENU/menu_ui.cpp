#include "MENU.h"
#include "ui_types.h"
#include "MENU_menu.h"
#include "MENU_2d.h"
#include "MENU_font.h"
#include "MENU_path.h"
#include "MENU_helpers.h"

// 0x10005F00: parse "id,..." and query three icon surfaces.
int __fastcall QueryIconSurfaceRects(const char *lpAppName, const char *lpKeyName, int)
{
    int iconSetIndex;
    int field2;
    int field3;
    int field4;
    RECT rectA;
    RECT rectB;
    RECT rectC;
    const char *value;

    value = g_menuPath->GetKey(lpAppName, lpKeyName);
    sscanf(value, g_strFormatInt4, &iconSetIndex, &field2, &field3, &field4);
    g_api2d->GetSpriteRect(g_iconSets[iconSetIndex].surfaceA, &rectA);
    g_api2d->GetSpriteRect(g_iconSets[iconSetIndex].surfaceC, &rectB);
    return (int)g_api2d->GetSpriteRect(g_iconSets[iconSetIndex].surfaceB, &rectC);
}

// 0x10006000: load a five-value layout record and fill the rectangle.
int __fastcall LoadLayoutRect(const char *lpAppName, const char *lpKeyName, int forcedType, int offsetX, int offsetY,
                              int surface, RECT *out)
{
    int type;
    int x1;
    int y1;
    int x2;
    int y2;
    const char *value;

    value = g_menuPath->GetKey(lpAppName, lpKeyName);
    if (!strlen(value))
        return 0;
    sscanf(value, g_strFormatInt5_3, &type, &x1, &y1, &x2, &y2);
    x1 += offsetX;
    y1 += offsetY;
    x2 += offsetX;
    y2 += offsetY;
    if (forcedType != -1)
        type = forcedType;
    return FillScaledRect(surface, type, (int)((double)x1 * g_uiScaleX), (int)((double)y1 * g_uiScaleY),
                          (int)((double)x2 * g_uiScaleX), (int)((double)y2 * g_uiScaleY), out);
}

// 0x100060F0: request a screen switch.
int __fastcall RequestScreenSwitch(int screenIndex)
{
    int result;

    if (screenIndex >= 0)
    {
        result = (int)g_currentScreen;
        g_screenSwitchPending = 1;
        g_pendingScreen = screenIndex;
        if ((int)g_currentScreen >= 0)
            return g_screenWindows[g_currentScreen]->Activate();
    }
    return result;
}

// 0x10006400: parse xo/yo/xl/yl/xr/yr layout offsets.
int __fastcall ParseLayoutPosition(const char *layout, RECT *rect, int *xOut, int *yOut)
{
    const char *found;
    int center;
    int x;
    int y;
    int valueX;
    int valueY;
    char Buffer[256];

    found = FindLayoutToken(layout, g_strXo);
    if (found)
    {
        CopyToken(found, Buffer, g_strComma);
        sscanf(Buffer, g_strFormatInt, &valueX);
        center = rect->right / 2;
        x = (int)((double)valueX * g_uiScaleX - (double)center);
    }
    else
    {
        x = center;
    }

    found = FindLayoutToken(layout, g_strYo);
    if (found)
    {
        CopyToken(found, Buffer, g_strComma_2);
        sscanf(Buffer, g_strFormatInt_2, &valueY);
        center = rect->bottom / 2;
        y = (int)((double)valueY * g_uiScaleY - (double)center);
    }
    else
    {
        y = center;
    }

    found = FindLayoutToken(layout, g_strXl);
    if (found)
    {
        CopyToken(found, Buffer, g_strComma_3);
        sscanf(Buffer, g_strFormatInt_3, &valueX);
        x = (int)((double)valueX * g_uiScaleX);
    }

    found = FindLayoutToken(layout, g_strYl);
    if (found)
    {
        CopyToken(found, Buffer, g_strComma_4);
        sscanf(Buffer, g_strFormatInt_4, &valueY);
        y = (int)((double)valueY * g_uiScaleY);
    }

    found = FindLayoutToken(layout, g_strXr);
    if (found)
    {
        CopyToken(found, Buffer, g_strComma_5);
        sscanf(Buffer, g_strFormatInt_5, &valueX);
        x = (int)((double)valueX * g_uiScaleX - (double)rect->right);
    }

    found = FindLayoutToken(layout, g_strYr);
    if (found)
    {
        CopyToken(found, Buffer, g_strComma_6);
        sscanf(Buffer, g_strFormatInt_6, &valueY);
        y = (int)((double)valueY * g_uiScaleY - (double)rect->bottom);
        *xOut = x;
        *yOut = y;
        return y;
    }
    *yOut = y;
    *xOut = x;
    return (int)xOut;
}

// 0x10006630: parse a text/image format descriptor.
int __fastcall ParseTextFormatSlot(const char *app, const char *key, int surface, MENU_UI_SLOT *slot)
{
    UI_FORMAT_BLOCK *formatBlock = (UI_FORMAT_BLOCK *)slot;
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
    const char *layout;
    const char *found;
    const char *rest;

    if (!formatBlock)
        return 0;
    memset(formatBlock, 0, 0x1D0);
    formatBlock->surfaces[0] = (dword)-1234;
    layout = g_menuPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = FindLayoutToken(layout, g_strFont);
    if (found)
    {
        rest = CopyToken(found, fontName, g_strComma_7);
        sscanf(rest, g_strFormatInt2, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
            fontSize = (int)((double)fontSize / (g_uiScaleX + g_fontSizeAdjust));
    }

    found = FindLayoutToken(layout, g_strFile);
    if (found)
    {
        CopyToken(found, fileName, g_strQuote);
        newSurface = LoadImageCached(fileName, g_pathPrefix);
        formatBlock->surfaces[0] = (dword)newSurface;
        g_api2d->GetSpriteRect((dword)newSurface, &imageRect);
        hasImage = 1;
    }

    found = FindLayoutToken(layout, g_strRgb);
    if (found)
    {
        sscanf(found, g_strFormatInt3, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, g_strTxt);
    if (found)
    {
        CopyToken(found, formatBlock->head.text, g_strQuote_2);
        g_menuFont->MeasureText(fontName, fontSize, 0, formatBlock->head.text, &textWidth, &textHeight);
        textRect.top = 0;
        textRect.left = 0;
        textRect.right = textWidth;
        textRect.bottom = textHeight;
    }

    found = FindLayoutToken(layout, g_strRun);
    if (found)
    {
        CopyToken(found, formatBlock->run, g_strQuote_3);
        _strlwr(formatBlock->run);
    }

    found = FindLayoutToken(layout, g_strRgbfont);
    if (found)
    {
        sscanf(found, g_strFormatInt3_2, &red, &green, &blue);
        g_menuFont->m_hasAvg = 1;
        g_menuFont->m_avgR = red;
        g_menuFont->m_avgG = green;
        g_menuFont->m_avgB = blue;
    }

    if (hasImage)
    {
        if (surface >= 0)
        {
            rc = imageRect;
            ParseLayoutPosition(layout, &rc, &formatBlock->x, &formatBlock->y);
            OffsetRect(&rc, formatBlock->x, formatBlock->y);
            DrawImageRect(surface, (int)formatBlock->surfaces[0], &rc, 1);
        }
    }
    else if (!strlen(formatBlock->head.text))
    {
        return 1;
    }

    rc = textRect;
    ParseLayoutPosition(layout, &rc, &formatBlock->x, &formatBlock->y);
    oldSurface = formatBlock->surfaces[0];
    if (strlen(formatBlock->head.text))
    {
        newSurface = CreateTrackedSurface(&rc);
        formatBlock->surfaces[0] = (dword)newSurface;
        if (hasImage)
            DrawImageAt(newSurface, (int)oldSurface, 0, 0, 0);
    }
    OffsetRect(&rc, formatBlock->x, formatBlock->y);

    MenuDrawText(g_menuFont, fontName, fontSize, (int)formatBlock->surfaces[0], 0, 0, 0, 0, color,
                 formatBlock->head.text);
    if (surface >= 0)
    {
        MenuDrawText(g_menuFont, fontName, fontSize, surface, formatBlock->x, formatBlock->y, 0, 0, color,
                     formatBlock->head.text);
    }
    g_menuFont->m_hasAvg = 0;
    return 1;
}

// 0x10006A40: create a text panel from layout text.
int __fastcall CreateLayoutTextPanel(const char *app, const char *key, int surface, int id, int callback, int owner,
                                     Menu2D *menu2d)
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
    const char *layout;
    const char *found;
    const char *rest;
    MenuTextPanel *panel;
    UI_TEXT_PANEL_STATE *state;

    layout = g_menuPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = FindLayoutToken(layout, g_strFont_2);
    if (found)
    {
        rest = CopyToken(found, fontName, g_strComma_8);
        sscanf(rest, g_strFormatInt2_2, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
            fontSize = (int)((double)fontSize / (g_uiScaleX + g_fontSizeAdjust));
    }

    found = FindLayoutToken(layout, g_strType);
    if (found)
    {
        CopyToken(found, Buffer, g_strComma_9);
        sscanf(Buffer, g_strFormatInt_7, &type);
    }

    found = FindLayoutToken(layout, g_strShadow);
    if (found)
    {
        CopyToken(found, Buffer, g_strComma_10);
        sscanf(Buffer, g_strFormatInt_8, &shadow);
    }

    found = FindLayoutToken(layout, g_strDx);
    if (found)
    {
        CopyToken(found, Buffer, g_strQuote_4);
        sscanf(Buffer, g_strFormatInt_9, &dxValue);
        rc.right = (LONG)((double)dxValue * (scaleFlag ? g_uiScaleX : g_oneFloat));
    }

    found = FindLayoutToken(layout, g_strDy);
    if (found)
    {
        CopyToken(found, Buffer, g_strQuote_5);
        sscanf(Buffer, g_strFormatInt_10, &dyValue);
        rc.bottom = (LONG)((double)dyValue * (scaleFlag ? g_uiScaleY : g_oneFloat));
    }

    found = FindLayoutToken(layout, g_strRgb_2);
    if (found)
    {
        sscanf(found, g_strFormatInt3_3, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, g_strRgb1);
    if (found)
    {
        sscanf(found, g_strFormatInt3_4, &red2, &green2, &blue2);
        color2 = (red2 & 0xFF) | ((green2 & 0xFF) << 8) | ((blue2 & 0xFF) << 16);
    }

    rc.left = 0;
    rc.top = 0;
    ParseLayoutPosition(layout, &rc, &xOffset, &yOffset);
    OffsetRect(&rc, xOffset, yOffset);

    if (type >= 0)
    {
        g_api2d->GetSpriteRect(g_typeIconSurfaces[8 * type], &iconRect);
        FillScaledRect(surface, type, rc.left - iconRect.right, rc.top - iconRect.bottom, rc.right + iconRect.right,
                       rc.bottom + iconRect.bottom, 0);
    }

    if (shadow)
        DrawImageRect(surface, (int)g_textShadowImage, &rc, 1);

    panel = menu2d->CreateTextPanel(id, &rc, g_menuFont, fontName, fontSize, surface, callback, owner);
    state = (UI_TEXT_PANEL_STATE *)panel;
    state->shadowColor = (dword)color2;
    state->color = (dword)color;
    return (int)panel;
}

// 0x10006DC0: run 0x10006E10 with a temporary replacement for g_menuPath.
int __fastcall ParseTextFormatWithPath(MenuPath *path, const char *app, const char *key, int surface, UI_FORMAT *format,
                                       int x, int y, int flags, int draw)
{
    MenuPath *oldPath;
    int result;

    oldPath = g_menuPath;
    g_menuPath = path;
    result = ParseTextFormat(app, key, surface, format, x, y, flags, draw);
    g_menuPath = oldPath;
    return result;
}

// 0x10006E10: parse an extended text format descriptor.
int __fastcall ParseTextFormat(const char *lpAppName, const char *lpKeyName, int surface, UI_FORMAT *formatDesc,
                               int offsetX, int offsetY, int textFlags, int draw)
{
    const char *xToken = 0;
    const char *yToken = 0;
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
    int finalX;
    int finalY;
    const char *layout;
    const char *found;
    const char *rest;
    char Buffer[256];

    if (!formatDesc)
        return 0;
    memset(formatDesc, 0, 0x174);
    formatDesc->color = 6541055;
    layout = g_menuPath->GetKey(lpAppName, lpKeyName);
    if (!strlen(layout))
        return 0;

    found = FindLayoutToken(layout, g_strFont_3);
    if (found)
    {
        rest = CopyToken(found, formatDesc->fontName, g_strComma_11);
        sscanf(rest, g_strFormatInt2_3, &formatDesc->fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_fontSizeAdjust;
            formatDesc->fontSize = (int)(formatDesc->fontSize / denom);
        }
    }

    found = FindLayoutToken(layout, g_strTxt_2);
    if (found)
    {
        CopyToken(found, formatDesc->text, g_strQuote_6);
        g_menuFont->MeasureText(formatDesc->fontName, formatDesc->fontSize, textFlags, formatDesc->text, &width,
                                &height);
        formatDesc->rect.top = 0;
        formatDesc->rect.left = 0;
        formatDesc->rect.right = width;
        formatDesc->rect.bottom = height;
    }

    found = FindLayoutToken(layout, g_strDx_2);
    if (found)
    {
        CopyToken(found, Buffer, g_strQuote_7);
        sscanf(Buffer, g_strFormatInt_11, &dxValue);
        formatDesc->rect.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : g_oneFloat));
    }

    found = FindLayoutToken(layout, g_strDy_2);
    if (found)
    {
        CopyToken(found, Buffer, g_strQuote_8);
        sscanf(Buffer, g_strFormatInt_12, &dyValue);
        formatDesc->rect.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : g_oneFloat));
    }

    found = FindLayoutToken(layout, g_strXo_2);
    if (found)
    {
        xToken = found;
        formatDesc->flags |= 1;
    }

    found = FindLayoutToken(layout, g_strYo_2);
    if (found)
    {
        yToken = found;
        formatDesc->flags |= 4;
    }

    found = FindLayoutToken(layout, g_strXl_2);
    if (found)
        xToken = found;

    found = FindLayoutToken(layout, g_strYl_2);
    if (found)
        yToken = found;

    found = FindLayoutToken(layout, g_strXr_2);
    if (found)
    {
        xToken = found;
        formatDesc->flags |= 2;
    }

    found = FindLayoutToken(layout, g_strYr_2);
    if (found)
    {
        yToken = found;
        formatDesc->flags |= 8;
    }

    found = FindLayoutToken(layout, g_strRgb_3);
    if (found)
    {
        sscanf(found, g_strFormatInt3_5, &red, &green, &blue);
        formatDesc->color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, g_strRgbfont_2);
    if (found)
    {
        sscanf(found, g_strFormatInt3_6, &g_menuFont->m_avgR, &g_menuFont->m_avgG, &g_menuFont->m_avgB);
        g_menuFont->m_hasAvg = 1;
    }

    sscanf(xToken, g_strFormatInt_13, &rawX);
    sscanf(yToken, g_strFormatInt_14, &rawY);

    formatDesc->x = (int)((offsetX + rawX) * (scaleFlag ? g_uiScaleX : g_oneFloat));
    formatDesc->y = (int)((offsetY + rawY) * (scaleFlag ? g_uiScaleY : g_oneFloat));

    finalX = formatDesc->x;
    finalY = formatDesc->y;
    if (formatDesc->flags & 1)
        finalX = (int)(finalX - formatDesc->rect.right * g_half);
    if (formatDesc->flags & 4)
        finalY = (int)(finalY - formatDesc->rect.bottom * g_half);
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

// 0x100072E0: create a button from a layout descriptor.
int __fastcall CreateLayoutButton(const char *app, const char *key, int surface, int id, int style, int flags,
                                  int callback, int owner, MENU_UI_SLOT *slot, Menu2D *menu2d)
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
    int newSurface;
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
    dword *surfaceSlot;
    int count;
    int i;
    MenuButton *widget;
    UI_BUTTON_STATE *state;
    UI_FORMAT_BLOCK *formatBlock;

    if (!slot)
        return 0;
    formatBlock = (UI_FORMAT_BLOCK *)slot;
    copyCaption2 = style & 0x80000;
    if (copyCaption2)
        strcpy(savedCaption, formatBlock->head.button.caption2);
    memset(formatBlock, 0, 0x1D0);
    fileName[0] = 0;
    colors[0] = 48639;
    colors[1] = 0xFFFFFF;
    colors[2] = 33510;
    colors[3] = 25780;

    layout = g_menuPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;
    formatBlock->type = -1;

    found = FindLayoutToken(layout, g_strFont_4);
    if (found)
    {
        rest = CopyToken(found, fontName, g_strComma_12);
        sscanf(rest, g_strFormatInt2_4, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_fontSizeAdjust;
            fontSize = (int)((double)fontSize / denom);
        }
    }

    found = FindLayoutToken(layout, g_strFile_2);
    if (found)
    {
        CopyToken(found, fileName, g_strQuote_9);
        if (strlen(fileName))
        {
            suffix = MenuButtonSuffixes[0];
            surfaceSlot = &formatBlock->surfaces[0];
            do
            {
                sprintf(Buffer, g_strFormatImageTga, fileName, suffix);
                image = LoadImageCached(Buffer, g_pathPrefix);
                if (image >= 0)
                {
                    g_api2d->GetSpriteRect((dword)image, &imageRect);
                    newSurface = CreateTrackedSurface(&imageRect);
                    *surfaceSlot = (dword)newSurface;
                    DrawImageAt(newSurface, image, 0, 0, 0);
                }
                ++surfaceSlot;
                suffix += 20;
            } while ((int)suffix < (int)(MenuButtonSuffixes[0] + sizeof(MenuButtonSuffixes)));
            g_api2d->GetSpriteRect(formatBlock->surfaces[0], &imageRect);
        }
    }

    found = FindLayoutToken(layout, g_strType_2);
    if (found)
    {
        CopyToken(found, Buffer, g_strComma_13);
        sscanf(Buffer, g_strFormatInt_15, &formatBlock->type);
    }

    found = FindLayoutToken(layout, g_strTxt1);
    if (found)
        CopyToken(found, formatBlock->head.button.caption2, g_strQuote_10);

    found = FindLayoutToken(layout, g_strTxt_3);
    if (found)
    {
        CopyToken(found, formatBlock->head.button.caption, g_strQuote_11);
        if (copyCaption2)
            strcpy(formatBlock->head.button.caption, savedCaption);
        if (strlen(formatBlock->head.button.caption) > 1)
            sprintf(Buffer, g_strASA, formatBlock->head.button.caption);
        else
            sprintf(Buffer, g_strFormatStr_5, formatBlock->head.button.caption);
        g_menuFont->MeasureText(fontName, fontSize, 0, Buffer, &width, &height);
        rc.top = 0;
        rc.left = 0;
        rc.right = width;
        rc.bottom = height;
        if (formatBlock->type >= 0)
        {
            g_api2d->GetSpriteRect(g_typeIconSurfaces[8 * formatBlock->type], &iconRect);
            rc.right += (int)((double)iconRect.right * g_iconPaddingScale);
            rc.bottom += (int)((double)iconRect.bottom * g_iconPaddingScale);
        }
    }

    style &= 0xFFF7FFFF;

    found = FindLayoutToken(layout, g_strDx_3);
    if (found)
    {
        sscanf(found, g_strFormatInt_16, &dxValue);
        rc.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : g_oneFloat));
    }

    found = FindLayoutToken(layout, g_strDy_3);
    if (found)
    {
        sscanf(found, g_strFormatInt_17, &dyValue);
        rc.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : g_oneFloat));
    }

    found = FindLayoutToken(layout, g_strRun_2);
    if (found)
        CopyToken(found, formatBlock->run, g_strQuote_12);

    found = FindLayoutToken(layout, g_strRgbn);
    if (found)
    {
        sscanf(found, g_strFormatInt3_7, &red, &green, &blue);
        colors[0] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, g_strRgba);
    if (found)
    {
        sscanf(found, g_strFormatInt3_8, &red, &green, &blue);
        colors[1] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, g_strRgbd);
    if (found)
    {
        sscanf(found, g_strFormatInt3_9, &red, &green, &blue);
        colors[2] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, g_strRgbi);
    if (found)
    {
        sscanf(found, g_strFormatInt3_10, &red, &green, &blue);
        colors[3] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, g_strRgbfont_3);
    if (found)
    {
        sscanf(found, g_strFormatInt3_11, &red, &green, &blue);
        g_menuFont->m_hasAvg = 1;
        g_menuFont->m_avgR = red;
        g_menuFont->m_avgG = green;
        g_menuFont->m_avgB = blue;
    }

    if (strlen(fileName))
        rc = imageRect;
    ParseLayoutPosition(layout, &rc, &formatBlock->x, &formatBlock->y);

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
            newSurface = CreateTrackedSurface(&localRect);
            formatBlock->surfaces[count] = (dword)newSurface;
            BlitClipped(newSurface, surface, &localRect, &rc, 0);
        }
        if (strlen(formatBlock->head.button.caption))
        {
            MenuDrawText(g_menuFont, fontName, fontSize, (int)formatBlock->surfaces[count],
                         (int)((localRect.right - localRect.left) / 2),
                         (int)((localRect.bottom - localRect.top) / 2 + 1), 5, 0, colors[count],
                         formatBlock->head.button.caption);
        }
        if (formatBlock->type >= 0)
        {
            FillScaledRect((int)formatBlock->surfaces[count], formatBlock->type, localRect.left, localRect.top,
                           localRect.right, localRect.bottom, 0);
        }
    }

    widget = menu2d->CreateButton(id, &rc, style, flags, callback, owner);
    formatBlock->widget = widget;
    state = (UI_BUTTON_STATE *)widget;
    for (i = 0; i < 4; ++i)
    {
        state->surfaces[i] = formatBlock->surfaces[i];
        state->colors[i] = (dword)colors[i];
    }
    g_menuFont->m_hasAvg = 0;
    return 1;
}

// 0x10007AB0: parse a 0x16C-byte key-control entry.
int __fastcall ParseControlEntry(const char *app, const char *key, void *out)
{
    MENU_CONTROL_FORMAT *controlFormat = (MENU_CONTROL_FORMAT *)out;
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

    memset(controlFormat, 0, 0x16C);
    controlFormat->color = 6541055;
    layout = g_menuPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = FindLayoutToken(layout, g_strFont_5);
    if (found)
    {
        rest = CopyToken(found, controlFormat->fontName, g_strComma_14);
        sscanf(rest, g_strFormatInt2_5, &controlFormat->fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_fontSizeAdjust;
            controlFormat->fontSize = (int)((double)controlFormat->fontSize / denom);
        }
    }

    found = FindLayoutToken(layout, g_strTxt_4);
    if (found)
    {
        CopyToken(found, controlFormat->text, g_strQuote_13);
        g_menuFont->MeasureText(controlFormat->fontName, controlFormat->fontSize, 0, controlFormat->text, &width,
                                &height);
        controlFormat->rect.top = 0;
        controlFormat->rect.left = 0;
        controlFormat->rect.right = width;
        controlFormat->rect.bottom = height;
    }

    found = FindLayoutToken(layout, g_strDx_4);
    if (found)
    {
        CopyToken(found, Buffer, g_strQuote_14);
        sscanf(Buffer, g_strFormatInt_18, &dxValue);
        controlFormat->rect.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : g_oneFloat));
    }

    found = FindLayoutToken(layout, g_strDy_4);
    if (found)
    {
        CopyToken(found, Buffer, g_strQuote_15);
        sscanf(Buffer, g_strFormatInt_19, &dyValue);
        controlFormat->rect.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : g_oneFloat));
    }

    found = FindLayoutToken(layout, g_strXo_3);
    if (found)
    {
        xToken = found;
        controlFormat->flags |= 1;
    }

    found = FindLayoutToken(layout, g_strYo_3);
    if (found)
    {
        yToken = found;
        controlFormat->flags |= 4;
    }

    found = FindLayoutToken(layout, g_strXl_3);
    if (found)
        xToken = found;

    found = FindLayoutToken(layout, g_strYl_3);
    if (found)
        yToken = found;

    found = FindLayoutToken(layout, g_strXr_3);
    if (found)
    {
        xToken = found;
        controlFormat->flags |= 2;
    }

    found = FindLayoutToken(layout, g_strYr_3);
    if (found)
    {
        yToken = found;
        controlFormat->flags |= 8;
    }

    found = FindLayoutToken(layout, g_strRgb_4);
    if (found)
    {
        int red;
        int green;
        int blue;
        sscanf(found, g_strFormatInt3_12, &red, &green, &blue);
        controlFormat->color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = FindLayoutToken(layout, g_strCode);
    if (found)
        sscanf(found, g_strFormatInt_20, &controlFormat->code);

    found = FindLayoutToken(layout, g_strKey);
    if (found)
        sscanf(found, g_strFormatInt_21, &controlFormat->key);

    sscanf(xToken, g_strFormatInt_22, &rawX);
    sscanf(yToken, g_strFormatInt_23, &rawY);

    controlFormat->x = (int)(rawX * (scaleFlag ? g_uiScaleX : g_oneFloat));
    controlFormat->y = (int)(rawY * (scaleFlag ? g_uiScaleY : g_oneFloat));
    finalX = controlFormat->x;
    finalY = controlFormat->y;
    flags = controlFormat->flags;
    if (flags & 1)
        finalX = (int)((double)finalX - (double)controlFormat->rect.right * g_half);
    if (flags & 4)
        finalY = (int)((double)finalY - (double)controlFormat->rect.bottom * g_half);
    if (flags & 2)
        finalX -= controlFormat->rect.right;
    if (flags & 8)
        finalY -= controlFormat->rect.bottom;
    OffsetRect(&controlFormat->rect, finalX, finalY);
    return 1;
}

// 0x10007EF0: create an edit box with attached scroll buttons.
int __fastcall CreateLayoutEditBox(const char *app, const char *key, int surface, Menu2D *menu2d, int id, void *desc,
                                   int callback, int owner)
{
    MENU_EDITBOX_LAYOUT *layout = (MENU_EDITBOX_LAYOUT *)desc;
    int selector = -1;
    int coordX;
    int coordY;
    int coordBottom;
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
    RECT surfaceRect0;
    RECT surfaceRect1;
    RECT surfaceRect2;
    const char *text;
    MenuEditBox *edit;

    text = g_menuPath->GetKey(app, key);
    sscanf(text, g_strFormatInt8, &selector, &coordX, &coordY, &coordBottom);
    g_api2d->GetSpriteRect(g_scrollUpNormal, &rectA);
    g_api2d->GetSpriteRect(g_scrollDownNormal, &rectB);

    if (selector == -2)
        offset = (double)g_editBoxLeftMargin;
    else
        offset = (double)rectA.right + (double)g_editBoxMargin;

    xPos = (int)((double)coordX * g_uiScaleX - offset);
    yPos = (int)((double)coordY * g_uiScaleY);
    bottom = (int)((double)coordBottom * g_uiScaleY - (double)g_editBoxMargin - (double)rectB.bottom);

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

    edit = menu2d->CreateEditBox(id, &box, 10, callback, owner);

    rc = rectA;
    OffsetRect(&rc, layout->xPos, layout->yPos);
    rc2 = rectB;
    OffsetRect(&rc2, layout->xPos2, layout->bottom);
    menu2d->AttachEditBoxButtons(edit, &rc, &rc2, 0, 7);

    if (selector == -1)
    {
        g_api2d->GetSpriteRect(g_scrollSurfaceSets[0].surface0, &surfaceRect0);
        g_api2d->GetSpriteRect(g_scrollSurfaceSets[0].surface1, &surfaceRect1);
        g_api2d->GetSpriteRect(g_scrollSurfaceSets[0].surface2, &surfaceRect2);
    }
    if (selector == -2)
    {
        g_api2d->GetSpriteRect(g_scrollSurfaceSets[1].surface0, &surfaceRect2);
        g_api2d->GetSpriteRect(g_scrollSurfaceSets[1].surface1, &surfaceRect1);
        g_api2d->GetSpriteRect(g_scrollSurfaceSets[1].surface2, &surfaceRect0);
    }
    if (selector >= 0)
    {
        FillScaledRect(surface, 2, rc.left - 7, rc.top - 7, rc2.right + 7, rc2.bottom + 7, 0);
    }
    return (int)edit;
}
