// MENU.dll 2D helpers and UI window manager (reference 0x10011840..0x10012A50).
#include "MENU_helpers.h"
#include "api2d.h"

// 0x10011850
int __fastcall sub_10011850(API2D * api2d)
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

    sub_10011CA0(name, base, (const char *)&byte_1001CFA0);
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
    int count = (int)strlen(text);
    while (count--)
    {
        char c = *src;
        if (c == *delim)
            break;
        *dst++ = c;
        ++src;
    }
    *dst = 0;
    if (count > 0)
        return src + 1;
    return src;
}

// 0x10011D00
void __fastcall sub_10011D00(RECT * src, RECT * dst)
{
    int screenWidth = (int)(flt_1001A36C * flt_1001CF7C + flt_1001A368);
    int screenHeight = (int)(flt_1001A364 * flt_1001CF80 + flt_1001A368);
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
int __fastcall sub_10012490(API2D * api2d)
{
    return (int)api2d->v14();
}

