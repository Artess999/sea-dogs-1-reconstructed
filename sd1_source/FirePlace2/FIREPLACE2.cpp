#pragma optimize("w", on)
#include <windows.h>
#include "engine_views.h"
#include "face.h"
#include "cvector.h"
#include <math.h>
#include <stdlib.h>
#include "FIREPLACE2.h"
#include "message_cursor.h"

FIREPLACE2_BASE::FIREPLACE2_BASE()
{
    memset(unk_84, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    unk_18 = 1;
    m_handle = -1;
}

dword FIREPLACE2_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword FIREPLACE2_BASE::Execute(dword delta)
{
    return 0;
}

dword FIREPLACE2_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword FIREPLACE2_BASE::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_pos.x = posX;
    m_pos.y = posY;
    m_pos.z = posZ;
    m_dir.x = dirX;
    m_dir.y = dirY;
    m_dir.z = dirZ;
    return 1;
}

dword FIREPLACE2_BASE::SetValue(dword index, float value)
{
    m_pos.v[index] = value;
    return 1;
}

long FIREPLACE2_BASE::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FIREPLACE2;
}

FIREPLACE2::~FIREPLACE2()
{
    if (m_soundHandle >= 0)
        m_soundService->ControlSound(m_soundHandle, 0);
    if (m_firstNodeHandle >= 0)
        m_renderer->RemoveLight(m_firstNodeHandle);
    if (m_secondNodeHandle >= 0)
        m_renderer->RemoveLight(m_secondNodeHandle);
}

#pragma optimize("w", on)

dword FIREPLACE2::Init(void *api)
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
    m_clock = 0;
    m_textureOffsetY = 0.0f;
    m_textureOffsetX = 0.0f;
    m_radius = 0.0f;
    m_realizeToggle = 0;
    m_ready = 0;
    m_fadeFrames = 0;
    m_secondNodeHandle = -1;
    m_firstNodeHandle = -1;
    return 1;
}

#pragma optimize("", on)

long FIREPLACE2::Realize(dword delta, long)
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

    float cosAngle = (float)cos(m_dir.y);
    float sinAngle = (float)sin(m_dir.y);

    m_renderer->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);

    TEXTURED_VERTEX3 face[3];
    {
        float leftHalfExtent = m_radius * -0.5f;
        face[0].color = 0xFFFFFF;
        face[0].back = 0xFF000000;
        face[0].y = m_height;
        face[0].x = leftHalfExtent * cosAngle + pos.x;
        face[0].y += pos.y;
        face[0].z = pos.z - leftHalfExtent * sinAngle;
        face[0].u = 0.5f;
        face[0].tw = m_textureOffsetX;
        face[0].th = m_textureOffsetY;
    }

    {
        float leftHalfExtent = m_radius * -0.5f;
        face[1].color = 0xFFFFFF;
        face[1].back = 0xFF000000;
        face[1].x = leftHalfExtent * cosAngle + pos.x;
        face[1].y = pos.y;
        face[1].z = pos.z - leftHalfExtent * sinAngle;
        face[1].u = 0.5f;
        face[1].tw = m_textureOffsetX;
        face[1].th = m_textureOffsetY + 0.25f;
    }

    {
        float rightHalfExtent = m_radius * 0.5f;
        face[2].color = 0xFFFFFF;
        face[2].back = 0xFF000000;
        face[2].x = rightHalfExtent * cosAngle + pos.x;
        face[2].y = pos.y;
        face[2].z = pos.z - rightHalfExtent * sinAngle;
        face[2].u = 0.5f;
        face[2].tw = m_textureOffsetX + 0.25f;
        face[2].th = m_textureOffsetY + 0.25f;
    }

    m_renderer->DrawClippedPolygon((dword)m_textureHandle, (dword)&face[0], 0);

    {
        float rightHalfExtent = m_radius * 0.5f;
        face[1].x = rightHalfExtent * cosAngle + pos.x;
        face[1].y = pos.y;
        face[1].z = pos.z - rightHalfExtent * sinAngle;
        face[1].tw = m_textureOffsetX + 0.25f;
        face[1].th = m_textureOffsetY + 0.25f;
    }

    {
        float rightHalfExtent = m_radius * 0.5f;
        face[2].y = m_height;
        face[2].x = rightHalfExtent * cosAngle + pos.x;
        face[2].y += pos.y;
        face[2].z = pos.z - rightHalfExtent * sinAngle;
        face[2].tw = m_textureOffsetX + 0.25f;
        face[2].th = m_textureOffsetY;
    }

    m_renderer->DrawClippedPolygon((dword)m_textureHandle, (dword)&face[0], 0);

    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}

#pragma optimize("w", on)

dword FIREPLACE2::ProcessMessage(LPBYTE pData)
{
    MESSAGE_HEAD head;
    CVECTOR pos;

    if (!pData)
        return 0xFFFFFFFF;

    head = ((MESSAGE_CURSOR *)pData)->head;
    FIREPLACE2_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

    switch (head.type)
    {
        case 0x0D:
        {
            m_remainingX = *cursor.floats++;
            m_remainingZ = *cursor.floats++;
            m_fadeFrames = (long)*cursor.words;
            float *remainingX = &m_remainingX;
            float *remainingZ = &m_remainingZ;
            *remainingX -= m_radius;
            *remainingZ -= m_height;
            break;
        }

        case 0x0E:
        {
            m_pos.x = *cursor.floats++;
            m_pos.y = *cursor.floats++;
            m_pos.z = *cursor.floats++;
            m_dir.y = *cursor.floats++;
            float *radiusPtr = &m_radius;
            *radiusPtr = *cursor.floats++;
            float *heightPtr = &m_height;
            *heightPtr = *cursor.floats;

            if (m_radius == 0.0f || m_height == 0.0f)
                return 0;

            CVECTOR posValue(m_radius * 0.5f + m_pos.x + 0.06f, m_height * 0.5f + m_pos.y + 0.09f, m_pos.z - 0.15f);
            pos = posValue;

            FIREPLACE2_STATE *state = (FIREPLACE2_STATE *)m_renderer->GetLayerData();
            state->unk_00 = 0;
            state->unk_08 = 0;
            state->unk_0C = 0.33f;
            state->colour = CVECTOR(1.0f, 1.0f, 1.0f);
            m_renderer->ResetLayerLights();

            m_secondNodeHandle = m_renderer->AddLight();
            if (m_secondNodeHandle >= 0)
            {
                pos.z += 0.7f;
                m_node = (RENDER_NODE_UNION *)m_renderer->GetLight((dword)m_secondNodeHandle);
                m_node->m_kind = 2;
                m_node->pos = pos;
                m_node->m_exponent = 3.0f;
                m_node->m_scale = 0.0f;
                m_node->colour = CVECTOR(1.0f, 0.46f, 0.2f);
            }
            break;
        }
    }

    m_ready = 1;
    return 1;
}

#pragma optimize("", on)

dword FIREPLACE2::Execute(dword delta)
{
    if (!m_ready)
        return 0xFFFFFFFF;

    if (!m_realizeToggle)
    {
        m_realizeToggle = 1;
        return 0;
    }

    rand();
    m_realizeToggle = 0;

    long remainingFrames = m_fadeFrames;
    if (remainingFrames > 0)
    {
        double deltaTime = (double)delta;
        double frameCount = (double)remainingFrames;
        float ratio = (float)(deltaTime / frameCount);
        float deltaX = ratio * m_remainingX;
        m_remainingX -= deltaX;
        float deltaZ = ratio * m_remainingZ;
        m_remainingZ -= deltaZ;
        m_radius += deltaX;
        m_height += deltaZ;

        if (m_node->m_scale < 0.75f)
            m_node->m_scale = (float)((0.75f - m_node->m_scale) * deltaTime / frameCount + m_node->m_scale);

        m_fadeFrames = remainingFrames - (long)delta;
    }
    return 1;
}
