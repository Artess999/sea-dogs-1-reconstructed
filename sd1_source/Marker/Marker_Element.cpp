#include <windows.h>
#include <math.h>
#include "Marker_Element.h"

static long g_texture = INVALID_TEXTURE;

MARKER_ELEMENT::MARKER_ELEMENT()
{
    m_api = 0;
    m_service = 0;
    m_dead = 1;
    m_target = -1;
    m_offset = 0.0f;
    m_baseY = 0.0f;
    m_speed = 0.0f;
    m_angle = 0.0f;
    m_life = 0.0f;
    m_vertex.unk_00 = 0;
    m_vertex.x = 0.0f;
    m_vertex.y = 0.0f;
    m_vertex.z = 0.0f;
    m_vertex.m_frameIndex = 0;
    m_vertex.m_rotation = 0;
    m_vertex.m_size = 0.4f;
}

MARKER_ELEMENT::~MARKER_ELEMENT()
{
}

void MARKER_ELEMENT::Spawn(dword targetId)
{
    if (g_texture == INVALID_TEXTURE)
        g_texture = m_service->LoadTextureResource((dword) "pointer.tf");

    m_target = targetId;
    m_offset = GetOffset();
    m_baseY = 0.0f;
    m_vertex.x = 0.0f;
    m_vertex.y = 0.0f;
    m_vertex.z = 0.0f;
    m_speed = 3.3333333f;
    m_dead = 0;
}

void MARKER_ELEMENT::Kill()
{
    if (!m_dead)
        m_speed = -2.0f;
}


void MARKER_ELEMENT::Realize(float delta)
{
    if (m_dead)
        return;

    m_life += delta * m_speed;
    if (m_life > 1.0f)
    {
        m_life = 1.0f;
        m_speed = 0.0f;
    }
    if (m_life < 0.0f)
    {
        m_target = -1;
        m_life = 0.0f;
        m_speed = 0.0f;
        m_dead = 1;
    }

    m_angle += delta * 10.053096771f;
    UpdatePosition();

    m_vertex.y = (float)sin(m_angle) * 0.1f + m_baseY;

    dword color = ((dword)(m_life * 255.0f) << 24) | 0xFFFFFF;

    m_vertex.color = color;
    m_service->DrawSpriteQuads(0, (dword)g_texture, 1, 1, 1, (dword)&m_vertex);
}


void MARKER_ELEMENT::UpdatePosition()
{
    if (m_speed > 0.0f || m_life == 1.0f)
    {
        GAME_ENTITY *node = (GAME_ENTITY *)m_api->GetEntity(m_target);

        if (!node)
        {
            m_baseY = 0.0f;
            m_vertex.x = 0.0f;
            m_vertex.z = 0.0f;
            Kill();
            return;
        }

        m_baseY = node->m_pos.y + m_offset;
        m_vertex.x = node->m_pos.x;
        m_vertex.z = node->m_pos.z;
    }
}

float MARKER_ELEMENT::GetOffset()
{
    GAME_ENTITY *node = (GAME_ENTITY *)m_api->GetEntity(m_target);

    if (!node)
        return 1.0f;

    float radius = node->m_radius;

    if (radius < 0.5f)
        radius = 0.5f;
    radius *= 2.2f;
    if (radius > 3.0f)
        radius = 3.0f;
    return radius;
}
