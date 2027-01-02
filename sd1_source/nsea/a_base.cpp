#include <windows.h>
#include <math.h>
#include <string.h>
#include "NSEA.h"

CVECTOR g_deadVecC = MakeVec(-5.0f / (float)sqrt(51.0), 1.0f / (float)sqrt(51.0), -5.0f / (float)sqrt(51.0));
CVECTOR g_deadVecB = MakeVec(2.0f, 1.86f, 1.52f);
CVECTOR g_specularTint = MakeVec(0.0f, 0.2f, 0.1f);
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

dword GAME_ENTITY::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_value[0] = posX;
    m_value[1] = posY;
    m_value[2] = posZ;
    m_value[3] = dirX;
    m_value[4] = dirY;
    m_value[5] = dirZ;
    return 1;
}

dword GAME_ENTITY::SetValue(dword componentIndex, float componentValue)
{
    if (componentIndex >= GAME_ENTITY_VALUE_COUNT)
    {
        return 0;
    }
    m_value[componentIndex] = componentValue;
    return 1;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

CVECTOR *__fastcall Vec3Set(CVECTOR *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}

CVECTOR *CVECTOR::Copy(const CVECTOR *src)
{
    CVECTOR *self = this;
    self->x = src->x;
    self->y = src->y;
    self->z = src->z;
    return self;
}

CVECTOR *__fastcall Vec3Div(CVECTOR *out, const CVECTOR *src, float scale)
{
    CVECTOR dividedVector;
    dividedVector.x = src->x / scale;
    dividedVector.y = src->y / scale;
    dividedVector.z = src->z / scale;
    *out = dividedVector;
    return out;
}

CVECTOR *__fastcall Mat3MulVec(CVECTOR *out, const NSEA_MAT3 *mat, const CVECTOR *vec)
{
    CVECTOR transformedVector;
    transformedVector.x = mat->m[2] * vec->z + mat->m[1] * vec->y + mat->m[0] * vec->x;
    transformedVector.y = mat->m[5] * vec->z + mat->m[3] * vec->x + mat->m[4] * vec->y;
    transformedVector.z = mat->m[8] * vec->z + mat->m[6] * vec->x + mat->m[7] * vec->y;
    *out = transformedVector;
    return out;
}

NSEA_MAT3 *__fastcall Mat3MulMat(NSEA_MAT3 *out, const NSEA_MAT3 *left, const NSEA_MAT3 *right)
{
    NSEA_MAT3 productMatrix;
    productMatrix.m[0] = left->m[0] * right->m[0] + left->m[1] * right->m[3] + left->m[2] * right->m[6];
    productMatrix.m[1] = left->m[0] * right->m[1] + left->m[1] * right->m[4] + left->m[2] * right->m[7];
    productMatrix.m[2] = left->m[0] * right->m[2] + left->m[1] * right->m[5] + left->m[2] * right->m[8];
    productMatrix.m[3] = left->m[3] * right->m[0] + left->m[4] * right->m[3] + left->m[5] * right->m[6];
    productMatrix.m[4] = left->m[3] * right->m[1] + left->m[4] * right->m[4] + left->m[5] * right->m[7];
    productMatrix.m[5] = left->m[3] * right->m[2] + left->m[4] * right->m[5] + left->m[5] * right->m[8];
    productMatrix.m[6] = left->m[6] * right->m[0] + left->m[7] * right->m[3] + left->m[8] * right->m[6];
    productMatrix.m[7] = left->m[6] * right->m[1] + left->m[7] * right->m[4] + left->m[8] * right->m[7];
    productMatrix.m[8] = left->m[6] * right->m[2] + left->m[7] * right->m[5] + left->m[8] * right->m[8];
    memcpy(out, &productMatrix, sizeof(productMatrix));
    return out;
}

NSEA_MAT3 *__fastcall Mat3Scale(NSEA_MAT3 *out, const CVECTOR *scale)
{
    NSEA_MAT3 scaleMatrix;
    scaleMatrix.m[0] = scale->x;
    scaleMatrix.m[4] = scale->y;
    scaleMatrix.m[1] = 0.0f;
    scaleMatrix.m[2] = 0.0f;
    scaleMatrix.m[3] = 0.0f;
    scaleMatrix.m[5] = 0.0f;
    scaleMatrix.m[6] = 0.0f;
    scaleMatrix.m[7] = 0.0f;
    scaleMatrix.m[8] = scale->z;
    *out = scaleMatrix;
    return out;
}
