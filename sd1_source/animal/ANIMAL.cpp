#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "ANIMAL.h"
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

dword GAME_ENTITY::SetAllValues(float posX, float posY, float posZ, float angleX, float angleY, float angleZ)
{
    m_pos.x = posX;
    m_pos.y = posY;
    m_pos.z = posZ;
    m_dir.x = angleX;
    m_dir.y = angleY;
    m_dir.z = angleZ;
    return 1;
}

dword GAME_ENTITY::SetValue(dword componentIndex, float componentValue)
{
    if (componentIndex >= GAME_VECTOR_COMPONENT_COUNT)
    {
        return 0;
    }
    m_pos.v[componentIndex] = componentValue;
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

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new ANIMAL;
}

BOOL ANIMAL::Init(void *api)
{
    float randomValue;

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_flags = 0x12;

    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderService)
        return 0;

    m_secondaryService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_secondaryService)
    {
        return 0;
    }

    m_frameCount = 1;
    m_handle = (long)m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, "albatros.cff");
    if (m_handle >= 0)
    {
        long loadedFrameCount = m_renderService->GetFrameCount((dword)m_handle);
        if (loadedFrameCount > 0)
        {
            m_frameCount = (dword)loadedFrameCount;
        }
        m_radius = m_renderService->GetBounds(m_handle, m_boundsB.v, m_boundsA.v);
        memset(&unk_128, 0, sizeof(unk_128));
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

    m_homeX = 0.0f;
    m_homeZ = 0.0f;
    return 1;
}

long ANIMAL::Execute(dword delta)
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
        CVECTOR spawnOrigin(m_matrix.m30, m_matrix.m31, m_matrix.m32);
        CVECTOR spawnPosition = spawnOrigin;

        m_secondaryService->PlaySoundByName("seal", (dword)spawnPosition.v, 0);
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
    float nextX = sin(m_dir.y) * step + m_pos.x;
    m_pos.x = nextX;
    float nextZ = cos(m_dir.y) * step + m_pos.z;
    m_pos.z = nextZ;

    if (m_pos.y < m_heightTarget)
        m_pos.y += 0.001f;
    if (m_pos.y > m_heightTarget)
        m_pos.y -= 0.001f;

    if (fabs(nextX - m_homeX) > 10.0)
        m_pos.x = m_homeX;
    if (fabs(nextZ - m_homeZ) > 10.0)
        m_pos.z = m_homeZ;

    m_dir.y += (float)delta * m_turnRate + m_headingDrift;
    return 1;
}

long ANIMAL::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        ANIMAL_POSITION_MESSAGE *payload =
            (ANIMAL_POSITION_MESSAGE *)&((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
        m_pos.x = m_homeX = payload->x;
        m_pos.z = m_homeZ = payload->z;
    }
    return 1;
}
