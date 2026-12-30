#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "CANNON.h"
#include "game_codes.h"
#include "CANNON_data.h"

static const char g_traceCannonFireSingleCannon[] = "CANNON::FireSingleCannon(long idx)";
static const char g_traceCannonFire[] = "CANNON::Fire()";

static inline float NormalizeAngleF(float angle)
{
    int fullCycles;
    if (angle >= 6.283185307179586)
    {
        fullCycles = (int)(angle * 0.15915494309189535);
        angle = (float)(angle - (double)(2 * fullCycles) * 3.141592653589793);
    }
    if (angle < 0.0f)
    {
        fullCycles = (int)-(angle * 0.15915494309189535);
        angle = (float)((double)(2 * fullCycles) * 3.141592653589793 + angle + 6.283185307179586);
    }
    return angle;
}

static inline float BearingRaw(float toX, float toZ, float fromX, float fromZ)
{
    float xShift = toX - fromX;
    float zShift = toZ - fromZ;
    if (xShift == 0.0f)
        return 0.0f;
    float slope = zShift / xShift;
    float direction;
    if (toX > fromX)
        direction = (float)(1.5707963267948966 - atan(slope));
    else
        direction = (float)(4.71238898038469 - atan(slope));
    return (float)(direction - 3.141592653589793);
}

void CANNON::FireSingleCannon(long idx)
{
    try
    {
        if (idx < 0 || idx >= 128)
            return;
        if (!m_guns[idx].m_active)
            return;

        CVECTOR muzzlePoint = m_guns[idx].m_localPosition;
        CVECTOR shotPosition;
        shotPosition.x = muzzlePoint.x * m_matrix.m[0] + muzzlePoint.y * m_matrix.m[4] + muzzlePoint.z * m_matrix.m[8]
                         + m_matrix.m[12];
        shotPosition.y = muzzlePoint.x * m_matrix.m[1] + muzzlePoint.y * m_matrix.m[5] + muzzlePoint.z * m_matrix.m[9]
                         + m_matrix.m[13];
        shotPosition.z = muzzlePoint.x * m_matrix.m[2] + muzzlePoint.y * m_matrix.m[6] + muzzlePoint.z * m_matrix.m[10]
                         + m_matrix.m[14];

        CVECTOR axesRotation;
        axesRotation.x = m_angles.x + m_guns[idx].m_localRotation.x;
        axesRotation.y = m_guns[idx].m_localRotation.y + m_angles.y;
        axesRotation.z = m_angles.z + m_guns[idx].m_localRotation.z;

        CVECTOR gunAim = m_borts[m_guns[idx].m_bort].aim;
        float maximumRange = m_fireRangeMod * m_borts[m_guns[idx].m_bort].m_fireRange;
        float rangeVariance = 0.05f;
        float barrelDistance = (float)sqrt((shotPosition.z - gunAim.z) * (shotPosition.z - gunAim.z)
                                           + (shotPosition.x - gunAim.x) * (shotPosition.x - gunAim.x));
        if (barrelDistance <= 0.0f)
            return;

        float fireArc;
        if (!m_manualAim)
        {
            float targetHeight = m_borts[m_guns[idx].m_bort].aim.y;
            float aimSlope = (targetHeight - shotPosition.y) / barrelDistance;
            float trajectoryCoef = barrelDistance * 4.9050002f / (maximumRange * maximumRange);
            fireArc = 1.0f - (trajectoryCoef + aimSlope) * trajectoryCoef * 4.0f;
            if (fireArc < 0.0f)
                return;
            fireArc = (float)atan((1.0f - (float)sqrt(fireArc)) / (trajectoryCoef + trajectoryCoef));
        }
        else
        {
            fireArc = m_borts[m_guns[idx].m_bort].m_pitch;
            if (!CheckAngleX(m_guns[idx].m_bort, m_borts[m_guns[idx].m_bort].m_pitch))
                return;
            fireArc = -fireArc;
        }

        float spreadYaw = m_borts[m_guns[idx].m_bort].m_yaw;
        float spreadMultiplier = m_accuracyFactor * 0.62f - 0.44f;
        float falloffMultiplier;
        if (barrelDistance <= 0.8f)
        {
            falloffMultiplier = barrelDistance * 0.12500003f + 1.0f;
        }
        else
        {
            falloffMultiplier = 1.0f - (barrelDistance - 0.8f) * 0.099009901f;
            if (falloffMultiplier < 0.0f)
                falloffMultiplier = 0.0f;
        }
        spreadMultiplier *= falloffMultiplier;
        switch (m_guns[idx].m_bort)
        {
            case 1:
                spreadYaw -= spreadMultiplier * m_guns[idx].m_localPosition.z;
                break;
            case 2:
                spreadYaw += spreadMultiplier * m_guns[idx].m_localPosition.x;
                break;
            case 3:
                spreadYaw += spreadMultiplier * m_guns[idx].m_localPosition.z;
                break;
        }

        float projectilePitch = ((float)(rand() + rand() - 0x8000) * 1.5258789e-5f)
                                    * m_borts[m_guns[idx].m_bort].m_dispersion * (1.1f - m_accuracyFactor)
                                + fireArc;
        float shellHeading = ((float)(rand() + rand() - 0x8000) * 1.5258789e-5f)
                                 * m_borts[m_guns[idx].m_bort].m_dispersion * (1.1f - m_accuracyFactor)
                             + spreadYaw;
        float localRoll = 0.0f;

        int cannonBall = (int)m_api->CreateEntityDefault("ballistic", 33, 0);
        maximumRange *= ((float)(rand() + rand() - 0x8000) * 1.5258789e-5f) * rangeVariance + 1.0f;
        m_api->Send_Message(MSG_ENGINE_SET_DATA, cannonBall, m_id, "l_fff_ff_ff", m_linkId, shotPosition.x,
                            shotPosition.y, shotPosition.z, projectilePitch, shellHeading, maximumRange,
                            m_borts[m_guns[idx].m_bort].m_damage);

        int smokeId = (int)m_api->CreateEntityDefault("canclouds", 40, 0);
        m_api->Send_Message(MSG_ENGINE_SET_DATA, smokeId, 0, "ffffff", shotPosition.x, shotPosition.y, shotPosition.z,
                            axesRotation.x, shellHeading, localRoll);

        AddLight(shotPosition.x, shotPosition.y, shotPosition.z, (float)(sinf(axesRotation.y) * cosf(axesRotation.x)),
                 (float)sinf(axesRotation.x), (float)(cosf(axesRotation.y) * cosf(axesRotation.x)),
                 m_guns[idx].m_localRotation.y);

        m_soundService->PlaySoundByName("sfire", (dword)&shotPosition, 0);
        if (m_manualAim)
            m_api->Send_Message(MSG_SHIP_SET_STORM, m_ship->m_profile.m_nodeHandle, m_id, "ff", 0.3f, 0.02f);

        m_guns[idx].m_active = 0;
        m_borts[m_guns[idx].m_bort].m_reloadTimer =
            (int)(((float)m_borts[m_guns[idx].m_bort].m_reloadTime - m_reloadReduction)
                      / (float)m_borts[m_guns[idx].m_bort].m_gunCount
                  + (float)m_borts[m_guns[idx].m_bort].m_reloadTimer);
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonFireSingleCannon);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonFireSingleCannon);
        throw;
    }
}

void CANNON::Fire()
{
    int bort;
    char buffer[256];
    try
    {
        dword traceOut[2];
        int didFire;
        int shells;
        CANNON_ENTITY *cameraObj;
        CANNON_ENTITY *targetEntity;
        CANNON_ENTITY *sourceEntity;
        float shotAngle;
        int index;
        int myNation;
        int iterIdx;
        {
            int friendlyObjectId;
            PLAYER *allyVessel;
            dword aimMessage;
            int targetNation;
            byte bufferHitA[16];
            dword filterList[8];
            float zDisplacement;
            int targetSide;
            float targetSpan;
            int shipId;
            PLAYER *ship;
            PLAYER *struckObject;
            CANNON_ENTITY *eventUnit;
            int shipIdentifier;
            CVECTOR fortShotOrigin;
            float rawBearingAngle;
            PLAYER *targetShipData;
            float yaw;
            float radius;
            int filterSize;
            CVECTOR shipSource;
            float dx;
            CVECTOR targetEnd;
            float fortDistance;
            CANNON_ENTITY *manualEntity;
            CANNON_ENTITY *fortTargetPlane;
            dword manualSignal;
            dword fortMessage;
            CANNON_ENTITY *target;
            char surfaceNormal[12];

            if (m_planeId > 0 && m_ship->m_profile.m_isPlayer != PLAYER_KIND_HUMAN)
            {
                traceOut[1] = (dword)m_api->Send_Message(MSG_PLANE_GET_RECORD, m_planeId, m_id, "l",
                                                         m_ship->m_profile.m_nodeHandle);
                if (!traceOut[1] || (((CANNON_HIT_RECORD *)traceOut[1])->m_flags & 6))
                    return;
            }

            didFire = 0;
            shells = (int)m_ship->GetItemCount(m_ship->m_ship.m_ammoName);
            cameraObj = (CANNON_ENTITY *)m_api->GetEntity(m_cameraId);
            if (!cameraObj)
                return;

            if (!m_manualAim)
            {
                GetMaximumDistance();
                sourceEntity = (CANNON_ENTITY *)m_api->GetEntity((dword)m_ship->m_profile.m_nodeHandle);
                if (!sourceEntity)
                    return;
                for (index = 0; index < m_targetCount; ++index)
                {
                    if (m_ship->m_profile.m_nodeHandle == m_targets[index].id)
                        continue;
                    targetEntity = (CANNON_ENTITY *)m_api->GetEntity(m_targets[index].id);
                    if (!targetEntity)
                        continue;
                    if (targetEntity->m_flags & 8)
                        continue;
                    if (!isEnemy(m_targets[index].id))
                        continue;

                    dx = targetEntity->m_posX - sourceEntity->m_posX;
                    zDisplacement = targetEntity->m_posZ - sourceEntity->m_posZ;
                    targetSpan = zDisplacement * zDisplacement + dx * dx;

                    shotAngle = NormalizeAngleF(sourceEntity->m_yaw
                                                - BearingRaw(sourceEntity->m_posX, sourceEntity->m_posZ,
                                                             targetEntity->m_posX, targetEntity->m_posZ));
                    bort = GetBortFromAngleForShip(shotAngle);
                    if (bort < 0)
                        continue;
                    if (GetMaximumDistance(bort) < targetSpan)
                        continue;

                    if (m_gunReadyTimer <= 0 && !didFire && m_ship->m_profile.m_isPlayer == PLAYER_KIND_HUMAN
                        && m_borts[bort].m_reloadTimer > 0 && !m_soundService->IsSoundPlaying("gnr"))
                    {
                        m_gunReadyTimer = 4000;
                        m_soundService->PlaySoundByName("gnr", 0, 0);
                    }

                    if (m_borts[bort].m_reloadTimer > 0 && shells != 0)
                        continue;

                    shipSource.x = sourceEntity->m_posX;
                    shipSource.y = sourceEntity->m_posY;
                    shipSource.z = sourceEntity->m_posZ;
                    targetEnd.x = targetEntity->m_posX;
                    targetEnd.y = targetEntity->m_posY;
                    targetEnd.z = targetEntity->m_posZ;

                    filterSize = 0;
                    filterList[filterSize] = m_api->FindResourceHandle("model", 0);
                    if (filterList[filterSize] != -1)
                        ++filterSize;
                    filterList[filterSize] = m_api->FindResourceHandle("fort", 0);
                    if (filterList[filterSize] != -1)
                        ++filterSize;
                    filterList[filterSize] = m_api->FindResourceHandle("island", 0);
                    if (filterList[filterSize] != -1)
                        ++filterSize;
                    filterList[filterSize++] = -1;
                    filterList[filterSize++] = (dword)m_ship->m_profile.m_nodeHandle;
                    filterList[filterSize++] = -1;

                    struckObject = 0;
                    if (m_renderService->TraceModel((dword)&shipSource.x, (dword)&targetEnd.x, (dword)traceOut,
                                                    (dword)bufferHitA, (dword)bufferHitA, (dword)surfaceNormal, 24,
                                                    (dword)filterList)
                        <= 1.0f)
                    {
                        struckObject = ((CANNON_ENTITY *)m_api->GetEntity(traceOut[0]))->m_ship;
                        if (struckObject && isEnemy(struckObject->m_profile.m_nodeHandle))
                        {
                            if (targetSpan <= m_borts[bort].m_targetDistance)
                            {
                                m_borts[bort].m_targetDistance = targetSpan;
                                m_borts[bort].aim.x = targetEntity->m_posX;
                                m_borts[bort].aim.y = targetEntity->m_maxY * 0.2f + (m_usingKnippels ? 0.2f : 0.0f)
                                                      + targetEntity->m_posY;
                                m_borts[bort].aim.z = targetEntity->m_posZ;
                                while (m_borts[bort].aim.y > 0.0f && !isCanFire(bort, &shipSource, &m_borts[bort].aim))
                                    m_borts[bort].aim.y -= 0.02f;
                                if (m_borts[bort].aim.y < 0.0f)
                                    m_borts[bort].aim.y = 0.0f;

                                m_borts[bort].m_yaw =
                                    NormalizeAngleF(BearingRaw(sourceEntity->m_posX, sourceEntity->m_posZ,
                                                               targetEntity->m_posX, targetEntity->m_posZ));
                                for (iterIdx = 0; iterIdx < m_cannonCount; ++iterIdx)
                                {
                                    if (m_guns[iterIdx].m_bort == bort)
                                    {
                                        didFire = 1;
                                        m_guns[iterIdx].m_firing = 1;
                                        m_guns[iterIdx].m_timer = rand() % m_fireDelayMax;
                                    }
                                }
                                aimMessage = (dword)m_api->Send_Event_For_Reply(MSG_PLANE_SHIP_ORDER,
                                                                                m_ship->m_profile.m_nodeHandle, 0, "ll",
                                                                                SHIP_ORDER_ATTACK, m_targets[index].id);
                                eventUnit = (CANNON_ENTITY *)m_api->GetEntity((dword)m_planeId);
                                if (eventUnit)
                                    eventUnit->ProcessMessage((LPBYTE)aimMessage);
                            }
                        }
                    }
                }

                if (m_fortShots)
                {
                    targetEntity = (CANNON_ENTITY *)m_api->GetEntity((dword)m_fortCannonId);
                    if (targetEntity && isEnemy((long)m_fortId))
                    {
                        for (iterIdx = 0; iterIdx < m_fortShotCount; ++iterIdx)
                        {
                            if (m_fortShots[iterIdx].m_health <= 0.0f)
                                continue;
                            dx = m_fortShots[iterIdx].pos.x - sourceEntity->m_posX;
                            zDisplacement = m_fortShots[iterIdx].pos.z - sourceEntity->m_posZ;
                            fortDistance = zDisplacement * zDisplacement + dx * dx;
                            shotAngle =
                                NormalizeAngleF(sourceEntity->m_yaw
                                                - BearingRaw(sourceEntity->m_posX, sourceEntity->m_posZ,
                                                             m_fortShots[iterIdx].pos.x, m_fortShots[iterIdx].pos.z));
                            bort = GetBortFromAngleForShip(shotAngle);
                            if (bort < 0)
                                continue;
                            if (m_borts[bort].m_targetDistance < fortDistance || m_borts[bort].m_reloadTimer > 0)
                                continue;
                            if (GetMaximumDistance(bort) < fortDistance)
                                continue;
                            fortShotOrigin.x = sourceEntity->m_posX;
                            fortShotOrigin.y = sourceEntity->m_posY;
                            fortShotOrigin.z = sourceEntity->m_posZ;
                            if (!isCanFire(bort, &fortShotOrigin, &m_fortShots[iterIdx].pos))
                                continue;
                            m_borts[bort].m_targetDistance = fortDistance;
                            m_borts[bort].aim = m_fortShots[iterIdx].pos;
                            m_borts[bort].aim.y += 0.05f;
                            m_borts[bort].m_yaw =
                                NormalizeAngleF(BearingRaw(sourceEntity->m_posX, sourceEntity->m_posZ,
                                                           m_fortShots[iterIdx].pos.x, m_fortShots[iterIdx].pos.z));
                            didFire = 1;
                            for (index = 0; index < m_cannonCount; ++index)
                            {
                                if (m_guns[index].m_bort == bort)
                                {
                                    m_guns[index].m_firing = 1;
                                    m_guns[index].m_timer = rand() % m_fireDelayMax;
                                }
                            }
                            fortMessage =
                                (dword)m_api->Send_Event_For_Reply(MSG_PLANE_SHIP_ORDER, m_ship->m_profile.m_nodeHandle,
                                                                   0, "ll", SHIP_ORDER_ATTACK, m_fortCannonId);
                            fortTargetPlane = (CANNON_ENTITY *)m_api->GetEntity((dword)m_planeId);
                            if (fortTargetPlane)
                                fortTargetPlane->ProcessMessage((LPBYTE)fortMessage);
                        }
                    }
                }
            }

            if (m_ship->m_profile.m_isPlayer == PLAYER_KIND_HUMAN && !didFire && m_manualAim)
            {
                rawBearingAngle = BearingRaw(m_aimPointX, m_aimPointZ, m_matrix.m[12], m_matrix.m[14]);
                yaw = NormalizeAngleF(cameraObj->m_axisY - m_angles.y);
                bort = GetBortFromAngle(yaw);
                if (m_gunReadyTimer <= 0 && bort >= 0 && m_borts[bort].m_reloadTimer > 0
                    && !m_soundService->IsSoundPlaying("gnr"))
                {
                    m_gunReadyTimer = 4000;
                    m_soundService->PlaySoundByName("gnr", 0, 0);
                }
                if (bort >= 0)
                {
                    if (m_borts[bort].m_reloadTimer <= 0 || shells == 0)
                    {
                        radius = (float)(sqrt(GetMaximumDistance()) * 0.5);
                        m_borts[bort].aim.x =
                            (float)(cos(1.5707963267948966 - cameraObj->m_axisY) * radius + m_matrix.m[12]);
                        m_borts[bort].aim.y = 0.1f;
                        m_borts[bort].aim.z =
                            (float)(sin(1.5707963267948966 - cameraObj->m_axisY) * radius + m_matrix.m[14]);
                        m_borts[bort].m_pitch = NormalizeAngleF(cameraObj->m_axisX);
                        if (m_manualAim)
                            m_borts[bort].m_yaw = NormalizeAngleF(rawBearingAngle + 3.141592653589793);
                        else
                            m_borts[bort].m_yaw = NormalizeAngleF(cameraObj->m_axisY);
                        m_borts[bort].m_roll = NormalizeAngleF(cameraObj->m_axisZ);
                        for (index = 0; index < m_cannonCount; ++index)
                        {
                            if (m_guns[index].m_bort == bort)
                            {
                                didFire = 1;
                                m_guns[index].m_firing = 1;
                                m_guns[index].m_timer = rand() % m_fireDelayMax;
                            }
                        }
                        if (m_aimTargetId >= 0)
                        {
                            target = (CANNON_ENTITY *)m_api->GetEntity((dword)m_aimTargetId);
                            if (target)
                            {
                                targetShipData = target->m_ship;
                                if (m_teamFlags && targetShipData)
                                {
                                    targetNation = targetShipData->m_profile.m_nation;
                                    m_teamFlags[targetNation] = MARQUE_HOSTILE;
                                }
                                myNation = m_ship->m_profile.m_nation;
                                if (myNation != NATION_PIRATE)
                                {
                                    targetSide = targetShipData->m_profile.m_nation;
                                    if (targetSide == myNation)
                                    {
                                        shipIdentifier = targetShipData->m_profile.m_nodeHandle;
                                        if (!isFriend((long)shipIdentifier))
                                        {
                                            sprintf(buffer, "FlagShip_%s",
                                                    m_world.m_nations[targetShipData->m_profile.m_nation].m_name);
                                            VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_CORE_LOAD_ACTION, 5, 0,
                                                                             "s", strlen(buffer) + 1, buffer);
                                            ship = m_ship;
                                            ship->m_profile.m_nation = NATION_PIRATE;
                                            shipId = ship->m_profile.m_nodeHandle;
                                            if (shipId >= 0)
                                                VAPI_SEND_MESSAGE_OF(m_dispatch2)(m_dispatch2, MSG_SHIP_UPDATE_SAILS,
                                                                                  shipId, 0, 0);
                                            for (index = 1; index < (int)(sizeof(m_ship->m_children)
                                                                          / sizeof(m_ship->m_children[0]));
                                                 ++index)
                                            {
                                                allyVessel = m_ship->m_children[index];
                                                if (allyVessel)
                                                {
                                                    allyVessel->m_profile.m_nation = NATION_PIRATE;
                                                    friendlyObjectId = allyVessel->m_profile.m_nodeHandle;
                                                    if (friendlyObjectId >= 0)
                                                        VAPI_SEND_MESSAGE_OF(m_dispatch2)(
                                                            m_dispatch2, MSG_SHIP_UPDATE_SAILS, friendlyObjectId, 0, 0);
                                                }
                                            }
                                            m_api->Send_Message(MSG_ENGINE_SET_DATA,
                                                                (int)m_api->FindEntityByName("squad_control", 0), 0, 0);
                                        }
                                    }
                                }
                            }
                            manualSignal =
                                (dword)m_api->Send_Event_For_Reply(MSG_PLANE_SHIP_ORDER, m_ship->m_profile.m_nodeHandle,
                                                                   0, "ll", SHIP_ORDER_ATTACK, m_aimTargetId);
                            manualEntity = (CANNON_ENTITY *)m_api->GetEntity((dword)m_planeId);
                            if (manualEntity)
                                manualEntity->ProcessMessage((LPBYTE)manualSignal);
                        }
                    }
                }
            }
        }
        CalculateAllSkills();
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonFire);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonFire);
        throw;
    }
}
