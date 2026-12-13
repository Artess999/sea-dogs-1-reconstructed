// The reference links WS_EDITSTRING from two translation units (its module
// objects carry two 0x0b/8447 Rich entries). The rectangle helpers come first
// in .text, so they keep their own unit.
#include <math.h>
#include "d_types.h"

// Point test the mouse handler uses: the two x bounds first, then top and
// bottom, with the same inclusive comparisons the other WS controls use.
dword RECT_F::IsInside(long x, long y)
{
    if ((float)x < left || (float)x > right || (float)y < top ||
        (float)y > bottom)
        return 0;

    return 1;
}

void RECT_F::Floor()
{
    left = (float)floor(left);
    right = (float)floor(right);
    top = (float)floor(top);
    bottom = (float)floor(bottom);
}
