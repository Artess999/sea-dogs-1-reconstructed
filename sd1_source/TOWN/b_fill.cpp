#include <windows.h>
#include "TOWN.h"

void __fastcall TWN_FillRect(int image, int id, int left, int top, int right, int bottom, RECT *out)
{
    RECT rc;
    dword_1001F510->v07(image, &rc);
    if (out)
    {
        out->left = FloatToInt(left);
        out->right = FloatToInt(right);
        out->top = FloatToInt(top);
        out->bottom = FloatToInt(bottom);
    }
}
