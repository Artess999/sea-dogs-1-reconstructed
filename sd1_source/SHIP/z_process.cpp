#include "message_cursor.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define CVECTOR_INLINE_CTOR
#include "SHIP.h"

// Helper view for the six-dword date record passed in message 0x668 payload[0].
// Only +0x04..+0x14 are read by the reference body.
struct SHIP_DATE_PAYLOAD
{
    dword unk_00;    // +0x00
    dword m_minute;  // +0x04
    dword m_hour;    // +0x08
    dword m_day;     // +0x0C
    dword m_month;   // +0x10
    dword m_year;    // +0x14
};

long SHIP::ProcessMessage(BYTE *pData)
{
    CVECTOR hitPos;
    float damageFactor;
    dword explosionEffect;
    PLAYER *ownerCharacter;
    dword sourceEntityId;
    dword hitParam4;
    dword hitTail;
    dword hitKind;
    dword hitFirst;

    try
    {
        if (!pData)
            return 0;

        MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
        float statFactor;
        SHIP_PLAYER_HOLDER *ownerPlayerRef;
        MESSAGE_CURSOR_PTR msgCursor;
        CVECTOR direction;
        PLAYER *hitPlayer;
        float damageRatio;
        SHIP_DATE_PAYLOAD *dateData;
        int rangeLoopIndex;
        int dateLoopIndex;
        msgCursor.words = &((MESSAGE_CURSOR *)pData)->head.id;
        msgCursor.words += 4;

        switch ((int)head.type)
        {
            // 0x0E: ship definition / speed / handling load.
            case 0x0E:
            {
                if (g_avoidRangeNeedsInit == 1)
                {
                    IDF goodsIdf;
                    goodsIdf.Open(g_strWorldsGoodsIdf_1);

                    float fireRanges[4];
                    float mods[4];
                    fireRanges[0] = strtod(goodsIdf.FindField(0, g_strFieldFirerange), 0);
                    fireRanges[1] = strtod(goodsIdf.FindField(1, g_strFieldFirerange_0), 0);
                    fireRanges[2] = strtod(goodsIdf.FindField(2, g_strFieldFirerange_1), 0);
                    mods[0] = strtod(goodsIdf.FindField(3, g_strFieldFirerangeModifier), 0);
                    mods[1] = strtod(goodsIdf.FindField(4, g_strFieldFirerangeModifier_0), 0);
                    mods[2] = strtod(goodsIdf.FindField(5, g_strFieldFirerangeModifier_1), 0);
                    mods[3] = strtod(goodsIdf.FindField(6, g_strFieldFirerangeModifier_2), 0);

                    goodsIdf.Close();
                    g_avoidRangeNeedsInit = 0;

                    for (rangeLoopIndex = 0; rangeLoopIndex < 4; ++rangeLoopIndex)
                    {
                        for (int modifierIndex = 0; modifierIndex < 4; ++modifierIndex)
                        {
                            float firingAngle = 5.8f;
                            float maxRange = mods[modifierIndex] * fireRanges[rangeLoopIndex];
                            float cosAngle = (float)cos(-firingAngle);
                            float sinAngle = (float)sin(-firingAngle);
                            float gravityConst = -4.9f;
                            float resistance = 0.05f;
                            g_avoidRangeTable[4 * rangeLoopIndex + modifierIndex] =
                                ((float)sqrt((cosAngle * cosAngle) * (-4.0f * gravityConst * resistance)
                                                 / (maxRange * maxRange)
                                             + (sinAngle * cosAngle) * (sinAngle * cosAngle))
                                 + sinAngle * cosAngle)
                                / (-2.0f * gravityConst / (maxRange * maxRange));
                        }
                    }
                }

                m_state.m_speed.z = *msgCursor.floats++;
                if (m_state.m_speed.z == 0.0)
                    m_state.m_sailLevel = 0;
                else if (m_state.m_speed.z < 0.1f)
                    m_state.m_sailLevel = 1;
                else
                    m_state.m_sailLevel = 2;
                m_state.m_sailState = (float)m_state.m_sailLevel * 0.5f;

                LoadDef();

                m_state.m_mass = (float)pow(m_boundsB.z * m_boundsB.y * m_boundsB.x, 0.5);
                if (m_state.m_mass < 0.12f)
                    m_state.m_mass = 0.12f;

                m_waveOffset = *(float *)&g_waveOffsetRaw;

                if (m_owner)
                {
                    PLAYER *owner = m_owner;
                    IDF shipsIdf;
                    shipsIdf.Open(g_strWorldsShipsIdf);
                    int shipRecord = shipsIdf.FindRecord(g_strFieldFilename, owner->m_ship.m_model);
                    const char *field;
                    float crewStat;
                    float divisor;
                    if (shipRecord != -1)
                    {
                        field = shipsIdf.FindField(shipRecord, g_strFieldSpeedrate);
                        m_state.m_forwardDrag = 0.0028f / (float)strtod(field, 0) * 33.0f;
                        m_state.m_secondaryDrag = m_state.m_forwardDrag * 4.0f;

                        field = shipsIdf.FindField(shipRecord, g_strFieldTurnrate);
                        m_state.m_turnDrag = 9.0f / (float)strtod(field, 0);

                        field = shipsIdf.FindField(shipRecord, g_strFieldCapacity);
                        m_state.m_cargoCapacity = (int)strtol(field, 0, 0);

                        crewStat = (float)owner->GetStat(2);
                        if ((owner->m_shipSkills.m_unk_000[1] & 3) != 0)
                            crewStat += 4.0f;

                        crewStat = (float)owner->m_profile.m_rankNum * 0.3f + crewStat * 0.7f;
                        divisor = (crewStat - 1.0f) * 0.02173913f + 0.8f;
                        m_baseSpeedDrag = m_state.m_forwardDrag / divisor;
                        m_baseSecondaryDrag = m_state.m_secondaryDrag / divisor;
                        m_baseTurnDrag = m_state.m_turnDrag / divisor;

                        shipsIdf.Close();
                    }
                }
                return 1;
            }
            // 0xBD2: request / refresh sail state from the coordinator.
            case 0xBD2:
            {
                m_api->Send_Message(0xBD2, (dword)m_cannonId, m_id, (char *)0, 0);

                if (m_state.m_sailState < 0.1)
                    m_state.m_sailLevel = 0;
                else if (m_state.m_sailState > 0.9)
                    m_state.m_sailLevel = 2;
                else
                    m_state.m_sailLevel = 1;

                for (int coordinatorEntryIndex = 0; coordinatorEntryIndex < m_entryCount; ++coordinatorEntryIndex)
                {
                    if (m_entries[coordinatorEntryIndex].m_type == 202)
                    {
                        int subtype = m_entries[coordinatorEntryIndex].m_subtype;
                        bool active;
                        switch (m_state.m_sailLevel)
                        {
                            case 0:
                                active = true;
                                break;
                            case 1:
                                active = (subtype == 1 || subtype == 4);
                                break;
                            default:
                                active = false;
                                break;
                        }
                        m_api->Send_Message(0x15, m_entries[coordinatorEntryIndex].m_entityId, 0, (char *)"l",
                                            active ? 4097 : 4098);
                        m_api->Send_Message(0x15, m_entries[coordinatorEntryIndex].m_entityId, 0, (char *)"l", 4103);
                    }
                }

                if (m_owner)
                {
                    int shipId = (int)m_api->FindEntityByName(g_strEntityNameShip, 0);
                    while (shipId >= 0)
                    {
                        SHIP_PLAYER_HOLDER *holder = (SHIP_PLAYER_HOLDER *)(dword)m_api->GetEntity((dword)shipId);
                        if (!_strcmpi(m_state.m_enemyName, holder->m_player->m_profile.m_name))
                            m_state.m_enemyId = (dword)shipId;
                        if (!_strcmpi(m_state.m_entityName, holder->m_player->m_profile.m_name))
                            m_state.m_entityId = (dword)shipId;
                        shipId = (int)m_api->SelectNextEntity();
                    }
                }

                m_state.m_timeAccum = 0.0f;
                return 1;
            }

            // 0x7D0 and 0x7D7: sub-command dispatch.
            case 0x7D0:
            case 0x7D7:
            {
                dword sub = *msgCursor.words++;
                switch (sub)
                {
                    case 10:
                        if (m_state.m_flags & 0x10)
                            return 1;
                        m_state.m_enemyId = *msgCursor.words++;
                        m_state.m_flags |= 0x20;
                        m_state.m_flags &= ~8u;
                        m_state.m_entityId = 0xFFFFFFFF;
                        return 1;
                    case 4:
                    {
                        hitKind = *msgCursor.words++;
                        m_state.m_navTarget = *msgCursor.vecs++;
                        if ((int)m_waypointCount > 0)
                        {
                            if (m_waypoints)
                            {
                                operator delete(m_waypoints);
                                m_waypoints = 0;
                            }
                        }
                        m_waypointCount = 0;
                        m_state.m_flags |= 2;
                        m_state.m_enemyId = 0xFFFFFFFF;
                        return 1;
                    }
                    case 0:
                    {
                        SHIP_ENTITY *island =
                            (SHIP_ENTITY *)(dword)m_api->GetEntity(m_api->FindEntityByName(g_strEntityNameIsland_0, 0));
                        if (island)
                        {
                            CVECTOR islandPos(island->m_matrix.m30, island->m_matrix.m31, island->m_matrix.m32);
                            CVECTOR delta = m_state.m_pos - islandPos;
                            CVECTOR dir = delta / (float)sqrt(~delta);
                            m_state.m_navTarget = islandPos + dir * (island->m_radius + island->m_radius);
                        }
                        else
                        {
                            CVECTOR randomPos((float)rand() * 0.000030518509f + m_matrix.m30,
                                              (float)rand() * 0.000030518509f + m_matrix.m31,
                                              (float)rand() * 0.000030518509f + m_matrix.m32);
                            CVECTOR delta = m_state.m_pos - randomPos;
                            CVECTOR dir = delta / (float)sqrt(~delta);
                            m_state.m_navTarget = randomPos + dir * 80.0f;
                        }

                        if ((int)m_waypointCount > 0)
                        {
                            if (m_waypoints)
                            {
                                operator delete(m_waypoints);
                                m_waypoints = 0;
                            }
                        }
                        m_waypointCount = 0;
                        m_state.m_flags |= 2;
                        m_state.m_enemyId = 0xFFFFFFFF;
                        return 1;
                    }
                    case 5:
                        if (m_state.m_flags & 0x10)
                            return 1;
                        m_state.m_enemyId = *msgCursor.words++;
                        m_state.m_flags |= 4;
                        m_state.m_flags &= ~8u;
                        m_state.m_entityId = 0xFFFFFFFF;
                        return 1;
                    case 1:
                    case 2:
                        m_state.m_enemyId = *msgCursor.words++;
                        m_state.m_flags |= 8;
                        m_api->Send_Message(0x7D7, m_state.m_enemyId, m_id, (char *)"l", 9);
                        return 1;
                    case 9:
                        m_state.m_entityId = head.command;
                        return 1;
                    default:
                        return 1;
                }
            }

            // 0x19: combat damage / hit event.
            case 0x19:
            {
                hitPlayer = m_owner;
                if (!hitPlayer)
                    return 1;
                if (!hitPlayer->m_ship.m_hullCur)
                    return 0;

                hitFirst = *msgCursor.words++;
                hitPos.x = *msgCursor.floats++;
                hitPos.y = *msgCursor.floats++;
                hitPos.z = *msgCursor.floats++;
                hitParam4 = *msgCursor.words++;
                hitTail = *msgCursor.words++;
                hitTail = *msgCursor.words++;
                direction.x = *msgCursor.floats++;
                direction.y = *msgCursor.floats++;
                direction.z = *msgCursor.floats++;
                hitKind = *msgCursor.words++;
                sourceEntityId = *msgCursor.words++;
                damageFactor = *msgCursor.floats;

                if (m_damageHandle != -1)
                {
                    m_api->Send_Message(0x19, (dword)m_damageHandle, head.command, g_strDamageHitEventFormat, hitFirst,
                                        hitParam4, hitPos.x, hitPos.y, hitPos.z);
                }

                explosionEffect =
                    (dword)m_api->Send_Event_For_Reply(0x0E, 0, 0, g_strFormatSlice2, 12, &hitPos, 12, &direction);
                m_api->CreateEntityDefault(g_strEntityTypeExplosion, 40, explosionEffect);

                ownerPlayerRef = (SHIP_PLAYER_HOLDER *)(dword)m_api->GetEntity(sourceEntityId);
                ownerCharacter = ownerPlayerRef->m_player;

                HitEffect(hitPos.x, hitPos.y, hitPos.z, 0);

                if (m_state.m_flags & 1)
                {
                    float limit = 40000.0f;
                    if (m_owner)
                        limit = m_owner->m_ship.m_hullRatio * 28000.0f + 12000.0f;
                    if ((float)(int)m_damageTimer >= limit)
                    {
                        m_damageTimer = 0;
                        if (rand() % 40 == 20)
                            m_soundService->PlaySoundByName(g_strSoundShipDamageShort, 0, 0);
                    }
                }

                if (head.command == (dword)m_modelId || head.command == (dword)m_entries[1].m_entityId)
                {
                    if ((hitKind == 0 || hitKind == 3) && CriticalHit(hitPlayer, ownerCharacter, hitPos))
                    {
                        damageFactor = 9999.9004f;
                        head.command = 0xFFFFFFFF;
                    }
                }

                statFactor = 1.0f - (float)hitPlayer->GetStat(7) * 0.055555556f;
                if (statFactor < 0.34999999f)
                    statFactor = 0.34999999f;

                if (head.command == (dword)m_modelId)
                {
                    damageRatio = 0.5f;
                    int factor;
                    switch (hitKind)
                    {
                        case 0:
                            factor = 1;
                            break;
                        case 1:
                            factor = 12;
                            break;
                        case 2:
                            factor = 3;
                            break;
                        case 3:
                            factor = 6;
                            break;
                        default:
                            break;
                    }

                    if ((float)hitPlayer->m_ship.m_crewCur > (float)hitPlayer->m_ship.m_crewMax * 0.1f)
                    {
                        if (ownerCharacter)
                            ownerCharacter->UpdateExperienceFor((int)((float)factor * damageFactor * 0.5f), hitPlayer,
                                                                2);
                        hitPlayer->ApplyDamage((int)((float)factor * statFactor * damageFactor * 0.25f), 2);
                    }
                    return 0;
                }

                damageRatio = 0.2f;
                int baseDamage;
                switch (hitKind)
                {
                    case 0:
                        baseDamage = 10;
                        if ((float)hitPlayer->m_ship.m_crewCur > (float)hitPlayer->m_ship.m_crewMax * 0.1f)
                            hitPlayer->ApplyDamage((int)(statFactor * damageFactor * 0.1f), 2);
                        break;
                    case 1:
                        baseDamage = 3;
                        if ((float)hitPlayer->m_ship.m_crewCur > (float)hitPlayer->m_ship.m_crewMax * 0.1f)
                            hitPlayer->ApplyDamage((int)(statFactor * damageFactor * 0.60000002f), 2);
                        break;
                    case 2:
                        baseDamage = 5;
                        if ((float)hitPlayer->m_ship.m_crewCur > (float)hitPlayer->m_ship.m_crewMax * 0.1f)
                            hitPlayer->ApplyDamage((int)(statFactor * damageFactor * 0.1f), 2);
                        break;
                    case 3:
                        baseDamage = 20;
                        if ((float)hitPlayer->m_ship.m_crewCur > (float)hitPlayer->m_ship.m_crewMax * 0.1f)
                            hitPlayer->ApplyDamage((int)(statFactor * damageFactor * 0.30000001f), 2);
                        break;
                    default:
                        break;
                }

                int oldHull = hitPlayer->m_ship.m_hullCur;
                if (head.command == (dword)m_entries[1].m_entityId)
                {
                    float damage = (float)baseDamage * damageFactor;
                    hitPlayer->ApplyDamage((int)damage, 0);
                    if (ownerCharacter)
                    {
                        if (oldHull <= 0 || hitPlayer->m_ship.m_hullCur != 0)
                        {
                            ownerCharacter->UpdateExperienceFor((int)(damage * 0.5f), hitPlayer, 2);
                        }
                        else
                        {
                            int msgId = (int)m_api->FindEntityByName(g_strEntityNameMessageTerminal_1, 0);
                            if (msgId >= 0)
                            {
                                m_api->Send_Message(0x0E, (dword)msgId, 0, g_strFormatSlice_2,
                                                    strlen(m_textDestroy) + 1, m_textDestroy);
                                if (ownerCharacter->m_profile.m_isPlayer == 1)
                                {
                                    sprintf(m_formatBuffer, m_textExp, hitPlayer->m_ship.m_hullMax);
                                    m_api->Send_Message(0x0E, (dword)msgId, 0, g_strFormatSlice_3,
                                                        strlen(m_formatBuffer) + 1, m_formatBuffer);
                                }
                            }
                            ownerCharacter->UpdateExperienceFor(2 * hitPlayer->m_ship.m_hullMax, hitPlayer, 2);
                        }
                    }
                }

                m_soundService->PlaySoundByName(g_strSoundShipDamage, (dword)&m_state.m_pos, 0);

                if (hitPlayer->m_ship.m_hullRatio < 0.1f && (m_state.m_flags & 0x11) == 0)
                {
                    m_state.m_flags = 18;
                    SHIP_ENTITY *enemy = (SHIP_ENTITY *)(dword)m_api->GetEntity(m_state.m_enemyId);
                    if (enemy)
                    {
                        CVECTOR enemyPos(enemy->m_matrix.m30, enemy->m_matrix.m31, enemy->m_matrix.m32);
                        CVECTOR delta = m_state.m_pos - enemyPos;
                        CVECTOR dir = delta / (float)sqrt(~delta);
                        m_state.m_navTarget = m_state.m_pos + dir * 99.99f;

                        if ((int)m_waypointCount > 0)
                        {
                            if (m_waypoints)
                            {
                                operator delete(m_waypoints);
                                m_waypoints = 0;
                            }
                        }
                        m_waypointCount = 0;
                        m_state.m_enemyId = 0xFFFFFFFF;
                    }
                }

                if (!hitPlayer->m_ship.m_hullCur)
                {
                    if ((byte)hitPlayer->m_state & 2)
                        hitPlayer->m_unk_08C = (dword)ownerCharacter;
                    Sink(hitPlayer);
                }

                if ((float)hitPlayer->m_ship.m_crewCur < (float)hitPlayer->m_ship.m_crewMax * 0.1f)
                    hitPlayer->m_ship.m_crewCur = (int)((float)hitPlayer->m_ship.m_crewMax * 0.1f);
                if (hitPlayer->m_ship.m_crewCur < 1)
                    hitPlayer->m_ship.m_crewCur = 1;

                int hitIndex = 0;
                while (hitIndex < m_entryCount)
                {
                    if (hitIndex != 1 && m_entries[hitIndex].m_entityId == (int)head.command
                        && m_entries[hitIndex].m_type == 200)
                        break;
                    ++hitIndex;
                }
                if (hitIndex >= m_entryCount)
                    return 0;

                m_entries[hitIndex].m_hitCount++;
                if ((int)m_entries[hitIndex].m_hitCount < hitPlayer->m_ship.m_hullMax / 20)
                    return 0;

                SHIP_ENTITY *target = (SHIP_ENTITY *)(dword)m_api->GetEntity(head.command);
                dword fallId = m_api->CreateEntityDefault(g_strEntityTypeFall, 2, 0);
                SHIP_ENTITY *fall = (SHIP_ENTITY *)(dword)m_api->GetEntity(fallId);
                if (!fall)
                    return 0;

                fall->m_destX = target->m_matrix.m30;
                fall->m_destY = target->m_matrix.m31;
                fall->m_destZ = target->m_matrix.m32;
                fall->m_destAxisX = target->m_axisX;
                fall->m_destAxisY = target->m_axisY;
                fall->m_destAxisZ = target->m_axisZ;

                m_soundService->PlaySoundByName(g_strSoundMastFall, (dword)&m_state.m_pos, 0);
                HitEffect(fall->m_destX, fall->m_destY, fall->m_destZ, 1);

                hitPos.y = 1.0f;
                CVECTOR normal(fall->m_destX, 0.0f, fall->m_destZ);
                normal -= hitPos;
                float len = (float)sqrt(normal.x * normal.x + normal.z * normal.z + 1.0f);
                CVECTOR dir = normal / len;
                CVECTOR side = dir ^ direction;
                float cz = side.z;

                float velX = m_matrix.m20 * m_state.m_speed.z;
                float offX = m_matrix.m00 * 0.03f;
                if (direction.x <= 0.0f)
                    velX += offX;
                else
                    velX -= offX;

                float velZ = m_matrix.m22 * m_state.m_speed.z;
                float offZ = m_matrix.m02 * 0.03f;
                if (direction.z <= 0.0f)
                    velZ += offZ;
                else
                    velZ -= offZ;

                float spin = (cz <= 0.0f) ? -0.001f : 0.001f;
                m_api->Send_Message(0x0E, fall->m_entityId, 0, g_strFallEventFormat, 260, (double)velX, (double)0.2f,
                                    (double)velZ, 0.0, 0.0, (double)spin, 0.5);
                m_api->UnlinkEntity(target->m_entityId);
                m_api->LinkEntity(target->m_entityId, fall->m_entityId);

                target->m_flags = 0x812;
                memset(&target->m_destX, 0, 0x18);

                fall->m_min = CVECTOR(0.0f);
                fall->m_max = target->m_max;

                m_entries[hitIndex].m_entityId = -1;

                for (int cleanupEntryIndex = 0; cleanupEntryIndex < m_entryCount; ++cleanupEntryIndex)
                {
                    if (cleanupEntryIndex == 1)
                        continue;
                    if (m_entries[cleanupEntryIndex].m_type == 200 && m_entries[cleanupEntryIndex].m_subtype == 220)
                    {
                        SHIP_ENTITY *meshEntity =
                            (SHIP_ENTITY *)(dword)m_api->GetEntity(m_entries[cleanupEntryIndex].m_entityId);
                        if (meshEntity)
                            m_api->Send_Message(0x10005, (dword)m_alphablenderHandle, 0, (char *)"l",
                                                meshEntity->m_meshHandle);
                        m_api->UnlinkEntity(m_entries[cleanupEntryIndex].m_entityId);
                        m_api->DeleteEntity(m_entries[cleanupEntryIndex].m_entityId);
                        m_entries[cleanupEntryIndex].m_entityId = -1;
                    }
                }

                dword groupCount;
                dword *groupIds = (dword *)m_api->BuildChainList(head.command, &groupCount);
                for (int groupIndex = 0; groupIndex < (int)groupCount; ++groupIndex)
                {
                    SHIP_PLAYER_HOLDER *groupHolder =
                        (SHIP_PLAYER_HOLDER *)(dword)m_api->GetEntity(groupIds[groupIndex]);
                    if (groupHolder)
                    {
                        for (int groupEntryIndex = 0; groupEntryIndex < m_entryCount; ++groupEntryIndex)
                        {
                            if (m_entries[groupEntryIndex].m_entityId == (int)groupIds[groupIndex])
                            {
                                if (m_entries[groupEntryIndex].m_type == 202)
                                    m_api->Send_Message(0x15, m_entries[groupEntryIndex].m_entityId, 0, (char *)"l",
                                                        4099);
                                m_entries[groupEntryIndex].m_entityId = -1;
                            }
                        }
                    }
                }

                if ((int)m_entries[hitIndex].m_subtype == 222 || (int)m_entries[hitIndex].m_subtype == 221)
                {
                    for (int subtypeEntryIndex = 0; subtypeEntryIndex < m_entryCount; ++subtypeEntryIndex)
                    {
                        if (m_entries[subtypeEntryIndex].m_type == 202 && m_entries[subtypeEntryIndex].m_subtype == 5)
                            m_api->Send_Message(0x15, m_entries[subtypeEntryIndex].m_entityId, 0, (char *)"l", 4099);
                    }
                }
                if ((int)m_entries[hitIndex].m_subtype == 225 || (int)m_entries[hitIndex].m_subtype == 221)
                {
                    for (int subtypeSecondEntryIndex = 0; subtypeSecondEntryIndex < m_entryCount;
                         ++subtypeSecondEntryIndex)
                    {
                        if (m_entries[subtypeSecondEntryIndex].m_type == 202
                            && m_entries[subtypeSecondEntryIndex].m_subtype == 7)
                            m_api->Send_Message(0x15, m_entries[subtypeSecondEntryIndex].m_entityId, 0, (char *)"l",
                                                4099);
                    }
                }
                return 0;
            }

            // 0x7E5: replace the ship's waypoint/path point array.
            case 0x7E5:
            {
                dword byteSize = *msgCursor.words++;
                m_waypointCount = byteSize / 12;
                if (m_waypoints)
                    operator delete(m_waypoints);
                m_waypoints = 0;

                m_waypoints = new CVECTOR[m_waypointCount];
                memcpy(m_waypoints, msgCursor.words, byteSize);

                for (int waypointIndex = 0; waypointIndex < (int)m_waypointCount; ++waypointIndex)
                    ((CVECTOR *)m_waypoints)[waypointIndex].y = 0.0f;

                m_waypointIndex = 0;
                m_requestNavigator = 1;
                m_waypointElapsed = 0.0f;
                return 1;
            }

            // 0x100: apply damage forwarded by a 202 entry.
            case 0x100:
            {
                float value = *msgCursor.floats++;
                for (int damageEntryIndex = 0; damageEntryIndex < m_entryCount; ++damageEntryIndex)
                {
                    if (m_entries[damageEntryIndex].m_type == 202)
                        m_api->Send_Message(0x15, m_entries[damageEntryIndex].m_entityId, m_id, g_strFormatLongFloat,
                                            4102, value);
                }

                hitPlayer = m_owner;
                if (!hitPlayer)
                    return 1;
                if (value < 0.999f)
                    return 1;
                hitPlayer->ApplyDamage((int)(value * 5.0f), 2);
                hitPlayer->ApplyDamage((int)(value * 80.0f), 0);
                return 1;
            }

            // 0x666: store two float parameters.
            case 0x666:
            {
                m_stormRemaining = *msgCursor.floats++;
                m_stormStrength = *msgCursor.floats++;
                return 1;
            }

            // 0x667: stop ship sound event.
            case 0x667:
            {
                m_api->Send_Message(31, (dword)m_watertrailHandle, 0, (char *)0);
                return 1;
            }

            // 0x668: current date forwarded to all 202 entries.
            case 0x668:
            {
                if (m_mainPlayer)
                {
                    dateData = (SHIP_DATE_PAYLOAD *)(dword)msgCursor.words[0];
                    if (dateData)
                    {
                        m_lastDate = ((((double)dateData->m_minute * 0.016666666666666666 + (double)dateData->m_hour)
                                           * 0.041666666666666664
                                       + (double)dateData->m_day)
                                          * 0.032258064516129031
                                      + (double)dateData->m_month)
                                         * 0.083333333333333329
                                     + (double)dateData->m_year;

                        for (dateLoopIndex = 0; dateLoopIndex < m_entryCount; ++dateLoopIndex)
                        {
                            if (m_entries[dateLoopIndex].m_type == 202)
                                m_api->Send_Message(0x15, m_entries[dateLoopIndex].m_entityId, 0,
                                                    g_strFormatLongSlice_0, 4101, 8, &m_lastDate);
                        }
                    }
                }
                return 1;
            }

            // 0x669: refresh sails.
            case 0x669:
            {
                UpdateSails();
                return 1;
            }

            // 0x7E0: set the sail state directly.
            case 0x7E0:
            {
                m_state.m_sailState = *msgCursor.floats++;
                if (m_state.m_sailState < 0.1)
                    m_state.m_sailLevel = 0;
                else if (m_state.m_sailState > 0.9)
                    m_state.m_sailLevel = 2;
                else
                    m_state.m_sailLevel = 1;

                for (int sailStateEntryIndex = 0; sailStateEntryIndex < m_entryCount; ++sailStateEntryIndex)
                {
                    if (m_entries[sailStateEntryIndex].m_type == 202)
                    {
                        int subtype = m_entries[sailStateEntryIndex].m_subtype;
                        bool active;
                        switch (m_state.m_sailLevel)
                        {
                            case 0:
                                active = true;
                                break;
                            case 1:
                                active = (subtype == 1 || subtype == 4);
                                break;
                            default:
                                active = false;
                                break;
                        }
                        m_api->Send_Message(0x15, m_entries[sailStateEntryIndex].m_entityId, 0, (char *)"l",
                                            active ? 4097 : 4098);
                    }
                }
                return 1;
            }

            default:
                return 1;
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)"SHIP::ProcessMessage(BYTE* pData)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"SHIP::ProcessMessage(BYTE* pData)");
        throw;
    }
}
