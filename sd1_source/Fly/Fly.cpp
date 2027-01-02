#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "Fly.h"
#include "message_cursor.h"

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(&m_pos, 0, sizeof(m_pos) + sizeof(m_dir));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword GAME_ENTITY::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_value[0] = posX;
    m_value[1] = posY;
    m_value[2] = posZ;
    m_value[3] = dirX;
    m_value[4] = dirY;
    m_value[5] = dirZ;
    return 1;
}

dword GAME_ENTITY::SetValue(dword componentIndex, float componentValue)
{
    if (componentIndex >= GAME_ENTITY_VALUE_COUNT)
    {
        return 0;
    }
    m_value[componentIndex] = componentValue;
    return 1;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FLY;
}

FLY::FLY()
{
    m_drawAllowed = 0;
    m_texture = INVALID_TEXTURE;
    m_count = -1;
    m_elapsedTime = 0;
    m_distanceSquared = 0.0f;
    memset(m_particles, 0, sizeof(m_particles));
    m_api = 0;
    m_service = 0;
    m_particleService = 0;
    m_node = 0;
}

BOOL FLY::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!m_api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_node = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
    if (!m_node)
        return 0;

    m_particleService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_particleService)
        return 0;

    m_flags = 0x11;
    m_texture = m_service->LoadTextureResource((dword) "fly.tf");
    if (m_texture == INVALID_TEXTURE)
        return 0;

    m_count = 0;
    m_drawAllowed = 1;
    m_elapsedTime = 0;
    return 1;
}

long FLY::Realize(dword, long)
{

    if (!m_count || !m_drawAllowed)
        return -1;

    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);

    for (dword particleIndex = 0; particleIndex < (int)(FLY_PARTICLE_COUNT); ++particleIndex)
        m_service->DrawGridSprite(m_particles[particleIndex].x, m_particles[particleIndex].y,
                                  m_particles[particleIndex].z, 0.02f, (dword)m_texture, 1.0f, 1, 1, 0);

    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}

long FLY::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    if (head.type == MSG_ENGINE_SET_DATA)
    {

        m_pos.v[0] = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_dir.v[0] = 0.0f;
        m_pos.v[1] = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_pos.v[2] = cursor.PeekFloat();
        m_dir.v[1] = 1.0f;
        m_dir.v[2] = 0.0f;

        for (dword particleIndex = 0; particleIndex < (int)(FLY_PARTICLE_COUNT); ++particleIndex)
        {
            double phase;

            m_particles[particleIndex].x = m_pos.v[0];
            m_particles[particleIndex].y = m_pos.v[1];
            m_particles[particleIndex].z = m_pos.v[2];

            phase = rand() * 6.28318530718;
            m_particles[particleIndex].phaseCoeff0 = phase * 0.00003051850947599719;
            phase = rand() * 6.28318530718;
            m_particles[particleIndex].phaseCoeff1 = phase * 0.00003051850947599719;
            phase = rand() * 6.28318530718;
            m_particles[particleIndex].phaseCoeff2 = phase * 0.00003051850947599719;
        }

        CVECTOR centre(m_pos.v[0], m_pos.v[1], m_pos.v[2]);

        m_count = m_particleService->PlaySoundByName("fly", (dword)centre.v, 1);
    }
    return 1;
}

long FLY::Execute(dword delta)
{
    if (!m_node || !m_particleService || !m_service)
    {
        return -1;
    }

    CVECTOR nodePosition;
    memcpy(&nodePosition, &m_node->m_vecA, sizeof(nodePosition));

    m_drawAllowed = 1;

    float deltaZ = nodePosition.z - m_pos.v[2];
    float deltaX = nodePosition.x - m_pos.v[0];

    m_distanceSquared = deltaX * deltaX + deltaZ * deltaZ;

    if (m_distanceSquared >= 12.0f)
        m_drawAllowed = 0;

    if (m_distanceSquared >= 1.0f)
    {
        if (m_count > 0)
            m_particleService->ControlSound((dword)m_count, 0);

        m_count = -1;
    }
    else if (m_count < 0)
    {
        CVECTOR centre(m_pos.v[0], m_pos.v[1], m_pos.v[2]);

        m_count = m_particleService->PlaySoundByName("fly", (dword)centre.v, 1);
    }

    if (m_count == 0)
        return -1;

    m_elapsedTime += delta;

    for (dword particleIndex = 0; particleIndex < (int)(FLY_PARTICLE_COUNT); ++particleIndex)
    {
        float elapsedTime = (float)m_elapsedTime;
        float phase2 = elapsedTime * m_particles[particleIndex].phaseCoeff2;
        float phase1 = elapsedTime * m_particles[particleIndex].phaseCoeff1;
        float y = (float)((sin(phase2 * 0.5f * 0.001) + cos(phase1 * 0.001)) * 0.1f) + m_pos.v[1];
        float phase0 = elapsedTime * m_particles[particleIndex].phaseCoeff0;
        float z = (float)((sin(phase0 * 0.6f * 0.001) + sin(phase2 * 0.001)) * 0.1f) + m_pos.v[2];
        float x = (float)((sin(phase1 * 0.4f * 0.001) + sin(phase0 * 0.001)) * 0.1f) + m_pos.v[0];

        m_particles[particleIndex].x = x;
        m_particles[particleIndex].y = y;
        m_particles[particleIndex].z = z;
    }
    return 1;
}
