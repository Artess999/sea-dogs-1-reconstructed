#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "TOWN.h"

int __fastcall TWN_SyncLayoutRect(const char * app, const char * key, int)
{
    int id;
    int x2;
    int y2;
    int x1;
    sscanf(lpFileName->GetKey(app, key), Format, &id, &x1, &y2, &x2);
    RECT rcA;
    RECT rcB;
    RECT rcC;
    dword_1001F510->v07(dword_1001F1DC[id][0], &rcA);
    dword_1001F510->v07(dword_1001F1DC[id][3], &rcB);
    return dword_1001F510->v07(dword_1001F1DC[id][2], &rcC);
}

void __fastcall TWN_LoadLayoutRect(const char * app, const char * key, int id,
                                   int dx, int dy, int image, RECT * out)
{
    const char * text = lpFileName->GetKey(app, key);
    if (!strlen(text))
        return;
    int a;
    int b;
    int c;
    int d;
    int e;
    sscanf(text, aDDDDD, &e, &d, &c, &b, &a);
    d += dx;
    c += dy;
    b += dx;
    a += dy;
    if (id != -1)
        e = id;
    TWN_FillRect(image, e,
                 (int)(d * flt_1001F194),
                 (int)(c * flt_1001F1D8),
                 (int)(b * flt_1001F194),
                 (int)(a * flt_1001F1D8),
                 out);
}
