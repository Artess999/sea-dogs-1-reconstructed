#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "EXPLOSION_X.h"

static long g_fireTexture = INVALID_TEXTURE;

EXPLOSION_X_ITEM::EXPLOSION_X_ITEM(EXPLOSION_X_MANAGER *owner)
{
    m_owner = owner;
    m_spawnTimer = 0.0f;
    m_spawnAccumulator = 0.0f;
    m_api = 0;
    m_service = 0;
    m_sparkState = 0;
    for (int i = 0; i < (int)(EXPLOSION_X_PARTICLE_COUNT); ++i)
    {
        m_particles[i].lifetime = 0.0f;
        m_particles[i].age = 0.0f;
        m_particles[i].lifeFraction = 1.0f;
    }
}

dword EXPLOSION_X_ITEM::Init(void *api, void *parent)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_spawnTimer = 5.0f;
    m_spawnAccumulator = 0.0f;

    for (int i = 0; i < (int)(EXPLOSION_X_PARTICLE_COUNT); ++i)
    {
        EXPLOSION_X_FX_PARTICLE *particle = &m_particles[i];
        particle->lifetime = 1.0f;
        particle->age = 2.0f;
        particle->lifeFraction = 2.0f;
    }

    if (g_fireTexture == INVALID_TEXTURE)
        g_fireTexture = m_service->LoadTextureResource((dword) "fire.tf");

    m_sparkState = (EXPLOSION_X_SPARK_STATE *)parent;
    return 1;
}

dword EXPLOSION_X_ITEM::Draw()
{
    for (int i = 63; i >= 0; --i)
    {
        EXPLOSION_X_FX_PARTICLE *particle = &m_particles[i];
        if (particle->lifeFraction < 1.0f)
        {
            int frame = (int)(particle->lifeFraction * 12.0f);
            m_service->DrawGridSprite(particle->x, particle->y, particle->z, 0.07f, (dword)g_fireTexture, 1.0f, 4, 4,
                                      frame);
        }
    }
    return 1;
}

dword EXPLOSION_X_ITEM::Realize(float dt)
{
    m_spawnTimer -= dt;

    if (m_spawnTimer > 0.0f)
    {
        float spawnRate = (float)(rand() - 0x3FFF) * 0.000274666585f + 9.0f;
        float accumulated = spawnRate * dt + m_spawnAccumulator;
        long spawnCount = (long)accumulated;
        m_spawnAccumulator = accumulated - (float)spawnCount;

        if (m_sparkState && m_sparkState->y >= 0.0f && spawnCount > 0)
        {
            float dirLength, dirScale;
            for (long n = 0; n < spawnCount; ++n)
            {
                for (int slot = 0; slot < (int)(EXPLOSION_X_PARTICLE_COUNT); ++slot)
                {
                    if (m_particles[slot].lifeFraction >= 1.0f)
                    {
                        m_particles[slot].x = (float)(rand() - 0x3FFF) * 0.00000091555529f + m_sparkState->x;
                        m_particles[slot].y = (float)(rand() - 0x3FFF) * 0.00000091555529f + m_sparkState->y;
                        m_particles[slot].z = (float)(rand() - 0x3FFF) * 0.00000091555529f + m_sparkState->z;

                        dirLength = (float)sqrt(m_sparkState->angleX * m_sparkState->angleX
                                                + m_sparkState->angleY * m_sparkState->angleY
                                                + m_sparkState->angleZ * m_sparkState->angleZ);
                        dirScale = 0.1f / dirLength;

                        m_particles[slot].vx =
                            (float)(rand() - 0x3FFF) * 0.00000091555529f + dirScale * m_sparkState->angleX;
                        m_particles[slot].vy =
                            (float)(rand() - 0x3FFF) * 0.00000091555529f + dirScale * m_sparkState->angleY;
                        m_particles[slot].vz =
                            (float)(rand() - 0x3FFF) * 0.00000091555529f + dirScale * m_sparkState->angleZ;

                        m_particles[slot].lifetime = (float)(rand() - 0x3FFF) * 0.000021362956f + 1.0f;
                        m_particles[slot].age = 0.0f;
                        m_particles[slot].lifeFraction = 0.0f;
                        break;
                    }
                }
            }
        }
    }

    long alive = 0;
    for (int i = 63; i >= 0; --i)
    {
        EXPLOSION_X_FX_PARTICLE *particle = &m_particles[i];
        if (particle->lifeFraction < 1.0f)
        {
            particle->x += dt * particle->vx;
            particle->y += dt * particle->vy;
            particle->z += dt * particle->vz;
            particle->age += dt;
            particle->lifeFraction = particle->age / particle->lifetime;
            if (particle->lifeFraction < 1.0)
                ++alive;
        }
    }

    if (alive == 0 && m_spawnTimer < 0.0f)
        delete this;

    return 1;
}
