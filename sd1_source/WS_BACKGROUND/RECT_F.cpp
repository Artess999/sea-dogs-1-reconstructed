// WS_BACKGROUND links two module objects (two 0x0b/8447 Rich entries), and the
// two RECT_F members are the first bodies in .text on their own: RECT_F::Offset
// at 0x10001000 and RECT_F::Floor at 0x10001030. Keep them in their own unit so
// the object set matches; the layout is the same as WS_VMENU's.
#include <math.h>
#include "d_types.h"

// left/right take dx, top/bottom take dy, in that emission order.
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
