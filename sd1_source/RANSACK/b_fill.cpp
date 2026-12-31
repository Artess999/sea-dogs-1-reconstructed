#include "RANSACK.h"
#include "RANSACK_path.h"
#include "RANSACK_uifw.h"

void __fastcall RansackFillRect(int image, int fillType, int left, int top, int right, int bottom, RECT *out)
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
