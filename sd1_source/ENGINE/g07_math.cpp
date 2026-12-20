#include <windows.h>
#include <math.h>
#include "g07_geometry.h"

// 0x405c30
float * __fastcall GeometryScaleVector(float * out, const float * in, float scale)
{
    double v4;
    float v5;
    float v6;
    float v7;
    v5 = in[0] / scale;
    v6 = in[1] / scale;
    v4 = in[2] / scale;
    out[0] = v5;
    out[1] = v6;
    v7 = (float)v4;
    out[2] = v7;
    return out;
}

// 0x406550
GeometryVec3 * GeometryVec3::Set(float x, float y, float z)
{
    m_x = x;
    m_y = y;
    m_z = z;
    return this;
}

// 0x406570
float * __fastcall GeometryNegateVector(float * out, const float * in)
{
    double v3;
    float v4;
    float v5;
    float v6;
    v4 = -in[0];
    v5 = -in[1];
    v3 = -in[2];
    out[0] = v4;
    v6 = (float)v3;
    out[1] = v5;
    out[2] = v6;
    return out;
}

// 0x4065b0
float * __fastcall GeometrySubtractVector(float * out, const float * a, const float * b)
{
    double v4;
    float v5;
    float v6;
    float v7;
    v5 = a[0] - b[0];
    v6 = a[1] - b[1];
    v4 = a[2] - b[2];
    out[0] = v5;
    v7 = (float)v4;
    out[1] = v6;
    out[2] = v7;
    return out;
}

// 0x406600
double __fastcall GeometryLengthSquared(const float * v)
{
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

// 0x406620
double __fastcall GeometryDot(const float * a, const float * b)
{
    return a[2] * b[2] + a[1] * b[1] + a[0] * b[0];
}

// 0x406640
float * __fastcall GeometryCross(float * out, const float * a, const float * b)
{
    double v4;
    double v5;
    float v6;
    float v7;
    float v8;
    v6 = b[2] * a[1] - a[2] * b[1];
    v7 = a[2] * b[0] - b[2] * a[0];
    v4 = a[0] * b[1];
    v5 = b[0] * a[1];
    out[0] = v6;
    out[1] = v7;
    v8 = (float)(v4 - v5);
    out[2] = v8;
    return out;
}
