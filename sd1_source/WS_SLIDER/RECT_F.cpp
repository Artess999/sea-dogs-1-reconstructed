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

void RECT_F::Floor()
{
    left = (float)floor(left);
    right = (float)floor(right);
    top = (float)floor(top);
    bottom = (float)floor(bottom);
}
