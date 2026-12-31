#include <windows.h>
#include "TOWN.h"

void __fastcall TWN_FillRect(int image, int fillType, int left, int top, int right, int bottom, RECT *out)
{
    RECT imageRect;
    g_api2d->GetSpriteRect(image, &imageRect);
    if (out)
    {
        out->left = FloatToInt(left);
        out->right = FloatToInt(right);
        out->top = FloatToInt(top);
        out->bottom = FloatToInt(bottom);
    }
}
