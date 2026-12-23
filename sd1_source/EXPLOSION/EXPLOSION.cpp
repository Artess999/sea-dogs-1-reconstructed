#include <windows.h>
#include "vec3.h"
#include <math.h>
#include <stdlib.h>
#include "EXPLOSION.h"
#include "message_cursor.h"

// The module's own globals, in the reference .data order: the random scale the
// spawn uses, the "fire.tf" handle it caches (the reference starts it at -1).
static float s_rand_scale = 1.0f / 32767.0f;
static long s_texture = -1;

__declspec(dllexport) Entity *CreateEntity()
{
    return new EXPLOSION;
}

dword EXPLOSION::Init(void *api)
{
    long textureHandle;
    long particleIndex;

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_soundService = (SOUND_API *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    textureHandle = s_texture;
    m_flags = 1;
    m_budget = 500;
    m_origin.x = 0.0f;
    m_origin.y = 0.0f;
    m_origin.z = 0.0f;
    unk_90 = 1.0f;
    unk_94 = 0.0f;
    unk_98 = 0.0f;

    if (textureHandle == -1)
    {
        textureHandle = m_service->LoadTextureResource((dword) "fire.tf");
        s_texture = textureHandle;
    }
    m_handle = textureHandle;
    if (textureHandle == -1)
        return 0;

    for (particleIndex = 0; particleIndex < 20; ++particleIndex)
    {
        EXPLOSION_PARTICLE *particle = &m_particle[particleIndex];
        VEC3_UNION velocity;
        float radius;
        float angle1;
        float angle2;
        float angle3;
        float cosAngle1;
        float cosAngle2;
        float sinAngle2;
        float sinAngle1;
        float cosAngle3;
        float sinAngle3;

        radius = (float)(rand() - 0x3FFF) * s_rand_scale * 0.09f;
        angle1 = (float)rand() * s_rand_scale * 6.2831998f;
        angle2 = (float)rand() * s_rand_scale * 6.2831998f;
        angle3 = (float)rand() * s_rand_scale * 6.2831998f;

        cosAngle2 = (float)cos(angle2);
        sinAngle2 = (float)sin(angle2);
        sinAngle1 = (float)sin(angle1);
        cosAngle3 = (float)cos(angle3);
        sinAngle3 = (float)sin(angle3);
        cosAngle1 = (float)cos(angle1);

        particle->pos.x = (sinAngle3 * sinAngle1 * cosAngle2 - cosAngle3 * sinAngle2) * radius;
        particle->pos.y = (cosAngle3 * sinAngle1 * cosAngle2 + sinAngle3 * sinAngle2) * radius;
        particle->pos.z = cosAngle1 * cosAngle2 * radius;

        velocity.x = particle->pos.x * 1.1f;
        velocity.y = particle->pos.y * 1.1f;
        velocity.z = particle->pos.z * 1.1f;
        particle->vel = velocity;

        float lifetime = (float)((rand() - 0x3FFF) * 700) * s_rand_scale;
        particle->limit = 2500 + (long)lifetime;
        particle->counter = 0;
        particle->ratio = 0.0f;
    }
    return 1;
}

long EXPLOSION::Realize(dword, long)
{
    long particleIndex;

    m_service->SetRenderState(0x1B, 1);
    m_service->SetRenderState(0x13, 5);
    m_service->SetRenderState(0x14, 4);
    m_service->SetRenderState(0x0E, 0);

    for (particleIndex = 19; particleIndex >= 0; --particleIndex)
    {
        if (m_particle[particleIndex].ratio < 1.0f)
        {
            const VEC3_UNION &velocity = m_particle[particleIndex].vel;
            VEC3_UNION normalizedVelocity;
            VEC3_UNION position;
            float weight;
            long animationFrame;
            float elapsedTime;
            float velocityLength;
            float speed;
            float scale;

            animationFrame = (long)(m_particle[particleIndex].ratio * 8.0f);

            if (m_particle[particleIndex].ratio < 0.5f)
                weight = 1.0f - m_particle[particleIndex].ratio * 2.0f;
            else
                weight = (m_particle[particleIndex].ratio - 0.5f) * 2.0f;

            elapsedTime = (float)m_particle[particleIndex].counter * 0.001f;

            speed = EXPLOSION_LENGTH(velocity) * elapsedTime - elapsedTime * elapsedTime * 0.0005f;

            velocityLength = EXPLOSION_LENGTH(velocity);

            normalizedVelocity.x = velocity.x / velocityLength;
            normalizedVelocity.y = velocity.y / velocityLength;
            normalizedVelocity.z = velocity.z / velocityLength;

            position.x = normalizedVelocity.x * speed;
            position.y = normalizedVelocity.y * speed;
            position.z = normalizedVelocity.z * speed;
            m_particle[particleIndex].pos = position;

            scale = (1.0f - m_particle[particleIndex].ratio) * 0.15f;

            m_service->DrawGridSprite(
                m_particle[particleIndex].pos.x + m_origin.x, m_particle[particleIndex].pos.y + m_origin.y,
                m_particle[particleIndex].pos.z + m_origin.z, scale, m_handle, weight, 4, 4, animationFrame);
        }
    }

    m_service->SetRenderState(0x0E, 1);
    m_service->SetRenderState(0x1B, 0);
    return 1;
}

dword EXPLOSION::ProcessMessage(LPBYTE pData)
{
    EXPLOSION_MSG *payload;
    VEC3_UNION direction;

    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == 0x0E)
    {
        payload = (EXPLOSION_MSG *)pData;

        m_origin = payload->pos;
        direction = payload->dir;

        m_origin.x += direction.x * 0.1f;
        m_origin.y += direction.y * 0.1f;
        m_origin.z += direction.z * 0.1f;

        m_soundService->PlaySoundByName("eboom", (dword)m_origin.f, 0);
    }
    return 1;
}

dword EXPLOSION::Execute(dword delta)
{
    long aliveCount = 0;
    long particleIndex;

    m_budget -= (long)delta;

    for (particleIndex = 19; particleIndex >= 0; --particleIndex)
    {
        EXPLOSION_PARTICLE *particle = &m_particle[particleIndex];

        if (particle->ratio < 1.0f)
        {
            particle->counter += delta;
            particle->ratio = (float)particle->counter / particle->limit;

            if (particle->ratio < 1.0)
                ++aliveCount;
        }
    }

    if (aliveCount == 0 && m_budget < 0)
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, (word)m_id, 0);

    return 1;
}
