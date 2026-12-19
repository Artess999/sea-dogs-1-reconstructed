#include "RANSACK.h"
#include "RANSACK_path.h"
#include "RANSACK_uifw.h"

// 0x10002A20: fills out RECT from the scaled layout coordinates after
// querying the image surface rectangle.
void __fastcall RansackFillRect(int image, int id, int left, int top,
                                int right, int bottom, RECT * out)
{
    RECT rc;
    dword_1001C040->v07(image, &rc);
    if (out)
    {
        out->left = (int)(float)left;
        out->right = (int)(float)right;
        out->top = (int)(float)top;
        out->bottom = (int)(float)bottom;
    }
}
