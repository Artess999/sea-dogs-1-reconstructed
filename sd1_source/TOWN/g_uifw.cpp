#include <windows.h>
#include "ui_types.h"
#include "TOWN.h"

// 0x10002FB0
int __fastcall TWN_LayoutPositions(const char *layout, RECT *rect, int *xOut, int *yOut)
{
    int x;
    int y;
    int centerX;
    int centerY;
    int valueX;
    int valueY;
    char Buffer[256];
    const char *found;

    found = TWN_FindToken(layout, g_strXo);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_xoDelim);
        sscanf(Buffer, g_strFormatInt_48, &valueX);
        centerX = rect->right / 2;
        x = (int)(valueX * g_uiScaleX - centerX);
    }
    else
    {
        x = centerX;
    }

    found = TWN_FindToken(layout, g_strYo);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_yoDelim);
        sscanf(Buffer, g_strFormatInt_49, &valueY);
        centerY = rect->bottom / 2;
        y = (int)(valueY * g_uiScaleY - centerY);
    }
    else
    {
        y = centerY;
    }

    found = TWN_FindToken(layout, g_strXl);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_xlDelim);
        sscanf(Buffer, g_strFormatInt_50, &valueX);
        x = (int)(valueX * g_uiScaleX);
    }

    found = TWN_FindToken(layout, g_strYl);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_ylDelim);
        sscanf(Buffer, g_strFormatInt_51, &valueY);
        y = (int)(valueY * g_uiScaleY);
    }

    found = TWN_FindToken(layout, g_strXr);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_xrDelim);
        sscanf(Buffer, g_strFormatInt_52, &valueX);
        x = (int)(valueX * g_uiScaleX - rect->right);
    }

    found = TWN_FindToken(layout, g_strYr);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_yrDelim);
        sscanf(Buffer, g_strFormatInt_53, &valueY);
        y = (int)(valueY * g_uiScaleY - rect->bottom);
        *xOut = x;
        *yOut = y;
        return y;
    }

    *xOut = x;
    *yOut = y;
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
    UI_FORMAT_BLOCK *formatDesc;

    if (!out)
        return 0;
    formatDesc = reinterpret_cast<UI_FORMAT_BLOCK *>(out);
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
        textRect.top = 0;
        textRect.left = 0;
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
    float scale;
    char fontName[256];
    char token[256];
    RECT rc;
    RECT imageRect;
    const char *layout;
    const char *found;
    const char *rest;
    CEdit *panel;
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
        rc.right = (LONG)(dxValue * scale);
    }

    found = TWN_FindToken(layout, g_strDy);
    if (found)
    {
        TWN_SplitToken(found, token, g_controlDyQuote);
        sscanf(token, g_strFormatInt_57, &dyValue);
        scale = scaleFlag ? g_uiScaleY : 1.0f;
        rc.bottom = (LONG)(dyValue * scale);
    }

    found = TWN_FindToken(layout, g_strRgb_2);
    if (found)
    {
        int red, green, blue;
        sscanf(found, g_strFormatInt3_6, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = TWN_FindToken(layout, g_strRgb1);
    if (found)
    {
        int red, green, blue;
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

    panel = r2d->CreateTextPanel(tag, &rc, g_townFont, fontName, fontSize, surface, (UI_NOTIFY)callback, (dword)owner);
    state = reinterpret_cast<UI_TEXT_PANEL_STATE *>(panel);
    state->shadowColor = (dword)color2;
    state->color = (dword)color;
    return (int)panel;
}

// 0x10003970
int __fastcall TWN_ParseFormatEx(const char *app, const char *key, int surface, void *out, int offsetX, int offsetY,
                                 int flags, int draw)
{
    int finalX;
    int finalY;
    const char *xToken = 0;
    const char *yToken = 0;
    int scaleFlag = 1;
    int rawX;
    int rawY;
    int width;
    int height;
    int dxValue;
    int dyValue;
    float scaleX;
    float scaleY;
    char Buffer[256];
    const char *layout;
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
        formatDesc->rect.top = 0;
        formatDesc->rect.left = 0;
        formatDesc->rect.right = width;
        formatDesc->rect.bottom = height;
    }

    found = TWN_FindToken(layout, g_strDx_2);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_formatDxQuote);
        sscanf(Buffer, g_strFormatInt_58, &dxValue);
        scaleX = scaleFlag ? g_uiScaleX : 1.0f;
        formatDesc->rect.right = (LONG)(dxValue * scaleX);
    }

    found = TWN_FindToken(layout, g_strDy_2);
    if (found)
    {
        TWN_SplitToken(found, Buffer, g_formatDyQuote);
        sscanf(Buffer, g_strFormatInt_59, &dyValue);
        scaleY = scaleFlag ? g_uiScaleY : 1.0f;
        formatDesc->rect.bottom = (LONG)(dyValue * scaleY);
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
        int red, green, blue;

        sscanf(found, g_strFormatInt3_8, &red, &green, &blue);
        formatDesc->color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = TWN_FindToken(layout, g_strRgbfont_2);
    if (found)
    {
        sscanf(found, g_strFormatInt3_9, &g_townFont->m_avgR, &g_townFont->m_avgG, &g_townFont->m_avgB);
        g_townFont->m_hasAvg = 1;
    }

    sscanf(xToken, g_strFormatInt_60, &rawX);
    sscanf(yToken, g_strFormatInt_61, &rawY);

    scaleX = scaleFlag ? g_uiScaleX : 1.0f;
    formatDesc->x = (int)((offsetX + rawX) * scaleX);
    scaleY = scaleFlag ? g_uiScaleY : 1.0f;
    formatDesc->y = (int)((offsetY + rawY) * scaleY);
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
        TWN_DrawText(g_townFont, formatDesc->fontName, formatDesc->fontSize, surface, formatDesc->x, formatDesc->y,
                     formatDesc->flags, flags, formatDesc->color, formatDesc->text);
    }

    g_townFont->m_hasAvg = 0;
    return 1;
}

// 0x10003E40
int __fastcall TWN_CreateButton(const char *app, const char *key, int surface, int id, int style, int widgetFlags,
                                int callback, int owner, void *slot, UI_2D *r2d)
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
    CButton *widget;
    UI_BUTTON_STATE *buttonState;
    UI_FORMAT_BLOCK *formatDesc;

    if (!slot)
        return 0;
    formatDesc = reinterpret_cast<UI_FORMAT_BLOCK *>(slot);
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
                ++surfaceSlot;
                suffix += 20;
            } while ((int)suffix < (int)(g_strButtonImageSuffixes[0] + sizeof(g_strButtonImageSuffixes)));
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
        if (strlen(formatDesc->head.button.caption) > 1)
            sprintf(Buffer, g_strFormatASA, formatDesc->head.button.caption);
        else
            sprintf(Buffer, g_strFormatStr_14, formatDesc->head.button.caption);
        g_townFont->MeasureText(fontName, fontSize, 0, Buffer, &width, &height);
        rc.top = 0;
        rc.left = 0;
        rc.right = width;
        rc.bottom = height;
        if (formatDesc->type >= 0)
        {
            g_api2d->GetSpriteRect(g_frameImages[formatDesc->type][4], &iconRect);
            rc.right += (int)((double)iconRect.right * 1.2);
            rc.bottom += (int)((double)iconRect.bottom * 1.2);
        }
    }

    style &= 0xFFF7FFFF;

    found = TWN_FindToken(layout, g_strDx_3);
    if (found)
    {
        sscanf(found, g_strFormatInt_63, &dxValue);
        rc.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : 1.0f));
    }

    found = TWN_FindToken(layout, g_strDy_3);
    if (found)
    {
        sscanf(found, g_strFormatInt_64, &dyValue);
        rc.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : 1.0f));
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

    rc.bottom = rc.bottom + 1;
    localRect.left = rc.left;
    localRect.top = rc.top;
    localRect.right = rc.right;
    localRect.bottom = rc.bottom;
    OffsetRect(&rc, formatDesc->x, formatDesc->y);

    for (count = 0; count < 4; ++count)
    {
        if (!strlen(fileName))
        {
            stateSurface = TWN_CreateSurface(&localRect);
            formatDesc->surfaces[count] = (dword)stateSurface;
            TWN_BlitRects(stateSurface, surface, &localRect, &rc, 0);
        }
        if (strlen(formatDesc->head.button.caption))
        {
            TWN_DrawText(g_townFont, fontName, fontSize, (int)formatDesc->surfaces[count],
                         (int)((localRect.right - localRect.left) / 2),
                         (int)((localRect.bottom - localRect.top) / 2 + 1), 5, 0, colors[count],
                         formatDesc->head.button.caption);
        }
        if (formatDesc->type >= 0)
        {
            TWN_FillRect((int)formatDesc->surfaces[count], formatDesc->type, localRect.left, localRect.top,
                         localRect.right, localRect.bottom, 0);
        }
    }

    widget = r2d->CreateButton(id, &rc, style, widgetFlags, (UI_NOTIFY)callback, (dword)owner);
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
int __fastcall TWN_DrawTextBlock(CEdit *panel, UI_DIALOG_WINDOW *window)
{
    int fontId;
    int lineCount;
    int minLines;
    int result;
    int top;
    int lineIndex;
    int centerY;
    int singleWord;
    int wordCount;
    int wordIndex;
    int lastIndex;
    int wordLength;
    int lineY;
    int x;
    float offset;
    float spacing;
    char word[1024];
    char destination[1024];
    int wordLengths[256];
    const char *wordStarts[256];
    int wordWidths[256];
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
    centerY = (panel->m_rect.bottom - minLines * panel->m_lineHeight - top) >> 1;
    lineIndex = panel->m_topLine;

    if (lineIndex < lineIndex + result)
    {
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                line = &panel->m_lines[lineIndex];
                strncpy(destination, line->start, line->count);
                destination[line->count] = 0;

                singleWord = 0;
                lastIndex = panel->m_lineCount - 1;
                if (lineIndex < lastIndex)
                {
                    if (panel->m_lines[lineIndex + 1].count <= 1)
                        singleWord = 1;
                }

                if (lineIndex == lastIndex || singleWord)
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
                    offset = 0.0f;
                    wordCount = 0;
                    cursor = destination;
                    if (strlen(destination))
                    {
                        do
                        {
                            wordStarts[wordCount] = cursor;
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
                                wordLengths[wordCount] = (int)strlen(word);
                                int *width = &wordWidths[wordCount];
                                g_townFont->MeasureFont(fontId, word, width, 0);
                                ++wordCount;
                                offset += (float)*width;
                            }
                        } while (strlen(scan));
                    }

                    spacing = 0.0f;
                    if (wordCount > 1)
                    {
                        spacing = ((float)(panel->m_rect.right - panel->m_rect.left) - offset - (float)wordCount)
                                  / (float)(wordCount - 1);
                    }

                    offset = 0.0f;
                    for (wordIndex = 0; wordIndex < wordCount; ++wordIndex)
                    {
                        wordLength = wordLengths[wordIndex];
                        strncpy(word, wordStarts[wordIndex], wordLength);
                        word[wordLength] = 0;
                        lineY = top + centerY + panel->m_lineHeight * (lineIndex - panel->m_topLine);
                        x = (int)((double)panel->m_rect.left + (double)offset);
                        TWN_DrawText(g_townFont, panel->m_fontName, panel->m_fontSize, (int)window->m_screenSurface, x,
                                     lineY, 0, 1, panel->m_color, g_strFormatStr_16, word);
                        offset = (float)wordWidths[wordIndex] + spacing + offset;
                    }
                }
            }
            ++lineIndex;
            result = panel->m_topLine + panel->m_visibleLines;
        } while (lineIndex < result);
    }
    return result;
}

// 0x1000A420
int __fastcall TWN_CreateTextBox(const char *app, const char *key, void *surface, UI_2D *r2d, int id, void *desc,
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
    int height;
    RECT rectA;
    RECT rectB;
    RECT box;
    RECT rc1;
    RECT rc2;

    CScrollBar *edit;
    UI_EDITBOX_LAYOUT *layout;

    layout = reinterpret_cast<UI_EDITBOX_LAYOUT *>(desc);
    sscanf(g_townPath->GetKey(app, key), g_strFormatInt8, &selector, &xCoord, &yCoord, &bottomCoord);
    g_api2d->GetSpriteRect(g_scrollUpNormal, &rectA);
    g_api2d->GetSpriteRect(g_scrollDownNormal, &rectB);

    float offset;
    if (selector == -2)
        offset = -2.0f;
    else
        offset = (float)rectA.right - 2.0f;

    xPos = (int)(xCoord * g_uiScaleX - offset);
    layout->xPos = xPos;
    yPos = (int)(yCoord * g_uiScaleY);
    layout->yPos = yPos;
    layout->xPos2 = xPos;
    bottom = (int)(bottomCoord * g_uiScaleY - 0.6f - rectB.bottom);
    layout->bottom = bottom;
    layout->xPos3 = xPos;
    top = layout->yPos + rectA.bottom + 1;
    layout->top = top;
    height = bottom - top;
    layout->height = height;

    box.left = xPos;
    box.top = top;
    box.right = xPos + rectA.right;
    box.bottom = top + height;

    edit = r2d->CreateEditBox(id, &box, 10, (UI_NOTIFY)callback, (dword)owner);

    rc1 = rectA;
    OffsetRect(&rc1, layout->xPos, layout->yPos);
    rc2 = rectB;
    OffsetRect(&rc2, layout->xPos2, layout->bottom);
    r2d->AttachEditBoxButtons(edit, &rc1, &rc2, 0, 7);

    if (selector == -1)
    {
        RECT decorRect1;
        RECT decorRect2;
        RECT decorRect3;
        g_api2d->GetSpriteRect(g_decorImages[1][4], &decorRect1);
        g_api2d->GetSpriteRect(g_decorImages[1][5], &decorRect2);
        g_api2d->GetSpriteRect(g_decorImages[1][6], &decorRect3);
    }
    if (selector == -2)
    {
        RECT decorRect1;
        RECT decorRect2;
        RECT decorRect3;
        g_api2d->GetSpriteRect(g_decorImages[2][4], &decorRect1);
        g_api2d->GetSpriteRect(g_decorImages[2][5], &decorRect2);
        g_api2d->GetSpriteRect(g_decorImages[2][6], &decorRect3);
    }
    if (selector >= 0)
    {
        TWN_FillRect((int)surface, 2, rc1.left - 7, rc1.top - 7, rc2.right + 7, rc2.bottom + 7, 0);
    }
    return (int)edit;
}
