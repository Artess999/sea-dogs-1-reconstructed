#ifndef _MATH_UTILS_H_
#define _MATH_UTILS_H_

#include <math.h>

__inline int RoundToNearestInt(double value)
{
    double floorValue = floor(value);
    int lower = (int)floorValue;
    double fraction = value - floorValue;
    if (fraction > 0.5)
    {
        return lower + 1;
    }
    if (fraction < 0.5)
    {
        return lower;
    }
    return (lower & 1) ? lower + 1 : lower;
}

#endif
