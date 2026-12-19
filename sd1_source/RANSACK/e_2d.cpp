#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "RANSACK_2d.h"
#include "RANSACK_path.h"
#include "RANSACK_win.h"

// Extra module global used by 0x1000E160 (not in RANSACK.h).
dword dword_10019C10 = 3000;

// ---------------------------------------------------------------------------
// Ransack2D manager (0x838 bytes).
// ---------------------------------------------------------------------------
Ransack2D::Ransack2D(RANSACK_API * api, void * cookie)
{
    dword_1001C0A4 = (dword)api;
    m_api = api;
    dword_1001C0A8 = (dword)api->v59(api->v50(1));
    dword_1001C0AC = (dword)api->v59(api->v50(3));
    dword_1001C0A0 = (dword)api->v60((dword)-1);
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
    m_modal = 0;
    m_closeFlag = 0;
    m_viewportX = 0;
    m_viewportY = 0;
    m_cookie = cookie;
}

Ransack2D::~Ransack2D()
{
    int count = m_widgetCount;
    for (int i = 0; i < count; ++i)
    {
        if (m_widgets[i])
        {
            delete m_widgets[i];
            count = m_widgetCount;
        }
    }
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
}

void Ransack2D::SetViewport(int x, int y)
{
    m_viewportX = x;
    m_viewportY = y;
}

RansackButton * Ransack2D::CreateButton(int a2, RECT * rc, int a4, int a5,
                                       int a6, int a7)
{
    RansackButton * w = new RansackButton(m_owner);
    if (!w)
        return 0;
    if (!w->Setup(a2, (int *)rc, a4, a5, a6, a7))
    {
        static_cast<RansackControl *>(w)->~RansackControl();
        operator delete(w);
        return 0;
    }
    int index = m_widgetCount;
    m_widgets[index] = w;
    RansackControl * slot = m_widgets[index];
    m_widgetCount = index + 1;
    slot->m_type = 0;
    return w;
}

RansackTextPanel * Ransack2D::CreateTextPanel(int a2, RECT * rc,
                                              RansackFont * font,
                                              const char * fontName,
                                              int fontSize, int surface,
                                              int callback, int user)
{
    RansackTextPanel * w = new RansackTextPanel;
    if (!w)
        return 0;
    w->m_font = font;
    if (!w->Setup(a2, (int *)rc, fontName, fontSize, surface, callback, user))
    {
        static_cast<RansackControl *>(w)->~RansackControl();
        operator delete(w);
        return 0;
    }
    int index = m_widgetCount;
    m_widgets[index] = w;
    RansackControl * slot = m_widgets[index];
    m_widgetCount = index + 1;
    slot->m_type = 2;
    return w;
}

RansackEditBox * Ransack2D::CreateEditBox(int a2, RECT * rc, int a4,
                                          int a5, int a6)
{
    RansackEditBox * w = new RansackEditBox;
    if (!w)
        return 0;
    w->m_28 |= 0x10;
    if (!w->Setup(a2, rc, a4, a5, a6))
    {
        w->Reset();
        operator delete(w);
        return 0;
    }
    int index = m_widgetCount;
    m_widgets[index] = w;
    RansackControl * slot = m_widgets[index];
    m_widgetCount = index + 1;
    slot->m_type = 1;
    return w;
}

void Ransack2D::AttachEditBoxButtons(RansackEditBox * edit, RECT * rc1,
                                     RECT * rc2, int a5, int a6)
{
    if (!edit)
        return;
    int count = m_widgetCount;
    int found = 0;
    int i;
    for (i = 0; i < count; ++i)
    {
        if (m_widgets[i] == edit)
        {
            found = 1;
            break;
        }
    }
    if (!found)
        return;

    int flags = a6 | 0x10;
    RansackButton * up = 0;
    RansackButton * down = 0;

    RansackButton * b1 = new RansackButton(m_owner);
    if (b1)
    {
        if (b1->Setup(0, (int *)rc1, a5, flags, 0, (int)edit))
        {
            up = b1;
            int idx = m_widgetCount;
            m_widgets[idx] = b1;
            RansackControl * slot = m_widgets[idx];
            m_widgetCount = idx + 1;
            slot->m_type = 0;
            edit->m_scrollUp = b1;
            b1->SetSize(60);
        }
        else
        {
            static_cast<RansackControl *>(b1)->~RansackControl();
            operator delete(b1);
        }
    }
    if (!up)
        edit->m_scrollUp = 0;

    RansackButton * b2 = new RansackButton(m_owner);
    if (b2)
    {
        if (b2->Setup(1, (int *)rc2, a5, flags, 0, (int)edit))
        {
            down = b2;
            int idx = m_widgetCount;
            m_widgets[idx] = b2;
            RansackControl * slot = m_widgets[idx];
            m_widgetCount = idx + 1;
            slot->m_type = 0;
            edit->m_scrollDown = b2;
            b2->SetSize(60);
        }
        else
        {
            static_cast<RansackControl *>(b2)->~RansackControl();
            operator delete(b2);
        }
    }
    if (!down)
        edit->m_scrollDown = 0;
}

int Ransack2D::Reset()
{
    int result = m_modal;
    if (result)
    {
        m_closeFlag = 1;
        return result;
    }
    if (m_callback)
        m_callback(this, 0);
    int count = m_widgetCount;
    for (int i = 0; i < count; ++i)
    {
        RansackControl * w = m_widgets[i];
        w->m_24 = 0;
        w->GetCallback();
        count = m_widgetCount;
    }
    m_closeFlag = 0;
    return count;
}

int Ransack2D::SetModal(int mode)
{
    POINT pt;
    pt.x = 3000;
    pt.y = 3000;
    if (mode == 0 && m_modal == 1)
    {
        m_modal = 0;
        if (m_callback)
            m_callback(this, 0);
        if (m_modal)
        {
            m_closeFlag = 1;
        }
        else
        {
            if (m_callback)
                m_callback(this, 0);
            int count = m_widgetCount;
            for (int i = 0; i < count; ++i)
            {
                RansackControl * w = m_widgets[i];
                w->m_24 = 0;
                w->GetCallback();
                count = m_widgetCount;
            }
            m_closeFlag = 0;
        }
    }
    m_modal = mode;
    return ProcessEvent(&pt, 512, 3000, 3000);
}

int Ransack2D::ProcessEvent(POINT * pt, int event, int a4, int a5)
{
    if (m_widgetCount <= 0)
        return 1;
    if (m_modal)
        return 1;

    POINT p;
    p.x = pt->x - m_viewportX;
    p.y = pt->y - m_viewportY;

    if (m_closeFlag)
    {
        if (m_callback)
            m_callback(this, 0);
        int count = m_widgetCount;
        for (int i = 0; i < count; ++i)
        {
            RansackControl * w = m_widgets[i];
            w->m_24 = 0;
            w->GetCallback();
            count = m_widgetCount;
        }
        m_closeFlag = 0;
    }

    if (event > 0x200)
    {
        if (event == 0x201)
        {
            int count = m_widgetCount;
            m_mouseDown = 1;
            for (int i = 0; i < count; ++i)
            {
                RansackControl * w = m_widgets[i];
                if (w->Process(&p, 513, a4, a5))
                {
                    if (m_active >= 0 && m_active != i)
                    {
                        RansackControl * old = m_widgets[m_active];
                        old->OnEvent();
                    }
                    m_active = i;
                    if (w->m_type != 2)
                        break;
                }
            }
        }
        else if (event == 0x202)
        {
            m_mouseDown = 0;
            int active = m_active;
            if (active >= 0)
            {
                RansackControl * w = m_widgets[active];
                w->Process(&p, 514, a4, a5);
                if (w->m_type != 2)
                    m_active = -1;
            }
            else
            {
                int count = m_widgetCount;
                if (count > 0)
                {
                    for (int i = 0; i < count; ++i)
                        m_widgets[i]->Process(&p, 514, a4, a5);
                }
            }
        }
        else if (event == 0x204)
        {
            int count = m_widgetCount;
            for (int i = 0; i < count; ++i)
                m_widgets[i]->Process(&p, 516, a4, a5);
        }
        else
        {
            int active = m_active;
            if (active >= 0)
                m_widgets[active]->Process(&p, event, a4, a5);
        }
    }
    else if (event == 512)
    {
        if (m_moveX != p.x || m_moveY != p.y)
        {
            int active = m_active;
            if (active < 0 || m_widgets[active]->m_type == 2)
            {
                int count = m_widgetCount;
                for (int i = 0; i < count; ++i)
                    m_widgets[i]->Process(&p, 512, a4, a5);
            }
            else
            {
                m_widgets[active]->Process(&p, 512, a4, a5);
            }
            m_moveX = p.x;
            m_moveY = p.y;
        }
    }
    else if (event > 0x102)
    {
        if (event == 0x113)
        {
            int active = m_active;
            if (active >= 0)
            {
                RansackControl * w = m_widgets[active];
                if (w->m_28 & 0x10)
                    w->Process(&p, 0x113, a4, a5);
            }
        }
        else
        {
            int active = m_active;
            if (active >= 0)
                m_widgets[active]->Process(&p, event, a4, a5);
        }
    }
    else if (event == 0x102)
    {
        int active = m_active;
        if (active >= 0)
            m_widgets[active]->Process(&p, 0x102, a4, a5);
    }
    else if (event == 0x0F)
    {
        int count = m_widgetCount;
        for (int i = 0; i < count; ++i)
            m_widgets[i]->Process(&p, 15, a4, a5);
    }
    else if (event == 0x100)
    {
        int active = m_active;
        if (active >= 0)
            m_widgets[active]->Process(&p, 0x100, a4, a5);
        if (a4 == 9)
        {
            int count = m_widgetCount;
            if (count >= 0)
            {
                int step = 0;
                while (1)
                {
                    int next = m_active + step + 1;
                    if (next >= count)
                        next -= count;
                    RansackControl * w = m_widgets[next];
                    if (w->m_type == 2 && w->m_50 != 0)
                    {
                        if (m_active >= 0)
                            m_widgets[m_active]->OnEvent();
                        m_active = next;
                        break;
                    }
                    ++step;
                    if (step > count)
                        break;
                }
            }
        }
    }
    else
    {
        int active = m_active;
        if (active >= 0)
            m_widgets[active]->Process(&p, event, a4, a5);
    }

    m_drawX = p.x;
    m_drawY = p.y;
    return 1;
}

// ---------------------------------------------------------------------------
// 2D / file helpers.
// ---------------------------------------------------------------------------
int __fastcall RansackRegisterApi2D(RANSACK_API2D * api2d)
{
    dword_1003E814 = api2d;
    for (int i = 0; i < 0x400; ++i)
        dword_1003C108[i] = (dword)-1234;
    return -1234;
}

void __fastcall RansackSetCurrentSurface(dword surface)
{
    dword_10019C1C = surface;
}

void __stdcall RansackSetScale(float sx, float sy)
{
    flt_10019C14 = sx;
    flt_10019C18 = sy;
}

int __fastcall RansackFileExists(const char * name)
{
    FILE * f = fopen(name, aR);
    if (!f)
        return 0;
    fclose(f);
    return 1;
}

void RansackBlitBackground()
{
    if ((int)dword_10019C08 < 0)
        return;
    RECT src;
    dword_1003E814->v07(dword_10019C08, &src);
    RECT dst = src;
    OffsetRect(&dst, (int)dword_10019C0C, (int)dword_10019C10);
    RansackClipScreenRects(&src, &dst);
    dword_1003E814->v05(0, dword_10019C1C, dword_10019C08, &dst, &src, 0);
}

void __fastcall RansackScaleRect(RECT * rc)
{
    rc->left = (int)((double)rc->left * (double)flt_10019C14);
    rc->right = (int)((double)rc->right * (double)flt_10019C14);
    rc->top = (int)((double)rc->top * (double)flt_10019C18);
    rc->bottom = (int)((double)rc->bottom * (double)flt_10019C18);
}

int __fastcall RansackLoadImageVariant(const char * name, const char * suffix,
                                       const char * prefix)
{
    char base[256];
    char buffer[256];
    if (name)
    {
        char * dst = base;
        const char * src = name;
        char delim = byte_10019C38;
        if (*src)
        {
            do
            {
                char c = *src;
                if (c == delim)
                    break;
                *dst++ = c;
                ++src;
            }
            while (*src);
        }
        *dst = 0;
    }
    else
    {
        base[0] = 0;
    }
    sprintf(buffer, aSS, base, suffix);
    return RansackLoadImage(buffer, prefix);
}

void RansackReleaseSurfaces()
{
    for (int i = 0; i < (int)dword_1003D108; ++i)
    {
        if ((int)dword_1003C108[i] >= 0)
            dword_1003E814->v08(dword_1003C108[i]);
    }
    if ((int)dword_10019C08 >= 0)
        dword_1003E814->v08(dword_10019C08);
    dword_1003D108 = 0;
}

int __fastcall RansackCreateSurface(RECT * rc)
{
    int result = (int)dword_1003E814->v02(rc);
    if (result >= 0)
    {
        dword index = dword_1003D108;
        dword_1003C108[index] = (dword)result;
        dword_1003D108 = index + 1;
    }
    return result;
}

int __fastcall RansackCreateImage(const char * name, const char * prefix)
{
    char path[256];
    memcpy(path, &word_1003E818, 2);
    memset(path + 2, 0, 0xFC);
    path[0xFE] = 0;
    path[0xFF] = 0;
    strcat(path, prefix);
    strcat(path, name);
    if (strlen(path))
        return (int)dword_1003E814->v03(path);
    return -1;
}

int __fastcall RansackLoadImage(const char * name, const char * prefix)
{
    char path[256];
    memcpy(path, &word_1003E81C, 2);
    memset(path + 2, 0, 0xFC);
    path[0xFE] = 0;
    path[0xFF] = 0;
    strcat(path, prefix);
    strcat(path, name);
    if (!strlen(path))
        return -1;

    dword count = dword_1003D108;
    for (dword i = 0; i < count; ++i)
    {
        if (RansackFindToken(unk_1001C108[i], path))
            return (int)dword_1003C108[i];
    }

    int result = (int)dword_1003E814->v03(path);
    if (result >= 0)
    {
        dword index = dword_1003D108;
        dword_1003C108[index] = (dword)result;
        strcpy(unk_1001C108[index], path);
        dword_1003D108 = index + 1;
        return result;
    }
    return -1234;
}

FILE * __fastcall RansackReadFile(const char * name, void * buf, size_t size)
{
    memset(buf, 0, size);
    FILE * f = fopen(name, Mode);
    if (f)
    {
        fread(buf, size, 1, f);
        fclose(f);
        return 0;
    }
    return 0;
}

const char * __fastcall RansackSplitToken(const char * s, char * out,
                                          const char * delim)
{
    if (!s || !out || !delim)
        return 0;
    const char * src = s;
    char * dst = out;
    int length = (int)strlen(s);
    int remaining = length;
    int count = length - 1;
    if (remaining != 0)
    {
        char d = *delim;
        do
        {
            if (*src == d)
                break;
            *dst++ = *src++;
            remaining = count;
            --count;
        }
        while (remaining != 0);
    }
    *dst = 0;
    if (count > 0)
        return src + 1;
    return src;
}

void __fastcall RansackClipScreenRects(RECT * src, RECT * dst)
{
    int screenWidth = (int)(flt_10019C14 * 800.0f + 0.3f);
    int screenHeight = (int)(flt_10019C18 * 600.0f + 0.3f);

    int top = dst->top;
    int left = dst->left;
    int width = dst->right - left;
    int height = dst->bottom - top;

    int srcRight = src->right;
    double scaleX = (double)width / (double)(srcRight - src->left);
    int srcLeft = src->left;
    int srcBottom = src->bottom;
    int origLeft = dst->left;
    int srcTop = src->top;
    float scaleY = (float)((double)height / (double)(srcBottom - srcTop));

    if (dst->left < 0)
    {
        dst->left = 0;
        src->left = (int)((double)srcLeft - (double)origLeft * scaleX);
        left = origLeft;
    }
    if (top < 0)
    {
        dst->top = 0;
        src->top = (int)((double)srcTop - (double)top * scaleY);
    }
    if (width + left > screenWidth)
    {
        dst->right = screenWidth;
        src->right = (int)((double)srcRight -
                           (double)(left + width - screenWidth) * scaleX);
    }
    if (top + height > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)((double)srcBottom -
                            (double)(top + height - screenHeight) * scaleY);
    }
}

void __fastcall RansackClipRects(RECT * src, RECT * dst, RECT * bounds)
{
    int v14 = bounds->right;
    int v15 = bounds->bottom;
    int v17 = bounds->left;
    int v5 = dst->left;
    int v16 = dst->top;
    int v6 = dst->right - dst->left;
    int v7 = dst->bottom - dst->top;
    int v12 = bounds->top;
    int v20 = src->right;
    int v18 = src->left;
    int v21 = src->bottom;
    int v13 = dst->left;
    int v19 = src->top;
    float v22 = (float)((double)v6 / (double)(v20 - src->left));
    double v8 = (double)v7 / (double)(v21 - v19);
    if (v22 != 0.0f)
        v22 = (float)(1.0 / (double)v22);
    if (v8 != 0.0)
        v8 = 1.0 / v8;
    if (v5 < v17)
    {
        dst->left = v17;
        src->left = (LONG)((double)v18 - (double)(v5 - v17) * v22);
        v5 = v13;
    }
    if (v16 < v12)
    {
        dst->top = v12;
        v5 = v13;
        src->top = (LONG)((double)v19 - (double)(v16 - v12) * v8);
    }
    if (v6 + v5 > v14)
    {
        dst->right = v14;
        src->right = (LONG)((double)v20 - (double)(v5 + v6 - v14) * v22);
    }
    if (v16 + v7 > v15)
    {
        dst->bottom = v15;
        src->bottom = (LONG)((double)v21 - (double)(v16 + v7 - v15) * v8);
    }
}

int __fastcall RansackBlit(int surface, int x, int y, int flag)
{
    int result = 0;
    if (surface >= 0)
    {
        RECT src;
        RECT dst;
        dword_1003E814->v07(surface, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        RansackClipScreenRects(&src, &dst);
        result = (int)dword_1003E814->v05(0, dword_10019C1C, surface,
                                          &dst, &src, flag);
    }
    return result;
}

int __fastcall RansackBlitImage(int surface, int image, int x, int y,
                                int flag)
{
    int result = 0;
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        dword_1003E814->v07(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        RansackClipScreenRects(&src, &dst);
        result = (int)dword_1003E814->v05(0, surface, image, &dst, &src, flag);
    }
    return result;
}

int __fastcall RansackBlitRect(int surface, int image, RECT * rect, int flag)
{
    int result = 0;
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        dword_1003E814->v07(image, &src);
        RansackClipScreenRects(&src, rect);
        result = (int)dword_1003E814->v05(0, surface, image, rect, &src, flag);
    }
    return result;
}

int __fastcall RansackBlitRectOffset(int surface, int image, RECT * rect,
                                     int dx, int dy, int flag)
{
    int result = 0;
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        dword_1003E814->v07(image, &src);
        OffsetRect(rect, dx, dy);
        RansackClipScreenRects(&src, rect);
        result = (int)dword_1003E814->v05(0, surface, image, rect, &src, flag);
    }
    return result;
}

int __fastcall RansackBlitScaled(int surface, int image, RECT * rect,
                                 int, int, int flag)
{
    int result = 0;
    if (surface >= -2 && image >= 0)
    {
        RECT src = *rect;
        RECT dst = *rect;
        RECT bounds;
        dword_1003E814->v07(surface, &bounds);
        RansackClipRects(&src, &dst, &bounds);
        result = (int)dword_1003E814->v05(0, surface, image, &dst, &src, flag);
    }
    return result;
}

int __fastcall RansackBlitRects(int surface, int image, RECT * dst,
                                RECT * src, int flag)
{
    int result = 0;
    if (surface >= -2 && image >= 0)
    {
        RansackClipScreenRects(src, dst);
        result = (int)dword_1003E814->v05(0, surface, image, dst, src, flag);
    }
    return result;
}

// ---------------------------------------------------------------------------
// UI manager (global unk_1001A840) helpers over RansackWindow objects.
// ---------------------------------------------------------------------------
RANSACK_UI_MANAGER::RANSACK_UI_MANAGER()
{
    field_40 = 0;
    count = 0;
    active = -1;
    pressed = -1;
}

RANSACK_UI_MANAGER::~RANSACK_UI_MANAGER()
{
}

void __fastcall RansackUiAdd(RANSACK_UI_MANAGER * ui, void * widget)
{
    if (!widget)
        return;
    int count = ui->count;
    int found = -1;
    for (int i = 0; i < count; ++i)
    {
        if (ui->widgets[i] == widget)
        {
            found = i;
            break;
        }
    }
    if (found < 0)
    {
        for (int j = count - 1; j >= 0; --j)
            ui->widgets[j + 1] = ui->widgets[j];
        int old = ui->count;
        ui->widgets[0] = widget;
        ui->count = old + 1;
        RansackWindowBase * w = static_cast<RansackWindowBase *>(widget);
        w->Show();
        ui->active = 0;
        ui->pressed = 0;
    }
    else
    {
        for (int j = found - 1; j >= 0; --j)
            ui->widgets[j + 1] = ui->widgets[j];
        ui->widgets[0] = widget;
        ui->active = 0;
        ui->pressed = 0;
    }
}

int __fastcall RansackUiRemove(RANSACK_UI_MANAGER * ui, void * widget)
{
    if (widget)
    {
        RansackWindowBase * w = static_cast<RansackWindowBase *>(widget);
        if (w->Activate())
        {
            int count = ui->count;
            if (count > 0)
            {
                int found = -1;
                for (int i = 0; i < count; ++i)
                {
                    if (ui->widgets[i] == widget)
                    {
                        found = i;
                        break;
                    }
                }
                if (found >= 0)
                {
                    ui->active = 0;
                    ui->pressed = 0;
                    for (int i = found; i < count - 1; ++i)
                        ui->widgets[i] = ui->widgets[i + 1];
                    ui->count = count - 1;
                }
            }
        }
    }
    int result = ui->count;
    if (result > 0)
    {
        for (int i = 0; i < result; ++i)
        {
            RansackWindowBase * w = static_cast<RansackWindowBase *>(ui->widgets[i]);
            w->m_03C = 1;
        }
        return 0;
    }
    return result;
}

int __fastcall RansackUiUpdate(RANSACK_UI_MANAGER * ui)
{
    if (ui->count <= 0)
        return 1;
    POINT pt;
    RansackGetCursor(&pt);
    int count = ui->count;
    for (int i = 0; i < count; ++i)
    {
        RansackWindowBase * w = static_cast<RansackWindowBase *>(ui->widgets[i]);
        RECT rc;
        rc.left = (LONG)w->m_044;
        rc.top = (LONG)w->m_048;
        rc.right = (LONG)w->m_04C;
        rc.bottom = (LONG)w->m_050;
        OffsetRect(&rc, (int)w->m_018, (int)w->m_01C);
        if (PtInRect(&rc, pt))
        {
            w->Input(15, 0, 0);
            break;
        }
        count = ui->count;
    }
    count = ui->count;
    for (int j = count - 1; j >= 0; --j)
    {
        RansackWindowBase * w = static_cast<RansackWindowBase *>(ui->widgets[j]);
        if (ui->field_40)
            w->m_038 = 1;
        w->Update();
    }
    ui->field_40 = 0;
    return 1;
}

int __fastcall RansackUiMouseMove(RANSACK_UI_MANAGER * ui, int a2)
{
    if (ui->count <= 0)
        return 1;
    POINT pt;
    RansackGetCursor(&pt);
    int target = -1;
    int count = ui->count;
    for (int i = 0; i < count; ++i)
    {
        RansackWindowBase * w = static_cast<RansackWindowBase *>(ui->widgets[i]);
        RECT rc;
        rc.left = (LONG)w->m_044;
        rc.top = (LONG)w->m_048;
        rc.right = (LONG)w->m_04C;
        rc.bottom = (LONG)w->m_050;
        OffsetRect(&rc, (int)w->m_018, (int)w->m_01C);
        if (PtInRect(&rc, pt) || w->m_058)
        {
            target = i;
            break;
        }
    }
    if (ui->active >= 0)
        target = ui->active;
    else if (ui->pressed >= 0)
        target = ui->pressed;
    if (target >= 0)
    {
        RansackWindowBase * w = static_cast<RansackWindowBase *>(ui->widgets[target]);
        w->MouseMove(a2);
    }
    return 1;
}

int __fastcall RansackUiNotify(RANSACK_UI_MANAGER * ui, int a2)
{
    int count = ui->count;
    for (int i = count - 1; i >= 0; --i)
    {
        RansackWindowBase * w = static_cast<RansackWindowBase *>(ui->widgets[i]);
        w->OnNotify((void *)a2);
    }
    return 1;
}

void __fastcall RansackUiBringToFront(RANSACK_UI_MANAGER * ui, int index)
{
    if (index < 0 || index >= ui->count)
        return;
    RansackWindowBase * first = static_cast<RansackWindowBase *>(ui->widgets[0]);
    if (first->m_058)
        return;
    void * target = ui->widgets[index];
    RansackWindowBase * tw = static_cast<RansackWindowBase *>(target);
    if (!tw->m_054)
        return;
    int found = -1;
    int count = ui->count;
    for (int i = 0; i < count; ++i)
    {
        if (ui->widgets[i] == target)
        {
            found = i;
            break;
        }
    }
    if (found < 0)
    {
        ui->active = 0;
        ui->pressed = 0;
        return;
    }
    for (int j = found - 1; j >= 0; --j)
        ui->widgets[j + 1] = ui->widgets[j];
    ui->widgets[0] = target;
}

int __fastcall RansackUiDispatch(RANSACK_UI_MANAGER * ui, int event,
                                 int a3, int a4)
{
    if (ui->count <= 0)
        return 1;
    if (event == 0x201)
        ui->pressed = -1;
    POINT pt;
    RansackGetCursor(&pt);
    int hit = -1;
    int count = ui->count;
    for (int i = 0; i < count; ++i)
    {
        RansackWindowBase * w = static_cast<RansackWindowBase *>(ui->widgets[i]);
        RECT rc;
        rc.left = (LONG)w->m_044;
        rc.top = (LONG)w->m_048;
        rc.right = (LONG)w->m_04C;
        rc.bottom = (LONG)w->m_050;
        OffsetRect(&rc, (int)w->m_018, (int)w->m_01C);
        if (PtInRect(&rc, pt) || w->m_058)
        {
            hit = i;
            break;
        }
    }
    if (hit < 0)
        hit = -1;
    if (ui->active >= 0)
        hit = ui->active;
    else if (ui->pressed >= 0 && event != 512)
        hit = ui->pressed;

    RansackWindowBase * first = static_cast<RansackWindowBase *>(ui->widgets[0]);
    if (first->m_058)
    {
        if (hit != 0)
            return 1;
        RansackWindowBase * w = static_cast<RansackWindowBase *>(ui->widgets[hit]);
        w->Input(event, a3, a4);
    }
    else if (hit >= 0)
    {
        RansackWindowBase * w = static_cast<RansackWindowBase *>(ui->widgets[hit]);
        w->Input(event, a3, a4);
    }

    if (event == 0x201)
    {
        RansackGetCursor(&pt);
        int index = -1;
        count = ui->count;
        for (int i = 0; i < count; ++i)
        {
            RansackWindowBase * w = static_cast<RansackWindowBase *>(ui->widgets[i]);
            RECT rc;
            rc.left = (LONG)w->m_044;
            rc.top = (LONG)w->m_048;
            rc.right = (LONG)w->m_04C;
            rc.bottom = (LONG)w->m_050;
            OffsetRect(&rc, (int)w->m_018, (int)w->m_01C);
            if (PtInRect(&rc, pt) || w->m_058)
            {
                index = i;
                break;
            }
        }
        RansackUiBringToFront(ui, index);
        RansackGetCursor(&pt);
        index = -1;
        count = ui->count;
        for (int k = 0; k < count; ++k)
        {
            RansackWindowBase * w = static_cast<RansackWindowBase *>(ui->widgets[k]);
            RECT rc;
            rc.left = (LONG)w->m_044;
            rc.top = (LONG)w->m_048;
            rc.right = (LONG)w->m_04C;
            rc.bottom = (LONG)w->m_050;
            OffsetRect(&rc, (int)w->m_018, (int)w->m_01C);
            if (PtInRect(&rc, pt) || w->m_058)
            {
                index = k;
                break;
            }
        }
        ui->active = index;
    }
    else if (event == 0x202)
    {
        int active = ui->active;
        ui->active = -1;
        ui->pressed = active;
    }
    return 1;
}
