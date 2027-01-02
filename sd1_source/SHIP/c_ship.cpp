#define CVECTOR_INLINE_CTOR
#define CVECTOR_PAREN_LENGTH
#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define CVECTOR_FLOAT_REVERSE
#include "SHIP.h"
#include "alphablender_item.h"

static const char g_traceShipExecuteZeroLogic[] = "SHIP::Execute(...)state.enemy_id:zero logic pointer";
static const char g_traceShipAdvancedExecute[] = "SHIP::AdvancedExecute(DWORD dtime)";
static const char g_traceShipCriticalHit[] = "SHIP::CriticalHit(PLAYER *iam, PLAYER *enemy, CVECTOR pnt)";

static inline SHIP_MESH_VERTEX *ShipMeshVertices(void *verts)
{
    return reinterpret_cast<SHIP_MESH_VERTEX *>(verts);
}

BOOL SHIP::Init(void *apiPtr)
{
    VAPI *api = (VAPI *)apiPtr;

    m_api = api;
    if (!api)
        return 0;
    g_log = (LOG *)api->GetLog();

    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderService)
        return 0;

    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    VAPI *dispatch = (VAPI *)m_api->GetCoreInterface(-1);
    if (!dispatch)
        return 0;
    m_controls = (KEY_TABLE *)dispatch->Send_Message(MSG_CORE_GET_CONTROLS, 0, 0, (char *)g_controlsBuffer);

    m_state.m_speed = CVECTOR(0.0f);
    m_state.m_angSpeed = CVECTOR(0.0f);
    m_waveDamping = CVECTOR(0.0f);
    m_waveAngularDamping = CVECTOR(0.0f);

    m_flags = 0x11;
    m_categoryFlags = 20;
    m_state.m_timeAccum = 0.0f;
    unk_4790 = 0;
    m_state.m_steer = 0.0f;
    m_state.m_sailState = 0.0f;
    m_state.m_forwardDrag = 0.01f;
    m_state.m_secondaryDrag = 0.04f;
    m_state.m_turnDrag = 0.2f;
    m_state.m_mass = 0.5f;
    m_state.m_windForceScale = 0.002f;
    m_state.unk_1C = 0.0707f;
    m_state.m_flags = 0;
    unk_4750 = 1.0f;
    m_waypointTurnDir = 0.0f;
    unk_475C = 0;
    unk_4760 = 0;
    m_waypointCount = 0;
    m_requestNavigator = 1;
    m_state.m_entityId = -1;
    m_state.m_enemyId = -1;
    m_waveDrift = CVECTOR(0.0f);
    m_avoidingEnemy = 0;
    m_collisionState = 9.0e9f;
    m_entries = 0;
    m_entryCount = 0;

    m_alphablenderHandle = m_api->FindEntityByName("alphablender", 0);

    VAPI *mainDispatch = (VAPI *)m_api->GetCoreInterface(-1);
    m_mainPlayer = (PLAYER *)mainDispatch->Send_Message(MSG_CORE_GET_PLAYER, 0, -1, 0);

    m_explosionHandle = m_api->FindEntityByName("explosion_x", 0);
    if (m_explosionHandle == -1)
        m_explosionHandle = m_api->CreateEntityDefault("explosion_x", 34, 0);

    m_coordinator = (COORDINATOR *)m_api->GetEntity(m_api->FindEntityByName("coordinator", 0));
    m_spawnSettleCounter = 0;

    ENGINE_CONFIG *env = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (!env)
        return 0;

    m_path = new LOCALIZED_PATH(g_pathSub, g_pathLogic, env->language);
    if (!m_path)
        return 0;

    m_path->ResolveKey(m_textHoldFull, "ship_holdisfull");
    m_path->ResolveKey(m_textYouGot, "ship_yougot");
    m_path->ResolveKey(m_textDestroy, "ship_destroy");
    m_path->ResolveKey(m_textExp, "ship_exppoints");
    m_path->ResolveKey(m_textCritical, "ship_critical_hit");

    memset(m_goodsNames, 0, sizeof(m_goodsNames));

    {
        IDF idf;
        if (idf.Open("resource\\worlds\\goods.idf"))
        {
            char pathBuffer[MAX_PATH];
            for (int goodsIndex = 0; goodsIndex < SHIP_GOODS_COUNT; ++goodsIndex)
            {
                const char *goodsName = idf.FindField(goodsIndex, "FileName");
                if (!goodsName)
                    break;
                sprintf(pathBuffer, "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.nme", env->language, goodsName);
                FILE *goodsFile = fopen(pathBuffer, "rb");
                if (goodsFile)
                {
                    fread(m_goodsNames[goodsIndex], sizeof(m_goodsNames[goodsIndex]), 1, goodsFile);
                    fclose(goodsFile);
                }
            }
        }
    }

    return 1;
}

long SHIP::Execute(dword delta)
{
    PLAYER *owner = m_owner;
    if (!owner)
        throw "SHIP::Execute(...): zero logic pointer";

    GAME_ENTITY *other = (GAME_ENTITY *)m_api->GetEntity(m_state.m_enemyId);
    if (other && !other->m_owner)
        return 0;

    m_spawnSettleCounter++;
    try
    {
        if (other && other->m_owner)
            strcpy(m_state.m_enemyName, other->m_owner->m_profile.m_name);
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_traceShipExecuteZeroLogic);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceShipExecuteZeroLogic);
        throw;
    }

    other = (GAME_ENTITY *)m_api->GetEntity(m_state.m_entityId);
    if (other && other->m_owner)
        strcpy(m_state.m_entityName, other->m_owner->m_profile.m_name);

    if (m_coordinator && m_mainPlayer && m_mainPlayer == owner)
    {
        dword coordinatorStatus = m_coordinator->GetInt(13);
        if (coordinatorStatus & 8)
        {
            coordinatorStatus &= ~8u;
            m_mainPlayer->m_ship.m_hullCur = m_mainPlayer->m_ship.m_hullMax;
            m_mainPlayer->m_ship.m_hullRatio = 1.0f;
            m_mainPlayer->m_ship.m_crewCur = m_mainPlayer->m_ship.m_crewMax;
            m_mainPlayer->m_ship.m_crewRatio = 1.0f;

            double deadline = 1000000000.0;
            for (int entrySlot = 0; entrySlot < m_entryCount; ++entrySlot)
            {
                if (m_entries[entrySlot].m_type == SHIP_DEF_TYPE_SAIL)
                {
                    m_api->Send_Message(MSG_ENGINE_EVENT, (dword)m_entries[entrySlot].m_entityId, 0, "ls",
                                        SAIL_EVENT_SET_DATE, sizeof(deadline), &deadline);
                }
            }
        }
        if (coordinatorStatus & 0x80)
        {
            coordinatorStatus &= ~0x80u;
            m_mainPlayer->UpdateExperience(rand() + 100);
        }
        if (coordinatorStatus & 0x100)
        {
            coordinatorStatus &= ~0x100u;
            int money = m_mainPlayer->m_profile.m_items[0];
            if (money < 1000000)
                m_mainPlayer->m_profile.m_items[0] = money + 100000;
        }
        m_coordinator->SetInt(13, coordinatorStatus);
    }

    m_damageTimer += delta;

    if (!m_owner || m_owner->m_profile.m_isPlayer != PLAYER_KIND_HUMAN)
    {
        if (m_state.m_flags & 1)
        {
            m_state.m_flags &= ~1u;
            m_api->SetWatcher(0, m_id, 2);
        }
    }
    else if (!(m_state.m_flags & 1))
    {
        m_state.m_flags = 1;
        m_api->SetWatcher(1, m_id, 2);
    }

    PLAYER *repairTarget = m_owner;
    if (repairTarget && m_mainPlayer && repairTarget->m_ship.m_hullRatio < 1.0f)
    {
        if (1.5f / (fabsf((float)repairTarget->GetStat(1)) + 1.0f) <= repairTarget->m_ship.m_hullRatio)
        {
            if (m_lastDate != 0.0)
            {
                double date = m_mainPlayer->m_date.m_time.SerialValue();
                if (date - m_lastDate > 0.0)
                {
                    double power = (repairTarget->m_ship.m_crewCur * 0.7f) * ((date - m_lastDate) * 372.0);
                    double repairValue = repairTarget->GetStat(1) * 0.44444445f;
                    repairValue = ((float)repairValue > 5.0f) ? 5.0f : (float)repairValue;
                    repairValue = repairValue * power;
                    if ((double)repairTarget->m_ship.m_hullCur + repairValue > (double)repairTarget->m_ship.m_hullMax)
                        repairValue = (double)(repairTarget->m_ship.m_hullMax - repairTarget->m_ship.m_hullCur);
                    repairValue = repairValue * 0.1f;
                    m_state.m_plankCredit += (double)repairTarget->TakeGoods(
                        "Planks", (int)ceil(repairValue - m_state.m_hullRepairFraction));
                    if (repairValue > m_state.m_plankCredit)
                        repairValue = m_state.m_plankCredit;
                    m_state.m_plankCredit -= repairValue;

                    repairTarget->m_ship.m_hullCur +=
                        (int)(repairValue * 9.99999985098839 + m_state.m_hullRepairFraction);
                    m_state.m_hullRepairFraction =
                        repairValue * 9.99999985098839 + m_state.m_hullRepairFraction
                        - TruncToDouble((int)(repairValue * 9.99999985098839 + m_state.m_hullRepairFraction));

                    if (repairTarget->m_ship.m_hullCur >= repairTarget->m_ship.m_hullMax)
                    {
                        repairTarget->m_ship.m_hullCur = repairTarget->m_ship.m_hullMax;
                        m_state.m_hullRepairFraction = 0.0;
                    }
                    repairTarget->m_ship.m_hullRatio =
                        (double)repairTarget->m_ship.m_hullCur / (double)repairTarget->m_ship.m_hullMax;
                }
                m_lastDate = date;
            }
            else
            {
                m_lastDate = m_mainPlayer->m_date.m_time.SerialValue();
            }
        }
    }

    if (m_spawnSettleCounter == 2)
    {
        for (int settleIteration = 0; settleIteration < 200; ++settleIteration)
        {
            m_renderService->UpdateEntityTransform(m_id);
            m_state.m_pos = CVECTOR(m_value[0], m_value[1], m_value[2]);
            m_state.m_ang = CVECTOR(m_value[3], m_value[4], m_value[5]);
            WaveMotion(0.03f);
            m_value[0] = m_state.m_pos.x;
            m_value[1] = m_state.m_pos.y;
            m_value[2] = m_state.m_pos.z;
            m_value[3] = m_state.m_ang.x;
            m_value[4] = m_state.m_ang.y;
            m_value[5] = m_state.m_ang.z;
        }
    }

    {
        for (int timeRemaining = (int)delta; timeRemaining >= 0; timeRemaining -= 1700)
        {
            AdvancedExecute((timeRemaining > 1700) ? 1700u : (dword)timeRemaining);
        }
    }

    return 1;
}

struct SHIP_ITEM_QUERY
{
    int m_goodsIndex;
    float m_defaults[SHIP_FIRE_RANGE_TIER_COUNT];
};

static inline float ShipVecLength(const CVECTOR &vec)
{
    return sqrt(~vec);
}

int SHIP::AdvancedExecute(dword dtime)
{
    try
    {
        if (ShipVecLength(m_state.m_pos - CVECTOR(m_value[0], m_value[1], m_value[2])) > m_radius * 4.0f)
            m_spawnSettleCounter = 0;

        m_state.m_pos = CVECTOR(m_value[0], m_value[1], m_value[2]);
        m_state.m_ang = CVECTOR(m_value[3], m_value[4], m_value[5]);

        PLAYER *player = m_owner;
        if (player)
        {
            m_state.m_windForceScale = 0.002f;

            float crewStrength = 1.0f;
            if (player->m_ship.m_crewCur < player->m_ship.m_minCrew)
                crewStrength = 1.0f
                               - (float)(player->m_ship.m_minCrew - player->m_ship.m_crewCur) * 0.8f
                                     / (float)player->m_ship.m_minCrew;

            float hullFactor = 1.0f;
            if (player->m_ship.m_hullRatio < 0.5f)
                hullFactor = player->m_ship.m_hullRatio * 0.4f + 0.8f;

            float rigState = (player->m_rig.m_rigRatio + 0.1f) * 0.90909088f;
            m_state.m_forwardDrag = m_baseSpeedDrag / (rigState * hullFactor);
            m_state.m_secondaryDrag = m_baseSecondaryDrag / (rigState * hullFactor * crewStrength);
            m_state.m_turnDrag = m_baseTurnDrag / ((rigState * hullFactor * crewStrength + 1.0f) * 0.5f);

            if (player->m_ship.m_hullCur > 0)
            {
                if ((byte)rand() == 0xFF)
                    m_soundService->PlaySoundByName("ship_sound", (dword)&m_state.m_pos, 0);

                if (fabs(m_state.m_ang.x) > 0.7 || fabs(m_state.m_ang.z) > 0.7 || m_state.m_pos.y > 0.5f
                    || m_state.m_pos.y < -0.5f)
                {
                    m_state.m_ang.z = 0.0f;
                    m_state.m_ang.x = 0.0f;
                    m_state.m_pos.y = 0.0f;
                    m_state.m_speed = CVECTOR(0.0f);
                    m_state.m_angSpeed = CVECTOR(0.0f);
                    m_waveDamping = CVECTOR(0.0f);
                    m_waveAngularDamping = CVECTOR(0.0f);
                    m_value[3] = 0.0f;
                    m_value[5] = 0.0f;
                    m_renderService->UpdateEntityTransform(m_id);
                }

                IDF idf;
                bool opened = false;
                int cargoAmount = 0;
                dword itemId = m_api->FindEntityByName("item", 0);
                while (itemId != -1)
                {
                    GAME_ENTITY *item = (GAME_ENTITY *)m_api->GetEntity(itemId);
                    float distToItem =
                        sqrt(~CVECTOR(item->m_matrix.m30 - m_matrix.m30, item->m_matrix.m31 - m_matrix.m31,
                                      item->m_matrix.m32 - m_matrix.m32));
                    if (distToItem < m_radius)
                    {
                        int clearIndex;
                        if (!opened)
                        {
                            idf.Open("resource\\worlds\\goods.idf");
                            opened = true;
                            for (int goodsTypeIndex = 0; goodsTypeIndex < PLAYER_GOODS_CAPACITY; ++goodsTypeIndex)
                            {
                                const char *fieldName = idf.FindField(goodsTypeIndex, "name");
                                if (!fieldName)
                                    break;
                                int goodsType;
                                int goodsWeight;
                                sscanf(idf.FindField(goodsTypeIndex, "type"), "%d", &goodsType);
                                sscanf(idf.FindField(goodsTypeIndex, "weight"), "%d", &goodsWeight);
                                if (goodsType != GOODS_TYPE_AMMUNITION)
                                {
                                    cargoAmount += player->m_ship.m_goods[goodsTypeIndex] * goodsWeight;
                                }
                                else
                                {
                                    cargoAmount +=
                                        (int)((float)player->m_ship.m_goods[goodsTypeIndex] * goodsWeight * 0.05f);
                                }
                            }
                        }

                        SHIP_ITEM_QUERY query;
                        query.m_defaults[0] = 0.3f;
                        query.m_defaults[1] = 0.7f;
                        query.m_defaults[3] = 0.0f;
                        query.m_defaults[2] = 0.1f;
                        int amount;
                        m_api->Send_Message(MSG_ENGINE_EVENT, itemId, 0, "ll", &query.m_goodsIndex, &amount);
                        int itemWeight;
                        sscanf(idf.FindField(query.m_goodsIndex, "weight"), "%d", &itemWeight);

                        if (cargoAmount + amount * itemWeight > m_state.m_cargoCapacity)
                        {
                            int tailSlot;
                            for (tailSlot = 0; tailSlot < (int)(SHIP_TAIL_ITEM_COUNT); ++tailSlot)
                            {
                                if (itemId == m_tailIds[tailSlot])
                                    break;
                            }
                            if (tailSlot < SHIP_TAIL_ITEM_COUNT)
                            {
                                itemId = m_api->SelectNextEntity();
                                continue;
                            }
                            int holdMsg = (int)m_api->FindEntityByName("message_terminal", 0);
                            if (holdMsg >= 0)
                            {
                                sprintf(m_formatBuffer, m_textHoldFull, m_goodsNames[query.m_goodsIndex]);
                                m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)holdMsg, 0, "s",
                                                    (dword)(strlen(m_formatBuffer) + 1), m_formatBuffer);
                            }
                            for (tailSlot = 0; tailSlot < (int)(SHIP_TAIL_ITEM_COUNT); ++tailSlot)
                            {
                                if (m_tailIds[tailSlot] == -1)
                                {
                                    m_tailIds[tailSlot] = itemId;
                                    break;
                                }
                            }
                        }
                        else
                        {
                            for (clearIndex = 0; clearIndex < (int)(SHIP_TAIL_ITEM_COUNT); ++clearIndex)
                                m_tailIds[clearIndex] = -1;
                            player->m_ship.m_goods[query.m_goodsIndex] += amount;
                            if (m_state.m_flags & 1)
                            {
                                m_soundService->PlaySoundByName("ship_item", (dword)&m_state.m_pos, 0);
                                m_soundService->PlaySoundByName("catch", 0, 0);
                                int successMsg = (int)m_api->FindEntityByName("message_terminal", 0);
                                if (successMsg >= 0)
                                {
                                    sprintf(m_formatBuffer, m_textYouGot, amount, m_goodsNames[query.m_goodsIndex]);
                                    m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)successMsg, 0, "s",
                                                        (dword)(strlen(m_formatBuffer) + 1), m_formatBuffer);
                                }
                            }
                            m_api->Send_Command(MSG_ENGINE_DELETE_ENTITY, 0, itemId, (char *)0);
                        }
                    }
                    itemId = m_api->SelectNextEntity();
                }
                if (opened == true)
                    idf.Close();
            }
        }

        Move((float)dtime * 0.001f);

        if (fabs(m_state.m_angSpeed.y) > 0.02f)
        {
            if (m_rotateSoundHandle == -1)
                m_rotateSoundHandle = m_soundService->PlaySoundByName("ship_rotate", (dword)&m_state.m_pos, 0);
        }
        else if (m_rotateSoundHandle != -1)
        {
            m_rotateSoundHandle = -1;
        }

        if (m_stormRemaining > 0.0)
        {
            m_stormRemaining -= (float)dtime * 0.001f;
            m_state.m_ang.z =
                ((float)rand() - 16383.5f) * m_stormStrength * (float)dtime * 0.0000030518511f + m_state.m_ang.z;
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceShipAdvancedExecute);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceShipAdvancedExecute);
        throw;
    }
    return 1;
}

long SHIP::ProcessMessage(dword msg, dword key, dword flags)
{
    switch (msg)
    {
        case WM_KEYUP:
        {
            switch (m_controls->Find(0, key))
            {
                case 1:
                    m_steerRight = 0;
                    break;
                case 0:
                    m_steerLeft = 0;
                    break;
            }
            break;
        }
        case WM_KEYDOWN:
        {
            switch (m_controls->Find(0, key))
            {
                case 2:
                {
                    if (m_state.m_sailLevel < SHIP_SAIL_LEVEL_FULL && !m_soundService->IsSoundPlaying("SetSail"))
                    {
                        m_soundService->PlaySoundByName("SetSail", 0, 0);
                    }
                    m_state.m_sailLevel++;
                    if (m_state.m_sailLevel >= SHIP_SAIL_LEVEL_COUNT)
                        m_state.m_sailLevel = SHIP_SAIL_LEVEL_FULL;
                    m_state.m_flags &= ~0xEu;
                    m_state.m_sailState = (float)m_state.m_sailLevel * 0.5f;
                    for (int entryIndex = 0; entryIndex < m_entryCount; ++entryIndex)
                    {
                        if (m_entries[entryIndex].m_type == SHIP_DEF_TYPE_SAIL)
                        {
                            char sailFlag;
                            int subtype = m_entries[entryIndex].m_subtype;
                            switch (m_state.m_sailLevel)
                            {
                                case SHIP_SAIL_LEVEL_FURLED:
                                    sailFlag = 1;
                                    break;
                                case SHIP_SAIL_LEVEL_HALF:
                                    sailFlag = (subtype == SHIP_SAIL_SUBTYPE_LOWER_SAIL
                                                || subtype == SHIP_SAIL_SUBTYPE_LOWER_SAIL_ALT)
                                                   ? 1
                                                   : 0;
                                    break;
                                default:
                                    sailFlag = 0;
                                    break;
                            }
                            m_api->Send_Message(MSG_ENGINE_EVENT, m_entries[entryIndex].m_entityId, 0, g_strFormatLong,
                                                sailFlag ? SAIL_EVENT_TRANSITION_FORWARD
                                                         : SAIL_EVENT_TRANSITION_BACKWARD);
                        }
                    }
                    break;
                }
                case 3:
                {
                    if (m_state.m_sailLevel > SHIP_SAIL_LEVEL_FURLED && !m_soundService->IsSoundPlaying("BreakSail"))
                    {
                        m_soundService->PlaySoundByName("BreakSail", 0, 0);
                    }
                    m_state.m_sailLevel--;
                    if (m_state.m_sailLevel < SHIP_SAIL_LEVEL_FURLED)
                        m_state.m_sailLevel = SHIP_SAIL_LEVEL_FURLED;
                    m_state.m_flags &= ~0xEu;
                    m_state.m_sailState = (float)m_state.m_sailLevel * 0.5f;
                    for (int entryIndex = 0; entryIndex < m_entryCount; ++entryIndex)
                    {
                        if (m_entries[entryIndex].m_type == SHIP_DEF_TYPE_SAIL)
                        {
                            char sailFlag;
                            int subtype = m_entries[entryIndex].m_subtype;
                            switch (m_state.m_sailLevel)
                            {
                                case SHIP_SAIL_LEVEL_FURLED:
                                    sailFlag = 1;
                                    break;
                                case SHIP_SAIL_LEVEL_HALF:
                                    sailFlag = (subtype == SHIP_SAIL_SUBTYPE_LOWER_SAIL
                                                || subtype == SHIP_SAIL_SUBTYPE_LOWER_SAIL_ALT)
                                                   ? 1
                                                   : 0;
                                    break;
                                default:
                                    sailFlag = 0;
                                    break;
                            }
                            m_api->Send_Message(MSG_ENGINE_EVENT, m_entries[entryIndex].m_entityId, 0, g_strFormatLong,
                                                sailFlag ? SAIL_EVENT_TRANSITION_FORWARD
                                                         : SAIL_EVENT_TRANSITION_BACKWARD);
                        }
                    }
                    break;
                }
                case 1:
                    m_steerRight = 1;
                    break;
                case 0:
                    m_steerLeft = 1;
                    break;
            }
            break;
        }
    }
    return 1;
}

bool SHIP::CriticalHit(PLAYER *iam, PLAYER *enemy, CVECTOR pnt)
{
    try
    {
        if (!enemy || !iam)
        {
            return 0;
        }

        int divisor = _strcmpi(enemy->m_ship.m_model, "fort") != 0 ? 200 : 500;
        if (rand() % divisor)
            return 0;

        if (iam && (iam->m_profile.m_isPlayer == PLAYER_KIND_HUMAN || enemy->m_profile.m_isPlayer == PLAYER_KIND_HUMAN))
        {
            m_api->Send_Message(MSG_ENGINE_SET_DATA, m_api->FindEntityByName("message_terminal", 0), 0, "s",
                                strlen(m_textCritical) + 1, m_textCritical);
        }

        m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_explosionHandle, 0, "s", sizeof(pnt), &pnt);

        iam->m_ship.m_crewCur = 0;
        iam->ApplyDamage(3000, SHIP_DAMAGE_HULL);
        enemy->UpdateExperienceFor(iam->m_ship.m_hullMax / 4, iam, 2);

        int diff;
        diff = enemy->m_ship.m_shipClass - iam->m_ship.m_shipClass;
        int multiplier;
        if (diff <= 0)
            multiplier = 1;
        else
            multiplier = diff;
        int exp = multiplier * (iam->m_ship.m_hullMax / 4);

        if (enemy->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
        {
            sprintf(m_formatBuffer, m_textExp, exp);
            m_api->Send_Message(MSG_ENGINE_SET_DATA, m_api->FindEntityByName("message_terminal", 0), 0, "s",
                                strlen(m_formatBuffer) + 1, m_formatBuffer);
        }

        if (iam->m_ship.m_hullCur == 0)
        {
            if ((byte)iam->m_state & 2)
                iam->m_pointers.m_flagship = enemy;

            Sink(iam);

            m_soundService->PlaySoundByName("mast_fall", (dword)&m_state.m_pos, 0);
            srand(GetTickCount());

            GAME_ENTITY *tgt;
            int entrySlot;
            for (entrySlot = 2; entrySlot < m_entryCount; ++entrySlot)
            {
                if (m_entries[entrySlot].m_entityId != -1 && m_entries[entrySlot].m_type == SHIP_DEF_TYPE_MODEL)
                {
                    GAME_ENTITY *src = (GAME_ENTITY *)m_api->GetEntity((dword)m_entries[entrySlot].m_entityId);
                    if (src->m_flags & 8)
                    {
                        tgt = (GAME_ENTITY *)m_api->GetEntity(m_api->CreateEntityDefault("fall", 2, 0));
                        if (!tgt)
                            break;

                        tgt->m_pos.x = src->m_matrix.m30;
                        tgt->m_pos.y = src->m_matrix.m31;
                        tgt->m_pos.z = src->m_matrix.m32;
                        tgt->m_dir.x = src->m_angles.x;
                        tgt->m_dir.y = src->m_angles.y;
                        tgt->m_dir.z = src->m_angles.z;

                        m_api->Send_Message(MSG_ENGINE_SET_DATA, tgt->m_id, 0, "lfffffff", 0x104,
                                            (float)(rand() - 0x7FFF) * 0.00000091555529f, 0.4f,
                                            (float)(rand() - 0x7FFF) * 0.00000091555529f, 0.0f, 0.0f,
                                            (float)(rand() - 0x3FFF) * 0.000009155553f, 0.5f);

                        m_api->UnlinkEntity(src->m_id);
                        m_api->LinkEntity(src->m_id, tgt->m_id);

                        src->m_flags = 0x812;
                        memset(&src->m_pos.x, 0, sizeof(src->m_pos) + sizeof(src->m_dir));

                        tgt->m_boundsA = CVECTOR(0.0f);
                        tgt->m_boundsB = src->m_boundsB;

                        m_entries[entrySlot].m_entityId = -1;
                    }
                }
            }

            for (entrySlot = 2; entrySlot < m_entryCount; ++entrySlot)
            {
                if (m_entries[entrySlot].m_entityId != -1 && m_entries[entrySlot].m_type == SHIP_DEF_TYPE_MODEL
                    && m_entries[entrySlot].m_subtype == SHIP_MODEL_SUBTYPE_RIGGING)
                {
                    GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_entries[entrySlot].m_entityId);
                    if (entity)
                    {
                        m_api->Send_Message(MSG_ALPHABLENDER_DELETE_ITEM_BY_GEO, (dword)m_alphablenderHandle, 0,
                                            (char *)"l", entity->m_handle);
                    }
                    m_api->UnlinkEntity((dword)m_entries[entrySlot].m_entityId);
                    m_api->DeleteEntity((dword)m_entries[entrySlot].m_entityId);
                    m_entries[entrySlot].m_entityId = -1;
                }
            }
        }

        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_traceShipCriticalHit);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceShipCriticalHit);
        throw;
    }
}

void SHIP::Sink(PLAYER *player)
{
    player->m_state &= ~2u;
    m_sinkSoundHandle = m_soundService->PlaySoundByName("ship_sink", (dword)&m_state.m_pos, 1);
    m_soundService->PlaySoundByName("say_ship_sink", 0, 0);

    int goodsIdx[SHIP_GOODS_INDEX_COUNT] = {0, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};
    int keptGoods = 0;

    for (int goodsListIndex = 0; goodsListIndex < (int)(SHIP_GOODS_INDEX_COUNT); ++goodsListIndex)
    {
        int *goodsCount = &player->m_ship.m_goods[goodsIdx[goodsListIndex]];
        if (*goodsCount > 0 && (rand() & 1))
        {
            ++keptGoods;
        }
        else
        {
            *goodsCount = 0;
        }
    }

    int spawnIndex = 0;
    for (int spawnGoodsListIndex = 0; spawnGoodsListIndex < (int)(SHIP_GOODS_INDEX_COUNT); ++spawnGoodsListIndex)
    {
        int goodsIndex = goodsIdx[spawnGoodsListIndex];
        if (player->m_ship.m_goods[goodsIndex] > 0)
        {
            int amount = player->m_ship.m_goods[goodsIndex] * rand() / 0x7FFF + 1;
            dword itemId = m_api->CreateEntityDefault("item", 2, 0);

            float localOffsetX = (float)(rand() - 0x4000) * m_boundsB.x * 0.000030518509f;
            float spreadOffsetZ = spawnIndex * m_boundsB.z;
            float localOffsetZ = spreadOffsetZ * 2.0f / keptGoods - m_boundsB.z;

            float px = (localOffsetZ * m_matrix.m20) + (localOffsetX * m_matrix.m00) + m_matrix.m30;
            float py = (localOffsetZ * m_matrix.m21) + (localOffsetX * m_matrix.m01) + m_matrix.m31;
            float pz = (localOffsetZ * m_matrix.m22) + (localOffsetX * m_matrix.m02) + m_matrix.m32;
            ++spawnIndex;
            m_api->Send_Message(MSG_ENGINE_SET_DATA, itemId, 0, "llfff_fff_fff", goodsIndex, amount, px, py, pz, 0.0f,
                                0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            player->m_ship.m_goods[goodsIndex] = 0;
        }
    }

    for (int entryIndex = 0; entryIndex < m_entryCount; ++entryIndex)
    {
        if (m_entries[entryIndex].m_type == SHIP_DEF_TYPE_SAIL)
            m_api->Send_Message(MSG_ENGINE_EVENT, m_entries[entryIndex].m_entityId, 0, (char *)"l", SAIL_EVENT_RELEASE);
    }
}

void SHIP::HitEffect(float x, float y, float z, char forced)
{
    if (m_smokeHandle == -1 || !m_owner)
        return;

    float hullRatio = m_owner->m_ship.m_hullRatio;
    if (!forced)
    {
        if (hullRatio > 0.5f)
            return;
        if ((float)rand() > (0.5f - hullRatio) * 32767.0f)
            return;
        if ((rand() & 7) != 0)
            return;
    }

    GAME_ENTITY *model = (GAME_ENTITY *)m_api->GetEntity((dword)m_modelId);
    dword modelHandle = model->m_handle;

    float dy = y - model->m_matrix.m31;
    float dx = x - model->m_matrix.m30;
    float dz = z - model->m_matrix.m32;
    float lx = dx * model->m_matrix.m00;
    lx += dy * model->m_matrix.m01;
    lx += dz * model->m_matrix.m02;
    float ly = dz * model->m_matrix.m12;
    ly += dx * model->m_matrix.m10;
    ly += dy * model->m_matrix.m11;
    float lz = dx * model->m_matrix.m20;
    lz += dy * model->m_matrix.m21;
    lz += dz * model->m_matrix.m22;

    m_renderService->SetAnimIndex(modelHandle, 0);
    int groupCount = m_renderService->GetFrameCount(modelHandle);

    int bestGroup = -1;
    int bestTri = -1;
    float bestDist = 1000000000.0f;

    void *verts = 0;
    void *tris = 0;

    for (int trackIndex = 0; trackIndex < groupCount; ++trackIndex)
    {
        GeometryGroup *meshResult =
            (GeometryGroup *)m_renderService->GetTrack((dword)&verts, (dword)&tris, modelHandle, trackIndex);
        if (!meshResult || !verts || !tris)
            continue;

        int triCount = (int)meshResult->m_triangleCount;
        unsigned short (*indices)[3] = reinterpret_cast<unsigned short (*)[3]>(tris);
        SHIP_MESH_VERTEX *meshVertices = ShipMeshVertices(verts);

        for (int triangleIndex = 0; triangleIndex < triCount; ++triangleIndex, ++indices)
        {
            float centroidX =
                (meshVertices[(*indices)[2]].x + meshVertices[(*indices)[0]].x + meshVertices[(*indices)[1]].x)
                * 0.33333334f;
            float centroidY =
                (meshVertices[(*indices)[0]].y + meshVertices[(*indices)[2]].y + meshVertices[(*indices)[1]].y)
                * 0.33333334f;
            float centroidZ =
                (meshVertices[(*indices)[0]].z + meshVertices[(*indices)[2]].z + meshVertices[(*indices)[1]].z)
                * 0.33333334f;

            float dist = (lx - centroidX) * (lx - centroidX) + (ly - centroidY) * (ly - centroidY)
                         + (lz - centroidZ) * (lz - centroidZ);

            if (dist < bestDist)
            {
                bestDist = dist;
                bestGroup = trackIndex;
                bestTri = triangleIndex;
            }
        }
    }

    GeometryGroup *meshResult =
        (GeometryGroup *)m_renderService->GetTrack((dword)&verts, (dword)&tris, modelHandle, bestGroup);
    if (meshResult && verts && tris)
    {
        unsigned short (*indices)[3] = reinterpret_cast<unsigned short (*)[3]>(tris);

        float centroidX =
            (ShipMeshVertices(verts)[indices[bestTri][1]].x + ShipMeshVertices(verts)[indices[bestTri][2]].x
             + ShipMeshVertices(verts)[indices[bestTri][0]].x)
            * 0.33333334f;
        float centroidY =
            (ShipMeshVertices(verts)[indices[bestTri][0]].y + ShipMeshVertices(verts)[indices[bestTri][1]].y
             + ShipMeshVertices(verts)[indices[bestTri][2]].y)
            * 0.33333334f;
        float centroidZ =
            (ShipMeshVertices(verts)[indices[bestTri][0]].z + ShipMeshVertices(verts)[indices[bestTri][1]].z
             + ShipMeshVertices(verts)[indices[bestTri][2]].z)
            * 0.33333334f;

        float worldPosX = centroidZ * model->m_matrix.m20 + centroidX * model->m_matrix.m00
                          + centroidY * model->m_matrix.m10 + model->m_matrix.m30;
        float worldPosY = centroidZ * model->m_matrix.m21;
        worldPosY += centroidX * model->m_matrix.m01;
        worldPosY += centroidY * model->m_matrix.m11;
        worldPosY += model->m_matrix.m31;
        float worldPosZ = centroidY * model->m_matrix.m12 + centroidZ * model->m_matrix.m22
                          + centroidX * model->m_matrix.m02 + model->m_matrix.m32;

        float cosAngle = cos(m_value[4]);
        m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_smokeHandle, 0, "l_l_fff", 600, (rand() & 1) | 0x600,
                            worldPosX, worldPosY, worldPosZ, cosAngle, sin(m_value[4]));
    }
}

void SHIP::UpdateSails()
{
    int entryIndex;
    word flagTexture;
    int idfOpened;
    char pathBuffer[64];

    const char *flagTextureName = "checker.tf";
    idfOpened = m_idf.Open("resource\\worlds\\nations.idf");
    if (m_owner && idfOpened)
    {
        int flagNation = m_owner->m_profile.m_nation;
        const char *flagFieldName = m_idf.FindField(flagNation, "flag");
        if (flagFieldName)
        {
            flagTextureName = flagFieldName;
        }
    }

    flagTexture = (word)m_renderService->LoadTextureResource((dword)flagTextureName);

    for (entryIndex = 0; entryIndex < m_entryCount; ++entryIndex)
    {
        if (m_entries[entryIndex].m_type == SHIP_DEF_TYPE_FLAG)
        {
            m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, m_entries[entryIndex].m_entityId, 0, "bw", 75,
                                (dword)flagTexture);
        }
        if (m_entries[entryIndex].m_type == SHIP_DEF_TYPE_SAIL && idfOpened && m_owner)
        {
            const char *sailBase;
            int nation;
            if (m_entries[entryIndex].m_subtype == SHIP_SAIL_SUBTYPE_EMBLEM && m_owner
                && m_owner->m_profile.m_rankNum > 4)
            {
                nation = m_owner->m_profile.m_nation;
                sailBase = m_idf.FindField(nation, "emb_sail");
            }
            else
            {
                nation = m_owner->m_profile.m_nation;
                sailBase = m_idf.FindField(nation, "sail");
            }
            if (!sailBase)
            {
                sailBase = "pr_prost";
            }
            sprintf(pathBuffer, "%s_dirk.ft", sailBase);
            int textureA = (int)m_renderService->LoadTextureResource((dword)pathBuffer);
            sprintf(pathBuffer, "%s.ft", sailBase);
            int textureB = (int)m_renderService->LoadTextureResource((dword)pathBuffer);
            m_api->Send_Message(MSG_ENGINE_EVENT, m_entries[entryIndex].m_entityId, 0, "lll", SAIL_EVENT_SET_COLORS,
                                (dword)textureB, (dword)textureA);
        }
    }
    m_idf.Close();
}

int SHIP::LoadDef()
{
    PLAYER *player = m_owner;
    int defRecordIndex;
    if (!player)
        return 0;

    if (m_alphablenderHandle >= 0)
        m_alphablenderData =
            (dword)m_api->Send_Message(MSG_ALPHABLENDER_ALLOCATE_ID, (dword)m_alphablenderHandle, m_id, (char *)0);

    int hullMax = player->m_ship.m_hullMax;
    if (hullMax)
        player->m_ship.m_hullRatio = (float)player->m_ship.m_hullCur / (float)hullMax;

    strcpy(m_formatBuffer, "RESOURCE\\DESC\\");
    strcat(m_formatBuffer, player->m_ship.m_model);
    strcat(m_formatBuffer, ".def");

    HANDLE file = CreateFileA(m_formatBuffer, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (file == INVALID_HANDLE_VALUE)
    {
        wsprintfA(g_defErrorBuffer, "missing def file: %s", m_formatBuffer);
        throw g_defErrorBuffer;
    }

    if (m_entries)
        free(m_entries);
    m_entries = 0;
    m_entryCount = 0;

    DWORD bytesRead;
    if (!ReadFile(file, &m_entryCount, sizeof(m_entryCount), &bytesRead, 0) || bytesRead != sizeof(m_entryCount))
    {
        CloseHandle(file);
        m_entryCount = 0;
        return 0;
    }
    m_cannonId = -1;
    if (m_entryCount < 0)
    {
        m_entryCount = 0;
    }
    m_entries = (SHIP_ENTRY *)malloc(sizeof(SHIP_ENTRY) * m_entryCount);
    if (!m_entries)
    {
        CloseHandle(file);
        m_entryCount = 0;
        return 0;
    }
    memset(m_entries, 0, sizeof(SHIP_ENTRY) * m_entryCount);

    SHIP_DEF_RECORD *records = (SHIP_DEF_RECORD *)malloc(sizeof(SHIP_DEF_RECORD) * m_entryCount);
    if (!records)
    {
        free(m_entries);
        m_entries = 0;
        m_entryCount = 0;
        CloseHandle(file);
        return 0;
    }

    if (!ReadFile(file, records, sizeof(SHIP_DEF_RECORD) * m_entryCount, &bytesRead, 0)
        || bytesRead != (DWORD)(sizeof(SHIP_DEF_RECORD) * m_entryCount))
    {
        free(records);
        free(m_entries);
        m_entries = 0;
        m_entryCount = 0;
        CloseHandle(file);
        return 0;
    }
    CloseHandle(file);

    int recordCount = m_entryCount;
    for (int recordIndex = 0; recordIndex < recordCount; ++recordIndex)
    {
        int parent = records[recordIndex].m_parent;
        m_entries[recordIndex].m_ownerIndex = parent;
        m_entries[recordIndex].m_level = (parent < 0) ? 0 : -1;
    }

    int assignedCount = 1;
    while (assignedCount < recordCount)
    {
        for (int recordIndex = 0; recordIndex < recordCount; ++recordIndex)
        {
            if (m_entries[recordIndex].m_level == -1)
            {
                int parentLevel = m_entries[records[recordIndex].m_parent].m_level;
                if (parentLevel >= 0)
                {
                    m_entries[recordIndex].m_level = parentLevel + 1;
                    ++assignedCount;
                }
            }
        }
    }

    m_modelId = -1;
    m_idf.Open("resource\\worlds\\nations.idf");
    m_cannonId = -1;
    player->m_rig.m_maxRig = 0;
    player->m_rig.m_rigRatio = 0.0f;
    player->m_rig.m_curRig = 0.0f;

    int sailCounter = 0;
    for (defRecordIndex = 0; defRecordIndex < m_entryCount; ++defRecordIndex)
    {
        SHIP_DEF_RECORD *rec = &records[defRecordIndex];
        char *typeName = 0;
        switch (rec->m_type)
        {
            case SHIP_DEF_TYPE_MODEL:
                typeName = "model";
                break;
            case SHIP_DEF_TYPE_MODEL_REY:
                typeName = "model";
                break;
            case SHIP_DEF_TYPE_SAIL:
                typeName = "sail";
                break;
            case SHIP_DEF_TYPE_CANNON:
                typeName = "cannon";
                break;
            case SHIP_DEF_TYPE_FLAG:
                typeName = "flag";
                break;
            case SHIP_DEF_TYPE_MODEL_PATCH:
                typeName = "model";
                break;
            case SHIP_DEF_TYPE_WAVE_OFFSET:
                typeName = 0;
                break;
            default:
                typeName = 0;
                break;
        }

        if (rec->m_type == SHIP_DEF_TYPE_WAVE_OFFSET)
            g_waveOffsetRaw = (int)rec->m_values[1].dwordValue;

        if (rec->m_type == SHIP_DEF_TYPE_WATERTRAIL && m_watertrailHandle != -1)
        {
            m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_watertrailHandle, m_id, "fff_fff",
                                rec->m_values[0].floatValue, rec->m_values[1].floatValue, rec->m_values[2].floatValue,
                                rec->m_values[3].floatValue, rec->m_values[4].floatValue, rec->m_values[5].floatValue);
        }

        if (!typeName)
        {
            m_entries[defRecordIndex].m_entityId = -1;
            continue;
        }

        m_entries[defRecordIndex].m_type = rec->m_type;
        m_entries[defRecordIndex].m_subtype = rec->m_subtype;

        SHIP_DEF_VALUE linkPos[3];
        SHIP_DEF_VALUE linkAxis[3];
        linkPos[0].floatValue = rec->m_values[0].floatValue;
        linkPos[1].floatValue = rec->m_values[1].floatValue;
        linkPos[2].floatValue = rec->m_values[2].floatValue;
        linkAxis[0].floatValue = rec->m_values[3].floatValue;
        linkAxis[1].floatValue = rec->m_values[4].floatValue;
        linkAxis[2].floatValue = rec->m_values[5].floatValue;

        if (records[defRecordIndex].m_type != SHIP_DEF_TYPE_CANNON)
        {
            dword spawnedId = m_api->CreateEntityDefault(typeName, m_entries[defRecordIndex].m_level + m_level + 1, 0);
            m_entries[defRecordIndex].m_entityId = (int)spawnedId;
            GAME_ENTITY *createdEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
            if (createdEntity)
                createdEntity->m_owner = m_owner;
        }
        else
        {
            if (m_cannonId < 0)
            {
                dword spawnedId =
                    m_api->CreateEntityDefault(typeName, m_entries[defRecordIndex].m_level + m_level + 1, 0);
                m_cannonId = (int)spawnedId;
                m_entries[defRecordIndex].m_entityId = (int)spawnedId;
            }
            else
            {
                m_entries[defRecordIndex].m_entityId = -1;
            }

            GAME_ENTITY *cannonEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
            if (cannonEntity)
                cannonEntity->m_owner = m_owner;

            int cannonType = 0;
            if (player->m_ship.m_goods[0] < 0)
                cannonType = 1;
            if (player->m_ship.m_goods[0] + player->m_ship.m_goods[1] < 0)
                cannonType = 2;
            player->GetStat(1);

            m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_cannonId, m_id, "lsslff", rec->m_subtype, sizeof(linkPos),
                                &linkPos[0].floatValue, sizeof(linkAxis), &linkAxis[0].floatValue, cannonType, 0.3f,
                                1.0f);
            memset(linkPos, 0, sizeof(linkPos));
            memset(linkAxis, 0, sizeof(linkAxis));

            m_api->Send_Message(MSG_CANNON_SET_AMMO, (dword)m_entries[defRecordIndex].m_entityId, 0, "s",
                                (dword)(strlen(player->m_ship.m_ammoName) + 1), player->m_ship.m_ammoName);
        }

        if (m_entries[defRecordIndex].m_entityId < 0)
            continue;

        m_entries[defRecordIndex].m_hitCount = 0;
        GAME_ENTITY *spawnedEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
        if (spawnedEntity)
        {
            spawnedEntity->m_pos.x = linkPos[0].floatValue;
            spawnedEntity->m_pos.y = linkPos[1].floatValue;
            spawnedEntity->m_pos.z = linkPos[2].floatValue;
            spawnedEntity->m_dir.x = linkAxis[0].floatValue;
            spawnedEntity->m_dir.y = linkAxis[1].floatValue;
            spawnedEntity->m_dir.z = linkAxis[2].floatValue;
        }

        GAME_ENTITY *entity = 0;
        switch (rec->m_type)
        {
            case SHIP_DEF_TYPE_CANNON:
                entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
                if (entity)
                {
                    entity->m_flags |= 1;
                    entity->m_handle = -1;
                    entity->m_radius = m_renderService->GetBounds(-1, &entity->m_boundsB.x, &entity->m_boundsA.x);
                    memset(&entity->unk_128, 0, sizeof(entity->unk_128));
                }
                break;

            case SHIP_DEF_TYPE_MODEL_PATCH:
                entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
                if (entity)
                {
                    entity->m_handle = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, rec->m_name);
                    entity->m_flags = 27;
                    entity->m_radius =
                        m_renderService->GetBounds(entity->m_handle, &entity->m_boundsB.x, &entity->m_boundsA.x);
                    memset(&entity->unk_128, 0, sizeof(entity->unk_128));
                    m_modelId = m_entries[defRecordIndex].m_entityId;
                }
                if (player->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
                {
                    m_api->SetWatcher(1, m_id, 2);
                    m_state.m_flags = 1;
                    m_api->Send_Message(MSG_CAMERA_FOLLOW_SET_TARGET, m_api->FindEntityByName("camera_follow", 0), m_id,
                                        "ll", 1, (dword)m_modelId);
                }
                break;

            case SHIP_DEF_TYPE_MODEL:
            case SHIP_DEF_TYPE_MODEL_REY:
                entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
                if (entity)
                {
                    entity->m_handle = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, rec->m_name);
                    entity->m_flags = 0x812;
                    if (rec->m_subtype != SHIP_MODEL_SUBTYPE_RIGGING && rec->m_subtype != SHIP_MODEL_SUBTYPE_CANNONS)
                        entity->m_flags = 0x81A;
                    if (m_alphablenderHandle >= 0)
                    {
                        ALPHABLENDER_ITEM *alphaBlender = (ALPHABLENDER_ITEM *)m_api->Send_Message(
                            MSG_ALPHABLENDER_FIND_ITEM, (dword)m_alphablenderHandle, m_id, (char *)"l",
                            (dword)m_alphablenderData);
                        alphaBlender->Load(entity->m_handle);
                        if (alphaBlender->GetCount())
                        {
                            alphaBlender->SetMatrix(&entity->m_matrix);
                            alphaBlender->ComputeBounds();
                        }
                    }
                    entity->m_radius =
                        m_renderService->GetBounds(entity->m_handle, &entity->m_boundsB.x, &entity->m_boundsA.x);
                    memset(&entity->unk_128, 0, sizeof(entity->unk_128));
                }
                break;

            case SHIP_DEF_TYPE_SAIL:
                player->m_rig.m_maxRig++;
                entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
                if (entity)
                {
                    char pathBuffer[64];
                    const char *sailBase;
                    int nation;
                    if (rec->m_subtype == SHIP_SAIL_SUBTYPE_EMBLEM && m_owner && m_owner->m_profile.m_rankNum > 4)
                    {
                        nation = player->m_profile.m_nation;
                        sailBase = m_idf.FindField(nation, "emb_sail");
                    }
                    else
                    {
                        nation = player->m_profile.m_nation;
                        sailBase = m_idf.FindField(nation, "sail");
                    }
                    if (!sailBase)
                        sailBase = "pr_prost";

                    sprintf(pathBuffer, "%s_dirk.ft", sailBase);
                    word firstTex = (word)m_renderService->LoadTextureResource((dword)pathBuffer);
                    sprintf(pathBuffer, "%s.ft", sailBase);
                    word secondTex = (word)m_renderService->LoadTextureResource((dword)pathBuffer);

                    dword mode = IsMode((int)rec->m_subtype) ? 0u : 2u;
                    m_api->Send_Message(MSG_ENGINE_SET_DATA, entity->m_id, m_id, "llll_ll", rec->m_name, defRecordIndex,
                                        (dword)secondTex, (dword)firstTex, mode, (dword)sailCounter);
                }
                ++sailCounter;
                break;

            case SHIP_DEF_TYPE_FLAG:
                entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
                if (entity)
                {
                    const char *flagField = m_idf.FindField(player->m_profile.m_nation, "flag");
                    word flagTexture;
                    if (flagField)
                        flagTexture = (word)(m_renderService->LoadTextureResource((dword)flagField) & 0xFFFF);
                    else
                        flagTexture = (word)(m_renderService->LoadTextureResource((dword) "checker.tf") & 0xFFFF);

                    m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, entity->m_id, m_id, "bw", 75, (dword)flagTexture);
                    if (rec->m_subtype == SHIP_FLAG_SUBTYPE_MAST)
                        m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, entity->m_id, m_id, "b", 81);
                    else if (rec->m_subtype == SHIP_FLAG_SUBTYPE_HULL)
                        m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, entity->m_id, m_id, "b", 79);
                    m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, entity->m_id, 0, "bf", 76, 4.5f);
                }
                break;

            default:
                break;
        }

        if (defRecordIndex == 1 && entity)
        {
            m_shipMeshHandle = entity->m_handle;
            m_boundsB.x = (float)fabs(entity->m_boundsA.x) + entity->m_boundsB.x;
            m_boundsB.y = (float)fabs(entity->m_boundsA.y) + entity->m_boundsB.y;
            m_boundsB.z = (float)fabs(entity->m_boundsA.z) + entity->m_boundsB.z;
            m_boundsA = CVECTOR(entity->m_pos.x, entity->m_pos.y, entity->m_pos.z);
            m_radius = entity->m_radius;

            dword damageDefIndex = entity->m_level + 1;
            m_damageHandle = m_api->CreateEntityDefault("damage", damageDefIndex, 0);
            GAME_ENTITY *damageEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_damageHandle);
            if (damageEntity)
            {
                damageEntity->m_refId = entity->m_id;
                damageEntity->m_owner = m_owner;
            }
            m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_damageHandle, m_id, (char *)0);

            m_watertrailHandle = m_api->CreateEntityDefault("watertrail", 40, 0);
            GAME_ENTITY *watertrailEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_watertrailHandle);
            if (watertrailEntity)
                watertrailEntity->m_refId = entity->m_id;

            m_smokeHandle = m_api->CreateEntityDefault("smoke", 40, 0);
            GAME_ENTITY *smoke = (GAME_ENTITY *)m_api->GetEntity((dword)m_smokeHandle);
            if (smoke)
                smoke->m_refId = entity->m_id;
        }
    }

    m_idf.Close();

    for (defRecordIndex = 0; defRecordIndex < m_entryCount; ++defRecordIndex)
    {
        GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
        if (entity)
        {
            entity->m_owner = m_owner;
            entity->m_linkId = m_id;
            int ownerIndex = m_entries[defRecordIndex].m_ownerIndex;
            if (ownerIndex == 0)
                m_api->LinkEntity(entity->m_id, m_id);
            else
                m_api->LinkEntity(entity->m_id, (dword)m_entries[ownerIndex].m_entityId);
        }
    }

    free(records);

    unk_26E10 = -1;
    unk_26E14 = 0;
    unk_26E18 = 0;
    m_api->Send_Message(MSG_ALPHABLENDER_DELETE_UNUSED_ITEM, (dword)m_alphablenderHandle, m_id, (char *)"l",
                        (dword)m_alphablenderData);

    for (int flagEntryIndex = 0; flagEntryIndex < m_entryCount; ++flagEntryIndex)
    {
        if (m_entries[flagEntryIndex].m_type == SHIP_DEF_TYPE_FLAG)
            m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, (dword)m_entries[flagEntryIndex].m_entityId, m_id, "b", 90);
    }

    return 1;
}
