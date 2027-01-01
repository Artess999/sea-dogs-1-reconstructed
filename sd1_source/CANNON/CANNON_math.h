#ifndef _CANNON_MATH_H_
#define _CANNON_MATH_H_

#include <math.h>

inline float CannonBearingRaw(float toX, float toZ, float fromX, float fromZ)
{
    float xShift = toX - fromX;
    float zShift = toZ - fromZ;
    if (xShift == 0.0f)
        return 0.0f;
    float slope = zShift / xShift;
    float direction;
    if (toX > fromX)
        direction = (float)(1.5707963267948966 - atan(slope));
    else
        direction = (float)(4.71238898038469 - atan(slope));
    return (float)(direction - 3.141592653589793);
}

#endif
