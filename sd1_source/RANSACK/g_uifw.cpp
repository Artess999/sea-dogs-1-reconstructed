#include "RANSACK_uifw.h"
#include "ui_types.h"
#include "RANSACK_win.h"

// Suffix rows used by 0x10003E40; reference layout is four 20-byte records
// starting at g_strButtonSuffixNormal (0x100181C0) and ending at 0x10018210.
char RansackButtonSuffixes[4][20] = {"-nor", "-hi", "-down", "-dis"};

struct RANSACK_WORD_BUFFER
{
    int lengths[256];         // +0x000 Count[0..255]
    const char *starts[256];  // +0x400 Count[256..511]
    int widths[256];          // +0x800 Count[512..767]
};

// 0x10002FB0
int __fastcall RansackLayoutPositions(const char *layout, RECT *rect, int *xOut, int *yOut)
{
    int x;
    int y;
    int center;
    int valueX;
    int valueY;
    char Buffer[256];
    const char *found;

    found = RansackFindToken(layout, g_strXo);
    if (found)
    {
        RansackSplitToken(found, Buffer, g_strComma);
        sscanf(Buffer, g_strFormatInt, &valueX);
        center = rect->right / 2;
        x = (int)((double)valueX * g_uiScaleX - (double)center);
    }
    else
    {
        x = center;
    }

    found = RansackFindToken(layout, g_strYo);
    if (found)
    {
        RansackSplitToken(found, Buffer, g_strComma_2);
        sscanf(Buffer, g_strFormatInt_2, &valueY);
        center = rect->bottom / 2;
        y = (int)((double)valueY * g_uiScaleY - (double)center);
    }
    else
    {
        y = center;
    }

    found = RansackFindToken(layout, g_strXl);
    if (found)
    {
        RansackSplitToken(found, Buffer, g_strComma_3);
        sscanf(Buffer, g_strFormatInt_3, &valueX);
        x = (int)((double)valueX * g_uiScaleX);
    }

    found = RansackFindToken(layout, g_strYl);
    if (found)
    {
        RansackSplitToken(found, Buffer, g_strComma_4);
        sscanf(Buffer, g_strFormatInt_4, &valueY);
        y = (int)((double)valueY * g_uiScaleY);
    }

    found = RansackFindToken(layout, g_strXr);
    if (found)
    {
        RansackSplitToken(found, Buffer, g_strComma_5);
        sscanf(Buffer, g_strFormatInt_5, &valueX);
        x = (int)((double)valueX * g_uiScaleX - rect->right);
    }

    found = RansackFindToken(layout, g_strYr);
    if (found)
    {
        RansackSplitToken(found, Buffer, g_strComma_6);
        sscanf(Buffer, g_strFormatInt_6, &valueY);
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
int __fastcall RansackParseFormat(const char *app, const char *key, int surface, void *out)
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
    RANSACK_UI_FORMAT *formatDesc;

    if (!out)
        return 0;
    formatDesc = reinterpret_cast<RANSACK_UI_FORMAT *>(out);
    memset(formatDesc, 0, 0x1D0);
    formatDesc->surfaces[0] = (dword)-1234;

    layout = g_ransackPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = RansackFindToken(layout, g_strFont);
    if (found)
    {
        rest = RansackSplitToken(found, fontName, g_strComma_7);
        sscanf(rest, g_strFormatInt2, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = RansackFindToken(layout, g_strFile);
    if (found)
    {
        RansackSplitToken(found, fileName, g_strQuote);
        image = RansackLoadImage(fileName, g_pathPrefix);
        formatDesc->surfaces[0] = (dword)image;
        g_api2d->GetSpriteRect((dword)image, &imageRect);
        hasImage = 1;
    }

    found = RansackFindToken(layout, g_strRgb);
    if (found)
    {
        sscanf(found, g_strFormatInt3, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, g_strTxt);
    if (found)
    {
        RansackSplitToken(found, formatDesc->head.text, g_strQuote_2);
        g_ransackFont->MeasureText(fontName, fontSize, 0, formatDesc->head.text, &width, &height);
        textRect.left = 0;
        textRect.top = 0;
        textRect.right = width;
        textRect.bottom = height;
    }

    found = RansackFindToken(layout, g_strRun);
    if (found)
    {
        RansackSplitToken(found, formatDesc->run, g_strQuote_3);
        _strlwr(formatDesc->run);
    }

    found = RansackFindToken(layout, g_strRgbfont);
    if (found)
    {
        sscanf(found, g_strFormatInt3_2, &red, &green, &blue);
        g_ransackFont->m_hasAvg = 1;
        g_ransackFont->m_avgR = red;
        g_ransackFont->m_avgG = green;
        g_ransackFont->m_avgB = blue;
    }

    if (hasImage)
    {
        if (surface >= 0)
        {
            rc = imageRect;
            RansackLayoutPositions(layout, &rc, &formatDesc->x, &formatDesc->y);
            OffsetRect(&rc, formatDesc->x, formatDesc->y);
            RansackBlitRect(surface, (int)formatDesc->surfaces[0], &rc, 1);
        }
    }
    else if (!strlen(formatDesc->head.text))
    {
        return 1;
    }

    rc = textRect;
    RansackLayoutPositions(layout, &rc, &formatDesc->x, &formatDesc->y);
    oldSurface = formatDesc->surfaces[0];
    if (strlen(formatDesc->head.text))
    {
        newSurface = RansackCreateSurface(&rc);
        formatDesc->surfaces[0] = (dword)newSurface;
        if (hasImage)
            RansackBlitImage(newSurface, (int)oldSurface, 0, 0, 0);
    }
    OffsetRect(&rc, formatDesc->x, formatDesc->y);

    RansackDrawText(g_ransackFont, fontName, fontSize, (int)formatDesc->surfaces[0], 0, 0, 0, 0, color,
                    formatDesc->head.text);
    if (surface >= 0)
    {
        RansackDrawText(g_ransackFont, fontName, fontSize, surface, formatDesc->x, formatDesc->y, 0, 0, color,
                        formatDesc->head.text);
    }

    g_ransackFont->m_hasAvg = 0;
    return 1;
}

// 0x100035F0
int __fastcall RansackCreateText(const char *app, const char *key, int surface, int tag, int callback, int owner,
                                 Ransack2D *r2d)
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
    RansackTextPanel *panel;
    UI_TEXT_PANEL_STATE *state;

    layout = g_ransackPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = RansackFindToken(layout, g_strFont_2);
    if (found)
    {
        rest = RansackSplitToken(found, fontName, g_strComma_8);
        sscanf(rest, g_strFormatInt2_2, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = RansackFindToken(layout, g_strType);
    if (found)
    {
        RansackSplitToken(found, token, g_strComma_9);
        sscanf(token, g_strFormatInt_7, &type);
    }

    found = RansackFindToken(layout, g_strShadow);
    if (found)
    {
        RansackSplitToken(found, token, g_strComma_10);
        sscanf(token, g_strFormatInt_8, &shadow);
    }

    found = RansackFindToken(layout, g_strDx);
    if (found)
    {
        RansackSplitToken(found, token, g_strQuote_4);
        sscanf(token, g_strFormatInt_9, &dxValue);
        scale = scaleFlag ? g_uiScaleX : 1.0f;
        rc.right = (LONG)((double)dxValue * scale);
    }

    found = RansackFindToken(layout, g_strDy);
    if (found)
    {
        RansackSplitToken(found, token, g_strQuote_5);
        sscanf(token, g_strFormatInt_10, &dyValue);
        scale = scaleFlag ? g_uiScaleY : 1.0f;
        rc.bottom = (LONG)((double)dyValue * scale);
    }

    found = RansackFindToken(layout, g_strRgb_2);
    if (found)
    {
        sscanf(found, g_strFormatInt3_3, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, g_strRgb1);
    if (found)
    {
        sscanf(found, g_strFormatInt3_4, &red, &green, &blue);
        color2 = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    rc.left = 0;
    rc.top = 0;
    RansackLayoutPositions(layout, &rc, &xOffset, &yOffset);
    OffsetRect(&rc, xOffset, yOffset);

    if (type >= 0)
    {
        g_api2d->GetSpriteRect(g_typeImages[8 * type], &imageRect);
        RansackFillRect(surface, type, rc.left - imageRect.right, rc.top - imageRect.bottom, rc.right + imageRect.right,
                        rc.bottom + imageRect.bottom, 0);
    }

    if (shadow)
        RansackBlitRect(surface, (int)g_shadowImage, &rc, 1);

    panel = r2d->CreateTextPanel(tag, &rc, g_ransackFont, fontName, fontSize, surface, callback, owner);
    state = reinterpret_cast<UI_TEXT_PANEL_STATE *>(panel);
    state->shadowColor = (dword)color2;
    state->color = (dword)color;
    return (int)panel;
}

// 0x10003970
int __fastcall RansackParseFormatEx(const char *app, const char *key, int surface, void *out, int offsetX, int offsetY,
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

    layout = g_ransackPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = RansackFindToken(layout, g_strFont_3);
    if (found)
    {
        rest = RansackSplitToken(found, formatDesc->fontName, g_strComma_11);
        sscanf(rest, g_strFormatInt2_3, &formatDesc->fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            formatDesc->fontSize = (int)((double)formatDesc->fontSize / (g_uiScaleX + 0.1f));
    }

    found = RansackFindToken(layout, g_strTxt_2);
    if (found)
    {
        RansackSplitToken(found, formatDesc->text, g_strQuote_6);
        g_ransackFont->MeasureText(formatDesc->fontName, formatDesc->fontSize, flags, formatDesc->text, &width,
                                   &height);
        formatDesc->rect.left = 0;
        formatDesc->rect.top = 0;
        formatDesc->rect.right = width;
        formatDesc->rect.bottom = height;
    }

    found = RansackFindToken(layout, g_strDx_2);
    if (found)
    {
        RansackSplitToken(found, Buffer, g_strQuote_7);
        sscanf(Buffer, g_strFormatInt_11, &dxValue);
        scaleX = scaleFlag ? g_uiScaleX : 1.0f;
        formatDesc->rect.right = (LONG)((double)dxValue * scaleX);
    }

    found = RansackFindToken(layout, g_strDy_2);
    if (found)
    {
        RansackSplitToken(found, Buffer, g_strQuote_8);
        sscanf(Buffer, g_strFormatInt_12, &dyValue);
        scaleY = scaleFlag ? g_uiScaleY : 1.0f;
        formatDesc->rect.bottom = (LONG)((double)dyValue * scaleY);
    }

    found = RansackFindToken(layout, g_strXo_2);
    if (found)
    {
        xToken = found;
        formatDesc->flags |= 1;
    }
    found = RansackFindToken(layout, g_strYo_2);
    if (found)
    {
        yToken = found;
        formatDesc->flags |= 4;
    }
    found = RansackFindToken(layout, g_strXl_2);
    if (found)
        xToken = found;
    found = RansackFindToken(layout, g_strYl_2);
    if (found)
        yToken = found;
    found = RansackFindToken(layout, g_strXr_2);
    if (found)
    {
        xToken = found;
        formatDesc->flags |= 2;
    }
    found = RansackFindToken(layout, g_strYr_2);
    if (found)
    {
        yToken = found;
        formatDesc->flags |= 8;
    }

    found = RansackFindToken(layout, g_strRgb_3);
    if (found)
    {
        sscanf(found, g_strFormatInt3_5, &red, &green, &blue);
        formatDesc->color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, g_strRgbfont_2);
    if (found)
    {
        sscanf(found, g_strFormatInt3_6, &red, &green, &blue);
        g_ransackFont->m_hasAvg = 1;
        g_ransackFont->m_avgR = red;
        g_ransackFont->m_avgG = green;
        g_ransackFont->m_avgB = blue;
    }

    sscanf(xToken, g_strFormatInt_13, &rawX);
    sscanf(yToken, g_strFormatInt_14, &rawY);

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
        RansackDrawText(g_ransackFont, formatDesc->fontName, formatDesc->fontSize, surface, formatDesc->x,
                        formatDesc->y, formatDesc->flags, flags, formatDesc->color, formatDesc->text);
    }

    g_ransackFont->m_hasAvg = 0;
    return 1;
}

// 0x10003E40
int __fastcall RansackCreateButton(const char *app, const char *key, int surface, int id, int style, int widgetFlags,
                                   int callback, int owner, void *slot, Ransack2D *r2d)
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
    RansackButton *widget;
    UI_BUTTON_STATE *buttonState;
    RANSACK_UI_FORMAT *formatDesc;

    if (!slot)
        return 0;
    formatDesc = reinterpret_cast<RANSACK_UI_FORMAT *>(slot);
    copyCaption2 = style & 0x80000;
    if (copyCaption2)
        strcpy(savedCaption, formatDesc->head.button.caption2);
    memset(formatDesc, 0, 0x1D0);

    fileName[0] = 0;
    colors[0] = 48639;
    colors[1] = 0xFFFFFF;
    colors[2] = 33510;
    colors[3] = 25780;

    layout = g_ransackPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;
    formatDesc->type = -1;

    found = RansackFindToken(layout, g_strFont_4);
    if (found)
    {
        rest = RansackSplitToken(found, fontName, g_strComma_12);
        sscanf(rest, g_strFormatInt2_4, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = RansackFindToken(layout, g_strFile_2);
    if (found)
    {
        RansackSplitToken(found, fileName, g_strQuote_9);
        if (strlen(fileName))
        {
            suffix = RansackButtonSuffixes[0];
            surfaceSlot = &formatDesc->surfaces[0];
            do
            {
                sprintf(Buffer, ::g_strFormatStrStrTga, fileName, suffix);
                image = RansackLoadImage(Buffer, g_pathPrefix);
                if (image >= 0)
                {
                    g_api2d->GetSpriteRect((dword)image, &imageRect);
                    stateSurface = RansackCreateSurface(&imageRect);
                    *surfaceSlot = (dword)stateSurface;
                    RansackBlitImage(stateSurface, image, 0, 0, 0);
                }
                suffix += 20;
                ++surfaceSlot;
            } while (suffix < RansackButtonSuffixes[0] + sizeof(RansackButtonSuffixes));
            g_api2d->GetSpriteRect(formatDesc->surfaces[0], &imageRect);
        }
    }

    found = RansackFindToken(layout, g_strType_2);
    if (found)
    {
        RansackSplitToken(found, Buffer, g_strComma_13);
        sscanf(Buffer, g_strFormatInt_15, &formatDesc->type);
    }

    found = RansackFindToken(layout, g_strTxt1);
    if (found)
        RansackSplitToken(found, formatDesc->head.button.caption2, g_strQuote_10);

    found = RansackFindToken(layout, g_strTxt_3);
    if (found)
    {
        RansackSplitToken(found, formatDesc->head.button.caption, g_strQuote_11);
        if (copyCaption2)
            strcpy(formatDesc->head.button.caption, savedCaption);
        if (strlen(formatDesc->head.button.caption) <= 1)
            sprintf(Buffer, g_strFormatStr_2, formatDesc->head.button.caption);
        else
            sprintf(Buffer, g_strFormatASA, formatDesc->head.button.caption);
        g_ransackFont->MeasureText(fontName, fontSize, 0, Buffer, &width, &height);
        rc.left = 0;
        rc.top = 0;
        rc.right = width;
        rc.bottom = height;
        if (formatDesc->type >= 0)
        {
            g_api2d->GetSpriteRect(g_typeImages[8 * formatDesc->type], &iconRect);
            rc.right += (int)((double)iconRect.right * 1.2);
            rc.bottom += (int)((double)iconRect.bottom * 1.2);
        }
    }

    styleFlags = style & 0xFFF7FFFF;

    found = RansackFindToken(layout, g_strDx_3);
    if (found)
    {
        sscanf(found, g_strFormatInt_16, &dxValue);
        rc.right = (LONG)((double)dxValue * (scaleFlag ? g_uiScaleX : 1.0f));
    }

    found = RansackFindToken(layout, g_strDy_3);
    if (found)
    {
        sscanf(found, g_strFormatInt_17, &dyValue);
        rc.bottom = (LONG)((double)dyValue * (scaleFlag ? g_uiScaleY : 1.0f));
    }

    found = RansackFindToken(layout, g_strRun_2);
    if (found)
        RansackSplitToken(found, formatDesc->run, g_strQuote_12);

    found = RansackFindToken(layout, g_strRgbn);
    if (found)
    {
        sscanf(found, g_strFormatInt3_7, &red, &green, &blue);
        colors[0] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, g_strRgba);
    if (found)
    {
        sscanf(found, g_strFormatInt3_8, &red, &green, &blue);
        colors[1] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, g_strRgbd);
    if (found)
    {
        sscanf(found, g_strFormatInt3_9, &red, &green, &blue);
        colors[2] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, g_strRgbi);
    if (found)
    {
        sscanf(found, g_strFormatInt3_10, &red, &green, &blue);
        colors[3] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, g_strRgbfont_3);
    if (found)
    {
        sscanf(found, g_strFormatInt3_11, &red, &green, &blue);
        g_ransackFont->m_hasAvg = 1;
        g_ransackFont->m_avgR = red;
        g_ransackFont->m_avgG = green;
        g_ransackFont->m_avgB = blue;
    }

    if (strlen(fileName))
        rc = imageRect;
    RansackLayoutPositions(layout, &rc, &formatDesc->x, &formatDesc->y);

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
            stateSurface = RansackCreateSurface(&localRect);
            *surfacePtr = (dword)stateSurface;
            RansackBlitRects(stateSurface, surface, &localRect, &rc, 0);
        }
        if (strlen(formatDesc->head.button.caption))
        {
            RansackDrawText(
                g_ransackFont, fontName, fontSize, (int)*surfacePtr, (int)((localRect.right - localRect.left) / 2),
                (int)((localRect.bottom - localRect.top) / 2 + 1), 5, 0, *colorPtr, formatDesc->head.button.caption);
        }
        if (formatDesc->type >= 0)
        {
            RansackFillRect((int)*surfacePtr, formatDesc->type, localRect.left, localRect.top, localRect.right,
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

    g_ransackFont->m_hasAvg = 0;
    return 1;
}

// 0x10004610
int __fastcall RansackDrawTextBlock(RansackTextPanel *panel, RansackWindow *window)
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
    RANSACK_WORD_BUFFER words;
    const char *scan;
    const char *cursor;
    char ch;
    char *out;
    TEXT_LINE *line;

    window->m_redraw = 1;
    RansackBlitScaled((int)window->m_screenSurface, (int)window->m_backgroundSurface, &panel->m_rect, 0, 0, 0);

    fontId = g_ransackFont->GetFont(panel->m_fontName, panel->m_fontSize);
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
                    RansackDrawText(g_ransackFont, panel->m_fontName, panel->m_fontSize, (int)window->m_screenSurface,
                                    panel->m_rect.left, lineY, 0, 1, panel->m_color, g_strFormatStr_3, destination);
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
                                g_ransackFont->MeasureFont(fontId, word, &words.widths[wordCount], 0);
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
                        RansackDrawText(g_ransackFont, panel->m_fontName, panel->m_fontSize,
                                        (int)window->m_screenSurface, x, lineY, 0, 1, panel->m_color, g_strFormatStr_4,
                                        word);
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
int __fastcall RansackCreateTextBox(const char *app, const char *key, void *surface, Ransack2D *r2d, int id, void *desc,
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
    float offset;
    RECT rectA;
    RECT rectB;
    RECT box;
    RECT rc1;
    RECT rc2;
    RECT decorRectA;
    RECT decorRectB;
    RECT decorRectC;
    const char *text;
    RansackEditBox *edit;
    UI_EDITBOX_LAYOUT *layout;

    layout = reinterpret_cast<UI_EDITBOX_LAYOUT *>(desc);
    text = g_ransackPath->GetKey(app, key);
    sscanf(text, g_strFormatInt4_2, &selector, &xCoord, &yCoord, &bottomCoord);
    g_api2d->GetSpriteRect(g_scrollUpNormal, &rectA);
    g_api2d->GetSpriteRect(g_scrollDownNormal, &rectB);

    if (selector == -2)
        offset = -0.6f;
    else
        offset = rectA.right + 0.6f;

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
        g_api2d->GetSpriteRect(g_decorImageUp, &decorRectA);
        g_api2d->GetSpriteRect(g_decorImageDown, &decorRectB);
        g_api2d->GetSpriteRect(g_decorImageVLine, &decorRectC);
    }
    if (selector == -2)
    {
        g_api2d->GetSpriteRect(g_decorImageUp2, &decorRectC);
        g_api2d->GetSpriteRect(g_decorImageDown2, &decorRectB);
        g_api2d->GetSpriteRect(g_decorImageVLine2, &decorRectA);
    }
    if (selector >= 0)
    {
        RansackFillRect((int)surface, 2, rc1.left - 7, rc1.top - 7, rc2.right + 7, rc2.bottom + 7, 0);
    }
    return (int)edit;
}
