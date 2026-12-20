#include <windows.h>
#include <math.h>
#include <string.h>
#include "NSEA.h"

// Four global vectors and the wave clock.  The vectors are dynamically
// initialized (the reference has four compiler-generated initializer pairs).
// Declaration order sets the initializer order; the linker places the
// symbols at 0x1000b7d0..0x1000b80c as in the reference image.
NSEA_VEC3 g_deadVecC = MakeVec(-5.0f / (float)sqrt(51.0), 1.0f / (float)sqrt(51.0), -5.0f / (float)sqrt(51.0));
NSEA_VEC3 g_deadVecB = MakeVec(2.0f, 1.86f, 1.52f);
NSEA_VEC3 g_deadVecA = MakeVec(0.0f, 0.2f, 0.1f);
NSEA_VEC3 g_ambientColor = MakeVec(0.0f, 1.0f, 1.0f);
float g_nseaTime = 0.0f;

NSEA_BASE::NSEA_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(unk_104, 0, sizeof(unk_104));
    memset(m_value, 0, sizeof(m_value));
    unk_18 = 1;
    m_handle = -1;
}

dword NSEA_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword NSEA_BASE::Execute(dword delta)
{
    return 0;
}

dword NSEA_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword NSEA_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}

dword NSEA_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword NSEA_BASE::Realize(dword, dword)
{
    return 1;
}

// ---------------------------------------------------------------------------
// Small vector / 3x3 matrix helpers.
// ---------------------------------------------------------------------------

NSEA_VEC3 *__fastcall Vec3Set(NSEA_VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}

NSEA_VEC3 *NSEA_VEC3::Copy(const NSEA_VEC3 *src)
{
    NSEA_VEC3 *result = this;
    result->x = src->x;
    result->y = src->y;
    result->z = src->z;
    return result;
}

NSEA_VEC3 *__fastcall Vec3Div(NSEA_VEC3 *out, const NSEA_VEC3 *src, float scale)
{
    NSEA_VEC3 result;
    result.x = src->x / scale;
    result.y = src->y / scale;
    result.z = src->z / scale;
    *out = result;
    return out;
}

NSEA_VEC3 *__fastcall Mat3MulVec(NSEA_VEC3 *out, const NSEA_MAT3 *mat, const NSEA_VEC3 *vec)
{
    NSEA_VEC3 result;
    result.x = mat->m[2] * vec->z + mat->m[1] * vec->y + mat->m[0] * vec->x;
    result.y = mat->m[5] * vec->z + mat->m[3] * vec->x + mat->m[4] * vec->y;
    result.z = mat->m[8] * vec->z + mat->m[6] * vec->x + mat->m[7] * vec->y;
    *out = result;
    return out;
}

NSEA_MAT3 *__fastcall Mat3MulMat(NSEA_MAT3 *out, const NSEA_MAT3 *left, const NSEA_MAT3 *right)
{
    NSEA_MAT3 result;
    result.m[0] = left->m[0] * right->m[0] + left->m[1] * right->m[3] + left->m[2] * right->m[6];
    result.m[1] = left->m[0] * right->m[1] + left->m[1] * right->m[4] + left->m[2] * right->m[7];
    result.m[2] = left->m[0] * right->m[2] + left->m[1] * right->m[5] + left->m[2] * right->m[8];
    result.m[3] = left->m[3] * right->m[0] + left->m[4] * right->m[3] + left->m[5] * right->m[6];
    result.m[4] = left->m[3] * right->m[1] + left->m[4] * right->m[4] + left->m[5] * right->m[7];
    result.m[5] = left->m[3] * right->m[2] + left->m[4] * right->m[5] + left->m[5] * right->m[8];
    result.m[6] = left->m[6] * right->m[0] + left->m[7] * right->m[3] + left->m[8] * right->m[6];
    result.m[7] = left->m[6] * right->m[1] + left->m[7] * right->m[4] + left->m[8] * right->m[7];
    result.m[8] = left->m[6] * right->m[2] + left->m[7] * right->m[5] + left->m[8] * right->m[8];
    memcpy(out, &result, sizeof(result));
    return out;
}

NSEA_MAT3 *__fastcall Mat3Scale(NSEA_MAT3 *out, const NSEA_VEC3 *scale)
{
    NSEA_MAT3 result;
    result.m[0] = scale->x;
    result.m[4] = scale->y;
    result.m[1] = 0.0f;
    result.m[2] = 0.0f;
    result.m[3] = 0.0f;
    result.m[5] = 0.0f;
    result.m[6] = 0.0f;
    result.m[7] = 0.0f;
    result.m[8] = scale->z;
    *out = result;
    return out;
}
