#include <windows.h>
#include "engine_views.h"
#include "sea_entity.h"
#include "cvector.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "FALL.h"
#include "message_cursor.h"

static inline float Dot(const CVECTOR &left, const CVECTOR &right)
{
    return left.x * right.x + left.y * right.y + left.z * right.z;
}

static inline CVECTOR Cross(const CVECTOR &left, const CVECTOR &right)
{
    return CVECTOR(left.y * right.z - left.z * right.y, left.z * right.x - left.x * right.z,
                   left.x * right.y - left.y * right.x);
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new FALL;
}

FALL::FALL()
{
    m_state = 0;
    m_mass = 1.0f;
    m_velocity = CVECTOR(0.0f, 0.0f, 0.0f);
    m_angularVelocity = CVECTOR(0.0f, 0.0f, 0.0f);
    unk_vec3 = CVECTOR(0.0f, 0.0f, 0.0f);
    m_api = 0;
    m_service = 0;
}

BOOL FALL::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_flags = 0x11;
    CVECTOR zeroVec;
    zeroVec.x = 0.0f;
    zeroVec.y = 0.0f;
    zeroVec.z = 0.0f;
    unk_vec3 = zeroVec;
    return 1;
}

long FALL::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
    if (((MESSAGE_CURSOR *)pData)->head.type == MSG_ENGINE_SET_DATA)
    {
        m_state = cursor.PeekWord();
        cursor.SkipWords(1);
        m_velocity.x = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_velocity.y = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_velocity.z = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_angularVelocity.x = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_angularVelocity.y = cursor.PeekFloat();
        cursor.SkipWords(1);
        m_angularVelocity.z = cursor.PeekFloat();
        m_mass = cursor.PeekFloat(1);
    }
    return 1;
}

long FALL::Execute(dword delta)
{
    if (!m_api || !m_service)
    {
        return 0;
    }

    float dt = (float)delta * 0.001f;

    FALL_SCAN_OUT scanOut;
    scanOut.count = 0;
    scanOut.unk_04 = 0;
    scanOut.unk_08 = 0;
    scanOut.unk_0C = 0;
    dword *idList = (dword *)m_api->BuildChainList(m_id, &scanOut);
    dword ids[FALL_CHAIN_ID_CAPACITY];
    dword chainLength = 0;
    if (idList)
    {
        chainLength = scanOut.count;
        if (chainLength > FALL_CHAIN_ID_CAPACITY)
        {
            chainLength = FALL_CHAIN_ID_CAPACITY;
        }
        if (chainLength)
        {
            memcpy(ids, idList, chainLength * sizeof(dword));
        }
    }
    dword targetId = (chainLength > 1) ? ids[1] : (dword)-1;

    CVECTOR angularStep = dt * m_angularVelocity;

    CVECTOR linearStep = dt * m_velocity;
    CVECTOR step = linearStep;

    if (m_state & 0x100)
    {
        float factor = (float)fabs(m_angularVelocity.z) * 0.1f - 0.03f;
        if (factor < 0.0f)
            factor = 0.0f;
        step.y = linearStep.y * factor;
        if (factor == 0.0f)
            step.y = dt * 0.05f;

        if (m_angularVelocity.z < 0.0f)
            m_angularVelocity.z = m_angularVelocity.z - ((float)pow(1.2f, dt) - 1.0f);
        else
            m_angularVelocity.z = ((float)pow(1.2f, dt) - 1.0f) + m_angularVelocity.z;
    }

    CVECTOR pos = GetPos() + step;
    m_value[0] += step.x;
    m_value[1] += step.y;
    m_value[2] += step.z;
    m_value[3] += angularStep.x;
    m_value[4] += angularStep.y;
    m_value[5] += angularStep.z;

    m_service->UpdateEntityTransform(targetId);
    m_service->UpdateEntityTransform(m_id);

    GAME_ENTITY *obj = (GAME_ENTITY *)m_api->GetEntity(targetId);
    if (!obj)
        return -1;

    SEA *sea = (SEA *)m_api->GetEntity(m_api->FindEntityByName("sea", 0));

    if (!sea || (m_state & 4))
    {
        m_velocity.y = m_velocity.y - dt;
    }
    else
    {
        CVECTOR accel = CVECTOR(0.0f, 0.0f, 0.0f);
        CVECTOR torque = CVECTOR(0.0f, 0.0f, 0.0f);
        CVECTOR samplePoint;

        for (int i = 0; i < 4; ++i)
        {
            samplePoint.x = (float)i * m_boundsB.x * 0.6666667f - m_boundsB.x;

            for (int j = 0; j < 4; ++j)
            {
                samplePoint.z = (float)j * m_boundsB.z * 0.6666667f - m_boundsB.z;

                for (int k = 0; k < 4; ++k)
                {
                    samplePoint.y = (float)k * m_boundsB.y * 0.6666667f - m_boundsB.y;

                    CVECTOR own;
                    own.x = samplePoint.x * m_matrix.m[0] + samplePoint.y * m_matrix.m[4]
                            + samplePoint.z * m_matrix.m[8] + m_matrix.m[12];
                    own.y = samplePoint.y * m_matrix.m[5] + samplePoint.z * m_matrix.m[9]
                            + samplePoint.x * m_matrix.m[1] + m_matrix.m[13];
                    own.z = samplePoint.x * m_matrix.m[2] + samplePoint.y * m_matrix.m[6]
                            + samplePoint.z * m_matrix.m[10] + m_matrix.m[14];

                    CVECTOR other;
                    other.x = samplePoint.y * obj->m_matrix.m[4] + samplePoint.z * obj->m_matrix.m[8]
                              + samplePoint.x * obj->m_matrix.m[0] + obj->m_matrix.m[12];
                    other.y = samplePoint.x * obj->m_matrix.m[1] + samplePoint.y * obj->m_matrix.m[5]
                              + samplePoint.z * obj->m_matrix.m[9] + obj->m_matrix.m[13];
                    other.z = samplePoint.y * obj->m_matrix.m[6] + samplePoint.z * obj->m_matrix.m[10]
                              + samplePoint.x * obj->m_matrix.m[2] + obj->m_matrix.m[14];

                    if (own.y - sea->WaveHeight(own.x, own.z) < 0.0f)
                    {
                        accel.y = 1.0f / m_mass + accel.y;
                        accel -= m_velocity * 3.0f;

                        float extentLength = (float)sqrt(m_boundsB.x * m_boundsB.x + m_boundsB.y * m_boundsB.y
                                                         + m_boundsB.z * m_boundsB.z);
                        torque += Cross(samplePoint,
                                        CVECTOR(m_matrix.m[1] / m_mass, m_matrix.m[5] / m_mass, m_matrix.m[9] / m_mass))
                                  * 10.0f / extentLength;

                        CVECTOR diff = other - own;
                        CVECTOR local;
                        local.x = diff.y * m_matrix.m[1] + diff.z * m_matrix.m[2] + diff.x * m_matrix.m[0];
                        local.y = diff.x * m_matrix.m[4] + diff.y * m_matrix.m[5] + diff.z * m_matrix.m[6];
                        local.z = diff.x * m_matrix.m[8] + diff.y * m_matrix.m[9] + diff.z * m_matrix.m[10];
                        torque += Cross(samplePoint, local) * 30.0f / (~m_boundsB);
                        torque -= m_angularVelocity * 5.0f;
                    }
                    accel.y -= 1.0f;

                    CVECTOR upAxis = CVECTOR(m_matrix.m[1], m_matrix.m[5], m_matrix.m[9]);
                    torque += Cross(samplePoint, -upAxis) * 10.0f
                              / (float)sqrt(m_boundsB.x * m_boundsB.x + m_boundsB.y * m_boundsB.y
                                            + m_boundsB.z * m_boundsB.z);
                }
            }
        }

        accel *= 0.015625f;
        torque *= 0.015625f;
        m_velocity += accel * dt;
        m_angularVelocity += torque * dt;
        m_angularVelocity.y = 0.0f;
    }

    if ((m_state & 2) == 0)
    {
        long targets[FALL_COLLISION_TARGET_COUNT];
        int targetCount = 0;

        targets[targetCount] = m_api->FindResourceHandle("island", 0);
        if (targets[targetCount] != -1)
            targetCount++;
        targets[targetCount] = m_api->FindResourceHandle("fort", 0);
        if (targets[targetCount] != -1)
            targetCount++;
        if (m_state & 1)
        {
            targets[targetCount] = m_api->FindResourceHandle("model", 0);
            if (targets[targetCount] != -1)
            {
                targetCount++;
            }
        }
        targets[targetCount] = -1;

        CVECTOR scanVelocity = GetVel();
        CVECTOR scanExtent = CVECTOR(m_boundsB.x * 8.0f, m_boundsB.y * 8.0f, m_boundsB.z * 8.0f);

        dword scanResult;
        obj->m_flags = obj->m_flags & ~8;
        if (m_service->QueryCollision((dword)&pos, (dword)&scanVelocity, (dword)&scanExtent, (dword)&scanResult,
                                      FALL_COLLISION_TARGET_COUNT, (dword)targets))
        {
            CVECTOR hitPos = pos;
            float bestFrac = 1.0f;
            CVECTOR nextVelocity = m_velocity;
            CVECTOR nextAngularVelocity = m_angularVelocity;

            int groups = (int)m_service->GetFrameCount(obj->m_handle);

            for (int gi = 0; gi < groups; ++gi)
            {
                FALL_POINT *points;
                void *triangleData;
                GeometryGroup *group =
                    (GeometryGroup *)m_service->GetTrack((dword)&points, (dword)&triangleData, obj->m_handle, gi);
                if (!group || !points)
                {
                    continue;
                }

                for (int pi = 0; pi < group->m_vertexCount; ++pi)
                {
                    FALL_POINT *point = points + pi;

                    CVECTOR other;
                    other.x = point->z * obj->m_matrix.m[8] + point->y * obj->m_matrix.m[4]
                              + point->x * obj->m_matrix.m[0] + obj->m_matrix.m[12];
                    other.y = point->z * obj->m_matrix.m[9] + point->y * obj->m_matrix.m[5]
                              + point->x * obj->m_matrix.m[1] + obj->m_matrix.m[13];
                    other.z = point->z * obj->m_matrix.m[10] + point->y * obj->m_matrix.m[6]
                              + point->x * obj->m_matrix.m[2] + obj->m_matrix.m[14];

                    CVECTOR own;
                    own.x =
                        point->z * m_matrix.m[8] + point->y * m_matrix.m[4] + point->x * m_matrix.m[0] + m_matrix.m[12];
                    own.y =
                        point->z * m_matrix.m[9] + point->y * m_matrix.m[5] + point->x * m_matrix.m[1] + m_matrix.m[13];
                    own.z = point->z * m_matrix.m[10] + point->y * m_matrix.m[6] + point->x * m_matrix.m[2]
                            + m_matrix.m[14];

                    CVECTOR hitPoint;
                    CVECTOR normal;
                    dword hitFlag;
                    dword hitParam;

                    float frac = m_service->TraceModel((dword)other.v, (dword)own.v, (dword)&hitPoint, (dword)&hitFlag,
                                                       (dword)&hitParam, (dword)normal.v, 0, (dword)targets);

                    if (frac <= bestFrac)
                    {
                        bestFrac = frac;
                        float hitScale = 1.0f - frac + 0.03f;
                        hitPos = pos + (other - own) * hitScale;

                        CVECTOR incomingVelocity = m_velocity;
                        CVECTOR reflected = incomingVelocity
                                            - (normal + normal)
                                                  * (normal.x * incomingVelocity.x + incomingVelocity.y * normal.y
                                                     + incomingVelocity.z * normal.z);
                        float velocityLength = (float)sqrt(incomingVelocity.x * incomingVelocity.x
                                                           + incomingVelocity.z * incomingVelocity.z
                                                           + incomingVelocity.y * incomingVelocity.y);
                        float velocityDirX = incomingVelocity.x / velocityLength;
                        float velocityDirY = incomingVelocity.y / velocityLength;
                        float velocityDirZ = incomingVelocity.z / velocityLength;
                        float reflectedLength = (float)sqrt(reflected.x * reflected.x + reflected.z * reflected.z
                                                            + reflected.y * reflected.y);
                        float reflectedDirX = reflected.x / reflectedLength;
                        float reflectedDirY = reflected.y / reflectedLength;
                        float reflectedDirZ = reflected.z / reflectedLength;
                        float scale = (reflectedDirX * velocityDirX + reflectedDirZ * velocityDirZ
                                       + reflectedDirY * velocityDirY + 1.0f)
                                      * 0.5f;
                        nextVelocity = reflected * scale;

                        CVECTOR pointVec = CVECTOR(point->x, point->y, point->z);
                        CVECTOR impulse = hitPos - pos;
                        CVECTOR local;
                        local.x = impulse.y * m_matrix.m[1] + impulse.z * m_matrix.m[2] + impulse.x * m_matrix.m[0];
                        local.y = impulse.x * m_matrix.m[4] + impulse.y * m_matrix.m[5] + impulse.z * m_matrix.m[6];
                        local.z = impulse.x * m_matrix.m[8] + impulse.y * m_matrix.m[9] + impulse.z * m_matrix.m[10];
                        float extentLength = (float)sqrt(~m_boundsB);
                        nextAngularVelocity = Cross(pointVec, local) * 30.0f / extentLength;
                    }
                }
            }

            m_angularVelocity = nextAngularVelocity;
            m_velocity = nextVelocity;
            pos = hitPos;
        }
    }

    obj->m_flags = obj->m_flags | 8;
    SetPos(pos);

    if (pos.y < -3.0f)
    {
        dword alphaId = m_api->FindEntityByName("alphablender", 0);
        for (int i = 1; i < (int)chainLength; ++i)
        {
            dword id = ids[i];
            GAME_ENTITY *otherObj = (GAME_ENTITY *)m_api->GetEntity(id);
            if (otherObj)
            {
                (VAPI_SEND_MESSAGE_OF(
                    m_api))(m_api, MSG_ALPHABLENDER_DELETE_ITEM_BY_GEO, alphaId, 0, "l", otherObj->m_handle);
            }
            m_api->DeleteEntity(id);
        }
        (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, (word)m_id, 0);
    }
    return 1;
}
