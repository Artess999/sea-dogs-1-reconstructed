#include <windows.h>
#include <string.h>
#include "Fakels_Group.h"
#include "engine_views.h"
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
    return new FAKELS_GROUP;
}

FAKELS_GROUP::FAKELS_GROUP()
{
    m_api = 0;
    m_renderer = 0;
    m_model = -1;
    m_animated = 0;
    m_alive = 0;
    m_pointCount = 0;
    m_texture = INVALID_TEXTURE;
    m_frame = 0;
    m_time = 0;
    m_verticalOffset = 0.2f;
    for (long handleIndex = 0; handleIndex < (int)(FAKELS_GROUP_HANDLE_CAPACITY); ++handleIndex)
    {
        m_handles[handleIndex] = -1;
    }
    for (long pointIndex = 0; pointIndex < (int)(FAKELS_GROUP_POINT_CAPACITY); ++pointIndex)
    {
        m_pointFrames[pointIndex] = FAKELS_GROUP_NO_FRAME;
    }
}

BOOL FAKELS_GROUP::Init(void *api)
{
    m_alive = 0;
    m_pointCount = 0;
    m_model = -1;
    m_verticalOffset = 0.2f;
    m_animated = 0;
    m_time = 0;
    m_frame = 0;
    m_texture = INVALID_TEXTURE;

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

    for (long handleIndex = 0; handleIndex < (int)(FAKELS_GROUP_HANDLE_CAPACITY); ++handleIndex)
        m_handles[handleIndex] = -1;
    for (long pointIndex = 0; pointIndex < (int)(FAKELS_GROUP_POINT_CAPACITY); ++pointIndex)
    {
        m_pointFrames[pointIndex] = FAKELS_GROUP_NO_FRAME;
    }
    return 1;
}

FAKELS_GROUP::~FAKELS_GROUP()
{
    if (!m_renderer)
    {
        return;
    }

    for (long i = 0; i < (int)(FAKELS_GROUP_HANDLE_CAPACITY); ++i)
    {
        if (m_handles[i] >= 0)
            m_renderer->RemoveLight(m_handles[i]);
    }
}

long FAKELS_GROUP::ProcessMessage(LPBYTE pData)
{
    char tag[4];
    MESSAGE_HEAD head;
    long frameCount;
    float exponent;
    float *vertexData;
    float scale;
    float colour[3];
    void *triangleData;
    char textureName[64];

    if (!pData)
        return -1;
    if (!m_renderer)
    {
        return 0;
    }

    head = ((MESSAGE_CURSOR *)pData)->head;

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        MESSAGE_PAYLOAD_CURSOR cursor;
        cursor.SetPosition((byte *)&((MESSAGE_CURSOR *)pData)->payload.word.secondWord);

        memset(textureName, 0, sizeof(textureName));

        memcpy(tag, cursor.PeekBytes(), sizeof(tag) - 1);
        tag[3] = 0;
        cursor.SetPosition(cursor.PeekBytes(3));

        dword nameLength = cursor.PeekWord();
        cursor.SkipBytes(4);
        if (head.id >= sizeof(MESSAGE_HEAD))
        {
            byte *messageEnd = (byte *)pData + head.id;
            byte *nameStart = cursor.PeekBytes();
            if (nameStart > messageEnd || (dword)(messageEnd - nameStart) < nameLength)
            {
                return 0;
            }
        }
        dword copyLength = nameLength;
        if (copyLength >= sizeof(textureName))
        {
            copyLength = sizeof(textureName) - 1;
        }
        memcpy(textureName, cursor.PeekBytes(), copyLength);
        textureName[copyLength] = 0;
        cursor.SkipBytes(nameLength);

        exponent = cursor.PeekFloat();
        cursor.SkipWords(1);
        scale = cursor.PeekFloat();
        cursor.SkipWords(1);
        memcpy(colour, cursor.PeekBytes(), sizeof(colour));
        cursor.SkipFloats(3);
        m_model = cursor.PeekWord();
        m_verticalOffset = cursor.PeekFloat(1);

        m_texture = m_renderer->LoadTextureResource((dword)textureName);
        if (m_texture < 0)
            return 0;

        frameCount = m_renderer->GetFrameCount(m_model);
        GeometryGroup *group;
        for (long i = 0; i < frameCount; ++i)
        {
            group = (GeometryGroup *)m_renderer->GetTrack((dword)&vertexData, (dword)&triangleData, m_model, i);
            if (!group)
            {
                continue;
            }
            if (strncmp(group->m_name, tag, 3) != 0)
                continue;

            if (m_pointCount >= FAKELS_GROUP_POINT_CAPACITY)
                continue;

            if (group->m_count == 0)
            {
                CVECTOR posStatic(group->m_center.x, group->m_center.y + m_verticalOffset * 0.5f, group->m_center.z);
                m_points[m_pointCount] = posStatic;
                m_pointFrames[m_pointCount] = FAKELS_GROUP_NO_FRAME;
            }
            else
            {
                CVECTOR posAnim;

                float x = group->m_matrix.m[4] * vertexData[1];
                x = x + group->m_matrix.m[8] * vertexData[2];
                x = x + group->m_matrix.m[0] * vertexData[0];
                x = x + group->m_matrix.m[12];

                float y = group->m_matrix.m[5] * vertexData[1];
                y = y + group->m_matrix.m[1] * vertexData[0];
                y = y + group->m_matrix.m[9] * vertexData[2];
                y = y + group->m_matrix.m[13];
                y = y + m_verticalOffset * 0.5f;

                float z = group->m_matrix.m[6] * vertexData[1];
                z = z + group->m_matrix.m[2] * vertexData[0];
                z = z + group->m_matrix.m[10] * vertexData[2];
                z = z + group->m_matrix.m[14];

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

                if (node)
                {
                    node->pos = m_points[m_pointCount];
                    node->m_exponent = exponent;
                    node->m_scale = scale;
                    node->color = CVECTOR(colour[0], colour[1], colour[2]);
                }
            }
            ++m_pointCount;
        }

        if (m_pointCount > 0)
            m_alive = 1;
    }
    return 1;
}

long FAKELS_GROUP::Execute(dword delta)
{
    if (!m_alive)
        return 0;
    if (!m_renderer)
    {
        return 0;
    }

    m_time += delta;
    if (m_time >= 100)
    {
        ++m_frame;
        m_time = 0;
        if (m_frame >= 16)
            m_frame = 0;
    }

    if (m_animated && 0 < m_pointCount)
    {
        float *vertexData;
        void *triangleData;

        for (long i = 0; i < m_pointCount; ++i)
        {
            if (m_pointFrames[i] != FAKELS_GROUP_NO_FRAME)
            {
                GeometryGroup *group = (GeometryGroup *)m_renderer->GetTrack((dword)&vertexData, (dword)&triangleData,
                                                                             m_model, m_pointFrames[i]);
                if (!group)
                {
                    continue;
                }
                float *matrix = group->m_matrix.m;
                float *scale = vertexData;
                CVECTOR point;

                float x = matrix[4] * scale[1];
                x = x + matrix[8] * scale[2];
                x = x + matrix[0] * scale[0];
                point.x = x + matrix[12];

                float y = matrix[5] * scale[1];
                y = y + matrix[1] * scale[0];
                y = y + matrix[9] * scale[2];
                y = y + matrix[13];
                point.y = y + m_verticalOffset * 0.5f;

                float z = matrix[6] * scale[1];
                z = z + matrix[2] * scale[0];
                z = z + matrix[10] * scale[2];
                point.z = z + matrix[14];

                m_points[i] = point;

                RENDER_NODE *node = (RENDER_NODE *)m_renderer->GetLight(m_handles[i]);
                if (node)
                {
                    node->pos = m_points[i];
                }
            }
        }
    }
    return 1;
}

long FAKELS_GROUP::Realize(dword, long)
{
    if (!m_alive)
        return 0;
    if (!m_renderer)
    {
        return 0;
    }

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
