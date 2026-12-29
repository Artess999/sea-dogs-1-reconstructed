#include <math.h>
#include "d_types.h"

dword RECT_F::IsInside(long x, long y)
{
    if ((float)x < left || (float)x > right || (float)y < top || (float)y > bottom)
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
