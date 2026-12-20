#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "STATUS.h"

// 0x100049D0
int __fastcall STATUS_GetIniRect(const char *app, const char *key, int flags, int dx, int dy, int surface, RECT *out)
{
    const char *value = lpFileName->GetString(app, key);
    if (strlen(value))
    {
        int vals[5];
        sscanf(value, aDDDDD_0, &vals[0], &vals[1], &vals[2], &vals[3], &vals[4]);
        int x1 = vals[1] + dx;
        int y1 = vals[3] + dx;
        int x2 = vals[2] + dy;
        int y2 = vals[4] + dy;
        if (out)
        {
            out->left = (int)((double)x1 * g_scaleXBase);
            out->top = (int)((double)x2 * g_scaleYBase);
            out->right = (int)((double)y1 * g_scaleXBase);
            out->bottom = (int)((double)y2 * g_scaleYBase);
        }
    }
    return 0;
}

// 0x100052B0
void __fastcall STATUS_ParseRect(const char *value, RECT *rect, int *outX, int *outY)
{
    int coordY = 0;
    int centerOffset = 0;
    int coordX = 0;
    int resultX = 0;
    int resultY = 0;
    char buffer[256];
    const char *mark;

    mark = FindMarker(value, aXo);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_xoDelim);
        sscanf(buffer, aD_25, &coordX);
        centerOffset = rect->right / 2;
        resultX = (int)((double)coordX * g_scaleXBase - (double)centerOffset);
    }
    else
    {
        resultX = centerOffset;
    }
    mark = FindMarker(value, aYo);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_yoDelim);
        sscanf(buffer, aD_26, &coordY);
        centerOffset = rect->bottom / 2;
        resultY = (int)((double)coordY * g_scaleYBase - (double)centerOffset);
    }
    else
    {
        resultY = centerOffset;
    }
    mark = FindMarker(value, aXl);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_xlDelim);
        sscanf(buffer, aD_27, &coordX);
        resultX = (int)((double)coordX * g_scaleXBase);
    }
    mark = FindMarker(value, aYl);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_ylDelim);
        sscanf(buffer, aD_28, &coordY);
        resultY = (int)((double)coordY * g_scaleYBase);
    }
    mark = FindMarker(value, aXr);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_xrDelim);
        sscanf(buffer, aD_29, &coordX);
        resultX = (int)((double)coordX * g_scaleXBase - (double)rect->right);
    }
    mark = FindMarker(value, aYr);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_yrDelim);
        sscanf(buffer, aD_30, &coordY);
        resultY = (int)((double)coordY * g_scaleYBase - (double)rect->bottom);
    }
    *outX = resultX;
    *outY = resultY;
}

// 0x100054E0
int __fastcall STATUS_CreateText(const char *app, const char *key, int surface, STATUS_ITEM_DESC *desc)
{
    int fontSize = 0;
    int hasImage = 0;
    int alreadyScaled = 1;
    int color = 40191;
    int red, green, blue;
    int textWidth = 0;
    int textHeight = 0;
    RECT workRect;
    RECT textRect;
    RECT imageRect;
    char fontName[256];
    char token[256];
    const char *value;
    const char *mark;

    if (!desc)
        return 0;
    memset(desc, 0, 0x1D0);
    desc->m_type = -1;
    desc->m_surfaces[0] = (int)0xFFFFFB2E;
    value = lpFileName->GetString(app, key);
    if (!strlen(value))
        return 0;

    mark = FindMarker(value, aFont);
    if (mark)
    {
        const char *rest = STATUS_CutToken(mark, fontName, g_textFontDelim);
        sscanf(rest, aDD_0, &fontSize, &alreadyScaled);
        if (!alreadyScaled && g_scaleXBase != 0.0f)
            fontSize = (int)((double)fontSize / ((double)g_scaleXBase + 0.1));
    }
    mark = FindMarker(value, aFile);
    if (mark)
    {
        STATUS_CutToken(mark, token, g_textFileQuote);
        int handle = LoadCachedImage(token, ReturnedString);
        desc->m_surfaces[0] = handle;
        g_api2d->v07(handle, &imageRect);
        hasImage = 1;
    }
    mark = FindMarker(value, aRgb);
    if (mark)
    {
        sscanf(mark, aDDD_2, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(value, aTxt);
    if (mark)
    {
        STATUS_CutToken(mark, desc->m_text, g_textTextQuote);
        ArgList->Measure(fontName, fontSize, 0, desc->m_text, &textWidth, &textHeight);
        textRect.left = 0;
        textRect.top = 0;
        textRect.right = textWidth;
        textRect.bottom = textHeight;
    }
    mark = FindMarker(value, aRun);
    if (mark)
    {
        STATUS_CutToken(mark, desc->m_fontName, g_textRunQuote);
        _strlwr(desc->m_fontName);
    }
    mark = FindMarker(value, aRgbfont);
    if (mark)
    {
        sscanf(mark, aDDD_3, &red, &green, &blue);
        ArgList->m_hasAvg = 1;
        ArgList->m_avgR = red;
        ArgList->m_avgG = green;
        ArgList->m_avgB = blue;
    }
    if (hasImage)
    {
        if (surface >= 0)
        {
            workRect = imageRect;
            STATUS_ParseRect(value, &workRect, &desc->m_dx, &desc->m_dy);
            OffsetRect(&workRect, desc->m_dx, desc->m_dy);
            BlitImageRect(surface, desc->m_surfaces[0], &workRect, 1);
        }
    }
    else if (!strlen(desc->m_text))
    {
        return 1;
    }

    workRect = textRect;
    STATUS_ParseRect(value, &workRect, &desc->m_dx, &desc->m_dy);
    value = (const char *)desc->m_surfaces[0];
    if (strlen(desc->m_text))
    {
        int oldSurface = desc->m_surfaces[0];
        int newSurface = CreateSurface(&workRect);
        desc->m_surfaces[0] = newSurface;
        if (hasImage)
            BlitImageAuto(newSurface, oldSurface, 0, 0, 0);
    }
    OffsetRect(&workRect, desc->m_dx, desc->m_dy);
    STATUS_DrawText(ArgList, fontName, fontSize, desc->m_surfaces[0], 0, 0, 0, 0, color, desc->m_text);
    if (surface >= 0)
        STATUS_DrawText(ArgList, fontName, fontSize, surface, desc->m_dx, desc->m_dy, 0, 0, color, desc->m_text);
    ArgList->m_hasAvg = 0;
    return 1;
}

// 0x100058F0
CEdit *__fastcall STATUS_CreateEdit(const char *app, const char *key, int surface, int id, int callback, void *thisArg,
                                    STATUS_UI_WRAPPER *wrapper)
{
    int textColor = 13565951;
    int altColor = 13565951;
    int alreadyScaled = 1;
    int typeIndex = -1;
    int hasShadow = 1;
    int fontSize = 0;
    int red, green, blue;
    int dxValue = 0;
    int dyValue = 0;
    RECT rc;
    RECT typeRect;
    char token[256];
    char fontName[256];
    const char *value;
    const char *mark;
    int offsetX = 0;
    int offsetY = 0;

    value = lpFileName->GetString(app, key);
    if (!strlen(value))
        return 0;

    mark = FindMarker(value, aFont_0);
    if (mark)
    {
        const char *rest = STATUS_CutToken(mark, fontName, g_editFontDelim);
        sscanf(rest, aDD_1, &fontSize, &alreadyScaled);
        if (!alreadyScaled && g_scaleXBase != 0.0f)
            fontSize = (int)((double)fontSize / ((double)g_scaleXBase + 0.1));
    }
    mark = FindMarker(value, aType_1);
    if (mark)
    {
        STATUS_CutToken(mark, token, g_editTypeDelim);
        sscanf(token, aD_31, &typeIndex);
    }
    mark = FindMarker(value, aShadow);
    if (mark)
    {
        STATUS_CutToken(mark, token, g_editShadowDelim);
        sscanf(token, aD_32, &hasShadow);
    }
    rc.left = 0;
    rc.top = 0;
    rc.right = 0;
    rc.bottom = 0;
    mark = FindMarker(value, aDx);
    if (mark)
    {
        STATUS_CutToken(mark, token, g_editDxQuote);
        sscanf(token, aD_33, &dxValue);
        rc.right = (int)((double)dxValue * (alreadyScaled ? g_scaleXBase : 1.0));
    }
    mark = FindMarker(value, aDy);
    if (mark)
    {
        STATUS_CutToken(mark, token, g_editDyQuote);
        sscanf(token, aD_34, &dyValue);
        rc.bottom = (int)((double)dyValue * (alreadyScaled ? g_scaleYBase : 1.0));
    }
    mark = FindMarker(value, aRgb_0);
    if (mark)
    {
        sscanf(mark, aDDD_4, &red, &green, &blue);
        textColor = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(value, aRgb1);
    if (mark)
    {
        sscanf(mark, aDDD_5, &blue, &green, &red);
        altColor = (blue & 0xFF) | ((green & 0xFF) << 8) | ((red & 0xFF) << 16);
    }
    STATUS_ParseRect(value, &rc, &offsetX, &offsetY);
    OffsetRect(&rc, offsetX, offsetY);
    if (typeIndex >= 0)
        g_api2d->v07(g_typeImages[typeIndex * 8], &typeRect);
    if (hasShadow)
        BlitImageRect(surface, g_textureTrans, &rc, 1);
    CEdit *edit = wrapper->CreateEdit(id, &rc, ArgList, fontName, fontSize, surface, callback, (int)thisArg);
    edit->m_color = textColor;
    edit->m_48 = altColor;
    return edit;
}

// 0x10005C40
int __fastcall STATUS_CreateLabel(const char *app, const char *key, int surface, STATUS_LABEL_DESC *desc, int baseX,
                                  int baseY, int textFlags, int drawNow)
{
    int alreadyScaled = 1;
    int red, green, dyValue, dxValue, textWidth, markerX, textHeight, markerY, blue;
    char token[256];
    const char *value;
    const char *mark;
    int xMarker = 0;
    int yMarker = 0;

    if (!desc)
        return 0;
    memset(desc, 0, 0x174);
    desc->m_color = 6541055;  // 0x63CEFF
    value = lpFileName->GetString(app, key);
    if (!strlen(value))
        return 0;

    mark = FindMarker(value, aFont_1);
    if (mark)
    {
        const char *rest = STATUS_CutToken(mark, desc->m_fontName, g_labelFontDelim);
        sscanf(rest, aDD_2, &desc->m_fontSize, &alreadyScaled);
        if (!alreadyScaled && g_scaleXBase != 0.0f)
            desc->m_fontSize = (int)((double)desc->m_fontSize / ((double)g_scaleXBase + 0.1));
    }
    mark = FindMarker(value, aTxt_0);
    if (mark)
    {
        STATUS_CutToken(mark, desc->m_text, g_labelTextQuote);
        ArgList->Measure(desc->m_fontName, desc->m_fontSize, textFlags, desc->m_text, &textWidth, &textHeight);
        desc->m_rect.left = 0;
        desc->m_rect.top = 0;
        desc->m_rect.right = textWidth;
        desc->m_rect.bottom = textHeight;
    }
    mark = FindMarker(value, aDx_0);
    if (mark)
    {
        STATUS_CutToken(mark, token, g_labelDxQuote);
        sscanf(token, aD_35, &dxValue);
        desc->m_rect.right = (int)((double)dxValue * (alreadyScaled ? g_scaleXBase : 1.0));
    }
    mark = FindMarker(value, aDy_0);
    if (mark)
    {
        STATUS_CutToken(mark, token, g_labelDyQuote);
        sscanf(token, aD_36, &dyValue);
        desc->m_rect.bottom = (int)((double)dyValue * (alreadyScaled ? g_scaleYBase : 1.0));
    }
    mark = FindMarker(value, aXo_0);
    if (mark)
    {
        xMarker = (int)mark;
        desc->m_flags |= 1;
    }
    mark = FindMarker(value, aYo_0);
    if (mark)
    {
        yMarker = (int)mark;
        desc->m_flags |= 4;
    }
    mark = FindMarker(value, aXl_0);
    if (mark)
        xMarker = (int)mark;
    mark = FindMarker(value, aYl_0);
    if (mark)
        yMarker = (int)mark;
    mark = FindMarker(value, aXr_0);
    if (mark)
    {
        xMarker = (int)mark;
        desc->m_flags |= 2;
    }
    mark = FindMarker(value, aYr_0);
    if (mark)
    {
        yMarker = (int)mark;
        desc->m_flags |= 8;
    }
    mark = FindMarker(value, aRgb_1);
    if (mark)
    {
        sscanf(mark, aDDD_6, &red, &green, &blue);
        desc->m_color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(value, aRgbfont_0);
    if (mark)
    {
        sscanf(mark, aDDD_7, &ArgList->m_avgR, &ArgList->m_avgG, &ArgList->m_avgB);
        ArgList->m_hasAvg = 1;
    }
    sscanf((const char *)xMarker, aD_37, &markerX);
    sscanf((const char *)yMarker, aD_38, &markerY);
    int x = (int)((double)(baseX + markerX) * (alreadyScaled ? g_scaleXBase : 1.0));
    int y = (int)((double)(baseY + markerY) * (alreadyScaled ? g_scaleYBase : 1.0));
    desc->m_x = x;
    desc->m_y = y;
    int flags = desc->m_flags;
    int drawX = x;
    int drawY = y;
    if (flags & 1)
        drawX = (int)((double)drawX - (double)desc->m_rect.right * 0.5);
    if (flags & 4)
        drawY = (int)((double)drawY - (double)desc->m_rect.bottom * 0.5);
    if (flags & 2)
        drawX -= desc->m_rect.right;
    if (flags & 8)
        drawY -= desc->m_rect.bottom;
    OffsetRect(&desc->m_rect, drawX, drawY);
    if (drawNow)
        STATUS_DrawText(ArgList, desc->m_fontName, desc->m_fontSize, surface, desc->m_x, desc->m_y, (char)flags,
                        (char)textFlags, desc->m_color, desc->m_text);
    ArgList->m_hasAvg = 0;
    return 1;
}

// 0x10006110
int __fastcall STATUS_CreateButton(const char *app, const char *key, int surface, int id, int stateFlags,
                                   int buttonFlags, int callback, void *thisArg, STATUS_ITEM_DESC *desc,
                                   STATUS_UI_WRAPPER *wrapper)
{
    int fontSize = 0;
    int alreadyScaled = 1;
    int normalColor = 48639;
    int highlightColor = 0xFFFFFF;
    int downColor = 33510;
    int disabledColor = 25780;
    int red, green, blue;
    int dxValue = 0, dyValue = 0;
    int textWidth = 0, textHeight = 0;
    int hasImageRect = 0;
    RECT rect;
    RECT imageRect;
    char buffer[256];
    char fontName[256];
    char fileName[256];
    char savedAltText[256];
    const char *value;
    const char *mark;

    if (!desc)
        return 0;
    rect.left = 0;
    rect.top = 0;
    rect.right = 0;
    rect.bottom = 0;
    if (stateFlags & 0x80000)
        strcpy(savedAltText, desc->m_altText);
    memset(desc, 0, 0x1D0);
    fileName[0] = 0;
    value = lpFileName->GetString(app, key);
    if (!strlen(value))
        return 0;

    desc->m_type = -1;
    mark = FindMarker(value, aFont_2);
    if (mark)
    {
        const char *rest = STATUS_CutToken(mark, fontName, g_buttonFontDelim);
        sscanf(rest, aDD_3, &fontSize, &alreadyScaled);
        if (!alreadyScaled && g_scaleXBase != 0.0f)
            fontSize = (int)((double)fontSize / ((double)g_scaleXBase + 0.1));
    }
    mark = FindMarker(value, aFile_0);
    if (mark)
    {
        STATUS_CutToken(mark, fileName, g_buttonFileQuote);
        if (strlen(fileName))
        {
            int i = 0;
            for (i = 0; i < 4; ++i)
            {
                char *suffix = g_stateSuffixes[i];
                sprintf(buffer, aSSTga, fileName, suffix);
                int handle = LoadCachedImage(buffer, ReturnedString);
                if (handle >= 0)
                {
                    g_api2d->v07(handle, &imageRect);
                    int surf = CreateSurface(&imageRect);
                    desc->m_surfaces[i] = surf;
                    BlitImageAuto(surf, handle, 0, 0, 0);
                }
            }
            g_api2d->v07(desc->m_surfaces[0], &imageRect);
            hasImageRect = 1;
        }
    }
    mark = FindMarker(value, aType_2);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_buttonTypeDelim);
        sscanf(buffer, aD_39, &desc->m_type);
    }
    mark = FindMarker(value, aTxt1);
    if (mark)
        STATUS_CutToken(mark, desc->m_altText, g_buttonAltTextQuote);
    mark = FindMarker(value, aTxt_1);
    if (mark)
    {
        STATUS_CutToken(mark, desc->m_text, g_buttonTextQuote);
        if (stateFlags & 0x80000)
            strcpy(desc->m_text, savedAltText);
        if (strlen(desc->m_text) <= 1)
            sprintf(buffer, aS_5, desc->m_text);
        else
            sprintf(buffer, aASa, desc->m_text);
        ArgList->Measure(fontName, fontSize, 0, buffer, &textWidth, &textHeight);
        rect.left = 0;
        rect.top = 0;
        rect.right = textWidth;
        rect.bottom = textHeight;
        if (desc->m_type >= 0)
        {
            RECT typeRect;
            g_api2d->v07(g_typeImages[desc->m_type * 8], &typeRect);
            rect.right += (int)((double)typeRect.right * 1.2);
            rect.bottom += (int)((double)typeRect.bottom * 1.2);
        }
        dyValue = 0;
    }
    int flags = stateFlags & 0xFFF7FFFF;
    mark = FindMarker(value, aDx_1);
    if (mark)
    {
        sscanf(mark, aD_40, &dxValue);
        rect.right = (int)((double)dxValue * (alreadyScaled ? g_scaleXBase : 1.0));
    }
    mark = FindMarker(value, aDy_1);
    if (mark)
    {
        sscanf(mark, aD_41, &dyValue);
        rect.bottom = (int)((double)dyValue * (alreadyScaled ? g_scaleYBase : 1.0));
    }
    mark = FindMarker(value, aRun_0);
    if (mark)
        STATUS_CutToken(mark, desc->m_fontName, g_buttonRunQuote);
    mark = FindMarker(value, aRgbn);
    if (mark)
    {
        sscanf(mark, aDDD_8, &red, &green, &blue);
        normalColor = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(value, aRgba);
    if (mark)
    {
        sscanf(mark, aDDD_9, &red, &green, &blue);
        highlightColor = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(value, aRgbd);
    if (mark)
    {
        sscanf(mark, aDDD_10, &red, &green, &blue);
        downColor = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(value, aRgbi);
    if (mark)
    {
        sscanf(mark, aDDD_11, &red, &green, &blue);
        disabledColor = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }
    mark = FindMarker(value, aRgbfont_1);
    if (mark)
    {
        sscanf(mark, aDDD_12, &red, &green, &blue);
        ArgList->m_hasAvg = 1;
        ArgList->m_avgR = red;
        ArgList->m_avgG = green;
        ArgList->m_avgB = blue;
    }
    if (strlen(fileName))
        rect = imageRect;
    else
    {
        rect.left = 0;
        rect.top = 0;
        rect.right = textWidth;
        rect.bottom = textHeight;
    }
    STATUS_ParseRect(value, &rect, &desc->m_dx, &desc->m_dy);
    RECT surfaceRect;
    surfaceRect.left = rect.left;
    surfaceRect.top = rect.top;
    surfaceRect.right = rect.right;
    surfaceRect.bottom = rect.bottom + 1;
    rect.bottom++;
    OffsetRect(&rect, desc->m_dx, desc->m_dy);

    int colors[4];
    colors[0] = normalColor;
    colors[1] = highlightColor;
    colors[2] = downColor;
    colors[3] = disabledColor;
    int i;
    for (i = 0; i < 4; ++i)
    {
        if (!strlen(fileName))
        {
            int surf = CreateSurface(&surfaceRect);
            desc->m_surfaces[i] = surf;
            DrawImageRaw(surf, surface, &surfaceRect, &rect, 0);
        }
        if (strlen(desc->m_text))
            STATUS_DrawText(ArgList, fontName, fontSize, desc->m_surfaces[i], (rect.right - rect.left) / 2,
                            (rect.bottom - rect.top) / 2 + 1, 5, 0, colors[i], desc->m_text);
    }
    CButton *button = wrapper->CreateButton(id, &rect, flags, buttonFlags, callback, (dword)thisArg);
    desc->m_control = button;
    for (i = 0; i < 4; ++i)
    {
        button->m_btnColors[i] = colors[i];
        button->m_btnSurfaces[i] = desc->m_surfaces[i];
    }
    ArgList->m_hasAvg = 0;
    return 1;
}
