#include <math.h>
#include "SHIP.h"

CVECTOR::CVECTOR(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue)
{
}

float CVECTOR::LengthSq() const
{
    return x * x + y * y + z * z;
}

CVECTOR *__fastcall VecDivide(CVECTOR *out, const CVECTOR *in, float scale)
{
    CVECTOR result;
    result.x = in->x / scale;
    result.y = in->y / scale;
    result.z = in->z / scale;
    *out = result;
    return out;
}
