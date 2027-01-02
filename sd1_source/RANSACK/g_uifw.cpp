#include "RANSACK_uifw.h"
#include "ui_types.h"
#include "RANSACK_win.h"

int __fastcall RansackLayoutPositions(const char *layout, RECT *rect, int *xOut, int *yOut)
{
    int x;
    int y;
    int valueX = 0;
    int centerX = rect->right / 2;
    int centerY = rect->bottom / 2;
    int valueY = 0;
    char Buffer[256];
    const char *found;

    found = RansackFindToken(layout, "xo:");
    if (found)
    {
        RansackSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueX);
        x = (int)(valueX * g_uiScaleX - centerX);
    }
    else
    {
        x = centerX;
    }

    found = RansackFindToken(layout, "yo:");
    if (found)
    {
        RansackSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueY);
        y = (int)(valueY * g_uiScaleY - centerY);
    }
    else
    {
        y = centerY;
    }

    found = RansackFindToken(layout, "xl:");
    if (found)
    {
        RansackSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueX);
        x = (int)(valueX * g_uiScaleX);
    }

    found = RansackFindToken(layout, "yl:");
    if (found)
    {
        RansackSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueY);
        y = (int)(valueY * g_uiScaleY);
    }

    found = RansackFindToken(layout, "xr:");
    if (found)
    {
        RansackSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &valueX);
        x = (int)(valueX * g_uiScaleX - rect->right);
    }

    found = RansackFindToken(layout, "yr:");
    if (found)
    {
        RansackSplitToken(found, Buffer, ",");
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

int __fastcall RansackParseFormat(const char *app, const char *key, int surface, void *out)
{
    int scaleFlag = 1;
    int hasImage = 0;
    int fontSize = 0;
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
    RECT imageRect = {0, 0, 0, 0};
    RECT textRect = {0, 0, 0, 0};
    RECT rect = {0, 0, 0, 0};
    const char *layout;
    const char *found;
    const char *rest;
    int oldSurface;
    UI_FORMAT_BLOCK *formatDesc;

    if (!out)
        return 0;
    formatDesc = reinterpret_cast<UI_FORMAT_BLOCK *>(out);
    memset(formatDesc, 0, sizeof(UI_FORMAT_BLOCK));
    formatDesc->surfaces[0] = -1234;

    layout = g_ransackPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = RansackFindToken(layout, "font:\"");
    if (found)
    {
        rest = RansackSplitToken(found, fontName, ",");
        sscanf(rest, "%d,%d", &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = RansackFindToken(layout, "file:\"");
    if (found)
    {
        RansackSplitToken(found, fileName, "\"");
        image = RansackLoadImage(fileName, g_pathPrefix);
        formatDesc->surfaces[0] = image;
        g_api2d->GetSpriteRect((dword)image, &imageRect);
        hasImage = 1;
    }

    found = RansackFindToken(layout, "rgb:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, "txt:\"");
    if (found)
    {
        RansackSplitToken(found, formatDesc->head.text, "\"");
        g_ransackFont->MeasureText(fontName, fontSize, 0, formatDesc->head.text, &width, &height);
        textRect.top = 0;
        textRect.left = 0;
        textRect.right = width;
        textRect.bottom = height;
    }

    found = RansackFindToken(layout, "run:\"");
    if (found)
    {
        RansackSplitToken(found, formatDesc->run, "\"");
        _strlwr(formatDesc->run);
    }

    found = RansackFindToken(layout, "rgbfont:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        g_ransackFont->m_hasAvg = 1;
        g_ransackFont->m_avgR = red;
        g_ransackFont->m_avgG = green;
        g_ransackFont->m_avgB = blue;
    }

    if (hasImage)
    {
        if (surface >= 0)
        {
            rect = imageRect;
            RansackLayoutPositions(layout, &rect, &formatDesc->x, &formatDesc->y);
            OffsetRect(&rect, formatDesc->x, formatDesc->y);
            RansackBlitRect(surface, formatDesc->surfaces[0], &rect, 1);
        }
    }
    else if (!strlen(formatDesc->head.text))
    {
        return 1;
    }

    rect = textRect;
    RansackLayoutPositions(layout, &rect, &formatDesc->x, &formatDesc->y);
    oldSurface = formatDesc->surfaces[0];
    if (strlen(formatDesc->head.text))
    {
        newSurface = RansackCreateSurface(&rect);
        formatDesc->surfaces[0] = newSurface;
        if (hasImage)
            RansackBlitImage(newSurface, oldSurface, 0, 0, 0);
    }
    OffsetRect(&rect, formatDesc->x, formatDesc->y);

    RansackDrawText(g_ransackFont, fontName, fontSize, formatDesc->surfaces[0], 0, 0, 0, 0, color,
                    formatDesc->head.text);
    if (surface >= 0)
    {
        RansackDrawText(g_ransackFont, fontName, fontSize, surface, formatDesc->x, formatDesc->y, 0, 0, color,
                        formatDesc->head.text);
    }

    g_ransackFont->m_hasAvg = 0;
    return 1;
}

int __fastcall RansackCreateText(const char *app, const char *key, int surface, int tag, int callback, int owner,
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
    float scale;
    char fontName[256];
    char token[256];
    RECT rect = {0, 0, 0, 0};
    RECT imageRect = {0, 0, 0, 0};
    const char *layout;
    const char *found;
    const char *rest;
    CEdit *panel;

    layout = g_ransackPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = RansackFindToken(layout, "font:\"");
    if (found)
    {
        rest = RansackSplitToken(found, fontName, ",");
        sscanf(rest, "%d,%d", &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = RansackFindToken(layout, "type:");
    if (found)
    {
        RansackSplitToken(found, token, ",");
        sscanf(token, "%d", &type);
    }

    found = RansackFindToken(layout, "shadow:");
    if (found)
    {
        RansackSplitToken(found, token, ",");
        sscanf(token, "%d", &shadow);
    }

    found = RansackFindToken(layout, "dx:");
    if (found)
    {
        RansackSplitToken(found, token, "\"");
        sscanf(token, "%d", &dxValue);
        scale = scaleFlag ? g_uiScaleX : 1.0f;
        rect.right = (LONG)(dxValue * scale);
    }

    found = RansackFindToken(layout, "dy:");
    if (found)
    {
        RansackSplitToken(found, token, "\"");
        sscanf(token, "%d", &dyValue);
        scale = scaleFlag ? g_uiScaleY : 1.0f;
        rect.bottom = (LONG)(dyValue * scale);
    }

    found = RansackFindToken(layout, "rgb:\"");
    if (found)
    {
        int red, green, blue;
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, "rgb1:\"");
    if (found)
    {
        int red, green, blue;
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        shadowColor = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    rect.left = 0;
    rect.top = 0;
    RansackLayoutPositions(layout, &rect, &xOffset, &yOffset);
    OffsetRect(&rect, xOffset, yOffset);

    if (type >= 0)
    {
        g_api2d->GetSpriteRect(g_typeImages[type][0], &imageRect);
        RansackFillRect(surface, type, rect.left - imageRect.right, rect.top - imageRect.bottom,
                        rect.right + imageRect.right, rect.bottom + imageRect.bottom, 0);
    }

    if (shadow)
        RansackBlitRect(surface, (int)g_shadowImage, &rect, 1);

    panel =
        r2d->CreateTextPanel(tag, &rect, g_ransackFont, fontName, fontSize, surface, (UI_NOTIFY)callback, (dword)owner);
    panel->m_shadowColor = (dword)shadowColor;
    panel->m_color = (dword)color;
    return (int)panel;
}

int __fastcall RansackParseFormatEx(const char *app, const char *key, int surface, void *out, int offsetX, int offsetY,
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
    memset(formatDesc, 0, sizeof(UI_FORMAT));
    formatDesc->color = 6541055;

    layout = g_ransackPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = RansackFindToken(layout, "font:\"");
    if (found)
    {
        rest = RansackSplitToken(found, formatDesc->fontName, ",");
        sscanf(rest, "%d,%d", &formatDesc->fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            formatDesc->fontSize = (int)((double)formatDesc->fontSize / (g_uiScaleX + 0.1f));
    }

    found = RansackFindToken(layout, "txt:\"");
    if (found)
    {
        RansackSplitToken(found, formatDesc->text, "\"");
        g_ransackFont->MeasureText(formatDesc->fontName, formatDesc->fontSize, flags, formatDesc->text, &width,
                                   &height);
        formatDesc->rect.top = 0;
        formatDesc->rect.left = 0;
        formatDesc->rect.right = width;
        formatDesc->rect.bottom = height;
    }

    found = RansackFindToken(layout, "dx:");
    if (found)
    {
        RansackSplitToken(found, Buffer, "\"");
        sscanf(Buffer, "%d", &dxValue);
        scaleX = scaleFlag ? g_uiScaleX : 1.0f;
        formatDesc->rect.right = (LONG)(dxValue * scaleX);
    }

    found = RansackFindToken(layout, "dy:");
    if (found)
    {
        RansackSplitToken(found, Buffer, "\"");
        sscanf(Buffer, "%d", &dyValue);
        scaleY = scaleFlag ? g_uiScaleY : 1.0f;
        formatDesc->rect.bottom = (LONG)(dyValue * scaleY);
    }

    found = RansackFindToken(layout, "xo:");
    if (found)
    {
        xToken = found;
        formatDesc->flags |= 1;
    }
    found = RansackFindToken(layout, "yo:");
    if (found)
    {
        yToken = found;
        formatDesc->flags |= 4;
    }
    found = RansackFindToken(layout, "xl:");
    if (found)
        xToken = found;
    found = RansackFindToken(layout, "yl:");
    if (found)
        yToken = found;
    found = RansackFindToken(layout, "xr:");
    if (found)
    {
        xToken = found;
        formatDesc->flags |= 2;
    }
    found = RansackFindToken(layout, "yr:");
    if (found)
    {
        yToken = found;
        formatDesc->flags |= 8;
    }

    found = RansackFindToken(layout, "rgb:\"");
    if (found)
    {
        int red, green, blue;

        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        formatDesc->color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, "rgbfont:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &g_ransackFont->m_avgR, &g_ransackFont->m_avgG, &g_ransackFont->m_avgB);
        g_ransackFont->m_hasAvg = 1;
    }

    sscanf(xToken, "%d", &rawX);
    sscanf(yToken, "%d", &rawY);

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
        RansackDrawText(g_ransackFont, formatDesc->fontName, formatDesc->fontSize, surface, formatDesc->x,
                        formatDesc->y, formatDesc->flags, flags, formatDesc->color, formatDesc->text);
    }

    g_ransackFont->m_hasAvg = 0;
    return 1;
}

int __fastcall RansackCreateButton(const char *app, const char *key, int surface, int id, int style, int widgetFlags,
                                   int callback, int owner, void *slot, UI_2D *r2d)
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
    UI_FORMAT_BLOCK *formatDesc;

    if (!slot)
        return 0;
    formatDesc = reinterpret_cast<UI_FORMAT_BLOCK *>(slot);
    copyCaption2 = style & 0x80000;
    if (copyCaption2)
        strcpy(savedCaption, formatDesc->head.button.caption2);
    memset(formatDesc, 0, sizeof(UI_FORMAT_BLOCK));

    fileName[0] = 0;
    colors[0] = 48639;
    colors[1] = 0xFFFFFF;
    colors[2] = 33510;
    colors[3] = 25780;

    layout = g_ransackPath->GetKey(app, key);
    if (!strlen(layout))
        return 0;
    formatDesc->type = -1;

    found = RansackFindToken(layout, "font:\"");
    if (found)
    {
        rest = RansackSplitToken(found, fontName, ",");
        sscanf(rest, "%d,%d", &fontSize, &scaleFlag);
        if (!scaleFlag && g_uiScaleX != 0.0f)
            fontSize = (int)((double)fontSize / (g_uiScaleX + 0.1f));
    }

    found = RansackFindToken(layout, "file:\"");
    if (found)
    {
        RansackSplitToken(found, fileName, "\"");
        if (strlen(fileName))
        {
            for (i = 0; i < (int)(UI_BUTTON_SUFFIX_COUNT); ++i)
            {
                sprintf(Buffer, "%s%s.tga", fileName, RansackButtonSuffixes[i]);
                image = RansackLoadImage(Buffer, g_pathPrefix);
                if (image >= 0)
                {
                    g_api2d->GetSpriteRect((dword)image, &imageRect);
                    stateSurface = RansackCreateSurface(&imageRect);
                    formatDesc->surfaces[i] = stateSurface;
                    RansackBlitImage(stateSurface, image, 0, 0, 0);
                }
            }
            g_api2d->GetSpriteRect(formatDesc->surfaces[0], &imageRect);
        }
    }

    found = RansackFindToken(layout, "type:");
    if (found)
    {
        RansackSplitToken(found, Buffer, ",");
        sscanf(Buffer, "%d", &formatDesc->type);
    }

    found = RansackFindToken(layout, "txt1:\"");
    if (found)
        RansackSplitToken(found, formatDesc->head.button.caption2, "\"");

    found = RansackFindToken(layout, "txt:\"");
    if (found)
    {
        RansackSplitToken(found, formatDesc->head.button.caption, "\"");
        if (copyCaption2)
            strcpy(formatDesc->head.button.caption, savedCaption);
        if (strlen(formatDesc->head.button.caption) > 1)
            sprintf(Buffer, "A%sA", formatDesc->head.button.caption);
        else
            sprintf(Buffer, "%s", formatDesc->head.button.caption);
        g_ransackFont->MeasureText(fontName, fontSize, 0, Buffer, &width, &height);
        rect.top = 0;
        rect.left = 0;
        rect.right = width;
        rect.bottom = height;
        if (formatDesc->type >= 0)
        {
            g_api2d->GetSpriteRect(g_typeImages[formatDesc->type][0], &iconRect);
            rect.right += (int)((double)iconRect.right * 1.2);
            rect.bottom += (int)((double)iconRect.bottom * 1.2);
        }
    }

    style &= 0xFFF7FFFF;

    found = RansackFindToken(layout, "dx:");
    if (found)
    {
        sscanf(found, "%d", &dxValue);
        rect.right = (LONG)(dxValue * (scaleFlag ? g_uiScaleX : 1.0f));
    }

    found = RansackFindToken(layout, "dy:");
    if (found)
    {
        sscanf(found, "%d", &dyValue);
        rect.bottom = (LONG)(dyValue * (scaleFlag ? g_uiScaleY : 1.0f));
    }

    found = RansackFindToken(layout, "run:\"");
    if (found)
        RansackSplitToken(found, formatDesc->run, "\"");

    found = RansackFindToken(layout, "rgbn:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        colors[0] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, "rgba:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        colors[1] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, "rgbd:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        colors[2] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, "rgbi:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        colors[3] = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, "rgbfont:\"");
    if (found)
    {
        sscanf(found, "%d,%d,%d", &red, &green, &blue);
        g_ransackFont->m_hasAvg = 1;
        g_ransackFont->m_avgR = red;
        g_ransackFont->m_avgG = green;
        g_ransackFont->m_avgB = blue;
    }

    if (strlen(fileName))
        rect = imageRect;
    RansackLayoutPositions(layout, &rect, &formatDesc->x, &formatDesc->y);

    rect.bottom = rect.bottom + 1;
    localRect.left = rect.left;
    localRect.top = rect.top;
    localRect.right = rect.right;
    localRect.bottom = rect.bottom;
    OffsetRect(&rect, formatDesc->x, formatDesc->y);

    for (buttonSurfaceIndex = 0; buttonSurfaceIndex < UI_FORMAT_SURFACE_COUNT; ++buttonSurfaceIndex)
    {
        if (!strlen(fileName))
        {
            stateSurface = RansackCreateSurface(&localRect);
            formatDesc->surfaces[buttonSurfaceIndex] = stateSurface;
            RansackBlitRects(stateSurface, surface, &localRect, &rect, 0);
        }
        if (strlen(formatDesc->head.button.caption))
        {
            RansackDrawText(g_ransackFont, fontName, fontSize, formatDesc->surfaces[buttonSurfaceIndex],
                            (int)((localRect.right - localRect.left) / 2),
                            (int)((localRect.bottom - localRect.top) / 2 + 1), 5, 0, colors[buttonSurfaceIndex],
                            formatDesc->head.button.caption);
        }
        if (formatDesc->type >= 0)
        {
            RansackFillRect(formatDesc->surfaces[buttonSurfaceIndex], formatDesc->type, localRect.left, localRect.top,
                            localRect.right, localRect.bottom, 0);
        }
    }

    widget = r2d->CreateButton(id, &rect, style, widgetFlags, (UI_NOTIFY)callback, (dword)owner);
    formatDesc->widget = widget;
    for (i = 0; i < (int)(UI_CONTROL_BUTTON_SURFACE_COUNT); ++i)
    {
        widget->m_btnSurfaces[i] = formatDesc->surfaces[i];
        widget->m_btnColors[i] = (dword)colors[i];
    }

    g_ransackFont->m_hasAvg = 0;
    return 1;
}

int __fastcall RansackDrawTextBlock(CEdit *panel, UI_DIALOG_WINDOW *window)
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
    RansackBlitScaled(window->m_screenSurface, window->m_backgroundSurface, &panel->m_rect, 0, 0, 0);

    fontId = g_ransackFont->GetFont(panel->m_fontName, panel->m_fontSize);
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
                    RansackDrawText(g_ransackFont, panel->m_fontName, panel->m_fontSize, window->m_screenSurface,
                                    panel->m_rect.left, lineY, 0, 1, panel->m_color, "%s", destination);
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
                                g_ransackFont->MeasureFont(fontId, word, width, 0);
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
                        RansackDrawText(g_ransackFont, panel->m_fontName, panel->m_fontSize, window->m_screenSurface, x,
                                        lineY, 0, 1, panel->m_color, "%s", word);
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

int __fastcall RansackCreateTextBox(const char *app, const char *key, void *surface, UI_2D *r2d, int id, void *desc,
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
    RECT scrollUpRect;
    RECT scrollDownRect;
    CScrollBar *edit;
    UI_EDITBOX_LAYOUT *layout;

    layout = reinterpret_cast<UI_EDITBOX_LAYOUT *>(desc);
    sscanf(g_ransackPath->GetKey(app, key), "%d,%d,%d,%d", &selector, &xCoord, &yCoord, &bottomCoord);
    g_api2d->GetSpriteRect(g_scrollUpNormal, &rectA);
    g_api2d->GetSpriteRect(g_scrollDownNormal, &rectB);

    float offset;
    if (selector == -2)
        offset = -0.6f;
    else
        offset = rectA.right + 0.6f;

    xPos = (int)(xCoord * g_uiScaleX - offset);
    layout->xPos = xPos;
    yPos = (int)(yCoord * g_uiScaleY);
    layout->yPos = yPos;
    layout->xPos2 = xPos;
    bottom = (int)(bottomCoord * g_uiScaleY - 0.6f - rectB.bottom);
    layout->bottom = bottom;
    layout->xPos3 = xPos;
    top = layout->yPos + 1 + rectA.bottom;
    layout->top = top;
    layout->height = bottom - top;

    box.left = xPos;
    box.top = top;
    box.right = xPos + rectA.right;
    box.bottom = top + layout->height;

    edit = r2d->CreateEditBox(id, &box, 10, (UI_NOTIFY)callback, (dword)owner);

    scrollUpRect = rectA;
    OffsetRect(&scrollUpRect, layout->xPos, layout->yPos);
    scrollDownRect = rectB;
    OffsetRect(&scrollDownRect, layout->xPos2, layout->bottom);
    r2d->AttachEditBoxButtons(edit, &scrollUpRect, &scrollDownRect, 0, 7);

    if (selector == -1)
    {
        RECT upRect, downRect, vlineRect;
        g_api2d->GetSpriteRect(g_decorImageUp, &upRect);
        g_api2d->GetSpriteRect(g_decorImageDown, &downRect);
        g_api2d->GetSpriteRect(g_decorImageVLine, &vlineRect);
    }
    if (selector == -2)
    {
        RECT upRect, downRect, vlineRect;
        g_api2d->GetSpriteRect(g_decorImageUp2, &upRect);
        g_api2d->GetSpriteRect(g_decorImageDown2, &downRect);
        g_api2d->GetSpriteRect(g_decorImageVLine2, &vlineRect);
    }
    if (selector >= 0)
    {
        RansackFillRect((int)surface, 2, scrollUpRect.left - 7, scrollUpRect.top - 7, scrollDownRect.right + 7,
                        scrollDownRect.bottom + 7, 0);
    }
    return (int)edit;
}
