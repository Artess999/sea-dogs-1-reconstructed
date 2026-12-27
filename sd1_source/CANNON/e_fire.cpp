#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "CANNON.h"
#include "CANNON_data.h"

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

static inline float BearingRaw(float fromZ, float fromX, float toZ, float toX)
{
    float xShift = toX - fromX;
    float zShift = toZ - fromZ;
    if (xShift == 0.0f)
        return 0.0f;
    float slope = zShift / xShift;
    float direction;
    if (toX > fromX)
        direction = (float)(1.570796326794897 - atan(slope));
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
        axesRotation.x = m_angles[0] + m_guns[idx].m_localRotation.x;
        axesRotation.y = m_guns[idx].m_localRotation.y + m_angles[1];
        axesRotation.z = m_angles[2] + m_guns[idx].m_localRotation.z;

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

        int cannonBall = (int)m_api->CreateEntityDefault(g_strBallistic, 33, 0);
        maximumRange *= ((float)(rand() + rand() - 0x8000) * 1.5258789e-5f) * rangeVariance + 1.0f;
        m_api->Send_Message(14, cannonBall, m_id, g_strFormatLFffFfFf, m_linkId, shotPosition.x, shotPosition.y,
                            shotPosition.z, projectilePitch, shellHeading, maximumRange,
                            m_borts[m_guns[idx].m_bort].m_damage);

        int smokeId = (int)m_api->CreateEntityDefault(g_strCanclouds, 40, 0);
        m_api->Send_Message(14, smokeId, 0, g_strFormatFfffff, shotPosition.x, shotPosition.y, shotPosition.z,
                            axesRotation.x, shellHeading, localRoll);

        AddLight(shotPosition.x, shotPosition.y, shotPosition.z, (float)(sinf(axesRotation.y) * cosf(axesRotation.x)),
                 (float)sinf(axesRotation.x), (float)(cosf(axesRotation.y) * cosf(axesRotation.x)),
                 m_guns[idx].m_localRotation.y);

        m_soundService->PlaySoundByName(g_strSfire, (dword)&shotPosition, 0);
        if (m_manualAim)
            m_api->Send_Message(0x666, m_ship->m_profile.m_nodeHandle, m_id, g_strFormatFf, 0.3f, 0.02f);

        m_guns[idx].m_active = 0;
        m_borts[m_guns[idx].m_bort].m_reloadTimer =
            (int)(((float)m_borts[m_guns[idx].m_bort].m_reloadTime - m_reloadReduction)
                      / (float)m_borts[m_guns[idx].m_bort].m_gunCount
                  + (float)m_borts[m_guns[idx].m_bort].m_reloadTimer);
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::FireSingleCannon(long idx)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::FireSingleCannon(long idx)");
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

            if (m_planeId > 0 && m_ship->m_profile.m_isPlayer != 1)
            {
                traceOut[1] =
                    (dword)m_api->Send_Message(2300, m_planeId, m_id, g_strFormatL_4, m_ship->m_profile.m_nodeHandle);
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
                    if ((dword)m_ship->m_profile.m_nodeHandle == m_targets[index].id)
                        continue;
                    targetEntity = (CANNON_ENTITY *)m_api->GetEntity(m_targets[index].id);
                    if (!targetEntity)
                        continue;
                    if (targetEntity->m_flags & 8)
                        continue;
                    if (!isEnemy((long)m_targets[index].id))
                        continue;

                    dx = targetEntity->m_posX - sourceEntity->m_posX;
                    zDisplacement = targetEntity->m_posZ - sourceEntity->m_posZ;
                    targetSpan = zDisplacement * zDisplacement + dx * dx;

                    shotAngle = NormalizeAngleF(sourceEntity->m_yaw
                                                - BearingRaw(targetEntity->m_posZ, targetEntity->m_posX,
                                                             sourceEntity->m_posZ, sourceEntity->m_posX));
                    bort = GetBortFromAngleForShip(shotAngle);
                    if (bort < 0)
                        continue;
                    if (GetMaximumDistance(bort) < targetSpan)
                        continue;

                    if (m_gunReadyTimer <= 0 && !didFire && m_ship->m_profile.m_isPlayer == 1
                        && m_borts[bort].m_reloadTimer > 0 && !m_soundService->IsSoundPlaying(g_strGnr))
                    {
                        m_gunReadyTimer = 4000;
                        m_soundService->PlaySoundByName(g_strGnr_2, 0, 0);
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
                    filterList[filterSize] = m_api->FindResourceHandle(g_strModel, 0);
                    if (filterList[filterSize] != 0xFFFFFFFF)
                        ++filterSize;
                    filterList[filterSize] = m_api->FindResourceHandle(g_strFort_2, 0);
                    if (filterList[filterSize] != 0xFFFFFFFF)
                        ++filterSize;
                    filterList[filterSize] = m_api->FindResourceHandle(g_strIsland, 0);
                    if (filterList[filterSize] != 0xFFFFFFFF)
                        ++filterSize;
                    filterList[filterSize++] = 0xFFFFFFFF;
                    filterList[filterSize++] = (dword)m_ship->m_profile.m_nodeHandle;
                    filterList[filterSize++] = 0xFFFFFFFF;

                    struckObject = 0;
                    if (m_renderService->TraceModel((dword)&shipSource.x, (dword)&targetEnd.x, (dword)traceOut,
                                                    (dword)bufferHitA, (dword)bufferHitA, (dword)surfaceNormal, 24,
                                                    (dword)filterList)
                        <= 1.0f)
                    {
                        struckObject = ((CANNON_ENTITY *)m_api->GetEntity(traceOut[0]))->m_ship;
                        if (struckObject && isEnemy((long)struckObject->m_profile.m_nodeHandle))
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
                                    NormalizeAngleF(BearingRaw(targetEntity->m_posZ, targetEntity->m_posX,
                                                               sourceEntity->m_posZ, sourceEntity->m_posX));
                                for (iterIdx = 0; iterIdx < m_cannonCount; ++iterIdx)
                                {
                                    if (m_guns[iterIdx].m_bort == bort)
                                    {
                                        didFire = 1;
                                        m_guns[iterIdx].m_firing = 1;
                                        m_guns[iterIdx].m_timer = rand() % m_fireDelayMax;
                                    }
                                }
                                aimMessage = (dword)m_api->Send_Event_For_Reply(
                                    2007, m_ship->m_profile.m_nodeHandle, 0, g_strFormatLl_2, 5, m_targets[index].id);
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
                            if (m_fortShots[iterIdx].health <= 0.0f)
                                continue;
                            dx = m_fortShots[iterIdx].x - sourceEntity->m_posX;
                            zDisplacement = m_fortShots[iterIdx].z - sourceEntity->m_posZ;
                            fortDistance = zDisplacement * zDisplacement + dx * dx;
                            shotAngle = NormalizeAngleF(sourceEntity->m_yaw
                                                        - BearingRaw(m_fortShots[iterIdx].z, m_fortShots[iterIdx].x,
                                                                     sourceEntity->m_posZ, sourceEntity->m_posX));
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
                            if (!isCanFire(bort, &fortShotOrigin, (CVECTOR *)&m_fortShots[iterIdx]))
                                continue;
                            m_borts[bort].m_targetDistance = fortDistance;
                            m_borts[bort].aim = *(CVECTOR *)&m_fortShots[iterIdx];
                            m_borts[bort].aim.y += 0.05f;
                            m_borts[bort].m_yaw =
                                NormalizeAngleF(BearingRaw(m_fortShots[iterIdx].z, m_fortShots[iterIdx].x,
                                                           sourceEntity->m_posZ, sourceEntity->m_posX));
                            didFire = 1;
                            for (index = 0; index < m_cannonCount; ++index)
                            {
                                if (m_guns[index].m_bort == bort)
                                {
                                    m_guns[index].m_firing = 1;
                                    m_guns[index].m_timer = rand() % m_fireDelayMax;
                                }
                            }
                            fortMessage = (dword)m_api->Send_Event_For_Reply(2007, m_ship->m_profile.m_nodeHandle, 0,
                                                                             g_strFormatLl_3, 5, m_fortCannonId);
                            fortTargetPlane = (CANNON_ENTITY *)m_api->GetEntity((dword)m_planeId);
                            if (fortTargetPlane)
                                fortTargetPlane->ProcessMessage((LPBYTE)fortMessage);
                        }
                    }
                }
            }

            if (m_ship->m_profile.m_isPlayer == 1 && !didFire && m_manualAim)
            {
                rawBearingAngle = BearingRaw(m_matrix.m[14], m_matrix.m[12], m_aimPointZ, m_aimPointX);
                yaw = NormalizeAngleF(cameraObj->m_axisY - m_angles[1]);
                bort = GetBortFromAngle(yaw);
                if (m_gunReadyTimer <= 0 && bort >= 0 && m_borts[bort].m_reloadTimer > 0
                    && !m_soundService->IsSoundPlaying(g_strGnr_3))
                {
                    m_gunReadyTimer = 4000;
                    m_soundService->PlaySoundByName(g_strGnr_4, 0, 0);
                }
                if (bort < 0)
                {
                    CalculateAllSkills();
                    return;
                }
                if (m_borts[bort].m_reloadTimer > 0 && shells != 0)
                {
                    CalculateAllSkills();
                    return;
                }
                radius = (float)(sqrt(GetMaximumDistance()) * 0.5);
                m_borts[bort].aim.x = (float)(cos(1.5707963267948966 - cameraObj->m_axisY) * radius + m_matrix.m[12]);
                m_borts[bort].aim.y = 0.1f;
                m_borts[bort].aim.z = (float)(sin(1.5707963267948966 - cameraObj->m_axisY) * radius + m_matrix.m[14]);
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
                            m_teamFlags[targetNation] = 2;
                        }
                        myNation = m_ship->m_profile.m_nation;
                        if (myNation != 1)
                        {
                            targetSide = targetShipData->m_profile.m_nation;
                            if (targetSide == myNation)
                            {
                                shipIdentifier = targetShipData->m_profile.m_nodeHandle;
                                if (!isFriend((long)shipIdentifier))
                                {
                                    sprintf(buffer, g_strFormatFlagShipStr,
                                            m_world.m_nations[targetShipData->m_profile.m_nation].m_name);
                                    VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 0x323, 5, 0, g_strFormatS_3,
                                                                     strlen(buffer) + 1, buffer);
                                    ship = m_ship;
                                    ship->m_profile.m_nation = 1;
                                    shipId = ship->m_profile.m_nodeHandle;
                                    if (shipId >= 0)
                                        VAPI_SEND_MESSAGE_OF(m_dispatch2)(m_dispatch2, 0x669, shipId, 0, 0);
                                    for (index = 1; index < 8; ++index)
                                    {
                                        allyVessel = m_ship->m_children[index];
                                        if (allyVessel)
                                        {
                                            allyVessel->m_profile.m_nation = 1;
                                            friendlyObjectId = allyVessel->m_profile.m_nodeHandle;
                                            if (friendlyObjectId >= 0)
                                                VAPI_SEND_MESSAGE_OF(m_dispatch2)(m_dispatch2, 0x669, friendlyObjectId,
                                                                                  0, 0);
                                        }
                                    }
                                    m_api->Send_Message(14, (int)m_api->FindEntityByName(g_strSquadControl, 0), 0, 0);
                                }
                            }
                        }
                    }
                    manualSignal = (dword)m_api->Send_Event_For_Reply(2007, m_ship->m_profile.m_nodeHandle, 0,
                                                                      g_strFormatLl_4, 5, m_aimTargetId);
                    manualEntity = (CANNON_ENTITY *)m_api->GetEntity((dword)m_planeId);
                    if (manualEntity)
                        manualEntity->ProcessMessage((LPBYTE)manualSignal);
                }
            }
        }
        CalculateAllSkills();
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::Fire()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::Fire()");
        throw;
    }
}
