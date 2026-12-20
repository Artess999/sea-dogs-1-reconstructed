#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "ANIMAL.h"
#include "message_cursor.h"

ANIMAL_BASE::ANIMAL_BASE()
{
    memset(unk_84, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    unk_18 = 1;
    m_handle = -1;
}

dword ANIMAL_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword ANIMAL_BASE::SetAllValues(dword posX, dword posY, dword posZ, dword angleX, dword angleY, dword angleZ)
{
    m_pos.asDword[0] = posX;
    m_pos.asDword[1] = posY;
    m_pos.asDword[2] = posZ;
    m_angle.asDword[0] = angleX;
    m_angle.asDword[1] = angleY;
    m_angle.asDword[2] = angleZ;
    return 1;
}

dword ANIMAL_BASE::SetValue(dword index, float value)
{
    m_pos.asFloat[index] = value;
    return 1;
}

dword ANIMAL_BASE::Execute(dword delta)
{
    return 0;
}

dword ANIMAL_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword ANIMAL_BASE::Realize(dword, dword)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new ANIMAL;
}

dword ANIMAL::Init(void *api)
{
    float randomValue;

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_flags = 0x12;

    m_renderService = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2);
    if (!m_renderService)
        return 0;

    m_secondaryService = (SOUND_API *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 3);
    if (!m_renderService)
        return 0;

    m_handle = (long)((VAPI *)m_api)->LoadResourceByName(1, "albatros.cff");
    if (m_handle >= 0)
    {
        m_radius = m_renderService->GetBounds(reinterpret_cast<const float &>(m_handle), PointerBitsToFloat(m_boundsB),
                                              PointerBitsToFloat(m_boundsA));
        memset(unk_128, 0, 0x0C);
    }

    m_frame = 0;
    m_frameClock = 0;
    m_driftTimer = 0;
    m_driftInterval = 0;
    m_heightTarget = 1.0f;
    m_headingDrift = 0.0f;
    unk_194 = 0;
    unk_198 = 0;
    unk_19C = 0;
    unk_168 = 2;
    unk_16C = 1000;
    unk_170 = 0;
    unk_180 = 100.0f;

    randomValue = (float)rand() * 0.00025f;
    m_forwardSpeed = randomValue * (1.0f / 32767.0f) + 0.00015f;

    m_turnRate = (float)rand() * (0.002f / 32767.0f) - 0.001f;

    m_pos.y = (float)(rand() % 30) * 0.1f + 2.0f;
    m_pos.x = 0.0f;
    m_pos.z = 0.0f;

    randomValue = (float)rand() * 0.0002f;
    m_homeX = 0.0f;
    m_homeZ = 0.0f;
    m_turnRate = randomValue * (1.0f / 32767.0f);
    return 1;
}

dword ANIMAL::Execute(dword delta)
{
    m_frameClock += delta;
    if (m_frameClock >= 100)
    {
        ++m_frame;
        if (m_handle >= 0 && m_frame >= (long)m_frameCount)
            m_frame = 1;
        m_frameClock = 0;
    }

    if ((rand() & 0xFFF) == 0xFFF)
    {
        ANIMAL_VEC3 spawnOrigin(m_spawnOrigin[0], m_spawnOrigin[1], m_spawnOrigin[2]);
        ANIMAL_VEC3 spawnPosition = spawnOrigin;

        m_secondaryService->PlaySoundByName("seal", (dword)spawnPosition.asFloat, 0);
    }

    m_driftTimer += delta;
    if (m_driftTimer >= m_driftInterval)
    {
        m_driftInterval = rand() * 10000 / 32767 + 10000;
        m_driftTimer = 0;
        m_headingDrift = (float)rand() * (0.02f / 32767.0f) - 0.01f;
        m_heightTarget = (float)rand() * (1.5f / 32767.0f) + 0.5f;
    }

    float step = (float)delta * m_forwardSpeed;
    float nextX = sin(m_angle.y) * step + m_pos.x;
    m_pos.x = nextX;
    float nextZ = cos(m_angle.y) * step + m_pos.z;
    m_pos.z = nextZ;

    if (m_pos.y < m_heightTarget)
        m_pos.y += 0.001f;
    if (m_pos.y > m_heightTarget)
        m_pos.y -= 0.001f;

    if (fabs(nextX - m_homeX) > 10.0)
        m_pos.x = m_homeX;
    if (fabs(nextZ - m_homeZ) > 10.0)
        m_pos.z = m_homeZ;

    m_angle.y += (float)delta * m_turnRate + m_headingDrift;
    return 1;
}

dword ANIMAL::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == 0x0E)
    {
        ANIMAL_MESSAGE_0E *payload = (ANIMAL_MESSAGE_0E *)&((MESSAGE_CURSOR *)pData)->payload.word.word0;
        m_pos.x = m_homeX = payload->x;
        m_pos.z = m_homeZ = payload->z;
    }
    return 1;
}
