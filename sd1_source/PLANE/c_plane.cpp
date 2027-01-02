#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "PLANE.h"
#include "message_cursor.h"
#include "game_codes.h"

union PLANE_ORDER_DATA
{
    dword dwords[PLANE_ORDER_DATA_WORD_COUNT];

    struct
    {
        dword code;
        float x;
        dword zero;
        float z;
    } fields;
};

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new PLANE;
}

BOOL PLANE::Init(void *api)
{
    int i, j;
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_secondaryService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_secondaryService)
        return 0;

    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderService)
        return 0;

    m_flags = 0x10;
    m_currentShip = 0;
    m_api->SetWatcher(1, m_id, 0);
    m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_CREATED, 15, 4);
    m_api->SetEvent(1, m_id, ENGINE_EVENT_ENTITY_DELETED, 15, 4);

    memset(m_records, 0, sizeof(m_records));
    for (i = 0; i < (int)(PLANE_RECORD_COUNT); ++i)
    {
        m_records[i].m_order = -1;
        m_records[i].m_id = -1;
        m_records[i].m_ship = 0;
    }

    m_currentId = -1;
    m_hostileTargetCursor = -1;
    m_targetCursor = -1;
    m_count = 0;
    int gameObjCount = (int)m_api->GetEntityCount();
    for (j = 0; j < gameObjCount; ++j)
    {
        GAME_ENTITY *gameObj = (GAME_ENTITY *)m_api->GetEntityByIndex(j);
        if (gameObj && (gameObj->m_categoryFlags & 4))
            AddShip((int)gameObj->m_id);
    }

    m_active = 0;
    m_mode = 0;
    memset(&m_command, 0, sizeof(m_command));
    m_command.m_state = PLANE_COMMAND_STATE_NONE;

    memset(m_cannons, 0, sizeof(m_cannons));
    memset(m_ammo, 0, sizeof(m_ammo));
    char cannonNames[PLANE_CANNON_COUNT][PLANE_CANNON_DISPLAY_NAME_CAPACITY] = {
        "Demi-culverins",
        "Culverins",
        "Demi-cannons"};
    for (i = 0; i < (int)(PLANE_CANNON_COUNT); ++i)
    {
        m_cannons[i].m_id = -1;
        strcpy(m_cannons[i].m_name, cannonNames[i]);
    }
    char ammoNames[PLANE_AMMO_COUNT][PLANE_AMMO_DISPLAY_NAME_CAPACITY] = {"Cannonballs", "Grapes", "Knippels", "Bombs"};
    for (int k = 0; k < (int)(PLANE_AMMO_COUNT); ++k)
    {
        m_ammo[k].m_id = -1;
        strcpy(m_ammo[k].m_name, ammoNames[k]);
    }

    IDF goodsFile;
    IDF cannonsFile;
    if (cannonsFile.Open("resource\\worlds\\Cannons.idf") && goodsFile.Open("resource\\worlds\\goods.idf"))
    {
        for (i = 0; i < (int)(PLANE_CANNON_COUNT); ++i)
        {
            int groupIndex = cannonsFile.HashLookup(cannonNames[i]);
            if (groupIndex >= 0)
            {
                char *fieldValue = cannonsFile.GetValue(groupIndex, "reloadtime");
                if (fieldValue)
                    sscanf(fieldValue, "%d", &m_cannons[i].m_reloadTime);
                fieldValue = cannonsFile.GetValue(groupIndex, "firerange");
                if (fieldValue)
                    sscanf(fieldValue, "%f", &m_cannons[i].m_fireRange);
                fieldValue = cannonsFile.GetValue(groupIndex, "damage");
                if (fieldValue)
                    sscanf(fieldValue, "%d", &m_cannons[i].m_damage);
                m_cannons[i].m_id = groupIndex;
            }
        }

        for (int k = 0; k < (int)(PLANE_AMMO_COUNT); ++k)
        {
            int groupIndex = goodsFile.HashLookup(ammoNames[k]);
            if (groupIndex >= 0)
            {
                char *fieldValue = goodsFile.GetValue(groupIndex, "firerange_modificator");
                if (fieldValue)
                    sscanf(fieldValue, "%f", &m_ammo[k].m_rangeMod);
                fieldValue = goodsFile.GetValue(groupIndex, "damage_modificator");
                if (fieldValue)
                    sscanf(fieldValue, "%f", &m_ammo[k].m_damageMod);
                float speed = m_cannons[0].m_fireRange * m_ammo[k].m_rangeMod;
                float cosLaunch = (float)cos(-5.8f);
                float sinLaunch = (float)sin(-5.8f);
                m_ammo[k].m_maxRange = ((float)sqrt((cosLaunch * cosLaunch) * 0.98f / (speed * speed)
                                                    + (sinLaunch * cosLaunch) * (sinLaunch * cosLaunch))
                                        + sinLaunch * cosLaunch)
                                       / (9.8f / (speed * speed));
                m_ammo[k].m_id = groupIndex;
            }
        }

        for (i = 0; i < (int)(PLANE_AMMO_COUNT); ++i)
        {
            for (j = i + 1; j < (int)(PLANE_AMMO_COUNT); ++j)
            {
                if (m_ammo[j].m_maxRange > m_ammo[i].m_maxRange)
                {
                    PLANE_AMMO tempAmmo = m_ammo[i];
                    m_ammo[i] = m_ammo[j];
                    m_ammo[j] = tempAmmo;
                }
            }
        }
        cannonsFile.Close();
        goodsFile.Close();
    }
    return 1;
}

int PLANE::TickRecords()
{
    int index = 0;
    if (m_count > 0)
    {
        PLANE_RECORD *record = m_records;
        do
        {
            if (record->m_ship && record->m_ship->m_ship.m_shipClass == SHIP_CLASS_BOAT && !IsOwnShip(record->m_id)
                && record->m_timer <= 0)
            {
                PLANE_ORDER_DATA orderData;
                orderData.fields.code = PLANE_ORDER_DATA_MOVE;
                orderData.fields.x = (float)(rand() % 30 - 15);
                orderData.fields.z = (float)(rand() % 30 - 15);
                orderData.fields.zero = 0;
                SetShipOrder(record->m_id, SHIP_ORDER_MOVE_TO_POINT, orderData.dwords);
                record->m_timer = 40000;
            }
            ++index;
            ++record;
        } while (index < m_count);
    }
    return 1;
}

int PLANE::EvaluateOrders()
{
    int j;
    int index = 0;
    if (m_count > 0)
    {
        do
        {
            if (m_records[index].m_extArg >= 0)
            {
                for (j = 0; j < m_count; ++j)
                {
                    if (m_records[index].m_extArg == m_records[j].m_id)
                        break;
                }
            }
            int valid = 0;
            if (m_records[index].m_orderArg >= 0)
            {
                for (j = 0; j < m_count; ++j)
                {
                    if (m_records[index].m_orderArg == m_records[j].m_id)
                    {
                        valid = 1;
                        break;
                    }
                }
            }
            if (!valid && m_records[index].m_order != SHIP_ORDER_MOVE_TO_POINT)
                ChooseShipOrder(index);
            if (m_records[index].m_order == SHIP_ORDER_ATTACK)
            {
                if (m_records[index].m_orderArg >= 0)
                {
                    int targetId = m_records[index].m_orderArg;
                    for (j = 0; j < m_count; ++j)
                    {
                        if (targetId == m_records[j].m_id)
                        {
                            int shipId = m_records[index].m_id;
                            PLANE_ENTITY *entityA = (PLANE_ENTITY *)m_api->GetEntity(shipId);
                            PLANE_ENTITY *entityB = (PLANE_ENTITY *)m_api->GetEntity(targetId);
                            float distance;
                            if (entityA && entityB)
                            {
                                float deltaX = entityA->m_pos.x - entityB->m_pos.x;
                                float deltaZ = entityA->m_pos.z - entityB->m_pos.z;
                                distance = sqrtf(deltaX * deltaX + deltaZ * deltaZ);
                            }
                            else
                            {
                                distance = 0.0f;
                            }
                            UpdateAmmoSelection(index, distance);
                            break;
                        }
                    }
                }
            }
            ++index;
        } while (index < m_count);
    }
    return 1;
}

void PLANE::UpdateAmmoSelection(int index, float distance)
{
    int i;
    if (m_records[index].m_id != m_currentId)
    {
        PLANE_ENTITY *shipEntity = (PLANE_ENTITY *)m_api->GetEntity(m_records[index].m_id);
        PLANE_ENTITY *targetEntity = (PLANE_ENTITY *)m_api->GetEntity(m_records[index].m_orderArg);
        PLAYER *ship;
        PLAYER *targetShip;
        if (shipEntity)
            ship = shipEntity->m_owner;
        if (targetEntity)
            targetShip = targetEntity->m_owner;
        if (shipEntity && ship && targetEntity && targetShip)
        {
            int shipValue = ship->m_borts[1].m_count + ship->m_borts[3].m_count;
            for (i = 0; i < (int)(PLANE_AMMO_COUNT); ++i)
            {
                if (m_ammo[i].m_id >= 0 && m_ammo[i].m_maxRange + 0.4f >= distance
                    && ship->GetSlot(m_ammo[i].m_id) >= shipValue)
                {
                    int ammoAllowed = 1;
                    if (!_strcmpi(m_ammo[i].m_name, "Grapes") && targetShip->m_ship.m_crewRatio < 0.2f)
                    {
                        ammoAllowed = 0;
                    }
                    else if (!_strcmpi(m_ammo[i].m_name, "Knippels") && targetShip->m_rig.m_rigRatio < 0.2f)
                    {
                        ammoAllowed = 0;
                    }
                    else if (!_strcmpi(m_ammo[i].m_name, "Grapes") && !_strcmpi(ship->m_ship.m_ammoName, "Bombs"))
                    {
                        ammoAllowed = 0;
                    }
                    if (ship->m_borts[1].m_progress <= 0.2f || ship->m_borts[3].m_progress <= 0.2f
                        || ship->m_borts[2].m_progress <= 0.2f)
                    {
                        if (ammoAllowed)
                            strcpy(ship->m_ship.m_ammoName, m_ammo[i].m_name);
                    }
                }
            }
        }
    }
}

float PLANE::GetGroupRatio(int id, int *outSum, int *outTargetersStrength)
{
    int targetStrength = 0;
    int sum = 0;
    int targetersStrength = 0;
    int i = 0;
    int result = 0;
    for (i = 0;; ++i)
    {
        if (i >= m_count)
            goto fail;
        if (id == m_records[i].m_id)
        {
            if (i < 0)
                goto fail;
            BuildTargeters(m_records[i].m_id, &targetersStrength);
            int *target = m_records[i].m_targets;
            while (1)
            {
                if (*target <= 0)
                    break;
                BuildTargeters(*target, &targetStrength);
                sum += targetStrength;
                ++target;
            }
            result = sum;
            if (outSum)
                *outSum = sum;
            if (outTargetersStrength)
                *outTargetersStrength = targetersStrength;
            return (float)result / ((float)targetersStrength + 1.0f);
        }
    }
    return 0.0f;
fail:
    return 0.0f;
}

int PLANE::BuildTargeters(int id, int *out)
{
    int targetCount = 0;
    if (out)
        *out = 0;
    int recordCount = m_count;
    int matchIndex = 0;
    PLANE_RECORD *record;
    PLANE_RECORD *scan;
    int i;
    if (matchIndex >= recordCount)
        goto fail;
    record = m_records;
    scan = record;
    for (;; ++matchIndex, ++scan)
    {
        if (matchIndex >= recordCount)
            return 0;
        if (id == scan->m_id)
            break;
    }
    if (matchIndex < 0)
        goto fail;
    i = 0;
    for (; i < m_count; ++i, ++record)
    {
        if (id != record->m_id && IsHostile(id, record->m_id) && record->m_order == SHIP_ORDER_ATTACK
            && record->m_orderArg == id)
        {
            m_records[matchIndex].m_targets[targetCount] = record->m_id;
            m_records[matchIndex].m_targets[targetCount + 1] = -1;
            if (record->m_ship && out)
                *out += record->m_ship->m_ship.m_hullCur;
            ++targetCount;
        }
    }
    return targetCount;
fail:
    return 0;
}

void PLANE::ChooseShipOrder(int index)
{
    if (index < 0 || index >= m_count)
    {
        return;
    }
    m_records[index].m_order = -1;
    m_records[index].m_orderArg = -1;
    if (IsHostile(m_currentId, m_records[index].m_id))
    {
        if (!m_records[index].m_extCmd)
            return;
        if (m_records[index].m_flags & 2)
            return;
        int friendlyCount = 0;
        for (int i = 0; i < m_count; ++i)
        {
            if (!IsHostile(m_currentId, m_records[i].m_id))
                ++friendlyCount;
        }
        if (friendlyCount == 0)
            return;
        int attempts = 0;
        do
        {
            ++attempts;
            ++m_hostileTargetCursor;
            if (m_hostileTargetCursor >= m_count)
                m_hostileTargetCursor = 0;
        } while (IsHostile(m_records[index].m_id, m_records[m_hostileTargetCursor].m_id) && attempts <= m_count);
        if (attempts < m_count)
        {
            SetShipOrder(m_records[index].m_id, SHIP_ORDER_ATTACK, (dword *)&m_records[m_hostileTargetCursor].m_id);
            return;
        }
        return;
    }
    if (m_records[index].m_id == m_currentId)
        return;
    PLANE_ENTITY *entity = (PLANE_ENTITY *)m_api->GetEntity(m_records[index].m_id);
    if (IsOwnShip(m_records[index].m_id))
    {
        SetShipOrder(m_records[index].m_id, SHIP_ORDER_FOLLOW, (dword *)&m_currentId);
        return;
    }
    if (!entity)
        return;
    int attempts = 0;
    do
    {
        ++attempts;
        ++m_targetCursor;
        if (m_targetCursor >= m_count)
            m_targetCursor = 0;
    } while (!IsHostile(m_records[index].m_id, m_records[m_targetCursor].m_id) && attempts <= m_count);
    if (attempts < m_count)
    {
        SetShipOrder(m_records[index].m_id, SHIP_ORDER_ATTACK, (dword *)&m_records[m_targetCursor].m_id);
        return;
    }
    PLANE_ORDER_DATA orderData;
    orderData.fields.code = PLANE_ORDER_DATA_MOVE;
    int randomDistance = rand() % 320 + 2240;
    orderData.fields.zero = 0;
    float travelDistance = (float)randomDistance;
    orderData.fields.x = travelDistance * entity->m_matrix.m20 + entity->m_pos.x;
    orderData.fields.z = travelDistance * entity->m_matrix.m22 + entity->m_pos.z;
    SetShipOrder(m_records[index].m_id, SHIP_ORDER_MOVE_TO_POINT, orderData.dwords);
}

void PLANE::AdvanceGroupOrder(int index, int delta)
{
    int i, j;
    int sum = 0;
    int groupRatioSum;
    int groupRatioTotal;
    if (!m_records[index].m_ship)
        return;
    GetGroupRatio(m_records[index].m_id, &sum, 0);
    if (sum - delta > -200)
        return;
    int targetIndex = 0;
    for (i = 0; i < m_count; ++i)
    {
        if (IsHostile(m_records[index].m_id, m_records[i].m_id))
            continue;
        int targetId = m_records[i].m_orderArg;
        if (targetId >= 0)
        {
            int targetFound = 0;
            for (j = 0; j < m_count; ++j)
            {
                if (targetId == m_records[j].m_id)
                {
                    targetFound = 1;
                    break;
                }
            }
            if (targetFound)
                continue;
        }
        if (index >= 0 && index < m_count)
        {
            int alreadyTargeted = 0;
            int *targetPtr = m_records[index].m_targets;
            while (1)
            {
                if (*targetPtr <= 0)
                    break;
                if (*targetPtr == m_records[i].m_id)
                {
                    alreadyTargeted = 1;
                    break;
                }
                ++targetPtr;
            }
            if (alreadyTargeted)
                continue;
        }
        SetShipOrder(m_records[i].m_id, SHIP_ORDER_ATTACK, (dword *)&m_records[index].m_targets[targetIndex]);
        ++targetIndex;
        m_records[i].m_issued = 1;
        if (m_records[index].m_targets[targetIndex] <= 0)
            targetIndex = 0;
        if (m_records[i].m_ship)
            sum += m_records[i].m_ship->m_ship.m_hullCur;
        if (sum - delta > -200)
            return;
    }
    for (i = 0; i < m_count; ++i)
    {
        if (IsHostile(m_records[index].m_id, m_records[i].m_id) || m_records[i].m_issued)
            continue;
        if (index >= 0 && index < m_count)
        {
            int alreadyTargeted = 0;
            int *targetPtr = m_records[index].m_targets;
            while (1)
            {
                if (*targetPtr <= 0)
                    break;
                if (*targetPtr == m_records[i].m_id)
                {
                    alreadyTargeted = 1;
                    break;
                }
                ++targetPtr;
            }
            if (alreadyTargeted)
                continue;
        }
        GetGroupRatio(m_records[i].m_id, &groupRatioSum, &groupRatioTotal);
        if (m_records[i].m_ship)
            groupRatioSum -= m_records[i].m_ship->m_ship.m_hullCur;
        if (groupRatioSum <= 0 || groupRatioSum >= groupRatioTotal)
        {
            SetShipOrder(m_records[i].m_id, SHIP_ORDER_ATTACK, (dword *)&m_records[index].m_targets[targetIndex]);
            ++targetIndex;
            m_records[i].m_issued = 1;
            if (m_records[index].m_targets[targetIndex] <= 0)
                targetIndex = 0;
            if (m_records[i].m_ship)
                sum += m_records[i].m_ship->m_ship.m_hullCur;
            if (sum - delta > -200)
                break;
        }
    }
}

int PLANE::ProcessEngagements()
{
    int i;
    for (i = 0; i < m_count; ++i)
        m_records[i].m_issued = 0;
    i = 0;
    if (m_count <= 0)
        return m_count;
    for (; i < m_count; ++i)
    {
        if (m_records[i].m_ship && IsHostile(m_currentId, m_records[i].m_id))
        {
            int groupTotalStrength;
            float ratio = GetGroupRatio(m_records[i].m_id, 0, &groupTotalStrength);
            if (ratio > 0.0f && ratio < 0.8f)
                AdvanceGroupOrder(i, groupTotalStrength);
        }
    }
    return m_count;
}

void PLANE::UpdateFleetOrders()
{
    int total = 0;
    int i = 0;
    int sumOther = 0;
    int maxTotal = 0;
    int bestIndex = -1;
    int countOther = 0;
    int countEnemy = 0;
    if (0 >= m_count)
        return;
    for (; i < m_count; ++i)
    {
        if (!m_records[i].m_ship)
            continue;
        if (IsHostile(m_currentId, m_records[i].m_id))
        {
            total += m_records[i].m_ship->m_ship.m_hullCur;
            if (total > maxTotal)
            {
                bestIndex = i;
                maxTotal = total;
            }
            ++countEnemy;
        }
        else if ((byte)m_records[i].m_ship->m_state & 2)
        {
            sumOther += m_records[i].m_ship->m_ship.m_hullCur;
            ++countOther;
        }
    }
    if (total > 0 && (float)sumOther / (float)total >= (float)countEnemy / (float)countOther)
    {
        PLANE_ENTITY *currentEntity = (PLANE_ENTITY *)m_api->GetEntity(m_currentId);
        PLANE_ENTITY *targetEntity = (PLANE_ENTITY *)m_api->GetEntity(m_records[bestIndex].m_id);
        if (targetEntity && currentEntity)
        {
            PLANE_ORDER_DATA orderData;
            orderData.fields.code = PLANE_ORDER_DATA_MOVE;
            orderData.fields.zero = 0;
            orderData.fields.x = (currentEntity->m_pos.x - targetEntity->m_pos.x) * -150.0f;
            orderData.fields.z = (currentEntity->m_pos.z - targetEntity->m_pos.z) * -150.0f;
            int j;
            for (j = 0; j < m_count; ++j)
            {
                if (IsHostile(m_currentId, m_records[j].m_id) && m_records[j].m_extCmd)
                {
                    SetShipOrder(m_records[j].m_id, SHIP_ORDER_MOVE_TO_POINT, orderData.dwords);
                    m_records[j].m_extCmd = 0;
                }
            }
        }
    }
}

int PLANE::UpdateShipEffects()
{
    int i;
    for (i = 0; i < m_count; ++i)
        m_records[i].m_flags = 2;
    i = 0;
    if (m_count <= 0)
        return m_count;
    for (; i < m_count; ++i)
    {
        PLANE_RECORD &record = m_records[i];
        PLANE_ENTITY *entity = (PLANE_ENTITY *)m_api->GetEntity(record.m_id);
        if (!entity)
            continue;
        if (entity->m_state.m_flags & 2)
            SetShipOrder(record.m_id, SHIP_ORDER_REGROUP, (dword *)&m_currentId);
        if (entity->m_state.m_flags & 8)
            SetShipOrder(record.m_id, SHIP_ORDER_FOLLOW, &entity->m_state.m_enemyId);
        dword flags = entity->m_state.m_flags;
        if (flags & 0x10)
            record.m_extCmd = 0;
        if (flags & 0x20)
            SetShipOrder(record.m_id, SHIP_ORDER_INTERCEPT, &entity->m_state.m_enemyId);
        if (entity->m_state.m_flags & 4)
            SetShipOrder(record.m_id, SHIP_ORDER_ATTACK, &entity->m_state.m_enemyId);
    }
    return m_count;
}

long PLANE::Execute(dword delta)
{
    int i;
    if (m_currentShip)
    {
        m_currentId = (int)m_currentShip->m_profile.m_nodeHandle;
        for (i = 0; i < m_count; ++i)
        {
            m_records[i].m_issued = 0;
            m_records[i].m_timer -= (int)delta;
            if (m_records[i].m_timer < 0)
                m_records[i].m_timer = 0;
        }
        for (i = 0; i < m_count; ++i)
        {
            if (!m_records[i].m_ship)
            {
                PLANE_ENTITY *entity = (PLANE_ENTITY *)m_api->GetEntity(m_records[i].m_id);
                if (entity)
                    m_records[i].m_ship = entity->m_owner;
            }
        }
        if (m_active)
        {
            if (m_mode == 0)
                UpdateTactics();
            else
                UpdateShipEffects();
        }
        EvaluateOrders();
        UpdateFleetOrders();
        TickRecords();
    }
    return 0;
}

void PLANE::HandleCommand2000(int id, int cmd, dword *commandArg)
{
    int index;
    for (index = 0; index < m_count; ++index)
    {
        if (id == m_records[index].m_id)
        {
            if (index >= 0 && index < m_count)
            {
                PLANE_RECORD &record = m_records[index];
                record.m_extCmd = cmd;
                switch (m_records[index].m_extCmd)
                {
                    case SHIP_ORDER_ATTACK:
                        record.m_extArg = (int)*commandArg;
                        m_records[index].m_flags &= ~6;
                        return;
                    case SHIP_ORDER_ESCORT:
                    case SHIP_ORDER_FOLLOW:
                    case SHIP_ORDER_PATROL:
                    case SHIP_ORDER_REGROUP:
                        record.m_extArg = (int)*commandArg;
                        return;
                }
            }
            break;
        }
    }
}

void PLANE::SetShipOrder(int id, int cmd, dword *commandArg)
{
    int orderArg;
    int index;
    int k;
    for (index = 0; index < m_count; ++index)
    {
        if (id == m_records[index].m_id)
        {
            if (index >= 0 && index < m_count)
            {
                m_records[index].m_orderArg = -1;
                switch (cmd)
                {
                    case SHIP_ORDER_ATTACK:
                        if (IsOwnShip(m_records[index].m_id) || !m_records[index].m_ship
                            || m_records[index].m_ship->m_ship.m_shipClass != SHIP_CLASS_BOAT)
                        {
                            orderArg = (int)*commandArg;
                            m_records[index].m_order = cmd;
                            m_records[index].m_orderArg = orderArg;
                            m_records[index].m_flags &= ~6;
                            if (m_records[index].m_id != m_currentId)
                            {
                                m_api->Send_Message(MSG_PLANE_SHIP_ORDER, id, m_id, "ll", cmd, orderArg);
                            }
                            if (orderArg != m_currentId)
                            {
                                PLANE_ENTITY *entity = (PLANE_ENTITY *)m_api->GetEntity(orderArg);
                                PLAYER *targetShip = entity ? entity->m_owner : 0;
                                if (targetShip && m_currentShip
                                    && targetShip->m_profile.m_nation != m_currentShip->m_profile.m_nation)
                                {
                                    for (k = 0; k < m_count; ++k)
                                    {
                                        if (orderArg == m_records[k].m_id)
                                        {
                                            if (k >= 0 && IsHostile(m_currentId, orderArg))
                                            {
                                                SetShipOrder(orderArg, SHIP_ORDER_ATTACK, (dword *)&m_currentId);
                                            }
                                            break;
                                        }
                                    }
                                    for (k = 0; k < m_count; ++k)
                                    {
                                        if (!IsHostile(orderArg, m_records[k].m_id))
                                        {
                                            if (m_records[k].m_orderArg == orderArg && m_records[k].m_issued == 0
                                                && m_records[k].m_extCmd)
                                            {
                                                m_records[k].m_issued = 1;
                                                SetShipOrder(m_records[k].m_id, SHIP_ORDER_ATTACK, (dword *)&id);
                                            }
                                            m_records[k].m_flags &= ~2;
                                        }
                                    }
                                }
                            }
                            return;
                        }
                        break;
                    case SHIP_ORDER_ESCORT:
                    case SHIP_ORDER_FOLLOW:
                    case SHIP_ORDER_PATROL:
                    case SHIP_ORDER_REGROUP:
                    case SHIP_ORDER_INTERCEPT:
                        if (IsOwnShip(m_records[index].m_id) || !m_records[index].m_ship
                            || m_records[index].m_ship->m_ship.m_shipClass != SHIP_CLASS_BOAT)
                        {
                            m_records[index].m_order = cmd;
                            m_records[index].m_orderArg = (int)*commandArg;
                            m_api->Send_Message(MSG_PLANE_SHIP_ORDER, id, m_id, "ll", cmd, *commandArg);
                            return;
                        }
                        break;
                    case SHIP_ORDER_MOVE_TO_POINT:
                        m_records[index].m_order = cmd;
                        memcpy(m_records[index].m_payload, &commandArg[1], sizeof(m_records[index].m_payload));
                        m_api->Send_Message(MSG_PLANE_SHIP_ORDER, id, m_id, "ls", cmd,
                                            sizeof(m_records[index].m_payload), m_records[index].m_payload);
                        return;
                    default:
                        break;
                }
            }
            break;
        }
    }
}

float PLANE::GetFleetRatio()
{
    int i;
    float sumOwn = 0.0f;
    float sumAll = 0.0f;
    for (i = 0; i < m_count; ++i)
    {
        PLANE_RECORD &record = m_records[i];
        PLANE_ENTITY *entity = (PLANE_ENTITY *)m_api->GetEntity(record.m_id);
        if (!entity)
            continue;
        PLAYER *ship = entity->m_owner;
        if (!ship)
            continue;
        if (IsHostile(m_currentId, record.m_id))
            sumAll += (float)ship->m_ship.m_hullCur;
        if (ship == m_currentShip || IsOwnShip(record.m_id))
            sumOwn += (float)ship->m_ship.m_hullCur;
    }
    return sumOwn / (sumAll + 1.0f);
}

int PLANE::UpdateTactics()
{
    int i, j, side;
    int result = (int)m_currentShip;
    if (result)
    {
        m_hostileTargetCursor = -1;
        float ratio = GetFleetRatio();
        switch (m_command.m_state)
        {
            case PLANE_COMMAND_STATE_NONE:
            case MAP_MESSAGE_FLEET_ON_HORIZON:
            case MAP_MESSAGE_MERCHANT:
            case MAP_MESSAGE_ISLAND_INFO:
                for (i = 0; i < m_count; ++i)
                {
                    PLANE_ENTITY *entity = (PLANE_ENTITY *)m_api->GetEntity(m_records[i].m_id);
                    if (!entity)
                        continue;
                    PLAYER *ship = entity->m_owner;
                    if (!ship)
                        continue;
                    if (ship->m_profile.m_isPlayer == PLAYER_KIND_AI
                        && (!IsHostile(m_currentId, m_records[i].m_id) || m_command.m_state == MAP_MESSAGE_MERCHANT))
                    {
                        m_records[i].m_flags |= 2;
                    }
                }
                break;
            case MAP_MESSAGE_ATTACKED_BY_SHIPS:
            case MAP_MESSAGE_ATTACKED_BY_PIRATES:
                for (i = 0; i < m_count; ++i)
                {
                    PLANE_ENTITY *entity = (PLANE_ENTITY *)m_api->GetEntity(m_records[i].m_id);
                    if (!entity)
                        continue;
                    PLAYER *ship = entity->m_owner;
                    if (!ship)
                        continue;
                    if (ship->m_profile.m_nation == m_command.m_nationA
                        && ship->m_ship.m_crewCur > m_currentShip->m_ship.m_crewCur)
                    {
                        for (j = 0; j < m_count; ++j)
                        {
                            if (m_records[j].m_id == m_records[i].m_id)
                                continue;
                            PLANE_ENTITY *otherEntity = (PLANE_ENTITY *)m_api->GetEntity(m_records[j].m_id);
                            if (!otherEntity)
                                continue;
                            PLAYER *otherShip = otherEntity->m_owner;
                            if (!otherShip)
                                continue;
                            if (otherShip->m_profile.m_nation == m_command.m_nationA
                                && otherShip->m_ship.m_shipClass != SHIP_CLASS_BOAT)
                            {
                                SetShipOrder(m_records[i].m_id, SHIP_ORDER_INTERCEPT, (dword *)&m_currentId);
                                break;
                            }
                        }
                        break;
                    }
                }
                break;
            default:
                break;
        }
        if (m_command.m_state == MAP_MESSAGE_WAR)
        {
            for (i = 0; i < m_count; ++i)
            {
                if (m_records[i].m_id != m_currentId && !IsOwnShip(m_records[i].m_id))
                {
                    m_records[i].m_flags = 0;
                    m_records[i].m_extCmd = -1;
                    ChooseShipOrder(i);
                }
            }
        }
        else
        {
            int limit = (int)m_currentShip->m_profile.m_reputation;
            for (i = 0; i < m_count; ++i)
            {
                if (m_records[i].m_id != m_currentId && !IsOwnShip(m_records[i].m_id))
                {
                    PLANE_ENTITY *entity = (PLANE_ENTITY *)m_api->GetEntity(m_records[i].m_id);
                    if (!entity)
                        continue;
                    PLAYER *ship = entity->m_owner;
                    if (!ship)
                        continue;
                    side = m_sideFlags[ship->m_profile.m_nation];
                    if (m_command.m_state != MAP_MESSAGE_MERCHANT)
                    {
                        switch (side)
                        {
                            case MARQUE_NEUTRAL:
                                if (side == MARQUE_NEUTRAL && ratio < 0.9f && limit < -5)
                                    SetShipOrder(m_records[i].m_id, SHIP_ORDER_ATTACK, (dword *)&m_currentId);
                                break;
                            case MARQUE_LOYAL:
                                continue;
                        }
                    }
                }
            }
        }
        for (i = 0; i < m_count; ++i)
        {
            if (IsHostile(m_currentId, m_records[i].m_id))
            {
                if (!(m_records[i].m_flags & 2))
                    ChooseShipOrder(i);
            }
            else if (m_records[i].m_id != m_currentId)
            {
                m_records[i].m_extCmd = SHIP_ORDER_REGROUP;
                m_records[i].m_extArg = m_currentId;
            }
        }
        m_active = 0;
        result = ProcessEngagements();
    }
    return result;
}

long PLANE::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)pData;
    MESSAGE_HEAD head = cursor->head;
    int messageType = (int)head.type;
    int i;
    int targetId;
    PLANE_ENTITY *entity;
    switch (messageType)
    {
        case MSG_PLANE_SHIP_ORDER:
        {
            const int &commandArg = (int)cursor->payload.word.firstWord;
            SetShipOrder(head.source, commandArg, &cursor->payload.word.secondWord);
            ProcessEngagements();
            return 1;
        }
        case MSG_PLANE_COMMAND:
        {
            const int &commandArg = (int)cursor->payload.word.firstWord;
            HandleCommand2000(head.source, commandArg, &cursor->payload.word.secondWord);
            return 1;
        }
        case MSG_NAVIGATOR_UPDATE_COMBAT:
            m_active = 1;
            break;
        case MSG_PLANE_SET_CURRENT_SHIP:
            m_currentId = (int)cursor->payload.word.firstWord;
            entity = (PLANE_ENTITY *)m_api->GetEntity(cursor->payload.word.firstWord);
            if (entity)
            {
                m_currentShip = entity->m_owner;
                if (m_currentShip)
                    m_sideFlags = m_currentShip->m_pointers.m_pMarqueStates;
            }
            return 1;
        case MSG_PLANE_GET_RECORD:
            targetId = (int)cursor->payload.word.firstWord;
            for (i = 0; i < m_count; ++i)
            {
                if (targetId == m_records[i].m_id)
                    return (dword)&m_records[i];
            }
            return 0;
        case MSG_ENGINE_REFRESH_ENTITY:
            m_mode = 1;
            return 1;
        case MSG_PLANE_SET_COMMAND:
            memcpy(&m_command, &cursor->payload.word.secondWord, sizeof(m_command));
            return 1;
        case MSG_ENGINE_EVENT:
            switch (head.command)
            {
                case ENGINE_EVENT_ENTITY_CREATED:
                {
                    const int &shipId = (int)cursor->payload.word.secondWord;
                    AddShip(shipId);
                    return 1;
                }
                case ENGINE_EVENT_ENTITY_DELETED:
                {
                    targetId = (int)cursor->payload.word.secondWord;
                    if (m_count > 0)
                    {
                        for (i = 0; i < m_count; ++i)
                        {
                            if (targetId == m_records[i].m_id)
                            {
                                int lastIndex = m_count - 1;
                                m_records[i] = m_records[lastIndex];
                                if (i == lastIndex)
                                    m_records[i].m_id = -1;
                                --m_count;
                                ProcessEngagements();
                                return 1;
                            }
                        }
                    }
                    return 1;
                }
                default:
                    return 1;
            }
        default:
            break;
    }
    return 1;
}

int PLANE::AddShip(int id)
{
    int i;
    if (id == (int)m_id)
        return 0;
    PLANE_ENTITY *entity = (PLANE_ENTITY *)m_api->GetEntity((dword)id);
    if (!entity)
        return 0;
    if (m_count >= PLANE_RECORD_COUNT)
        return 0;
    for (i = 0; i < m_count; ++i)
    {
        if (m_records[i].m_id == id)
            return 1;
    }
    memset(&m_records[m_count], 0, sizeof(PLANE_RECORD));
    m_records[m_count].m_id = id;
    m_records[m_count].m_ship = entity->m_owner;
    m_records[m_count].m_orderArg = -1;
    m_records[m_count].m_extArg = -1;
    m_records[m_count].m_timer = 0;
    ++m_count;
    return 1;
}

int PLANE::IsOwnShip(int id)
{
    if (id < 0)
        return 0;
    if (!m_currentShip)
        return 0;
    PLANE_ENTITY *entity = (PLANE_ENTITY *)m_api->GetEntity((dword)id);
    if (!entity)
        return 0;
    PLAYER *ship = entity->m_owner;
    if (!ship)
        return 0;
    PLAYER *currentShip = m_currentShip;
    if (ship == currentShip)
        return 1;
    int index = 1;
    PLAYER **groupPtr = &currentShip->m_children[1];
    while (index < PLAYER_CHILD_CAPACITY)
    {
        if (ship == *groupPtr)
            return 1;
        if (!*groupPtr)
            return 0;
        ++index;
        ++groupPtr;
    }
    return 0;
}

int PLANE::IsHostile(int idA, int idB)
{
    PLAYER *shipA;
    PLAYER *shipB;
    PLANE_ENTITY *entityA;
    PLANE_ENTITY *entityB;
    dword sideA;
    int neutral;
    if (idA <= 0)
        return 0;
    if (idB <= 0)
        return 0;
    entityA = (PLANE_ENTITY *)m_api->GetEntity((dword)idA);
    if (!entityA)
        return 0;
    shipA = entityA->m_owner;
    if (!shipA)
        return 0;
    entityB = (PLANE_ENTITY *)m_api->GetEntity((dword)idB);
    if (!entityB)
        return 0;
    shipB = entityB->m_owner;
    if (!shipB)
        return 0;
    sideA = shipA->m_profile.m_nation;
    neutral = (sideA == NATION_PIRATE || shipB->m_profile.m_nation == NATION_PIRATE);
    if (!neutral && shipB->m_profile.m_nation == sideA)
        return 0;
    if (((byte)shipB->m_state & 2)
        && (neutral || !m_currentShip || sideA != m_currentShip->m_profile.m_nation || !m_sideFlags
            || m_sideFlags[shipB->m_profile.m_nation] == MARQUE_HOSTILE))
    {
        return 1;
    }
    return 0;
}

long PLANE::ProcessMessage(dword, dword, dword)
{
    return 0;
}
