// UI format/control helper kept out-of-line from its callers.
#include <windows.h>
#include "MAP.h"

void __fastcall MapFillRect(int image, int id, int left, int top,
                            int right, int bottom, RECT * out)
{
    RECT rc;
    (void)id;
    g_api2d->v07(image, &rc);
    if (out)
    {
        out->left = (int)(float)left;
        out->top = (int)(float)top;
        out->right = (int)(float)right;
        out->bottom = (int)(float)bottom;
    }
}
