#include <windows.h>
#include "vec3.h"
#include <math.h>
#include <stdlib.h>
#include "FIRE2.h"
#include "message_cursor.h"

FIRE2_BASE::FIRE2_BASE()
{
    memset(m_matrix, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    unk_18 = 1;
    m_handle = -1;
}

dword FIRE2_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword FIRE2_BASE::Execute(dword delta)
{
    return 0;
}

dword FIRE2_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword FIRE2_BASE::SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5)
{
    m_pos.bits[0] = value0;
    m_pos.bits[1] = value1;
    m_pos.bits[2] = value2;
    m_dir.bits[0] = value3;
    m_dir.bits[1] = value4;
    m_dir.bits[2] = value5;
    return 1;
}

dword FIRE2_BASE::SetValue(dword index, float value)
{
    m_pos.f[index] = value;
    return 1;
}

dword FIRE2_BASE::Realize(dword, dword)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FIRE2;
}

dword FIRE2::Init(void *api)
{
    char textureName[260];
    bool variant;

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_flags = 0x13;

    if ((float)rand() * (1.0f / 32767.0f) > 0.5f)
        variant = 0;
    else
        variant = 1;
    wsprintf(textureName, "svecha%d.cff", variant);

    m_handle = ((VAPI *)m_api)->LoadResourceByName(1, textureName);
    if (m_handle >= 0)
    {
        m_radius = m_service->GetBounds(reinterpret_cast<const float &>(m_handle), PointerBitsToFloat(m_boundsB),
                                        PointerBitsToFloat(m_boundsA));
        memset(unk_128, 0, 0x0C);
    }

    m_texture[0] = m_service->LoadTextureResource((dword) "fire3.tf");
    if (m_texture[0] == -1)
        return 0;

    m_texture[1] = m_service->LoadTextureResource((dword) "fire4.tf");
    if (m_texture[1] == -1)
        return 0;

    m_height = 0.07f;
    m_textureSelector = 0;
    m_ready = 0;
    m_clock = 0;
    m_generation = 0;
    m_frame = 0;
    return 1;
}

dword FIRE2::Realize(dword, dword)
{

    VEC3_UNION pos;

    pos.x = m_pos.x;
    pos.y = m_pos.y + m_height;
    pos.z = m_pos.z;

    m_service->RenderCoreItem(m_id);

    if (!m_ready)
        return -1;

    m_service->SetRenderState(0x0F, 0);
    m_service->SetRenderState(0x1B, 1);
    m_service->SetRenderState(0x13, 0x0A);
    m_service->SetRenderState(0x14, 2);
    m_service->SetRenderState(0x0E, 0);

    m_service->DrawGridSprite(pos.x, reinterpret_cast<dword &>(pos.y), pos.z, 0.05f, m_texture[m_textureSelector], 1.0f,
                              4, 4, m_frame);

    m_service->SetRenderState(0x0E, 1);
    m_service->SetRenderState(0x1B, 0);
    return 1;
}

dword FIRE2::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return -1;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    FIRE2_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

    if (head.type == 0x0E)
    {
        m_pos.x = *cursor.floats++;
        m_pos.y = *cursor.floats++;
        m_pos.z = *cursor.floats++;

        m_dir.x = 0.0f;
        m_dir.y = 1.0f;
        m_dir.z = 0.0f;

        long frameCount = m_service->GetFrameCount(m_handle);

        for (long i = 0; i < frameCount; ++i)
        {
            float frameScale;
            float frameAux;
            FIRE2_FRAME *frame = (FIRE2_FRAME *)m_service->GetTrack((dword)&frameScale, (dword)&frameAux, m_handle, i);

            if (!memcmp(frame->name, "up", 3))
            {
                m_height = frame->height + 0.025f;
                break;
            }
        }
        m_ready = 1;
    }
    return 1;
}

dword FIRE2::Execute(dword delta)
{
    if (!m_ready)
        return -1;

    m_clock += (long)delta;

    if (m_clock >= 100)
    {
        m_clock = 0;

        if (++m_frame >= 16)
        {
            m_frame = 0;

            if (++m_generation >= 16)
            {
                m_generation = 0;
                m_textureSelector = 1;
                return 0;
            }

            if (m_textureSelector)
                m_textureSelector = 0;
        }
    }
    return 1;
}
