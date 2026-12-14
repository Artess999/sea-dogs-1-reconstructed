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

    m_service = (SERVICE *)m_api->v59(m_api->v50(2));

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
        dword * values = (dword *)&message->reserved;
        m_34 = *values++;
        memcpy(m_value, values, 6 * sizeof(float));
        values += 6;

        float scale = *(float *)values++;
        float spread = *(float *)values;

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
            (EXP_EVENT_OF(m_api, 0xB8))(m_api, 0x0E, m_fire, 0, "lfff", m_id,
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

dword EXP_PIECE::Realize(dword delta)
{
    float dt = (float)delta * 0.001f;

    long timer = m_timer - (long)delta;
    m_timer = timer;

    float vy = m_vy - dt * 0.5f;
    m_vy = vy;

    float vx = m_vx;
    float vz = m_vz;

    float speed = (float)sqrt(vz * vz + vy * vy + vx * vx);
    float half = speed * 0.5f;

    if (half < 0.02f && timer > -1000000)
        m_timer = -1000000;

    float v8 = half * dt;

    float old[3];
    old[0] = m_value[0];
    old[1] = m_value[1];
    old[2] = m_value[2];

    m_value[3] = v8 + m_value[3];
    m_value[4] = v8 + v8 + m_value[4];
    m_value[5] = v8 * 4.0f + m_value[5];

    float vydt = vy * dt;
    float vzdt = vz * dt;

    float out[6];
    float pos[3];

    out[0] = vx * dt + old[0];
    pos[0] = out[0];
    out[1] = vydt + old[1];
    pos[1] = out[1];
    out[2] = vzdt + old[2];
    pos[2] = out[2];

    dword info[2];
    info[0] = m_34;
    info[1] = 0xFFFFFFFF;

    float probe;
    float frac = m_service->v32(old, pos, &probe, &probe, &probe, out,
                                0x18, info);
    float f = frac;

    if (frac <= 1.0f)
    {
        float dy = pos[1] - old[1];
        float dz = pos[2] - old[2];
        float v53 = dy * f;
        float v54 = dz * f;
        float hitx = (pos[0] - old[0]) * f + old[0];
        pos[0] = hitx;
        float hity = v53 + old[1];
        pos[1] = hity;
        float hitz = v54 + old[2];
        float speedCopy = speed;
        pos[2] = hitz;

        float factor = 0.6f / speed;
        if (speedCopy < 0.6f)
            factor = 0.8f;

        if (speedCopy > 1.0f)
        {
            float pz = (hitz - old[2]) * f + old[2];
            float py = (hity - old[1]) * f + old[1];
            float px = (hitx - old[0]) * f + old[0];

            dword handle = (EXP_EVENT_OF(m_api, 0xBC))(m_api, 0x0E, 0, 0,
                                                       "lfff", (long)out[3],
                                                       (double)px,
                                                       (double)py,
                                                       (double)pz);
            m_api->v34("fire", 40, handle);
        }

        float v16 = vx * factor;
        float v44 = vy * factor;
        float v45 = vz * factor;

        float dot = out[2] * v45 + out[1] * v44 + out[0] * v16;
        float v41 = (out[1] + out[1]) * dot;
        float v42 = (out[2] + out[2]) * dot;

        float v17 = v44 - v41;
        float v48 = v45 - v42;
        float v18 = v16 - (out[0] + out[0]) * dot;

        m_vx = v18;
        m_vy = v17;
        m_vz = v48;

        pos[0] = v18 * 0.01f + pos[0];
        pos[1] = v17 * 0.01f + pos[1];
        pos[2] = v48 * 0.01f + pos[2];
    }

    if (pos[1] < 0.0f || m_timer < -1004000)
    {
        (EXP_EVENT_OF(m_api, 0xB4))(m_api, 0x0C, 0, (word)m_id, 0);
        dword handle = (EXP_EVENT_OF(m_api, 0xBC))(m_api, 0x0E, 0, 0, "ff",
                                                   (double)m_value[0],
                                                   (double)m_value[2]);
        m_api->v34("fountain", 40, handle);
    }

    if (pos[1] < 0.0f || m_timer < 0)
    {
        if (m_fire != -1)
        {
            (EXP_EVENT_OF(m_api, 0xB8))(m_api, 0x0E, m_fire, 0, "lfff", -1,
                                        (double)m_value[0],
                                        (double)m_value[1],
                                        (double)m_value[2]);
            m_fire = -1;
        }
    }

    m_value[0] = pos[0];
    m_value[1] = pos[1];
    m_value[2] = pos[2];
    return 1;
}
