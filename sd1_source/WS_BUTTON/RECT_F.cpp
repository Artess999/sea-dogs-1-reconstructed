// WS_BUTTON links two module objects (two 0x0b/8447 Rich entries) and its first
// body in .text is the rectangle hit test at 0x10001000.
#include "d_types.h"

// Inclusive bounds on both axes: x < left, x > right, y < top and y > bottom all
// reject; the reference leaves the first comparison's st(0) with `fstp st` on the
// reject path, so the four tests are separate statements.
dword RECT_F::IsInside(long x, long y)
{
    if (x < left)
        return 0;

    if (x > right)
        return 0;

    if (y < top)
        return 0;

    if (y > bottom)
        return 0;

    return 1;
}
