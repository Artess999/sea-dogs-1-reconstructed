#include <windows.h>
#include "engine_views.h"
#include "face.h"
#include "cvector.h"
#include <math.h>
#include <stdlib.h>
#include "FIRE1.h"
#include "layer_data.h"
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
    m_pos.x = posX;
    m_pos.y = posY;
    m_pos.z = posZ;
    m_dir.x = dirX;
    m_dir.y = dirY;
    m_dir.z = dirZ;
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

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FIRE1;
}

FIRE1::FIRE1()
{
    m_textureHandle = -1;
    m_frame = 0;
    m_firstNodeHandle = -1;
    m_secondNodeHandle = -1;
    m_soundHandle = -1;
    m_time = 0;
    m_deltaAccumulator = 0;
    m_ready = 0;
    m_textureOffsetX = 0.0f;
    m_textureOffsetY = 0.0f;
    m_height = 0.0f;
    m_offsetX = 0.0f;
    m_offsetZ = 0.0f;
    m_secondNode = 0;
    m_api = 0;
    m_renderer = 0;
    m_soundService = 0;
}

BOOL FIRE1::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderer = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderer)
        return 0;

    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    m_flags = 0x19;
    m_textureHandle = m_renderer->LoadTextureResource((dword) "fire2.tf");
    if (m_textureHandle <= 0)
        return 0;

    m_frame = 0;
    m_deltaAccumulator = 0;
    m_time = 0;
    m_textureOffsetY = 0.0f;
    m_textureOffsetX = 0.0f;
    m_height = 0.0f;
    m_ready = 0;
    return 1;
}

long FIRE1::Realize(dword delta, long)
{

    if (!m_ready)
        return 0;

    m_time += (long)delta;

    if (m_time >= 50)
    {
        m_time = 0;

        if (++m_frame >= 16)
            m_frame = 0;

        m_textureOffsetX += 0.25f;
        if (m_textureOffsetX >= 1.0f)
        {
            m_textureOffsetX = 0.0f;
            m_textureOffsetY += 0.25f;
        }

        if (m_textureOffsetY >= 1.0f)
            m_textureOffsetY = 0.0f;
    }

    CVECTOR pos;
    pos.x = m_pos.x;
    pos.y = m_pos.y;
    pos.z = m_pos.z;

    m_renderer->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);

    TEXTURED_VERTEX3 face[3];

    face[0].x = pos.x;
    face[0].color = 0xFFFFFF;
    face[0].back = 0xFF000000;
    face[0].y = pos.y + m_height;
    face[0].z = pos.z;
    face[0].u = 0.5f;
    face[0].tw = m_textureOffsetX;
    face[0].th = m_textureOffsetY;

    face[1].x = pos.x;
    face[1].color = 0xFFFFFF;
    face[1].back = 0xFF000000;
    face[1].y = pos.y;
    face[1].z = pos.z;
    face[1].u = 0.5f;
    face[1].tw = m_textureOffsetX;
    face[1].th = m_textureOffsetY + 0.25f;

    face[2].x = pos.x + m_offsetX;
    face[2].color = 0xFFFFFF;
    face[2].back = 0xFF000000;
    face[2].y = pos.y;
    face[2].z = pos.z + m_offsetZ;
    face[2].u = 0.5f;
    face[2].tw = m_textureOffsetX + 0.25f;
    face[2].th = m_textureOffsetY + 0.25f;

    m_renderer->DrawClippedPolygon((dword)m_textureHandle, (dword)&face[0], 0);

    face[0].x = pos.x;
    face[0].color = 0xFFFFFF;
    face[0].back = 0xFF000000;
    face[0].y = pos.y + m_height;
    face[0].z = pos.z;
    face[0].u = 0.5f;
    face[0].tw = m_textureOffsetX;
    face[0].th = m_textureOffsetY;

    face[1].x = pos.x + m_offsetX;
    face[1].color = 0xFFFFFF;
    face[1].back = 0xFF000000;
    face[1].y = pos.y;
    face[1].z = pos.z + m_offsetZ;
    face[1].u = 0.5f;
    face[1].tw = m_textureOffsetX + 0.25f;
    face[1].th = m_textureOffsetY + 0.25f;

    face[2].x = pos.x + m_offsetX;
    face[2].color = 0xFFFFFF;
    face[2].back = 0xFF000000;
    face[2].y = pos.y + m_height;
    face[2].z = pos.z + m_offsetZ;
    face[2].u = 0.5f;
    face[2].tw = m_textureOffsetX + 0.25f;
    face[2].th = m_textureOffsetY;

    m_renderer->DrawClippedPolygon((dword)m_textureHandle, (dword)&face[0], 0);

    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}

long FIRE1::ProcessMessage(LPBYTE pData)
{
    MESSAGE_HEAD head;
    CVECTOR pos;
    MESSAGE_PAYLOAD_CURSOR cursor;

    if (!pData)
        return -1;

    pos.x = m_pos.x;
    pos.y = m_pos.y;
    pos.z = m_pos.z;
    head = ((MESSAGE_CURSOR *)pData)->head;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        m_pos.x = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_pos.y = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_pos.z = cursor.PeekFloat();
        cursor.SkipWords(1);

        float radius = cursor.PeekFloat();
        cursor.SkipWords(1);
        float *heightPtr = &m_height;
        *heightPtr = cursor.PeekFloat();
        cursor.SkipWords(1);
        float angle = cursor.PeekFloat();

        if (radius == 0.0f || m_height == 0.0f)
            return 0;

        m_offsetX = (float)cos(angle) * radius;
        m_offsetZ = (float)sin(angle) * radius;

        pos = CVECTOR(radius * 0.5f + m_pos.x + 0.06f, m_height * 0.5f + m_pos.y + 0.09f, m_pos.z - 0.15f);

        LAYER_DATA *state = (LAYER_DATA *)m_renderer->GetLayerData();
        state->m_unk_00 = 0;
        state->m_depthAlphaScale = 0.0f;
        state->m_lightScale = 0.33f;
        state->m_lightColor = CVECTOR(1.0f, 1.0f, 1.0f);
        m_renderer->ResetLayerLights();

        m_firstNodeHandle = m_renderer->AddLight();
        if (m_firstNodeHandle >= 0)
        {
            RENDER_NODE *node = (RENDER_NODE *)m_renderer->GetLight((dword)m_firstNodeHandle);
            if (node)
            {
                node->kind = 1;
                node->pos = pos;
                node->m_exponent = 1.0f;
                node->m_scale = 3.0f;
                node->color = CVECTOR(1.0f, 0.46f, 0.2f);
            }
        }

        m_secondNodeHandle = m_renderer->AddLight();
        m_secondNode = 0;
        if (m_secondNodeHandle >= 0)
        {
            pos.z += 0.7f;
            m_secondNode = (RENDER_NODE *)m_renderer->GetLight((dword)m_secondNodeHandle);
            if (m_secondNode)
            {
                m_secondNode->kind = 2;
                m_secondNode->pos = pos;
                m_secondNode->m_exponent = 1.0f;
                m_secondNode->m_scale = 0.8f;
                m_secondNode->color = CVECTOR(1.0f, 0.46f, 0.2f);
            }
        }
    }

    m_dir.x = 0.0f;
    m_dir.y = 1.0f;
    m_dir.z = 0.0f;

    m_soundHandle = m_soundService->PlaySoundByName("fire_tn", (dword)pos.v, 1);
    m_ready = 1;
    return 1;
}

long FIRE1::Execute(dword delta)
{
    if (!m_ready)
        return -1;

    m_deltaAccumulator += delta;

    if (m_deltaAccumulator >= (dword)rand() * 100 / 32767 + 100)
    {
        m_deltaAccumulator = 0;
        if (m_secondNode)
        {
            m_secondNode->m_scale = (float)rand() * 0.0000076296274f + 0.75f;
        }
    }
    return 1;
}
