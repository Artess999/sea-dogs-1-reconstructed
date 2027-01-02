#include "message_cursor.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define CVECTOR_INLINE_CTOR
#include "SHIP.h"

static const char g_traceShipProcessMessage[] = "SHIP::ProcessMessage(BYTE* pData)";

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
        GAME_ENTITY *ownerPlayerRef;
        MESSAGE_PAYLOAD_CURSOR msgCursor;
        CVECTOR direction;
        PLAYER *hitPlayer;
        float damageRatio;
        MESSAGE_DATE_PAYLOAD *dateData;
        int rangeLoopIndex;
        int dateLoopIndex;
        msgCursor.SetPosition(&((MESSAGE_CURSOR *)pData)->head.id);
        msgCursor.SkipWords(4);

        switch ((int)head.type)
        {
            case MSG_ENGINE_SET_DATA:
            {
                if (g_avoidRangeNeedsInit == 1)
                {
                    IDF goodsIdf;
                    goodsIdf.Open("resource\\worlds\\goods.idf");

                    float fireRanges[SHIP_FIRE_RANGE_TIER_COUNT] = {0};
                    float mods[SHIP_FIRE_RANGE_TIER_COUNT] = {0};
                    fireRanges[0] = strtod(goodsIdf.FindField(0, "firerange"), 0);
                    fireRanges[1] = strtod(goodsIdf.FindField(1, "firerange"), 0);
                    fireRanges[2] = strtod(goodsIdf.FindField(2, "firerange"), 0);
                    mods[0] = strtod(goodsIdf.FindField(3, "firerange_modificator"), 0);
                    mods[1] = strtod(goodsIdf.FindField(4, "firerange_modificator"), 0);
                    mods[2] = strtod(goodsIdf.FindField(5, "firerange_modificator"), 0);
                    mods[3] = strtod(goodsIdf.FindField(6, "firerange_modificator"), 0);

                    goodsIdf.Close();
                    g_avoidRangeNeedsInit = 0;

                    for (rangeLoopIndex = 0; rangeLoopIndex < (int)(SHIP_FIRE_RANGE_TIER_COUNT); ++rangeLoopIndex)
                    {
                        for (int modifierIndex = 0; modifierIndex < (int)(SHIP_FIRE_RANGE_TIER_COUNT); ++modifierIndex)
                        {
                            float firingAngle = 5.8f;
                            float maxRange = mods[modifierIndex] * fireRanges[rangeLoopIndex];
                            if (!(maxRange > 0.0f))
                            {
                                g_avoidRangeTable[rangeLoopIndex][modifierIndex] = 0.0f;
                                continue;
                            }
                            float cosAngle = (float)cos(-firingAngle);
                            float sinAngle = (float)sin(-firingAngle);
                            float gravityConst = -4.9f;
                            float resistance = 0.05f;
                            g_avoidRangeTable[rangeLoopIndex][modifierIndex] =
                                ((float)sqrt((cosAngle * cosAngle) * (-4.0f * gravityConst * resistance)
                                                 / (maxRange * maxRange)
                                             + (sinAngle * cosAngle) * (sinAngle * cosAngle))
                                 + sinAngle * cosAngle)
                                / (-2.0f * gravityConst / (maxRange * maxRange));
                        }
                    }
                }

                m_state.m_speed.z = msgCursor.PeekFloat();
                msgCursor.SkipWords(1);
                if (m_state.m_speed.z == 0.0)
                    m_state.m_sailLevel = SHIP_SAIL_LEVEL_FURLED;
                else if (m_state.m_speed.z < 0.1f)
                    m_state.m_sailLevel = SHIP_SAIL_LEVEL_HALF;
                else
                    m_state.m_sailLevel = SHIP_SAIL_LEVEL_FULL;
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
                    shipsIdf.Open("resource\\worlds\\ships.idf");
                    int shipRecord = shipsIdf.FindRecord("filename", owner->m_ship.m_model);
                    const char *field;
                    float crewStat;
                    float divisor;
                    if (shipRecord != IDF_INVALID_RECORD)
                    {
                        field = shipsIdf.FindField(shipRecord, "speedrate");
                        m_state.m_forwardDrag = 0.0028f / (float)strtod(field, 0) * 33.0f;
                        m_state.m_secondaryDrag = m_state.m_forwardDrag * 4.0f;

                        field = shipsIdf.FindField(shipRecord, "turnrate");
                        m_state.m_turnDrag = 9.0f / (float)strtod(field, 0);

                        field = shipsIdf.FindField(shipRecord, "capacity");
                        m_state.m_cargoCapacity = (int)strtol(field, 0, 0);

                        crewStat = (float)owner->GetStat(2);
                        if ((owner->m_shipSkills.m_unk_000_head[1] & 3) != 0)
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
            case MSG_ENGINE_REFRESH_ENTITY:
            {
                m_api->Send_Message(MSG_ENGINE_REFRESH_ENTITY, (dword)m_cannonId, m_id, (char *)0, 0);

                if (m_state.m_sailState < 0.1)
                    m_state.m_sailLevel = SHIP_SAIL_LEVEL_FURLED;
                else if (m_state.m_sailState > 0.9)
                    m_state.m_sailLevel = SHIP_SAIL_LEVEL_FULL;
                else
                    m_state.m_sailLevel = SHIP_SAIL_LEVEL_HALF;

                for (int coordinatorEntryIndex = 0; coordinatorEntryIndex < m_entryCount; ++coordinatorEntryIndex)
                {
                    if (m_entries[coordinatorEntryIndex].m_type == SHIP_DEF_TYPE_SAIL)
                    {
                        int subtype = m_entries[coordinatorEntryIndex].m_subtype;
                        bool active;
                        switch (m_state.m_sailLevel)
                        {
                            case SHIP_SAIL_LEVEL_FURLED:
                                active = true;
                                break;
                            case SHIP_SAIL_LEVEL_HALF:
                                active = (subtype == SHIP_SAIL_SUBTYPE_LOWER_SAIL
                                          || subtype == SHIP_SAIL_SUBTYPE_LOWER_SAIL_ALT);
                                break;
                            default:
                                active = false;
                                break;
                        }
                        m_api->Send_Message(MSG_ENGINE_EVENT, m_entries[coordinatorEntryIndex].m_entityId, 0,
                                            g_strFormatLong,
                                            active ? SAIL_EVENT_TRANSITION_FORWARD : SAIL_EVENT_TRANSITION_BACKWARD);
                        m_api->Send_Message(MSG_ENGINE_EVENT, m_entries[coordinatorEntryIndex].m_entityId, 0,
                                            (char *)"l", SAIL_EVENT_ADVANCE);
                    }
                }

                if (m_owner)
                {
                    int shipId = (int)m_api->FindEntityByName("ship", 0);
                    while (shipId >= 0)
                    {
                        GAME_ENTITY *holder = (GAME_ENTITY *)m_api->GetEntity((dword)shipId);
                        if (!_strcmpi(m_state.m_enemyName, holder->m_owner->m_profile.m_name))
                            m_state.m_enemyId = (dword)shipId;
                        if (!_strcmpi(m_state.m_entityName, holder->m_owner->m_profile.m_name))
                            m_state.m_entityId = (dword)shipId;
                        shipId = (int)m_api->SelectNextEntity();
                    }
                }

                m_state.m_timeAccum = 0.0f;
                return 1;
            }

            case MSG_SHIP_NAV_COMMAND:
            case MSG_PLANE_SHIP_ORDER:
            {
                dword sub = msgCursor.PeekWord();
                msgCursor.SkipWords(1);
                switch (sub)
                {
                    case SHIP_ORDER_INTERCEPT:
                        if (m_state.m_flags & 0x10)
                            return 1;
                        m_state.m_enemyId = msgCursor.PeekWord();
                        msgCursor.SkipWords(1);
                        m_state.m_flags |= 0x20;
                        m_state.m_flags &= ~8u;
                        m_state.m_entityId = -1;
                        return 1;
                    case SHIP_ORDER_MOVE_TO_POINT:
                    {
                        hitKind = msgCursor.PeekWord();
                        msgCursor.SkipWords(1);
                        m_state.m_navTarget = msgCursor.PeekVector();
                        msgCursor.SkipWords(3);
                        if (m_waypointCount > 0)
                        {
                            if (m_waypoints)
                            {
                                operator delete(m_waypoints);
                                m_waypoints = 0;
                            }
                        }
                        m_waypointCount = 0;
                        m_state.m_flags |= 2;
                        m_state.m_enemyId = -1;
                        return 1;
                    }
                    case SHIP_ORDER_RUN_AWAY:
                    {
                        GAME_ENTITY *island = (GAME_ENTITY *)m_api->GetEntity(m_api->FindEntityByName("island", 0));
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

                        if (m_waypointCount > 0)
                        {
                            if (m_waypoints)
                            {
                                operator delete(m_waypoints);
                                m_waypoints = 0;
                            }
                        }
                        m_waypointCount = 0;
                        m_state.m_flags |= 2;
                        m_state.m_enemyId = -1;
                        return 1;
                    }
                    case SHIP_ORDER_ATTACK:
                        if (m_state.m_flags & 0x10)
                            return 1;
                        m_state.m_enemyId = msgCursor.PeekWord();
                        msgCursor.SkipWords(1);
                        m_state.m_flags |= 4;
                        m_state.m_flags &= ~8u;
                        m_state.m_entityId = -1;
                        return 1;
                    case SHIP_ORDER_ESCORT:
                    case SHIP_ORDER_FOLLOW:
                        m_state.m_enemyId = msgCursor.PeekWord();
                        msgCursor.SkipWords(1);
                        m_state.m_flags |= 8;
                        m_api->Send_Message(MSG_PLANE_SHIP_ORDER, m_state.m_enemyId, m_id, (char *)"l",
                                            SHIP_ORDER_ACKNOWLEDGE);
                        return 1;
                    case SHIP_ORDER_ACKNOWLEDGE:
                        m_state.m_entityId = head.command;
                        return 1;
                    default:
                        return 1;
                }
            }

            case MSG_ENGINE_DAMAGE:
            {
                hitPlayer = m_owner;
                if (!hitPlayer)
                    return 1;
                if (!hitPlayer->m_ship.m_hullCur)
                    return 0;

                hitFirst = msgCursor.PeekWord();
                msgCursor.SkipWords(1);
                hitPos.x = msgCursor.PeekFloat();
                msgCursor.SkipWords(1);
                hitPos.y = msgCursor.PeekFloat();
                msgCursor.SkipWords(1);
                hitPos.z = msgCursor.PeekFloat();
                msgCursor.SkipWords(1);
                hitParam4 = msgCursor.PeekWord();
                msgCursor.SkipWords(1);
                hitTail = msgCursor.PeekWord();
                msgCursor.SkipWords(1);
                hitTail = msgCursor.PeekWord();
                msgCursor.SkipWords(1);
                direction.x = msgCursor.PeekFloat();
                msgCursor.SkipWords(1);
                direction.y = msgCursor.PeekFloat();
                msgCursor.SkipWords(1);
                direction.z = msgCursor.PeekFloat();
                msgCursor.SkipWords(1);
                hitKind = msgCursor.PeekWord();
                msgCursor.SkipWords(1);
                sourceEntityId = msgCursor.PeekWord();
                msgCursor.SkipWords(1);
                damageFactor = msgCursor.PeekFloat();

                if (m_damageHandle != -1)
                {
                    m_api->Send_Message(MSG_ENGINE_DAMAGE, (dword)m_damageHandle, head.command, "ll_fff", hitFirst,
                                        hitParam4, hitPos.x, hitPos.y, hitPos.z);
                }

                explosionEffect = (dword)m_api->Send_Event_For_Reply(MSG_ENGINE_SET_DATA, 0, 0, "ss", sizeof(hitPos),
                                                                     &hitPos, sizeof(direction), &direction);
                m_api->CreateEntityDefault("explosion", 40, explosionEffect);

                ownerPlayerRef = (GAME_ENTITY *)m_api->GetEntity(sourceEntityId);
                ownerCharacter = ownerPlayerRef ? ownerPlayerRef->m_owner : 0;
                int secondEntryId = (m_entries && m_entryCount > 1) ? m_entries[1].m_entityId : -1;

                HitEffect(hitPos.x, hitPos.y, hitPos.z, 0);

                if (m_state.m_flags & 1)
                {
                    float limit = 40000.0f;
                    if (m_owner)
                        limit = m_owner->m_ship.m_hullRatio * 28000.0f + 12000.0f;
                    if ((float)m_damageTimer >= limit)
                    {
                        m_damageTimer = 0;
                        if (rand() % 40 == 20)
                            m_soundService->PlaySoundByName("shdmg", 0, 0);
                    }
                }

                if (head.command == (dword)m_modelId || head.command == (dword)secondEntryId)
                {
                    if ((hitKind == PROJECTILE_KIND_CANNONBALL || hitKind == PROJECTILE_KIND_BOMB)
                        && CriticalHit(hitPlayer, ownerCharacter, hitPos))
                    {
                        damageFactor = 9999.9004f;
                        head.command = -1;
                    }
                }

                statFactor = 1.0f - (float)hitPlayer->GetStat(7) * 0.055555556f;
                if (statFactor < 0.34999999f)
                    statFactor = 0.34999999f;

                if (head.command == (dword)m_modelId)
                {
                    damageRatio = 0.5f;
                    int factor = 0;
                    switch (hitKind)
                    {
                        case PROJECTILE_KIND_CANNONBALL:
                            factor = 1;
                            break;
                        case PROJECTILE_KIND_GRAPESHOT:
                            factor = 12;
                            break;
                        case PROJECTILE_KIND_KNIPPELS:
                            factor = 3;
                            break;
                        case PROJECTILE_KIND_BOMB:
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
                        hitPlayer->ApplyDamage((int)((float)factor * statFactor * damageFactor * 0.25f),
                                               SHIP_DAMAGE_CREW);
                    }
                    return 0;
                }

                damageRatio = 0.2f;
                int baseDamage = 0;
                switch (hitKind)
                {
                    case PROJECTILE_KIND_CANNONBALL:
                        baseDamage = 10;
                        if ((float)hitPlayer->m_ship.m_crewCur > (float)hitPlayer->m_ship.m_crewMax * 0.1f)
                            hitPlayer->ApplyDamage((int)(statFactor * damageFactor * 0.1f), SHIP_DAMAGE_CREW);
                        break;
                    case PROJECTILE_KIND_GRAPESHOT:
                        baseDamage = 3;
                        if ((float)hitPlayer->m_ship.m_crewCur > (float)hitPlayer->m_ship.m_crewMax * 0.1f)
                            hitPlayer->ApplyDamage((int)(statFactor * damageFactor * 0.60000002f), SHIP_DAMAGE_CREW);
                        break;
                    case PROJECTILE_KIND_KNIPPELS:
                        baseDamage = 5;
                        if ((float)hitPlayer->m_ship.m_crewCur > (float)hitPlayer->m_ship.m_crewMax * 0.1f)
                            hitPlayer->ApplyDamage((int)(statFactor * damageFactor * 0.1f), SHIP_DAMAGE_CREW);
                        break;
                    case PROJECTILE_KIND_BOMB:
                        baseDamage = 20;
                        if ((float)hitPlayer->m_ship.m_crewCur > (float)hitPlayer->m_ship.m_crewMax * 0.1f)
                            hitPlayer->ApplyDamage((int)(statFactor * damageFactor * 0.30000001f), SHIP_DAMAGE_CREW);
                        break;
                    default:
                        break;
                }

                int oldHull = hitPlayer->m_ship.m_hullCur;
                if (head.command == (dword)secondEntryId)
                {
                    float damage = (float)baseDamage * damageFactor;
                    hitPlayer->ApplyDamage((int)damage, SHIP_DAMAGE_HULL);
                    if (ownerCharacter)
                    {
                        if (oldHull <= 0 || hitPlayer->m_ship.m_hullCur != 0)
                        {
                            ownerCharacter->UpdateExperienceFor((int)(damage * 0.5f), hitPlayer, 2);
                        }
                        else
                        {
                            int msgId = (int)m_api->FindEntityByName("message_terminal", 0);
                            if (msgId >= 0)
                            {
                                m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)msgId, 0, "s",
                                                    strlen(m_textDestroy) + 1, m_textDestroy);
                                if (ownerCharacter->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
                                {
                                    sprintf(m_formatBuffer, m_textExp, hitPlayer->m_ship.m_hullMax);
                                    m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)msgId, 0, "s",
                                                        strlen(m_formatBuffer) + 1, m_formatBuffer);
                                }
                            }
                            ownerCharacter->UpdateExperienceFor(2 * hitPlayer->m_ship.m_hullMax, hitPlayer, 2);
                        }
                    }
                }

                m_soundService->PlaySoundByName("ship_damage", (dword)&m_state.m_pos, 0);

                if (hitPlayer->m_ship.m_hullRatio < 0.1f && (m_state.m_flags & 0x11) == 0)
                {
                    m_state.m_flags = 18;
                    GAME_ENTITY *enemy = (GAME_ENTITY *)m_api->GetEntity(m_state.m_enemyId);
                    if (enemy)
                    {
                        CVECTOR enemyPos(enemy->m_matrix.m30, enemy->m_matrix.m31, enemy->m_matrix.m32);
                        CVECTOR delta = m_state.m_pos - enemyPos;
                        CVECTOR dir = delta / (float)sqrt(~delta);
                        m_state.m_navTarget = m_state.m_pos + dir * 99.99f;

                        if (m_waypointCount > 0)
                        {
                            if (m_waypoints)
                            {
                                operator delete(m_waypoints);
                                m_waypoints = 0;
                            }
                        }
                        m_waypointCount = 0;
                        m_state.m_enemyId = -1;
                    }
                }

                if (!hitPlayer->m_ship.m_hullCur)
                {
                    if ((byte)hitPlayer->m_state & 2)
                        hitPlayer->m_pointers.m_flagship = ownerCharacter;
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
                        && m_entries[hitIndex].m_type == SHIP_DEF_TYPE_MODEL)
                        break;
                    ++hitIndex;
                }
                if (hitIndex >= m_entryCount)
                    return 0;

                m_entries[hitIndex].m_hitCount++;
                if ((int)m_entries[hitIndex].m_hitCount < hitPlayer->m_ship.m_hullMax / 20)
                    return 0;

                GAME_ENTITY *target = (GAME_ENTITY *)m_api->GetEntity(head.command);
                dword fallId = m_api->CreateEntityDefault("fall", 2, 0);
                GAME_ENTITY *fall = (GAME_ENTITY *)m_api->GetEntity(fallId);
                if (!fall)
                    return 0;

                fall->m_pos.x = target->m_matrix.m30;
                fall->m_pos.y = target->m_matrix.m31;
                fall->m_pos.z = target->m_matrix.m32;
                fall->m_dir.x = target->m_angles.x;
                fall->m_dir.y = target->m_angles.y;
                fall->m_dir.z = target->m_angles.z;

                m_soundService->PlaySoundByName("mast_fall", (dword)&m_state.m_pos, 0);
                HitEffect(fall->m_pos.x, fall->m_pos.y, fall->m_pos.z, 1);

                hitPos.y = 1.0f;
                CVECTOR normal(fall->m_pos.x, 0.0f, fall->m_pos.z);
                normal -= hitPos;
                float normalLength = (float)sqrt(normal.x * normal.x + normal.z * normal.z + 1.0f);
                CVECTOR dir = normal / normalLength;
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
                m_api->Send_Message(MSG_ENGINE_SET_DATA, fall->m_id, 0, "lfffffff", 260, (double)velX, (double)0.2f,
                                    (double)velZ, 0.0, 0.0, (double)spin, 0.5);
                m_api->UnlinkEntity(target->m_id);
                m_api->LinkEntity(target->m_id, fall->m_id);

                target->m_flags = 0x812;
                memset(&target->m_pos.x, 0, sizeof(target->m_pos) + sizeof(target->m_dir));

                fall->m_boundsA = CVECTOR(0.0f);
                fall->m_boundsB = target->m_boundsB;

                m_entries[hitIndex].m_entityId = -1;

                for (int cleanupEntryIndex = 0; cleanupEntryIndex < m_entryCount; ++cleanupEntryIndex)
                {
                    if (cleanupEntryIndex == 1)
                        continue;
                    if (m_entries[cleanupEntryIndex].m_type == SHIP_DEF_TYPE_MODEL
                        && m_entries[cleanupEntryIndex].m_subtype == SHIP_MODEL_SUBTYPE_RIGGING)
                    {
                        GAME_ENTITY *meshEntity =
                            (GAME_ENTITY *)m_api->GetEntity(m_entries[cleanupEntryIndex].m_entityId);
                        if (meshEntity)
                            m_api->Send_Message(MSG_ALPHABLENDER_DELETE_ITEM_BY_GEO, (dword)m_alphablenderHandle, 0,
                                                (char *)"l", meshEntity->m_handle);
                        m_api->UnlinkEntity(m_entries[cleanupEntryIndex].m_entityId);
                        m_api->DeleteEntity(m_entries[cleanupEntryIndex].m_entityId);
                        m_entries[cleanupEntryIndex].m_entityId = -1;
                    }
                }

                dword groupCount;
                dword *groupIds = (dword *)m_api->BuildChainList(head.command, &groupCount);
                for (int groupIndex = 0; groupIndex < (int)groupCount; ++groupIndex)
                {
                    GAME_ENTITY *groupHolder = (GAME_ENTITY *)m_api->GetEntity(groupIds[groupIndex]);
                    if (groupHolder)
                    {
                        for (int groupEntryIndex = 0; groupEntryIndex < m_entryCount; ++groupEntryIndex)
                        {
                            if (m_entries[groupEntryIndex].m_entityId == (int)groupIds[groupIndex])
                            {
                                if (m_entries[groupEntryIndex].m_type == SHIP_DEF_TYPE_SAIL)
                                    m_api->Send_Message(MSG_ENGINE_EVENT, m_entries[groupEntryIndex].m_entityId, 0,
                                                        (char *)"l", SAIL_EVENT_RELEASE);
                                m_entries[groupEntryIndex].m_entityId = -1;
                            }
                        }
                    }
                }

                if ((int)m_entries[hitIndex].m_subtype == SHIP_MODEL_SUBTYPE_MAST_0
                    || (int)m_entries[hitIndex].m_subtype == SHIP_MODEL_SUBTYPE_MAST_1)
                {
                    for (int subtypeEntryIndex = 0; subtypeEntryIndex < m_entryCount; ++subtypeEntryIndex)
                    {
                        if (m_entries[subtypeEntryIndex].m_type == SHIP_DEF_TYPE_SAIL
                            && m_entries[subtypeEntryIndex].m_subtype == SHIP_SAIL_SUBTYPE_JIB)
                            m_api->Send_Message(MSG_ENGINE_EVENT, m_entries[subtypeEntryIndex].m_entityId, 0,
                                                (char *)"l", SAIL_EVENT_RELEASE);
                    }
                }
                if ((int)m_entries[hitIndex].m_subtype == SHIP_MODEL_SUBTYPE_MAST_2
                    || (int)m_entries[hitIndex].m_subtype == SHIP_MODEL_SUBTYPE_MAST_1)
                {
                    for (int subtypeSecondEntryIndex = 0; subtypeSecondEntryIndex < m_entryCount;
                         ++subtypeSecondEntryIndex)
                    {
                        if (m_entries[subtypeSecondEntryIndex].m_type == SHIP_DEF_TYPE_SAIL
                            && m_entries[subtypeSecondEntryIndex].m_subtype == SHIP_SAIL_SUBTYPE_STAYSAIL)
                            m_api->Send_Message(MSG_ENGINE_EVENT, m_entries[subtypeSecondEntryIndex].m_entityId, 0,
                                                (char *)"l", SAIL_EVENT_RELEASE);
                    }
                }
                return 0;
            }

            case MSG_NAVIGATOR_SET_PATH:
            {
                dword byteSize = msgCursor.PeekWord();
                msgCursor.SkipWords(1);
                m_waypointCount = byteSize / 12;
                if (m_waypoints)
                    operator delete(m_waypoints);
                m_waypoints = 0;

                m_waypoints = new CVECTOR[m_waypointCount];
                if (m_waypoints)
                {
                    memcpy(m_waypoints, msgCursor.PeekBytes(), m_waypointCount * sizeof(CVECTOR));
                    for (int waypointIndex = 0; waypointIndex < m_waypointCount; ++waypointIndex)
                    {
                        m_waypoints[waypointIndex].y = 0.0f;
                    }
                }
                else
                {
                    m_waypointCount = 0;
                }

                m_waypointIndex = 0;
                m_requestNavigator = 1;
                m_waypointElapsed = 0.0f;
                return 1;
            }

            case MSG_SHIP_STORM_DAMAGE:
            {
                float value = msgCursor.PeekFloat();
                msgCursor.SkipWords(1);
                for (int damageEntryIndex = 0; damageEntryIndex < m_entryCount; ++damageEntryIndex)
                {
                    if (m_entries[damageEntryIndex].m_type == SHIP_DEF_TYPE_SAIL)
                        m_api->Send_Message(MSG_ENGINE_EVENT, m_entries[damageEntryIndex].m_entityId, m_id, "lf",
                                            SAIL_EVENT_APPLY_DAMAGE, value);
                }

                hitPlayer = m_owner;
                if (!hitPlayer)
                    return 1;
                if (value < 0.999f)
                    return 1;
                hitPlayer->ApplyDamage((int)(value * 5.0f), SHIP_DAMAGE_CREW);
                hitPlayer->ApplyDamage((int)(value * 80.0f), SHIP_DAMAGE_HULL);
                return 1;
            }

            case MSG_SHIP_SET_STORM:
            {
                m_stormRemaining = msgCursor.PeekFloat();
                msgCursor.SkipWords(1);
                m_stormStrength = msgCursor.PeekFloat();
                msgCursor.SkipWords(1);
                return 1;
            }

            case MSG_SHIP_TELEPORTED:
            {
                m_api->Send_Message(MSG_WATER_TRAIL_RESET, (dword)m_watertrailHandle, 0, (char *)0);
                return 1;
            }

            case MSG_SHIP_SET_DATE:
            {
                if (m_mainPlayer)
                {
                    dateData = (MESSAGE_DATE_PAYLOAD *)msgCursor.PeekPointer();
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
                            if (m_entries[dateLoopIndex].m_type == SHIP_DEF_TYPE_SAIL)
                                m_api->Send_Message(MSG_ENGINE_EVENT, m_entries[dateLoopIndex].m_entityId, 0, "ls",
                                                    SAIL_EVENT_SET_DATE, sizeof(m_lastDate), &m_lastDate);
                        }
                    }
                }
                return 1;
            }

            case MSG_SHIP_UPDATE_SAILS:
            {
                UpdateSails();
                return 1;
            }

            case MSG_SHIP_SET_SAIL_STATE:
            {
                m_state.m_sailState = msgCursor.PeekFloat();
                msgCursor.SkipWords(1);
                if (m_state.m_sailState < 0.1)
                    m_state.m_sailLevel = SHIP_SAIL_LEVEL_FURLED;
                else if (m_state.m_sailState > 0.9)
                    m_state.m_sailLevel = SHIP_SAIL_LEVEL_FULL;
                else
                    m_state.m_sailLevel = SHIP_SAIL_LEVEL_HALF;

                for (int sailStateEntryIndex = 0; sailStateEntryIndex < m_entryCount; ++sailStateEntryIndex)
                {
                    if (m_entries[sailStateEntryIndex].m_type == SHIP_DEF_TYPE_SAIL)
                    {
                        int subtype = m_entries[sailStateEntryIndex].m_subtype;
                        bool active;
                        switch (m_state.m_sailLevel)
                        {
                            case SHIP_SAIL_LEVEL_FURLED:
                                active = true;
                                break;
                            case SHIP_SAIL_LEVEL_HALF:
                                active = (subtype == SHIP_SAIL_SUBTYPE_LOWER_SAIL
                                          || subtype == SHIP_SAIL_SUBTYPE_LOWER_SAIL_ALT);
                                break;
                            default:
                                active = false;
                                break;
                        }
                        m_api->Send_Message(MSG_ENGINE_EVENT, m_entries[sailStateEntryIndex].m_entityId, 0,
                                            g_strFormatLong,
                                            active ? SAIL_EVENT_TRANSITION_FORWARD : SAIL_EVENT_TRANSITION_BACKWARD);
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
        g_log->AppendTrace((void *)g_traceShipProcessMessage);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceShipProcessMessage);
        throw;
    }
}
