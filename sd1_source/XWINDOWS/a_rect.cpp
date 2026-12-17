// The shared RECT_F helpers are the first bodies in .text on their own, the
// same layout as the WS_BACKGROUND/WS_LIST modules.
#include <math.h>
#include "d_types.h"

void RECT_F::Offset(float dx, float dy)
{
    left = left + dx;
    right = right + dx;
    top = top + dy;
    bottom = bottom + dy;
}

void RECT_F::Floor()
{
    left = (float)floor(left);
    right = (float)floor(right);
    top = (float)floor(top);
    bottom = (float)floor(bottom);
}
