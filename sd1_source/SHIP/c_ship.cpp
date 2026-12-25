#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHIP.h"
#include "game_views.h"

struct SHIP_VECTOR_FROM_FLOATS : CVECTOR
{
    SHIP_VECTOR_FROM_FLOATS(float xValue, float yValue, float zValue)
    {
        x = xValue;
        y = yValue;
        z = zValue;
    }
};

struct SHIP_DATE_PAYLOAD
{
    dword unk_00;
    dword m_minute;
    dword m_hour;
    dword m_day;
    dword m_month;
    dword m_year;
};

static inline double ShipDateValue(SHIP_DATE_PAYLOAD *date)
{
    return ((((double)date->m_minute * 0.016666666666666666 + (double)date->m_hour) * 0.041666666666666664
             + (double)date->m_day)
                * 0.03225806451612903
            + (double)date->m_month)
               * 0.08333333333333333
           + (double)date->m_year;
}

// ---------------------------------------------------------------------------
// 0x10003bc0: SHIP::Init(void *api)
// ---------------------------------------------------------------------------
// SHIP::Init(void * api)  -- reference 0x10003bc0 (1250 bytes)
// Notes:
//  - All referenced SHIP/SHIP_STATE/VAPI/SHIP_IDF/SHIP_PATH/SHIP_GAME_INFO_LAYOUT
//    fields and methods already exist in SHIP.h with the names used below.
//  - Reference uses the automatic SHIP_IDF destructor at the end of the local
//    scope (sub_10003050, which closes the handle and frees the index buffers).
//    There is NO separate explicit Close() call in the reference Init, so the
//    explicit idf.Close() in the old partial version is intentionally removed.
//  - api->v40 returns dword in the existing interface; a typed accessor
//    (COORDINATOR_API * / PLAYER * / Entity *) would avoid the dword->pointer cast.
//  - g_controlsBuffer, g_pathSub and g_pathLogic already exist as globals.

dword SHIP::Init(void *apiPtr)
{
    VAPI *api = (VAPI *)apiPtr;

    g_log = (LOG *)api->GetLog();
    m_api = api;
    if (!api)
        return 0;

    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderService)
        return 0;

    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    void *dispatch = m_api->GetCoreInterface(-1);
    if (!dispatch)
        return 0;
    m_controls = (SHIP_CONTROLS *)((VAPI *)dispatch)->Send_Message(3028, 0, 0, (char *)g_controlsBuffer);

    m_state.m_speed = CVECTOR(0.0f);
    m_state.m_angSpeed = CVECTOR(0.0f);
    m_waveDamping = CVECTOR(0.0f);
    m_waveAngularDamping = CVECTOR(0.0f);
    m_waveDrift = CVECTOR(0.0f);

    m_flags = 0x11;
    unk_40 = 20;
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
    m_state.m_entityId = 0xFFFFFFFF;
    m_state.m_enemyId = 0xFFFFFFFF;
    m_avoidingEnemy = 0;
    unk_47BC = 9.0e9f;
    m_entries = 0;
    m_entryCount = 0;

    m_alphablenderHandle = (int)m_api->FindEntityByName(g_strEntityTypeAlphablender, 0);

    void *mainDispatch = m_api->GetCoreInterface(-1);
    m_mainPlayer = (PLAYER *)((VAPI *)mainDispatch)->Send_Message(0xBC5, 0, 0xFFFFFFFF, 0);

    m_explosionHandle = (int)m_api->FindEntityByName(g_strEntityNameExplosionX, 0);
    if (m_explosionHandle == -1)
        m_explosionHandle = (int)m_api->CreateEntityDefault(g_strEntityTypeExplosionX, 34, 0);

    m_coordinator = (COORDINATOR_API *)m_api->GetEntity(m_api->FindEntityByName(g_strEntityNameCoordinator_0, 0));
    m_spawnSettleCounter = 0;

    SHIP_GAME_INFO_LAYOUT *env = (SHIP_GAME_INFO_LAYOUT *)m_api->GetGameConfig();
    if (!env)
        return 0;

    m_path = new SHIP_PATH(g_pathSub, g_pathLogic, env->language);
    if (!m_path)
        return 0;

    m_path->ResolveText(m_textHoldFull, g_strTextKeyShipHoldIsFull);
    m_path->ResolveText(m_textYouGot, g_strTextKeyShipYouGot);
    m_path->ResolveText(m_textDestroy, g_strTextKeyShipDestroy);
    m_path->ResolveText(m_textExp, g_strTextKeyShipExpPoints);
    m_path->ResolveText(m_textCritical, g_strTextKeyShipCriticalHit);

    memset(m_goodsNames, 0, sizeof(m_goodsNames));

    {
        SHIP_IDF idf;
        if (idf.Open(g_strWorldsGoodsIdf))
        {
            char pathBuffer[260];
            for (int goodsIndex = 0; goodsIndex < 128; ++goodsIndex)
            {
                const char *goodsName = idf.GetField(goodsIndex, g_strFieldFileName);
                if (!goodsName)
                    break;
                sprintf(pathBuffer, g_strPathGoodsNme, env->language, goodsName);
                FILE *goodsFile = fopen(pathBuffer, g_strFileModeReadBinary);
                if (goodsFile)
                {
                    fread(m_goodsNames[goodsIndex], 0x80, 1, goodsFile);
                    fclose(goodsFile);
                }
            }
        }
    }

    return 1;
}

// ---------------------------------------------------------------------------
// 0x100040b0 is SHIP::Execute (slot 2) in a_base.cpp.
// 0x100040d0: SHIP::Realize (slot 3)
// ---------------------------------------------------------------------------
// SHIP::Realize(dword delta)  (0x100040D0, 1851 bytes)
//
// Notes:
// - SEH: the reference FuncInfo has one try block whose state-0 range is
//   0x10004150..0x1000418A (after m_spawnSettleCounter++, around the enemy->m_player name
//   copy only), with catch(int) and catch(...) handlers that log through
//   g_log and rethrow (throw 0 / throw).  Translated as a natural
//   try/catch around that exact range.
// - The catch log string is a .rdata literal in the reference:
//   "SHIP::Execute(...)state.enemy_id:zero logic pointer" (0x1001B227);
//   like the other SHIP methods it is written as a literal here.
// - Uses existing SHIP_PLAYER_HOLDER (PLAYER* at +0x50), PLAYER,
//   SHIP_STATE doubles m_hullRepairFraction/m_plankCredit and dword fields.

dword SHIP::Execute(dword delta)
{
    PLAYER *owner = m_player;
    if (!owner)
        throw g_strErrorShipExecuteZeroLogic;

    SHIP_PLAYER_HOLDER *other = (SHIP_PLAYER_HOLDER *)m_api->GetEntity(m_state.m_enemyId);
    if (other && !other->m_player)
        return 0;

    m_spawnSettleCounter++;
    try
    {
        if (other && other->m_player)
            strcpy(m_state.m_enemyName, other->m_player->m_profile.m_name);
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"SHIP::Execute(...)state.enemy_id:zero logic pointer");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"SHIP::Execute(...)state.enemy_id:zero logic pointer");
        throw;
    }

    other = (SHIP_PLAYER_HOLDER *)m_api->GetEntity(m_state.m_entityId);
    if (other && other->m_player)
        strcpy(m_state.m_entityName, other->m_player->m_profile.m_name);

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
                if (m_entries[entrySlot].m_type == 0xCA)
                {
                    m_api->Send_Message(0x15, (dword)m_entries[entrySlot].m_entityId, 0, g_strFormatLongSlice, 0x1005,
                                        8, &deadline);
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

    if (!m_player || m_player->m_profile.m_isPlayer != 1)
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

    PLAYER *repairTarget = m_player;
    if (repairTarget && m_mainPlayer && repairTarget->m_ship.m_hullRatio < 1.0f)
    {
        if (1.5f / (fabsf((float)repairTarget->GetStat(1)) + 1.0f) <= repairTarget->m_ship.m_hullRatio)
        {
            if (m_lastDate != 0.0)
            {
                double date = ShipDateValue((SHIP_DATE_PAYLOAD *)&m_mainPlayer->m_date.m_unk_34);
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
                        g_strGoodsPlanks, (int)ceil(repairValue - m_state.m_hullRepairFraction));
                    if (repairValue > m_state.m_plankCredit)
                        repairValue = m_state.m_plankCredit;
                    m_state.m_plankCredit -= repairValue;

                    repairTarget->m_ship.m_hullCur +=
                        (int)(repairValue * 9.99999985098839 + m_state.m_hullRepairFraction);
                    m_state.m_hullRepairFraction =
                        repairValue * 9.99999985098839 + m_state.m_hullRepairFraction
                        - (double)(int)(repairValue * 9.99999985098839 + m_state.m_hullRepairFraction);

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
                m_lastDate = ShipDateValue((SHIP_DATE_PAYLOAD *)&m_mainPlayer->m_date.m_unk_34);
            }
        }
    }

    if (m_spawnSettleCounter == 2)
    {
        for (int settleIteration = 0; settleIteration < 200; ++settleIteration)
        {
            m_renderService->UpdateEntityTransform(m_id);
            m_state.m_pos = SHIP_VECTOR_FROM_FLOATS(m_value[0], m_value[1], m_value[2]);
            m_state.m_ang = SHIP_VECTOR_FROM_FLOATS(m_value[3], m_value[4], m_value[5]);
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

// ---------------------------------------------------------------------------
// 0x10004810: SHIP::AdvancedExecute(DWORD dtime)
// ---------------------------------------------------------------------------
// SHIP::AdvancedExecute(dword dtime)  (0x10004810, 2436 bytes)
//
// Required additions/notes:
// - SEH: the reference FuncInfo has one whole-body try block (state-0 range
//   0x1000483D..0x10005123) with catch(int) and catch(...) handlers that log
//   via g_log and rethrow (throw 0 / throw).  The catch log string
//   is the .rdata literal "SHIP::AdvancedExecute(DWORD dtime)"
//   (0x1001B25C), written as a literal here like the other SHIP methods.
// - The reference event-0x15 query block at [ebp-0x22308] is laid out as an
//   int goods index followed by four float defaults (0.3f, 0.7f, 0.1f, 0.0f)
//   and passed by pointer as the first "l" argument of s46(0x15,...,"ll",...).
//   It is typed below as the small local payload struct SHIP_ITEM_QUERY.
//   (The fourth adjacent float at -0x222F4 is the distance local, stored
//   independently from the reference's sqrt result.)
// - Uses existing SHIP_IDF local object (ctor/dtor automatically emitted),
//   SHIP_STATE/PLAYER fields, and m_tailIds.

struct SHIP_ITEM_QUERY
{
    int m_goodsIndex;
    float m_defaults[4];
};

int SHIP::AdvancedExecute(dword dtime)
{
    try
    {
        float px = m_value[0];
        float py = m_value[1];
        float pz = m_value[2];
        float dx = m_state.m_pos.x - px;
        float dy = m_state.m_pos.y - py;
        float dz = m_state.m_pos.z - pz;
        float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
        if (dist > m_radius * 4.0f)
            m_spawnSettleCounter = 0;

        m_state.m_pos.x = m_value[0];
        m_state.m_pos.y = m_value[1];
        m_state.m_pos.z = m_value[2];
        m_state.m_ang.x = m_value[3];
        m_state.m_ang.y = m_value[4];
        m_state.m_ang.z = m_value[5];

        PLAYER *player = m_player;
        if (player)
        {
            m_state.m_windForceScale = 0.002f;

            float crewFactor = 1.0f;
            int crewCur = player->m_ship.m_crewCur;
            int crewMax = player->m_ship.m_minCrew;
            if (crewCur < crewMax)
                crewFactor = 1.0f - (float)(crewMax - crewCur) * 0.8f / (float)crewMax;

            float hullFactor = 1.0f;
            if (player->m_ship.m_hullRatio < 0.5f)
                hullFactor = player->m_ship.m_hullRatio * 0.4f + 0.8f;

            float rig = (player->m_rig.m_rigRatio + 0.1f) * 0.90909088f;
            float force = rig * hullFactor;
            m_state.m_forwardDrag = m_baseSpeedDrag / force;
            float drag = force * crewFactor;
            m_state.m_secondaryDrag = m_baseSecondaryDrag / drag;
            m_state.m_turnDrag = m_baseTurnDrag / ((drag + 1.0f) * 0.5f);

            if (player->m_ship.m_hullCur > 0)
            {
                if ((byte)rand() == 0xFF)
                    m_soundService->PlaySoundByName(g_strSoundShip, (dword)&m_state.m_pos, 0);

                if (fabs(m_state.m_ang.x) > 0.7 || fabs(m_state.m_ang.z) > 0.7 || m_state.m_pos.y > 0.5f
                    || m_state.m_pos.y < -0.5f)
                {
                    m_state.m_ang.z = 0.0f;
                    m_state.m_ang.x = 0.0f;
                    m_state.m_pos.y = 0.0f;
                    m_state.m_speed.x = 0.0f;
                    m_state.m_speed.y = 0.0f;
                    m_state.m_speed.z = 0.0f;
                    m_state.m_angSpeed.x = 0.0f;
                    m_state.m_angSpeed.y = 0.0f;
                    m_state.m_angSpeed.z = 0.0f;
                    m_waveDamping.x = 0.0f;
                    m_waveDamping.y = 0.0f;
                    m_waveDamping.z = 0.0f;
                    m_waveAngularDamping.x = 0.0f;
                    m_waveAngularDamping.y = 0.0f;
                    m_waveAngularDamping.z = 0.0f;
                    m_value[3] = 0.0f;
                    m_value[5] = 0.0f;
                    m_renderService->UpdateEntityTransform(m_id);
                }

                SHIP_IDF idf;
                bool opened = false;
                int cargoWeight = 0;
                dword itemId = m_api->FindEntityByName(g_strEntityNameItem, 0);
                while (itemId != 0xFFFFFFFF)
                {
                    SHIP_ENTITY *item = (SHIP_ENTITY *)m_api->GetEntity(itemId);
                    float ex = item->m_matrix.m30 - m_matrix.m30;
                    float ey = item->m_matrix.m31 - m_matrix.m31;
                    float ez = item->m_matrix.m32 - m_matrix.m32;
                    float itemDist = (float)sqrt(ex * ex + ey * ey + ez * ez);
                    if (itemDist < m_radius)
                    {
                        if (!opened)
                        {
                            idf.Open(g_strWorldsGoodsIdf_0);
                            opened = true;
                            for (int goodsTypeIndex = 0; goodsTypeIndex < 128; ++goodsTypeIndex)
                            {
                                if (!idf.GetField(goodsTypeIndex, g_strFieldName))
                                    break;
                                int type = 0;
                                int weight = 0;
                                const char *fieldText = idf.GetField(goodsTypeIndex, g_strFieldType);
                                sscanf(fieldText, g_strFormatInt, &type);
                                fieldText = idf.GetField(goodsTypeIndex, g_strFieldWeight);
                                sscanf(fieldText, g_strFormatInt_0, &weight);
                                if (type == 1)
                                {
                                    cargoWeight +=
                                        (int)((float)player->m_ship.m_goods[goodsTypeIndex] * weight * 0.05f);
                                }
                                else
                                {
                                    cargoWeight += player->m_ship.m_goods[goodsTypeIndex] * weight;
                                }
                            }
                        }

                        SHIP_ITEM_QUERY query;
                        query.m_defaults[0] = 0.3f;
                        query.m_defaults[1] = 0.7f;
                        query.m_defaults[2] = 0.1f;
                        query.m_defaults[3] = 0.0f;
                        int amount;
                        m_api->Send_Message(0x15, itemId, 0, g_strFormatLong2_0, &query.m_goodsIndex, &amount);
                        int goodsIndex = query.m_goodsIndex;
                        int weight = 0;
                        const char *ws = idf.GetField(goodsIndex, g_strFieldWeight_0);
                        sscanf(ws, g_strFormatInt_1, &weight);

                        if (cargoWeight + amount * weight <= m_state.m_cargoCapacity)
                        {
                            for (int tailIndex = 0; tailIndex < 32; ++tailIndex)
                                m_tailIds[tailIndex] = 0xFFFFFFFF;
                            player->m_ship.m_goods[goodsIndex] += amount;
                            if (m_state.m_flags & 1)
                            {
                                m_soundService->PlaySoundByName(g_strSoundShipItem, (dword)&m_state.m_pos, 0);
                                m_soundService->PlaySoundByName(g_strSoundCatch, 0, 0);
                                int msg = (int)m_api->FindEntityByName(g_strEntityNameMessageTerminal_0, 0);
                                if (msg >= 0)
                                {
                                    sprintf(m_formatBuffer, m_textYouGot, amount, m_goodsNames[goodsIndex]);
                                    m_api->Send_Message(0x0E, (dword)msg, 0, g_strFormatSlice_1,
                                                        (dword)(strlen(m_formatBuffer) + 1), m_formatBuffer);
                                }
                            }
                            m_api->Send_Command(12, 0, itemId, (char *)0);
                        }
                        else
                        {
                            bool known = false;
                            for (int tailCheckIndex = 0; tailCheckIndex < 32; ++tailCheckIndex)
                            {
                                if (itemId == m_tailIds[tailCheckIndex])
                                {
                                    known = true;
                                    break;
                                }
                            }
                            if (!known)
                            {
                                int msg = (int)m_api->FindEntityByName(g_strEntityNameMessageTerminal, 0);
                                if (msg >= 0)
                                {
                                    sprintf(m_formatBuffer, m_textHoldFull, m_goodsNames[goodsIndex]);
                                    m_api->Send_Message(0x0E, (dword)msg, 0, g_strFormatSlice_0,
                                                        (dword)(strlen(m_formatBuffer) + 1), m_formatBuffer);
                                }
                                for (int freeTailIndex = 0; freeTailIndex < 32; ++freeTailIndex)
                                {
                                    if (m_tailIds[freeTailIndex] == 0xFFFFFFFF)
                                    {
                                        m_tailIds[freeTailIndex] = itemId;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    itemId = m_api->SelectNextEntity();
                }
                if (opened)
                    idf.Close();
            }
        }

        float dt = (float)dtime;
        float seconds = (float)((double)dtime * 0.001f);
        Move(seconds);

        if (fabs(m_state.m_angSpeed.y) <= 0.02f)
        {
            if (m_rotateSoundHandle != -1)
                m_rotateSoundHandle = -1;
        }
        else if (m_rotateSoundHandle == -1)
        {
            m_rotateSoundHandle = (int)m_soundService->PlaySoundByName(g_strSoundShipRotate, (dword)&m_state.m_pos, 0);
        }

        if (m_stormRemaining > 0.0)
        {
            m_stormRemaining -= seconds;
            int randomValue = rand();
            m_state.m_ang.z =
                ((float)randomValue - 16383.5f) * m_stormStrength * dt * 0.0000030518511f + m_state.m_ang.z;
        }
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)"SHIP::AdvancedExecute(DWORD dtime)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"SHIP::AdvancedExecute(DWORD dtime)");
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x1000b6f0: SHIP::ProcessMessage(dword msg, dword key, dword flags)
// ---------------------------------------------------------------------------
// SHIP::ProcessMessage(dword msg, dword key, dword flags) -- reference
// 0x1000b6f0 (655 bytes)
// Notes:
//  - All SHIP_ENTRY and SHIP fields used below already exist in SHIP.h.
//  - asc_1001D6C8 is a module-local "l" string literal not declared in
//    SHIP_data.h; the existing code uses (char *)"l" here, which is kept.
//  - No new struct fields or interface methods are required.

dword SHIP::ProcessMessage(dword msg, dword key, dword flags)
{
    switch (msg)
    {
        case WM_KEYUP:
        {
            switch (m_controls->FindControl(0, key))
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
            switch (m_controls->FindControl(0, key))
            {
                case 2:
                {
                    if (m_state.m_sailLevel < 2 && !m_soundService->IsSoundPlaying(g_strCommandSetSail))
                    {
                        m_soundService->PlaySoundByName(g_strCommandSetSail_0, 0, 0);
                    }
                    m_state.m_sailLevel++;
                    if (m_state.m_sailLevel >= 3)
                        m_state.m_sailLevel = 2;
                    m_state.m_flags &= ~0xEu;
                    m_state.m_sailState = (float)m_state.m_sailLevel * 0.5f;
                    for (int entryIndex = 0; entryIndex < m_entryCount; ++entryIndex)
                    {
                        if (m_entries[entryIndex].m_type == 202)
                        {
                            char sailFlag;
                            int subtype = m_entries[entryIndex].m_subtype;
                            switch (m_state.m_sailLevel)
                            {
                                case 0:
                                    sailFlag = 1;
                                    break;
                                case 1:
                                    sailFlag = (subtype == 1 || subtype == 4) ? 1 : 0;
                                    break;
                                default:
                                    sailFlag = 0;
                                    break;
                            }
                            m_api->Send_Message(21, m_entries[entryIndex].m_entityId, 0, (char *)"l",
                                                sailFlag ? 4097 : 4098);
                        }
                    }
                    break;
                }
                case 3:
                {
                    if (m_state.m_sailLevel > 0 && !m_soundService->IsSoundPlaying(g_strCommandBreakSail))
                    {
                        m_soundService->PlaySoundByName(g_strCommandBreakSail_0, 0, 0);
                    }
                    m_state.m_sailLevel--;
                    if (m_state.m_sailLevel < 0)
                        m_state.m_sailLevel = 0;
                    m_state.m_flags &= ~0xEu;
                    m_state.m_sailState = (float)m_state.m_sailLevel * 0.5f;
                    for (int entryIndex = 0; entryIndex < m_entryCount; ++entryIndex)
                    {
                        if (m_entries[entryIndex].m_type == 202)
                        {
                            char sailFlag;
                            int subtype = m_entries[entryIndex].m_subtype;
                            switch (m_state.m_sailLevel)
                            {
                                case 0:
                                    sailFlag = 1;
                                    break;
                                case 1:
                                    sailFlag = (subtype == 1 || subtype == 4) ? 1 : 0;
                                    break;
                                default:
                                    sailFlag = 0;
                                    break;
                            }
                            m_api->Send_Message(21, m_entries[entryIndex].m_entityId, 0, (char *)"l",
                                                sailFlag ? 4097 : 4098);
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

// SHIP::CriticalHit(PLAYER * iam, PLAYER * enemy, CVECTOR pnt)
// reference 0x1000d290 (1350 bytes)
// Notes:
//  - The reference wraps the body in a C++ try/catch: catch(int exceptionCode) logs it and
//    the function signature then rethrows as throw 0 (SEH __TI1H); catch(...)
//    logs the signature and rethrows. The signature string is the literal
//    "SHIP::CriticalHit(PLAYER *iam, PLAYER *enemy, CVECTOR pnt)" at
//    0x1001b2fc (IDA aShipCriticalhi). There is no named global for it in
//    SHIP_data.h; like b_physics.cpp, use the literal (or add a global).
//  - All PLAYER / SHIP_PLAYER_SHIP / SHIP_ENTITY / SHIP fields used below
//    already exist in SHIP.h.
//  - VAPI::v40 currently returns dword; typed returns would remove the
//    casts to SHIP_ENTITY*/PLAYER*.
//  - asc_1001D76C is the module-local "l" literal; keep (char *)"l" or add a
//    separate string global if exact placement matters.
//  - Float constants 0.00000091555529f == flt_1001B4E0 (0x3575c47b),
//    0.000009155553f == flt_1001B4E4 (0x37199acd). The rand() arguments are
//    left-to-right in the call so VC6's right-to-left evaluation evaluates
//    f7, f6(random), f5, f4, f3(random), f2, f1(random), matching the asm.

bool SHIP::CriticalHit(PLAYER *iam, PLAYER *enemy, CVECTOR pnt)
{
    try
    {
        if (!enemy)
            return 0;

        int divisor = _strcmpi(enemy->m_ship.m_model, g_strModelNameFort) != 0 ? 200 : 500;
        if (rand() % divisor)
            return 0;

        if (iam && (iam->m_profile.m_isPlayer == 1 || enemy->m_profile.m_isPlayer == 1))
        {
            m_api->Send_Message(0x0E, m_api->FindEntityByName(g_strEntityNameMessageTerminal_2, 0), 0,
                                g_strFormatSlice_4, strlen(m_textCritical) + 1, m_textCritical);
        }

        m_api->Send_Message(0x0E, (dword)m_explosionHandle, 0, g_strFormatSlice_5, 12, &pnt);

        iam->m_ship.m_crewCur = 0;
        iam->ApplyDamage(3000, 0);
        enemy->UpdateExperienceFor(iam->m_ship.m_hullMax / 4, iam, 2);

        int diff;
        diff = enemy->m_ship.m_shipClass - iam->m_ship.m_shipClass;
        int multiplier;
        if (diff <= 0)
            multiplier = 1;
        else
            multiplier = diff;
        int exp = multiplier * (iam->m_ship.m_hullMax / 4);

        if (enemy->m_profile.m_isPlayer == 1)
        {
            sprintf(m_formatBuffer, m_textExp, exp);
            m_api->Send_Message(0x0E, m_api->FindEntityByName(g_strEntityNameMessageTerminal_3, 0), 0,
                                g_strFormatSlice_6, strlen(m_formatBuffer) + 1, m_formatBuffer);
        }

        if (iam->m_ship.m_hullCur == 0)
        {
            if ((byte)iam->m_state & 2)
                iam->m_unk_08C = (dword)enemy;

            Sink(iam);

            m_soundService->PlaySoundByName(g_strSoundMastFall_0, (dword)&m_state.m_pos, 0);
            srand(GetTickCount());

            SHIP_ENTITY *tgt;
            int entrySlot;
            for (entrySlot = 2; entrySlot < m_entryCount; ++entrySlot)
            {
                if (m_entries[entrySlot].m_entityId != -1 && m_entries[entrySlot].m_type == 200)
                {
                    SHIP_ENTITY *src = (SHIP_ENTITY *)(dword)m_api->GetEntity((dword)m_entries[entrySlot].m_entityId);
                    if (src->m_flags & 8)
                    {
                        tgt = (SHIP_ENTITY *)(dword)m_api->GetEntity(
                            m_api->CreateEntityDefault(g_strEntityTypeFall_0, 2, 0));
                        if (!tgt)
                            break;

                        tgt->m_destX = src->m_matrix.m30;
                        tgt->m_destY = src->m_matrix.m31;
                        tgt->m_destZ = src->m_matrix.m32;
                        tgt->m_destAxisX = src->m_axisX;
                        tgt->m_destAxisY = src->m_axisY;
                        tgt->m_destAxisZ = src->m_axisZ;

                        m_api->Send_Message(0x0E, tgt->m_entityId, 0, g_strFallEventFormat_0, 0x104,
                                            (float)(rand() - 0x7FFF) * 0.00000091555529f, 0.4f,
                                            (float)(rand() - 0x7FFF) * 0.00000091555529f, 0.0f, 0.0f,
                                            (float)(rand() - 0x3FFF) * 0.000009155553f, 0.5f);

                        m_api->UnlinkEntity(src->m_entityId);
                        m_api->LinkEntity(src->m_entityId, tgt->m_entityId);

                        src->m_flags = 0x812;
                        memset(&src->m_destX, 0, 0x18);

                        tgt->m_min = CVECTOR(0.0f);
                        tgt->m_max = src->m_max;

                        m_entries[entrySlot].m_entityId = -1;
                    }
                }
            }

            for (entrySlot = 2; entrySlot < m_entryCount; ++entrySlot)
            {
                if (m_entries[entrySlot].m_entityId != -1 && m_entries[entrySlot].m_type == 200
                    && m_entries[entrySlot].m_subtype == 220)
                {
                    SHIP_ENTITY *entity =
                        (SHIP_ENTITY *)(dword)m_api->GetEntity((dword)m_entries[entrySlot].m_entityId);
                    if (entity)
                    {
                        m_api->Send_Message(0x10005, (dword)m_alphablenderHandle, 0, (char *)"l", entity->m_meshHandle);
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
        g_log->AppendTrace((void *)"SHIP::CriticalHit(PLAYER *iam, PLAYER *enemy, CVECTOR pnt)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"SHIP::CriticalHit(PLAYER *iam, PLAYER *enemy, CVECTOR pnt)");
        throw;
    }
}

// SHIP::Sink(PLAYER * player) -- reference 0x1000cfc0 (707 bytes)
// Notes:
//  - All referenced PLAYER / SHIP_PLAYER_SHIP / SHIP fields already exist in
//    SHIP.h. The constants 0.000030518509f == flt_1001B478 (0x38000100).
//  - asc_1001D70C is a module-local "l" string literal not declared in
//    SHIP_data.h; the existing (char *)"l" is kept.
//  - No new struct fields, interfaces or string globals are required.

void SHIP::Sink(PLAYER *player)
{
    player->m_state &= ~2u;
    m_sinkSoundHandle = (int)m_soundService->PlaySoundByName(g_strSoundShipSink, (dword)&m_state.m_pos, 1);
    m_soundService->PlaySoundByName(g_strSoundSayShipSink, 0, 0);

    int goodsIdx[13] = {0, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};
    int keptGoods = 0;

    for (int goodsListIndex = 0; goodsListIndex < 13; ++goodsListIndex)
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
    for (int spawnGoodsListIndex = 0; spawnGoodsListIndex < 13; ++spawnGoodsListIndex)
    {
        int goodsIndex = goodsIdx[spawnGoodsListIndex];
        if (player->m_ship.m_goods[goodsIndex] > 0)
        {
            int amount = player->m_ship.m_goods[goodsIndex] * rand() / 0x7FFF + 1;
            dword itemId = m_api->CreateEntityDefault(g_strEntityTypeItem, 2, 0);

            float localOffsetX = (float)(rand() - 0x4000) * m_box.x * 0.000030518509f;
            float spreadOffsetZ = spawnIndex * m_box.z;
            float localOffsetZ = (spreadOffsetZ + spreadOffsetZ) / keptGoods - m_box.z;

            float px = localOffsetZ * m_matrix.m20 + localOffsetX * m_matrix.m00 + m_matrix.m30;
            float py = localOffsetZ * m_matrix.m21 + localOffsetX * m_matrix.m01 + m_matrix.m31;
            float pz = localOffsetZ * m_matrix.m22 + localOffsetX * m_matrix.m02 + m_matrix.m32;
            ++spawnIndex;

            m_api->Send_Message(0x0E, itemId, 0, g_strItemDropEventFormat, goodsIndex, amount, px, py, pz, 0.0f, 0.0f,
                                0.0f, 0.0f, 0.0f, 0.0f);
            player->m_ship.m_goods[goodsIndex] = 0;
        }
    }

    for (int entryIndex = 0; entryIndex < m_entryCount; ++entryIndex)
    {
        if (m_entries[entryIndex].m_type == 202)
            m_api->Send_Message(0x15, m_entries[entryIndex].m_entityId, 0, (char *)"l", 4099);
    }
}

// SHIP::HitEffect(float x, float y, float z, char flag) -- reference 0x1000cb70 (1039 bytes)
// Notes:
//  - SHIP_ENTITY, SHIP_MATRIX, SHIP_MESH_VERTEX and SHIP_MESH_RESULT fields
//    already exist in SHIP.h. SERVICE::GetFrameCount/GetTrack/SetAnimIndex are already declared.
//  - SERVICE::GetTrack returns long; the existing REA signature is
//    a typed SHIP_MESH_RESULT*. A typed interface method would avoid the cast.
//  - All string globals (g_strSmokeEventFormat) and constants already exist. The 0.33333334f,
//    32767.0f and 1000000000.0f literals are bit-exact to flt_1001B4D8,
//    flt_1001B4DC and 0x4E6E6B28 respectively.
//  - verts/tris are the same stack outputs reused by both s21 calls in the
//    reference (zeroed once before the search loop).
//  - Addition order in the local/world transforms and triangle centroids
//    follows the x87 operand order in the reference asm; it is algebraically
//    identical to the natural matrix/centroid expressions but keeps the
//    reference's float rounding order.

void SHIP::HitEffect(float x, float y, float z, char flag)
{
    if (m_smokeHandle == -1 || !m_player)
        return;

    float hullRatio = m_player->m_ship.m_hullRatio;
    if (!flag)
    {
        if (hullRatio > 0.5f)
            return;
        if ((float)rand() > (0.5f - hullRatio) * 32767.0f)
            return;
        if ((rand() & 7) != 0)
            return;
    }

    SHIP_ENTITY *model = (SHIP_ENTITY *)(dword)m_api->GetEntity((dword)m_modelId);
    dword modelHandle = model->m_meshHandle;

    float dx = x - model->m_matrix.m30;
    float dy = y - model->m_matrix.m31;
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
    int triangleIndex;
    int groupIndex;

    for (groupIndex = 0; groupIndex < groupCount; ++groupIndex)
    {
        SHIP_MESH_RESULT *meshResult =
            (SHIP_MESH_RESULT *)m_renderService->GetTrack((dword)&verts, (dword)&tris, modelHandle, groupIndex);
        if (!meshResult || !verts || !tris)
            continue;

        int triCount = (int)meshResult->m_triangleCount;
        unsigned short *indices = (unsigned short *)tris;

        for (triangleIndex = 0; triangleIndex < triCount; ++triangleIndex, indices += 3)
        {
            float centroidX = (((SHIP_MESH_VERTEX *)verts)[indices[2]].x + ((SHIP_MESH_VERTEX *)verts)[indices[0]].x
                               + ((SHIP_MESH_VERTEX *)verts)[indices[1]].x)
                              * 0.33333334f;
            float centroidY = (((SHIP_MESH_VERTEX *)verts)[indices[0]].y + ((SHIP_MESH_VERTEX *)verts)[indices[2]].y
                               + ((SHIP_MESH_VERTEX *)verts)[indices[1]].y)
                              * 0.33333334f;
            float centroidZ = (((SHIP_MESH_VERTEX *)verts)[indices[0]].z + ((SHIP_MESH_VERTEX *)verts)[indices[2]].z
                               + ((SHIP_MESH_VERTEX *)verts)[indices[1]].z)
                              * 0.33333334f;

            float dist = (lx - centroidX) * (lx - centroidX) + (ly - centroidY) * (ly - centroidY)
                         + (lz - centroidZ) * (lz - centroidZ);

            if (dist < bestDist)
            {
                bestDist = dist;
                bestGroup = groupIndex;
                bestTri = triangleIndex;
            }
        }
    }

    SHIP_MESH_RESULT *meshResult =
        (SHIP_MESH_RESULT *)m_renderService->GetTrack((dword)&verts, (dword)&tris, modelHandle, bestGroup);
    if (meshResult && verts && tris)
    {
        unsigned short *indices = (unsigned short *)tris;

        float centroidX = (((SHIP_MESH_VERTEX *)verts)[indices[3 * bestTri + 1]].x
                           + ((SHIP_MESH_VERTEX *)verts)[indices[3 * bestTri + 2]].x
                           + ((SHIP_MESH_VERTEX *)verts)[indices[3 * bestTri]].x)
                          * 0.33333334f;
        float centroidY = (((SHIP_MESH_VERTEX *)verts)[indices[3 * bestTri]].y
                           + ((SHIP_MESH_VERTEX *)verts)[indices[3 * bestTri + 1]].y
                           + ((SHIP_MESH_VERTEX *)verts)[indices[3 * bestTri + 2]].y)
                          * 0.33333334f;
        float centroidZ = (((SHIP_MESH_VERTEX *)verts)[indices[3 * bestTri]].z
                           + ((SHIP_MESH_VERTEX *)verts)[indices[3 * bestTri + 1]].z
                           + ((SHIP_MESH_VERTEX *)verts)[indices[3 * bestTri + 2]].z)
                          * 0.33333334f;

        float wx = centroidZ * model->m_matrix.m20 + centroidX * model->m_matrix.m00 + centroidY * model->m_matrix.m10
                   + model->m_matrix.m30;
        float wy = centroidZ * model->m_matrix.m21 + centroidX * model->m_matrix.m01 + centroidY * model->m_matrix.m11
                   + model->m_matrix.m31;
        float wz = centroidY * model->m_matrix.m12 + centroidZ * model->m_matrix.m22 + centroidX * model->m_matrix.m02
                   + model->m_matrix.m32;

        float cosAngle = cos(m_value[4]);
        m_api->Send_Message(0x0E, (dword)m_smokeHandle, 0, g_strSmokeEventFormat, 600, (rand() & 1) | 0x600, wx, wy, wz,
                            cosAngle, sin(m_value[4]));
    }
}

// SHIP::UpdateSails() -- reference 0x1000d7e0 (423 bytes)
// Notes:
//  - SHIP_IDF, SHIP_ENTRY, SERVICE, SHIP_DATA globals used below already
//    exist in SHIP.h / SHIP_data.h.
//  - g_strSailDirkTextureFormat_0 ("%s_dirk.ft") and g_strSailTextureFormat_0 ("%s.ft") exist as string globals
//    and are used instead of inline literals so the reference strings match.
//  - m_idf.GetField(index, name) is used for both the flag field and the sail
//    name; the reference does not check player for the non-emb_sail branch
//    (same potential null dereference as the original).
//  - No new struct fields, interfaces or string globals are required.

int SHIP::UpdateSails()
{
    int entryIndex;
    word flagTexture;
    int idfOpened;
    char pathBuffer[64];

    const char *flagTextureName = g_strCheckerTextureFile_0;
    idfOpened = m_idf.Open(g_strWorldsNationsIdf_0);
    if (m_player && idfOpened)
    {
        int flagNation = m_player->m_profile.m_nation;
        flagTextureName = m_idf.GetField(flagNation, g_strFieldFlag_1);
    }

    flagTexture = (word)m_renderService->LoadTextureResource((dword)flagTextureName);

    for (entryIndex = 0; entryIndex < m_entryCount; ++entryIndex)
    {
        if (m_entries[entryIndex].m_type == 204)
        {
            m_api->Send_Message(13, m_entries[entryIndex].m_entityId, 0, g_strCommandBw_0, 75, (dword)flagTexture);
        }
        if (m_entries[entryIndex].m_type == 202 && idfOpened)
        {
            const char *sailBase;
            int nation;
            if (m_entries[entryIndex].m_subtype == 6 && m_player && m_player->m_profile.m_rankNum > 4)
            {
                nation = m_player->m_profile.m_nation;
                sailBase = m_idf.GetField(nation, g_strFieldEmbSail_0);
            }
            else
            {
                nation = m_player->m_profile.m_nation;
                sailBase = m_idf.GetField(nation, g_strFieldSail_1);
            }
            sprintf(pathBuffer, g_strSailDirkTextureFormat_0, sailBase);
            int textureA = (int)m_renderService->LoadTextureResource((dword)pathBuffer);
            sprintf(pathBuffer, g_strSailTextureFormat_0, sailBase);
            int textureB = (int)m_renderService->LoadTextureResource((dword)pathBuffer);
            m_api->Send_Message(21, m_entries[entryIndex].m_entityId, 0, g_strFormatLong3, 0x2000, (dword)textureB,
                                (dword)textureA);
        }
    }
    return m_entryCount;
}

// ---------------------------------------------------------------------------
// SHIP::LoadDef()  (0x10001E60, 3449 bytes)
//
// Required additions/notes:
// - SHIP_BASE needs a dword field at +0x028 (currently inside unk_01C;
//   the partial translation erroneously used unk_40/+0x040).  It is named
//   m_levelOffset below; split unk_01C and add `dword m_levelOffset; // +0x028`.
// - The two "l" format globals at 0x1001D12C and 0x1001D1AC are missing
//   from SHIP_data.h / 0_data.cpp.  They are declared here as
//   (char *)"l" and (char *)"l" (both "l"; note g_alphablenderFormat
//   is a different address/string used by ~SHIP).
// - No SEH try/catch in this function; only the missing-def throw.

int SHIP::LoadDef()
{
    PLAYER *player = m_player;
    if (!player)
        return 0;

    if (m_alphablenderHandle >= 0)
        m_alphablenderData = (dword)m_api->Send_Message(0x10000, (dword)m_alphablenderHandle, m_id, (char *)0);

    int hullMax = player->m_ship.m_hullMax;
    if (hullMax)
        player->m_ship.m_hullRatio = (float)player->m_ship.m_hullCur / (float)hullMax;

    strcpy(m_formatBuffer, g_strResourceDescDirectory);
    strcat(m_formatBuffer, player->m_ship.m_model);
    strcat(m_formatBuffer, ".def");

    HANDLE file = CreateFileA(m_formatBuffer, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (file == (HANDLE)-1)
    {
        wsprintfA(g_defErrorBuffer, g_strMissingDefFileFormat, m_formatBuffer);
        throw g_defErrorBuffer;
    }

    DWORD bytesRead;
    ReadFile(file, &m_entryCount, 4u, &bytesRead, 0);
    m_cannonId = -1;
    if (m_entries)
        free(m_entries);
    m_entries = 0;
    m_entries = (SHIP_ENTRY *)malloc(sizeof(SHIP_ENTRY) * m_entryCount);
    if (!m_entries)
        return 0;

    SHIP_DEF_RECORD *records = (SHIP_DEF_RECORD *)malloc(sizeof(SHIP_DEF_RECORD) * m_entryCount);
    if (!records)
        return 0;

    ReadFile(file, records, sizeof(SHIP_DEF_RECORD) * m_entryCount, &bytesRead, 0);
    if (bytesRead != (DWORD)(sizeof(SHIP_DEF_RECORD) * m_entryCount))
        return 0;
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
    m_idf.Open(g_strWorldsNationsIdf);
    m_cannonId = -1;
    player->m_rig.m_maxRig = 0;
    player->m_rig.m_rigRatio = 0.0f;
    player->m_rig.m_curRig = 0.0f;

    int sailCounter = 0;
    for (int defRecordIndex = 0; defRecordIndex < m_entryCount; ++defRecordIndex)
    {
        SHIP_DEF_RECORD *rec = &records[defRecordIndex];
        char *typeName = 0;
        switch (rec->m_type)
        {
            case 200:
                typeName = g_strEntityTypeModel;
                break;
            case 201:
                typeName = g_strEntityTypeModel_0;
                break;
            case 202:
                typeName = g_strEntityTypeSail;
                break;
            case 203:
                typeName = g_strEntityTypeCannon;
                break;
            case 204:
                typeName = g_strEntityTypeFlag;
                break;
            case 206:
                typeName = g_strEntityTypeModel_1;
                break;
            default:
                typeName = 0;
                break;
        }

        if (rec->m_type == 205)
            g_waveOffsetRaw = (int)rec->m_values[1].d;

        if (rec->m_type == 210 && m_watertrailHandle != -1)
        {
            m_api->Send_Message(0x0E, (dword)m_watertrailHandle, m_id, g_strWatertrailEventFormat, rec->m_values[0].f,
                                rec->m_values[1].f, rec->m_values[2].f, rec->m_values[3].f, rec->m_values[4].f,
                                rec->m_values[5].f);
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
        linkPos[0].d = rec->m_values[0].d;
        linkPos[1].d = rec->m_values[1].d;
        linkPos[2].d = rec->m_values[2].d;
        linkAxis[0].d = rec->m_values[3].d;
        linkAxis[1].d = rec->m_values[4].d;
        linkAxis[2].d = rec->m_values[5].d;

        if (rec->m_type != 203)
        {
            dword spawnedId =
                m_api->CreateEntityDefault(typeName, m_entries[defRecordIndex].m_level + m_levelOffset + 1, 0);
            m_entries[defRecordIndex].m_entityId = (int)spawnedId;
            SHIP_ENTITY *createdEntity = (SHIP_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
            if (createdEntity)
                createdEntity->m_player = (dword)m_player;
        }
        else
        {
            if (m_cannonId < 0)
            {
                dword spawnedId =
                    m_api->CreateEntityDefault(typeName, m_entries[defRecordIndex].m_level + m_levelOffset + 1, 0);
                m_cannonId = (int)spawnedId;
                m_entries[defRecordIndex].m_entityId = (int)spawnedId;
            }
            else
            {
                m_entries[defRecordIndex].m_entityId = -1;
            }

            SHIP_ENTITY *cannonEntity = (SHIP_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
            if (cannonEntity)
                cannonEntity->m_player = (dword)m_player;

            int cannonType = 0;
            if (player->m_ship.m_goods[0] < 0)
                cannonType = 1;
            if (player->m_ship.m_goods[0] + player->m_ship.m_goods[1] < 0)
                cannonType = 2;
            player->GetStat(1);

            m_api->Send_Message(0x0E, (dword)m_cannonId, m_id, g_strCannonLinkEventFormat, rec->m_subtype, 12,
                                &linkPos[0].f, 12, &linkAxis[0].f, cannonType, 0.3f, 1.0f);
            linkPos[0].d = 0;
            linkAxis[0].d = 0;
            linkPos[1].d = 0;
            linkAxis[1].d = 0;
            linkPos[2].d = 0;
            linkAxis[2].d = 0;

            m_api->Send_Message(0x7EC, (dword)m_entries[defRecordIndex].m_entityId, 0, g_strFormatSlice,
                                (dword)(strlen(player->m_ship.m_ammoName) + 1), player->m_ship.m_ammoName);
        }

        if (m_entries[defRecordIndex].m_entityId < 0)
            continue;

        m_entries[defRecordIndex].m_hitCount = 0;
        SHIP_ENTITY *spawnedEntity = (SHIP_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
        if (spawnedEntity)
        {
            spawnedEntity->m_destX = linkPos[0].f;
            spawnedEntity->m_destY = linkPos[1].f;
            spawnedEntity->m_destZ = linkPos[2].f;
            spawnedEntity->m_destAxisX = linkAxis[0].f;
            spawnedEntity->m_destAxisY = linkAxis[1].f;
            spawnedEntity->m_destAxisZ = linkAxis[2].f;
        }

        SHIP_ENTITY *entity;
        switch (rec->m_type)
        {
            case 203:
                entity = (SHIP_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
                if (entity)
                {
                    entity->m_flags |= 1;
                    entity->m_meshHandle = 0xFFFFFFFF;
                    entity->m_radius = m_renderService->GetBounds(0xFFFFFFFF, &entity->m_max.x, &entity->m_min.x);
                    memset(&entity->unk_128, 0, 3 * sizeof(dword));
                }
                break;

            case 206:
                entity = (SHIP_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
                if (entity)
                {
                    entity->m_meshHandle = m_api->LoadResourceByName(1, rec->m_name);
                    entity->m_flags = 27;
                    entity->m_radius =
                        m_renderService->GetBounds(entity->m_meshHandle, &entity->m_max.x, &entity->m_min.x);
                    memset(&entity->unk_128, 0, 3 * sizeof(dword));
                    m_modelId = m_entries[defRecordIndex].m_entityId;
                }
                if (player->m_profile.m_isPlayer == 1)
                {
                    m_api->SetWatcher(1, m_id, 2);
                    m_state.m_flags = 1;
                    m_api->Send_Message(2026, m_api->FindEntityByName(g_strCameraFollowEntity, 0), m_id,
                                        g_strFormatLong2, 1, (dword)m_modelId);
                }
                break;

            case 200:
            case 201:
                entity = (SHIP_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
                if (entity)
                {
                    entity->m_meshHandle = m_api->LoadResourceByName(1, rec->m_name);
                    entity->m_flags = 0x812;
                    if (rec->m_subtype != 0xDC && rec->m_subtype != 0xE0)
                        entity->m_flags = 0x81A;
                    if (m_alphablenderHandle >= 0)
                    {
                        ALPHABLENDER_ITEM_API *alphaBlender = (ALPHABLENDER_ITEM_API *)m_api->Send_Message(
                            0x10002, (dword)m_alphablenderHandle, m_id, (char *)"l", (dword)m_alphablenderData);
                        alphaBlender->Load(entity->m_meshHandle);
                        if (alphaBlender->GetCount())
                        {
                            alphaBlender->SetMatrix((ALPHABLENDER_MATRIX *)&entity->m_matrix);
                            alphaBlender->ComputeBounds();
                        }
                    }
                    entity->m_radius =
                        m_renderService->GetBounds(entity->m_meshHandle, &entity->m_max.x, &entity->m_min.x);
                    memset(&entity->unk_128, 0, 3 * sizeof(dword));
                }
                break;

            case 202:
                player->m_rig.m_maxRig++;
                entity = (SHIP_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
                if (entity)
                {
                    const char *sailBase = m_idf.GetField(
                        player->m_profile.m_nation,
                        (rec->m_subtype == 6 && m_player && m_player->m_profile.m_rankNum > 4) ? g_strFieldEmbSail
                                                                                               : g_strFieldSail_0);
                    if (!sailBase)
                        sailBase = g_strSailBaseFallback;

                    char pathBuffer[64];
                    sprintf(pathBuffer, g_strSailDirkTextureFormat, sailBase);
                    word firstTex = (word)(m_renderService->LoadTextureResource((dword)pathBuffer) & 0xFFFF);
                    sprintf(pathBuffer, g_strSailTextureFormat, sailBase);
                    word secondTex = (word)(m_renderService->LoadTextureResource((dword)pathBuffer) & 0xFFFF);

                    dword mode = IsMode((int)rec->m_subtype) ? 0u : 2u;
                    m_api->Send_Message(0x0E, entity->m_entityId, m_id, g_strSailEventFormat, rec->m_name,
                                        defRecordIndex, (dword)secondTex, (dword)firstTex, mode, (dword)sailCounter);
                }
                ++sailCounter;
                break;

            case 204:
                entity = (SHIP_ENTITY *)m_api->GetEntity((dword)m_entries[defRecordIndex].m_entityId);
                if (entity)
                {
                    const char *flagField = m_idf.GetField(player->m_profile.m_nation, g_strFieldFlag_0);
                    word flagTexture;
                    if (flagField)
                        flagTexture = (word)(m_renderService->LoadTextureResource((dword)flagField) & 0xFFFF);
                    else
                        flagTexture =
                            (word)(m_renderService->LoadTextureResource((dword)g_strCheckerTextureFile) & 0xFFFF);

                    m_api->Send_Message(13, entity->m_entityId, m_id, g_strCommandBw, 75, (dword)flagTexture);
                    if (rec->m_subtype == 2)
                        m_api->Send_Message(13, entity->m_entityId, m_id, g_strCommandB, 81);
                    else if (rec->m_subtype == 1)
                        m_api->Send_Message(13, entity->m_entityId, m_id, g_strCommandB_0, 79);
                    m_api->Send_Message(13, entity->m_entityId, 0, g_strCommandBf, 76, 4.5f);
                }
                break;

            default:
                break;
        }

        if (defRecordIndex == 1)
        {
            m_shipMeshHandle = entity->m_meshHandle;
            m_box.x = (float)fabs(entity->m_min.x) + entity->m_max.x;
            m_box.y = (float)fabs(entity->m_min.y) + entity->m_max.y;
            m_box.z = (float)fabs(entity->m_min.z) + entity->m_max.z;
            m_meshOffset = SHIP_VECTOR_FROM_FLOATS(entity->m_destX, entity->m_destY, entity->m_destZ);
            m_radius = entity->m_radius;

            dword damageDefIndex = entity->m_damageIndex + 1;
            m_damageHandle = (int)m_api->CreateEntityDefault(g_strEntityTypeDamage, damageDefIndex, 0);
            SHIP_ENTITY *damageEntity = (SHIP_ENTITY *)m_api->GetEntity((dword)m_damageHandle);
            if (damageEntity)
            {
                damageEntity->m_ownerEntityId = entity->m_entityId;
                damageEntity->m_player = (dword)m_player;
            }
            m_api->Send_Message(0x0E, (dword)m_damageHandle, m_id, (char *)0);

            m_watertrailHandle = (int)m_api->CreateEntityDefault(g_strEntityTypeWatertrail, 40, 0);
            SHIP_ENTITY *watertrailEntity = (SHIP_ENTITY *)m_api->GetEntity((dword)m_watertrailHandle);
            if (watertrailEntity)
                watertrailEntity->m_ownerEntityId = entity->m_entityId;

            m_smokeHandle = (int)m_api->CreateEntityDefault(g_strEntityTypeSmoke, 40, 0);
            SHIP_ENTITY *smoke = (SHIP_ENTITY *)m_api->GetEntity((dword)m_smokeHandle);
            if (smoke)
                smoke->m_ownerEntityId = entity->m_entityId;
        }
    }

    m_idf.Close();

    for (int entryIndex = 0; entryIndex < m_entryCount; ++entryIndex)
    {
        SHIP_ENTITY *entity = (SHIP_ENTITY *)m_api->GetEntity((dword)m_entries[entryIndex].m_entityId);
        if (entity)
        {
            entity->m_player = (dword)m_player;
            entity->m_ownerShipId = m_id;
            int ownerIndex = m_entries[entryIndex].m_ownerIndex;
            if (ownerIndex == 0)
                m_api->LinkEntity(entity->m_entityId, m_id);
            else
                m_api->LinkEntity(entity->m_entityId, (dword)m_entries[ownerIndex].m_entityId);
        }
    }

    free(records);

    unk_26E10 = 0xFFFFFFFF;
    unk_26E14 = 0;
    unk_26E18 = 0;
    m_api->Send_Message(0x10006, (dword)m_alphablenderHandle, m_id, (char *)"l", (dword)m_alphablenderData);

    for (int flagEntryIndex = 0; flagEntryIndex < m_entryCount; ++flagEntryIndex)
    {
        if (m_entries[flagEntryIndex].m_type == 204)
            m_api->Send_Message(13, (dword)m_entries[flagEntryIndex].m_entityId, m_id, g_strCommandB_1, 90);
    }

    return 1;
}
