#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "EXPLOSION_X.h"

// The "fire.tf" texture handle shared by all sprite effects (init -1).
static long g_texture = -1;

EXPLOSION_X_ITEM::EXPLOSION_X_ITEM(EXPLOSION_X_MANAGER * owner)
{
    m_parent = 0;
    m_owner = owner;
}

dword EXPLOSION_X_ITEM::Init(void * api, void * parent)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_timer = 5.0f;
    m_accum = 0.0f;

    for (int i = 0; i < 64; ++i)
    {
        EXPLOSION_X_FX_PARTICLE * p = &m_particles[i];
        p->limit = 1.0f;
        p->counter = 2.0f;
        p->ratio = 2.0f;
    }

    if (g_texture == -1)
        g_texture = (long)m_service->v06((char *)"fire.tf");

    m_parent = (EXPLOSION_X_SPARK_STATE *)parent;
    return 1;
}

dword EXPLOSION_X_ITEM::Draw()
{
    for (int i = 63; i >= 0; --i)
    {
        EXPLOSION_X_FX_PARTICLE * p = &m_particles[i];
        if (p->ratio < 1.0f)
        {
            int frame = (int)(p->ratio * 12.0f);
            m_service->v11(p->x, p->y, p->z, 0.07f, (dword)g_texture,
                           1.0f, 4, 4, frame);
        }
    }
    return 1;
}

dword EXPLOSION_X_ITEM::Realize(float dt)
{
    m_timer -= dt;

    if (m_timer > 0.0f)
    {
        float add = (float)(rand() - 0x3FFF) * 0.000274666585f + 9.0f;
        float acc = add * dt + m_accum;
        long count = (long)acc;
        m_accum = acc - (float)count;

        if (m_parent->y >= 0.0f && count > 0)
        {
            float len, scale;
            for (long n = 0; n < count; ++n)
            {
                for (int slot = 0; slot < 64; ++slot)
                {
                    if (m_particles[slot].ratio >= 1.0f)
                    {
                        m_particles[slot].x =
                            (float)(rand() - 0x3FFF) * 0.00000091555529f
                            + m_parent->x;
                        m_particles[slot].y =
                            (float)(rand() - 0x3FFF) * 0.00000091555529f
                            + m_parent->y;
                        m_particles[slot].z =
                            (float)(rand() - 0x3FFF) * 0.00000091555529f
                            + m_parent->z;

                        len = (float)sqrt(
                            m_parent->m_58 * m_parent->m_58 +
                            m_parent->m_5C * m_parent->m_5C +
                            m_parent->m_60 * m_parent->m_60);
                        scale = 0.1f / len;

                        m_particles[slot].vx =
                            (float)(rand() - 0x3FFF) * 0.00000091555529f
                            + scale * m_parent->m_58;
                        m_particles[slot].vy =
                            (float)(rand() - 0x3FFF) * 0.00000091555529f
                            + scale * m_parent->m_5C;
                        m_particles[slot].vz =
                            (float)(rand() - 0x3FFF) * 0.00000091555529f
                            + scale * m_parent->m_60;

                        m_particles[slot].limit =
                            (float)(rand() - 0x3FFF) * 0.000021362956f + 1.0f;
                        m_particles[slot].counter = 0.0f;
                        m_particles[slot].ratio = 0.0f;
                        break;
                    }
                }
            }
        }
    }

    long alive = 0;
    for (int i = 63; i >= 0; --i)
    {
        EXPLOSION_X_FX_PARTICLE * p = &m_particles[i];
        if (p->ratio < 1.0f)
        {
            p->x += dt * p->vx;
            p->y += dt * p->vy;
            p->z += dt * p->vz;
            p->counter += dt;
            p->ratio = p->counter / p->limit;
            if (p->ratio < 1.0)
                ++alive;
        }
    }

    if (alive == 0 && m_timer < 0.0f)
        delete this;

    return 1;
}
