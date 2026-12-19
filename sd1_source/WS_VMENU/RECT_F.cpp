// The reference links WS_VMENU from two translation units (its module objects
// carry two 0x0b/8447 Rich entries), and RECT_F::Floor is the first function in
// .text on its own. Keep the shared rectangle helper in its own unit so the
// object set and the section layout match.
#include <math.h>
#include "d_types.h"

#include "rect_f_floor.inl"


