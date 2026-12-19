#include "RANSACK.h"
#include "RANSACK_path.h"
#include "RANSACK_uifw.h"
#include "RANSACK_strings.h"

// 0x10002980: reads a "%d,..." layout key and queries three image handles.
int __fastcall RansackSyncLayoutRect(const char * app, const char * key, int)
{
    int id;
    int x2;
    int y2;
    int x1;
    sscanf(lpFileName->GetKey(app, key), aDDDD_0, &id, &x1, &y2, &x2);
    RECT rcA;
    RECT rcB;
    RECT rcC;
    dword_1001C040->v07(dword_1001BCF4[id][0], &rcA);
    dword_1001C040->v07(dword_1001BCF4[id][3], &rcB);
    return dword_1001C040->v07(dword_1001BCF4[id][2], &rcC);
}

// 0x10002A80: loads a five-value layout record and fills the rectangle.
void __fastcall RansackLoadLayoutRect(const char * app, const char * key, int id,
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
    RansackFillRect(image, e,
                    (int)(d * flt_1001BCAC),
                    (int)(c * flt_1001BCF0),
                    (int)(b * flt_1001BCAC),
                    (int)(a * flt_1001BCF0),
                    out);
}
