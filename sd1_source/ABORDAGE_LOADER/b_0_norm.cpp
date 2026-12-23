#include "ABORDAGE_LOADER.h"

double __stdcall NormalizeAngle(float angle)
{
    if (angle >= 6.283185307179586)
        angle -= (double)((int)(angle * 0.15915494309189535) * 2) * g_pi;

    if (angle < g_zeroF)
        return (angle + (double)((int)(angle * 0.15915494309189535) * -2) * g_pi) + 6.283185307179586;

    return angle;
}
