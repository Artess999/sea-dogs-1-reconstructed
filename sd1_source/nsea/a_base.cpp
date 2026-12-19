#include <windows.h>
#include <math.h>
#include <string.h>
#include "NSEA.h"

// Four global vectors and the wave clock.  The vectors are dynamically
// initialized (the reference has four compiler-generated initializer pairs).
// Declaration order sets the initializer order; the linker places the
// symbols at 0x1000b7d0..0x1000b80c as in the reference image.
NSEA_VEC3 g_deadVecC = MakeVec(-5.0f / (float)sqrt(51.0),
                                 1.0f / (float)sqrt(51.0),
                                 -5.0f / (float)sqrt(51.0));
NSEA_VEC3 g_deadVecB = MakeVec(2.0f, 1.86f, 1.52f);
NSEA_VEC3 g_deadVecA = MakeVec(0.0f, 0.2f, 0.1f);
NSEA_VEC3 g_ambientColor = MakeVec(0.0f, 1.0f, 1.0f);
float g_nseaTime = 0.0f;

NSEA_BASE::NSEA_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(m_104, 0, sizeof(m_104));
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_handle = -1;
}

dword NSEA_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword NSEA_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword NSEA_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword NSEA_BASE::Set6(float v0, float v1, float v2, float v3, float v4,
                      float v5)
{
    m_value[0] = v0;
    m_value[1] = v1;
    m_value[2] = v2;
    m_value[3] = v3;
    m_value[4] = v4;
    m_value[5] = v5;
    return 1;
}

dword NSEA_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword NSEA_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

// ---------------------------------------------------------------------------
// Small vector / 3x3 matrix helpers.
// ---------------------------------------------------------------------------

NSEA_VEC3 * __fastcall Vec3Set(NSEA_VEC3 * out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}

NSEA_VEC3 * NSEA_VEC3::Copy(const NSEA_VEC3 * src)
{
    NSEA_VEC3 * result = this;
    result->x = src->x;
    result->y = src->y;
    result->z = src->z;
    return result;
}

NSEA_VEC3 * __fastcall Vec3Div(NSEA_VEC3 * out, const NSEA_VEC3 * src,
                               float scale)
{
    NSEA_VEC3 t;
    t.x = src->x / scale;
    t.y = src->y / scale;
    t.z = src->z / scale;
    *out = t;
    return out;
}

NSEA_VEC3 * __fastcall Mat3MulVec(NSEA_VEC3 * out, const NSEA_MAT3 * m,
                                  const NSEA_VEC3 * v)
{
    NSEA_VEC3 t;
    t.x = m->m[2] * v->z + m->m[1] * v->y + m->m[0] * v->x;
    t.y = m->m[5] * v->z + m->m[3] * v->x + m->m[4] * v->y;
    t.z = m->m[8] * v->z + m->m[6] * v->x + m->m[7] * v->y;
    *out = t;
    return out;
}

NSEA_MAT3 * __fastcall Mat3MulMat(NSEA_MAT3 * out, const NSEA_MAT3 * a,
                                  const NSEA_MAT3 * b)
{
    NSEA_MAT3 t;
    t.m[0] = a->m[0] * b->m[0] + a->m[1] * b->m[3] + a->m[2] * b->m[6];
    t.m[1] = a->m[0] * b->m[1] + a->m[1] * b->m[4] + a->m[2] * b->m[7];
    t.m[2] = a->m[0] * b->m[2] + a->m[1] * b->m[5] + a->m[2] * b->m[8];
    t.m[3] = a->m[3] * b->m[0] + a->m[4] * b->m[3] + a->m[5] * b->m[6];
    t.m[4] = a->m[3] * b->m[1] + a->m[4] * b->m[4] + a->m[5] * b->m[7];
    t.m[5] = a->m[3] * b->m[2] + a->m[4] * b->m[5] + a->m[5] * b->m[8];
    t.m[6] = a->m[6] * b->m[0] + a->m[7] * b->m[3] + a->m[8] * b->m[6];
    t.m[7] = a->m[6] * b->m[1] + a->m[7] * b->m[4] + a->m[8] * b->m[7];
    t.m[8] = a->m[6] * b->m[2] + a->m[7] * b->m[5] + a->m[8] * b->m[8];
    memcpy(out, &t, sizeof(t));
    return out;
}

NSEA_MAT3 * __fastcall Mat3Scale(NSEA_MAT3 * out, const NSEA_VEC3 * s)
{
    NSEA_MAT3 v;
    v.m[0] = s->x;
    v.m[4] = s->y;
    v.m[1] = 0.0f;
    v.m[2] = 0.0f;
    v.m[3] = 0.0f;
    v.m[5] = 0.0f;
    v.m[6] = 0.0f;
    v.m[7] = 0.0f;
    v.m[8] = s->z;
    *out = v;
    return out;
}

