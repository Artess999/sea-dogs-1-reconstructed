#include <windows.h>
#include "ui_types.h"
#include "TOWN.h"

struct TOWN_WORD_BUFFER
{
    int lengths[256];         // +0x000 Count[0..255]
    const char *starts[256];  // +0x400 Count[256..511]
    int widths[256];          // +0x800 Count[512..767]
};

// 0x10002FB0
int __fastcall TWN_LayoutPositions(const char *layout, RECT *rect, int *xOut, int *yOut)
{
    int x;
    int y;
    int center;
    int valueX;
    int valueY;
    char Buffer[256];
    const char *found;

    found = TWN_FindToken(layout, g_strXo);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_xoDelim);
        sscanf(Buffer, g_strFormatInt_48, &valueX);
        center = rect->right / 2;
        x = (int)((double)valueX * g_uiScaleX - (double)center);
    }
    else
    {
        x = center;
    }

    found = TWN_FindToken(layout, g_strYo);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_yoDelim);
        sscanf(Buffer, g_strFormatInt_49, &valueY);
        center = rect->bottom / 2;
        y = (int)((double)valueY * g_uiScaleY - (double)center);
    }
    else
    {
        y = center;
    }

    found = TWN_FindToken(layout, g_strXl);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_xlDelim);
        sscanf(Buffer, g_strFormatInt_50, &valueX);
        x = (int)((double)valueX * g_uiScaleX);
    }

    found = TWN_FindToken(layout, g_strYl);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_ylDelim);
        sscanf(Buffer, g_strFormatInt_51, &valueY);
        y = (int)((double)valueY * g_uiScaleY);
    }

    found = TWN_FindToken(layout, g_strXr);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_xrDelim);
        sscanf(Buffer, g_strFormatInt_52, &valueX);
        x = (int)((double)valueX * g_uiScaleX - rect->right);
    }

    found = TWN_FindToken(layout, g_strYr);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_yrDelim);
        sscanf(Buffer, g_strFormatInt_53, &valueY);
        y = (int)((double)valueY * g_uiScaleY - rect->bottom);
        *xOut = x;
        *yOut = y;
        return y;
    }

    *yOut = y;
    *xOut = x;
    return (int)xOut;
}

// 0x100031E0
int __fastcall TWN_ParseFormat(const char *app, const char *key, int surface, void *out)
{
    int scaleFlag = 1;
    int hasImage = 0;
    int fontSize;
    int red;
    int green;
    int blue;
    int width;
    int height;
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
    dword oldSurface;
    TWN_UI_FORMAT *formatDesc;

    if (!out)
        return 0;
    formatDesc = reinterpret_cast<TWN_UI_FORMAT *>(out);
    memset(formatDesc, 0, 0x1D0);
    formatDesc->surfaces[0] = (dword)-1234;

    layout = g_townPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = TWN_FindToken(layout, g_strFont);
    if (found)
    {
        rest = TWN_SplitToken(found, fontName, g_textFontDelim);
        sscanf(rest, g_strFormatInt2_2, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = TWN_FindToken(layout, g_strFile);
    if (found)
    {
        TWN_SplitToken(found, fileName, g_textFileQuote);
        image = TWN_LoadImage(fileName, g_pathPrefix);
        formatDesc->surfaces[0] = (dword)image;
        g_api2d->GetSpriteRect((dword)image, &imageRect);
        hasImage = 1;
    }

    found = TWN_FindToken(layout, g_strRgb);
    if (found)
    {
        sscanf(found, g_strFormatInt3_4, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = TWN_FindToken(layout, g_strTxt);
    if (found)
    {
        TWN_SplitToken(found, formatDesc->head.text, g_textTextQuote);
        g_townFont->MeasureText(fontName, fontSize, 0, formatDesc->head.text, &width, &height);
        textRect.left = 0;
        textRect.top = 0;
        textRect.right = width;
        textRect.bottom = height;
    }

    found = TWN_FindToken(layout, g_strRun);
    if (found)
    {
        TWN_SplitToken(found, formatDesc->run, g_textRunQuote);
        _strlwr(formatDesc->run);
    }

    found = TWN_FindToken(layout, g_strRgbfont);
    if (found)
    {
        sscanf(found, g_strFormatInt3_5, &red, &green, &blue);
        g_townFont->m_hasAvg = 1;
        g_townFont->m_avgR = red;
        g_townFont->m_avgG = green;
        g_townFont->m_avgB = blue;
    }

    if (hasImage)
    {
        if (surface >= 0)
        {
            rc = imageRect;
            TWN_LayoutPositions(layout, &rc, &formatDesc->x, &formatDesc->y);
            OffsetRect(&rc, formatDesc->x, formatDesc->y);
            TWN_BlitRect(surface, (int)formatDesc->surfaces[0], &rc, 1);
        }
    }
    else if (!strlen(formatDesc->head.text))
    {
        return 1;
    }

    rc = textRect;
    TWN_LayoutPositions(layout, &rc, &formatDesc->x, &formatDesc->y);
    oldSurface = formatDesc->surfaces[0];
    if (strlen(formatDesc->head.text))
    {
        newSurface = TWN_CreateSurface(&rc);
        formatDesc->surfaces[0] = (dword)newSurface;
        if (hasImage)
            TWN_BlitImage(newSurface, (int)oldSurface, 0, 0, 0);
    }
    OffsetRect(&rc, formatDesc->x, formatDesc->y);

    TWN_DrawText(g_townFont, fontName, fontSize, (int)formatDesc->surfaces[0], 0, 0, 0, 0, color,
                 formatDesc->head.text);
    if (surface >= 0)
    {
        TWN_DrawText(g_townFont, fontName, fontSize, surface, formatDesc->x, formatDesc->y, 0, 0, color,
                     formatDesc->head.text);
    }

    g_townFont->m_hasAvg = 0;
    return 1;
}

// 0x100035F0
int __fastcall TWN_CreateText(const char *app, const char *key, int surface, int tag, int callback, int owner,
                              TWN_2D *r2d)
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
    int red;
    int green;
    int blue;
    float scale;
    char fontName[256];
    char token[256];
    RECT rc;
    RECT imageRect;
    const char *layout;
    const char *found;
    const char *rest;
    TWN_TEXTPANEL *panel;
    UI_TEXT_PANEL_STATE *state;

    layout = g_townPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = TWN_FindToken(layout, g_strFont_2);
    if (found)
    {
        rest = TWN_SplitToken(found, fontName, g_controlFontDelim);
        sscanf(rest, g_strFormatInt2_3, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = TWN_FindToken(layout, g_strType_3);
    if (found)
    {
        TWN_SplitToken(found, token, g_controlTypeDelim);
        sscanf(token, g_strFormatInt_54, &type);
    }

    found = TWN_FindToken(layout, g_strShadow);
    if (found)
    {
        TWN_SplitToken(found, token, g_controlShadowDelim);
        sscanf(token, g_strFormatInt_55, &shadow);
    }

    found = TWN_FindToken(layout, g_strDx);
    if (found)
    {
        TWN_SplitToken(found, token, g_controlDxQuote);
        sscanf(token, g_strFormatInt_56, &dxValue);
        scale = scaleFlag ? g_uiScaleX : 1.0f;
        rc.right = (LONG)((double)dxValue * scale);
    }

    found = TWN_FindToken(layout, g_strDy);
    if (found)
    {
        TWN_SplitToken(found, token, g_controlDyQuote);
        sscanf(token, g_strFormatInt_57, &dyValue);
        scale = scaleFlag ? g_uiScaleY : 1.0f;
        rc.bottom = (LONG)((double)dyValue * scale);
    }

    found = TWN_FindToken(layout, g_strRgb_2);
    if (found)
    {
        sscanf(found, g_strFormatInt3_6, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = TWN_FindToken(layout, g_strRgb1);
    if (found)
    {
        sscanf(found, g_strFormatInt3_7, &red, &green, &blue);
        color2 = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    rc.left = 0;
    rc.top = 0;
    TWN_LayoutPositions(layout, &rc, &xOffset, &yOffset);
    OffsetRect(&rc, xOffset, yOffset);

    if (type >= 0)
    {
        g_api2d->GetSpriteRect(g_frameImages[type][4], &imageRect);
        TWN_FillRect(surface, type, rc.left - imageRect.right, rc.top - imageRect.bottom, rc.right + imageRect.right,
                     rc.bottom + imageRect.bottom, 0);
    }

    if (shadow)
        TWN_BlitRect(surface, (int)g_transparentOverlay, &rc, 1);

    panel = r2d->CreateTextPanel(tag, &rc, g_townFont, fontName, fontSize, surface, callback, owner);
    state = reinterpret_cast<UI_TEXT_PANEL_STATE *>(panel);
    state->shadowColor = (dword)color2;
    state->color = (dword)color;
    return (int)panel;
}

// 0x10003970
int __fastcall TWN_ParseFormatEx(const char *app, const char *key, int surface, void *out, int offsetX, int offsetY,
                                 int flags, int draw)
{
    int scaleFlag = 1;
    int rawX;
    int rawY;
    int width;
    int height;
    int red;
    int green;
    int blue;
    int dxValue;
    int dyValue;
    int scaledX;
    int scaledY;
    int finalX;
    int finalY;
    float scaleX;
    float scaleY;
    char Buffer[256];
    const char *layout;
    const char *xToken = 0;
    const char *yToken = 0;
    const char *found;
    const char *rest;
    UI_FORMAT *formatDesc;

    if (!out)
        return 0;
    formatDesc = reinterpret_cast<UI_FORMAT *>(out);
    memset(formatDesc, 0, 0x174);
    formatDesc->color = 6541055;

    layout = g_townPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = TWN_FindToken(layout, g_strFont_3);
    if (found)
    {
        rest = TWN_SplitToken(found, formatDesc->fontName, g_formatFontDelim);
        sscanf(rest, g_strFormatInt2_4, &formatDesc->fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            formatDesc->fontSize = (int)((double)formatDesc->fontSize / (g_uiScaleX + 0.1f));
    }

    found = TWN_FindToken(layout, g_strTxt_2);
    if (found)
    {
        TWN_SplitToken(found, formatDesc->text, g_formatTextQuote);
        g_townFont->MeasureText(formatDesc->fontName, formatDesc->fontSize, flags, formatDesc->text, &width, &height);
        formatDesc->rect.left = 0;
        formatDesc->rect.top = 0;
        formatDesc->rect.right = width;
        formatDesc->rect.bottom = height;
    }

    found = TWN_FindToken(layout, g_strDx_2);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_formatDxQuote);
        sscanf(Buffer, g_strFormatInt_58, &dxValue);
        scaleX = scaleFlag ? g_uiScaleX : 1.0f;
        formatDesc->rect.right = (LONG)((double)dxValue * scaleX);
    }

    found = TWN_FindToken(layout, g_strDy_2);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_formatDyQuote);
        sscanf(Buffer, g_strFormatInt_59, &dyValue);
        scaleY = scaleFlag ? g_uiScaleY : 1.0f;
        formatDesc->rect.bottom = (LONG)((double)dyValue * scaleY);
    }

    found = TWN_FindToken(layout, g_strXo_2);
    if (found)
    {
        xToken = found;
        formatDesc->flags |= 1;
    }
    found = TWN_FindToken(layout, g_strYo_2);
    if (found)
    {
        yToken = found;
        formatDesc->flags |= 4;
    }
    found = TWN_FindToken(layout, g_strXl_2);
    if (found)
        xToken = found;
    found = TWN_FindToken(layout, g_strYl_2);
    if (found)
        yToken = found;
    found = TWN_FindToken(layout, g_strXr_2);
    if (found)
    {
        xToken = found;
        formatDesc->flags |= 2;
    }
    found = TWN_FindToken(layout, g_strYr_2);
    if (found)
    {
        yToken = found;
        formatDesc->flags |= 8;
    }

    found = TWN_FindToken(layout, g_strRgb_3);
    if (found)
    {
        sscanf(found, g_strFormatInt3_8, &red, &green, &blue);
        formatDesc->color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = TWN_FindToken(layout, g_strRgbfont_2);
    if (found)
    {
        sscanf(found, g_strFormatInt3_9, &red, &green, &blue);
        g_townFont->m_hasAvg = 1;
        g_townFont->m_avgR = red;
        g_townFont->m_avgG = green;
        g_townFont->m_avgB = blue;
    }

    sscanf(xToken, g_strFormatInt_60, &rawX);
    sscanf(yToken, g_strFormatInt_61, &rawY);

    scaleX = scaleFlag ? g_uiScaleX : 1.0f;
    scaledX = (int)((double)(offsetX + rawX) * scaleX);
    formatDesc->x = scaledX;
    scaleY = scaleFlag ? g_uiScaleY : 1.0f;
    scaledY = (int)((double)(offsetY + rawY) * scaleY);
    formatDesc->y = scaledY;

    finalX = scaledX;
    finalY = scaledY;
    if (formatDesc->flags & 1)
        finalX = (int)((double)finalX - (double)formatDesc->rect.right * 0.5f);
    if (formatDesc->flags & 4)
        finalY = (int)((double)finalY - (double)formatDesc->rect.bottom * 0.5f);
    if (formatDesc->flags & 2)
        finalX -= formatDesc->rect.right;
    if (formatDesc->flags & 8)
        finalY -= formatDesc->rect.bottom;
    OffsetRect(&formatDesc->rect, finalX, finalY);

    if (draw)
    {
        TWN_DrawText(g_townFont, formatDesc->fontName, formatDesc->fontSize, surface, formatDesc->x, formatDesc->y,
                     formatDesc->flags, flags, formatDesc->color, formatDesc->text);
    }

    g_townFont->m_hasAvg = 0;
    return 1;
}

// 0x10003E40
int __fastcall TWN_CreateButton(const char *app, const char *key, int surface, int id, int style, int widgetFlags,
                                int callback, int owner, void *slot, TWN_2D *r2d)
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
    const char *layout;
    const char *found;
    const char *rest;
    const char *suffix;
    dword *surfaceSlot;
    COLORREF *colorPtr;
    dword *surfacePtr;
    int count;
    int i;
    TWN_BUTTON *widget;
    UI_BUTTON_STATE *buttonState;
    TWN_UI_FORMAT *formatDesc;

    if (!slot)
        return 0;
    formatDesc = reinterpret_cast<TWN_UI_FORMAT *>(slot);
    copyCaption2 = style & 0x80000;
    if (copyCaption2)
        strcpy(savedCaption, formatDesc->head.button.caption2);
    memset(formatDesc, 0, 0x1D0);

    fileName[0] = 0;
    colors[0] = 48639;
    colors[1] = 0xFFFFFF;
    colors[2] = 33510;
    colors[3] = 25780;

    layout = g_townPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;
    formatDesc->type = -1;

    found = TWN_FindToken(layout, g_strFont_4);
    if (found)
    {
        rest = TWN_SplitToken(found, fontName, g_buttonFontDelim);
        sscanf(rest, g_strFormatInt2_5, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = TWN_FindToken(layout, g_strFile_2);
    if (found)
    {
        TWN_SplitToken(found, fileName, g_buttonFileQuote);
        if (strlen(fileName))
        {
            suffix = g_strButtonImageSuffixes[0];
            surfaceSlot = &formatDesc->surfaces[0];
            do
            {
                sprintf(Buffer, g_strFormatStrStrTga, fileName, suffix);
                image = TWN_LoadImage(Buffer, g_pathPrefix);
                if (image >= 0)
                {
                    g_api2d->GetSpriteRect((dword)image, &imageRect);
                    stateSurface = TWN_CreateSurface(&imageRect);
                    *surfaceSlot = (dword)stateSurface;
                    TWN_BlitImage(stateSurface, image, 0, 0, 0);
                }
                suffix += 20;
                ++surfaceSlot;
            } while (suffix < g_strButtonImageSuffixes[0] + sizeof(g_strButtonImageSuffixes));
            g_api2d->GetSpriteRect(formatDesc->surfaces[0], &imageRect);
        }
    }

    found = TWN_FindToken(layout, g_strType_4);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_buttonTypeDelim);
        sscanf(Buffer, g_strFormatInt_62, &formatDesc->type);
    }

    found = TWN_FindToken(layout, g_strTxt1);
    if (found)
        TWN_SplitToken(found, formatDesc->head.button.caption2, g_buttonAltTextQuote);

    found = TWN_FindToken(layout, g_strTxt_3);
    if (found)
    {
        TWN_SplitToken(found, formatDesc->head.button.caption, g_buttonTextQuote);
        if (copyCaption2)
            strcpy(formatDesc->head.button.caption, savedCaption);
        if (strlen(formatDesc->head.button.caption) <= 1)
            sprintf(Buffer, g_strFormatStr_14, formatDesc->head.button.caption);
        else
            sprintf(Buffer, g_strFormatASA, formatDesc->head.button.caption);
        g_townFont->MeasureText(fontName, fontSize, 0, Buffer, &width, &height);
        rc.left = 0;
        rc.top = 0;
        rc.right = width;
        rc.bottom = height;
        if (formatDesc->type >= 0)
        {
            g_api2d->GetSpriteRect(g_frameImages[formatDesc->type][4], &iconRect);
            rc.right += (int)((double)iconRect.right * 1.2);
            rc.bottom += (int)((double)iconRect.bottom * 1.2);
        }
    }

    styleFlags = style & 0xFFF7FFFF;

    found = TWN_FindToken(layout, g_strDx_3);
    if (found)
    {
        sscanf(found, g_strFormatInt_63, &dxValue);
        rc.right = (LONG)((double)dxValue * (scaleFlag ? g_uiScaleX : 1.0f));
    }

    found = TWN_FindToken(layout, g_strDy_3);
    if (found)
    {
        sscanf(found, g_strFormatInt_64, &dyValue);
        rc.bottom = (LONG)((double)dyValue * (scaleFlag ? g_uiScaleY : 1.0f));
    }

    found = TWN_FindToken(layout, g_strRun_2);
    if (found)
        TWN_SplitToken(found, formatDesc->run, g_buttonRunQuote);

    found = TWN_FindToken(layout, g_strRgbn);
    if (found)
    {
        sscanf(found, g_strFormatInt3_10, &red, &green, &blue);
        colors[0] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = TWN_FindToken(layout, g_strRgba);
    if (found)
    {
        sscanf(found, g_strFormatInt3_11, &red, &green, &blue);
        colors[1] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = TWN_FindToken(layout, g_strRgbd);
    if (found)
    {
        sscanf(found, g_strFormatInt3_12, &red, &green, &blue);
        colors[2] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = TWN_FindToken(layout, g_strRgbi);
    if (found)
    {
        sscanf(found, g_strFormatInt3_13, &red, &green, &blue);
        colors[3] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = TWN_FindToken(layout, g_strRgbfont_3);
    if (found)
    {
        sscanf(found, g_strFormatInt3_14, &red, &green, &blue);
        g_townFont->m_hasAvg = 1;
        g_townFont->m_avgR = red;
        g_townFont->m_avgG = green;
        g_townFont->m_avgB = blue;
    }

    if (strlen(fileName))
        rc = imageRect;
    TWN_LayoutPositions(layout, &rc, &formatDesc->x, &formatDesc->y);

    localRect.left = rc.left;
    localRect.top = rc.top;
    localRect.right = rc.right;
    localRect.bottom = rc.bottom + 1;
    rc.bottom = localRect.bottom;
    OffsetRect(&rc, formatDesc->x, formatDesc->y);

    surfacePtr = &formatDesc->surfaces[0];
    colorPtr = colors;
    count = 4;
    do
    {
        if (!strlen(fileName))
        {
            stateSurface = TWN_CreateSurface(&localRect);
            *surfacePtr = (dword)stateSurface;
            TWN_BlitRects(stateSurface, surface, &localRect, &rc, 0);
        }
        if (strlen(formatDesc->head.button.caption))
        {
            TWN_DrawText(
                g_townFont, fontName, fontSize, (int)*surfacePtr, (int)((localRect.right - localRect.left) / 2),
                (int)((localRect.bottom - localRect.top) / 2 + 1), 5, 0, *colorPtr, formatDesc->head.button.caption);
        }
        if (formatDesc->type >= 0)
        {
            TWN_FillRect((int)*surfacePtr, formatDesc->type, localRect.left, localRect.top, localRect.right,
                         localRect.bottom, 0);
        }
        ++colorPtr;
        ++surfacePtr;
        --count;
    } while (count);

    widget = r2d->CreateButton(id, &rc, styleFlags, widgetFlags, callback, owner);
    formatDesc->widget = widget;
    buttonState = reinterpret_cast<UI_BUTTON_STATE *>(widget);
    for (i = 0; i < 4; ++i)
    {
        buttonState->surfaces[i] = formatDesc->surfaces[i];
        buttonState->colors[i] = (dword)colors[i];
    }

    g_townFont->m_hasAvg = 0;
    return 1;
}

// 0x10004610
int __fastcall TWN_DrawTextBlock(TWN_TEXTPANEL *panel, TWN_WINDOW *window)
{
    int fontId;
    int lineCount;
    int minLines;
    int result;
    int top;
    int lineIndex;
    int centerY;
    int currentLine;
    int nextCount;
    int wordCount;
    int wordIndex;
    int lastIndex;
    int wordLength;
    int lineY;
    int x;
    float totalWidth;
    float spacing;
    float xOffset;
    char word[1024];
    char destination[1024];
    TOWN_WORD_BUFFER words;
    const char *scan;
    const char *cursor;
    char ch;
    char *out;
    TEXT_LINE *line;

    window->m_redraw = 1;
    TWN_BlitScaled((int)window->m_screenSurface, (int)window->m_backgroundSurface, &panel->m_rect, 0, 0, 0);

    fontId = g_townFont->GetFont(panel->m_fontName, panel->m_fontSize);
    lineCount = panel->m_lineCount;
    top = panel->m_rect.top;
    result = panel->m_visibleLines;
    minLines = lineCount;
    if (minLines > result)
        minLines = panel->m_visibleLines;
    lineIndex = panel->m_topLine;
    centerY = (panel->m_rect.bottom - minLines * panel->m_lineHeight - top) / 2;

    if (lineIndex < lineIndex + result)
    {
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                line = &panel->m_lines[lineIndex];
                strncpy(destination, line->start, line->count);
                destination[line->count] = 0;

                lastIndex = panel->m_lineCount - 1;
                nextCount = 0;
                if (lineIndex < lastIndex)
                    nextCount = panel->m_lines[lineIndex + 1].count;

                if (lineIndex == lastIndex || nextCount <= 1)
                {
                    while (strlen(destination))
                    {
                        if ((unsigned char)destination[0] > 0x20)
                            break;
                        strcpy(destination, destination + 1);
                    }
                    lineY = top + centerY + panel->m_lineHeight * (lineIndex - panel->m_topLine);
                    TWN_DrawText(g_townFont, panel->m_fontName, panel->m_fontSize, (int)window->m_screenSurface,
                                 panel->m_rect.left, lineY, 0, 1, panel->m_color, g_strFormatStr_15, destination);
                }
                else
                {
                    totalWidth = 0.0f;
                    wordCount = 0;
                    cursor = destination;
                    if (strlen(destination))
                    {
                        do
                        {
                            words.starts[wordCount] = cursor;
                            scan = cursor;
                            out = word;
                            do
                            {
                                ch = *scan++;
                                *out++ = ch;
                            } while (ch != ' ' && ch != '\n' && ch != '\r' && strlen(scan) != 0);
                            *out = 0;
                            cursor = scan;
                            while (strlen(word))
                            {
                                if ((unsigned char)word[strlen(word) - 1] > 0x20)
                                    break;
                                word[strlen(word) - 1] = 0;
                            }
                            if (word[0])
                            {
                                words.lengths[wordCount] = (int)strlen(word);
                                g_townFont->MeasureFont(fontId, word, &words.widths[wordCount], 0);
                                ++wordCount;
                                totalWidth += (float)words.widths[wordCount - 1];
                            }
                        } while (strlen(scan));
                    }

                    spacing = 0.0f;
                    if (wordCount > 1)
                    {
                        spacing = ((float)(panel->m_rect.right - panel->m_rect.left) - totalWidth - (float)wordCount)
                                  / (float)(wordCount - 1);
                    }

                    xOffset = 0.0f;
                    currentLine = lineIndex;
                    for (wordIndex = 0; wordIndex < wordCount; ++wordIndex)
                    {
                        wordLength = words.lengths[wordIndex];
                        strncpy(word, words.starts[wordIndex], wordLength);
                        word[wordLength] = 0;
                        lineY = top + centerY + panel->m_lineHeight * (currentLine - panel->m_topLine);
                        x = (int)((double)panel->m_rect.left + (double)xOffset);
                        TWN_DrawText(g_townFont, panel->m_fontName, panel->m_fontSize, (int)window->m_screenSurface, x,
                                     lineY, 0, 1, panel->m_color, g_strFormatStr_16, word);
                        xOffset = (float)words.widths[wordIndex] + spacing + xOffset;
                    }
                }
            }
            ++lineIndex;
            result = panel->m_topLine + panel->m_visibleLines;
        } while (lineIndex < result);
    }
    return result;
}

// 0x100049E0
int __fastcall TWN_CreateTextBox(const char *app, const char *key, void *surface, TWN_2D *r2d, int id, void *desc,
                                 int callback, int owner)
{
    int selector = -1;
    int xCoord;
    int yCoord;
    int bottomCoord;
    int xPos;
    int yPos;
    int bottom;
    int top;
    RECT rectA;
    RECT rectB;
    RECT box;
    RECT rc1;
    RECT rc2;
    RECT r36;
    RECT r37;
    RECT r38;
    const char *text;
    TWN_EDITBOX *edit;
    UI_EDITBOX_LAYOUT *layout;

    layout = reinterpret_cast<UI_EDITBOX_LAYOUT *>(desc);
    text = g_townPath->GetKey(app, key);
    sscanf(text, g_strFormatInt8, &selector, &xCoord, &yCoord, &bottomCoord);
    g_api2d->GetSpriteRect(g_scrollUpNormal, &rectA);
    g_api2d->GetSpriteRect(g_scrollDownNormal, &rectB);

    float offset;
    if (selector == -2)
        offset = -2.0f;
    else
        offset = (float)rectA.right - 2.0f;

    xPos = (int)(xCoord * g_uiScaleX - offset);
    yPos = (int)(yCoord * g_uiScaleY);
    bottom = (int)(bottomCoord * g_uiScaleY - 0.6f - rectB.bottom);
    top = yPos + rectA.bottom + 1;

    layout->xPos = xPos;
    layout->xPos2 = xPos;
    layout->yPos = yPos;
    layout->bottom = bottom;
    layout->xPos3 = xPos;
    layout->top = top;
    layout->height = bottom - top;

    box.left = xPos;
    box.top = top;
    box.right = xPos + rectA.right;
    box.bottom = bottom;

    edit = r2d->CreateEditBox(id, &box, 10, callback, owner);

    rc1 = rectA;
    OffsetRect(&rc1, layout->xPos, layout->yPos);
    rc2 = rectB;
    OffsetRect(&rc2, layout->xPos2, layout->bottom);
    r2d->AttachEditBoxButtons(edit, &rc1, &rc2, 0, 7);

    if (selector == -1)
    {
        g_api2d->GetSpriteRect(g_decorImages[1][4], &r36);
        g_api2d->GetSpriteRect(g_decorImages[1][5], &r37);
        g_api2d->GetSpriteRect(g_decorImages[1][6], &r38);
    }
    if (selector == -2)
    {
        g_api2d->GetSpriteRect(g_decorImages[2][4], &r38);
        g_api2d->GetSpriteRect(g_decorImages[2][5], &r37);
        g_api2d->GetSpriteRect(g_decorImages[2][6], &r36);
    }
    if (selector >= 0)
    {
        TWN_FillRect((int)surface, 2, rc1.left - 7, rc1.top - 7, rc2.right + 7, rc2.bottom + 7, 0);
    }
    return (int)edit;
}
