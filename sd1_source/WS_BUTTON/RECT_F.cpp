// WS_BUTTON links two module objects (two 0x0b/8447 Rich entries) and its first
// body in .text is the rectangle hit test at 0x10001000.
#include "d_types.h"

// Inclusive bounds on both axes, written as one short-circuit condition: the
// reference jumps every failed test to a single `return 0`, and only the first
// (which still has x in st(0) after `fcom`) enters through an `fstp st`.
dword RECT_F::IsInside(long x, long y)
{
    if (x < left || x > right || y < top || y > bottom)
        return 0;

    return 1;
}
