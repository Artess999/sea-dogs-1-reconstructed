#include <windows.h>
#include "engine_views.h"
#include "face.h"
#include "cvector.h"
#include <math.h>
#include <stdlib.h>
#include "FIRE1.h"
#include "message_cursor.h"

FIRE1_BASE::FIRE1_BASE()
{
    memset(unk_84, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    unk_18 = 1;
    m_handle = -1;
}

dword FIRE1_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword FIRE1_BASE::Execute(dword delta)
{
    return 0;
}

dword FIRE1_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword FIRE1_BASE::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_pos.x = posX;
    m_pos.y = posY;
    m_pos.z = posZ;
    m_dir.x = dirX;
    m_dir.y = dirY;
    m_dir.z = dirZ;
    return 1;
}

dword FIRE1_BASE::SetValue(dword index, float value)
{
    m_pos.v[index] = value;
    return 1;
}

long FIRE1_BASE::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FIRE1;
}

dword FIRE1::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderer = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2);
    if (!m_renderer)
        return 0;

    m_soundService = (SOUND_API *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    m_flags = 0x19;
    m_textureHandle = m_renderer->LoadTextureResource((dword) "fire2.tf");
    if (m_textureHandle <= 0)
        return 0;

    m_frame = 0;
    m_deltaAccumulator = 0;
    m_clock = 0;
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

    m_clock += (long)delta;

    if (m_clock >= 50)
    {
        m_clock = 0;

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

dword FIRE1::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0xFFFFFFFF;

    CVECTOR pos;
    FIRE1_MESSAGE_CURSOR cursor;
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == 0x0E)
    {
        cursor.words = &((MESSAGE_CURSOR *)pData)->payload.word.word0;

        m_pos.x = *cursor.floats++;
        m_pos.y = *cursor.floats++;
        m_pos.z = *cursor.floats++;

        float radius = *cursor.floats++;
        m_height = *cursor.floats++;
        float angle = *cursor.floats;

        if (radius == 0.0f)
            return 0;
        if (m_height == 0.0f)
            return 0;

        m_offsetX = (float)cos(angle) * radius;
        m_offsetZ = (float)sin(angle) * radius;

        float flameX = radius * 0.5f + m_pos.x + 0.06f;
        float flameY = m_height * 0.5f + m_pos.y + 0.09f;
        float flameZ = m_pos.z - 0.15f;
        pos.x = flameX;
        pos.y = flameY;
        pos.z = flameZ;

        CVECTOR colour;
        colour.x = 1.0f;
        colour.y = 1.0f;
        colour.z = 1.0f;

        FIRE1_STATE *state = (FIRE1_STATE *)m_renderer->GetLayerData();
        state->unk_00 = 0;
        state->unk_08 = 0;
        state->unk_0C = 0.33f;
        state->m_colourX = colour.x;
        state->m_colourY = colour.y;
        state->m_colourZ = colour.z;
        m_renderer->ResetLayerLights();

        m_firstNodeHandle = m_renderer->AddLight();
        if (m_firstNodeHandle >= 0)
        {
            RENDER_NODE_UNION *node = (RENDER_NODE_UNION *)m_renderer->GetLight((dword)m_firstNodeHandle);

            node->m_kind = 1;
            node->pos = pos;
            node->m_scale = 3.0f;
            node->m_exponent = 1.0f;
            colour.x = 1.0f;
            colour.y = 0.46f;
            colour.z = 0.2f;
            node->colour = colour;
        }

        m_secondNodeHandle = m_renderer->AddLight();
        if (m_secondNodeHandle >= 0)
        {
            pos.z += 0.7f;
            RENDER_NODE_UNION *node = (RENDER_NODE_UNION *)m_renderer->GetLight((dword)m_secondNodeHandle);

            m_secondNode = node;
            node->m_kind = 2;
            node->pos = pos;
            node->m_scale = 0.8f;
            node->m_exponent = 1.0f;
            colour.x = 1.0f;
            colour.y = 0.46f;
            colour.z = 0.2f;
            node->colour = colour;
        }
    }

    m_dir.x = 0.0f;
    m_dir.y = 1.0f;
    m_dir.z = 0.0f;

    m_soundHandle = m_soundService->PlaySoundByName("fire_tn", (dword)pos.v, 1);
    m_ready = 1;
    return 1;
}

dword FIRE1::Execute(dword delta)
{
    if (!m_ready)
        return 0xFFFFFFFF;

    m_deltaAccumulator += delta;

    if (m_deltaAccumulator >= (dword)rand() * 100 / 32767 + 100)
    {
        m_deltaAccumulator = 0;
        m_secondNode->m_scale = (float)rand() * 0.0000076296274f + 0.75f;
    }
    return 1;
}
