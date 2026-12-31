#include <windows.h>
#include "MAP.h"

void __fastcall MapFillRect(int image, int fillType, int left, int top, int right, int bottom, RECT *out)
{
    RECT rect;
    g_api2d->GetSpriteRect(image, &rect);
    if (out)
    {
        out->left = FloatToInt(left);
        out->right = FloatToInt(right);
        out->top = FloatToInt(top);
        out->bottom = FloatToInt(bottom);
    }
}
