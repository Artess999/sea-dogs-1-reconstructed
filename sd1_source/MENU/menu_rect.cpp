// Kept in its own translation unit so /Ob2 does not inline the helper into
// its callers (reference 0x10005FA0 is a standalone body).
#include "MENU_menu.h"

// 0x10005FA0: read the source surface rectangle and fill a rectangle from four
// integer arguments, truncating through floating point.  The second register
// argument is unused by the body.
int __fastcall sub_10005FA0(int surface, int type, int x1, int y1,
                            int x2, int y2, RECT * out)
{
    RECT rc;
    int result;

    result = (int)dword_1001F770->v07((dword)surface, &rc);
    if (out)
    {
        out->left = (int)(float)x1;
        out->right = (int)(float)x2;
        out->top = (int)(float)y1;
        out->bottom = (int)(float)y2;
        return out->bottom;
    }
    return result;
}
