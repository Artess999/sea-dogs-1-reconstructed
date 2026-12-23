#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "Fly.h"
#include "message_cursor.h"

FLY_BASE::FLY_BASE()
{
    memset(unk_84, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(m_pos, 0, 0x18);
    unk_18 = 1;
    m_handle = -1;
}

dword FLY_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword FLY_BASE::Execute(dword delta)
{
    return 0;
}

dword FLY_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword FLY_BASE::SetAllValues(dword posX, dword posY, dword posZ, dword dirX, dword dirY, dword dirZ)
{
    m_bits[0] = posX;
    m_bits[1] = posY;
    m_bits[2] = posZ;
    m_bits[3] = dirX;
    m_bits[4] = dirY;
    m_bits[5] = dirZ;
    return 1;
}

dword FLY_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

long FLY_BASE::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FLY;
}

dword FLY::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!m_api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_node = (FLY_NODE *)m_api->GetCamera(0);
    if (!m_node)
        return 0;

    m_particleService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_particleService)
        return 0;

    m_flags = 0x11;
    m_texture = m_service->LoadTextureResource((dword) "fly.tf");
    if (m_texture == -1)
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

    for (dword particleIndex = 0; particleIndex < 32; ++particleIndex)
        m_service->DrawGridSprite(m_particles[particleIndex].x, m_particles[particleIndex].y,
                                  m_particles[particleIndex].z, 0.02f, (dword)m_texture, 1.0f, 1, 1, 0);

    m_service->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}

dword FLY::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    FLY_MESSAGE_CURSOR cursor;
    cursor.words = &((MESSAGE_CURSOR *)pData)->payload.word.word0;

    if (head.type == 0x0E)
    {

        m_pos[0] = *cursor.floats++;
        m_dir[0] = 0.0f;
        m_pos[1] = *cursor.floats++;
        m_pos[2] = *cursor.floats;
        m_dir[1] = 1.0f;
        m_dir[2] = 0.0f;

        for (dword particleIndex = 0; particleIndex < 32; ++particleIndex)
        {
            double phase;

            m_particles[particleIndex].x = m_pos[0];
            m_particles[particleIndex].y = m_pos[0];
            m_particles[particleIndex].z = m_pos[0];

            phase = rand() * 6.28318530718;
            m_particles[particleIndex].phaseCoeff0 = phase * 0.00003051850947599719;
            phase = rand() * 6.28318530718;
            m_particles[particleIndex].phaseCoeff1 = phase * 0.00003051850947599719;
            phase = rand() * 6.28318530718;
            m_particles[particleIndex].phaseCoeff2 = phase * 0.00003051850947599719;
        }

        CVECTOR centre(m_pos[0], m_pos[2], m_pos[2]);

        m_count = m_particleService->PlaySoundByName("fly", (dword)centre.v, 1);
    }
    return 1;
}

dword FLY::Execute(dword delta)
{
    CVECTOR nodePosition = m_node->pos;

    m_drawAllowed = 1;

    float deltaZ = nodePosition.z - m_pos[2];
    float deltaX = nodePosition.x - m_pos[0];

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
        CVECTOR centre(m_pos[0], m_pos[2], m_pos[2]);

        m_count = m_particleService->PlaySoundByName("fly", (dword)centre.v, 1);
    }

    if (m_count == 0)
        return -1;

    m_elapsedTime += delta;

    for (dword particleIndex = 0; particleIndex < 32; ++particleIndex)
    {
        float elapsedTime = (float)m_elapsedTime;
        float phase2 = elapsedTime * m_particles[particleIndex].phaseCoeff2;
        float phase1 = elapsedTime * m_particles[particleIndex].phaseCoeff1;
        float y = (float)((sin(phase2 * 0.5f * 0.001) + cos(phase1 * 0.001)) * 0.1f) + m_pos[1];
        float phase0 = elapsedTime * m_particles[particleIndex].phaseCoeff0;
        float z = (float)((sin(phase0 * 0.6f * 0.001) + sin(phase2 * 0.001)) * 0.1f) + m_pos[2];
        float x = (float)((sin(phase1 * 0.4f * 0.001) + sin(phase0 * 0.001)) * 0.1f) + m_pos[0];

        m_particles[particleIndex].x = x;
        m_particles[particleIndex].y = y;
        m_particles[particleIndex].z = z;
    }
    return 1;
}
