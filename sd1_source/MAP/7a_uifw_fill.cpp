// UI format/control helper kept out-of-line from its callers.
#include <windows.h>
#include "MAP.h"

void __fastcall MapFillRect(int image, int id, int left, int top, int right, int bottom, RECT *out)
{
    RECT rc;
    g_api2d->GetSpriteRect(image, &rc);
    if (out)
    {
        out->left = FloatToInt(left);
        out->right = FloatToInt(right);
        out->top = FloatToInt(top);
        out->bottom = FloatToInt(bottom);
    }
}
