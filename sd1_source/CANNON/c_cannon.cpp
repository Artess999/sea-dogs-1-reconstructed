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
#include "game_codes.h"

static const char g_traceCannonInit[] = "Cannon Init";
static const char g_traceCannonExecute[] = "CANNON::Execute(DWORD dtime)";
static const char g_traceCannonProcessMessageData[] = "CANNON::ProcessMessage(LPBYTE pMData)";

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

CANNON::CANNON()
{
    m_api = 0;
    m_dispatch = 0;
    m_dispatch2 = 0;
    m_soundService = 0;
    m_renderService = 0;
    m_ship = 0;
    m_flagship = 0;
    m_fortShots = 0;
    m_bortsLoaded = 0;
    m_cannonCount = 0;
    m_ready = 0;
    m_soundHandle = -1;
    m_teamFlags = 0;
    m_fireRangeMod = 1.0f;
    m_targetCount = 0;
    m_aimTargetId = -1;
}

BOOL CANNON::Init(void *api)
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
        m_dispatch = (VAPI_DISPATCH_OBJECT *)m_api->GetCoreInterface(-1);
        if (!m_dispatch)
            return 0;
        g_keyTable = (KEY_TABLE *)VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_CORE_GET_CONTROLS, 5, 0, 0);
        m_dispatch2 =
            (VAPI_DISPATCH_OBJECT *)VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_CORE_GET_INTERFACE, 5, 0, 0);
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
        strcpy(m_lastAmmoName, "n");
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
        m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_CREATED, 15, 4);
        m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_DELETED, 15, 4);
        m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_CREATED, 15, 8);
        m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_DELETED, 15, 8);
        m_flagship = 0;
        memset(m_targets, 0, sizeof(m_targets));
        int loopIndex;
        for (loopIndex = 0; loopIndex < (int)(CANNON_TARGET_CAPACITY); ++loopIndex)
        {
            m_targets[loopIndex].id = -1;
            m_targets[loopIndex].ship = 0;
        }
        m_targetCount = 0;
        int countTotal = m_api->GetEntityCount();
        GAME_ENTITY *entityDescriptorValue;
        for (loopIndex = 0; loopIndex < countTotal; ++loopIndex)
        {
            entityDescriptorValue = (GAME_ENTITY *)m_api->GetEntityByIndex(loopIndex);
            if (entityDescriptorValue && (entityDescriptorValue->m_categoryFlags & 0x0C))
                Add_Object((long)entityDescriptorValue->m_id);
        }
        m_usingKnippels = 0;
        m_planeId = -1;
        m_autoFireTimer = rand() % 1000 + 700;
        m_bortsLoaded = 1;
        m_initialReloadPending = 1;
        for (int lightArrayPos = 0; lightArrayPos < CANNON_LIGHT_COUNT; ++lightArrayPos)
            InitLight(lightArrayPos);
        m_world.LoadAll();

        int skillKeyIndex = m_world.FindSkill("reloadspeed");
        if (skillKeyIndex >= 0)
        {
            m_reloadUpgrade = m_world.m_skills[skillKeyIndex].m_upgradePerPoint;
            m_reloadMin = m_world.m_skills[skillKeyIndex].m_minValue;
        }
        skillKeyIndex = m_world.FindSkill("accuracy");
        if (skillKeyIndex >= 0)
            m_accuracyUpgrade = m_world.m_skills[skillKeyIndex].m_upgradePerPoint;
        skillKeyIndex = m_world.FindSkill("coordination");
        if (skillKeyIndex >= 0)
        {
            m_coordinationUpgrade = m_world.m_skills[skillKeyIndex].m_upgradePerPoint;
            m_coordinationMin = m_world.m_skills[skillKeyIndex].m_minValue;
            m_coordinationMax = m_world.m_skills[skillKeyIndex].m_maxValue;
        }
        LoadWeaponTypes();
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonInit);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonInit);
        throw;
    }
}


long CANNON::ProcessMessage(LPBYTE pMData)
{
    try
    {
        if (!pMData)
            return 0;

        MESSAGE_PAYLOAD_CURSOR payloadIterator;
        payloadIterator.SetPosition(&((MESSAGE_CURSOR *)pMData)->head.id);
        MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pMData)->head;
        payloadIterator.SkipWords(4);
        dword msgValue;
        dword reservedData;
        CVECTOR aimDirection;
        CVECTOR shotPos;
        long gunType;
        float spread;
        float fireTime;
        switch ((int)messageHead.type)
        {
            case MSG_CANNON_SET_AMMO:
            {
                m_ship = m_owner;
                msgValue = payloadIterator.PeekWord();
                payloadIterator.SkipWords(1);
                if (m_ship && strlen(payloadIterator.PeekText())
                    && _strcmpi(payloadIterator.PeekText(), m_ship->m_ship.m_ammoName))
                    UnloadCannons();
                if (strlen(payloadIterator.PeekText()))
                {
                    IDF idf;
                    if (idf.Open("resource\\worlds\\goods.idf"))
                    {
                        int recordIndex = idf.FindRecord("name", payloadIterator.PeekText());
                        const char *rangeModifier = idf.FindField(recordIndex, "firerange_modificator");
                        m_fireRangeMod = rangeModifier ? (float)strtod(rangeModifier, 0) : 1.0f;
                        idf.Close();
                        if (m_ship && m_ship->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
                            m_api->Send_Message(MSG_NAVIGATOR_SET_MAP_SCALE, m_navigatorId, m_id, "f",
                                                GetMaximumDistance());
                    }
                }
                break;
            }
            case MSG_ENGINE_REFRESH_ENTITY:
                m_preserveReload = 1;
                break;
            case MSG_CANNON_ACCEPT_STATE:
                m_ready = 0;
                AcceptStateChanges();
                break;
            case MSG_ENGINE_SET_DATA:
            {
                reservedData = payloadIterator.PeekWord();
                payloadIterator.SkipWords(1);
                msgValue = payloadIterator.PeekWord();
                payloadIterator.SkipWords(1);
                shotPos = payloadIterator.PeekVector();
                payloadIterator.SkipWords(3);
                msgValue = payloadIterator.PeekWord();
                payloadIterator.SkipWords(1);
                aimDirection = payloadIterator.PeekVector();
                payloadIterator.SkipWords(3);
                gunType = (long)payloadIterator.PeekWord();
                payloadIterator.SkipWords(1);
                spread = payloadIterator.PeekFloat();
                payloadIterator.SkipWords(1);
                fireTime = payloadIterator.PeekFloat();
                payloadIterator.SkipWords(1);
                AddCannon(shotPos, aimDirection, (long)msgValue, gunType, spread, fireTime);
                break;
            }
            case MSG_ENGINE_EVENT:
            {
                switch ((int)messageHead.command)
                {
                    case ENGINE_EVENT_ENTITY_CREATED:
                        msgValue = payloadIterator.PeekWord();
                        payloadIterator.SkipWords(1);
                        msgValue = payloadIterator.PeekWord();
                        payloadIterator.SkipWords(1);
                        Add_Object((long)msgValue);
                        break;
                    case ENGINE_EVENT_ENTITY_DELETED:
                        msgValue = payloadIterator.PeekWord();
                        payloadIterator.SkipWords(1);
                        msgValue = payloadIterator.PeekWord();
                        payloadIterator.SkipWords(1);
                        Del_Object((long)msgValue);
                        break;
                }
                break;
            }
            case MSG_CANNON_SYNC_STATE:
                msgValue = payloadIterator.PeekWord();
                payloadIterator.SkipWords(1);
                break;
            default:
                break;
        }
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonProcessMessageData);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonProcessMessageData);
        throw;
    }
}


long CANNON::Execute(dword dtime)
{
    try
    {
        int i;
        int player;
        int item;
        m_gunReadyTimer -= (int)dtime;
        if (m_gunReadyTimer <= 0)
            m_gunReadyTimer = 0;
        if (m_ready && m_ship)
            m_ship = m_owner;
        if (!m_flagship)
            m_flagship = (PLAYER *)VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_CORE_GET_PLAYER, 5, 0, 0);

        if (m_ship)
        {
            if (m_ship->m_ship.m_crewCur < m_ship->m_ship.m_minCrew && m_ship->m_ship.m_minCrew)
            {
                float reloadFactor = (1.0f - (float)m_ship->m_ship.m_crewCur / m_ship->m_ship.m_minCrew)
                                     + (1.0f - (float)m_ship->m_ship.m_crewCur / m_ship->m_ship.m_minCrew) + 1.0f;
                int reloadDelay = (int)(reloadFactor * m_weaponTypes[m_ship->m_ship.m_weaponIndex].reloadTime);
                int changed = 0;
                for (int side = 0; side < (int)(CANNON_BORT_COUNT); ++side)
                {
                    if (reloadDelay != m_borts[side].m_reloadTime)
                    {
                        changed = 1;
                        m_borts[side].m_reloadTime = reloadDelay;
                        m_borts[side].m_reloadTimer =
                            (int)((1.0f - m_ship->m_borts[side].m_progress) * ((float)reloadDelay - m_reloadReduction));
                    }
                }
                if (changed)
                    CalculateAllSkills();
            }
        }

        if (m_ship)
        {
            if (_strcmpi(m_lastAmmoName, m_ship->m_ship.m_ammoName))
            {
                UnloadCannons();
                strcpy(m_lastAmmoName, m_ship->m_ship.m_ammoName);
                if (m_ship->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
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
            m_targetId = m_api->FindEntityByName("target", 0);
        if (m_cameraId < 0)
            m_cameraId = m_api->FindEntityByName("camera_follow", 0);
        if (m_planeId < 0)
            m_planeId = m_api->FindEntityByName("plane", 0);
        if (m_navigatorId < 0)
            m_navigatorId = m_api->FindEntityByName("navigator", 0);
        if (m_fortCannonId < 0)
            m_fortCannonId = m_api->FindEntityByName("fort_cannon", 0);
        if (m_fortId < 0)
            m_fortId = m_api->FindEntityByName("fort", 0);
        if (!m_fortShots && m_fortCannonId > 0)
        {
            m_fortShotCount =
                (dword)m_api->Send_Message(MSG_FORT_CANNON_GET_SHOTS, m_fortCannonId, 0, "l", &m_fortShots);
        }
        m_aimTargetId = -1;
        for (int lampId = 0; lampId < (int)(CANNON_LIGHT_COUNT); ++lampId)
            m_lights[lampId].Update(dtime);

        if (m_manualAim && m_ship)
        {
            int hit = 0;
            int camUsable = 1;
            GAME_ENTITY *camera = (GAME_ENTITY *)m_api->GetEntity(m_cameraId);
            if (!camera)
                return 0;
            int bort = GetBortFromAngle(NormalizeAngleF(camera->m_angles.y - m_angles.y));
            if (!CheckAngleX(bort, camera->m_angles.x))
                camUsable = 0;
            int gunIndex = GetFirstCannonIdxFromBort(bort);
            if (gunIndex < 0)
            {
                camUsable = 0;
            }
            m_api->Send_Message(MSG_CAMERA_SET_AIM_STATE, m_cameraId, -1, "l", bort >= 0 && camUsable);
            if (camUsable)
            {
                GAME_ENTITY *entityPtr;
                CVECTOR gunMuzzle;
                float dx;
                float trajectory;
                GAME_ENTITY *shooterEntity;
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
                firingArc = CalculateAngleForCannon(bort, camera->m_angles.x);
                maxRange = m_borts[bort].m_fireRange * m_fireRangeMod;
                cosComponent = (float)cos(-firingArc);
                sinValue = (float)sin(-firingArc);
                gunMuzzle = m_guns[gunIndex].m_localPosition;
                gravity = -4.9f;
                gunPosHeight = gunMuzzle.x * m_matrix.m[1] + gunMuzzle.y * m_matrix.m[5] + gunMuzzle.z * m_matrix.m[9]
                               + m_matrix.m[13];
                trajectory =
                    ((float)sqrt(gunPosHeight * cosComponent * cosComponent * (-4.0f * gravity) / (maxRange * maxRange)
                                 + (sinValue * cosComponent) * (sinValue * cosComponent))
                     + sinValue * cosComponent)
                        / (-2.0f * gravity / (maxRange * maxRange))
                    + 0.1f;
                m_aimPointX = (float)(cos(1.5707963267948966 - camera->m_angles.y) * trajectory + m_matrix.m[12]);
                m_aimPointZ = (float)(sin(1.5707963267948966 - camera->m_angles.y) * trajectory + m_matrix.m[14]);
                aimPos.x = m_aimPointX;
                aimPos.y = 0.1f;
                aimPos.z = m_aimPointZ;
                zeroPoint.x = 0.0f;
                zeroPoint.y = 0.0f;
                zeroPoint.z = 0.0f;
                for (i = 0; i < m_targetCount; ++i)
                {
                    if (m_ship->m_profile.m_nodeHandle != m_targets[i].id && m_targets[i].id != m_fortId)
                    {
                        entityPtr = (GAME_ENTITY *)m_api->GetEntity(m_targets[i].id);
                        if (entityPtr)
                        {
                            dx = entityPtr->m_pos.x - m_aimPointX;
                            dz = entityPtr->m_pos.z - m_aimPointZ;
                            targetDist2 = dz * dz + dx * dx;
                            if (targetDist2 <= 1.0f)
                            {
                                m_aimTargetId = m_targets[i].id;
                                hit = 1;
                                break;
                            }
                        }
                    }
                }
                cosSight = (float)cos(1.5707963267948966 - camera->m_angles.y);
                sinVertical = (float)sin(1.5707963267948966 - camera->m_angles.y);
                shooterEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_ship->m_profile.m_nodeHandle);
                if (shooterEntity)
                {
                    shooterLocation.x = shooterEntity->m_pos.x;
                    shooterLocation.y = shooterEntity->m_pos.y;
                    shooterLocation.z = shooterEntity->m_pos.z;
                    if (trajectory > 0.0f && m_fortId >= 0)
                    {
                        for (i = 0; i < m_fortShotCount; ++i)
                        {
                            if (m_fortShots[i].m_health > 0.0f)
                            {
                                float shotDist = trajectory;
                                while (shotDist >= 0.0f)
                                {
                                    float raySampleX = shotDist * cosSight + m_matrix.m[12];
                                    float probeZ = shotDist * sinVertical + m_matrix.m[14];
                                    dx = m_fortShots[i].pos.x - raySampleX;
                                    dz = m_fortShots[i].pos.z - probeZ;
                                    float shotDistanceSq = dz * dz + dx * dx;
                                    if (shotDistanceSq <= 0.6f)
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
            m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, m_targetId, 0, "ll", bort >= 0 && camUsable, hit);
        }

        if (!m_ready)
        {
            AcceptStateChanges();
            return 0;
        }

        int ammo = m_ship->GetItemCount(m_ship->m_ship.m_ammoName);
        int finished = 0;
        for (i = 0; i < (int)(CANNON_BORT_COUNT); ++i)
        {
            m_ship->m_borts[i].m_progress =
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
                    if (!m_initialReloadPending && previousReloadTimer > 0
                        && m_ship->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
                    {
                        switch (i)
                        {
                            case 1:
                                strcpy(m_message, "gunreadyleft");
                                break;
                            case 3:
                                strcpy(m_message, "gunreadyright");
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
        if (m_ship->m_profile.m_isPlayer != PLAYER_KIND_HUMAN && ammo < inactive)
            inactiveNoAmmo = m_cannonCount;

        if (inactiveNoAmmo == m_cannonCount)
        {
            for (i = 0; i < CANNON_AMMO_TYPE_COUNT; ++i)
            {
                if ((int)m_ship->GetItemCount(g_cannonballs[i]) >= m_cannonCount)
                {
                    if (m_ship->m_profile.m_isPlayer != PLAYER_KIND_HUMAN)
                    {
                        m_api->Send_Message(MSG_CANNON_SET_AMMO, m_id, 0, "s", strlen(g_cannonballs[i]) + 1,
                                            g_cannonballs[i]);
                        if (!strlen(m_ship->m_ship.m_ammoName))
                            m_bortsLoaded = 1;
                        strcpy(m_ship->m_ship.m_ammoName, g_cannonballs[i]);
                    }
                    else
                    {
                        if (!strlen(m_ship->m_ship.m_ammoName))
                            m_bortsLoaded = 1;
                        m_api->Send_Message(MSG_CANNON_SET_AMMO, m_navigatorId, 0, "s", strlen(g_cannonballs[i]) + 1,
                                            g_cannonballs[i]);
                    }
                    break;
                }
            }
        }

        player = m_ship->m_profile.m_isPlayer;
        if ((player == PLAYER_KIND_NPC || player == PLAYER_KIND_AI) && ((byte)m_ship->m_state & 2))
        {
            m_autoFireTimer -= (int)dtime;
            if (m_autoFireTimer < 0)
            {
                m_autoFireTimer = rand() % 1000 + 700;
                for (i = 0; i < (int)(CANNON_BORT_COUNT); ++i)
                    m_borts[i].m_targetDistance = 100000.0f;
                Fire();
            }
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonExecute);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonExecute);
        throw;
    }
}
