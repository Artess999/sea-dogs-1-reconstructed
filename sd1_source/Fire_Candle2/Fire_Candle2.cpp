#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include "Fire_Candle2.h"
#include "message_cursor.h"

static __forceinline GAME_VECTOR MakeFireCandlePos(float x, float y, float z)
{
    GAME_VECTOR candlePosition;
    candlePosition.x = x;
    candlePosition.y = y;
    candlePosition.z = z;
    return candlePosition;
}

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
    return new FIRE_CANDLE2;
}

FIRE_CANDLE2::FIRE_CANDLE2()
{
    m_api = 0;
    m_renderer = 0;
    m_ready = 0;
    m_spawnedCount = 0;
    m_textureHandles[0] = INVALID_TEXTURE;
    m_textureHandles[1] = INVALID_TEXTURE;
    for (long handleIndex = 0; handleIndex < (int)(FIRE_CANDLE_LIGHT_HANDLE_COUNT); ++handleIndex)
    {
        m_nodeHandles[handleIndex] = -1;
    }
}

BOOL FIRE_CANDLE2::Init(void *api)
{
    m_ready = 0;
    m_spawnedCount = 0;
    for (long handleIndex = 0; handleIndex < (int)(FIRE_CANDLE_LIGHT_HANDLE_COUNT); ++handleIndex)
    {
        m_nodeHandles[handleIndex] = -1;
    }

    m_api = (VAPI *)api;
    if (!m_api)
    {
        return 0;
    }

    m_renderer = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderer)
    {
        return 0;
    }

    m_flags = 0x13;
    m_textureHandles[0] = m_renderer->LoadTextureResource((dword) "fire3.tf");
    m_textureHandles[1] = m_renderer->LoadTextureResource((dword) "fire4.tf");

    if (m_textureHandles[0] < 0 || m_textureHandles[1] < 0)
        return 0;

    memset(m_state, 0, sizeof(m_state));
    return 1;
}

FIRE_CANDLE2::~FIRE_CANDLE2()
{
    long handleIndex;

    if (!m_renderer)
    {
        return;
    }

    for (handleIndex = 0; handleIndex < (int)(FIRE_CANDLE_LIGHT_HANDLE_COUNT); ++handleIndex)
    {
        if (m_nodeHandles[handleIndex] >= 0)
            m_renderer->RemoveLight(m_nodeHandles[handleIndex]);
    }
}

long FIRE_CANDLE2::ProcessMessage(LPBYTE pData)
{
    long frameSetId;
    long frameCount;
    long frameIndex;

    if (!pData)
        return -1;
    if (!m_renderer)
    {
        return 0;
    }

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        m_pos.x = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_pos.y = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_pos.z = cursor.PeekFloat();
        cursor.SkipWords(1);

        frameSetId = cursor.PeekWord();

        frameCount = m_renderer->GetFrameCount(frameSetId);

        for (frameIndex = 0; frameIndex < frameCount; ++frameIndex)
        {
            void *vertexData;
            void *triangleData;
            GeometryGroup *group;

            group =
                (GeometryGroup *)m_renderer->GetTrack((dword)&vertexData, (dword)&triangleData, frameSetId, frameIndex);
            if (!group)
            {
                continue;
            }

            if (strncmp(group->m_name, "LS", 2) == 0)
            {
                if (m_spawnedCount < FIRE_CANDLE_SPAWN_CAPACITY)
                {
                    FIRE_CANDLE2_OBJ *nodeObject;
                    GAME_VECTOR nodeScale;

                    const GAME_VECTOR &origin = m_pos;
                    GAME_VECTOR spawnOffset = MakeFireCandlePos(
                        group->m_center.x + origin.x, group->m_center.y + m_pos.y + 0.01f, group->m_center.z + m_pos.z);
                    m_points[m_spawnedCount] = spawnOffset;

                    m_state[m_spawnedCount].textureIndex = rand() % 2;
                    m_state[m_spawnedCount].frame = rand() % 16;
                    m_state[m_spawnedCount].generation = rand() % 16;
                    m_state[m_spawnedCount].accumulator = rand() % 100;

                    m_nodeHandles[m_spawnedCount] = m_renderer->AddLight();

                    if (m_nodeHandles[m_spawnedCount] >= 0)
                    {
                        nodeObject = (FIRE_CANDLE2_OBJ *)m_renderer->GetLight(m_nodeHandles[m_spawnedCount]);

                        nodeScale.x = 0.6f;
                        nodeScale.y = 0.36f;
                        nodeScale.z = 0.6f;

                        if (nodeObject)
                        {
                            nodeObject->m_exponent = 2.0f;
                            nodeObject->m_scale = 0.3f;
                            nodeObject->pos = group->m_center;
                            nodeObject->scale = nodeScale;
                        }
                    }

                    ++m_spawnedCount;
                }
            }
        }

        if (m_spawnedCount > 0)
            m_ready = 1;
    }
    return 1;
}

long FIRE_CANDLE2::Execute(dword delta)
{
    byte timeStep;
    long particleIndex;

    if (!m_ready)
        return 0;

    timeStep = (byte)delta;

    for (particleIndex = 0; particleIndex < (long)m_spawnedCount; ++particleIndex)
    {
        m_state[particleIndex].accumulator += timeStep;

        if (m_state[particleIndex].accumulator >= 100)
        {
            ++m_state[particleIndex].frame;
            m_state[particleIndex].accumulator = 0;

            if (m_state[particleIndex].frame >= 16)
            {
                m_state[particleIndex].frame = 0;
                ++m_state[particleIndex].generation;

                if (m_state[particleIndex].generation >= 16)
                {
                    m_state[particleIndex].generation = 0;
                    m_state[particleIndex].textureIndex = (m_state[particleIndex].textureIndex == 0);
                }
            }
        }
    }
    return 1;
}

long FIRE_CANDLE2::Realize(dword delta, long)
{
    long particleIndex;

    if (!m_ready)
        return 0;

    if (!m_points)
        return 0;

    m_renderer->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);

    for (particleIndex = 0; particleIndex < (long)m_spawnedCount; ++particleIndex)
    {
        m_renderer->DrawGridSprite(m_points[particleIndex].x, m_points[particleIndex].y, m_points[particleIndex].z,
                                   0.15f, m_textureHandles[m_state[particleIndex].textureIndex], 1.0f, 4, 4,
                                   m_state[particleIndex].frame);
    }

    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}
