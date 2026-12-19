#include "RANSACK_uifw.h"
#include "RANSACK_win.h"

// Suffix rows used by 0x10003E40; reference layout is four 20-byte records
// starting at aNor (0x100181C0) and ending at 0x10018210.
char RansackButtonSuffixes[4][20] =
{
    "-nor",
    "-hi",
    "-down",
    "-dis"
};

struct RANSACK_WORD_BUFFER
{
    int         lengths[256];   // +0x000 Count[0..255]
    const char * starts[256];   // +0x400 Count[256..511]
    int         widths[256];    // +0x800 Count[512..767]
};

// 0x10002FB0
int __fastcall RansackLayoutPositions(const char * layout, RECT * rect,
                                      int * xOut, int * yOut)
{
    int x;
    int y;
    int center;
    int valueX;
    int valueY;
    char Buffer[256];
    const char * found;

    found = RansackFindToken(layout, aXo_0);
    if (found)
    {
        RansackSplitToken(found, Buffer, asc_10018490);
        sscanf(Buffer, aD_26, &valueX);
        center = rect->right / 2;
        x = (int)((double)valueX * flt_1001BCAC - (double)center);
    }
    else
    {
        x = center;
    }

    found = RansackFindToken(layout, aYo_0);
    if (found)
    {
        RansackSplitToken(found, Buffer, asc_1001849C);
        sscanf(Buffer, aD_27, &valueY);
        center = rect->bottom / 2;
        y = (int)((double)valueY * flt_1001BCF0 - (double)center);
    }
    else
    {
        y = center;
    }

    found = RansackFindToken(layout, aXl_0);
    if (found)
    {
        RansackSplitToken(found, Buffer, asc_100184A8);
        sscanf(Buffer, aD_28, &valueX);
        x = (int)((double)valueX * flt_1001BCAC);
    }

    found = RansackFindToken(layout, aYl_0);
    if (found)
    {
        RansackSplitToken(found, Buffer, asc_100184B4);
        sscanf(Buffer, aD_29, &valueY);
        y = (int)((double)valueY * flt_1001BCF0);
    }

    found = RansackFindToken(layout, aXr_0);
    if (found)
    {
        RansackSplitToken(found, Buffer, asc_100184C0);
        sscanf(Buffer, aD_30, &valueX);
        x = (int)((double)valueX * flt_1001BCAC - rect->right);
    }

    found = RansackFindToken(layout, aYr_0);
    if (found)
    {
        RansackSplitToken(found, Buffer, asc_100184CC);
        sscanf(Buffer, aD_31, &valueY);
        y = (int)((double)valueY * flt_1001BCF0 - rect->bottom);
        *xOut = x;
        *yOut = y;
        return y;
    }

    *yOut = y;
    *xOut = x;
    return (int)xOut;
}

// 0x100031E0
int __fastcall RansackParseFormat(const char * app, const char * key,
                                  int surface, void * out)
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
    const char * layout;
    const char * found;
    const char * rest;
    dword oldSurface;
    RANSACK_UI_FORMAT * Format;

    if (!out)
        return 0;
    Format = reinterpret_cast<RANSACK_UI_FORMAT *>(out);
    memset(Format, 0, 0x1D0);
    Format->surfaces[0] = (dword)-1234;

    layout = lpFileName->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = RansackFindToken(layout, aFont_1);
    if (found)
    {
        rest = RansackSplitToken(found, fontName, asc_100184DC);
        sscanf(rest, aDD_1, &fontSize, &scaleFlag);
        if (!scaleFlag && flt_1001BCAC != 0.0f)
            fontSize = (int)((double)fontSize / (flt_1001BCAC + 0.1f));
    }

    found = RansackFindToken(layout, aFile_0);
    if (found)
    {
        RansackSplitToken(found, fileName, asc_100184F0);
        image = RansackLoadImage(fileName, ReturnedString);
        Format->surfaces[0] = (dword)image;
        dword_1001C040->v07((dword)image, &imageRect);
        hasImage = 1;
    }

    found = RansackFindToken(layout, aRgb_0);
    if (found)
    {
        sscanf(found, aDDD_6, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, aTxt_0);
    if (found)
    {
        RansackSplitToken(found, Format->head.text, asc_10018510);
        ArgList->MeasureText(fontName, fontSize, 0, Format->head.text,
                             &width, &height);
        textRect.left = 0;
        textRect.top = 0;
        textRect.right = width;
        textRect.bottom = height;
    }

    found = RansackFindToken(layout, aRun_0);
    if (found)
    {
        RansackSplitToken(found, Format->run, asc_1001851C);
        _strlwr(Format->run);
    }

    found = RansackFindToken(layout, aRgbfont_0);
    if (found)
    {
        sscanf(found, aDDD_7, &red, &green, &blue);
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
            RansackLayoutPositions(layout, &rc, &Format->x, &Format->y);
            OffsetRect(&rc, Format->x, Format->y);
            RansackBlitRect(surface, (int)Format->surfaces[0], &rc, 1);
        }
    }
    else if (!strlen(Format->head.text))
    {
        return 1;
    }

    rc = textRect;
    RansackLayoutPositions(layout, &rc, &Format->x, &Format->y);
    oldSurface = Format->surfaces[0];
    if (strlen(Format->head.text))
    {
        newSurface = RansackCreateSurface(&rc);
        Format->surfaces[0] = (dword)newSurface;
        if (hasImage)
            RansackBlitImage(newSurface, (int)oldSurface, 0, 0, 0);
    }
    OffsetRect(&rc, Format->x, Format->y);

    RansackDrawText(ArgList, fontName, fontSize, (int)Format->surfaces[0],
                    0, 0, 0, 0, color, Format->head.text);
    if (surface >= 0)
    {
        RansackDrawText(ArgList, fontName, fontSize, surface,
                        Format->x, Format->y, 0, 0, color, Format->head.text);
    }

    ArgList->m_hasAvg = 0;
    return 1;
}

// 0x100035F0
int __fastcall RansackCreateText(const char * app, const char * key,
                                 int surface, int a4, int callback, int owner,
                                 Ransack2D * r2d)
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
    const char * layout;
    const char * found;
    const char * rest;
    RansackTextPanel * panel;
    RANSACK_TEXT_PANEL_STATE * state;

    layout = lpFileName->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = RansackFindToken(layout, aFont);
    if (found)
    {
        rest = RansackSplitToken(found, fontName, asc_10018540);
        sscanf(rest, aDD, &fontSize, &scaleFlag);
        if (!scaleFlag && flt_1001BCAC != 0.0f)
            fontSize = (int)((double)fontSize / (flt_1001BCAC + 0.1f));
    }

    found = RansackFindToken(layout, aType);
    if (found)
    {
        RansackSplitToken(found, token, asc_10018554);
        sscanf(token, aD, &type);
    }

    found = RansackFindToken(layout, aShadow);
    if (found)
    {
        RansackSplitToken(found, token, asc_10018564);
        sscanf(token, aD_0, &shadow);
    }

    found = RansackFindToken(layout, aDx);
    if (found)
    {
        RansackSplitToken(found, token, asc_10018570);
        sscanf(token, aD_1, &dxValue);
        scale = scaleFlag ? flt_1001BCAC : 1.0f;
        rc.right = (LONG)((double)dxValue * scale);
    }

    found = RansackFindToken(layout, aDy);
    if (found)
    {
        RansackSplitToken(found, token, asc_1001857C);
        sscanf(token, aD_2, &dyValue);
        scale = scaleFlag ? flt_1001BCF0 : 1.0f;
        rc.bottom = (LONG)((double)dyValue * scale);
    }

    found = RansackFindToken(layout, aRgb);
    if (found)
    {
        sscanf(found, aDDD, &red, &green, &blue);
        color = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, aRgb1);
    if (found)
    {
        sscanf(found, aDDD_0, &red, &green, &blue);
        color2 = (red & 0xFF) | ((green & 0xFF) << 8) | ((blue & 0xFF) << 16);
    }

    rc.left = 0;
    rc.top = 0;
    RansackLayoutPositions(layout, &rc, &xOffset, &yOffset);
    OffsetRect(&rc, xOffset, yOffset);

    if (type >= 0)
    {
        dword_1001C040->v07(dword_1001B8BC[8 * type], &imageRect);
        RansackFillRect(surface, type, rc.left - imageRect.right,
                        rc.top - imageRect.bottom,
                        rc.right + imageRect.right,
                        rc.bottom + imageRect.bottom, 0);
    }

    if (shadow)
        RansackBlitRect(surface, (int)dword_1001A838, &rc, 1);

    panel = r2d->CreateTextPanel(a4, &rc, ArgList, fontName, fontSize,
                                 surface, callback, owner);
    state = reinterpret_cast<RANSACK_TEXT_PANEL_STATE *>(panel);
    state->shadowColor = (dword)color2;
    state->color = (dword)color;
    return (int)panel;
}

// 0x10003970
int __fastcall RansackParseFormatEx(const char * app, const char * key,
                                    int a3, void * out, int a5, int a6,
                                    int a7, int a8)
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
    const char * layout;
    const char * xToken = 0;
    const char * yToken = 0;
    const char * found;
    const char * rest;
    RANSACK_UI_FORMAT_EX * Format;

    if (!out)
        return 0;
    Format = reinterpret_cast<RANSACK_UI_FORMAT_EX *>(out);
    memset(Format, 0, 0x174);
    Format->color = 6541055;

    layout = lpFileName->GetKey(app, key);
    if (!strlen(layout))
        return 0;

    found = RansackFindToken(layout, aFont_2);
    if (found)
    {
        rest = RansackSplitToken(found, Format->fontName, asc_100185B4);
        sscanf(rest, aDD_2, &Format->fontSize, &scaleFlag);
        if (!scaleFlag && flt_1001BCAC != 0.0f)
            Format->fontSize = (int)((double)Format->fontSize /
                                     (flt_1001BCAC + 0.1f));
    }

    found = RansackFindToken(layout, aTxt_1);
    if (found)
    {
        RansackSplitToken(found, Format->text, asc_100185C8);
        ArgList->MeasureText(Format->fontName, Format->fontSize, a7,
                             Format->text, &width, &height);
        Format->rect.left = 0;
        Format->rect.top = 0;
        Format->rect.right = width;
        Format->rect.bottom = height;
    }

    found = RansackFindToken(layout, aDx_1);
    if (found)
    {
        RansackSplitToken(found, Buffer, asc_100185D0);
        sscanf(Buffer, aD_6, &dxValue);
        scaleX = scaleFlag ? flt_1001BCAC : 1.0f;
        Format->rect.right = (LONG)((double)dxValue * scaleX);
    }

    found = RansackFindToken(layout, aDy_1);
    if (found)
    {
        RansackSplitToken(found, Buffer, asc_100185DC);
        sscanf(Buffer, aD_7, &dyValue);
        scaleY = scaleFlag ? flt_1001BCF0 : 1.0f;
        Format->rect.bottom = (LONG)((double)dyValue * scaleY);
    }

    found = RansackFindToken(layout, aXo);
    if (found)
    {
        xToken = found;
        Format->flags |= 1;
    }
    found = RansackFindToken(layout, aYo);
    if (found)
    {
        yToken = found;
        Format->flags |= 4;
    }
    found = RansackFindToken(layout, aXl);
    if (found)
        xToken = found;
    found = RansackFindToken(layout, aYl);
    if (found)
        yToken = found;
    found = RansackFindToken(layout, aXr);
    if (found)
    {
        xToken = found;
        Format->flags |= 2;
    }
    found = RansackFindToken(layout, aYr);
    if (found)
    {
        yToken = found;
        Format->flags |= 8;
    }

    found = RansackFindToken(layout, aRgb_1);
    if (found)
    {
        sscanf(found, aDDD_8, &red, &green, &blue);
        Format->color = (red & 0xFF) | ((green & 0xFF) << 8) |
                        ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, aRgbfont_1);
    if (found)
    {
        sscanf(found, aDDD_9, &red, &green, &blue);
        ArgList->m_hasAvg = 1;
        ArgList->m_avgR = red;
        ArgList->m_avgG = green;
        ArgList->m_avgB = blue;
    }

    sscanf(xToken, aD_8, &rawX);
    sscanf(yToken, aD_9, &rawY);

    scaleX = scaleFlag ? flt_1001BCAC : 1.0f;
    scaledX = (int)((double)(a5 + rawX) * scaleX);
    Format->x = scaledX;
    scaleY = scaleFlag ? flt_1001BCF0 : 1.0f;
    scaledY = (int)((double)(a6 + rawY) * scaleY);
    Format->y = scaledY;

    finalX = scaledX;
    finalY = scaledY;
    if (Format->flags & 1)
        finalX = (int)((double)finalX - (double)Format->rect.right * 0.5f);
    if (Format->flags & 4)
        finalY = (int)((double)finalY - (double)Format->rect.bottom * 0.5f);
    if (Format->flags & 2)
        finalX -= Format->rect.right;
    if (Format->flags & 8)
        finalY -= Format->rect.bottom;
    OffsetRect(&Format->rect, finalX, finalY);

    if (a8)
    {
        RansackDrawText(ArgList, Format->fontName, Format->fontSize, a3,
                        Format->x, Format->y, Format->flags, a7,
                        Format->color, Format->text);
    }

    ArgList->m_hasAvg = 0;
    return 1;
}

// 0x10003E40
int __fastcall RansackCreateButton(const char * app, const char * key,
                                   int surface, int a4, int a5, int a6,
                                   int callback, int owner, void * slot,
                                   Ransack2D * r2d)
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
    const char * layout;
    const char * found;
    const char * rest;
    const char * suffix;
    dword * surfaceSlot;
    COLORREF * colorPtr;
    dword * surfacePtr;
    int count;
    int i;
    RansackButton * widget;
    RANSACK_BUTTON_STATE * buttonState;
    RANSACK_UI_FORMAT * Format;

    if (!slot)
        return 0;
    Format = reinterpret_cast<RANSACK_UI_FORMAT *>(slot);
    copyCaption2 = (a5 & 0x80000) != 0;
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

    found = RansackFindToken(layout, aFont_0);
    if (found)
    {
        rest = RansackSplitToken(found, fontName, asc_10018638);
        sscanf(rest, aDD_0, &fontSize, &scaleFlag);
        if (!scaleFlag && flt_1001BCAC != 0.0f)
            fontSize = (int)((double)fontSize / (flt_1001BCAC + 0.1f));
    }

    found = RansackFindToken(layout, aFile);
    if (found)
    {
        RansackSplitToken(found, fileName, asc_1001864C);
        if (strlen(fileName))
        {
            suffix = RansackButtonSuffixes[0];
            surfaceSlot = &Format->surfaces[0];
            do
            {
                sprintf(Buffer, ::Format, fileName, suffix);
                image = RansackLoadImage(Buffer, ReturnedString);
                if (image >= 0)
                {
                    dword_1001C040->v07((dword)image, &imageRect);
                    stateSurface = RansackCreateSurface(&imageRect);
                    *surfaceSlot = (dword)stateSurface;
                    RansackBlitImage(stateSurface, image, 0, 0, 0);
                }
                suffix += 20;
                ++surfaceSlot;
            } while (suffix < RansackButtonSuffixes[0] +
                             sizeof(RansackButtonSuffixes));
            dword_1001C040->v07(Format->surfaces[0], &imageRect);
        }
    }

    found = RansackFindToken(layout, aType_0);
    if (found)
    {
        RansackSplitToken(found, Buffer, asc_10018664);
        sscanf(Buffer, aD_3, &Format->type);
    }

    found = RansackFindToken(layout, aTxt1);
    if (found)
        RansackSplitToken(found, Format->head.button.caption2, asc_10018674);

    found = RansackFindToken(layout, aTxt);
    if (found)
    {
        RansackSplitToken(found, Format->head.button.caption, asc_10018680);
        if (copyCaption2)
            strcpy(Format->head.button.caption, savedCaption);
        if (strlen(Format->head.button.caption) <= 1)
            sprintf(Buffer, aS_0, Format->head.button.caption);
        else
            sprintf(Buffer, aASa, Format->head.button.caption);
        ArgList->MeasureText(fontName, fontSize, 0, Buffer, &width, &height);
        rc.left = 0;
        rc.top = 0;
        rc.right = width;
        rc.bottom = height;
        if (Format->type >= 0)
        {
            dword_1001C040->v07(dword_1001B8BC[8 * Format->type], &iconRect);
            rc.right += (int)((double)iconRect.right * 1.2);
            rc.bottom += (int)((double)iconRect.bottom * 1.2);
        }
    }

    styleFlags = a5 & 0xFFF7FFFF;

    found = RansackFindToken(layout, aDx_0);
    if (found)
    {
        sscanf(found, aD_4, &dxValue);
        rc.right = (LONG)((double)dxValue *
                          (scaleFlag ? flt_1001BCAC : 1.0f));
    }

    found = RansackFindToken(layout, aDy_0);
    if (found)
    {
        sscanf(found, aD_5, &dyValue);
        rc.bottom = (LONG)((double)dyValue *
                           (scaleFlag ? flt_1001BCF0 : 1.0f));
    }

    found = RansackFindToken(layout, aRun);
    if (found)
        RansackSplitToken(found, Format->run, asc_100186A8);

    found = RansackFindToken(layout, aRgbn);
    if (found)
    {
        sscanf(found, aDDD_1, &red, &green, &blue);
        colors[0] = (red & 0xFF) | ((green & 0xFF) << 8) |
                    ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, aRgba);
    if (found)
    {
        sscanf(found, aDDD_2, &red, &green, &blue);
        colors[1] = (red & 0xFF) | ((green & 0xFF) << 8) |
                    ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, aRgbd);
    if (found)
    {
        sscanf(found, aDDD_3, &red, &green, &blue);
        colors[2] = (red & 0xFF) | ((green & 0xFF) << 8) |
                    ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, aRgbi);
    if (found)
    {
        sscanf(found, aDDD_4, &red, &green, &blue);
        colors[3] = (red & 0xFF) | ((green & 0xFF) << 8) |
                    ((blue & 0xFF) << 16);
    }

    found = RansackFindToken(layout, aRgbfont);
    if (found)
    {
        sscanf(found, aDDD_5, &red, &green, &blue);
        ArgList->m_hasAvg = 1;
        ArgList->m_avgR = red;
        ArgList->m_avgG = green;
        ArgList->m_avgB = blue;
    }

    if (strlen(fileName))
        rc = imageRect;
    RansackLayoutPositions(layout, &rc, &Format->x, &Format->y);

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
            stateSurface = RansackCreateSurface(&localRect);
            *surfacePtr = (dword)stateSurface;
            RansackBlitRects(stateSurface, surface, &localRect, &rc, 0);
        }
        if (strlen(Format->head.button.caption))
        {
            RansackDrawText(ArgList, fontName, fontSize, (int)*surfacePtr,
                            (int)((localRect.right - localRect.left) / 2),
                            (int)((localRect.bottom - localRect.top) / 2 + 1),
                            5, 0, *colorPtr, Format->head.button.caption);
        }
        if (Format->type >= 0)
        {
            RansackFillRect((int)*surfacePtr, Format->type, localRect.left,
                            localRect.top, localRect.right,
                            localRect.bottom, 0);
        }
        ++colorPtr;
        ++surfacePtr;
        --count;
    } while (count);

    widget = r2d->CreateButton(a4, &rc, styleFlags, a6, callback, owner);
    Format->widget = widget;
    buttonState = reinterpret_cast<RANSACK_BUTTON_STATE *>(widget);
    for (i = 0; i < 4; ++i)
    {
        buttonState->surfaces[i] = Format->surfaces[i];
        buttonState->colors[i] = (dword)colors[i];
    }

    ArgList->m_hasAvg = 0;
    return 1;
}

// 0x10004610
int __fastcall RansackDrawTextBlock(RansackTextPanel * panel,
                                    RansackWindow * window)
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
    const char * scan;
    const char * cursor;
    char ch;
    char * out;
    RANSACK_LINE * line;

    window->m_038 = 1;
    RansackBlitScaled((int)window->m_surfaceB, (int)window->m_flags,
                      &panel->m_rect, 0, 0, 0);

    fontId = ArgList->GetFont(panel->m_fontName, panel->m_fontSize);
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
                    lineY = top + centerY +
                            panel->m_lineHeight *
                            (lineIndex - panel->m_topLine);
                    RansackDrawText(ArgList, panel->m_fontName,
                                    panel->m_fontSize,
                                    (int)window->m_surfaceB,
                                    panel->m_rect.left, lineY, 0, 1,
                                    panel->m_color, aS_12, destination);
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
                            }
                            while (ch != ' ' && ch != '\n' && ch != '\r' &&
                                   strlen(scan) != 0);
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
                                ArgList->MeasureFont(fontId, word,
                                                     &words.widths[wordCount],
                                                     0);
                                ++wordCount;
                                totalWidth +=
                                    (float)words.widths[wordCount - 1];
                            }
                        }
                        while (strlen(scan));
                    }

                    spacing = 0.0f;
                    if (wordCount > 1)
                    {
                        spacing = ((float)(panel->m_rect.right -
                                           panel->m_rect.left) -
                                   totalWidth - (float)wordCount) /
                                  (float)(wordCount - 1);
                    }

                    xOffset = 0.0f;
                    currentLine = lineIndex;
                    for (wordIndex = 0; wordIndex < wordCount; ++wordIndex)
                    {
                        wordLength = words.lengths[wordIndex];
                        strncpy(word, words.starts[wordIndex], wordLength);
                        word[wordLength] = 0;
                        lineY = top + centerY +
                                panel->m_lineHeight *
                                (currentLine - panel->m_topLine);
                        x = (int)((double)panel->m_rect.left +
                                  (double)xOffset);
                        RansackDrawText(ArgList, panel->m_fontName,
                                        panel->m_fontSize,
                                        (int)window->m_surfaceB,
                                        x, lineY, 0, 1,
                                        panel->m_color, aS_13, word);
                        xOffset = (float)words.widths[wordIndex] +
                                  spacing + xOffset;
                    }
                }
            }
            ++lineIndex;
            result = panel->m_topLine + panel->m_visibleLines;
        }
        while (lineIndex < result);
    }
    return result;
}

// 0x100049E0
int __fastcall RansackCreateTextBox(const char * app, const char * key,
                                    void * surface, Ransack2D * r2d, int a5,
                                    void * desc, int callback, int owner)
{
    int selector = -1;
    int v30;
    int v32;
    int v31;
    int xPos;
    int yPos;
    int bottom;
    int top;
    double offset;
    RECT rectA;
    RECT rectB;
    RECT box;
    RECT rc1;
    RECT rc2;
    RECT r36;
    RECT r37;
    RECT r38;
    const char * text;
    RansackEditBox * edit;
    RANSACK_EDITBOX_LAYOUT * layout;

    layout = reinterpret_cast<RANSACK_EDITBOX_LAYOUT *>(desc);
    text = lpFileName->GetKey(app, key);
    sscanf(text, aDDDD_1, &selector, &v30, &v32, &v31);
    dword_1001C040->v07(dword_1001BE4C, &rectA);
    dword_1001C040->v07(dword_1001BE60, &rectB);

    if (selector == -2)
        offset = -0.6f;
    else
        offset = (double)rectA.right + 0.6f;

    xPos = (int)((double)v30 * flt_1001BCAC - offset);
    yPos = (int)((double)v32 * flt_1001BCF0);
    bottom = (int)((double)v31 * flt_1001BCF0 - 0.6f -
                   (double)rectB.bottom);
    top = yPos + rectA.bottom + 1;

    layout->unk_04 = xPos;
    layout->unk_0C = xPos;
    layout->unk_08 = yPos;
    layout->unk_10 = bottom;
    layout->unk_14 = xPos;
    layout->unk_18 = top;
    layout->unk_4C = bottom - top;

    box.left = xPos;
    box.top = top;
    box.right = xPos + rectA.right;
    box.bottom = bottom;

    edit = r2d->CreateEditBox(a5, &box, 10, callback, owner);

    rc1 = rectA;
    OffsetRect(&rc1, layout->unk_04, layout->unk_08);
    rc2 = rectB;
    OffsetRect(&rc2, layout->unk_0C, layout->unk_10);
    r2d->AttachEditBoxButtons(edit, &rc1, &rc2, 0, 7);

    if (selector == -1)
    {
        dword_1001C040->v07(dword_1001BD24, &r36);
        dword_1001C040->v07(dword_1001BD28, &r37);
        dword_1001C040->v07(dword_1001BD2C, &r38);
    }
    if (selector == -2)
    {
        dword_1001C040->v07(dword_1001BD44, &r38);
        dword_1001C040->v07(dword_1001BD48, &r37);
        dword_1001C040->v07(dword_1001BD4C, &r36);
    }
    if (selector >= 0)
    {
        RansackFillRect((int)surface, 2, rc1.left - 7, rc1.top - 7,
                        rc2.right + 7, rc2.bottom + 7, 0);
    }
    return (int)edit;
}
