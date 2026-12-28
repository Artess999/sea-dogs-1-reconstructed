#include <windows.h>
#include "engine_views.h"
#include "cvector.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "FORT_CANNON.h"
#include "coordinator.h"
#include "message_cursor.h"

extern char g_defaultStrings[28];

static char g_strCoordinatorClass[12] = "coordinator";
static char g_strCoordinatorType[12] = "coordinator";
static char g_strCannoball[10] = "cannoball";
static char g_strExplosionX[12] = "explosion_x";
static char g_strExplosionX_2[12] = "explosion_x";
static char g_strIsland[7] = "island";
static char g_strBallistic[10] = "ballistic";
static char g_strFormatL[4] = "l";
static char g_strFormatBallistic[13] = "l_fff_ff_f_f";
static char g_strCanClouds[10] = "canclouds";
static char g_strFormatFfffff[7] = "ffffff";
static char g_strFgun[5] = "fgun";
static char g_messageTerminal[17] = "message_terminal";
static char g_strFormatS[2] = "s";
static char g_strFormatFffff[6] = "fffff";
static char g_strFboom[6] = "fboom";
static char g_fortcannonDestroyed[21] = "fortcannon_destroyed";
static char g_strFormatS_2[2] = "s";
static char g_fortExp1000[14] = "fort_exp_1000";
static char g_strFormatS_3[2] = "s";
static char g_strFormatS_4[2] = "s";
static char g_strFormatFffff_2[6] = "fffff";
static char g_strKillboom[9] = "killboom";
static char g_fortDestroyed[15] = "fort_destroyed";
static char g_strFormatS_5[2] = "s";
static char g_fortExp20000[15] = "fort_exp_20000";
static char g_strFormatS_6[2] = "s";

float g_aimCos = (float)cos(0.6f);

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new FORT_CANNON;
}

FORT_CANNON::FORT_CANNON()
{
    m_worldFort = 0;
    m_destroyed = 0;
    m_path = 0;
}

FORT_CANNON::~FORT_CANNON()
{
    delete m_path;
}

BOOL FORT_CANNON::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderService)
        return 0;

    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    for (int gunIndex = 0; gunIndex < 4; ++gunIndex)
        m_guns[gunIndex].m_service = m_renderService;

    m_flags = 0x11;

    dword coordId = m_api->FindEntityByName(g_strCoordinatorType, g_strCoordinatorClass);
    GAME_ENTITY *coord = 0;
    if ((int)coordId >= 0)
        coord = (GAME_ENTITY *)m_api->GetEntity(coordId);
    if (coord)
        m_halfGravity = ((COORDINATOR *)coord)->GetFloat(5) * 0.5f;
    else
        m_halfGravity = 4.9f;

    m_started = 0;
    m_shotCount = 0;
    strcpy(m_name, g_strCannoball);
    m_api->SetEvent(1, m_id, 1, 15, 4);
    m_api->SetEvent(1, m_id, 2, 15, 4);

    for (int targetIndex = 0; targetIndex < 256; ++targetIndex)
    {
        m_targets[targetIndex].id = -1;
        m_targets[targetIndex].entity = 0;
    }

    m_targetCount = 0;
    int gunInfoCount = m_api->GetEntityCount();
    for (int gunInfoIndex = 0; gunInfoIndex < gunInfoCount; ++gunInfoIndex)
    {
        FORT_CANNON_GUN_INFO *info = (FORT_CANNON_GUN_INFO *)m_api->GetEntityByIndex(gunInfoIndex);
        if (info && (info->flags & 4))
            AddTarget(info->id);
    }

    m_shotInterval = 16000;
    if (m_owner)
    {
        m_shotInterval = (int)((1.0 - (double)m_owner->GetSkill(4) * 0.05555555555555555) * (double)m_shotInterval);
    }
    if (m_shotInterval < 5000)
        m_shotInterval = 5000;
    m_shotSpread = (int)(m_shotInterval * 0.2f);

    m_startEventSent = 0;
    m_explosionId = (long)m_api->FindEntityByName(g_strExplosionX, 0);
    if (m_explosionId == -1)
        m_explosionId = (long)m_api->CreateEntityDefault(g_strExplosionX_2, 45, 0);

    ENGINE_CONFIG *game = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (!game)
        return 0;

    m_path = new LOCALIZED_PATH(&g_defaultStrings[8], &g_defaultStrings[4], game->language);
    return m_path != 0;
}

long FORT_CANNON::Execute(dword delta)
{
    if (m_destroyed)
        return 0;
    if (!m_started)
    {
        m_started = 1;
        return 0;
    }

    for (int gunIndex = 0; gunIndex < 4; ++gunIndex)
        m_guns[gunIndex].Update(delta);

    if (!m_startEventSent && m_owner)
    {
        m_api->Send_Message(7906, m_linkId, m_id, 0);
        m_startEventSent = 1;
        m_owner->m_ship.m_hullRatio = 1.0f;
    }

    for (int shotIndex = 0; shotIndex < m_shotCount; ++shotIndex)
    {
        m_shots[shotIndex].m_timer -= (int)delta;
        if (m_shots[shotIndex].m_timer <= 0)
        {
            m_shots[shotIndex].m_timer = 0;
            float pos[3];
            if (SelectTarget(shotIndex, pos))
                FireShot(shotIndex, pos);
        }
    }
    return 0;
}

long FORT_CANNON::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_CURSOR_PTR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};
    switch ((int)head.type)
    {
        case 0x0E:
        {
            cursor.words += 2;
            CVECTOR pos = *cursor.vecs++;
            dword extra = *cursor.words++;
            CVECTOR angles = *cursor.vecs;
            if (!m_owner)
                m_destroyed = 1;
            SpawnShot(pos, angles, extra);
            m_falloffScale = 13.5f;
            if (m_owner)
            {
                m_falloffScale = 13.5f;
                return 1;
            }
            break;
        }
        case 0x15:
        {
            switch ((int)head.command)
            {
                case 1:
                    AddTarget(cursor.words[1]);
                    return 1;
                case 2:
                {
                    int targetCount = m_targetCount;
                    dword id = cursor.words[1];
                    if (targetCount > 0)
                    {
                        for (int targetIndex = 0; targetIndex < targetCount; ++targetIndex)
                        {
                            if (id == m_targets[targetIndex].id)
                            {
                                int lastTarget = targetCount - 1;
                                m_targets[targetIndex] = m_targets[lastTarget];
                                if (targetIndex == lastTarget)
                                    m_targets[targetIndex].id = -1;
                                --m_targetCount;
                                break;
                            }
                        }
                    }
                    return 1;
                }
                default:
                    break;
            }
            break;
        }
        case 0x200:
        {
            float damage = *cursor.floats;
            cursor.words += 2;
            CVECTOR pos = *cursor.vecs++;
            dword targetId = cursor.words[0];
            dword sourceId = cursor.words[1];
            ENGINE_CONFIG *game = (ENGINE_CONFIG *)m_api->GetGameConfig();
            if (game)
            {
                if (game->languageMask & 4)
                    damage = damage + damage;
                else if (game->languageMask & 8)
                    damage = damage * 1.5f;
            }
            ApplyDamage(damage, pos, sourceId, targetId);
            return 1;
        }
        case 0x7D3:
            m_started = 1;
            break;
        case 0x3000:
            DistributeShots();
            return 1;
        case 0x3001:
        {
            if (m_owner)
                memset(m_owner->m_shotHealthBits, 0, sizeof(m_owner->m_shotHealthBits));
            for (int shotIndex = 0; shotIndex < 128; ++shotIndex)
                m_shots[shotIndex].m_health = 1.0f;
            return 1;
        }
        case 0xCA00:
        {
            **reinterpret_cast<FORT_CANNON_SHOT ***>(cursor.pointers) = &m_shots[0];
            return m_shotCount;
        }
        case 0xCACC:
        {
            GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity(head.command);
            if (entity)
            {
                PLAYER *otherFort = entity->m_owner;
                PLAYER *ownFort = m_owner;
                if (!otherFort || !ownFort)
                    return 0;
                int ownFortIndex = ownFort->m_profile.m_nation;
                if (ownFortIndex != -1 && otherFort->m_profile.m_nation != ownFortIndex)
                    return 0;
            }
            break;
        }
        case 0xECEC:
        {
            if (!m_api->GetEntity(head.command))
                break;
            if (!m_owner)
                break;
            for (int shotIndex = 0; shotIndex < m_shotCount; ++shotIndex)
            {
                m_shots[shotIndex].m_timer = m_shotInterval;
                m_shots[shotIndex].m_health = 1.0f;
            }
            m_api->Send_Message(7906, m_linkId, m_id, 0);
            break;
        }
        default:
            break;
    }
    return 1;
}

dword FORT_CANNON::AddTarget(dword id)
{
    if (m_targetCount >= 256)
        return 0;
    if (id == m_id)
        return 0;

    GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity(id);
    if (!entity)
        return 0;

    for (int targetIndex = 0; targetIndex < m_targetCount; ++targetIndex)
    {
        if (m_targets[targetIndex].id == id)
            return 1;
    }

    m_targets[m_targetCount].id = id;
    m_targets[m_targetCount].entity = entity;
    ++m_targetCount;
    return 1;
}

void FORT_CANNON::DistributeShots()
{
    PLAYER *fortData = m_owner;
    if (fortData)
    {
        int zeroTargets = 0;
        for (int targetIndex = 0; targetIndex < 16; ++targetIndex)
        {
            if (fortData->m_rig.m_targets[targetIndex] == 0)
                ++zeroTargets;
        }

        int shots = (m_shotCount * zeroTargets) >> 4;
        while (1)
        {
            if (!shots)
                break;
            char any = 0;
            int shotIndex = 0;
            if (m_shotCount <= 0)
                break;
            while (shotIndex < m_shotCount)
            {
                if (!shots)
                    break;
                char *cell = &fortData->m_shotHealthBits[shotIndex >> 2];
                char bitShift = (char)(2 * (shotIndex & 3));
                char occupied = (char)(((*cell >> bitShift) & 3) != 0);
                any |= occupied;
                if (occupied)
                {
                    if (rand() & 3)
                    {
                        m_shots[shotIndex].m_health = 1.0f;
                        *cell &= ~(3 << bitShift);
                        --shots;
                    }
                }
                ++shotIndex;
            }
            if (!any)
                break;
        }
    }
}

dword FORT_CANNON::SpawnShot(CVECTOR pos, CVECTOR angles, dword extra)
{
    if (m_shotCount >= 128)
        return 0;

    m_shots[m_shotCount].m_timer = 0;
    m_renderService->UpdateEntityTransform(m_id);

    m_shots[m_shotCount].pos.x = m_matrix.m[0] * pos.x + m_matrix.m[4] * pos.y + m_matrix.m[8] * pos.z + m_matrix.m[12];
    m_shots[m_shotCount].pos.y = m_matrix.m[1] * pos.x + m_matrix.m[5] * pos.y + m_matrix.m[9] * pos.z + m_matrix.m[13];
    m_shots[m_shotCount].pos.z =
        m_matrix.m[2] * pos.x + m_matrix.m[6] * pos.y + m_matrix.m[10] * pos.z + m_matrix.m[14];
    m_shots[m_shotCount].m_pitch = m_angles.x + angles.x;
    m_shots[m_shotCount].m_yaw = m_angles.y + angles.y;
    m_shots[m_shotCount].m_roll = m_angles.z + angles.z;
    m_shots[m_shotCount].m_yawSin = (float)sin(m_shots[m_shotCount].m_yaw);
    m_shots[m_shotCount].m_yawCos = (float)cos(m_shots[m_shotCount].m_yaw);

    if (m_owner)
    {
        char bitShift = (char)((m_shotCount & 3) << 1);
        char healthLevel = (char)((~(m_owner->m_shotHealthBits[m_shotCount >> 2] >> bitShift)) & 3);
        m_shots[m_shotCount].m_health = (float)healthLevel * 0.33333334f;
        m_owner->m_lastShotIndex = m_shotCount;
    }
    else
    {
        m_shots[m_shotCount].m_health = 0.0f;
    }

    CVECTOR rayStart = m_shots[m_shotCount].pos;

    dword targetPair[2];
    targetPair[0] = (dword)m_api->FindEntityByName(g_strIsland, 0);
    targetPair[1] = -1;

    CVECTOR rayEnd;
    float normal[3];
    float sampleAngle = m_shots[m_shotCount].m_yaw - 0.6f;
    for (int heightIndex = 0; heightIndex < 16; ++heightIndex)
    {
        rayEnd.y = 0.0f;
        rayEnd.x = (float)sin(sampleAngle) * 15.0f + rayStart.x;
        rayEnd.z = (float)cos(sampleAngle) * 15.0f + rayStart.z;
        float hitFraction =
            m_renderService->TraceModel((dword)&rayStart.x, (dword)&rayEnd.x, (dword)&angles.x, (dword)&angles.x,
                                        (dword)&angles.x, (dword)normal, 1, (dword)targetPair);
        if (hitFraction > 1.0f || hitFraction < 0.01f)
            hitFraction = 1.0f;
        m_shots[m_shotCount].m_heights[heightIndex] = hitFraction * 15.0f;
        sampleAngle += 0.080000006f;
    }

    ++m_shotCount;
    return 1;
}

void FORT_CANNON::FireShot(int shotIndex, float *targetPos)
{
    if (m_shots[shotIndex].m_health != 0.0f)
    {
        CVECTOR shotPos = m_shots[shotIndex].pos;
        float dist = (float)sqrt((shotPos.z - targetPos[2]) * (shotPos.z - targetPos[2])
                                 + (shotPos.x - targetPos[0]) * (shotPos.x - targetPos[0]));
        if (dist > 0.0f)
        {
            int kind = 2;
            float speed = (float)(rand() + rand() - 0x8000) * 1.5258789e-5f;
            speed = (speed * 0.1f + 1.0f) * 15.0f;
            float spread = 0.1f;
            if (m_owner)
            {
                float valueFactor = (float)m_owner->GetSkill(3) * 0.11111111f;
                valueFactor = valueFactor * 0.2f + 0.8f;
                speed = valueFactor * speed;
                spread = valueFactor * 0.1f;
            }

            if (dist < 12.0f)
                kind = 0;
            if (dist < 6.0f)
                kind = 3;
            if (dist < 2.0f)
                kind = 1;

            float flightTerm = dist * m_halfGravity / (speed * speed);
            float discriminant = 1.0f - ((targetPos[1] - shotPos.y) / dist + flightTerm) * flightTerm * 4.0f;
            if (discriminant >= 0.0f)
            {
                float yawOffset = (float)atan((1.0f - (float)sqrt(discriminant)) / (flightTerm + flightTerm));
                float pitch = (float)asin(((shotPos.x - targetPos[0]) * m_shots[shotIndex].m_yawCos
                                           - (shotPos.z - targetPos[2]) * m_shots[shotIndex].m_yawSin)
                                          / dist);
                if (pitch > 0.45f)
                    pitch = 0.45f;
                else if (pitch < -0.45f)
                    pitch = -0.45f;
                float aim = m_shots[shotIndex].m_yaw - pitch;

                if (yawOffset < -0.2f)
                {
                    yawOffset = -0.2f;
                    kind = (rand() & 1) == 0 ? 3 : 1;
                }

                CVECTOR jitter;
                jitter.x = (float)(rand() + rand() - 0x8000) * 1.5258789e-5f;
                jitter.x = (jitter.x * spread + 1.0f) * yawOffset;
                jitter.y = (float)(rand() + rand() - 0x8000) * 1.5258789e-5f;
                jitter.y = (jitter.y * spread + 1.0f) * aim;

                dword ballisticId = m_api->CreateEntityDefault(g_strBallistic, -1, 0);
                m_api->Send_Message(0xBABA, ballisticId, m_id, g_strFormatL, kind);
                m_api->Send_Message(0x0E, ballisticId, m_id, g_strFormatBallistic, m_linkId, shotPos.x, shotPos.y,
                                    shotPos.z, jitter.x, jitter.y, speed, m_falloffScale);
                m_shots[shotIndex].m_timer =
                    m_shotInterval
                    - (int)((float)(rand() * m_shotSpread) * 3.0518509e-5f + (float)m_shotSpread * -0.5f);

                dword cloudId = m_api->CreateEntityDefault(g_strCanClouds, 40, 0);
                m_api->Send_Message(0x0E, cloudId, 0, g_strFormatFfffff, m_shots[shotIndex].pos.x,
                                    m_shots[shotIndex].pos.y, m_shots[shotIndex].pos.z, m_shots[shotIndex].m_pitch,
                                    m_shots[shotIndex].m_yaw, m_shots[shotIndex].m_roll);

                CVECTOR pos = m_shots[shotIndex].pos;
                float sinPitch = (float)sin(m_shots[shotIndex].m_pitch);
                float sinYaw = (float)sin(m_shots[shotIndex].m_yaw);
                float cosPitch = (float)cos(m_shots[shotIndex].m_pitch);
                float cosYaw = (float)cos(m_shots[shotIndex].m_yaw);
                float velocityZ = cosYaw * cosPitch;
                int best = -1;
                int minTimer = 0x7FFFFFFF;
                for (int gunIndex = 0; gunIndex < 4; ++gunIndex)
                {
                    if (m_guns[gunIndex].m_timer < minTimer)
                    {
                        minTimer = m_guns[gunIndex].m_timer;
                        best = gunIndex;
                    }
                }
                if (best >= 0)
                {
                    m_guns[best].Launch(pos.x, pos.y, pos.z, cosPitch * sinYaw, sinPitch, velocityZ);
                }
                pos = m_shots[shotIndex].pos;
                m_soundService->PlaySoundByName(g_strFgun, (dword)&pos, 0);
            }
        }
    }
}

int FORT_CANNON::SelectTarget(int shotIndex, float *outPos)
{
    if (!m_destroyed)
    {
        if (m_shots[shotIndex].m_health != 0.0f)
        {
            if (m_owner)
            {
                if (m_owner->m_profile.m_nation != -1)
                {
                    int candidateCount = 0;
                    int targetIndex = 0;
                    CVECTOR shotPos = m_shots[shotIndex].pos;
                    if (m_targetCount > 0)
                    {
                        FORT_CANNON_TARGET **candidateSlot = m_candidates;
                        do
                        {
                            if (candidateCount >= 256)
                                break;
                            FORT_CANNON_TARGET *target = &m_targets[targetIndex];
                            m_targets[targetIndex].entity = (GAME_ENTITY *)m_api->GetEntity(target->id);
                            if (m_targets[targetIndex].entity)
                            {
                                PLAYER *targetData = m_targets[targetIndex].entity->m_owner;
                                if (targetData)
                                {
                                    if (!m_worldFort && targetData->m_profile.m_isPlayer == 1)
                                        m_worldFort = targetData;
                                    if (targetData->m_stateByte & 2)
                                    {
                                        float dx = m_targets[targetIndex].entity->m_matrix.m30 - shotPos.x;
                                        float dz = m_targets[targetIndex].entity->m_matrix.m32 - shotPos.z;
                                        float distanceSq = dz * dz + dx * dx;
                                        if (distanceSq <= 225.0f && distanceSq != 0.0f)
                                        {
                                            float dot =
                                                (dz * m_shots[shotIndex].m_yawCos + dx * m_shots[shotIndex].m_yawSin)
                                                / sqrt(distanceSq);
                                            if (fabs(dot) >= g_aimCos)
                                            {
                                                target->dist = sqrt(distanceSq);
                                                float angle = (float)acos(dot);
                                                if (dz * m_shots[shotIndex].m_yawSin - dx * m_shots[shotIndex].m_yawCos
                                                    >= 0.0f)
                                                    angle = -angle;
                                                float heightSample = (angle + 0.6f) * 12.499999f;
                                                int heightIndex = (int)heightSample;
                                                float heightFraction = heightSample - heightIndex;
                                                if (heightIndex >= 0 && heightIndex < 16)
                                                {
                                                    float height = m_shots[shotIndex].m_heights[heightIndex];
                                                    if (++heightIndex < 16)
                                                        height = height
                                                                 + (height - m_shots[shotIndex].m_heights[heightIndex])
                                                                       * heightFraction;
                                                    if (height >= m_targets[targetIndex].dist)
                                                    {
                                                        float scoreScale = 1.0f / (1.0f - g_aimCos);
                                                        ++candidateCount;
                                                        *candidateSlot = &m_targets[targetIndex];
                                                        ++candidateSlot;
                                                        m_targets[targetIndex].score =
                                                            scoreScale * (dot - g_aimCos) + 0.5f;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            ++targetIndex;
                        } while (targetIndex < m_targetCount);
                    }
                    if (candidateCount > 0)
                    {
                        int ownFortIndex = m_owner->m_profile.m_nation;
                        int *fortTypes = m_worldFort->m_pointers.m_fortTypes;
                        int kept = 0;
                        for (int candidateIndex = 0; candidateIndex < candidateCount; ++candidateIndex)
                        {
                            FORT_CANNON_TARGET *target = m_candidates[candidateIndex];
                            int targetFortIndex = target->entity->m_owner->m_profile.m_nation;
                            if (targetFortIndex == ownFortIndex
                                || (fortTypes[ownFortIndex] != 2 && targetFortIndex != 1))
                            {
                                FORT_CANNON_TARGET *swapTarget = m_candidates[kept];
                                m_candidates[kept] = target;
                                m_candidates[candidateIndex] = swapTarget;
                                ++kept;
                            }
                        }
                        if (kept < candidateCount)
                        {
                            if (kept == candidateCount - 1)
                            {
                                GAME_ENTITY *targetEntity = m_candidates[kept]->entity;
                                outPos[0] = targetEntity->m_matrix.m30;
                                outPos[1] = targetEntity->m_matrix.m31;
                                outPos[2] = targetEntity->m_matrix.m32;
                                return 1;
                            }
                            if (kept == 0)
                            {
                                float bestDiff = 225.0f;
                                int best = -1;
                                for (int candidateIndex = kept; candidateIndex < candidateCount; ++candidateIndex)
                                {
                                    float diff = fabs(4.0f - m_candidates[candidateIndex]->dist);
                                    if (diff < bestDiff)
                                    {
                                        bestDiff = diff;
                                        best = candidateIndex;
                                    }
                                }
                                if (best >= 0)
                                {
                                    GAME_ENTITY *targetEntity = m_candidates[best]->entity;
                                    outPos[0] = targetEntity->m_matrix.m30;
                                    outPos[1] = targetEntity->m_matrix.m31;
                                    outPos[2] = targetEntity->m_matrix.m32;
                                    return 1;
                                }
                            }
                            else
                            {
                                float minDist = 225.0f;
                                for (int keptIndex = 0; keptIndex < kept; ++keptIndex)
                                {
                                    if (minDist > m_candidates[keptIndex]->dist)
                                        minDist = m_candidates[keptIndex]->dist;
                                }
                                for (int candidateIndex = kept; candidateIndex < candidateCount; ++candidateIndex)
                                {
                                    FORT_CANNON_TARGET *target = m_candidates[candidateIndex];
                                    if (minDist > target->dist)
                                        target->score = target->score * 1.3f;
                                    else
                                        target->score = target->score * 0.8f;
                                    float closest = 225.0f;
                                    GAME_ENTITY *targetEntity = target->entity;
                                    float targetX = targetEntity->m_matrix.m30;
                                    float targetZ = targetEntity->m_matrix.m32;
                                    for (int keptIndex = 0; keptIndex < kept; ++keptIndex)
                                    {
                                        GAME_ENTITY *keptEntity = m_candidates[keptIndex]->entity;
                                        float deltaZ = keptEntity->m_matrix.m32 - targetZ;
                                        float deltaX = keptEntity->m_matrix.m30 - targetX;
                                        float separation = deltaX * deltaX + deltaZ * deltaZ
                                                           - (keptEntity->m_radius + targetEntity->m_radius);
                                        if (separation < closest)
                                            closest = separation;
                                    }
                                    target->score = closest * target->score;
                                    float distanceDelta = 4.0f - target->dist;
                                    target->score = 10.0f / (distanceDelta * distanceDelta + 0.01f) * target->score;
                                }
                                int best = kept;
                                for (int bestCandidateIndex = kept + 1; bestCandidateIndex < candidateCount;
                                     ++bestCandidateIndex)
                                {
                                    if (m_candidates[best]->score < m_candidates[bestCandidateIndex]->score)
                                        best = bestCandidateIndex;
                                }
                                GAME_ENTITY *targetEntity = m_candidates[best]->entity;
                                outPos[0] = targetEntity->m_matrix.m30;
                                outPos[2] = targetEntity->m_matrix.m32;
                                outPos[1] = targetEntity->m_boundsB.y * 0.1f + targetEntity->m_boundsA.y
                                            + targetEntity->m_matrix.m31;
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

void FORT_CANNON::ApplyDamage(float damage, CVECTOR pos, dword sourceId, dword targetId)
{
    if (m_destroyed)
        return;

    dword messageTerminalId = m_api->FindEntityByName(g_messageTerminal, 0);
    const char *expMessage = 0;
    GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity(targetId);
    PLAYER *targetLogic = 0;
    if (entity)
        targetLogic = entity->m_owner;

    float damageTotal = 0.0f;
    float healthTotal = 0.0f;
    for (int shotIndex = 0; shotIndex < m_shotCount; ++shotIndex)
    {
        if (m_shots[shotIndex].m_health != 0.0f)
        {
            float dz = pos.z - m_shots[shotIndex].pos.z;
            float dx = pos.x - m_shots[shotIndex].pos.x;
            float distanceSq = dx * dx + dz * dz;
            float falloff;
            if (distanceSq < 0.25f)
                falloff = (0.25f - distanceSq) * 4.0f;
            else
                falloff = 0.0f;
            float dmg = falloff * (falloff * falloff) * damage;
            float newHealth = m_shots[shotIndex].m_health - dmg;
            m_shots[shotIndex].m_health = newHealth;
            damageTotal += dmg;
            if (newHealth <= 0.0f)
            {
                m_shots[shotIndex].m_health = 0.0f;
                m_api->Send_Message(14, (dword)m_explosionId, 0, g_strFormatS, 12, &m_shots[shotIndex].pos.x);
                float shotYawSin = (float)sin(m_shots[shotIndex].m_yaw);
                float shotYawCos = (float)cos(m_shots[shotIndex].m_yaw);
                m_api->Send_Message(61610, sourceId, m_id, g_strFormatFffff, m_shots[shotIndex].pos.x,
                                    m_shots[shotIndex].pos.y, m_shots[shotIndex].pos.z, shotYawSin, shotYawCos);
                m_soundService->PlaySoundByName(g_strFboom, (dword)&pos.x, 0);

                float sinPitch = (float)sin(m_shots[shotIndex].m_pitch);
                float sinYaw = (float)sin(m_shots[shotIndex].m_yaw);
                float cosPitch = (float)cos(m_shots[shotIndex].m_pitch);
                float cosYaw = (float)cos(m_shots[shotIndex].m_yaw);
                float velocityZ = cosYaw * cosPitch * 0.1f;
                float velocityX = cosPitch * sinYaw * 0.1f;
                float shotX = m_shots[shotIndex].pos.x;
                float shotZ = m_shots[shotIndex].pos.z;
                float launchY = m_shots[shotIndex].pos.y + 0.1f;
                int best = -1;
                int minTimer = 0x7FFFFFFF;
                for (int gunIndex = 0; gunIndex < 4; ++gunIndex)
                {
                    if (m_guns[gunIndex].m_timer < minTimer)
                    {
                        minTimer = m_guns[gunIndex].m_timer;
                        best = gunIndex;
                    }
                }
                if (best >= 0)
                {
                    m_guns[best].Launch(shotX, launchY, shotZ, velocityX, sinPitch, velocityZ);
                }

                if (!expMessage)
                {
                    const char *destroyedKey = m_path->GetKey(g_fortcannonDestroyed);
                    m_api->Send_Message(14, messageTerminalId, 0, g_strFormatS_2, (dword)strlen(destroyedKey) + 1,
                                        (dword)destroyedKey);
                }
                if (targetLogic)
                    targetLogic->UpdateExperience(1000);
                expMessage = m_path->GetKey(g_fortExp1000);
                m_api->Send_Message(14, messageTerminalId, 0, g_strFormatS_3, (dword)strlen(expMessage) + 1,
                                    (dword)expMessage);
            }
            healthTotal += m_shots[shotIndex].m_health;
        }
    }

    if (targetLogic)
        targetLogic->UpdateExperience((int)(damageTotal * 1000.0f));

    if ((float)m_shotCount * 0.3f > healthTotal)
    {
        m_destroyed = 1;
        if (targetLogic)
            targetLogic->UpdateExperience(20000);
        for (int shotIndex = 0; shotIndex < m_shotCount; ++shotIndex)
            m_shots[shotIndex].m_health = 0.0f;
        m_api->Send_Message(513, m_linkId, m_id, 0);
        if (healthTotal > 0.0f)
        {
            if (m_shotCount > 0)
            {
                for (int explosionIndex = 0; explosionIndex < 8; ++explosionIndex)
                {
                    int randomShotIndex = rand() % m_shotCount;
                    m_api->Send_Message(14, (dword)m_explosionId, 0, g_strFormatS_4, 12,
                                        (dword)&m_shots[randomShotIndex].pos.x);
                    float shotYawSin = (float)sin(m_shots[explosionIndex].m_yaw);
                    float shotYawCos = (float)cos(m_shots[explosionIndex].m_yaw);
                    m_api->Send_Message(61610, sourceId, m_id, g_strFormatFffff_2, m_shots[explosionIndex].pos.x,
                                        m_shots[explosionIndex].pos.y, m_shots[explosionIndex].pos.z, shotYawSin,
                                        shotYawCos);
                }
            }
            m_soundService->PlaySoundByName(g_strKillboom, (dword)&pos.x, 0);
        }
        healthTotal = 0.0f;
        const char *destroyedKey = m_path->GetKey(g_fortDestroyed);
        m_api->Send_Message(14, messageTerminalId, 0, g_strFormatS_5, (dword)strlen(destroyedKey) + 1,
                            (dword)destroyedKey);
        const char *expKey = m_path->GetKey(g_fortExp20000);
        m_api->Send_Message(14, messageTerminalId, 0, g_strFormatS_6, (dword)strlen(expKey) + 1, (dword)expKey);
    }

    if (m_owner)
    {
        int shotCount = m_shotCount;
        if (shotCount != 0 && healthTotal > 0.0f)
            m_owner->m_ship.m_hullRatio = (healthTotal - (float)shotCount * 0.3f) / ((float)shotCount * 0.7f);
        else
            m_owner->m_ship.m_hullRatio = 0.0f;
        for (int shotIndex = 0; shotIndex < shotCount; ++shotIndex)
        {
            char *cell = &m_owner->m_shotHealthBits[shotIndex >> 2];
            char bitShift = (char)((shotIndex & 3) << 1);
            int healthLevel = (int)(m_shots[shotIndex].m_health * 3.0f);
            *cell = (char)((*cell & ~(3 << bitShift)) | (((healthLevel ^ 3) & 0xFF) << bitShift));
        }
    }
}
