#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "STATUS.h"

// 0x100049D0
int __fastcall STATUS_GetIniRect(const char * app, const char * key, int a3,
                                 int dx, int dy, int surface, RECT * out)
{
    const char * value = lpFileName->GetString(app, key);
    if (strlen(value))
    {
        int vals[5];
        sscanf(value, aDDDDD_0, &vals[0], &vals[1], &vals[2], &vals[3],
               &vals[4]);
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
void __fastcall STATUS_ParseRect(const char * value, RECT * rect, int * outX, int * outY)
{
    int v10 = 0;
    int v11 = 0;
    int v12 = 0;
    int v6 = 0;
    int v7 = 0;
    char buffer[256];
    const char * mark;

    mark = FindMarker(value, aXo);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_comma_21b38);
        sscanf(buffer, aD_25, &v12);
        v11 = rect->right / 2;
        v6 = (int)((double)v12 * g_scaleXBase - (double)v11);
    }
    else
    {
        v6 = v11;
    }
    mark = FindMarker(value, aYo);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_comma_21b44);
        sscanf(buffer, aD_26, &v10);
        v11 = rect->bottom / 2;
        v7 = (int)((double)v10 * g_scaleYBase - (double)v11);
    }
    else
    {
        v7 = v11;
    }
    mark = FindMarker(value, aXl);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_comma_21b50);
        sscanf(buffer, aD_27, &v12);
        v6 = (int)((double)v12 * g_scaleXBase);
    }
    mark = FindMarker(value, aYl);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_comma_21b5c);
        sscanf(buffer, aD_28, &v10);
        v7 = (int)((double)v10 * g_scaleYBase);
    }
    mark = FindMarker(value, aXr);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_comma_21b68);
        sscanf(buffer, aD_29, &v12);
        v6 = (int)((double)v12 * g_scaleXBase - (double)rect->right);
    }
    mark = FindMarker(value, aYr);
    if (mark)
    {
        STATUS_CutToken(mark, buffer, g_comma_21b74);
        sscanf(buffer, aD_30, &v10);
        v7 = (int)((double)v10 * g_scaleYBase - (double)rect->bottom);
    }
    *outX = v6;
    *outY = v7;
}

// 0x100054E0
int __fastcall STATUS_CreateText(const char * app, const char * key, int surface,
                                 STATUS_ITEM_DESC * desc)
{
    int v23 = 0;
    int v24 = 0;
    int v30 = 1;
    int color = 40191;
    int v27, v28, v25;
    int v32 = 0;
    int v33 = 0;
    RECT rc;
    RECT v34;
    RECT v35;
    char String1[256];
    char buf[256];
    const char * value;
    const char * mark;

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
        const char * rest = STATUS_CutToken(mark, String1, g_comma_21b84);
        sscanf(rest, aDD_0, &v23, &v30);
        if (!v30 && g_scaleXBase != 0.0f)
            v23 = (int)((double)v23 / ((double)g_scaleXBase + 0.1));
    }
    mark = FindMarker(value, aFile);
    if (mark)
    {
        STATUS_CutToken(mark, buf, g_quote_21b98);
        int handle = LoadCachedImage(buf, ReturnedString);
        desc->m_surfaces[0] = handle;
        g_api2d->v07(handle, &v35);
        v24 = 1;
    }
    mark = FindMarker(value, aRgb);
    if (mark)
    {
        sscanf(mark, aDDD_2, &v27, &v28, &v25);
        color = (v27 & 0xFF) | ((v28 & 0xFF) << 8) | ((v25 & 0xFF) << 16);
    }
    mark = FindMarker(value, aTxt);
    if (mark)
    {
        STATUS_CutToken(mark, desc->m_text, g_quote_21bb8);
        ArgList->Measure(String1, v23, 0, desc->m_text, &v32, &v33);
        v34.left = 0;
        v34.top = 0;
        v34.right = v32;
        v34.bottom = v33;
    }
    mark = FindMarker(value, aRun);
    if (mark)
    {
        STATUS_CutToken(mark, desc->m_fontName, g_quote_21bc4);
        _strlwr(desc->m_fontName);
    }
    mark = FindMarker(value, aRgbfont);
    if (mark)
    {
        sscanf(mark, aDDD_3, &v27, &v28, &v25);
        ArgList->m_hasAvg = 1;
        ArgList->m_avgR = v27;
        ArgList->m_avgG = v28;
        ArgList->m_avgB = v25;
    }
    if (v24)
    {
        if (surface >= 0)
        {
            rc = v35;
            STATUS_ParseRect(value, &rc, &desc->m_dx, &desc->m_dy);
            OffsetRect(&rc, desc->m_dx, desc->m_dy);
            BlitImageRect(surface, desc->m_surfaces[0], &rc, 1);
        }
    }
    else if (!strlen(desc->m_text))
    {
        return 1;
    }

    rc = v34;
    STATUS_ParseRect(value, &rc, &desc->m_dx, &desc->m_dy);
    value = (const char *)desc->m_surfaces[0];
    if (strlen(desc->m_text))
    {
        int oldSurface = desc->m_surfaces[0];
        int newSurface = CreateSurface(&rc);
        desc->m_surfaces[0] = newSurface;
        if (v24)
            BlitImageAuto(newSurface, oldSurface, 0, 0, 0);
    }
    OffsetRect(&rc, desc->m_dx, desc->m_dy);
    STATUS_DrawText(ArgList, String1, v23, desc->m_surfaces[0], 0, 0, 0, 0,
                    color, desc->m_text);
    if (surface >= 0)
        STATUS_DrawText(ArgList, String1, v23, surface, desc->m_dx, desc->m_dy,
                        0, 0, color, desc->m_text);
    ArgList->m_hasAvg = 0;
    return 1;
}

// 0x100058F0
CEdit * __fastcall STATUS_CreateEdit(const char * app, const char * key,
                                     int surface, int a4, int callback,
                                     void * thisArg, STATUS_UI_WRAPPER * wrapper)
{
    int v7 = 13565951;
    int v8 = 13565951;
    int v18 = 1;
    int v23 = -1;
    int v24 = 1;
    int v21 = 0;
    int v20, v19, v22;
    int v28 = 0;
    int v27 = 0;
    RECT rc;
    RECT v30;
    char Buffer[256];
    char fontName[256];
    const char * value;
    const char * mark;
    int v25 = 0;
    int dy = 0;

    value = lpFileName->GetString(app, key);
    if (!strlen(value))
        return 0;

    mark = FindMarker(value, aFont_0);
    if (mark)
    {
        const char * rest = STATUS_CutToken(mark, fontName, g_comma_21be8);
        sscanf(rest, aDD_1, &v21, &v18);
        if (!v18 && g_scaleXBase != 0.0f)
            v21 = (int)((double)v21 / ((double)g_scaleXBase + 0.1));
    }
    mark = FindMarker(value, aType_1);
    if (mark)
    {
        STATUS_CutToken(mark, Buffer, g_comma_21bfc);
        sscanf(Buffer, aD_31, &v23);
    }
    mark = FindMarker(value, aShadow);
    if (mark)
    {
        STATUS_CutToken(mark, Buffer, g_comma_21c0c);
        sscanf(Buffer, aD_32, &v24);
    }
    rc.left = 0;
    rc.top = 0;
    rc.right = 0;
    rc.bottom = 0;
    mark = FindMarker(value, aDx);
    if (mark)
    {
        STATUS_CutToken(mark, Buffer, g_quote_21c18);
        sscanf(Buffer, aD_33, &v28);
        rc.right = (int)((double)v28 * (v18 ? g_scaleXBase : 1.0));
    }
    mark = FindMarker(value, aDy);
    if (mark)
    {
        STATUS_CutToken(mark, Buffer, g_quote_21c24);
        sscanf(Buffer, aD_34, &v27);
        rc.bottom = (int)((double)v27 * (v18 ? g_scaleYBase : 1.0));
    }
    mark = FindMarker(value, aRgb_0);
    if (mark)
    {
        sscanf(mark, aDDD_4, &v20, &v19, &v22);
        v7 = (v20 & 0xFF) | ((v19 & 0xFF) << 8) | ((v22 & 0xFF) << 16);
    }
    mark = FindMarker(value, aRgb1);
    if (mark)
    {
        sscanf(mark, aDDD_5, &v22, &v19, &v20);
        v8 = (v22 & 0xFF) | ((v19 & 0xFF) << 8) | ((v20 & 0xFF) << 16);
    }
    STATUS_ParseRect(value, &rc, &v25, &dy);
    OffsetRect(&rc, v25, dy);
    if (v23 >= 0)
        g_api2d->v07(g_field25658[v23 * 8], &v30);
    if (v24)
        BlitImageRect(surface, g_textureTrans, &rc, 1);
    CEdit * edit = wrapper->CreateEdit(a4, &rc, ArgList, fontName, v21, surface,
                                       callback, (int)thisArg);
    edit->m_color = v7;
    edit->m_48 = v8;
    return edit;
}

// 0x10005C40
int __fastcall STATUS_CreateLabel(const char * app, const char * key, int surface,
                                  STATUS_LABEL_DESC * desc, int a5, int a6,
                                  int a7, int a8)
{
    int v38 = 1;
    int v37, v41, v42, v43, v44, v45, v46, v47, v48;
    char Buffer[256];
    const char * value;
    const char * mark;
    int v40 = 0;
    int v39 = 0;

    if (!desc)
        return 0;
    memset(desc, 0, 0x174);
    desc->m_color = 6541055; // 0x63CEFF
    value = lpFileName->GetString(app, key);
    if (!strlen(value))
        return 0;

    mark = FindMarker(value, aFont_1);
    if (mark)
    {
        const char * rest = STATUS_CutToken(mark, desc->m_fontName, g_comma_21c5c);
        sscanf(rest, aDD_2, &desc->m_fontSize, &v38);
        if (!v38 && g_scaleXBase != 0.0f)
            desc->m_fontSize = (int)((double)desc->m_fontSize /
                                     ((double)g_scaleXBase + 0.1));
    }
    mark = FindMarker(value, aTxt_0);
    if (mark)
    {
        STATUS_CutToken(mark, desc->m_text, g_quote_21c70);
        ArgList->Measure(desc->m_fontName, desc->m_fontSize, a7, desc->m_text,
                         &v44, &v46);
        desc->m_rect.left = 0;
        desc->m_rect.top = 0;
        desc->m_rect.right = v44;
        desc->m_rect.bottom = v46;
    }
    mark = FindMarker(value, aDx_0);
    if (mark)
    {
        STATUS_CutToken(mark, Buffer, g_quote_21c78);
        sscanf(Buffer, aD_35, &v43);
        desc->m_rect.right = (int)((double)v43 *
                                   (v38 ? g_scaleXBase : 1.0));
    }
    mark = FindMarker(value, aDy_0);
    if (mark)
    {
        STATUS_CutToken(mark, Buffer, g_quote_21c84);
        sscanf(Buffer, aD_36, &v42);
        desc->m_rect.bottom = (int)((double)v42 *
                                    (v38 ? g_scaleYBase : 1.0));
    }
    mark = FindMarker(value, aXo_0);
    if (mark)
    {
        v40 = (int)mark;
        desc->m_flags |= 1;
    }
    mark = FindMarker(value, aYo_0);
    if (mark)
    {
        v39 = (int)mark;
        desc->m_flags |= 4;
    }
    mark = FindMarker(value, aXl_0);
    if (mark)
        v40 = (int)mark;
    mark = FindMarker(value, aYl_0);
    if (mark)
        v39 = (int)mark;
    mark = FindMarker(value, aXr_0);
    if (mark)
    {
        v40 = (int)mark;
        desc->m_flags |= 2;
    }
    mark = FindMarker(value, aYr_0);
    if (mark)
    {
        v39 = (int)mark;
        desc->m_flags |= 8;
    }
    mark = FindMarker(value, aRgb_1);
    if (mark)
    {
        sscanf(mark, aDDD_6, &v37, &v41, &v48);
        desc->m_color = (v37 & 0xFF) | ((v41 & 0xFF) << 8) | ((v48 & 0xFF) << 16);
    }
    mark = FindMarker(value, aRgbfont_0);
    if (mark)
    {
        sscanf(mark, aDDD_7, &ArgList->m_avgR, &ArgList->m_avgG, &ArgList->m_avgB);
        ArgList->m_hasAvg = 1;
    }
    sscanf((const char *)v40, aD_37, &v45);
    sscanf((const char *)v39, aD_38, &v47);
    int x = (int)((double)(a5 + v45) * (v38 ? g_scaleXBase : 1.0));
    int y = (int)((double)(a6 + v47) * (v38 ? g_scaleYBase : 1.0));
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
    if (a8)
        STATUS_DrawText(ArgList, desc->m_fontName, desc->m_fontSize, surface,
                        desc->m_x, desc->m_y, (char)flags, (char)a7,
                        desc->m_color, desc->m_text);
    ArgList->m_hasAvg = 0;
    return 1;
}

// 0x10006110
int __fastcall STATUS_CreateButton(const char * app, const char * key,
                                   int surface, int id, int a5, int a6,
                                   int callback, void * thisArg,
                                   STATUS_ITEM_DESC * desc,
                                   STATUS_UI_WRAPPER * wrapper)
{
    int v46 = 0;
    int v47 = 1;
    int v44 = 0;
    int v55 = 48639;
    int v56 = 0xFFFFFF;
    int v57 = 33510;
    int v58 = 25780;
    int v43, v42, v41;
    int v53 = 0, v59 = 0;
    int v54 = 0, v60 = 0;
    int v61valid = 0;
    RECT rc;
    RECT v61;
    char Buffer[256];
    char String1[256];
    char v66[256];
    char v68[256];
    const char * value;
    const char * mark;

    if (!desc)
        return 0;
    rc.left = 0; rc.top = 0; rc.right = 0; rc.bottom = 0;
    if (a5 & 0x80000)
        strcpy(v68, desc->m_altText);
    memset(desc, 0, 0x1D0);
    v66[0] = 0;
    value = lpFileName->GetString(app, key);
    if (!strlen(value))
        return 0;

    desc->m_type = -1;
    mark = FindMarker(value, aFont_2);
    if (mark)
    {
        const char * rest = STATUS_CutToken(mark, String1, g_comma_21ce0);
        sscanf(rest, aDD_3, &v46, &v47);
        if (!v47 && g_scaleXBase != 0.0f)
            v46 = (int)((double)v46 / ((double)g_scaleXBase + 0.1));
    }
    mark = FindMarker(value, aFile_0);
    if (mark)
    {
        STATUS_CutToken(mark, v66, g_quote_21cf4);
        if (strlen(v66))
        {
            int i = 0;
            for (i = 0; i < 4; ++i)
            {
                char * suffix = g_stateSuffixes[i];
                sprintf(Buffer, aSSTga, v66, suffix);
                int handle = LoadCachedImage(Buffer, ReturnedString);
                if (handle >= 0)
                {
                    g_api2d->v07(handle, &v61);
                    int surf = CreateSurface(&v61);
                    desc->m_surfaces[i] = surf;
                    BlitImageAuto(surf, handle, 0, 0, 0);
                }
            }
            g_api2d->v07(desc->m_surfaces[0], &v61);
            v61valid = 1;
        }
    }
    mark = FindMarker(value, aType_2);
    if (mark)
    {
        STATUS_CutToken(mark, Buffer, g_comma_21d0c);
        sscanf(Buffer, aD_39, &desc->m_type);
    }
    mark = FindMarker(value, aTxt1);
    if (mark)
        STATUS_CutToken(mark, desc->m_altText, g_quote_21d1c);
    mark = FindMarker(value, aTxt_1);
    if (mark)
    {
        STATUS_CutToken(mark, desc->m_text, g_quote_21d28);
        if (a5 & 0x80000)
            strcpy(desc->m_text, v68);
        if (strlen(desc->m_text) <= 1)
            sprintf(Buffer, aS_5, desc->m_text);
        else
            sprintf(Buffer, aASa, desc->m_text);
        ArgList->Measure(String1, v46, 0, Buffer, &v54, &v60);
        rc.left = 0;
        rc.top = 0;
        rc.right = v54;
        rc.bottom = v60;
        if (desc->m_type >= 0)
        {
            RECT typeRect;
            g_api2d->v07(g_field25658[desc->m_type * 8], &typeRect);
            rc.right += (int)((double)typeRect.right * 1.2);
            rc.bottom += (int)((double)typeRect.bottom * 1.2);
        }
        v59 = 0;
    }
    int flags = a5 & 0xFFF7FFFF;
    mark = FindMarker(value, aDx_1);
    if (mark)
    {
        sscanf(mark, aD_40, &v53);
        rc.right = (int)((double)v53 * (v47 ? g_scaleXBase : 1.0));
    }
    mark = FindMarker(value, aDy_1);
    if (mark)
    {
        sscanf(mark, aD_41, &v59);
        rc.bottom = (int)((double)v59 * (v47 ? g_scaleYBase : 1.0));
    }
    mark = FindMarker(value, aRun_0);
    if (mark)
        STATUS_CutToken(mark, desc->m_fontName, g_quote_21d50);
    mark = FindMarker(value, aRgbn);
    if (mark)
    {
        sscanf(mark, aDDD_8, &v43, &v42, &v41);
        v55 = (v43 & 0xFF) | ((v42 & 0xFF) << 8) | ((v41 & 0xFF) << 16);
    }
    mark = FindMarker(value, aRgba);
    if (mark)
    {
        sscanf(mark, aDDD_9, &v43, &v42, &v41);
        v56 = (v43 & 0xFF) | ((v42 & 0xFF) << 8) | ((v41 & 0xFF) << 16);
    }
    mark = FindMarker(value, aRgbd);
    if (mark)
    {
        sscanf(mark, aDDD_10, &v43, &v42, &v41);
        v57 = (v43 & 0xFF) | ((v42 & 0xFF) << 8) | ((v41 & 0xFF) << 16);
    }
    mark = FindMarker(value, aRgbi);
    if (mark)
    {
        sscanf(mark, aDDD_11, &v43, &v42, &v41);
        v58 = (v43 & 0xFF) | ((v42 & 0xFF) << 8) | ((v41 & 0xFF) << 16);
    }
    mark = FindMarker(value, aRgbfont_1);
    if (mark)
    {
        sscanf(mark, aDDD_12, &v43, &v42, &v41);
        ArgList->m_hasAvg = 1;
        ArgList->m_avgR = v43;
        ArgList->m_avgG = v42;
        ArgList->m_avgB = v41;
    }
    if (strlen(v66))
        rc = v61;
    else
    {
        rc.left = 0;
        rc.top = 0;
        rc.right = v54;
        rc.bottom = v60;
    }
    STATUS_ParseRect(value, &rc, &desc->m_dx, &desc->m_dy);
    RECT leftRect;
    leftRect.left = rc.left;
    leftRect.top = rc.top;
    leftRect.right = rc.right;
    leftRect.bottom = rc.bottom + 1;
    rc.bottom++;
    OffsetRect(&rc, desc->m_dx, desc->m_dy);

    int colors[4];
    colors[0] = v55;
    colors[1] = v56;
    colors[2] = v57;
    colors[3] = v58;
    int i;
    for (i = 0; i < 4; ++i)
    {
        if (!strlen(v66))
        {
            int surf = CreateSurface(&leftRect);
            desc->m_surfaces[i] = surf;
            DrawImageRaw(surf, surface, &leftRect, &rc, 0);
        }
        if (strlen(desc->m_text))
            STATUS_DrawText(ArgList, String1, v46, desc->m_surfaces[i],
                            (rc.right - rc.left) / 2,
                            (rc.bottom - rc.top) / 2 + 1, 5, 0, colors[i],
                            desc->m_text);
    }
    CButton * btn = wrapper->CreateButton(id, &rc, flags, a6, callback,
                                          (dword)thisArg);
    desc->m_control = btn;
    for (i = 0; i < 4; ++i)
    {
        btn->m_btnColors[i] = colors[i];
        btn->m_btnSurfaces[i] = desc->m_surfaces[i];
    }
    ArgList->m_hasAvg = 0;
    return 1;
}
