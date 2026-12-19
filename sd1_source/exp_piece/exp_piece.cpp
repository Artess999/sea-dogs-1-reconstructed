#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "exp_piece.h"

// exp_piece.dll: explosion piece entity. The derived translation unit holds
// Init, ProcessMessage and Realize; the base class and export live in
// exp_piece_base.cpp.

dword EXP_PIECE::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);

    if (!m_service)
        return 0;

    char names[5][256] = {
        "particle0.clf",
        "particle1.clf",
        "particle2.clf",
        "particle3.clf",
        "particle4.clf"
    };

    m_flags = 0x12;
    m_vx = 0.0f;
    m_vy = 0.0f;
    m_vz = 0.0f;

    int index = (rand() * 5 - 5) / 32767;
    m_handle = m_api->v06(1, names[index]);

    if (m_handle == -1)
        return 0;

    m_value[1] = 1.0f;
    m_value[3] = (float)rand() * 0.000030518509f;
    m_value[4] = (float)rand() * 0.000030518509f;
    m_fire = -1;
    m_value[5] = (float)rand() * 0.000030518509f;
    m_timer = rand() * 8000 / 32767;
    return 1;
}

dword EXP_PIECE::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        EXP_PIECE_MESSAGE_CURSOR cursor;
        cursor.words = &message->reserved;
        m_34 = *cursor.words++;
        memcpy(m_value, cursor.words, 6 * sizeof(float));
        cursor.words += 6;

        float scale = *(float *)cursor.words++;
        float spread = *(float *)cursor.words;

        float c1 = (float)cos(m_value[4]);
        float s1 = (float)sin(m_value[4]);
        float c2 = (float)cos(m_value[3]);
        float s2 = (float)sin(m_value[3]);

        m_vx = (rand() * spread * 0.000030518509f + c2 * s1) * scale;
        m_vy = (rand() * spread * 0.000030518509f - s2) * scale;
        m_vz = (rand() * spread * 0.000030518509f + c2 * c1) * scale;

        if (rand() & 1)
        {
            m_fire = m_api->v35("fire", 40, 0);
            (VAPI_EVENT_OF(m_api))(m_api, 0x0E, m_fire, 0, "lfff", m_id,
                                        (double)m_value[0], (double)m_value[0],
                                        (double)m_value[0]);

            if (m_fire != -1)
            {
                EXP_NODE * node = (EXP_NODE *)m_api->v40(m_fire);

                if (node)
                {
                    node->m_140 = 0.05f;
                    node->m_20 = m_id;
                    node->m_144 = 0.0f;
                    node->m_148 = 0.0f;
                    node->m_14C = 0.0f;
                    node->m_150 = 1.0f;
                    node->m_154 = 0.0f;
                }
            }
        }
    }

    return 1;
}

struct EXP_VEC
{
    union
    {
        struct { float x; float y; float z; };
        float f[3];
        dword bits[3];
    };

    EXP_VEC() {}
    EXP_VEC(float _x, float _y, float _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }
};

static inline EXP_VEC operator + (const EXP_VEC & a, const EXP_VEC & b)
{
    return EXP_VEC(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline EXP_VEC operator - (const EXP_VEC & a, const EXP_VEC & b)
{
    return EXP_VEC(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline EXP_VEC operator * (const EXP_VEC & a, float f)
{
    return EXP_VEC(a.x * f, a.y * f, a.z * f);
}

dword EXP_PIECE::Realize(dword delta)
{
    float dt = (float)delta * 0.001f;

    long timer = m_timer - (long)delta;
    m_timer = timer;

    EXP_VEC vel;
    vel.x = m_vx;
    vel.y = m_vy - dt * 0.5f;
    m_vy = vel.y;
    vel.z = m_vz;

    float speed = (float)sqrt(vel.z * vel.z + vel.y * vel.y + vel.x * vel.x);
    float half = speed * 0.5f;

    if (half < 0.02f && timer > -1000000)
        m_timer = -1000000;

    float v8 = half * dt;

    EXP_VEC oldPos;
    oldPos.x = m_value[0];
    oldPos.y = m_value[1];
    oldPos.z = m_value[2];

    m_value[3] += v8;
    m_value[4] += v8 + v8;
    m_value[5] += v8 * 4.0f;

    EXP_VEC pos = oldPos + vel * dt;

    dword info[2];
    info[0] = m_34;
    info[1] = 0xFFFFFFFF;

    float probe;
    float out[6];
    float frac = m_service->v32(oldPos.f, pos.f, &probe,
                                &probe, &probe, out, 0x18, info);
    float f = frac;

    if (frac <= 1.0f)
    {
        pos = oldPos + (pos - oldPos) * f;

        float factor = 0.6f / speed;
        if (speed < 0.6f)
            factor = 0.8f;

        if (speed > 1.0f)
        {
            dword handle = (VAPI_EVENT_RET_OF(m_api))(m_api, 0x0E, 0, 0,
                                                       "lfff", (long)out[3],
                                                       (double)(oldPos.x + (pos.x - oldPos.x) * f),
                                                       (double)(oldPos.y + (pos.y - oldPos.y) * f),
                                                       (double)(oldPos.z + (pos.z - oldPos.z) * f));
            m_api->v34("fire", 40, handle);
        }

        EXP_VEC normal;
        normal.x = out[0];
        normal.y = out[1];
        normal.z = out[2];

        vel = vel * factor;

        float dot = normal.x * vel.x + normal.y * vel.y + normal.z * vel.z;
        vel = vel - normal * 2.0f * dot;

        m_vx = vel.x;
        m_vy = vel.y;
        m_vz = vel.z;

        pos = pos + vel * 0.01f;
    }

    if (pos.y < 0.0f || m_timer < -1004000)
    {
        (VAPI_CMD_OF(m_api))(m_api, 0x0C, 0, (word)m_id, 0);
        dword handle = (VAPI_EVENT_RET_OF(m_api))(m_api, 0x0E, 0, 0, "ff",
                                                   (double)m_value[0],
                                                   (double)m_value[2]);
        m_api->v34("fountain", 40, handle);
    }

    if (pos.y < 0.0f || m_timer < 0)
    {
        if (m_fire != -1)
        {
            (VAPI_EVENT_OF(m_api))(m_api, 0x0E, m_fire, 0, "lfff", -1,
                                        (double)m_value[0],
                                        (double)m_value[1],
                                        (double)m_value[2]);
            m_fire = -1;
        }
    }

    m_value[0] = pos.x;
    m_value[1] = pos.y;
    m_value[2] = pos.z;
    return 1;
}
