#include <windows.h>
#include <math.h>
#include "g07_geometry.h"

float *__fastcall GeometryScaleVector(float *out, const float *in, float scale)
{
    GeometryVec3 result;
    result.m_x = in[0] / scale;
    result.m_y = in[1] / scale;
    result.m_z = in[2] / scale;
    GeometryVec3 *outVector = reinterpret_cast<GeometryVec3 *>(out);
    *outVector = result;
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
    GeometryVec3 result;
    float negX = -in[0];
    float negY = -in[1];
    float negZ = -in[2];
    result.m_x = negX;
    result.m_y = negY;
    result.m_z = negZ;
    GeometryVec3 *outVector = reinterpret_cast<GeometryVec3 *>(out);
    *outVector = result;
    return out;
}

float *__fastcall GeometrySubtractVector(float *out, const float *left, const float *right)
{
    GeometryVec3 result;
    result.m_x = left[0] - right[0];
    result.m_y = left[1] - right[1];
    result.m_z = left[2] - right[2];
    GeometryVec3 *outVector = reinterpret_cast<GeometryVec3 *>(out);
    *outVector = result;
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
    GeometryVec3 result;
    result.m_x = right[2] * left[1] - left[2] * right[1];
    result.m_y = left[2] * right[0] - right[2] * left[0];
    result.m_z = left[0] * right[1] - right[0] * left[1];
    GeometryVec3 *outVector = reinterpret_cast<GeometryVec3 *>(out);
    *outVector = result;
    return out;
}
