#include <windows.h>
#include "engine_views.h"
#include "vec3.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "FALL.h"

static char g_sea[] = "sea";
static char g_island[] = "island";
static char g_fort[] = "fort";
static char g_model[] = "model";
static char g_alphablender[] = "alphablender";
static char g_l[] = "l";

static inline VEC3_UNION MakeVec3(float x, float y, float z)
{
    VEC3_UNION v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

static inline VEC3_UNION operator + (const VEC3_UNION & a,
                                    const VEC3_UNION & b)
{
    return MakeVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline VEC3_UNION operator - (const VEC3_UNION & a,
                                    const VEC3_UNION & b)
{
    return MakeVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline VEC3_UNION operator - (const VEC3_UNION & a)
{
    return MakeVec3(-a.x, -a.y, -a.z);
}

static inline VEC3_UNION operator * (const VEC3_UNION & a, float s)
{
    return MakeVec3(a.x * s, a.y * s, a.z * s);
}

static inline VEC3_UNION operator * (float s, const VEC3_UNION & a)
{
    return MakeVec3(s * a.x, s * a.y, s * a.z);
}

static inline VEC3_UNION operator / (const VEC3_UNION & a, float s)
{
    return MakeVec3(a.x / s, a.y / s, a.z / s);
}

static inline float Dot(const VEC3_UNION & a, const VEC3_UNION & b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline VEC3_UNION Cross(const VEC3_UNION & a, const VEC3_UNION & b)
{
    return MakeVec3(a.y * b.z - a.z * b.y,
                    a.z * b.x - a.x * b.z,
                    a.x * b.y - a.y * b.x);
}

struct FALL_MESSAGE_0E
{
    MESSAGE_HEAD head;      // +0x00 .. +0x0F
    dword flags;            // +0x10
    float v1x;              // +0x14
    float v1y;              // +0x18
    float v1z;              // +0x1C
    float v2x;              // +0x20
    float v2y;              // +0x24
    float v2z;              // +0x28
    float param;            // +0x2C
};

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new FALL;
}

dword FALL::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (FALL_SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_flags = 0x11;
    VEC3_UNION zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    m_vec3 = zero;
    return 1;
}

dword FALL::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    dword * p = &message->reserved;
    if (message->head.type == 0x0E)
    {
        m_state = *p++;
        m_vec1.x = *(float *)p++;
        m_vec1.y = *(float *)p++;
        m_vec1.z = *(float *)p++;
        m_vec2.x = *(float *)p++;
        m_vec2.y = *(float *)p++;
        m_vec2.z = *(float *)p;
        m_15C = *(float *)(p + 1);
    }
    return 1;
}

dword FALL::Realize(dword delta)
{
    float dt = (float)delta * 0.001f;

    FALL_SCAN_OUT scan;
    dword * list = m_api->v85(m_04, &scan);
    dword ids[256];
    memcpy(ids, list, scan.count * sizeof(dword));
    dword targetId = ids[1];

    VEC3_UNION d2 = dt * m_vec2;

    VEC3_UNION v1 = dt * m_vec1;
    float dx = v1.x;
    float dy = v1.y;
    float dz = v1.z;

    if (m_state & 0x100)
    {
        float factor = (float)fabs(m_vec2.z) * 0.1f - 0.03f;
        if (factor < 0.0f)
            factor = 0.0f;
        dy = v1.y * factor;
        if (factor == 0.0f)
            dy = dt * 0.05f;

        if (m_vec2.z < 0.0f)
            m_vec2.z = m_vec2.z - ((float)pow(1.2f, dt) - 1.0f);
        else
            m_vec2.z = ((float)pow(1.2f, dt) - 1.0f) + m_vec2.z;
    }

    VEC3_UNION pos;
    pos.x = m_values.pos.x + dx;
    pos.y = m_values.pos.y + dy;
    pos.z = m_values.pos.z + dz;

    m_values.pos.x = dx + m_values.pos.x;
    m_values.pos.y = dy + m_values.pos.y;
    m_values.pos.z = dz + m_values.pos.z;

    m_values.vel = m_values.vel + d2;

    m_service->s37(targetId);
    m_service->s37(m_04);

    FALL_OBJECT * obj = (FALL_OBJECT *)m_api->v40(targetId);
    if (!obj)
        return (dword)-1;

    SEA_HEIGHT_API * sea = (SEA_HEIGHT_API *)m_api->v40(m_api->v42(g_sea, 0));

    if (!sea || (m_state & 4))
    {
        m_vec1.y = m_vec1.y - dt;
    }
    else
    {
        VEC3_UNION accel = MakeVec3(0.0f, 0.0f, 0.0f);
        VEC3_UNION torque = MakeVec3(0.0f, 0.0f, 0.0f);
        VEC3_UNION pt;

        for (int i = 0; i < 4; ++i)
        {
            pt.x = (float)i * m_11C * 0.6666667f - m_11C;

            for (int j = 0; j < 4; ++j)
            {
                pt.z = (float)j * m_124 * 0.6666667f - m_124;

                for (int k = 0; k < 4; ++k)
                {
                    pt.y = (float)k * m_120 * 0.6666667f - m_120;

                    VEC3_UNION own;
                    own.x = pt.x * m_matrix[0] + pt.y * m_matrix[4] +
                            pt.z * m_matrix[8] + m_matrix[12];
                    own.y = pt.y * m_matrix[5] + pt.z * m_matrix[9] +
                            pt.x * m_matrix[1] + m_matrix[13];
                    own.z = pt.x * m_matrix[2] + pt.y * m_matrix[6] +
                            pt.z * m_matrix[10] + m_matrix[14];

                    VEC3_UNION other;
                    other.x = pt.y * obj->matrix[4] +
                              pt.z * obj->matrix[8] +
                              pt.x * obj->matrix[0] + obj->matrix[12];
                    other.y = pt.x * obj->matrix[1] +
                              pt.y * obj->matrix[5] +
                              pt.z * obj->matrix[9] + obj->matrix[13];
                    other.z = pt.y * obj->matrix[6] +
                              pt.z * obj->matrix[10] +
                              pt.x * obj->matrix[2] + obj->matrix[14];

                    float v29;
                    if (own.y - sea->GetHeight(own.x, own.z) >= 0.0f)
                    {
                        v29 = accel.y;
                    }
                    else
                    {
                        float v27 = 1.0f / m_15C + accel.y;
                        VEC3_UNION v28 = m_vec1 * 3.0f;
                        accel.x = accel.x - v28.x;
                        v29 = v27 - v28.y;
                        accel.z = accel.z - v28.z;

                        float length = (float)sqrt(m_11C * m_11C +
                                                   m_120 * m_120 +
                                                   m_124 * m_124);
                        VEC3_UNION axis;
                        axis.x = m_matrix[1] / m_15C;
                        axis.y = m_matrix[5] / m_15C;
                        axis.z = m_matrix[9] / m_15C;
                        torque = torque + Cross(pt, axis) * 10.0f / length;

                        VEC3_UNION diff = other - own;
                        VEC3_UNION local;
                        local.x = diff.y * m_matrix[1] +
                                  diff.z * m_matrix[2] +
                                  diff.x * m_matrix[0];
                        local.y = diff.x * m_matrix[4] +
                                  diff.y * m_matrix[5] +
                                  diff.z * m_matrix[6];
                        local.z = diff.x * m_matrix[8] +
                                  diff.y * m_matrix[9] +
                                  diff.z * m_matrix[10];
                        torque = torque + Cross(pt, local) * 30.0f /
                                          (m_11C * m_11C +
                                           m_120 * m_120 +
                                           m_124 * m_124);
                        torque = torque - m_vec2 * 5.0f;
                    }

                    accel.y = v29 - 1.0f;

                    VEC3_UNION axis2 = MakeVec3(m_matrix[1], m_matrix[5],
                                               m_matrix[9]);
                    torque = torque + Cross(pt, -axis2) * 10.0f /
                                      (float)sqrt(m_11C * m_11C +
                                                  m_120 * m_120 +
                                                  m_124 * m_124);
                }
            }
        }

        accel = accel * 0.015625f;
        torque = torque * 0.015625f;
        m_vec1 = m_vec1 + accel * dt;
        m_vec2 = m_vec2 + torque * dt;
        m_vec2.y = 0.0f;
    }

    if ((m_state & 2) == 0)
    {
        long targets[4];
        int n = 0;

        targets[n] = m_api->v05(g_island, 0);
        if (targets[n] != -1)
            n++;
        targets[n] = m_api->v05(g_fort, 0);
        if (targets[n] != -1)
            n++;
        if (m_state & 1)
            targets[n] = m_api->v05(g_model, 0);
        if (targets[n] != -1)
            n++;
        targets[n] = -1;

        VEC3_UNION scanVel = m_values.vel;
        VEC3_UNION scanExtent = MakeVec3(m_11C * 8.0f, m_120 * 8.0f,
                                        m_124 * 8.0f);

        dword scanResult = 0;
        obj->flags = obj->flags & ~8;
        if (m_service->s31(&pos, &scanVel, &scanExtent, &scanResult, 4,
                           (dword *)targets))
        {
            VEC3_UNION hitPos = pos;
            float bestFrac = 1.0f;
            VEC3_UNION vec1 = m_vec1;
            VEC3_UNION vec2 = m_vec2;

            dword handle = obj->m_10;
            int groups = (int)m_service->s20(handle);

            for (int gi = 0; gi < groups; ++gi)
            {
                FALL_POINT * points = 0;
                void * otherInfo = 0;
                FALL_GROUP * group =
                    (FALL_GROUP *)m_service->s21(&points, &otherInfo,
                                                  handle, gi);
                int count = group->count;

                for (int pi = 0; pi < count; ++pi)
                {
                    FALL_POINT * pt = points + pi;

                    VEC3_UNION other;
                    other.x = pt->z * obj->matrix[8] +
                              pt->y * obj->matrix[4] +
                              pt->x * obj->matrix[0] + obj->matrix[12];
                    other.y = pt->z * obj->matrix[9] +
                              pt->y * obj->matrix[5] +
                              pt->x * obj->matrix[1] + obj->matrix[13];
                    other.z = pt->z * obj->matrix[10] +
                              pt->y * obj->matrix[6] +
                              pt->x * obj->matrix[2] + obj->matrix[14];

                    VEC3_UNION own;
                    own.x = pt->z * m_matrix[8] +
                            pt->y * m_matrix[4] +
                            pt->x * m_matrix[0] + m_matrix[12];
                    own.y = pt->z * m_matrix[9] +
                            pt->y * m_matrix[5] +
                            pt->x * m_matrix[1] + m_matrix[13];
                    own.z = pt->z * m_matrix[10] +
                            pt->y * m_matrix[6] +
                            pt->x * m_matrix[2] + m_matrix[14];

                    VEC3_UNION hitPoint;
                    VEC3_UNION normal;
                    dword hitFlag;
                    dword hitParam;

                    float frac = m_service->s32(other.f, own.f, &hitPoint,
                                                &hitFlag, &hitParam,
                                                normal.f, 0, targets);

                    if (frac <= bestFrac)
                    {
                        bestFrac = frac;
                        float k = 1.0f - frac + 0.03f;
                        hitPos = pos + (other - own) * k;

                        VEC3_UNION v = m_vec1;
                        float dot = normal.x * v.x + v.y * normal.y +
                                    v.z * normal.z;
                        VEC3_UNION refl = v - normal * (dot + dot);
                        float lenV = (float)sqrt(v.x * v.x + v.z * v.z +
                                                 v.y * v.y);
                        float lenR = (float)sqrt(refl.x * refl.x +
                                                 refl.z * refl.z +
                                                 refl.y * refl.y);
                        float vnx = v.x / lenV;
                        float vny = v.y / lenV;
                        float rnx = refl.x / lenR;
                        float rny = refl.y / lenR;
                        float scale = (rnx * vnx +
                                       refl.z / lenR * (v.z / lenV) +
                                       rny * vny + 1.0f) * 0.5f;
                        vec1 = refl * scale;

                        VEC3_UNION ptVec = MakeVec3(pt->x, pt->y, pt->z);
                        VEC3_UNION impulse = hitPos - pos;
                        VEC3_UNION local;
                        local.x = impulse.y * m_matrix[1] +
                                  impulse.z * m_matrix[2] +
                                  impulse.x * m_matrix[0];
                        local.y = impulse.x * m_matrix[4] +
                                  impulse.y * m_matrix[5] +
                                  impulse.z * m_matrix[6];
                        local.z = impulse.x * m_matrix[8] +
                                  impulse.y * m_matrix[9] +
                                  impulse.z * m_matrix[10];
                        float lenS = (float)sqrt(m_11C * m_11C +
                                                 m_120 * m_120 +
                                                 m_124 * m_124);
                        vec2 = Cross(ptVec, local) * 30.0f / lenS;
                    }
                }
            }

            m_vec2 = vec2;
            m_vec1 = vec1;
            pos = hitPos;
        }
    }

    obj->flags = obj->flags | 8;
    m_values.pos = pos;

    if (pos.y < -3.0f)
    {
        dword alphaId = m_api->v42(g_alphablender, 0);
        for (int i = 1; i < (int)scan.count; ++i)
        {
            dword id = ids[i];
            FALL_OBJECT * otherObj = (FALL_OBJECT *)m_api->v40(id);
            (VAPI_EVENT_OF(m_api))(m_api, 0x10005, alphaId, 0, g_l,
                                   otherObj->m_10);
            m_api->v37(id);
        }
        (VAPI_CMD_OF(m_api))(m_api, 0x0C, 0, (word)m_04, 0);
    }
    return 1;
}

