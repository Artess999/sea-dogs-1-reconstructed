#include <windows.h>
#include "cvector.h"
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
        float radius;
        float angle[3];
        float cosAngle1;
        float cosAngle2;
        float sinAngle2;
        float sinAngle1;
        float cosAngle3;
        float sinAngle3;

        radius = (float)(rand() - 0x3FFF) * s_rand_scale * 0.09f;
        angle[0] = (float)rand() * s_rand_scale * 6.2831998f;
        angle[1] = (float)rand() * s_rand_scale * 6.2831998f;
        angle[2] = (float)rand() * s_rand_scale * 6.2831998f;

        cosAngle2 = (float)cos(angle[1]);
        sinAngle2 = (float)sin(angle[1]);
        sinAngle1 = (float)sin(angle[0]);
        cosAngle3 = (float)cos(angle[2]);
        sinAngle3 = (float)sin(angle[2]);
        cosAngle1 = (float)cos(angle[0]);

        m_particle[particleIndex].pos.x = (sinAngle3 * sinAngle1 * cosAngle2 - cosAngle3 * sinAngle2) * radius;
        m_particle[particleIndex].pos.y = (cosAngle3 * sinAngle1 * cosAngle2 + sinAngle3 * sinAngle2) * radius;
        m_particle[particleIndex].pos.z = cosAngle1 * cosAngle2 * radius;

        m_particle[particleIndex].vel = m_particle[particleIndex].pos * 1.1f;

        float lifetime = (float)((rand() - 0x3FFF) * 700) * s_rand_scale;
        m_particle[particleIndex].limit = 2500 + (long)lifetime;
        m_particle[particleIndex].counter = 0;
        m_particle[particleIndex].ratio = 0.0f;
    }
    return 1;
}

long EXPLOSION::Realize(dword, long)
{
    long particleIndex;

    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_SRCALPHA);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_INVSRCCOLOR);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);

    for (particleIndex = 19; particleIndex >= 0; --particleIndex)
    {
        if (m_particle[particleIndex].ratio < 1.0f)
        {
            const CVECTOR &velocity = m_particle[particleIndex].vel;
            CVECTOR normalizedVelocity;
            CVECTOR position;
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

    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}

dword EXPLOSION::ProcessMessage(LPBYTE pData)
{
    EXPLOSION_MSG *payload;
    CVECTOR direction;

    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == 0x0E)
    {
        payload = (EXPLOSION_MSG *)pData;
        EXPLOSION_MSG_BODY &body = payload->body;

        m_origin = body.pos;
        direction = body.dir;

        m_origin.x += direction.x * 0.1f;
        m_origin.y += direction.y * 0.1f;
        m_origin.z += direction.z * 0.1f;

        m_soundService->PlaySoundByName("eboom", (dword)m_origin.v, 0);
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
