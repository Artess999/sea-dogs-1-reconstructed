// MENU.dll 2D helpers and UI window manager (reference 0x10011840..0x10012A50).
#include "MENU_helpers.h"

// 0x10011850
int __fastcall sub_10011850(MenuAPI2D * api2d)
{
    dword_10041F5C = api2d;
    for (int i = 0; i < 0x400; ++i)
        dword_1003F850[i] = (dword)-1234;
    return -1234;
}

// 0x10011870
void __fastcall sub_10011870(dword surface)
{
    dword_1001CF84 = surface;
}

// 0x10011880
void __stdcall sub_10011880(float sx, float sy)
{
    flt_1001CF7C = sx;
    flt_1001CF80 = sy;
}

// 0x100118A0
int __fastcall sub_100118A0(const char * name)
{
    FILE * f = fopen(name, aR);
    if (!f)
        return 0;
    fclose(f);
    return 1;
}

// 0x100118D0
void sub_100118D0()
{
    if ((int)dword_1001CF70 >= 0)
    {
        RECT src;
        RECT dst;
        int dx = (int)dword_1001CF74;
        int offsetY = (int)dy;
        dword_10041F5C->v07(dword_1001CF70, &src);
        dst = src;
        OffsetRect(&dst, dx, offsetY);
        sub_10011D00(&src, &dst);
        dword_10041F5C->v05(0, dword_1001CF84, dword_1001CF70,
                            &dst, &src, 0);
    }
}

// 0x10011960
BOOL __fastcall sub_10011960(POINT * pt)
{
    return GetCursorPos(pt);
}

// 0x10011970
int __fastcall sub_10011970(const char * name, const char * suffix,
                            const char * prefix)
{
    char base[256];
    char buffer[256];

    if (name != 0)
    {
        const char * src = name;
        char * dst = base;
        unsigned int length = (unsigned int)strlen(name) + 1;
        int remaining = (int)length - 2;
        char delim = byte_1001CFA0;
        if (length != 1)
        {
            do
            {
                char c = *src;
                if (c == delim)
                    break;
                *dst++ = c;
                ++src;
            }
            while (remaining--);
        }
        *dst = 0;
    }
    sprintf(buffer, aSS, base, suffix);
    return sub_10011B50(buffer, prefix);
}

// 0x10011A10
void sub_10011A10()
{
    int count = (int)dword_10040850;
    if (count > 0)
    {
        for (int i = 0; i < (int)dword_10040850; ++i)
        {
            if ((int)dword_1003F850[i] >= 0)
                dword_10041F5C->v08(dword_1003F850[i]);
        }
    }
    if ((int)dword_1001CF70 >= 0)
        dword_10041F5C->v08(dword_1001CF70);
    dword_10040850 = 0;
}

// 0x10011A70
int __fastcall sub_10011A70(RECT * rect)
{
    int result = (int)dword_10041F5C->v02(rect);
    if (result >= 0)
    {
        dword index = dword_10040850;
        dword_1003F850[index] = (dword)result;
        dword_10040850 = index + 1;
    }
    return result;
}

// 0x10011AA0
int __fastcall sub_10011AA0(const char * name, const char * prefix)
{
    char path[256];
    memcpy(path, &word_10041F60, 2);
    memset(path + 2, 0, 0xFD);
    strcat(path, prefix);
    strcat(path, name);
    if (strlen(path))
        return (int)dword_10041F5C->v03(path);
    return -1;
}

// 0x10011B50
int __fastcall sub_10011B50(const char * name, const char * prefix)
{
    char path[256];
    memcpy(path, &word_10041F64, 2);
    memset(path + 2, 0, 0xFD);
    strcat(path, prefix);
    strcat(path, name);
    if (!strlen(path))
        return -1;

    if ((int)dword_10040850 > 0)
    {
        for (int i = 0; i < (int)dword_10040850; ++i)
        {
            if (sub_1000EE30(unk_1001F850[i], path))
                return (int)dword_1003F850[i];
        }
    }

    int result = (int)dword_10041F5C->v03(path);
    if (result < 0)
        return -1234;
    dword index = dword_10040850;
    dword_1003F850[index] = (dword)result;
    strcpy(unk_1001F850[index], path);
    dword_10040850 = index + 1;
    return result;
}

// 0x10011CA0
const char * __fastcall sub_10011CA0(const char * text, char * out,
                                     const char * delim)
{
    if (!text || !out || !delim)
        return 0;

    const char * src = text;
    char * dst = out;
    unsigned int length = (unsigned int)strlen(text) + 1;
    int remaining = (int)length - 2;
    if (length != 1)
    {
        char delimChar = *delim;
        do
        {
            if (*src == delimChar)
                break;
            *dst++ = *src++;
        }
        while (remaining--);
    }
    *dst = 0;
    const char * result = src + 1;
    if (remaining <= 0)
        return src;
    return result;
}

// 0x10011D00
void __fastcall sub_10011D00(RECT * src, RECT * dst)
{
    int screenWidth = (int)(flt_1001CF7C * flt_1001A36C + flt_1001A368);
    int screenHeight = (int)(flt_1001CF80 * flt_1001A364 + flt_1001A368);
    int dstTop = dst->top;
    int dstLeft = dst->left;
    int width = dst->right - dst->left;
    int height = dst->bottom - dst->top;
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
        dstLeft = origLeft;
    }
    if (dstTop < 0)
    {
        dst->top = 0;
        src->top = (int)((double)srcTop - (double)dstTop * scaleY);
        dstLeft = origLeft;
    }
    if (width + dstLeft > screenWidth)
    {
        dst->right = screenWidth;
        src->right = (int)((double)srcRight -
                           (double)(dstLeft + width - screenWidth) * scaleX);
    }
    if (dstTop + height > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)((double)srcBottom -
                            (double)(dstTop + height - screenHeight) * scaleY);
    }
}

// 0x10011E50
void __fastcall sub_10011E50(RECT * src, RECT * dst, RECT * bounds)
{
    int boundsRight = bounds->right;
    int boundsBottom = bounds->bottom;
    int boundsLeft = bounds->left;
    int dstLeft = dst->left;
    int dstTop = dst->top;
    int width = dst->right - dst->left;
    int height = dst->bottom - dst->top;
    int boundsTop = bounds->top;
    int srcRight = src->right;
    int srcLeft = src->left;
    int srcBottom = src->bottom;
    int origLeft = dst->left;
    int srcTop = src->top;
    float scaleX = (float)((double)width / (double)(srcRight - src->left));
    double scaleY = (double)height / (double)(srcBottom - srcTop);

    if (scaleX != flt_1001A148)
        scaleX = flt_1001A18C / scaleX;
    if (scaleY != flt_1001A148)
        scaleY = flt_1001A18C / scaleY;

    if (dstLeft < boundsLeft)
    {
        dst->left = boundsLeft;
        src->left = (int)((double)srcLeft -
                          (double)(dstLeft - boundsLeft) * scaleX);
        dstLeft = origLeft;
    }
    if (dstTop < boundsTop)
    {
        dst->top = boundsTop;
        dstLeft = origLeft;
        src->top = (int)((double)srcTop -
                         (double)(dstTop - boundsTop) * scaleY);
    }
    if (width + dstLeft > boundsRight)
    {
        dst->right = boundsRight;
        src->right = (int)((double)srcRight -
                           (double)(dstLeft + width - boundsRight) * scaleX);
    }
    if (dstTop + height > boundsBottom)
    {
        dst->bottom = boundsBottom;
        src->bottom = (int)((double)srcBottom -
                            (double)(dstTop + height - boundsBottom) * scaleY);
    }
}

// 0x10011FD0
void __fastcall sub_10011FD0(int surface, int x, int y, int flag)
{
    if (surface >= 0)
    {
        RECT src;
        RECT dst;
        dword_10041F5C->v07(surface, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        sub_10011D00(&src, &dst);
        dword_10041F5C->v05(0, dword_1001CF84, surface, &dst, &src, flag);
    }
}

// 0x10012060
void __fastcall sub_10012060(int surface, int image, int x, int y, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        dword_10041F5C->v07(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        sub_10011D00(&src, &dst);
        dword_10041F5C->v05(0, surface, image, &dst, &src, flag);
    }
}

// 0x100120F0
void __fastcall sub_100120F0(int surface, int image, RECT * bounds,
                             int x, int y, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        dword_10041F5C->v07(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        sub_10011E50(&src, &dst, bounds);
        dword_10041F5C->v05(0, surface, image, &dst, &src, flag);
    }
}

// 0x10012180
void __fastcall sub_10012180(int surface, int image, RECT * rect, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        dword_10041F5C->v07(image, &src);
        sub_10011D00(&src, rect);
        dword_10041F5C->v05(0, surface, image, rect, &src, flag);
    }
}

// 0x100121E0
void __fastcall sub_100121E0(int surface, int image, RECT * rect,
                             int x, int y, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        dword_10041F5C->v07(image, &src);
        OffsetRect(rect, x, y);
        dword_10041F5C->v05(0, surface, image, rect, &src, flag);
    }
}

// 0x10012240
void __fastcall sub_10012240(int surface, int image, RECT * rect,
                             int a4, int a5, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        RECT bounds;
        src = *rect;
        dst = *rect;
        dword_10041F5C->v07(surface, &bounds);
        sub_10011E50(&src, &dst, &bounds);
        dword_10041F5C->v05(0, surface, image, &dst, &src, flag);
    }
}

// 0x100122E0
void __fastcall sub_100122E0(int surface, int image, RECT * dst, RECT * src,
                             int flag)
{
    if (surface >= -2 && image >= 0)
    {
        sub_10011D00(src, dst);
        dword_10041F5C->v05(0, surface, image, dst, src, flag);
    }
}

// 0x10012320
void __fastcall sub_10012320(int surface, const char * filename)
{
    if (surface < 0)
        return;

    RECT rect;
    dword_10041F5C->v07(surface, &rect);
    unk_1001CF88.width = (word)rect.right;
    unk_1001CF88.height = (word)rect.bottom;

    FILE * stream = fopen(filename, aWB_0);
    if (!stream)
        return;

    fwrite(&unk_1001CF88, 0x12, 1, stream);
    dword_10041F5C->v09(surface, 0);
    void * locked = dword_10041F5C->v11(surface);
    if (!locked)
        return;

    dword pitch = dword_10041F5C->v07(surface, 0);
    word * pixels = (word *)locked;
    word * row = pixels + ((rect.bottom * pitch) >> 1);
    int rowIndex = 0;
    if (rect.bottom > 0)
    {
        int rowWords = (int)(pitch >> 1);
        while (1)
        {
            row -= rowWords;
            word * src = row;
            if (sub_10012490)
            {
                word * s = src;
                word * d = unk_10040A5C;
                dword count = pitch >> 1;
                do
                {
                    word pixel = *s;
                    *d = (word)(((pixel >> 1) & 0x7FE0) |
                                (pixel & 0x1F));
                    ++s;
                    ++d;
                    --count;
                }
                while (count);
            }
            else
            {
                memcpy(unk_10040A5C, src, pitch);
            }
            fwrite(unk_10040A5C, 2, rect.right, stream);
            ++rowIndex;
            if (rowIndex >= rect.bottom)
                break;
        }
    }
    dword_10041F5C->v09(surface, row);
    fclose(stream);
}

// 0x10012490
int __fastcall sub_10012490(MenuAPI2D * api2d)
{
    return (int)api2d->v14();
}

// 0x100124A0
MenuUiManager::MenuUiManager()
{
    count = 0;
    active = -1;
    pressed = -1;
    field_40 = 0;
}

MenuUiManager::~MenuUiManager()
{
}

// 0x100124C0
void MenuUiManager::Add(MenuControl * widget)
{
    if (!widget)
        return;

    MenuWindowBase * w = reinterpret_cast<MenuWindowBase *>(widget);
    int n = count;
    int index = 0;
    if (n > 0)
    {
        for (; index < n; ++index)
        {
            if (widgets[index] == widget)
                break;
        }
    }
    if (index == n)
    {
        for (int j = n - 1; j >= 0; --j)
            widgets[j + 1] = widgets[j];
        int old = count;
        widgets[0] = widget;
        count = old + 1;
        w->Show();
        active = 0;
        pressed = 0;
    }
    else
    {
        for (int j = index - 1; j >= 0; --j)
            widgets[j + 1] = widgets[j];
        widgets[0] = widget;
        active = 0;
        pressed = 0;
    }
}

// 0x10012540
int MenuUiManager::Remove(MenuControl * widget)
{
    if (widget)
    {
        MenuWindowBase * w = reinterpret_cast<MenuWindowBase *>(widget);
        if (w->Activate())
        {
            int n = count;
            if (n > 0)
            {
                int index = 0;
                for (; index < n; ++index)
                {
                    if (widgets[index] == widget)
                        break;
                }
                if (index < n)
                {
                    active = 0;
                    pressed = 0;
                    for (int j = index; j < n - 1; ++j)
                        widgets[j] = widgets[j + 1];
                    count = n - 1;
                }
            }
        }
    }

    int result = count;
    if (result > 0)
    {
        int n = result;
        for (int i = 0; i < n; ++i)
            reinterpret_cast<MenuWindowBase *>(widgets[i])->m_03C = 1;
        result = 0;
    }
    return result;
}

// 0x100125C0
int MenuUiManager::Update()
{
    if (count <= 0)
        return 1;

    POINT pt;
    sub_10011960(&pt);
    int hit = 0;
    for (; hit < count; ++hit)
    {
        MenuWindowBase * w = reinterpret_cast<MenuWindowBase *>(widgets[hit]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_018, (int)w->m_01C);
        if (PtInRect(&rc, pt))
            break;
    }
    if (hit < count)
        reinterpret_cast<MenuWindowBase *>(widgets[hit])->Input(15, 0, 0);

    int n = count;
    for (int i = n - 1; i >= 0; --i)
    {
        MenuWindowBase * w = reinterpret_cast<MenuWindowBase *>(widgets[i]);
        if (field_40)
            w->m_038 = 1;
        w->Update();
    }
    field_40 = 0;
    return 1;
}

// 0x100126A0
int MenuUiManager::MouseMove(int a2)
{
    if (count <= 0)
        return 1;

    POINT pt;
    sub_10011960(&pt);
    int target = 0;
    if (count > 0)
    {
        for (; target < count; ++target)
        {
            MenuWindowBase * w =
                reinterpret_cast<MenuWindowBase *>(widgets[target]);
            RECT rc = w->m_screenRect;
            OffsetRect(&rc, (int)w->m_018, (int)w->m_01C);
            if (PtInRect(&rc, pt) || w->m_058)
                break;
        }
        if (target >= count)
            target = -1;
    }
    else
    {
        target = -1;
    }
    if (active >= 0)
        target = active;
    else if (pressed >= 0)
        target = pressed;
    if (target >= 0)
    {
        MenuWindowBase * w =
            reinterpret_cast<MenuWindowBase *>(widgets[target]);
        w->MouseMove(a2);
    }
    return 1;
}

// 0x10012770
int MenuUiManager::Notify(int a2)
{
    int n = count;
    for (int i = n - 1; i >= 0; --i)
    {
        MenuWindowBase * w = reinterpret_cast<MenuWindowBase *>(widgets[i]);
        w->OnNotify((void *)a2);
    }
    return 1;
}

// 0x100127B0
void MenuUiManager::BringToFront(int index)
{
    if (index < 0)
        return;
    int n = count;
    if (index >= n)
        return;

    MenuWindowBase * top = reinterpret_cast<MenuWindowBase *>(widgets[0]);
    if (top->m_058)
        return;

    MenuControl * item = widgets[index];
    MenuWindowBase * target = reinterpret_cast<MenuWindowBase *>(item);
    if (!target->m_054)
        return;

    int i;
    for (i = 0; i < n; ++i)
    {
        if (widgets[i] == item)
            break;
    }
    if (i >= n)
    {
        active = 0;
        pressed = 0;
        return;
    }
    for (int j = i - 1; j >= 0; --j)
        widgets[j + 1] = widgets[j];
    widgets[0] = item;
}

// 0x10012820
int MenuUiManager::Dispatch(int event, int a3, int a4)
{
    if (count <= 0)
        return 1;
    if (event == 0x201)
        pressed = -1;

    POINT pt;
    sub_10011960(&pt);
    int hit = 0;
    if (count > 0)
    {
        for (; hit < count; ++hit)
        {
            MenuWindowBase * w =
                reinterpret_cast<MenuWindowBase *>(widgets[hit]);
            RECT rc = w->m_screenRect;
            OffsetRect(&rc, (int)w->m_018, (int)w->m_01C);
            if (PtInRect(&rc, pt) || w->m_058)
                break;
        }
        if (hit >= count)
            hit = -1;
    }
    else
    {
        hit = -1;
    }

    if (active >= 0)
        hit = active;
    else if (pressed >= 0 && event != 0x200)
        hit = pressed;

    MenuWindowBase * top = reinterpret_cast<MenuWindowBase *>(widgets[0]);
    if (top->m_058)
    {
        if (hit != 0)
            return 1;
    }

    if (top->m_058 || hit >= 0)
    {
        MenuWindowBase * w =
            reinterpret_cast<MenuWindowBase *>(widgets[hit]);
        w->Input(event, a3, a4);
    }

    if (event == 0x201)
    {
        POINT pt2;
        sub_10011960(&pt2);
        int index = 0;
        if (count > 0)
        {
            for (; index < count; ++index)
            {
                MenuWindowBase * w =
                    reinterpret_cast<MenuWindowBase *>(widgets[index]);
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, (int)w->m_018, (int)w->m_01C);
                if (PtInRect(&rc, pt2) || w->m_058)
                    break;
            }
            if (index >= count)
                index = -1;
        }
        else
        {
            index = -1;
        }
        BringToFront(index);

        sub_10011960(&pt2);
        index = 0;
        if (count > 0)
        {
            for (; index < count; ++index)
            {
                MenuWindowBase * w =
                    reinterpret_cast<MenuWindowBase *>(widgets[index]);
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, (int)w->m_018, (int)w->m_01C);
                if (PtInRect(&rc, pt2) || w->m_058)
                    break;
            }
            if (index >= count)
                index = -1;
        }
        else
        {
            index = -1;
        }
        active = index;
    }
    else if (event == 0x202)
    {
        int prev = active;
        active = -1;
        pressed = prev;
    }
    return 1;
}
