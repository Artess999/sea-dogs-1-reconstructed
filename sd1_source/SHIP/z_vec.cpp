#include <math.h>
#include "SHIP.h"

CVECTOR::CVECTOR(float vx, float vy, float vz)
    : x(vx), y(vy), z(vz)
{
}

float CVECTOR::LengthSq() const
{
    return x * x + y * y + z * z;
}

CVECTOR * __fastcall VecDivide(CVECTOR * out, const CVECTOR * in, float scale)
{
    out->x = in->x / scale;
    out->y = in->y / scale;
    out->z = in->z / scale;
    return out;
}
