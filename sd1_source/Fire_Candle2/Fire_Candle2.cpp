#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include "Fire_Candle2.h"
#include "message_cursor.h"

static __forceinline FIRE_CANDLE2_POS MakeFireCandlePos(float x, float y, float z)
{
    FIRE_CANDLE2_POS result;
    result.x = x;
    result.y = y;
    result.z = z;
    return result;
}

FIRE_CANDLE2_BASE::FIRE_CANDLE2_BASE()
{
    memset(unk_84, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    unk_18 = 1;
    m_handle = -1;
}

dword FIRE_CANDLE2_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword FIRE_CANDLE2_BASE::Execute(dword delta)
{
    return 0;
}

dword FIRE_CANDLE2_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword FIRE_CANDLE2_BASE::SetAllValues(dword posX, dword posY, dword posZ, dword dirX, dword dirY, dword dirZ)
{
    m_pos.bits[0] = posX;
    m_pos.bits[1] = posY;
    m_pos.bits[2] = posZ;
    m_dir.bits[0] = dirX;
    m_dir.bits[1] = dirY;
    m_dir.bits[2] = dirZ;
    return 1;
}

dword FIRE_CANDLE2_BASE::SetValue(dword index, float value)
{
    m_pos.f[index] = value;
    return 1;
}

long FIRE_CANDLE2_BASE::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FIRE_CANDLE2;
}

dword FIRE_CANDLE2::Init(void *api)
{
    m_ready = 0;
    m_spawnedCount = 0;

    m_api = (VAPI *)api;
    m_renderer = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2);

    m_flags = 0x13;
    m_textureHandles[0] = m_renderer->LoadTextureResource((dword) "fire3.tf");
    m_textureHandles[1] = m_renderer->LoadTextureResource((dword) "fire4.tf");

    if (m_textureHandles[0] < 0 || m_textureHandles[1] < 0)
        return 0;

    memset(m_state, 0, 0x100);
    for (long handleIndex = 0; handleIndex < 64; ++handleIndex)
        m_nodeHandles[handleIndex] = -1;
    return 1;
}

FIRE_CANDLE2::~FIRE_CANDLE2()
{
    long handleIndex;

    for (handleIndex = 0; handleIndex < 64; ++handleIndex)
    {
        if (m_nodeHandles[handleIndex] >= 0)
            m_renderer->RemoveLight(m_nodeHandles[handleIndex]);
    }
}

dword FIRE_CANDLE2::ProcessMessage(LPBYTE pData)
{
    long frameSetId;
    long frameCount;
    long frameIndex;

    if (!pData)
        return -1;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    FIRE_CANDLE2_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

    if (head.type == 0x0E)
    {
        m_pos.x = *cursor.floats++;
        m_pos.y = *cursor.floats++;
        m_pos.z = *cursor.floats++;

        frameSetId = *cursor.words;

        frameCount = m_renderer->GetFrameCount(frameSetId);

        for (frameIndex = 0; frameIndex < frameCount; ++frameIndex)
        {
            float paramA;
            float paramB;
            FIRE_CANDLE2_FRAME *frameRecord;

            frameRecord =
                (FIRE_CANDLE2_FRAME *)m_renderer->GetTrack((dword)&paramA, (dword)&paramB, frameSetId, frameIndex);

            if (strncmp(frameRecord->name, "LS", 2) == 0)
            {
                if (m_spawnedCount < 64)
                {
                    FIRE_CANDLE2_OBJ *nodeObject;
                    FIRE_CANDLE2_POS nodeScale;

                    const FIRE_CANDLE2_POS &origin = m_pos;
                    FIRE_CANDLE2_POS spawnOffset =
                        MakeFireCandlePos(frameRecord->pos.x + origin.x, frameRecord->pos.y + m_pos.y + 0.01f,
                                          frameRecord->pos.z + m_pos.z);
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

                        nodeObject->m_exponent = 2.0f;
                        nodeObject->m_scale = 0.3f;
                        nodeObject->pos = frameRecord->pos;
                        nodeObject->scale = nodeScale;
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

dword FIRE_CANDLE2::Execute(dword delta)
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
