#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include "FAKEL2.h"
#include "message_cursor.h"

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, 0x40);
    memset(m_angles.v, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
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

dword GAME_ENTITY::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_pos.x = value0;
    m_pos.y = value1;
    m_pos.z = value2;
    m_dir.x = value3;
    m_dir.y = value4;
    m_dir.z = value5;
    return 1;
}

dword GAME_ENTITY::SetValue(dword index, float value)
{
    m_pos.v[index] = value;
    return 1;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FAKEL2;
}

BOOL FAKEL2::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!m_api)
        return 0;

    m_renderService = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2);
    if (!m_renderService)
        return 0;

    m_effectService = (SOUND_API *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 3);
    if (!m_effectService)
        return 0;

    m_flags = 0x19;

    m_texture = m_renderService->LoadTextureResource((dword) "fire1.tf");
    if (m_texture <= 0)
        return 0;

    m_frame = 0;
    m_clock = 0;
    unk_170 = 0.0f;
    m_alive = 0;
    m_node = null;
    m_fireHandle = -1;
    return 1;
}

long FAKEL2::Realize(dword, long)
{

    if (!m_alive)
        return 0;

    RENDER_NODE *node = m_node;

    if (node)
    {
        const float wx = m_matrix[8] * m_scale[2] + m_matrix[4] * m_scale[1] + m_matrix[0] * m_scale[0] + m_matrix[12];
        const float wy = m_matrix[9] * m_scale[2] + m_matrix[5] * m_scale[1] + m_matrix[1] * m_scale[0] + m_matrix[13];
        const float wz = m_matrix[10] * m_scale[2] + m_matrix[6] * m_scale[1] + m_matrix[2] * m_scale[0] + m_matrix[14];
        FAKEL2_TARGET *target = m_target;

        node->m_scale = 0.2f;

        m_pos.x = node->pos.x =
            target->m_view[8] * wz + target->m_view[4] * wy + target->m_view[0] * wx + target->m_view[12];
        m_pos.y = node->pos.y =
            target->m_view[9] * wz + target->m_view[5] * wy + target->m_view[1] * wx + target->m_view[13];
        m_pos.z = node->pos.z =
            target->m_view[10] * wz + target->m_view[6] * wy + target->m_view[2] * wx + target->m_view[14];
    }

    CVECTOR pos;
    pos.x = m_pos.x;
    pos.y = m_pos.y + 0.125f - 0.02f;
    pos.z = m_pos.z;

    if (m_fireHandle >= 0)
        m_effectService->SetSoundParam(m_fireHandle, 0, (dword)pos.v);

    m_renderService->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderService->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    m_renderService->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_renderService->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);
    m_renderService->DrawGridSprite(pos.x, pos.y, pos.z, 0.25f, m_texture, 1.0f, 4, 4, m_frame);
    m_renderService->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_renderService->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}

long FAKEL2::ProcessMessage(LPBYTE pData)
{
    MESSAGE_HEAD head;
    CVECTOR pos;
    dword frameAux;
    long frameCount;
    long i;

    if (!pData)
        return -1;

    head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        FAKEL2_FRAME *frame;
        CVECTOR colour;

        unk_170 = 0.25f;
        unk_174 = 0.25f;
        m_target = (FAKEL2_TARGET *)((VAPI *)m_api)->GetEntity(((MESSAGE_CURSOR *)pData)->payload.word.word0);
        frameCount = m_renderService->GetFrameCount(m_target->m_texture);

        bool found = false;
        for (i = 0; i < frameCount; ++i)
        {
            frame =
                (FAKEL2_FRAME *)m_renderService->GetTrack((dword)&m_scale, (dword)&frameAux, m_target->m_texture, i);

            if (!strcmp(frame->name, "fkl"))
            {
                found = true;
                break;
            }
        }

        if (found)
        {
            m_matrix = frame->matrix;

            m_pos.x = frame->x;
            m_pos.y = frame->y;
            m_pos.z = frame->z;

            pos = CVECTOR(m_pos.x, m_pos.y, m_pos.z);

            m_spawnHandle = m_renderService->AddLight();
            if (m_spawnHandle >= 0)
            {
                m_node = (RENDER_NODE *)m_renderService->GetLight(m_spawnHandle);
                m_node->kind = 2;
                m_node->pos = pos;
                m_node->m_exponent = 2.0f;
                m_node->m_scale = 0.0f;
                colour.x = 1.0f;
                colour.y = 0.46f;
                colour.z = 0.3f;
                m_node->color = colour;
            }
        }
    }

    m_dir.x = 0.0f;
    m_dir.z = 0.0f;
    m_dir.y = 1.0f;
    m_fireHandle = m_effectService->PlaySoundByName("fire_fkl", (dword)pos.v, 1);
    m_alive = 1;
    return 1;
}

long FAKEL2::Execute(dword delta)
{
    m_clock += delta;
    if (m_clock >= 100)
    {
        m_clock = 0;
        if (++m_frame >= 16)
            m_frame = 0;
    }
    return 1;
}
