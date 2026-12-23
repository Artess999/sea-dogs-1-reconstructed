#include <math.h>
#include "ABORDAGE_LOADER.h"

double __stdcall CalcAngle(float sourceX, float sourceY, float targetX, float targetY)
{
    float deltaX = sourceX - targetX;

    if (deltaX == g_zeroF)
        return NormalizeAngle((float)(g_zeroF - g_pi));

    double slope = (sourceY - targetY) / deltaX;
    double angle;

    if (sourceX > targetX)
        angle = 1.5707963267948966 - atan(slope) - g_pi;
    else
        angle = 4.71238898038469 - atan(slope) - g_pi;

    return NormalizeAngle((float)angle);
}
