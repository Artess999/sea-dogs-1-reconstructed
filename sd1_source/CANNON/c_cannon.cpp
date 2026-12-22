#include <windows.h>
#include "engine_views.h"
#include "log.h"
#include "vec3.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "CANNON.h"
#include "CANNON_data.h"
#include "message_cursor.h"

LOG *g_log = 0;
KEY_TABLE *g_keyTable = 0;

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new CANNON;
}

dword CANNON::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    try
    {
        g_log = (LOG *)m_api->GetLog();

        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        if (!m_soundService)
            return 0;
        m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (!m_renderService)
            return 0;
        m_dispatch = (VAPI_DISPATCH_OBJECT *)m_api->GetCoreInterface((dword)-1);
        if (!m_dispatch)
            return 0;
        g_keyTable = (KEY_TABLE *)VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 0xBD4, 5, 0, 0);
        m_dispatch2 = (VAPI_DISPATCH_OBJECT *)VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 0xBCA, 5, 0, 0);
        if (!m_dispatch2)
            return 0;

        m_flags = 0x10;
        m_gunReadyTimer = 0;
        m_ready = 0;
        m_ship = 0;
        m_cannonCount = 0;
        m_fortShotCount = 0;
        m_fortShots = 0;
        m_preserveReload = 0;
        strcpy(m_lastAmmoName, g_strDefaultShipName);
        memset(m_borts, 0, sizeof(m_borts));
        m_fortId = -1;
        m_fortCannonId = -1;
        m_cameraId = -1;
        m_targetId = -1;
        m_navigatorId = -1;
        m_planeId = -1;
        m_manualAim = 0;
        m_soundHandle = -1;
        m_messageTimer = 0;
        m_message[0] = 0;
        m_api->SetWatcher(1, m_id, 0);
        m_api->SetEvent(1, m_id, 1, 15, 4);
        m_api->SetEvent(1, m_id, 2, 15, 4);
        m_api->SetEvent(1, m_id, 1, 15, 8);
        m_api->SetEvent(1, m_id, 2, 15, 8);
        m_flagship = 0;
        memset(m_targets, 0, sizeof(m_targets));
        for (int targetIndex = 0; targetIndex < 256; ++targetIndex)
        {
            m_targets[targetIndex].id = (dword)-1;
            m_targets[targetIndex].ship = 0;
        }
        m_targetCount = 0;
        int countTotal = m_api->GetEntityCount();
        for (int entityNumber = 0; entityNumber < countTotal; ++entityNumber)
        {
            CANNON_ENTITY_DESC *entityDescriptorValue = (CANNON_ENTITY_DESC *)m_api->GetEntityByIndex(entityNumber);
            if (entityDescriptorValue && (entityDescriptorValue->flags & 0x0C))
                Add_Object((long)entityDescriptorValue->id);
        }
        m_usingKnippels = 0;
        m_planeId = -1;
        m_autoFireTimer = rand() % 1000 + 700;
        m_bortsLoaded = 1;
        m_initialReloadPending = 1;
        for (int lightLoopIndex = 0; lightLoopIndex < 4; ++lightLoopIndex)
            m_lights[lightLoopIndex].m_service = m_renderService;
        m_world.LoadAll();

        int skillKeyIndex = m_world.FindSkill(g_strReloadspeed);
        if (skillKeyIndex >= 0)
        {
            m_reloadUpgrade = m_world.m_skills[skillKeyIndex].upgradePerPoint;
            m_reloadMin = m_world.m_skills[skillKeyIndex].minValue;
        }
        skillKeyIndex = m_world.FindSkill(g_strAccuracy);
        if (skillKeyIndex >= 0)
            m_accuracyUpgrade = m_world.m_skills[skillKeyIndex].upgradePerPoint;
        skillKeyIndex = m_world.FindSkill(g_strCoordination);
        if (skillKeyIndex >= 0)
        {
            m_coordinationUpgrade = m_world.m_skills[skillKeyIndex].upgradePerPoint;
            m_coordinationMin = m_world.m_skills[skillKeyIndex].minValue;
            m_coordinationMax = m_world.m_skills[skillKeyIndex].maxValue;
        }
        LoadWeaponTypes();
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("Cannon Init");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("Cannon Init");
        throw;
    }
}

dword CANNON::ProcessMessage(LPBYTE pMData)
{
    if (!pMData)
        return 0;

    try
    {
        CANNON_MESSAGE_CURSOR cursor;
        cursor.words = &((MESSAGE_CURSOR *)pMData)->head.id;
        int messageType = (int)cursor.words[1];
        dword command = cursor.words[3];
        cursor.words += 4;
        dword msgWord;
        dword reservedWord;
        VEC3 shotPosition;
        VEC3 aimDirection;
        long direction;
        long cannonType;
        float dispersion;
        float fireInterval;
        char *nameString;
        long objectId;
        switch (messageType)
        {
            case 2028:
            {
                m_ship = m_shipData;
                msgWord = *cursor.words++;
                nameString = cursor.chars;
                if (m_ship && strlen(nameString) && _strcmpi(nameString, m_ship->m_ammoName))
                    UnloadCannons();
                if (strlen(nameString))
                {
                    CANNON_IDF idf;
                    if (idf.Open(g_strResourceWorldsGoodsIdf))
                    {
                        int recordIndex = idf.FindRecord(g_strName, nameString);
                        const char *rangeModificator = idf.GetField(recordIndex, g_strFirerangeModificator);
                        m_fireRangeMod = (float)strtod(rangeModificator, 0);
                        idf.Close();
                        if (m_ship && m_ship->m_isPlayer == 1)
                            m_api->Send_Message(2034, m_navigatorId, m_id, g_strFormatF, GetMaximumDistance());
                    }
                }
                return 1;
            }
            case 3026:
                m_preserveReload = 1;
                return 1;
            case 2003:
                m_ready = 0;
                AcceptStateChanges();
                return 1;
            case 14:
            {
                reservedWord = *cursor.words++;
                msgWord = *cursor.words++;
                shotPosition.x = cursor.floats[0];
                shotPosition.y = cursor.floats[1];
                shotPosition.z = cursor.floats[2];
                cursor.words += 3;
                msgWord = *cursor.words++;
                direction = (long)msgWord;
                aimDirection.x = cursor.floats[0];
                aimDirection.y = cursor.floats[1];
                aimDirection.z = cursor.floats[2];
                cursor.words += 3;
                cannonType = (long)*cursor.words++;
                dispersion = *cursor.floats++;
                fireInterval = *cursor.floats++;
                AddCannon(shotPosition, aimDirection, direction, cannonType, dispersion, fireInterval);
                return 1;
            }
            case 21:
            {
                if (command == 1)
                {
                    msgWord = *cursor.words++;
                    objectId = (long)*cursor.words++;
                    Add_Object(objectId);
                }
                else if (command == 2)
                {
                    msgWord = *cursor.words++;
                    objectId = (long)*cursor.words++;
                    Del_Object(objectId);
                    msgWord = *cursor.words++;
                    return 1;
                }
                msgWord = *cursor.words++;
                return 1;
            }
            case 515:
            default:
                break;
        }
        msgWord = *cursor.words++;
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::ProcessMessage(LPBYTE pMData)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::ProcessMessage(LPBYTE pMData)");
        throw;
    }
}

dword CANNON::Execute(dword dtime)
{
    try
    {
        m_gunReadyTimer -= (int)dtime;
        if (m_gunReadyTimer <= 0)
            m_gunReadyTimer = 0;
        if (m_ready && m_ship)
            m_ship = m_shipData;
        if (!m_flagship)
            m_flagship = (CANNON_SHIP *)VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 0xBC5, 5, 0, 0);

        if (m_ship)
        {
            int menCount = m_ship->m_crewCount;
            int requiredMen = m_ship->m_minCrew;
            if (menCount < requiredMen && requiredMen)
            {
                float reloadFactor =
                    1.0 - (double)menCount / (double)requiredMen + 1.0 - (double)menCount / (double)requiredMen + 1.0;
                int reloadDelay = (int)(reloadFactor * m_weaponTypes[m_ship->m_weaponIndex].reloadTime);
                int changed = 0;
                for (int sideIndex = 0; sideIndex < 5; ++sideIndex)
                {
                    if (reloadDelay != m_borts[sideIndex].m_reloadTime)
                    {
                        changed = 1;
                        m_borts[sideIndex].m_reloadTime = reloadDelay;
                        m_borts[sideIndex].m_reloadTimer = (int)((1.0f - m_ship->m_borts[sideIndex].progress)
                                                                 * ((float)reloadDelay - m_reloadReduction));
                    }
                }
                if (changed)
                    CalculateAllSkills();
            }
        }

        if (m_ship)
        {
            if (_strcmpi(m_lastAmmoName, m_ship->m_ammoName))
            {
                UnloadCannons();
                strcpy(m_lastAmmoName, m_ship->m_ammoName);
                if (m_ship->m_isPlayer == 1)
                {
                    if (m_soundHandle >= 0 && m_soundService->IsSoundPlayingById(m_soundHandle))
                        m_soundService->ControlSound(m_soundHandle, 0);
                    m_soundHandle = m_soundService->PlaySoundByName(m_lastAmmoName, 0, 0);
                }
            }
        }

        m_messageTimer -= (int)dtime;
        if (strlen(m_message) && m_messageTimer <= 0)
        {
            m_messageTimer = 1400;
            m_soundService->PlaySoundByName(m_message, 0, 0);
            m_message[0] = 0;
        }

        if (m_targetId < 0)
            m_targetId = m_api->FindEntityByName(g_strTarget, 0);
        if (m_cameraId < 0)
            m_cameraId = m_api->FindEntityByName(g_strCameraFollow, 0);
        if (m_planeId < 0)
            m_planeId = m_api->FindEntityByName(g_strPlane, 0);
        if (m_navigatorId < 0)
            m_navigatorId = m_api->FindEntityByName(g_strNavigator, 0);
        if (m_fortCannonId < 0)
            m_fortCannonId = m_api->FindEntityByName(g_strFortCannon, 0);
        if (m_fortId < 0)
            m_fortId = m_api->FindEntityByName(g_strFort, 0);
        if (!m_fortShots && m_fortCannonId > 0)
        {
            m_fortShotCount = (dword)m_api->Send_Message(0xCA00, m_fortCannonId, 0, g_strFormatL_4, &m_fortShots);
        }
        m_aimTargetId = -1;
        for (int lampId = 0; lampId < 4; ++lampId)
            m_lights[lampId].Update(dtime);

        if (m_manualAim && m_ship)
        {
            int cameraUsable = 1;
            CANNON_ENTITY *camera = (CANNON_ENTITY *)m_api->GetEntity(m_cameraId);
            if (!camera)
                return 0;
            double headingDelta = (double)camera->m_axisY - m_axes[1];
            float angle = (float)headingDelta;
            if (angle >= 6.283185307179586)
            {
                int fullCycles = (int)(angle * 0.15915494309189535);
                angle = (float)(angle - (double)(2 * fullCycles) * 3.141592653589793);
            }
            if (angle < 0.0)
            {
                int fullCycles = (int)-(angle * 0.15915494309189535);
                angle = (float)((double)(2 * fullCycles) * 3.141592653589793 + angle + 6.283185307179586);
            }
            int bort = GetBortFromAngle(angle);
            if (!CheckAngleX(bort, camera->m_axisX))
                cameraUsable = 0;
            int bortUsable = bort >= 0 && cameraUsable;
            m_api->Send_Message(2029, m_cameraId, (dword)-1, g_strFormatL_2, bortUsable);
            int hit = 0;
            if (cameraUsable)
            {
                float shotArc = CalculateAngleForCannon(bort, camera->m_axisX);
                float shotRange = m_borts[bort].m_fireRange * m_fireRangeMod;
                float cosineX = (float)cos(-shotArc);
                float sineValue = (float)sin(-shotArc);
                CANNON_GUN *gun = &m_guns[GetFirstCannonIdxFromBort(bort)];
                float gunPosHeight = gun->m_localPosition.z * m_matrix[9] + gun->m_localPosition.y * m_matrix[5]
                                     + gun->m_localPosition.x * m_matrix[1] + m_matrix[13];
                float trajectoryTerm = (float)((sqrt(gunPosHeight * cosineX * cosineX * 19.6 / (shotRange * shotRange)
                                                     + sineValue * cosineX * (sineValue * cosineX))
                                                + sineValue * cosineX)
                                               / (9.8000002f / (shotRange * shotRange)))
                                       + 0.1f;
                float lookAzimuth = 1.570796326794897 - camera->m_axisY;
                m_aimPointX = (float)(cos(lookAzimuth) * trajectoryTerm + m_matrix[12]);
                m_aimPointZ = (float)(sin(lookAzimuth) * trajectoryTerm + m_matrix[14]);
                for (int aimNumber = 0; aimNumber < m_targetCount; ++aimNumber)
                {
                    CANNON_TARGET_RECORD *record = &m_targets[aimNumber];
                    if (record->id == (dword)m_ship->m_entityId || record->id == (dword)m_fortId)
                        continue;
                    CANNON_ENTITY *cannonEntity = (CANNON_ENTITY *)m_api->GetEntity(record->id);
                    if (!cannonEntity)
                        continue;
                    float dx = cannonEntity->m_posX - m_aimPointX;
                    float dz = cannonEntity->m_posZ - m_aimPointZ;
                    float dist2 = dz * dz + dx * dx;
                    if (dist2 <= 1.0f)
                    {
                        m_aimTargetId = (int)record->id;
                        hit = 1;
                        break;
                    }
                }
                float sightAngle = 1.570796326794897 - camera->m_axisY;
                float rayCosine = (float)cos(sightAngle);
                float sinZ = (float)sin(sightAngle);
                CANNON_ENTITY *shooter = (CANNON_ENTITY *)m_api->GetEntity((dword)m_ship->m_entityId);
                if (shooter && trajectoryTerm > 0.0f && m_fortId >= 0)
                {
                    for (int fortIteration = 0; fortIteration < m_fortShotCount; ++fortIteration)
                    {
                        CANNON_FORT_SHOT *shot = &m_fortShots[fortIteration];
                        if (shot->health <= 0.0f)
                            continue;
                        float shotDist = trajectoryTerm;
                        while (shotDist >= 0.0f)
                        {
                            float raySampleX = shotDist * rayCosine + m_matrix[12];
                            float probeZ = shotDist * sinZ + m_matrix[14];
                            float dx = shot->x - raySampleX;
                            float dz = shot->z - probeZ;
                            float dist2 = dz * dz + dx * dx;
                            if (dist2 <= 0.6f)
                            {
                                m_aimTargetId = m_fortId;
                                hit = 1;
                                break;
                            }
                            shotDist -= 0.2f;
                            if (shotDist > -0.2f && shotDist < 0.0f)
                                shotDist = 0.0f;
                        }
                        if (hit)
                            break;
                    }
                }
            }
            int valid = bort >= 0 && cameraUsable;
            m_api->Send_Message(13, m_targetId, 0, g_strFormatLl, valid, hit);
        }

        if (!m_ready)
        {
            AcceptStateChanges();
            return 0;
        }

        int ammo = m_ship->GetItemCount(m_ship->m_ammoName);
        int finished = 0;
        for (int gunportIndex = 0; gunportIndex < 5; ++gunportIndex)
        {
            CANNON_BORT *gunportPtr = &m_borts[gunportIndex];
            int previousReloadTimer = gunportPtr->m_reloadTimer;
            m_ship->m_borts[gunportIndex].progress =
                1.0f - (float)previousReloadTimer / ((float)gunportPtr->m_reloadTime - m_reloadReduction);
            if (ammo > 0)
            {
                gunportPtr->m_reloadTimer = previousReloadTimer - (int)dtime;
                if (gunportPtr->m_reloadTimer <= 0)
                {
                    finished = 1;
                    gunportPtr->m_reloadTimer = 0;
                    for (int j = 0; j < m_cannonCount; ++j)
                    {
                        if (m_guns[j].m_bort == gunportIndex)
                            LoadCannon(j);
                    }
                    if (!m_initialReloadPending && previousReloadTimer > 0 && m_ship->m_isPlayer == 1)
                    {
                        if (gunportIndex == 1)
                            strcpy(m_message, g_strGunReadyLeft);
                        else if (gunportIndex == 3)
                            strcpy(m_message, g_strGunReadyRight);
                    }
                }
            }
        }
        if (finished)
            m_initialReloadPending = 0;

        int inactiveNoAmmo = 0;
        int inactive = 0;
        for (int gunSlot = 0; gunSlot < m_cannonCount; ++gunSlot)
        {
            CANNON_GUN *gun = &m_guns[gunSlot];
            if (ammo <= 0 && !gun->m_active)
                ++inactiveNoAmmo;
            if (!gun->m_active)
                ++inactive;
            if (gun->m_firing > 0)
            {
                gun->m_timer -= (int)dtime;
                if (gun->m_timer <= 0)
                {
                    gun->m_firing = 0;
                    FireSingleCannon(gunSlot);
                }
            }
        }
        if (m_ship->m_isPlayer != 1 && ammo < inactive)
            inactiveNoAmmo = m_cannonCount;

        if (inactiveNoAmmo == m_cannonCount)
        {
            for (int ammoIndex = 0; ammoIndex < 4; ++ammoIndex)
            {
                char *ammoName = g_cannonballs[ammoIndex];
                if (m_ship->GetItemCount(ammoName) >= m_cannonCount)
                {
                    if (m_ship->m_isPlayer == 1)
                    {
                        if (!strlen(m_ship->m_ammoName))
                            m_bortsLoaded = 1;
                        m_api->Send_Message(2028, m_navigatorId, 0, g_strFormatS_2, strlen(ammoName) + 1, ammoName);
                    }
                    else
                    {
                        m_api->Send_Message(2028, m_id, 0, g_strFormatS, strlen(ammoName) + 1, ammoName);
                        if (!strlen(m_ship->m_ammoName))
                            m_bortsLoaded = 1;
                        strcpy(m_ship->m_ammoName, ammoName);
                    }
                    break;
                }
            }
        }

        int type = m_ship->m_isPlayer;
        if ((type == 0 || type == 2) && (m_ship->m_flags & 2))
        {
            m_autoFireTimer -= (int)dtime;
            if (m_autoFireTimer < 0)
            {
                m_autoFireTimer = rand() % 1000 + 700;
                for (int portPos = 0; portPos < 5; ++portPos)
                    m_borts[portPos].m_targetDistance = 100000.0f;
                Fire();
            }
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::Execute(DWORD dtime)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::Execute(DWORD dtime)");
        throw;
    }
}
