#include <windows.h>
#include <math.h>
#include "g07_geometry.h"

float *__fastcall GeometryScaleVector(float *out, const float *in, float scale)
{
    GeometryVec3 scaledVector;
    scaledVector.m_x = in[0] / scale;
    scaledVector.m_y = in[1] / scale;
    scaledVector.m_z = in[2] / scale;
    GeometryVec3 *outVector = reinterpret_cast<GeometryVec3 *>(out);
    *outVector = scaledVector;
    return out;
}

GeometryVec3 *GeometryVec3::Set(float x, float y, float z)
{
    m_x = x;
    m_y = y;
    m_z = z;
    return this;
}

float *__fastcall GeometryNegateVector(float *out, const float *in)
{
    GeometryVec3 negatedVector;
    float negX = -in[0];
    float negY = -in[1];
    float negZ = -in[2];
    negatedVector.m_x = negX;
    negatedVector.m_y = negY;
    negatedVector.m_z = negZ;
    GeometryVec3 *outVector = reinterpret_cast<GeometryVec3 *>(out);
    *outVector = negatedVector;
    return out;
}

float *__fastcall GeometrySubtractVector(float *out, const float *left, const float *right)
{
    GeometryVec3 differenceVector;
    differenceVector.m_x = left[0] - right[0];
    differenceVector.m_y = left[1] - right[1];
    differenceVector.m_z = left[2] - right[2];
    GeometryVec3 *outVector = reinterpret_cast<GeometryVec3 *>(out);
    *outVector = differenceVector;
    return out;
}

double __fastcall GeometryLengthSquared(const float *vector)
{
    return vector[0] * vector[0] + vector[1] * vector[1] + vector[2] * vector[2];
}

double __fastcall GeometryDot(const float *left, const float *right)
{
    return left[2] * right[2] + left[1] * right[1] + left[0] * right[0];
}

float *__fastcall GeometryCross(float *out, const float *left, const float *right)
{
    GeometryVec3 crossProduct;
    crossProduct.m_x = right[2] * left[1] - left[2] * right[1];
    crossProduct.m_y = left[2] * right[0] - right[2] * left[0];
    crossProduct.m_z = left[0] * right[1] - right[0] * left[1];
    GeometryVec3 *outVector = reinterpret_cast<GeometryVec3 *>(out);
    *outVector = crossProduct;
    return out;
}
