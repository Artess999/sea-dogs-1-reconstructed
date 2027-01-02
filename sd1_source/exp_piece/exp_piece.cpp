#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "cvector.h"
#include "exp_piece.h"
#include "message_cursor.h"

BOOL EXP_PIECE::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

    if (!m_service)
        return 0;

    char textureNames[EXP_PIECE_TEXTURE_COUNT][EXP_PIECE_TEXTURE_NAME_CAPACITY] = {
        "particle0.clf", "particle1.clf", "particle2.clf", "particle3.clf", "particle4.clf"};

    m_flags = 0x12;
    m_vx = 0.0f;
    m_vy = 0.0f;
    m_vz = 0.0f;

    m_handle = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, textureNames[(rand() * 5 - 5) / 32767]);

    if (m_handle == -1)
        return 0;

    m_value[1] = 1.0f;
    m_value[3] = (float)rand() * 0.000030518509f;
    m_value[4] = (float)rand() * 0.000030518509f;
    m_value[5] = (float)rand() * 0.000030518509f;
    m_fireHandle = -1;
    m_lifetimeMs = rand() * 8000 / 32767;
    return 1;
}

long EXP_PIECE::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    if (head.type == MSG_ENGINE_SET_DATA)
    {
        m_linkId = cursor.PeekWord();
        cursor.SkipWords(1);
        memcpy(m_value, cursor.PeekBytes(), sizeof(m_value));
        cursor.SkipWords(6);

        float scale = cursor.PeekFloat();
        cursor.SkipWords(1);
        float spread = cursor.PeekFloat();

        float cosYaw = (float)cos(m_value[4]);
        float sinYaw = (float)sin(m_value[4]);
        float cosPitch = (float)cos(m_value[3]);
        float sinPitch = (float)sin(m_value[3]);

        m_vx = (rand() * spread * 0.000030518509f + cosPitch * sinYaw) * scale;
        m_vy = (rand() * spread * 0.000030518509f - sinPitch) * scale;
        m_vz = (rand() * spread * 0.000030518509f + cosPitch * cosYaw) * scale;

        if (rand() & 1)
        {
            m_fireHandle = m_api->CreateEntityDefault("fire", 40, 0);
            (VAPI_SEND_MESSAGE_OF(m_api))(
                m_api,
                MSG_ENGINE_SET_DATA,
                m_fireHandle,
                0,
                "lfff",
                m_id,
                (double)m_value[0],
                (double)m_value[1],
                (double)m_value[2]);

            if (m_fireHandle != -1)
            {
                GAME_ENTITY *node = (GAME_ENTITY *)m_api->GetEntity(m_fireHandle);

                if (node)
                {
                    node->m_pos.x = 0.05f;
                    node->m_refId = m_id;
                    node->m_pos.y = 0.0f;
                    node->m_pos.z = 0.0f;
                    node->m_dir.x = 0.0f;
                    node->m_dir.y = 1.0f;
                    node->m_dir.z = 0.0f;
                }
            }
        }
    }

    return 1;
}

long EXP_PIECE::Execute(dword delta)
{
    float dt = (float)delta * 0.001f;

    long remainingMs = m_lifetimeMs - (long)delta;
    m_lifetimeMs = remainingMs;

    CVECTOR velocity;
    velocity.x = m_vx;
    velocity.y = m_vy - dt * 0.5f;
    m_vy = velocity.y;
    velocity.z = m_vz;

    float speed = (float)sqrt(velocity.z * velocity.z + velocity.y * velocity.y + velocity.x * velocity.x);
    float halfSpeed = speed * 0.5f;

    if (halfSpeed < 0.02f && remainingMs > -1000000)
        m_lifetimeMs = -1000000;

    float angleStep = halfSpeed * dt;

    CVECTOR oldPos;
    oldPos.x = m_value[0];
    oldPos.y = m_value[1];
    oldPos.z = m_value[2];

    m_value[3] += angleStep;
    m_value[4] += angleStep + angleStep;
    m_value[5] += angleStep * 4.0f;

    CVECTOR pos = oldPos + velocity * dt;

    dword info[2];
    info[0] = m_linkId;
    info[1] = -1;

    float probe;
    float out[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float frac = m_service->TraceModel((dword)oldPos.v, (dword)pos.v, (dword)&probe, (dword)&probe, (dword)&probe,
                                       (dword)out, 0x18, (dword)info);
    float fraction = frac;

    if (frac <= 1.0f)
    {
        pos = oldPos + (pos - oldPos) * fraction;

        float factor = 0.6f / speed;
        if (speed < 0.6f)
            factor = 0.8f;

        if (speed > 1.0f)
        {
            dword fireHandle = (dword)(VAPI_SEND_EVENT_FOR_REPLY_OF(m_api))(
                m_api, MSG_ENGINE_SET_DATA, 0, 0, "lfff", (long)out[3],
                (double)(oldPos.x + (pos.x - oldPos.x) * fraction), (double)(oldPos.y + (pos.y - oldPos.y) * fraction),
                (double)(oldPos.z + (pos.z - oldPos.z) * fraction));
            m_api->CreateEntity_By_LogicName("fire", 40, fireHandle);
        }

        CVECTOR normal;
        normal.x = out[0];
        normal.y = out[1];
        normal.z = out[2];

        velocity = velocity * factor;

        float dot = normal.x * velocity.x + normal.y * velocity.y + normal.z * velocity.z;
        velocity = velocity - normal * (dot * 2.0f);

        m_vx = velocity.x;
        m_vy = velocity.y;
        m_vz = velocity.z;

        pos += velocity * 0.01f;
    }

    if (pos.y < 0.0f || m_lifetimeMs < -1004000)
    {
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, (word)m_id, 0);
        dword fountainHandle = (dword)(VAPI_SEND_EVENT_FOR_REPLY_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, 0, 0, "ff",
                                                                            (double)m_value[0], (double)m_value[2]);
        m_api->CreateEntity_By_LogicName("fountain", 40, fountainHandle);
    }

    if (pos.y < 0.0f || m_lifetimeMs < 0)
    {
        if (m_fireHandle != -1)
        {
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_fireHandle, 0, "lfff", -1, (double)m_value[0],
                                          (double)m_value[1], (double)m_value[2]);
            m_fireHandle = -1;
        }
    }

    m_value[0] = pos.x;
    m_value[1] = pos.y;
    m_value[2] = pos.z;
    return 1;
}
