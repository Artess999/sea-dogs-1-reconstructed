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
    sscanf(text, g_layoutRectFormat, &itemId, &left, &top, &right, &bottom);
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
    int x = 0;
    int y = 0;
    int center = 0;
    int valueX = 0;
    int valueY = 0;
    char Buffer[256];
    const char *found;

    found = MapFindToken(layout, g_layoutXOffsetToken);
    if (found)
    {
        MapSplitToken(found, Buffer, g_layoutXoDelim);
        sscanf(Buffer, g_layoutXOffsetFormat, &valueX);
        center = rect->right / 2;
        x = (int)((double)valueX * g_uiScaleX - (double)center);
    }
    else
    {
        x = center;
    }

    found = MapFindToken(layout, g_layoutYOffsetToken);
    if (found)
    {
        MapSplitToken(found, Buffer, g_layoutYoDelim);
        sscanf(Buffer, g_layoutYOffsetFormat, &valueY);
        center = rect->bottom / 2;
        y = (int)((double)valueY * g_uiScaleY - (double)center);
    }
    else
    {
        y = center;
    }

    found = MapFindToken(layout, g_layoutLeftToken);
    if (found)
    {
        MapSplitToken(found, Buffer, g_layoutXlDelim);
        sscanf(Buffer, g_layoutLeftFormat, &valueX);
        x = (int)((double)valueX * g_uiScaleX);
    }

    found = MapFindToken(layout, g_layoutTopToken);
    if (found)
    {
        MapSplitToken(found, Buffer, g_layoutYlDelim);
        sscanf(Buffer, g_layoutTopFormat, &valueY);
        y = (int)((double)valueY * g_uiScaleY);
    }

    found = MapFindToken(layout, g_layoutRightToken);
    if (found)
    {
        MapSplitToken(found, Buffer, g_layoutXrDelim);
        sscanf(Buffer, g_layoutRightFormat, &valueX);
        x = (int)((double)valueX * g_uiScaleX - rect->right);
    }

    found = MapFindToken(layout, g_layoutBottomToken);
    if (found)
    {
        MapSplitToken(found, Buffer, g_layoutYrDelim);
        sscanf(Buffer, g_layoutBottomFormat, &valueY);
        y = (int)((double)valueY * g_uiScaleY - rect->bottom);
        *xOut = x;
        *yOut = y;
        return y;
    }

    *yOut = y;
    *xOut = x;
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
    dword oldSurface;
    UI_FORMAT_BLOCK *formatBlock;

    if (!out)
        return 0;
    formatBlock = (UI_FORMAT_BLOCK *)out;
    memset(formatBlock, 0, 0x1D0);
    formatBlock->surfaces[0] = (dword)-1234;

    layout = g_path->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = MapFindToken(layout, g_formatFontToken);
    if (found)
    {
        rest = MapSplitToken(found, fontName, g_formatFontDelim);
        sscanf(rest, g_formatFontSizeFormat, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_unk_1bb1c;
            fontSize = (int)((double)fontSize / denom);
        }
    }

    found = MapFindToken(layout, g_formatFileToken);
    if (found)
    {
        MapSplitToken(found, fileName, g_formatFileQuote);
        image = MapLoadImage(fileName, ReturnedString);
        formatBlock->surfaces[0] = (dword)image;
        g_api2d->GetSpriteRect((dword)image, &imageRect);
        hasImage = 1;
    }

    found = MapFindToken(layout, g_formatRgbToken);
    if (found)
    {
        sscanf(found, g_formatColorFormat, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, g_formatTextToken);
    if (found)
    {
        MapSplitToken(found, formatBlock->head.text, g_formatTxtQuote);
        g_font->MeasureText(fontName, fontSize, 0, formatBlock->head.text, &width, &height);
        textRect.top = 0;
        textRect.left = 0;
        textRect.right = width;
        textRect.bottom = height;
    }

    found = MapFindToken(layout, g_formatRunToken);
    if (found)
    {
        MapSplitToken(found, formatBlock->run, g_formatRunQuote);
        _strlwr(formatBlock->run);
    }

    found = MapFindToken(layout, g_formatRgbFontToken);
    if (found)
    {
        sscanf(found, g_formatRgbFontColorFormat, &red, &green, &blue);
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
            MapBlitRect(surface, (int)formatBlock->surfaces[0], &rc, 1);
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
        formatBlock->surfaces[0] = (dword)newSurface;
        if (hasImage)
            MapBlitImage(newSurface, (int)oldSurface, 0, 0, 0);
    }
    OffsetRect(&rc, formatBlock->x, formatBlock->y);

    MapDrawText(g_font, fontName, fontSize, (int)formatBlock->surfaces[0], 0, 0, 0, 0, color, formatBlock->head.text);
    if (surface >= 0)
    {
        MapDrawText(g_font, fontName, fontSize, surface, formatBlock->x, formatBlock->y, 0, 0, color,
                    formatBlock->head.text);
    }

    g_font->m_hasAvg = 0;
    return 1;
}

CEdit *__fastcall MapCreateText(const char *app, const char *key, int surface, int id, UI_NOTIFY callback, dword owner,
                                MAP_2D *r2d)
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
    const char *layout;
    const char *found;
    const char *rest;
    CEdit *panel;
    UI_TEXT_PANEL_STATE *state;

    layout = g_path->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = MapFindToken(layout, g_textFontToken);
    if (found)
    {
        rest = MapSplitToken(found, fontName, g_textFontDelim);
        sscanf(rest, g_textFontSizeFormat, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = MapFindToken(layout, g_textTypeToken);
    if (found)
    {
        MapSplitToken(found, token, g_textTypeDelim);
        sscanf(token, g_textTypeFormat, &type);
    }

    found = MapFindToken(layout, g_textShadowToken);
    if (found)
    {
        MapSplitToken(found, token, g_textShadowDelim);
        sscanf(token, g_textShadowFormat, &shadow);
    }

    found = MapFindToken(layout, g_textDxToken);
    if (found)
    {
        MapSplitToken(found, token, g_textDxQuote);
        sscanf(token, g_textDxFormat, &dxValue);
        scale = scaleFlag ? g_uiScaleX : 1.0f;
        rc.right = (LONG)((double)dxValue * scale);
    }

    found = MapFindToken(layout, g_textDyToken);
    if (found)
    {
        MapSplitToken(found, token, g_textDyQuote);
        sscanf(token, g_textDyFormat, &dyValue);
        scale = scaleFlag ? g_uiScaleY : 1.0f;
        rc.bottom = (LONG)((double)dyValue * scale);
    }

    found = MapFindToken(layout, g_textRgbToken);
    if (found)
    {
        sscanf(found, g_textColorFormat, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, g_textRgb1Token);
    if (found)
    {
        sscanf(found, g_textColor2Format, &red, &green, &blue);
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
                               UI_NOTIFY callback, dword owner, void *slot, MAP_2D *r2d)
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
    dword *surfaceSlot;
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

    found = MapFindToken(layout, g_buttonFontToken);
    if (found)
    {
        rest = MapSplitToken(found, fontName, g_buttonFontDelim);
        sscanf(rest, g_buttonFontSizeFormat, &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != g_zeroFloat)
        {
            float denom = g_uiScaleX;
            denom += g_unk_1bb1c;
            fontSize = (int)((double)fontSize / denom);
        }
    }

    found = MapFindToken(layout, g_buttonFileToken);
    if (found)
    {
        MapSplitToken(found, fileName, g_buttonFileQuote);
        if (strlen(fileName))
        {
            suffix = g_buttonSuffixes[0];
            surfaceSlot = &formatBlock->surfaces[0];
            do
            {
                sprintf(Buffer, g_buttonTextureFormat, fileName, suffix);
                image = MapLoadImage(Buffer, ReturnedString);
                if (image >= 0)
                {
                    g_api2d->GetSpriteRect((dword)image, &imageRect);
                    stateSurface = MapCreateSurface(&imageRect);
                    *surfaceSlot = (dword)stateSurface;
                    MapBlitImage(stateSurface, image, 0, 0, 0);
                }
                ++surfaceSlot;
                suffix += 20;
            } while ((int)suffix < (int)(g_buttonSuffixes[0] + sizeof(g_buttonSuffixes)));
            g_api2d->GetSpriteRect(formatBlock->surfaces[0], &imageRect);
        }
    }

    found = MapFindToken(layout, g_buttonTypeToken);
    if (found)
    {
        MapSplitToken(found, Buffer, g_buttonTypeDelim);
        sscanf(Buffer, g_buttonTypeFormat, &formatBlock->type);
    }

    found = MapFindToken(layout, g_buttonCaption2Token);
    if (found)
        MapSplitToken(found, formatBlock->head.button.caption2, g_buttonCaption2Quote);

    found = MapFindToken(layout, g_buttonCaptionToken);
    if (found)
    {
        MapSplitToken(found, formatBlock->head.button.caption, g_buttonCaptionQuote);
        if (copyCaption2)
            strcpy(formatBlock->head.button.caption, savedCaption);
        if (strlen(formatBlock->head.button.caption) > 1)
            sprintf(Buffer, g_buttonWideCaptionFormat, formatBlock->head.button.caption);
        else
            sprintf(Buffer, g_buttonNarrowCaptionFormat, formatBlock->head.button.caption);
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

    found = MapFindToken(layout, g_buttonDxToken);
    if (found)
    {
        sscanf(found, g_buttonDxFormat, &dxValue);
        rc.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : g_oneFloat));
    }

    found = MapFindToken(layout, g_buttonDyToken);
    if (found)
    {
        sscanf(found, g_buttonDyFormat, &dyValue);
        rc.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : g_oneFloat));
    }

    found = MapFindToken(layout, g_buttonRunToken);
    if (found)
        MapSplitToken(found, formatBlock->run, g_buttonRunQuote);

    found = MapFindToken(layout, g_buttonNormalColorToken);
    if (found)
    {
        sscanf(found, g_buttonNormalColorFormat, &red, &green, &blue);
        colors[0] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, g_buttonActiveColorToken);
    if (found)
    {
        sscanf(found, g_buttonActiveColorFormat, &red, &green, &blue);
        colors[1] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, g_buttonDisabledColorToken);
    if (found)
    {
        sscanf(found, g_buttonDisabledColorFormat, &red, &green, &blue);
        colors[2] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, g_buttonInactiveColorToken);
    if (found)
    {
        sscanf(found, g_buttonInactiveColorFormat, &red, &green, &blue);
        colors[3] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = MapFindToken(layout, g_buttonRgbFontToken);
    if (found)
    {
        sscanf(found, g_buttonRgbFontColorFormat, &red, &green, &blue);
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
            formatBlock->surfaces[count] = (dword)stateSurface;
            MapBlitRects(stateSurface, surface, &localRect, &rc, 0);
        }
        if (strlen(formatBlock->head.button.caption))
        {
            MapDrawText(g_font, fontName, fontSize, (int)formatBlock->surfaces[count],
                        (int)((localRect.right - localRect.left) / 2),
                        (int)((localRect.bottom - localRect.top) / 2 + 1), 5, 0, colors[count],
                        formatBlock->head.button.caption);
        }
        if (formatBlock->type >= 0)
        {
            MapFillRect((int)formatBlock->surfaces[count], formatBlock->type, localRect.left, localRect.top,
                        localRect.right, localRect.bottom, 0);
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

CScrollBar *__fastcall MapCreateTextBox(const char *app, const char *key, int surface, MAP_2D *r2d, int id, void *desc,
                                        UI_NOTIFY callback, dword owner)
{
    int values[8];
    int xPos, yPos, xPos2, yPos2, left, top, right, bottom;
    RECT rectUp;
    RECT rectDown;
    RECT unusedRect1;
    RECT unusedRect2;
    RECT unusedRect3;
    char *text;
    CScrollBar *edit;

    for (int i = 0; i < 8; ++i)
        values[i] = -1;
    text = g_path->GetKey(app, key);
    sscanf(text, g_textBoxLayoutFormat, &values[0], &values[1], &values[2], &values[3], &values[4], &values[5],
           &values[6], &values[7]);

    xPos = (int)(values[1] * g_uiScaleX - 22.0f);
    yPos = (int)(values[2] * g_uiScaleY);
    xPos2 = (int)(values[3] * g_uiScaleX - 22.0f);
    yPos2 = (int)(values[4] * g_uiScaleY);
    left = (int)(values[5] * g_uiScaleX - 22.0f);
    top = (int)(values[6] * g_uiScaleY);
    bottom = (int)(values[6] * g_uiScaleY) + (int)(values[7] * g_uiScaleY);

    MAP_EDITBOX_LAYOUT *layout = (MAP_EDITBOX_LAYOUT *)desc;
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
    edit = r2d->CreateEditBox(id, &box, 10, callback, owner);

    g_api2d->GetSpriteRect(g_scrollUpTex[0], &rectUp);
    OffsetRect(&rectUp, layout->x1, layout->y1);
    g_api2d->GetSpriteRect(g_scrollDownTex[0], &rectDown);
    OffsetRect(&rectDown, layout->x2, layout->y2);
    r2d->AttachEditBoxButtons(edit, &rectUp, &rectDown, 0, 7);

    if (values[0] == -1)
    {
        g_api2d->GetSpriteRect(g_unk_100555A0, &unusedRect1);
        g_api2d->GetSpriteRect(g_unk_100555A4, &unusedRect2);
        g_api2d->GetSpriteRect(g_unk_100555A8, &unusedRect3);
    }
    if (values[0] >= 0)
    {
        MapFillRect(surface, 2, rectUp.left - 7, rectUp.top - 7, rectDown.right + 7, rectDown.bottom + 7, 0);
    }
    return edit;
}
