#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHIP.h"

// ---------------------------------------------------------------------------
// 0x10003bc0: SHIP::Init(void *api)
// ---------------------------------------------------------------------------
// SHIP::Init(void * api)  -- reference 0x10003bc0 (1250 bytes)
// Notes:
//  - All referenced SHIP/SHIP_STATE/SHIP_API/SHIP_IDF/SHIP_PATH/SHIP_GAME_INFO_LAYOUT
//    fields and methods already exist in SHIP.h with the names used below.
//  - Reference uses the automatic SHIP_IDF destructor at the end of the local
//    scope (sub_10003050, which closes the handle and frees the index buffers).
//    There is NO separate explicit Close() call in the reference Init, so the
//    explicit idf.Close() in the old partial version is intentionally removed.
//  - api->s40 returns dword in the existing interface; a typed accessor
//    (SHIP_COORD * / PLAYER * / Entity *) would avoid the dword->pointer cast.
//  - unk_1001E998, byte_1001E9A0 and byte_1001E99C already exist as globals.

dword SHIP::Init(void * apiPtr)
{
    SHIP_API * api = (SHIP_API *)apiPtr;

    dword_1001E984 = api->s12();
    m_api = api;
    if (!api)
        return 0;

    void * key2 = api->s50(2);
    m_service2 = (SHIP_SERVICE2 *)api->s59(key2);
    if (!m_service2)
        return 0;

    void * key3 = api->s50(3);
    m_service3 = (SHIP_SERVICE3 *)api->s59(key3);
    if (!m_service3)
        return 0;

    void * dispatch = api->s60((void *)-1);
    if (!dispatch)
        return 0;
    m_controls = (SHIP_CONTROLS *)((SHIP_API *)dispatch)->s46(
        3028, 0, 0, (char *)unk_1001E998);

    m_state.m_speed.x = 0.0f;
    m_state.m_speed.y = 0.0f;
    m_state.m_speed.z = 0.0f;
    m_state.m_angSpeed.x = 0.0f;
    m_state.m_angSpeed.y = 0.0f;
    m_state.m_angSpeed.z = 0.0f;
    m_waveA.x = 0.0f;
    m_waveA.y = 0.0f;
    m_waveA.z = 0.0f;
    m_waveB.x = 0.0f;
    m_waveB.y = 0.0f;
    m_waveB.z = 0.0f;
    m_waveC.x = 0.0f;
    m_waveC.y = 0.0f;
    m_waveC.z = 0.0f;

    m_flags = 0x11;
    m_40 = 20;
    m_state.m_timeAccum = 0.0f;
    m_4790 = 0;
    m_state.m_1B0 = 0.0f;
    m_state.m_sailState = 0.0f;
    m_state.m_08 = 0.01f;
    m_state.m_0C = 0.04f;
    m_state.m_10 = 0.2f;
    m_state.m_14 = 0.5f;
    m_state.m_18 = 0.002f;
    m_state.m_1C = 0.0707f;
    m_state.m_flags = 0;
    m_4750 = 1.0f;
    m_4758 = 0.0f;
    m_475C = 0;
    m_4760 = 0;
    m_473C = 0;
    m_4748 = 1;
    m_state.m_entityId = (dword)-1;
    m_state.m_enemyId = (dword)-1;
    m_4754 = 0;
    m_47BC = 9.0e9f;
    m_entries = 0;
    m_entryCount = 0;

    m_4774 = (int)api->s42(aAlphablender, 0);

    void * mainDispatch = api->s60((void *)-1);
    m_mainPlayer = (PLAYER *)((SHIP_API *)mainDispatch)->s46(
        0xBC5, 0, (dword)-1, 0);

    m_477C = (int)api->s42(aExplosionX, 0);
    if (m_477C == -1)
        m_477C = (int)api->s35(aExplosionX_0, 34, 0);

    dword coordId = api->s42(aCoordinator_0, 0);
    m_coordinator = (SHIP_COORD *)(dword)api->s40(coordId);
    m_48CC = 0;

    SHIP_GAME_INFO_LAYOUT * env =
        (SHIP_GAME_INFO_LAYOUT *)api->s31();
    if (!env)
        return 0;

    m_path = new SHIP_PATH(byte_1001E9A0, byte_1001E99C, env->language);
    if (!m_path)
        return 0;

    m_path->ResolveText(m_textHoldFull, aShipHoldisfull);
    m_path->ResolveText(m_textYouGot, aShipYougot);
    m_path->ResolveText(m_textDestroy, aShipDestroy);
    m_path->ResolveText(m_textExp, aShipExppoints);
    m_path->ResolveText(m_textCritical, aShipCriticalHi);

    memset(m_goodsNames, 0, sizeof(m_goodsNames));

    {
        SHIP_IDF idf;
        if (idf.Open(FileName))
        {
            char buffer[260];
            for (int i = 0; i < 128; ++i)
            {
                const char * name = idf.GetField(i, aFilename_0);
                if (!name)
                    break;
                sprintf(buffer, aResourceTextsS_0, env->language, name);
                FILE * f = fopen(buffer, aRb);
                if (f)
                {
                    fread(m_goodsNames[i], 0x80, 1, f);
                    fclose(f);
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
//   0x10004150..0x1000418A (after m_48CC++, around the enemy->m_player name
//   copy only), with catch(int) and catch(...) handlers that log through
//   dword_1001E984 and rethrow (throw 0 / throw).  Translated as a natural
//   try/catch around that exact range.
// - The catch log string is a .rdata literal in the reference:
//   "SHIP::Execute(...)state.enemy_id:zero logic pointer" (0x1001B227);
//   like the other SHIP methods it is written as a literal here.
// - Uses existing SHIP_PLAYER_HOLDER (PLAYER* at +0x50), PLAYER,
//   SHIP_STATE doubles m_1B8/m_1C0 and dword fields.

dword SHIP::Realize(dword delta)
{
    PLAYER * player = m_player;
    if (!player)
        throw aShipExecuteZer;

    SHIP_PLAYER_HOLDER * enemy =
        (SHIP_PLAYER_HOLDER *)m_api->s40(m_state.m_enemyId);
    if (enemy && !enemy->m_player)
        return 0;

    m_48CC++;
    try
    {
        if (enemy && enemy->m_player)
            strcpy(m_state.m_nameA, enemy->m_player->m_profile.m_name);
    }
    catch (int e)
    {
        dword_1001E984->Log((void *)e);
        dword_1001E984->Log(
            (void *)"SHIP::Execute(...)state.enemy_id:zero logic pointer");
        throw 0;
    }
    catch (...)
    {
        dword_1001E984->Log(
            (void *)"SHIP::Execute(...)state.enemy_id:zero logic pointer");
        throw;
    }

    SHIP_PLAYER_HOLDER * other =
        (SHIP_PLAYER_HOLDER *)m_api->s40(m_state.m_entityId);
    if (other && other->m_player)
        strcpy(m_state.m_nameB, other->m_player->m_profile.m_name);

    if (m_coordinator && m_mainPlayer && m_mainPlayer == player)
    {
        dword flags = m_coordinator->s13(13);
        if (flags & 8)
        {
            flags &= ~8u;
            m_mainPlayer->m_ship.m_hullCur = m_mainPlayer->m_ship.m_hullMax;
            m_mainPlayer->m_ship.m_hullRatio = 1.0f;
            m_mainPlayer->m_ship.m_crewCur = m_mainPlayer->m_ship.m_crewMax;
            m_mainPlayer->m_ship.m_crewRatio = 1.0f;

            dword data[2];
            data[0] = 0;
            data[1] = 1104006501u;
            for (int i = 0; i < m_entryCount; ++i)
            {
                SHIP_ENTRY * entry = &m_entries[i];
                if (entry->m_type == 0xCA)
                {
                    m_api->s46(0x15, (dword)entry->m_entityId, 0, aLs,
                               0x1005, 8, data);
                }
            }
        }
        if (flags & 0x80)
        {
            flags &= ~0x80u;
            int r = rand();
            m_mainPlayer->AdvanceTime(r + 100);
        }
        if (flags & 0x100)
        {
            flags &= ~0x100u;
            int money = m_mainPlayer->m_profile.m_items[0];
            if (money < 1000000)
                m_mainPlayer->m_profile.m_items[0] = money + 100000;
        }
        m_coordinator->s14(13, flags);
    }

    m_48BC += delta;

    if (!m_player || m_player->m_profile.m_isPlayer != 1)
    {
        if (m_state.m_flags & 1)
        {
            m_state.m_flags &= ~1u;
            m_api->s62(0, m_id, 2);
        }
    }
    else if (!(m_state.m_flags & 1))
    {
        m_state.m_flags = 1;
        m_api->s62(1, m_id, 2);
    }

    PLAYER * p = m_player;
    if (p && m_mainPlayer && p->m_ship.m_hullRatio < 1.0f)
    {
        int stat = p->GetStat(1);
        if (1.5f / (fabs((double)stat) + 1.0f) <= p->m_ship.m_hullRatio)
        {
            double date =
                ((((double)p->m_date.m_minute * 0.016666666666666666 +
                   (double)p->m_date.m_hour) * 0.041666666666666664 +
                  (double)p->m_date.m_day) * 0.03225806451612903 +
                 (double)p->m_date.m_month) * 0.08333333333333333 +
                (double)p->m_date.m_year;

            if (m_lastDate == 0.0)
            {
                m_lastDate = date;
            }
            else
            {
                double diff = date - m_lastDate;
                if (diff > 0.0)
                {
                    double power = (double)p->m_ship.m_crewCur * 0.7f *
                                   (diff * 372.0);
                    int stat2 = p->GetStat(1);
                    double scale = (double)stat2 * 0.44444445f;
                    if (scale > 5.0f)
                        scale = 5.0f;
                    double repair = scale * power;

                    int hullCur = p->m_ship.m_hullCur;
                    int hullMax = p->m_ship.m_hullMax;
                    if ((double)hullMax < (double)hullCur + repair)
                        repair = (double)(hullMax - hullCur);

                    double amount = repair * 0.1f;
                    double planks = ceil(amount - m_state.m_1B8);
                    int taken = p->TakeGoods(aPlanks, (int)planks);
                    double accum = (double)taken + m_state.m_1C0;
                    m_state.m_1C0 = accum;
                    if (amount > accum)
                        amount = accum;
                    m_state.m_1C0 = accum - amount;

                    double total =
                        amount * 9.99999985098839 + m_state.m_1B8;
                    int whole = (int)total;
                    int newCur = whole + p->m_ship.m_hullCur;
                    p->m_ship.m_hullCur = newCur;
                    m_state.m_1B8 = total - (double)whole;

                    int maxHull = p->m_ship.m_hullMax;
                    if (newCur >= maxHull)
                    {
                        p->m_ship.m_hullCur = maxHull;
                        m_state.m_1B8 = 0.0;
                    }
                    p->m_ship.m_hullRatio =
                        (double)p->m_ship.m_hullCur / (double)maxHull;
                }
                m_lastDate = date;
            }
        }
    }

    if (m_48CC == 2)
    {
        for (int j = 0; j < 200; ++j)
        {
            m_service2->s37(m_id);
            m_state.m_pos.x = m_value[0];
            m_state.m_pos.y = m_value[1];
            m_state.m_pos.z = m_value[2];
            m_state.m_ang.x = m_value[3];
            m_state.m_ang.y = m_value[4];
            m_state.m_ang.z = m_value[5];
            WaveMotion(0.03f);
            m_value[0] = m_state.m_pos.x;
            m_value[1] = m_state.m_pos.y;
            m_value[2] = m_state.m_pos.z;
            m_value[3] = m_state.m_ang.x;
            m_value[4] = m_state.m_ang.y;
            m_value[5] = m_state.m_ang.z;
        }
    }

    for (int k = (int)delta; k >= 0; k -= 1700)
    {
        dword step = (k <= 1700) ? (dword)k : 1700u;
        AdvancedExecute(step);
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
//   via dword_1001E984 and rethrow (throw 0 / throw).  The catch log string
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
    int   m_goodsIndex;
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
        if (dist > m_134 * 4.0f)
            m_48CC = 0;

        m_state.m_pos.x = m_value[0];
        m_state.m_pos.y = m_value[1];
        m_state.m_pos.z = m_value[2];
        m_state.m_ang.x = m_value[3];
        m_state.m_ang.y = m_value[4];
        m_state.m_ang.z = m_value[5];

        PLAYER * player = m_player;
        if (player)
        {
            m_state.m_18 = 0.002f;

            float crewFactor = 1.0f;
            int crewCur = player->m_ship.m_crewCur;
            int crewMax = player->m_ship.m_unk_528;
            if (crewCur < crewMax)
                crewFactor = 1.0f - (float)(crewMax - crewCur) * 0.8f /
                                     (float)crewMax;

            float hullFactor = 1.0f;
            if (player->m_ship.m_hullRatio < 0.5f)
                hullFactor = player->m_ship.m_hullRatio * 0.4f + 0.8f;

            float rig = (player->m_rig.m_rigRatio + 0.1f) * 0.90909088f;
            float force = rig * hullFactor;
            m_state.m_08 = m_48B0 / force;
            float drag = force * crewFactor;
            m_state.m_0C = m_48B4 / drag;
            m_state.m_10 = m_48B8 / ((drag + 1.0f) * 0.5f);

            if (player->m_ship.m_hullCur > 0)
            {
                if ((byte)rand() == 0xFF)
                    m_service3->s01(aShipSound, &m_state.m_pos, 0);

                if (fabs(m_state.m_ang.x) > 0.7 ||
                    fabs(m_state.m_ang.z) > 0.7 ||
                    m_state.m_pos.y > 0.5f ||
                    m_state.m_pos.y < -0.5f)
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
                    m_waveA.x = 0.0f;
                    m_waveA.y = 0.0f;
                    m_waveA.z = 0.0f;
                    m_waveB.x = 0.0f;
                    m_waveB.y = 0.0f;
                    m_waveB.z = 0.0f;
                    m_value[3] = 0.0f;
                    m_value[5] = 0.0f;
                    m_service2->s37(m_id);
                }

                SHIP_IDF idf;
                bool opened = false;
                int cargoWeight = 0;
                dword itemId = m_api->s42(aItem, 0);
                while (itemId != (dword)-1)
                {
                    SHIP_ENTITY * item =
                        (SHIP_ENTITY *)m_api->s40(itemId);
                    float ex = item->m_matrix.m30 - m_matrix.m30;
                    float ey = item->m_matrix.m31 - m_matrix.m31;
                    float ez = item->m_matrix.m32 - m_matrix.m32;
                    float itemDist =
                        (float)sqrt(ex * ex + ey * ey + ez * ez);
                    if (itemDist < m_134)
                    {
                        if (!opened)
                        {
                            idf.Open(aResourceWorlds_0);
                            opened = true;
                            for (int i = 0; i < 128; ++i)
                            {
                                if (!idf.GetField(i, aName))
                                    break;
                                int type = 0;
                                int weight = 0;
                                const char * s = idf.GetField(i, aType);
                                sscanf(s, Format, &type);
                                s = idf.GetField(i, aWeight);
                                sscanf(s, aD_0, &weight);
                                if (type == 1)
                                {
                                    cargoWeight +=
                                        (int)((float)player->m_ship.m_goods[i] *
                                              weight * 0.05f);
                                }
                                else
                                {
                                    cargoWeight +=
                                        player->m_ship.m_goods[i] * weight;
                                }
                            }
                        }

                        SHIP_ITEM_QUERY query;
                        query.m_defaults[0] = 0.3f;
                        query.m_defaults[1] = 0.7f;
                        query.m_defaults[2] = 0.1f;
                        query.m_defaults[3] = 0.0f;
                        int amount;
                        m_api->s46(0x15, itemId, 0, aLl_0,
                                   &query.m_goodsIndex, &amount);
                        int goodsIndex = query.m_goodsIndex;
                        int weight = 0;
                        const char * ws =
                            idf.GetField(goodsIndex, aWeight_0);
                        sscanf(ws, aD_1, &weight);

                        if (cargoWeight + amount * weight <= m_state.m_1CC)
                        {
                            for (int j = 0; j < 32; ++j)
                                m_tailIds[j] = (dword)-1;
                            player->m_ship.m_goods[goodsIndex] += amount;
                            if (m_state.m_flags & 1)
                            {
                                m_service3->s01(aShipItem, &m_state.m_pos, 0);
                                m_service3->s01(aCatch, 0, 0);
                                int msg =
                                    (int)m_api->s42(aMessageTermina_0, 0);
                                if (msg >= 0)
                                {
                                    sprintf(m_formatBuffer, m_textYouGot,
                                            amount,
                                            m_goodsNames[goodsIndex]);
                                    m_api->s46(0x0E, (dword)msg, 0, aS_1,
                                               (dword)(strlen(
                                                    m_formatBuffer) + 1),
                                               m_formatBuffer);
                                }
                            }
                            m_api->s45(12, 0, itemId, (char *)0);
                        }
                        else
                        {
                            bool known = false;
                            for (int k = 0; k < 32; ++k)
                            {
                                if (itemId == m_tailIds[k])
                                {
                                    known = true;
                                    break;
                                }
                            }
                            if (!known)
                            {
                                int msg =
                                    (int)m_api->s42(aMessageTermina, 0);
                                if (msg >= 0)
                                {
                                    sprintf(m_formatBuffer, m_textHoldFull,
                                            m_goodsNames[goodsIndex]);
                                    m_api->s46(0x0E, (dword)msg, 0, aS_0,
                                               (dword)(strlen(
                                                    m_formatBuffer) + 1),
                                               m_formatBuffer);
                                }
                                for (int m = 0; m < 32; ++m)
                                {
                                    if (m_tailIds[m] == (dword)-1)
                                    {
                                        m_tailIds[m] = itemId;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    itemId = m_api->s43();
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
            if (m_47C8 != -1)
                m_47C8 = -1;
        }
        else if (m_47C8 == -1)
        {
            m_47C8 = (int)m_service3->s01(aShipRotate, &m_state.m_pos, 0);
        }

        if (m_4738 > 0.0)
        {
            m_4738 -= seconds;
            int r = rand();
            m_state.m_ang.z = ((float)r - 16383.5f) * m_4734 * dt *
                              0.0000030518511f + m_state.m_ang.z;
        }
        return 1;
    }
    catch (int e)
    {
        dword_1001E984->Log((void *)e);
        dword_1001E984->Log((void *)"SHIP::AdvancedExecute(DWORD dtime)");
        throw 0;
    }
    catch (...)
    {
        dword_1001E984->Log((void *)"SHIP::AdvancedExecute(DWORD dtime)");
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x1000b6f0: SHIP::f5(dword msg, dword key, dword flags)
// ---------------------------------------------------------------------------
// SHIP::f5(dword msg, dword key, dword flags) -- reference 0x1000b6f0 (655 bytes)
// Notes:
//  - All SHIP_ENTRY and SHIP fields used below already exist in SHIP.h.
//  - asc_1001D6C8 is a module-local "l" string literal not declared in
//    SHIP_data.h; the existing code uses (char *)"l" here, which is kept.
//  - No new struct fields or interface methods are required.

dword SHIP::f5(dword msg, dword key, dword flags)
{
    (void)flags;

    if (msg == 256)
    {
        switch (m_controls->FindControl(0, key))
        {
        case 0:
            m_48C9 = 1;
            return 1;

        case 1:
            m_48C8 = 1;
            return 1;

        case 2:
        {
            if (m_state.m_sailLevel < 2 &&
                !m_service3->s13(aSetsail))
            {
                m_service3->s01(aSetsail_0, 0, 0);
            }

            m_state.m_sailLevel++;
            if (m_state.m_sailLevel >= 3)
                m_state.m_sailLevel = 2;
            m_state.m_flags &= ~0xEu;
            m_state.m_sailState = (float)m_state.m_sailLevel * 0.5f;

            for (int i = 0; i < m_entryCount; ++i)
            {
                SHIP_ENTRY * entry = &m_entries[i];
                if (entry->m_type == 202)
                {
                    int level = m_state.m_sailLevel;
                    bool active;
                    if (level == 0)
                        active = true;
                    else if (level == 1)
                        active = (entry->m_subtype == 1 ||
                                  entry->m_subtype == 4);
                    else
                        active = false;

                    m_api->s46(21, entry->m_entityId, 0, (char *)"l",
                               4098 - (active ? 1 : 0));
                }
            }
            return 1;
        }

        case 3:
        {
            if (m_state.m_sailLevel > 0 &&
                !m_service3->s13(aBreaksail))
            {
                m_service3->s01(aBreaksail_0, 0, 0);
            }

            m_state.m_sailLevel--;
            if (m_state.m_sailLevel < 0)
                m_state.m_sailLevel = 0;
            m_state.m_flags &= ~0xEu;
            m_state.m_sailState = (float)m_state.m_sailLevel * 0.5f;

            for (int i = 0; i < m_entryCount; ++i)
            {
                SHIP_ENTRY * entry = &m_entries[i];
                if (entry->m_type == 202)
                {
                    int level = m_state.m_sailLevel;
                    bool active;
                    if (level == 0)
                        active = true;
                    else if (level == 1)
                        active = (entry->m_subtype == 1 ||
                                  entry->m_subtype == 4);
                    else
                        active = false;

                    m_api->s46(21, entry->m_entityId, 0, (char *)"l",
                               4098 - (active ? 1 : 0));
                }
            }
            return 1;
        }

        default:
            return 1;
        }
    }

    if (msg == 257)
    {
        int control = m_controls->FindControl(0, key);
        if (control == 0)
        {
            m_48C9 = 0;
            return 1;
        }
        if (control == 1)
        {
            m_48C8 = 0;
            return 1;
        }
    }

    return 1;
}

// SHIP::CriticalHit(PLAYER * iam, PLAYER * enemy, CVECTOR pnt)
// reference 0x1000d290 (1350 bytes)
// Notes:
//  - The reference wraps the body in a C++ try/catch: catch(int e) logs e and
//    the function signature then rethrows as throw 0 (SEH __TI1H); catch(...)
//    logs the signature and rethrows. The signature string is the literal
//    "SHIP::CriticalHit(PLAYER *iam, PLAYER *enemy, CVECTOR pnt)" at
//    0x1001b2fc (IDA aShipCriticalhi). There is no named global for it in
//    SHIP_data.h; like b_physics.cpp, use the literal (or add a global).
//  - All PLAYER / SHIP_PLAYER_SHIP / SHIP_ENTITY / SHIP fields used below
//    already exist in SHIP.h.
//  - SHIP_API::s40 currently returns dword; typed returns would remove the
//    casts to SHIP_ENTITY*/PLAYER*.
//  - asc_1001D76C is the module-local "l" literal; keep (char *)"l" or add a
//    separate string global if exact placement matters.
//  - Float constants 0.00000091555529f == flt_1001B4E0 (0x3575c47b),
//    0.000009155553f == flt_1001B4E4 (0x37199acd). The rand() arguments are
//    left-to-right in the call so VC6's right-to-left evaluation evaluates
//    f7, f6(random), f5, f4, f3(random), f2, f1(random), matching the asm.

int SHIP::CriticalHit(PLAYER * iam, PLAYER * enemy, CVECTOR pnt)
{
    try
    {
        if (!enemy)
            return 0;

        int divisor = _strcmpi(enemy->m_ship.m_model, String2) != 0
                          ? 200
                          : 500;
        if (rand() % divisor)
            return 0;

        if (iam &&
            (iam->m_profile.m_isPlayer == 1 ||
             enemy->m_profile.m_isPlayer == 1))
        {
            int msg = (int)m_api->s42(aMessageTermina_2, 0);
            m_api->s46(0x0E, (dword)msg, 0, aS_4,
                       strlen(m_textCritical) + 1, m_textCritical);
        }

        m_api->s46(0x0E, (dword)m_477C, 0, aS_5, 12, &pnt);

        iam->m_ship.m_crewCur = 0;
        iam->ApplyDamage(3000, 0);
        enemy->AdvanceTimeFor(iam->m_ship.m_hullMax / 4, iam, 2);

        int diff = enemy->m_ship.m_field_7C0 -
                   iam->m_ship.m_field_7C0;
        int mult = 1;
        if (diff > 0)
            mult = diff;
        int exp = mult * (iam->m_ship.m_hullMax / 4);

        if (enemy->m_profile.m_isPlayer == 1)
        {
            sprintf(m_formatBuffer, m_textExp, exp);
            int msg = (int)m_api->s42(aMessageTermina_3, 0);
            m_api->s46(0x0E, (dword)msg, 0, aS_6,
                       strlen(m_formatBuffer) + 1, m_formatBuffer);
        }

        if (iam->m_ship.m_hullCur == 0)
        {
            if ((byte)iam->m_state & 2)
                iam->m_unk_08C = (dword)enemy;

            Sink(iam);

            m_service3->s01(aMastFall_0, &m_state.m_pos, 0);
            srand(GetTickCount());

            for (int i = 2; i < m_entryCount; ++i)
            {
                SHIP_ENTRY * entry = &m_entries[i];
                if (entry->m_entityId != -1 && entry->m_type == 200)
                {
                    SHIP_ENTITY * src =
                        (SHIP_ENTITY *)(dword)m_api->s40(
                            (dword)entry->m_entityId);
                    if (src->m_field_0C & 8)
                    {
                        dword fallId = m_api->s35(aFall_0, 2, 0);
                        SHIP_ENTITY * tgt =
                            (SHIP_ENTITY *)(dword)m_api->s40(fallId);
                        if (!tgt)
                            break;

                        tgt->m_destX = src->m_matrix.m30;
                        tgt->m_destY = src->m_matrix.m31;
                        tgt->m_destZ = src->m_matrix.m32;
                        tgt->m_destA = src->m_ax;
                        tgt->m_destB = src->m_ay;
                        tgt->m_destC = src->m_az;

                        m_api->s46(0x0E, tgt->m_field_04, 0, aLfffffff_0,
                                   0x104,
                                   (float)(rand() - 0x7FFF) *
                                       0.00000091555529f,
                                   0.4f,
                                   (float)(rand() - 0x7FFF) *
                                       0.00000091555529f,
                                   0.0f, 0.0f,
                                   (float)(rand() - 0x3FFF) *
                                       0.000009155553f,
                                   0.5f);

                        m_api->s82(src->m_field_04);
                        m_api->s81(src->m_field_04, tgt->m_field_04);

                        src->m_field_0C = 0x812;
                        memset(&src->m_destX, 0, 0x18);

                        tgt->m_f110 = 0.0f;
                        tgt->m_f114 = 0.0f;
                        tgt->m_f118 = 0.0f;
                        tgt->m_f11C = src->m_f11C;
                        tgt->m_f120 = src->m_f120;
                        tgt->m_f124 = src->m_f124;

                        m_entries[i].m_entityId = -1;
                    }
                }
            }

            for (int j = 2; j < m_entryCount; ++j)
            {
                SHIP_ENTRY * entry = &m_entries[j];
                if (entry->m_entityId != -1 && entry->m_type == 200 &&
                    entry->m_subtype == 220)
                {
                    SHIP_ENTITY * entity =
                        (SHIP_ENTITY *)(dword)m_api->s40(
                            (dword)entry->m_entityId);
                    if (entity)
                    {
                        m_api->s46(0x10005, (dword)m_4774, 0,
                                   (char *)"l", entity->m_field_10);
                    }
                    m_api->s82((dword)m_entries[j].m_entityId);
                    m_api->s37((dword)m_entries[j].m_entityId);
                    m_entries[j].m_entityId = -1;
                }
            }
        }

        return 1;
    }
    catch (int e)
    {
        dword_1001E984->Log((void *)e);
        dword_1001E984->Log(
            (void *)"SHIP::CriticalHit(PLAYER *iam, PLAYER *enemy, CVECTOR pnt)");
        throw 0;
    }
    catch (...)
    {
        dword_1001E984->Log(
            (void *)"SHIP::CriticalHit(PLAYER *iam, PLAYER *enemy, CVECTOR pnt)");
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

int SHIP::Sink(PLAYER * player)
{
    player->m_state &= ~2u;
    m_47C4 = (int)m_service3->s01(aShipSink, &m_state.m_pos, 1);
    m_service3->s01(aSayShipSink, 0, 0);

    int goodsIdx[13] = { 0, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18 };
    int kept = 0;

    for (int a = 0; a < 13; ++a)
    {
        int * count = &player->m_ship.m_goods[goodsIdx[a]];
        if (*count > 0 && (rand() & 1))
        {
            ++kept;
        }
        else
        {
            *count = 0;
        }
    }

    int spawn = 0;
    for (int b = 0; b < 13; ++b)
    {
        int idx = goodsIdx[b];
        int have = player->m_ship.m_goods[idx];
        if (have > 0)
        {
            int amount = have * rand() / 0x7FFF + 1;
            dword itemId = m_api->s35(aItem_0, 2, 0);

            float f10 = (float)(rand() - 0x4000) * m_boxX *
                        0.000030518509f;
            float v11 = (float)spawn * m_boxZ;
            ++spawn;
            float v12 = (v11 + v11) / (float)kept - m_boxZ;

            float px = v12 * m_matrix.m20 + f10 * m_matrix.m00 +
                       m_matrix.m30;
            float py = v12 * m_matrix.m21 + f10 * m_matrix.m01 +
                       m_matrix.m31;
            float pz = v12 * m_matrix.m22 + f10 * m_matrix.m02 +
                       m_matrix.m32;

            m_api->s46(0x0E, itemId, 0, aLlfffFffFff, idx, amount,
                       px, py, pz,
                       0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            player->m_ship.m_goods[idx] = 0;
        }
    }

    for (int c = 0; c < m_entryCount; ++c)
    {
        SHIP_ENTRY * entry = &m_entries[c];
        if (entry->m_type == 202)
            m_api->s46(0x15, entry->m_entityId, 0, (char *)"l", 4099);
    }

    return m_entryCount;
}

// SHIP::HitEffect(float x, float y, float z, int flag) -- reference 0x1000cb70 (1039 bytes)
// Notes:
//  - SHIP_ENTITY, SHIP_MATRIX, SHIP_MESH_VERTEX and SHIP_MESH_RESULT fields
//    already exist in SHIP.h. SHIP_SERVICE2::s20/s21/s25 are already declared.
//  - SHIP_SERVICE2::s21 currently returns void*; the existing REA signature is
//    a typed SHIP_MESH_RESULT*. A typed interface method would avoid the cast.
//  - All string globals (aLLFff) and constants already exist. The 0.33333334f,
//    32767.0f and 1000000000.0f literals are bit-exact to flt_1001B4D8,
//    flt_1001B4DC and 0x4E6E6B28 respectively.
//  - verts/tris are the same stack outputs reused by both s21 calls in the
//    reference (zeroed once before the search loop).
//  - Addition order in the local/world transforms and triangle centroids
//    follows the x87 operand order in the reference asm; it is algebraically
//    identical to the natural matrix/centroid expressions but keeps the
//    reference's float rounding order.

void SHIP::HitEffect(float x, float y, float z, int flag)
{
    if (m_4770 == -1 || !m_player)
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

    SHIP_ENTITY * model =
        (SHIP_ENTITY *)(dword)m_api->s40((dword)m_modelId);
    dword modelHandle = model->m_field_10;

    float dx = x - model->m_matrix.m30;
    float dy = y - model->m_matrix.m31;
    float dz = z - model->m_matrix.m32;
    float lx = dx * model->m_matrix.m00 + dy * model->m_matrix.m01 +
               dz * model->m_matrix.m02;
    float ly = dz * model->m_matrix.m12 + dx * model->m_matrix.m10 +
               dy * model->m_matrix.m11;
    float lz = dx * model->m_matrix.m20 + dy * model->m_matrix.m21 +
               dz * model->m_matrix.m22;

    m_service2->s25(modelHandle, 0);
    int groupCount = m_service2->s20(modelHandle);

    float bestDist = 1000000000.0f;
    int bestGroup = -1;
    int bestTri = -1;

    void * verts = 0;
    void * tris = 0;

    for (int i = 0; i < groupCount; ++i)
    {
        SHIP_MESH_RESULT * res = (SHIP_MESH_RESULT *)m_service2->s21(
            &verts, &tris, modelHandle, i);
        if (!res || !verts || !tris)
            continue;

        int triCount = (int)res->m_count;
        SHIP_MESH_VERTEX * v = (SHIP_MESH_VERTEX *)verts;
        unsigned short * idx = (unsigned short *)tris;

        for (int j = 0; j < triCount; ++j)
        {
            SHIP_MESH_VERTEX * v0 = &v[idx[3 * j]];
            SHIP_MESH_VERTEX * v1 = &v[idx[3 * j + 1]];
            SHIP_MESH_VERTEX * v2 = &v[idx[3 * j + 2]];

            float cx = (v2->x + v0->x + v1->x) * 0.33333334f;
            float cy = (v0->y + v2->y + v1->y) * 0.33333334f;
            float cz = (v0->z + v2->z + v1->z) * 0.33333334f;

            float lxDelta = lx - cx;
            float lyDelta = ly - cy;
            float lzDelta = lz - cz;
            float dist = lxDelta * lxDelta + lyDelta * lyDelta +
                         lzDelta * lzDelta;

            if (dist < bestDist)
            {
                bestDist = dist;
                bestGroup = i;
                bestTri = j;
            }
        }
    }

    SHIP_MESH_RESULT * res = (SHIP_MESH_RESULT *)m_service2->s21(
        &verts, &tris, modelHandle, bestGroup);
    if (res && verts && tris)
    {
        SHIP_MESH_VERTEX * v = (SHIP_MESH_VERTEX *)verts;
        unsigned short * idx = (unsigned short *)tris;

        SHIP_MESH_VERTEX * v0 = &v[idx[3 * bestTri]];
        SHIP_MESH_VERTEX * v1 = &v[idx[3 * bestTri + 1]];
        SHIP_MESH_VERTEX * v2 = &v[idx[3 * bestTri + 2]];

        float cx = (v1->x + v2->x + v0->x) * 0.33333334f;
        float cy = (v0->y + v1->y + v2->y) * 0.33333334f;
        float cz = (v0->z + v1->z + v2->z) * 0.33333334f;

        float wx = cz * model->m_matrix.m20 + cx * model->m_matrix.m00 +
                   cy * model->m_matrix.m10 + model->m_matrix.m30;
        float wy = cz * model->m_matrix.m21 + cx * model->m_matrix.m01 +
                   cy * model->m_matrix.m11 + model->m_matrix.m31;
        float wz = cy * model->m_matrix.m12 + cz * model->m_matrix.m22 +
                   cx * model->m_matrix.m02 + model->m_matrix.m32;

        float cosA = (float)cos(m_value[4]);
        double sinA = sin(m_value[4]);
        int eventFlag = (rand() & 1) | 0x600;

        m_api->s46(0x0E, (dword)m_4770, 0, aLLFff, 600, eventFlag,
                   (double)wx, (double)wy, (double)wz,
                   (double)cosA, sinA);
    }
}

// SHIP::UpdateSails() -- reference 0x1000d7e0 (423 bytes)
// Notes:
//  - SHIP_IDF, SHIP_ENTRY, SHIP_SERVICE2, SHIP_DATA globals used below already
//    exist in SHIP.h / SHIP_data.h.
//  - aSDirkFt_0 ("%s_dirk.ft") and aSFt_0 ("%s.ft") exist as string globals
//    and are used instead of inline literals so the reference strings match.
//  - m_idf.GetField(index, name) is used for both the flag field and the sail
//    name; the reference does not check player for the non-emb_sail branch
//    (same potential null dereference as the original).
//  - No new struct fields, interfaces or string globals are required.

int SHIP::UpdateSails()
{
    int opened = m_idf.Open(aResourceWorlds_3);
    const char * flagName = aCheckerTf_0;
    PLAYER * player = m_player;

    if (player && opened)
        flagName = m_idf.GetField(player->m_profile.m_shipIndex, aFlag_1);

    word flagTex = (word)m_service2->s06(flagName);

    int result = m_entryCount;
    if (result > 0)
    {
        for (int i = 0; i < m_entryCount; ++i)
        {
            SHIP_ENTRY * entry = &m_entries[i];

            if (entry->m_type == 204)
            {
                m_api->s46(13, entry->m_entityId, 0, aBw_0, 75,
                           (dword)flagTex);
            }

            if (entry->m_type == 202 && opened)
            {
                const char * base;
                if (entry->m_subtype == 6 && m_player &&
                    m_player->m_profile.m_monthCount > 4)
                {
                    base = m_idf.GetField(m_player->m_profile.m_shipIndex,
                                          aEmbSail_0);
                }
                else
                {
                    base = m_idf.GetField(m_player->m_profile.m_shipIndex,
                                          aSail_1);
                }

                char buffer[64];
                sprintf(buffer, aSDirkFt_0, base);
                int texA = (int)m_service2->s06(buffer);
                sprintf(buffer, aSFt_0, base);
                int texB = (int)m_service2->s06(buffer);

                m_api->s46(21, entry->m_entityId, 0, aLll, 0x2000,
                           (dword)texB, (dword)texA);
            }

            result = i + 1;
        }
    }
    return result;
}

// ---------------------------------------------------------------------------
// 0x10001e60: SHIP::LoadDef()
// ---------------------------------------------------------------------------
// SHIP::LoadDef()  (0x10001E60, 3449 bytes)
//
// Required additions/notes:
// - SHIP_BASE needs a dword field at +0x028 (currently inside m_pad_01C;
//   the partial translation erroneously used m_40/+0x040).  It is named
//   m_unk_28 below; split m_pad_01C and add `dword m_unk_28; // +0x028`.
// - The two "l" format globals at 0x1001D12C and 0x1001D1AC are missing
//   from SHIP_data.h / 0_data.cpp.  They are declared here as
//   (char *)"l" and (char *)"l" (both "l"; note aFormatL1001D334
//   is a different address/string used by ~SHIP).
// - No SEH try/catch in this function; only the missing-def throw.


int SHIP::LoadDef()
{
    PLAYER * player = m_player;
    if (!player)
        return 0;

    if (m_4774 >= 0)
        m_4778 = (dword)m_api->s46(0x10000, (dword)m_4774, m_id, (char *)0);

    int hullMax = player->m_ship.m_hullMax;
    if (hullMax)
        player->m_ship.m_hullRatio = (float)player->m_ship.m_hullCur /
                                     (float)hullMax;

    strcpy(m_formatBuffer, aResourceDesc);
    strcat(m_formatBuffer, player->m_ship.m_model);
    strcat(m_formatBuffer, aDefExt);

    HANDLE file = CreateFileA(m_formatBuffer, 0x80000000u, 1u, 0, 3u, 0x80u,
                              0);
    if (file == (HANDLE)-1)
    {
        wsprintfA(byte_1001E734, aMissingDefFile, m_formatBuffer);
        throw byte_1001E734;
    }

    DWORD bytesRead = 0;
    ReadFile(file, &m_entryCount, 4u, &bytesRead, 0);
    m_4ADC = -1;
    if (m_entries)
        free(m_entries);
    m_entries = 0;
    m_entries = (SHIP_ENTRY *)malloc(sizeof(SHIP_ENTRY) * m_entryCount);
    if (!m_entries)
        return 0;

    int count = m_entryCount;
    SHIP_DEF_RECORD * records =
        (SHIP_DEF_RECORD *)malloc(sizeof(SHIP_DEF_RECORD) * count);
    if (!records)
        return 0;

    ReadFile(file, records, sizeof(SHIP_DEF_RECORD) * count, &bytesRead, 0);
    if (bytesRead != (DWORD)(sizeof(SHIP_DEF_RECORD) * count))
        return 0;
    CloseHandle(file);

    for (int i0 = 0; i0 < count; ++i0)
    {
        int parent = records[i0].m_parent;
        m_entries[i0].m_ownerIndex = parent;
        m_entries[i0].m_field_08 = (parent < 0) ? 0 : -1;
    }

    int assigned = 1;
    while (assigned < count)
    {
        for (int i = 0; i < count; ++i)
        {
            if (m_entries[i].m_field_08 == -1)
            {
                int parentLevel =
                    m_entries[records[i].m_parent].m_field_08;
                if (parentLevel >= 0)
                {
                    m_entries[i].m_field_08 = parentLevel + 1;
                    ++assigned;
                }
            }
        }
    }

    m_modelId = -1;
    m_idf.Open(aResourceWorlds);
    m_4ADC = -1;
    player->m_rig.m_maxRig = 0;
    player->m_rig.m_rigRatio = 0.0f;
    player->m_rig.m_curRig = 0.0f;

    int sailCounter = 0;
    for (int i1 = 0; i1 < m_entryCount; ++i1)
    {
        SHIP_DEF_RECORD * rec = &records[i1];
        char * typeName = 0;
        switch (rec->m_type)
        {
        case 200:
            typeName = aModel;
            break;
        case 201:
            typeName = aModel_0;
            break;
        case 202:
            typeName = aSail;
            break;
        case 203:
            typeName = aCannon;
            break;
        case 204:
            typeName = aFlag;
            break;
        case 206:
            typeName = aModel_1;
            break;
        default:
            typeName = 0;
            break;
        }

        if (rec->m_type == 205)
            dword_1001E834 = (int)rec->m_values[1].d;

        if (rec->m_type == 210 && m_476C != -1)
        {
            m_api->s46(0x0E, (dword)m_476C, m_id, aFffFff,
                       rec->m_values[0].f, rec->m_values[1].f,
                       rec->m_values[2].f, rec->m_values[3].f,
                       rec->m_values[4].f, rec->m_values[5].f);
        }

        SHIP_ENTRY * entry = &m_entries[i1];
        if (!typeName)
        {
            entry->m_entityId = -1;
            continue;
        }

        entry->m_type = rec->m_type;
        entry->m_subtype = rec->m_subtype;

        SHIP_DEF_VALUE linkValues[6];
        linkValues[0].d = rec->m_values[0].d;
        linkValues[1].d = rec->m_values[1].d;
        linkValues[2].d = rec->m_values[2].d;
        linkValues[3].d = rec->m_values[3].d;
        linkValues[4].d = rec->m_values[4].d;
        linkValues[5].d = rec->m_values[5].d;

        SHIP_ENTITY * entity = 0;
        if (rec->m_type == 203)
        {
            if (m_4ADC >= 0)
            {
                entry->m_entityId = -1;
            }
            else
            {
                dword id = m_api->s35(typeName,
                                      entry->m_field_08 + m_unk_28 + 1, 0);
                m_4ADC = (int)id;
                entry->m_entityId = (int)id;
            }

            entity = (SHIP_ENTITY *)m_api->s40((dword)entry->m_entityId);
            if (entity)
                entity->m_field_50 = (dword)player;

            int ammoType = 0;
            if (player->m_ship.m_goods[0] < 0)
                ammoType = 1;
            if (player->m_ship.m_goods[0] + player->m_ship.m_goods[1] < 0)
                ammoType = 2;
            player->GetStat(1);

            m_api->s46(0x0E, (dword)m_4ADC, m_id, aLsslff,
                       rec->m_subtype, 12, &linkValues[0].f,
                       12, &linkValues[3].f, ammoType, 0.3f, 1.0f);
            linkValues[0].d = 0;
            linkValues[1].d = 0;
            linkValues[2].d = 0;
            linkValues[3].d = 0;
            linkValues[4].d = 0;
            linkValues[5].d = 0;

            m_api->s46(0x7EC, (dword)entry->m_entityId, 0, aS,
                       (dword)(strlen(player->m_ship.m_name) + 1),
                       player->m_ship.m_name);
        }
        else
        {
            dword id = m_api->s35(typeName,
                                  entry->m_field_08 + m_unk_28 + 1, 0);
            entry->m_entityId = (int)id;
            entity = (SHIP_ENTITY *)m_api->s40((dword)entry->m_entityId);
            if (entity)
                entity->m_field_50 = (dword)player;
        }

        if (entry->m_entityId < 0)
            continue;

        entry->m_field_14 = 0;
        entity = (SHIP_ENTITY *)m_api->s40((dword)entry->m_entityId);
        if (entity)
        {
            entity->m_destX = linkValues[0].f;
            entity->m_destY = linkValues[1].f;
            entity->m_destZ = linkValues[2].f;
            entity->m_destA = linkValues[3].f;
            entity->m_destB = linkValues[4].f;
            entity->m_destC = linkValues[5].f;
        }

        switch (rec->m_type)
        {
        case 200:
        case 201:
            if (entity)
            {
                entity->m_field_10 = m_api->s06(1, rec->m_name);
                entity->m_field_0C = 0x812;
                if (rec->m_subtype != 220 && rec->m_subtype != 224)
                    entity->m_field_0C = 0x81A;

                if (m_4774 >= 0)
                {
                    SHIP_REG_IFACE * iface = (SHIP_REG_IFACE *)m_api->s46(
                        0x10002, (dword)m_4774, m_id, (char *)"l",
                        (dword)m_4778);
                    iface->s00(entity->m_field_10);
                    if (iface->s05())
                    {
                        iface->s07(&entity->m_matrix);
                        iface->s08();
                    }
                }
                entity->m_134 = (float)m_service2->s19(
                    entity->m_field_10, &entity->m_f11C, &entity->m_f110);
                entity->m_128 = 0;
                entity->m_12C = 0;
                entity->m_130 = 0;
            }
            break;

        case 202:
            player->m_rig.m_maxRig++;
            if (entity)
            {
                const char * base;
                if (rec->m_subtype == 6 && m_player &&
                    m_player->m_profile.m_monthCount > 4)
                    base = m_idf.GetField(m_player->m_profile.m_shipIndex,
                                          aEmbSail);
                else
                    base = m_idf.GetField(m_player->m_profile.m_shipIndex,
                                          aSail_0);
                if (!base)
                    base = aPrProst;

                char buffer[64];
                sprintf(buffer, aSDirkFt, base);
                word firstTex =
                    (word)(m_service2->s06(buffer) & 0xFFFF);
                sprintf(buffer, aSFt, base);
                word secondTex =
                    (word)(m_service2->s06(buffer) & 0xFFFF);

                dword mode = IsMode((int)rec->m_subtype) ? 0u : 2u;
                m_api->s46(0x0E, entity->m_field_04, m_id, aLlllLl,
                           rec->m_name, i1, (dword)secondTex,
                           (dword)firstTex, mode, (dword)sailCounter);
            }
            ++sailCounter;
            break;

        case 203:
            if (entity)
            {
                entity->m_field_0C |= 1;
                entity->m_field_10 = (dword)-1;
                entity->m_134 = (float)m_service2->s19(
                    (dword)-1, &entity->m_f11C, &entity->m_f110);
                entity->m_128 = 0;
                entity->m_12C = 0;
                entity->m_130 = 0;
            }
            break;

        case 204:
            if (entity)
            {
                const char * flagField =
                    m_idf.GetField(player->m_profile.m_shipIndex, aFlag_0);
                word tex;
                if (flagField)
                    tex = (word)(m_service2->s06(flagField) & 0xFFFF);
                else
                    tex = (word)(m_service2->s06(aCheckerTf) & 0xFFFF);

                m_api->s46(13, entity->m_field_04, m_id, aBw, 75,
                           (dword)tex);
                if (rec->m_subtype == 2)
                    m_api->s46(13, entity->m_field_04, m_id, aB, 81);
                else if (rec->m_subtype == 1)
                    m_api->s46(13, entity->m_field_04, m_id, aB_0, 79);
                m_api->s46(13, entity->m_field_04, 0, aBf, 76, 4.5f);
            }
            break;

        case 206:
            if (entity)
            {
                entity->m_field_10 = m_api->s06(1, rec->m_name);
                entity->m_field_0C = 27;
                entity->m_134 = (float)m_service2->s19(
                    entity->m_field_10, &entity->m_f11C, &entity->m_f110);
                entity->m_128 = 0;
                entity->m_12C = 0;
                entity->m_130 = 0;
                m_modelId = entry->m_entityId;
            }
            if (player->m_profile.m_isPlayer == 1)
            {
                m_api->s62(1, m_id, 2);
                m_state.m_flags = 1;
                dword camId = m_api->s42(aCameraFollow, 0);
                m_api->s46(2026, camId, m_id, aLl, 1, (dword)m_modelId);
            }
            break;

        default:
            break;
        }

        if (i1 == 1)
        {
            m_4794 = entity->m_field_10;
            m_boxX = (float)fabs(entity->m_f110) + entity->m_f11C;
            m_boxY = (float)fabs(entity->m_f114) + entity->m_f120;
            m_boxZ = (float)fabs(entity->m_f118) + entity->m_f124;
            m_110 = entity->m_destX;
            m_114 = entity->m_destY;
            m_118 = entity->m_destZ;
            m_134 = entity->m_134;

            dword damageIdx = entity->m_field_28 + 1;
            m_4768 = (int)m_api->s35(aDamage, damageIdx, 0);
            SHIP_ENTITY * dmg =
                (SHIP_ENTITY *)m_api->s40((dword)m_4768);
            if (dmg)
            {
                dmg->m_field_20 = entity->m_field_04;
                dmg->m_field_50 = (dword)player;
            }
            m_api->s46(0x0E, (dword)m_4768, m_id, (char *)0);

            m_476C = (int)m_api->s35(aWatertrail, 40, 0);
            SHIP_ENTITY * wt =
                (SHIP_ENTITY *)m_api->s40((dword)m_476C);
            if (wt)
                wt->m_field_20 = entity->m_field_04;

            m_4770 = (int)m_api->s35(aSmoke, 40, 0);
            SHIP_ENTITY * smoke =
                (SHIP_ENTITY *)m_api->s40((dword)m_4770);
            if (smoke)
                smoke->m_field_20 = entity->m_field_04;
        }
    }

    m_idf.Close();

    for (int i2 = 0; i2 < m_entryCount; ++i2)
    {
        SHIP_ENTRY * entry = &m_entries[i2];
        SHIP_ENTITY * entity =
            (SHIP_ENTITY *)m_api->s40((dword)entry->m_entityId);
        if (entity)
        {
            entity->m_field_50 = (dword)m_player;
            entity->m_field_34 = m_id;
            int owner = entry->m_ownerIndex;
            if (owner == 0)
                m_api->s81(entity->m_field_04, m_id);
            else
                m_api->s81(entity->m_field_04,
                           (dword)m_entries[owner].m_entityId);
        }
    }

    free(records);

    m_26E10 = (dword)-1;
    m_26E14 = 0;
    m_26E18 = 0;
    m_api->s46(0x10006, (dword)m_4774, m_id, (char *)"l",
               (dword)m_4778);

    for (int i3 = 0; i3 < m_entryCount; ++i3)
    {
        SHIP_ENTRY * entry = &m_entries[i3];
        if (entry->m_type == 204)
            m_api->s46(13, (dword)entry->m_entityId, m_id, aB_1, 90);
    }

    return 1;
}
