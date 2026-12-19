// The reference links WS_SLIDER from two translation units (its module
// objects carry two 0x0b/8447 Rich entries); the shared rectangle helpers are
// the first bodies in .text on their own. Keep them in their own unit.
#include <math.h>
#include "d_types.h"

dword RECT_F::IsInside(long x, long y)
{
    if (x >= left && x <= right)
    {
        if (y >= top && y <= bottom)
            return 1;
    }

    return 0;
}

#include "rect_f_floor.inl"
