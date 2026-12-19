// The reference links WS_LIST from two translation units (its module
// objects carry two 0x0b/8447 Rich entries); the shared rectangle helpers are
// the first bodies in .text on their own. Keep them in their own unit.
#include <math.h>
#include "d_types.h"

#include "rect_f_offset.inl"

#include "rect_f_floor.inl"
