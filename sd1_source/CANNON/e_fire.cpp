#include <windows.h>
#include "cvector.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "CANNON.h"
#include "CANNON_data.h"

static float NormalizeAngle(double angle)
{
    float normalizedRadians = (float)angle;
    if (normalizedRadians >= 6.283185307179586)
    {
        int fullCycles = (int)(normalizedRadians * 0.15915494309189535);
        normalizedRadians = (float)(normalizedRadians - (double)(2 * fullCycles) * 3.141592653589793);
    }
    if (normalizedRadians < 0.0f)
    {
        int fullCycles = (int)-(normalizedRadians * 0.15915494309189535);
        normalizedRadians =
            (float)((double)(2 * fullCycles) * 3.141592653589793 + normalizedRadians + 6.283185307179586);
    }
    return normalizedRadians;
}

static float BearingRaw(float fromX, float fromZ, float toX, float toZ)
{
    float xShift = toX - fromX;
    if (xShift == 0.0f)
        return 0.0f;
    float zShift = toZ - fromZ;
    float slope = zShift / xShift;
    double lineDirection = atan2(slope, 1.0);
    if (toX <= fromX)
        return (float)(4.71238898038469 - lineDirection);
    return (float)(1.570796326794897 - lineDirection);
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
        shotPosition.x =
            muzzlePoint.x * m_matrix[0] + muzzlePoint.y * m_matrix[4] + muzzlePoint.z * m_matrix[8] + m_matrix[12];
        shotPosition.y =
            muzzlePoint.x * m_matrix[1] + muzzlePoint.y * m_matrix[5] + muzzlePoint.z * m_matrix[9] + m_matrix[13];
        shotPosition.z =
            muzzlePoint.x * m_matrix[2] + muzzlePoint.y * m_matrix[6] + muzzlePoint.z * m_matrix[10] + m_matrix[14];

        CVECTOR axesRotation;
        axesRotation.x = m_axes[0] + m_guns[idx].m_localRotation.x;
        axesRotation.y = m_guns[idx].m_localRotation.y + m_axes[1];
        axesRotation.z = m_axes[2] + m_guns[idx].m_localRotation.z;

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
        m_api->Send_Message(14, cannonBall, m_id, g_strFormatLFffFfFf, unk_34, shotPosition.x, shotPosition.y,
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
            m_api->Send_Message(0x666, m_ship->m_entityId, m_id, g_strFormatFf, 0.3f, 0.02f);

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
    try
    {
        dword rayResult[2];
        if (m_planeId > 0 && m_ship->m_isPlayer != 1)
        {
            rayResult[1] = (dword)m_api->Send_Message(2300, m_planeId, m_id, g_strFormatL_4, m_ship->m_entityId);
            if (!rayResult[1] || (((CANNON_HIT_RECORD *)rayResult[1])->m_flags & 6))
                return;
        }

        int fired = 0;
        int ammo = (int)m_ship->GetItemCount(m_ship->m_ammoName);
        CANNON_ENTITY *camera = (CANNON_ENTITY *)m_api->GetEntity(m_cameraId);
        if (!camera)
            return;

        if (!m_manualAim)
        {
            GetMaximumDistance();
            CANNON_ENTITY *shooter = (CANNON_ENTITY *)m_api->GetEntity((dword)m_ship->m_entityId);
            if (!shooter)
                return;
            for (int targetSlot = 0; targetSlot < m_targetCount; ++targetSlot)
            {
                CANNON_TARGET_RECORD *record = &m_targets[targetSlot];
                if ((dword)m_ship->m_entityId == record->id)
                    continue;
                CANNON_ENTITY *target = (CANNON_ENTITY *)m_api->GetEntity(record->id);
                if (!target)
                    continue;
                if (target->m_flags & 8)
                    continue;
                if (!isEnemy((long)record->id))
                    continue;

                float dx = target->m_posX - shooter->m_posX;
                float dz = target->m_posZ - shooter->m_posZ;
                float dist2 = dz * dz + dx * dx;

                float rawBearingAngle = BearingRaw(target->m_posX, target->m_posZ, shooter->m_posX, shooter->m_posZ);
                float bearing = rawBearingAngle - 3.141592653589793;
                float aimAngle = NormalizeAngle(shooter->m_yaw - bearing);
                int bort = GetBortFromAngle(aimAngle);
                if (bort < 0)
                    continue;
                if (GetMaximumDistance(bort) < dist2)
                    continue;

                if (m_gunReadyTimer <= 0 && !fired && m_ship->m_isPlayer == 1 && m_borts[bort].m_reloadTimer > 0
                    && !m_soundService->IsSoundPlaying(g_strGnr))
                {
                    m_gunReadyTimer = 4000;
                    m_soundService->PlaySoundByName(g_strGnr_2, 0, 0);
                }

                CANNON_BORT *gunportData = &m_borts[bort];
                if (gunportData->m_reloadTimer > 0 && ammo != 0)
                    continue;

                CVECTOR sourceAnchor, endPoint;
                sourceAnchor.x = shooter->m_posX;
                sourceAnchor.y = shooter->m_posY;
                sourceAnchor.z = shooter->m_posZ;
                endPoint.x = target->m_posX;
                endPoint.y = target->m_posY;
                endPoint.z = target->m_posZ;

                dword filterList[8];
                int filterSize = 0;
                dword modelId = m_api->FindResourceHandle(g_strModel, 0);
                filterList[filterSize] = modelId;
                if (modelId != 0xFFFFFFFF)
                    ++filterSize;
                dword fortId = m_api->FindResourceHandle(g_strFort_2, 0);
                filterList[filterSize] = fortId;
                if (fortId != 0xFFFFFFFF)
                    ++filterSize;
                dword islandId = m_api->FindResourceHandle(g_strIsland, 0);
                filterList[filterSize] = islandId;
                if (islandId != 0xFFFFFFFF)
                    ++filterSize;
                filterList[filterSize++] = 0xFFFFFFFF;
                filterList[filterSize++] = (dword)m_ship->m_entityId;
                filterList[filterSize++] = 0xFFFFFFFF;

                byte bufferHitA[16];
                char bufferHitB[12];
                float fraction = m_renderService->TraceModel((dword)&sourceAnchor.x, (dword)&endPoint.x,
                                                             (dword)rayResult, (dword)bufferHitA, (dword)bufferHitA,
                                                             (dword)bufferHitB, 24, (dword)filterList);
                if (fraction <= 1.0f)
                {
                    CANNON_SHIP *struckObject = ((CANNON_ENTITY *)m_api->GetEntity(rayResult[0]))->m_ship;
                    if (struckObject && isEnemy((long)struckObject->m_entityId))
                    {
                        if (dist2 <= gunportData->m_targetDistance)
                        {
                            gunportData->m_targetDistance = dist2;
                            gunportData->aim.x = target->m_posX;
                            float shotLift = target->m_maxY * 0.2f;
                            if (m_usingKnippels)
                                shotLift += 0.2f;
                            gunportData->aim.y = target->m_posY + shotLift;
                            gunportData->aim.z = target->m_posZ;
                            while (gunportData->aim.y > 0.0f && !isCanFire(bort, &sourceAnchor, &gunportData->aim))
                                gunportData->aim.y -= 0.02f;
                            if (gunportData->aim.y < 0.0f)
                                gunportData->aim.y = 0.0f;

                            float bearingLine =
                                BearingRaw(target->m_posX, target->m_posZ, shooter->m_posX, shooter->m_posZ);
                            gunportData->m_yaw = NormalizeAngle(bearingLine - 3.141592653589793);
                            for (int barrelIndex = 0; barrelIndex < m_cannonCount; ++barrelIndex)
                            {
                                CANNON_GUN *barrelNode = &m_guns[barrelIndex];
                                if (barrelNode->m_bort == bort)
                                {
                                    fired = 1;
                                    barrelNode->m_firing = 1;
                                    barrelNode->m_timer = rand() % m_fireDelayMax;
                                }
                            }
                            dword msg = (dword)m_api->Send_Event_For_Reply(2007, m_ship->m_entityId, 0, g_strFormatLl_2,
                                                                           5, record->id);
                            CANNON_ENTITY *plane = (CANNON_ENTITY *)m_api->GetEntity((dword)m_planeId);
                            if (plane)
                                plane->ProcessMessage((LPBYTE)msg);
                        }
                    }
                }
            }

            if (m_fortShots)
            {
                CANNON_ENTITY *fortCannon = (CANNON_ENTITY *)m_api->GetEntity((dword)m_fortCannonId);
                if (fortCannon && isEnemy((long)m_fortId))
                {
                    for (int shotSlot = 0; shotSlot < m_fortShotCount; ++shotSlot)
                    {
                        CANNON_FORT_SHOT *shot = &m_fortShots[shotSlot];
                        if (shot->health <= 0.0f)
                            continue;
                        float dx = shot->x - shooter->m_posX;
                        float dz = shot->z - shooter->m_posZ;
                        float dist2 = dz * dz + dx * dx;
                        float rawBearingAngle = BearingRaw(shot->x, shot->z, shooter->m_posX, shooter->m_posZ);
                        float bearing = rawBearingAngle - 3.141592653589793;
                        float aimAngle = NormalizeAngle(shooter->m_yaw - bearing);
                        int bort = GetBortFromAngle(aimAngle);
                        if (bort < 0)
                            continue;
                        CANNON_BORT *gunportData = &m_borts[bort];
                        if (gunportData->m_targetDistance < dist2 || gunportData->m_reloadTimer > 0)
                            continue;
                        if (GetMaximumDistance(bort) < dist2)
                            continue;
                        CVECTOR sourceAnchor;
                        sourceAnchor.x = shooter->m_posX;
                        sourceAnchor.y = shooter->m_posY;
                        sourceAnchor.z = shooter->m_posZ;
                        if (!isCanFire(bort, &sourceAnchor, (CVECTOR *)shot))
                            continue;
                        gunportData->m_targetDistance = dist2;
                        gunportData->aim.x = shot->x;
                        gunportData->aim.y = shot->y + 0.05f;
                        gunportData->aim.z = shot->z;
                        float bearingLine = BearingRaw(shot->x, shot->z, shooter->m_posX, shooter->m_posZ);
                        gunportData->m_yaw = NormalizeAngle(bearingLine - 3.141592653589793);
                        fired = 1;
                        for (int barrelIndex = 0; barrelIndex < m_cannonCount; ++barrelIndex)
                        {
                            CANNON_GUN *barrelNode = &m_guns[barrelIndex];
                            if (barrelNode->m_bort == bort)
                            {
                                barrelNode->m_firing = 1;
                                barrelNode->m_timer = rand() % m_fireDelayMax;
                            }
                        }
                        dword msg = (dword)m_api->Send_Event_For_Reply(2007, m_ship->m_entityId, 0, g_strFormatLl_3, 5,
                                                                       m_fortCannonId);
                        CANNON_ENTITY *plane = (CANNON_ENTITY *)m_api->GetEntity((dword)m_planeId);
                        if (plane)
                            plane->ProcessMessage((LPBYTE)msg);
                    }
                }
            }
        }

        if (m_ship->m_isPlayer == 1 && !fired && m_manualAim)
        {
            float rawBearingAngle = BearingRaw(m_matrix[12], m_matrix[14], m_aimPointX, m_aimPointZ);
            float bearing = rawBearingAngle - 3.141592653589793;
            float yaw = NormalizeAngle(camera->m_axisY - m_axes[1]);
            int bort = GetBortFromAngle(yaw);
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
            CANNON_BORT *gunportData = &m_borts[bort];
            if (gunportData->m_reloadTimer > 0 && ammo != 0)
            {
                CalculateAllSkills();
                return;
            }
            float radius = (float)(sqrt(GetMaximumDistance()) * 0.5);
            double lookAzimuth = 1.570796326794897 - camera->m_axisY;
            gunportData->aim.x = (float)(cos(lookAzimuth) * radius + m_matrix[12]);
            gunportData->aim.y = 0.1f;
            gunportData->aim.z = (float)(sin(lookAzimuth) * radius + m_matrix[14]);
            gunportData->m_pitch = NormalizeAngle(camera->m_axisX);
            if (m_manualAim)
                gunportData->m_yaw = NormalizeAngle(rawBearingAngle);
            else
                gunportData->m_yaw = NormalizeAngle(camera->m_axisY);
            gunportData->m_roll = NormalizeAngle(camera->m_axisZ);
            for (int barrelIndex = 0; barrelIndex < m_cannonCount; ++barrelIndex)
            {
                CANNON_GUN *barrelNode = &m_guns[barrelIndex];
                if (barrelNode->m_bort == bort)
                {
                    fired = 1;
                    barrelNode->m_firing = 1;
                    barrelNode->m_timer = rand() % m_fireDelayMax;
                }
            }
            if (m_aimTargetId >= 0)
            {
                CANNON_ENTITY *target = (CANNON_ENTITY *)m_api->GetEntity((dword)m_aimTargetId);
                if (target)
                {
                    CANNON_SHIP *targetShipData = target->m_ship;
                    if (m_teamFlags && targetShipData)
                        m_teamFlags[targetShipData->m_nation] = 2;
                    int myNation = m_ship->m_nation;
                    if (myNation != 1)
                    {
                        int targetSide = targetShipData->m_nation;
                        if (targetSide == myNation)
                        {
                            int shipIdentifier = targetShipData->m_entityId;
                            if (!isFriend((long)shipIdentifier))
                            {
                                char buffer[256];
                                sprintf(buffer, g_strFormatFlagShipStr, m_world.m_nations[targetSide].name);
                                VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 0x323, 5, 0, g_strFormatS_3,
                                                                 strlen(buffer) + 1, buffer);
                                m_ship->m_nation = 1;
                                int shipId = m_ship->m_entityId;
                                if (shipId >= 0)
                                    VAPI_SEND_MESSAGE_OF(m_dispatch2)(m_dispatch2, 0x669, shipId, 0, 0);
                                for (int allyNumber = 1; allyNumber < 8; ++allyNumber)
                                {
                                    CANNON_SHIP *allyVessel = m_ship->m_friends[allyNumber];
                                    if (allyVessel)
                                    {
                                        allyVessel->m_nation = 1;
                                        int friendlyObjectId = allyVessel->m_entityId;
                                        if (friendlyObjectId >= 0)
                                            VAPI_SEND_MESSAGE_OF(m_dispatch2)(m_dispatch2, 0x669, friendlyObjectId, 0,
                                                                              0);
                                    }
                                }
                                int squadId = (int)m_api->FindEntityByName(g_strSquadControl, 0);
                                m_api->Send_Message(14, squadId, 0, 0);
                            }
                        }
                    }
                }
                dword msg =
                    (dword)m_api->Send_Event_For_Reply(2007, m_ship->m_entityId, 0, g_strFormatLl_4, 5, m_aimTargetId);
                CANNON_ENTITY *plane = (CANNON_ENTITY *)m_api->GetEntity((dword)m_planeId);
                if (plane)
                    plane->ProcessMessage((LPBYTE)msg);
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
