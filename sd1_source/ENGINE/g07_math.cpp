#include <windows.h>
#include <math.h>
#include "g07_geometry.h"

// 0x405c30
float *__fastcall GeometryScaleVector(float *out, const float *in, float scale)
{
    double scaledZDouble;
    float scaledX;
    float scaledY;
    float scaledZ;
    scaledX = in[0] / scale;
    scaledY = in[1] / scale;
    scaledZDouble = in[2] / scale;
    out[0] = scaledX;
    out[1] = scaledY;
    scaledZ = (float)scaledZDouble;
    out[2] = scaledZ;
    return out;
}

// 0x406550
GeometryVec3 *GeometryVec3::Set(float x, float y, float z)
{
    m_x = x;
    m_y = y;
    m_z = z;
    return this;
}

// 0x406570
float *__fastcall GeometryNegateVector(float *out, const float *in)
{
    double negZDouble;
    float negX;
    float negY;
    float negZ;
    negX = -in[0];
    negY = -in[1];
    negZDouble = -in[2];
    out[0] = negX;
    negZ = (float)negZDouble;
    out[1] = negY;
    out[2] = negZ;
    return out;
}

// 0x4065b0
float *__fastcall GeometrySubtractVector(float *out, const float *left, const float *right)
{
    double diffZDouble;
    float diffX;
    float diffY;
    float diffZ;
    diffX = left[0] - right[0];
    diffY = left[1] - right[1];
    diffZDouble = left[2] - right[2];
    out[0] = diffX;
    diffZ = (float)diffZDouble;
    out[1] = diffY;
    out[2] = diffZ;
    return out;
}

// 0x406600
double __fastcall GeometryLengthSquared(const float *vector)
{
    return vector[0] * vector[0] + vector[1] * vector[1] + vector[2] * vector[2];
}

// 0x406620
double __fastcall GeometryDot(const float *left, const float *right)
{
    return left[2] * right[2] + left[1] * right[1] + left[0] * right[0];
}

// 0x406640
float *__fastcall GeometryCross(float *out, const float *left, const float *right)
{
    double leftRightProduct;
    double rightLeftProduct;
    float crossX;
    float crossY;
    float crossZ;
    crossX = right[2] * left[1] - left[2] * right[1];
    crossY = left[2] * right[0] - right[2] * left[0];
    leftRightProduct = left[0] * right[1];
    rightLeftProduct = right[0] * left[1];
    out[0] = crossX;
    out[1] = crossY;
    crossZ = (float)(leftRightProduct - rightLeftProduct);
    out[2] = crossZ;
    return out;
}
