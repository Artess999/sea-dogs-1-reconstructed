#include <windows.h>
#include "TOWN.h"

void __fastcall TWN_FillRect(int image, int id, int left, int top, int right,
                             int bottom, RECT * out)
{
    RECT rc;
    dword_1001F510->v07(image, &rc);
    if (out)
    {
        out->left = (int)(float)left;
        out->right = (int)(float)right;
        out->top = (int)(float)top;
        out->bottom = (int)(float)bottom;
    }
}
