#include "MENU_menu.h"

int __fastcall FillScaledRect(int surface, int type, int x1, int y1, int x2, int y2, RECT *out)
{
    RECT rect;
    int result;

    result = (int)g_api2d->GetSpriteRect((dword)surface, &rect);
    if (out)
    {
        out->left = FloatToInt(x1);
        out->right = FloatToInt(x2);
        out->top = FloatToInt(y1);
        out->bottom = FloatToInt(y2);
        return out->bottom;
    }
    return result;
}
