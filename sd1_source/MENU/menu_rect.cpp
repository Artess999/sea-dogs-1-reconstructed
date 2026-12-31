#include "MENU_menu.h"

int __fastcall FillScaledRect(int surface, int type, int left, int top, int right, int bottom, RECT *out)
{
    RECT rect;
    int result;

    result = (int)g_api2d->GetSpriteRect((dword)surface, &rect);
    if (out)
    {
        out->left = FloatToInt(left);
        out->right = FloatToInt(right);
        out->top = FloatToInt(top);
        out->bottom = FloatToInt(bottom);
        return out->bottom;
    }
    return result;
}
