#include <windows.h>
#include <string.h>
#include "Fakels_Group.h"
#include "engine_views.h"
#include "message_cursor.h"

FAKELS_GROUP_BASE::FAKELS_GROUP_BASE()
{
    memset(m_matrix, 0, 0x40);
    memset(unk_104, 0, 0x0C);
    memset(m_pos, 0, 0x18);
    unk_18 = 1;
    m_handle = -1;
}

dword FAKELS_GROUP_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword FAKELS_GROUP_BASE::Execute(dword delta)
{
    return 0;
}

dword FAKELS_GROUP_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword FAKELS_GROUP_BASE::SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4,
                                      dword value5)
{
    m_bits[0] = value0;
    m_bits[1] = value1;
    m_bits[2] = value2;
    m_bits[3] = value3;
    m_bits[4] = value4;
    m_bits[5] = value5;
    return 1;
}

dword FAKELS_GROUP_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

long FAKELS_GROUP_BASE::Realize(dword, long)
{
    return 1;
}

__declspec(dllexport) Entity *CreateEntity()
{
    return new FAKELS_GROUP;
}

dword FAKELS_GROUP::Init(void *api)
{
    m_alive = 0;
    m_pointCount = 0;
    m_model = -1;
    m_verticalOffset = 0.2f;
    m_animated = 0;
    m_clock = 0;
    m_frame = 0;

    m_api = (VAPI *)api;
    m_renderer = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    m_flags = 0x13;

    for (long handleIndex = 0; handleIndex < 64; ++handleIndex)
        m_handles[handleIndex] = -1;
    memset(m_pointFrames, 0, 0x80);
    return 1;
}

FAKELS_GROUP::~FAKELS_GROUP()
{
    for (long i = 0; i < 64; ++i)
    {
        if (m_handles[i] >= 0)
            m_renderer->RemoveLight(m_handles[i]);
    }
}

dword FAKELS_GROUP::ProcessMessage(LPBYTE pData)
{
    char tag[4];
    MESSAGE_HEAD head;
    long frameCount;
    float unkA;
    float *frameScale;
    float unkB;
    float colour[3];
    float frameAux;
    char textureName[64];

    if (!pData)
        return -1;

    head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == 0x0E)
    {
        MESSAGE_CURSOR_PTR cursor;
        cursor.bytes = (byte *)&((MESSAGE_CURSOR *)pData)->payload.word.word1;

        memset(textureName, 0, 64);

        memcpy(tag, cursor.bytes, 3);
        tag[3] = 0;
        cursor.bytes += 3;

        dword nameLength = *cursor.words;
        cursor.bytes += 4;
        memcpy(textureName, cursor.bytes, nameLength);
        cursor.bytes += nameLength;

        unkA = *cursor.floats++;
        unkB = *cursor.floats++;
        memcpy(colour, cursor.floats, 3 * sizeof(float));
        cursor.floats += 3;
        m_model = *cursor.words;
        m_verticalOffset = cursor.floats[1];

        m_texture = m_renderer->LoadTextureResource((dword)textureName);
        if (m_texture < 0)
            return 0;

        frameCount = m_renderer->GetFrameCount(m_model);
        FGROUP_FRAME *frame;
        for (long i = 0; i < frameCount; ++i)
        {
            frame = (FGROUP_FRAME *)m_renderer->GetTrack((dword)&frameScale, (dword)&frameAux, m_model, i);
            if (strncmp(frame->name, tag, 3) != 0)
                continue;

            if (m_pointCount >= 64)
                continue;

            if (frame->m_isAnimated == 0)
            {
                CVECTOR posStatic(frame->x, frame->y + m_verticalOffset * 0.5f, frame->z);
                m_points[m_pointCount] = posStatic;
            }
            else
            {
                CVECTOR posAnim;

                float x = frame->matrix[4] * frameScale[1];
                x = x + frame->matrix[8] * frameScale[2];
                x = x + frame->matrix[0] * frameScale[0];
                x = x + frame->matrix[12];

                float y = frame->matrix[5] * frameScale[1];
                y = y + frame->matrix[1] * frameScale[0];
                y = y + frame->matrix[9] * frameScale[2];
                y = y + frame->matrix[13];
                y = y + m_verticalOffset * 0.5f;

                float z = frame->matrix[6] * frameScale[1];
                z = z + frame->matrix[2] * frameScale[0];
                z = z + frame->matrix[10] * frameScale[2];
                z = z + frame->matrix[14];

                posAnim.x = x;
                posAnim.y = y;
                posAnim.z = z;

                m_points[m_pointCount] = posAnim;
                m_pointFrames[m_pointCount] = (word)i;
                m_animated = 1;
            }

            m_handles[m_pointCount] = m_renderer->AddLight();
            if (m_handles[m_pointCount] >= 0)
            {
                RENDER_NODE *node = (RENDER_NODE *)m_renderer->GetLight(m_handles[m_pointCount]);

                node->pos = m_points[m_pointCount];
                node->m_exponent = unkA;
                node->m_scale = unkB;
                node->color = CVECTOR(colour[0], colour[1], colour[2]);
            }
            ++m_pointCount;
        }

        if (m_pointCount > 0)
            m_alive = 1;
    }
    return 1;
}

dword FAKELS_GROUP::Execute(dword delta)
{
    if (!m_alive)
        return 0;

    m_clock += delta;
    if (m_clock >= 100)
    {
        ++m_frame;
        m_clock = 0;
        if (m_frame >= 16)
            m_frame = 0;
    }

    if (m_animated && 0 < m_pointCount)
    {
        float *frameScale;
        dword frameAux;

        for (long i = 0; i < m_pointCount; ++i)
        {
            if (m_pointFrames[i])
            {
                FGROUP_FRAME *frame = (FGROUP_FRAME *)m_renderer->GetTrack((dword)&frameScale, (dword)&frameAux,
                                                                           m_model, m_pointFrames[i]);
                float *matrix = frame->matrix;
                float *scale = frameScale;
                CVECTOR pt;

                float x = matrix[4] * scale[1];
                x = x + matrix[8] * scale[2];
                x = x + matrix[0] * scale[0];
                pt.x = x + matrix[12];

                float y = matrix[5] * scale[1];
                y = y + matrix[1] * scale[0];
                y = y + matrix[9] * scale[2];
                y = y + matrix[13];
                pt.y = y + m_verticalOffset * 0.5f;

                float z = matrix[6] * scale[1];
                z = z + matrix[2] * scale[0];
                z = z + matrix[10] * scale[2];
                pt.z = z + matrix[14];

                m_points[i] = pt;

                RENDER_NODE *node = (RENDER_NODE *)m_renderer->GetLight(m_handles[i]);
                node->pos = m_points[i];
            }
        }
    }
    return 1;
}

long FAKELS_GROUP::Realize(dword, long)
{

    if (!m_alive)
        return 0;
    if (!m_points)
        return 0;

    m_renderer->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_INVDESTCOLOR);
    m_renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 0);

    for (long i = 0; i < m_pointCount; ++i)
    {
        m_renderer->DrawGridSprite(m_points[i].x, m_points[i].y, m_points[i].z, m_verticalOffset, m_texture, 1.0f, 4, 4,
                                   m_frame);
    }

    m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
    m_renderer->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    return 1;
}
