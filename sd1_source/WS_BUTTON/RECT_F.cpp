#include "d_types.h"

dword RECT_F::IsInside(long x, long y)
{
    if (x < left || x > right || y < top || y > bottom)
        return 0;

    return 1;
}
