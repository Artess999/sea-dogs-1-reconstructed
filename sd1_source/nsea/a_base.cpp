#include <windows.h>
#include <math.h>
#include <string.h>
#include "NSEA.h"

// Four global vectors and the wave clock.  The vectors are dynamically
// initialized (the reference has four compiler-generated initializer pairs).
// Declaration order sets the initializer order; the linker places the
// symbols at 0x1000b7d0..0x1000b80c as in the reference image.
CVECTOR g_deadVecC = MakeVec(-5.0f / (float)sqrt(51.0), 1.0f / (float)sqrt(51.0), -5.0f / (float)sqrt(51.0));
CVECTOR g_deadVecB = MakeVec(2.0f, 1.86f, 1.52f);
CVECTOR g_deadVecA = MakeVec(0.0f, 0.2f, 0.1f);
CVECTOR g_ambientColor = MakeVec(0.0f, 1.0f, 1.0f);
float g_nseaTime = 0.0f;

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(m_value, 0, sizeof(m_value));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword GAME_ENTITY::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}

dword GAME_ENTITY::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

// ---------------------------------------------------------------------------
// Small vector / 3x3 matrix helpers.
// ---------------------------------------------------------------------------

CVECTOR *__fastcall Vec3Set(CVECTOR *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}

CVECTOR *CVECTOR::Copy(const CVECTOR *src)
{
    CVECTOR *result = this;
    result->x = src->x;
    result->y = src->y;
    result->z = src->z;
    return result;
}

CVECTOR *__fastcall Vec3Div(CVECTOR *out, const CVECTOR *src, float scale)
{
    CVECTOR result;
    result.x = src->x / scale;
    result.y = src->y / scale;
    result.z = src->z / scale;
    *out = result;
    return out;
}

CVECTOR *__fastcall Mat3MulVec(CVECTOR *out, const NSEA_MAT3 *mat, const CVECTOR *vec)
{
    CVECTOR result;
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

NSEA_MAT3 *__fastcall Mat3Scale(NSEA_MAT3 *out, const CVECTOR *scale)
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
