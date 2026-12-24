#include <windows.h>
#include "engine_views.h"
#include "log.h"
#include "cvector.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "CANNON.h"
#include "CANNON_data.h"
#include "message_cursor.h"

LOG *g_log = 0;
KEY_TABLE *g_keyTable = 0;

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

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new CANNON;
}

dword CANNON::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    g_log = (LOG *)m_api->GetLog();
    try
    {
        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        if (!m_soundService)
            return 0;
        m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (!m_renderService)
            return 0;
        m_dispatch = (VAPI_DISPATCH_OBJECT *)m_api->GetCoreInterface(0xFFFFFFFF);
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
        int loopIndex;
        for (loopIndex = 0; loopIndex < 256; ++loopIndex)
        {
            m_targets[loopIndex].id = 0xFFFFFFFF;
            m_targets[loopIndex].ship = 0;
        }
        m_targetCount = 0;
        int countTotal = m_api->GetEntityCount();
        CANNON_ENTITY_DESC *entityDescriptorValue;
        for (loopIndex = 0; loopIndex < countTotal; ++loopIndex)
        {
            entityDescriptorValue = (CANNON_ENTITY_DESC *)m_api->GetEntityByIndex(loopIndex);
            if (entityDescriptorValue && (entityDescriptorValue->flags & 0x0C))
                Add_Object((long)entityDescriptorValue->id);
        }
        m_usingKnippels = 0;
        m_planeId = -1;
        m_autoFireTimer = rand() % 1000 + 700;
        m_bortsLoaded = 1;
        m_initialReloadPending = 1;
        for (int lightArrayPos = 0; lightArrayPos < 4; ++lightArrayPos)
            InitLight(lightArrayPos);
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
        CVECTOR shotPosition;
        CVECTOR aimDirection;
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
        int i;
        int item;
        m_gunReadyTimer -= (int)dtime;
        if (m_gunReadyTimer <= 0)
            m_gunReadyTimer = 0;
        if (m_ready && m_ship)
            m_ship = m_shipData;
        if (!m_flagship)
            m_flagship = (CANNON_SHIP *)VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 0xBC5, 5, 0, 0);

        if (m_ship)
        {
            if (m_ship->m_crewCount < m_ship->m_minCrew && m_ship->m_minCrew)
            {
                float reloadFactor = (1.0f - (float)m_ship->m_crewCount / m_ship->m_minCrew)
                                     + (1.0f - (float)m_ship->m_crewCount / m_ship->m_minCrew) + 1.0f;
                int reloadDelay = (int)(reloadFactor * m_weaponTypes[m_ship->m_weaponIndex].reloadTime);
                int changed = 0;
                for (int side = 0; side < 5; ++side)
                {
                    if (reloadDelay != m_borts[side].m_reloadTime)
                    {
                        changed = 1;
                        m_borts[side].m_reloadTime = reloadDelay;
                        m_borts[side].m_reloadTimer =
                            (int)((1.0f - m_ship->m_borts[side].progress) * ((float)reloadDelay - m_reloadReduction));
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
            m_fortShotCount = (dword)m_api->Send_Message(0xCA00, m_fortCannonId, 0, g_strFormatL, &m_fortShots);
        }
        m_aimTargetId = -1;
        for (int lampId = 0; lampId < 4; ++lampId)
            m_lights[lampId].Update(dtime);

        if (m_manualAim && m_ship)
        {
            int hit = 0;
            int camUsable = 1;
            CANNON_ENTITY *camera = (CANNON_ENTITY *)m_api->GetEntity(m_cameraId);
            if (!camera)
                return 0;
            int bort = GetBortFromAngle(NormalizeAngleF(camera->m_axisY - m_axes[1]));
            if (!CheckAngleX(bort, camera->m_axisX))
                camUsable = 0;
            m_api->Send_Message(2029, m_cameraId, 0xFFFFFFFF, g_strFormatL_2, bort >= 0 && camUsable);
            if (camUsable)
            {
                CANNON_ENTITY *entityPtr;
                CVECTOR gunMuzzle;
                float dx;
                float trajectory;
                CANNON_ENTITY *shooterEntity;
                float gunPosHeight;
                float sinVertical;
                float cosComponent;
                CVECTOR shooterLocation;
                float sinValue;
                float firingArc;
                float gravity;
                float targetDist2;
                CVECTOR zeroPoint;
                float maxRange;
                CVECTOR aimPos;
                float cosSight;
                float dz;
                firingArc = CalculateAngleForCannon(bort, camera->m_axisX);
                maxRange = m_borts[bort].m_fireRange * m_fireRangeMod;
                cosComponent = (float)cos(-firingArc);
                sinValue = (float)sin(-firingArc);
                gunMuzzle = m_guns[GetFirstCannonIdxFromBort(bort)].m_localPosition;
                gravity = -4.9f;
                gunPosHeight =
                    gunMuzzle.x * m_matrix[1] + gunMuzzle.y * m_matrix[5] + gunMuzzle.z * m_matrix[9] + m_matrix[13];
                trajectory =
                    ((float)sqrt(gunPosHeight * cosComponent * cosComponent * (-4.0f * gravity) / (maxRange * maxRange)
                                 + (sinValue * cosComponent) * (sinValue * cosComponent))
                     + sinValue * cosComponent)
                        / (-2.0f * gravity / (maxRange * maxRange))
                    + 0.1f;
                m_aimPointX = (float)(cos(1.5707963267948966 - camera->m_axisY) * trajectory + m_matrix[12]);
                m_aimPointZ = (float)(sin(1.5707963267948966 - camera->m_axisY) * trajectory + m_matrix[14]);
                aimPos.x = m_aimPointX;
                aimPos.y = 0.1f;
                aimPos.z = m_aimPointZ;
                zeroPoint.x = 0.0f;
                zeroPoint.y = 0.0f;
                zeroPoint.z = 0.0f;
                for (i = 0; i < m_targetCount; ++i)
                {
                    if ((dword)m_ship->m_entityId != m_targets[i].id && m_targets[i].id != (dword)m_fortId)
                    {
                        entityPtr = (CANNON_ENTITY *)m_api->GetEntity(m_targets[i].id);
                        if (entityPtr)
                        {
                            dx = entityPtr->m_posX - m_aimPointX;
                            dz = entityPtr->m_posZ - m_aimPointZ;
                            targetDist2 = dz * dz + dx * dx;
                            if (targetDist2 <= 1.0f)
                            {
                                m_aimTargetId = (int)m_targets[i].id;
                                hit = 1;
                                break;
                            }
                        }
                    }
                }
                cosSight = (float)cos(1.5707963267948966 - camera->m_axisY);
                sinVertical = (float)sin(1.5707963267948966 - camera->m_axisY);
                shooterEntity = (CANNON_ENTITY *)m_api->GetEntity((dword)m_ship->m_entityId);
                if (shooterEntity)
                {
                    shooterLocation.x = shooterEntity->m_posX;
                    shooterLocation.y = shooterEntity->m_posY;
                    shooterLocation.z = shooterEntity->m_posZ;
                    if (trajectory > 0.0f && m_fortId >= 0)
                    {
                        for (i = 0; i < m_fortShotCount; ++i)
                        {
                            if (m_fortShots[i].health > 0.0f)
                            {
                                float shotDist = trajectory;
                                while (shotDist >= 0.0f)
                                {
                                    float raySampleX = shotDist * cosSight + m_matrix[12];
                                    float probeZ = shotDist * sinVertical + m_matrix[14];
                                    dx = m_fortShots[i].x - raySampleX;
                                    dz = m_fortShots[i].z - probeZ;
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
                }
            }
            m_api->Send_Message(13, m_targetId, 0, g_strFormatLl, bort >= 0 && camUsable, hit);
        }

        if (!m_ready)
        {
            AcceptStateChanges();
            return 0;
        }

        int ammo = m_ship->GetItemCount(m_ship->m_ammoName);
        int finished = 0;
        for (i = 0; i < 5; ++i)
        {
            m_ship->m_borts[i].progress =
                1.0f - (float)m_borts[i].m_reloadTimer / ((float)m_borts[i].m_reloadTime - m_reloadReduction);
            if (ammo > 0)
            {
                int previousReloadTimer = m_borts[i].m_reloadTimer;
                m_borts[i].m_reloadTimer = previousReloadTimer - (int)dtime;
                if (m_borts[i].m_reloadTimer <= 0)
                {
                    finished = 1;
                    m_borts[i].m_reloadTimer = 0;
                    for (item = 0; item < m_cannonCount; ++item)
                    {
                        if (i == m_guns[item].m_bort)
                            LoadCannon(item);
                    }
                    if (!m_initialReloadPending && previousReloadTimer > 0 && m_ship->m_isPlayer == 1)
                    {
                        switch (i)
                        {
                            case 1:
                                strcpy(m_message, g_strGunReadyLeft);
                                break;
                            case 3:
                                strcpy(m_message, g_strGunReadyRight);
                                break;
                        }
                    }
                }
            }
        }
        if (finished)
            m_initialReloadPending = 0;

        int inactiveNoAmmo = 0;
        int inactive = 0;
        for (i = 0; i < m_cannonCount; ++i)
        {
            if (ammo <= 0 && !m_guns[i].m_active)
                ++inactiveNoAmmo;
            if (!m_guns[i].m_active)
                ++inactive;
            if (m_guns[i].m_firing > 0)
            {
                m_guns[i].m_timer -= (int)dtime;
                if (m_guns[i].m_timer <= 0)
                {
                    m_guns[i].m_firing = 0;
                    FireSingleCannon(i);
                }
            }
        }
        if (m_ship->m_isPlayer != 1 && ammo < inactive)
            inactiveNoAmmo = m_cannonCount;

        if (inactiveNoAmmo == m_cannonCount)
        {
            for (i = 0; i < 4; ++i)
            {
                if ((int)m_ship->GetItemCount(g_cannonballs[i]) >= m_cannonCount)
                {
                    if (m_ship->m_isPlayer != 1)
                    {
                        m_api->Send_Message(2028, m_id, 0, g_strFormatS, strlen(g_cannonballs[i]) + 1,
                                            g_cannonballs[i]);
                        if (!strlen(m_ship->m_ammoName))
                            m_bortsLoaded = 1;
                        strcpy(m_ship->m_ammoName, g_cannonballs[i]);
                    }
                    else
                    {
                        if (!strlen(m_ship->m_ammoName))
                            m_bortsLoaded = 1;
                        m_api->Send_Message(2028, m_navigatorId, 0, g_strFormatS_2, strlen(g_cannonballs[i]) + 1,
                                            g_cannonballs[i]);
                    }
                    break;
                }
            }
        }

        if ((m_ship->m_isPlayer == 0 || m_ship->m_isPlayer == 2) && (m_ship->m_flags & 2))
        {
            m_autoFireTimer -= (int)dtime;
            if (m_autoFireTimer < 0)
            {
                m_autoFireTimer = rand() % 1000 + 700;
                for (i = 0; i < 5; ++i)
                    m_borts[i].m_targetDistance = 100000.0f;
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
