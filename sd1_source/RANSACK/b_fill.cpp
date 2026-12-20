#include "RANSACK.h"
#include "RANSACK_path.h"
#include "RANSACK_uifw.h"

// 0x10002A20: fills out RECT from the scaled layout coordinates after
// querying the image surface rectangle.
void __fastcall RansackFillRect(int image, int id, int left, int top, int right, int bottom, RECT *out)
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
