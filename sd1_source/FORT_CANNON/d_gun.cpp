#include <windows.h>
#include "engine_views.h"
#include "cvector.h"
#include "FORT_CANNON.h"

FORT_CANNON_GUN::FORT_CANNON_GUN()
{
    m_handle = -1;
    m_service = 0;
    m_node = 0;
    m_timer = 0;
}

FORT_CANNON_GUN::~FORT_CANNON_GUN()
{
    if (m_handle != -1)
        m_service->RemoveLight((dword)m_handle);
}

void FORT_CANNON_GUN::Launch(float x, float y, float z, float vx, float vy, float vz)
{
    if (m_handle == -1)
    {
        m_handle = m_service->AddLight();
        if (m_handle < 0)
            return;
        m_node = (RENDER_NODE *)m_service->GetLight((dword)m_handle);
        m_node->kind = 2;
        m_velocity.x = vx * 0.001f;
        CVECTOR color;
        color.x = 1.0f;
        color.y = 0.7f;
        color.z = 0.5f;
        m_node->color = color;
        m_velocity.y = vy * 0.001f;
        m_node->m_scale = 0.01f;
        m_node->m_exponent = 4.0f;
        CVECTOR pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        m_node->pos = pos;
        m_velocity.z = vz * 0.001f;
    }
    m_timer = 500;
}

void FORT_CANNON_GUN::Update(dword delta)
{
    int timer = m_timer - (int)delta;
    m_timer = timer;
    if (timer < 0)
    {
        m_timer = 0;
        m_service->RemoveLight((dword)m_handle);
        m_handle = -1;
        m_node = 0;
        return;
    }
    RENDER_NODE *node = m_node;
    if (node)
    {
        CVECTOR vel = m_velocity;
        float step = (float)delta;
        vel.x = vel.x * step;
        vel.y = vel.y * step;
        vel.z = vel.z * step;
        node->pos.x = node->pos.x + vel.x;
        node->pos.y = node->pos.y + vel.y;
        node->pos.z = node->pos.z + vel.z;
        node->m_scale = (float)timer * 2.0e-5f;
    }
}
