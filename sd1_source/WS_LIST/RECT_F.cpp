// The reference links WS_LIST from two translation units (its module
// objects carry two 0x0b/8447 Rich entries); the shared rectangle helpers are
// the first bodies in .text on their own. Keep them in their own unit.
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
