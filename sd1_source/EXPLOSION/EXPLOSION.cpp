#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "EXPLOSION.h"

// The module's own globals, in the reference .data order: the random scale the
// spawn uses, the "fire.tf" handle it caches (the reference starts it at -1).
static float s_rand_scale = 1.0f / 32767.0f;
static long s_texture = -1;

__declspec(dllexport) Entity * CreateEntity()
{
    return new EXPLOSION;
}

dword EXPLOSION::Init(void * api)
{
    long tex;
    long i;

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(2));
    if (!m_service)
        return 0;

    m_service2 = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(3));
    if (!m_service2)
        return 0;

    tex = s_texture;
    m_flags = 1;
    m_A0 = 500;
    m_origin.x = 0.0f;
    m_origin.y = 0.0f;
    m_origin.z = 0.0f;
    m_90 = 1.0f;
    m_94 = 0.0f;
    m_98 = 0.0f;

    if (tex == -1)
    {
        tex = m_service->v06("fire.tf");
        s_texture = tex;
    }
    m_handle = tex;
    if (tex == -1)
        return 0;

    for (i = 0; i < 20; ++i)
    {
        EXPLOSION_PARTICLE * p = &m_particle[i];
        EXPLOSION_VEC3 vel;
        float radius;
        float a1;
        float a2;
        float a3;
        float c1;
        float c2;
        float s2;
        float s1;
        float c3;
        float s3;

        radius = (float)(rand() - 0x3FFF) * s_rand_scale * 0.09f;
        a1 = (float)rand() * s_rand_scale * 6.2831998f;
        a2 = (float)rand() * s_rand_scale * 6.2831998f;
        a3 = (float)rand() * s_rand_scale * 6.2831998f;

        c2 = (float)cos(a2);
        s2 = (float)sin(a2);
        s1 = (float)sin(a1);
        c3 = (float)cos(a3);
        s3 = (float)sin(a3);
        c1 = (float)cos(a1);

        p->pos.x = (s3 * s1 * c2 - c3 * s2) * radius;
        p->pos.y = (c3 * s1 * c2 + s3 * s2) * radius;
        p->pos.z = c1 * c2 * radius;

        vel.x = p->pos.x * 1.1f;
        vel.y = p->pos.y * 1.1f;
        vel.z = p->pos.z * 1.1f;
        p->vel = vel;

        p->limit = 2500 + (long)((float)((rand() - 0x3FFF) * 700) * s_rand_scale);
        p->counter = 0;
        p->ratio = 0.0f;
    }
    return 1;
}

dword EXPLOSION::f4(dword a, dword b)
{
    long i;

    (void)a;
    (void)b;

    m_service->v27(0x1B, 1);
    m_service->v27(0x13, 5);
    m_service->v27(0x14, 4);
    m_service->v27(0x0E, 0);

    for (i = 19; i >= 0; --i)
    {
        EXPLOSION_PARTICLE * p = &m_particle[i];

        if (p->ratio < 1.0f)
        {
            EXPLOSION_VEC3 pos;
            float weight;
            long frame;
            float t;
            float len1;
            float len2;
            float speed;
            float scale;

            frame = (long)(p->ratio * 8.0f);

            if (p->ratio < 0.5f)
                weight = 1.0f - p->ratio * 2.0f;
            else
                weight = (p->ratio - 0.5f) * 2.0f;

            t = (float)p->counter * 0.001f;

            len1 = (float)sqrt(p->vel.x * p->vel.x + p->vel.y * p->vel.y +
                               p->vel.z * p->vel.z);
            speed = len1 * t - t * t * 0.0005f;

            len2 = (float)sqrt(p->vel.x * p->vel.x + p->vel.y * p->vel.y +
                               p->vel.z * p->vel.z);

            pos.x = p->vel.x / len2 * speed;
            pos.y = p->vel.y / len2 * speed;
            pos.z = p->vel.z / len2 * speed;
            p->pos = pos;

            scale = (1.0f - p->ratio) * 0.15f;

            m_service->v11(p->pos.x + m_origin.x, p->pos.y + m_origin.y,
                           p->pos.z + m_origin.z, scale, m_handle, weight,
                           4, 4, frame);
        }
    }

    m_service->v27(0x0E, 1);
    m_service->v27(0x1B, 0);
    return 1;
}

dword EXPLOSION::ProcessMessage(MESSAGE * message)
{
    EXPLOSION_MSG * m;
    EXPLOSION_VEC3 d;

    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        m = (EXPLOSION_MSG *)message;

        m_origin = m->pos;
        d = m->dir;

        m_origin.x += d.x * 0.1f;
        m_origin.y += d.y * 0.1f;
        m_origin.z += d.z * 0.1f;

        m_service2->v01("eboom", (float *)&m_origin, 0);
    }
    return 1;
}

dword EXPLOSION::Realize(dword delta)
{
    long alive = 0;
    long i;

    m_A0 -= (long)delta;

    for (i = 19; i >= 0; --i)
    {
        EXPLOSION_PARTICLE * p = &m_particle[i];

        if (p->ratio < 1.0f)
        {
            p->counter += delta;
            p->ratio = (float)p->counter / p->limit;

            if (p->ratio < 1.0)
                ++alive;
        }
    }

    if (alive == 0 && m_A0 < 0)
        (API_CMD_OF(m_api))(m_api, 0x0C, 0, (word)m_id, 0);

    return 1;
}
