#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "FLAG.h"

// Vector helper: out = left + right with w = 1.
FLAG_VEC4 &__fastcall FLAG_AddVectors(FLAG_VEC4 &out, const FLAG_VEC4 &left, const FLAG_VEC4 &right)
{
    double coords[4];
    coords[0] = left.x + right.x;
    coords[1] = left.y + right.y;
    out.w = 1.0;
    coords[2] = left.z + right.z;
    out.x = coords[0];
    out.y = coords[1];
    out.z = coords[2];
    return out;
}
