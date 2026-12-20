#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "CANCLOUDS.h"

// The texture index the module keeps for its lifetime (0xFFFFFFFF until the
// first load).
static long g_texture = -1;
static dword g_eventData;
static const float s_rand_scale = 0.000030518509f;

__declspec(dllexport) Entity * CreateEntity()
{
    return new CANCLOUDS;
}

dword CANCLOUDS::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderer = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(), 2);
    if (!m_renderer)
        return 0;

    long id = ((VAPI *)m_api)->v42("coordinator", "coordinator");
    if (id >= 0)
        m_node = (CANCLOUDS_NODE *)((VAPI *)m_api)->v40(id);

    long tex = g_texture;
    m_0C = 1;
    m_A8 = 100;
    m_8C = 0.0f;
    m_90 = 0.0f;
    m_94 = 0.0f;
    m_98 = 1.0f;
    m_9C = 0.0f;
    m_A0 = 0.0f;
    m_AC = 0.0f;
    m_A4 = 0.0f;

    if (tex == -1)
        g_texture = m_renderer->v06("smoke.tf");

    for (long i = 0; i < 20; ++i)
        m_particle[i].flags = 0;
    return 1;
}

dword CANCLOUDS::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    m_renderer->v27(0x1B, 1);
    m_renderer->v27(0x13, 5);
    m_renderer->v27(0x14, 2);
    m_renderer->v27(0x0E, 0);
    m_renderer->v27(0x07, 1);
    m_renderer->v27(0x1A, 0);
    m_renderer->v27(0x0F, 0);

    for (long i = 19; i >= 0; --i)
    {
        CANCLOUDS_PARTICLE * p = &m_particle[i];

        if (p->flags)
        {
            long frame = (long)((1.0f - p->ratio) * 15.0f);

            m_renderer->v11(p->x + m_8C, p->y + m_90, p->z + m_94, p->scale, g_texture, 1.0f, 4, 4, frame);
        }
    }

    m_renderer->v27(0x0E, 1);
    m_renderer->v27(0x07, 1);
    m_renderer->v27(0x1A, 1);
    m_renderer->v27(0x1B, 0);
    return 1;
}

dword CANCLOUDS::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    CANCLOUDS_MESSAGE_CURSOR cursor;
    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        cursor.floats = (float *)&message->reserved;

        m_8C = *cursor.floats++;
        m_90 = *cursor.floats++;
        m_94 = *cursor.floats++;

        float angle = cursor.floats[1];
        float radius = cursor.floats[0];

        m_98 = (float)sin(angle) * (float)cos(radius);
        m_9C = -(float)sin(radius);
        m_A0 = (float)cos(angle) * (float)cos(radius);

        if (m_node)
        {
            float a = m_node->n0B(1);
            float b = m_node->n0B(0) * 0.08f;

            m_84 = (float)cos(a) * b;
            m_88 = (float)sin(a) * b;
        }
    }
    return 1;
}

dword CANCLOUDS::Realize(dword delta)
{
    if (!delta)
        return 0;

    float dt = (float)delta * 0.001f;

    if (m_A8 > 0)
    {
        float t = dt * 100.0f + m_AC;
        long target = (long)t;
        long spawned = 0;

        m_AC = t - (float)target;

        for (long i = 0; i < 20; ++i)
        {
            CANCLOUDS_PARTICLE * p = &m_particle[i];

            if (!p->flags)
            {
                p->x = 0.0f;
                p->y = 0.0f;
                p->z = 0.0f;

                float speed =
                    (float)fabs((float)rand() * s_rand_scale / (float)sqrt(m_98 * m_98 + m_9C * m_9C + m_A0 * m_A0)) *
                        4.5f +
                    4.0f;

                p->vx = ((float)(rand() + rand() - 0x7FFE) * s_rand_scale * 0.5f + 0.1f) * m_98 * speed;
                p->vy = ((float)(rand() + rand() - 0x7FFE) * s_rand_scale * 0.5f + 0.1f) * m_9C * speed;
                p->vz = ((float)(rand() - 0x3FFF) * s_rand_scale + 0.1f) * m_A0 * speed;

                float lifetime = (float)((rand() - 0x3FFF) * 1000) * s_rand_scale;
                p->limit = (long)lifetime + 8000;
                p->counter = 0;
                p->flags = 0x80000000;
                p->scale = 0.2f;
                p->grow = (float)(rand() - 0x3FFF) * s_rand_scale * 0.0005f + (float)fabs(p->vz) * 0.001f + 0.0008f;
                p->ratio = 1.0f;

                if (spawned >= target)
                    break;
                ++spawned;
            }
        }
    }

    m_A8 -= delta;

    long alive = 0;

    for (long i = 19; i >= 0; --i)
    {
        CANCLOUDS_PARTICLE * p = &m_particle[i];

        if (p->flags)
        {
            if (p->flags & 1)
            {
                p->scale += dt * p->grow;

                if (fabs(p->vx) > 0.1f)
                    p->vx *= 0.7f;
                if (fabs(p->vy) > 0.1f)
                    p->vy *= 0.7f;
                if (fabs(p->vz) > 0.15f)
                    p->vz *= 0.5f;
            }
            else
            {
                float f = 1.0f - dt * 2.8f;

                p->vx *= (f < 0.0f) ? 0.0f : f;
                p->vy *= (f < 0.0f) ? 0.0f : f;

                float f2 = 1.0f - dt * 3.4f;

                if (f2 < 0.0f)
                    f2 = 0.0f;
                p->vz = f2 * p->vz * 0.3f;

                if (fabs(p->vz) < 0.4f)
                    p->flags |= 1;
            }

            p->x += (m_84 + p->vx) * dt * 0.5f;
            p->y += (p->vy + 0.06f) * dt * 0.5f;
            p->z += (m_88 + p->vz) * dt * 0.5f;
            p->counter += delta;
            p->ratio = 1.0f - (float)p->counter / p->limit;

            if (p->counter < (dword)p->limit)
                ++alive;
            else
                p->flags = 0;
        }
    }

    if (alive == 0 && m_A8 < 0)
        (VAPI_CMD_OF(m_api))(m_api, 0x0C, 0, (word)m_04, (dword)&g_eventData);
    return 0;
}
