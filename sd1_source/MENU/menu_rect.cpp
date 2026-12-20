// Kept in its own translation unit so /Ob2 does not inline the helper into
// its callers (reference 0x10005FA0 is a standalone body).
#include "MENU_menu.h"

// 0x10005FA0: read the source surface rectangle and fill a rectangle from four
// integer arguments, truncating through floating point.  The second register
// argument is unused by the body.
int __fastcall FillScaledRect(int surface, int type, int x1, int y1, int x2, int y2, RECT *out)
{
    RECT rc;
    int result;

    result = (int)g_api2d->GetSpriteRect((dword)surface, &rc);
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
