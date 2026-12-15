// The module's third translation unit: only RECT_F::Offset is linked.
#include "d_types.h"

void RECT_F::Offset(float dx, float dy)
{
    left = left + dx;
    right = right + dx;
    top = top + dy;
    bottom = bottom + dy;
}
