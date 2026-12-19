#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "PLANE.h"

union PLANE_ORDER_DATA
{
    dword d[4];
    struct
    {
        dword code;         // +0x00
        float x;            // +0x04
        dword zero;         // +0x08
        float z;            // +0x0C
    } v;
};

// ---------------------------------------------------------------------------
// PLANE_IDF: Cannons.idf / goods.idf group reader
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Entity factory
// ---------------------------------------------------------------------------

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new PLANE;
}

// ---------------------------------------------------------------------------
// PLANE methods in reference code order
// ---------------------------------------------------------------------------

dword PLANE::Init(void * api)
{
    int i, j;
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_15C_service3 = (SERVICE *)m_api->v59(m_api->v50(), 3);
    if (!m_15C_service3)
        return 0;

    m_160_service2 = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_160_service2)
        return 0;

    m_flags = 0x10;
    m_16C_ship = 0;
    m_api->v62(1, m_04, 0);
    m_api->v64(1, m_04, 1, 15, 4);
    m_api->v64(1, m_04, 2, 15, 4);

    memset(m_records, 0, sizeof(m_records));
    for (i = 0; i < 48; ++i)
    {
        m_records[i].m_order = -1;
        m_records[i].m_id = -1;
        m_records[i].m_ship = 0;
    }

    m_currentId = -1;
    m_cursor34A0 = -1;
    m_168_cursor = -1;
    m_count = 0;
    int count = (int)m_api->v38();
    for (j = 0; j < count; ++j)
    {
        PLANE_GAME_OBJ *obj = (PLANE_GAME_OBJ *)m_api->v39(j);
        if (obj && (obj->m_flags40 & 4))
            AddShip((int)obj->m_id);
    }

    m_active3498 = 0;
    m_164_mode = 0;

    PLANE_IDF goodsFile;
    PLANE_IDF cannonsFile;
    if (cannonsFile.Open("resource\\worlds\\Cannons.idf") &&
        goodsFile.Open("resource\\worlds\\goods.idf"))
    {
        char cannonNames[3][32] =
        {
            "Demi-culverins",
            "Culverins",
            "Demi-cannons"
        };
        for (i = 0; i < 3; ++i)
        {
            m_cannons[i].m_id = -1;
            strcpy(m_cannons[i].m_name, cannonNames[i]);
            int idx = cannonsFile.HashLookup(cannonNames[i]);
            if (idx >= 0)
            {
                char * value = cannonsFile.GetValue(idx, "reload_time");
                if (value)
                    sscanf(value, "%d", &m_cannons[i].m_reloadTime);
                value = cannonsFile.GetValue(idx, "firerange");
                if (value)
                    sscanf(value, "%f", &m_cannons[i].m_fireRange);
                value = cannonsFile.GetValue(idx, "damage");
                if (value)
                    sscanf(value, "%d", &m_cannons[i].m_damage);
                m_cannons[i].m_id = idx;
            }
        }

        char ammoNames[4][32] =
        {
            "Cannonballs",
            "Grapes",
            "Knippels",
            "Bombs"
        };
        for (int k = 0; k < 4; ++k)
        {
            m_ammo[k].m_id = -1;
            strcpy(m_ammo[k].m_name, ammoNames[k]);
            int idx = goodsFile.HashLookup(ammoNames[k]);
            if (idx >= 0)
            {
                char * value = goodsFile.GetValue(idx, "firerange_modificator");
                if (value)
                    sscanf(value, "%f", &m_ammo[k].m_rangeMod);
                value = goodsFile.GetValue(idx, "damage_modificator");
                if (value)
                    sscanf(value, "%f", &m_ammo[k].m_damageMod);
                float speed = m_cannons[0].m_fireRange * m_ammo[k].m_rangeMod;
                float c = (float)cos(-5.8);
                float s = (float)sin(-5.8);
                float cs = s * c;
                float v2 = speed * speed;
                m_ammo[k].m_maxRange =
                    (float)((sqrt(c * c * 0.98f / v2 + cs * cs) + cs) /
                            (9.8f / v2));
                m_ammo[k].m_id = idx;
            }
        }

        for (i = 0; i < 3; ++i)
        {
            for (j = i + 1; j < 4; ++j)
            {
                if (m_ammo[j].m_maxRange > m_ammo[i].m_maxRange)
                {
                    PLANE_AMMO tmp = m_ammo[i];
                    m_ammo[i] = m_ammo[j];
                    m_ammo[j] = tmp;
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
        PLANE_RECORD * rec = m_records;
        do
        {
            if (rec->m_ship && rec->m_ship->m_7C0 == 7 &&
                !IsOwnShip(rec->m_id) && rec->m_timer <= 0)
            {
                PLANE_ORDER_DATA data;
                data.v.code = 12;
                data.v.x = (float)(rand() % 30 - 15);
                data.v.z = (float)(rand() % 30 - 15);
                data.v.zero = 0;
                SetShipOrder(rec->m_id, 4, data.d);
                rec->m_timer = 40000;
            }
            ++index;
            ++rec;
        }
        while (index < m_count);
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
            if (m_records[index].m_orderArg < 0)
            {
                if (m_records[index].m_order != 4)
                    ChooseShipOrder(index);
            }
            else
            {
                for (j = 0; j < m_count; ++j)
                {
                    if (m_records[index].m_orderArg == m_records[j].m_id)
                        break;
                }
                if (j >= m_count)
                {
                    if (m_records[index].m_order != 4)
                        ChooseShipOrder(index);
                }
            }
            if (m_records[index].m_order == 5)
            {
                int id = m_records[index].m_orderArg;
                if (id >= 0)
                {
                    for (j = 0; j < m_count; ++j)
                    {
                        if (id == m_records[j].m_id)
                        {
                            PLANE_ENTITY * a = (PLANE_ENTITY *)m_api->v40(m_records[index].m_id);
                            PLANE_ENTITY * b = (PLANE_ENTITY *)m_api->v40(id);
                            float dist;
                            if (a && b)
                            {
                                float dx = a->m_x - b->m_x;
                                float dz = a->m_z - b->m_z;
                                dist = (float)sqrt(dx * dx + dz * dz);
                            }
                            else
                            {
                                dist = 0.0f;
                            }
                            UpdateAmmoSelection(index, dist);
                            break;
                        }
                    }
                }
            }
            ++index;
        }
        while (index < m_count);
    }
    return 1;
}

void PLANE::UpdateAmmoSelection(int index, float distance)
{
    int i;
    if (m_records[index].m_id != m_currentId)
    {
        PLANE_ENTITY * ent1 = (PLANE_ENTITY *)m_api->v40(m_records[index].m_id);
        PLANE_ENTITY * ent2 = (PLANE_ENTITY *)m_api->v40(m_records[index].m_orderArg);
        PLANE_SHIP * ship1;
        PLANE_SHIP * ship2;
        if (ent1)
            ship1 = ent1->m_ship;
        if (ent2)
            ship2 = ent2->m_ship;
        if (ent1 && ship1 && ent2 && ship2)
        {
            int value = ship1->m_7CC + ship1->m_7DC;
            for (i = 0; i < 4; ++i)
            {
                if (m_ammo[i].m_id >= 0 &&
                    m_ammo[i].m_maxRange + 0.4f >= distance &&
                    ship1->GetSlot(m_ammo[i].m_id) >= value)
                {
                    int ok = 1;
                    if (!_strcmpi(m_ammo[i].m_name, "Grapes") &&
                        ship2->m_530 < 0.2f)
                    {
                        ok = 0;
                    }
                    else if (!_strcmpi(m_ammo[i].m_name, "Knippels") &&
                             ship2->m_7F8 < 0.2f)
                    {
                        ok = 0;
                    }
                    else if (!_strcmpi(m_ammo[i].m_name, "Grapes") &&
                             !_strcmpi(ship1->m_534, "Bombs"))
                    {
                        ok = 0;
                    }
                    if (ship1->m_7D0 <= 0.2f ||
                        ship1->m_7E0 <= 0.2f ||
                        ship1->m_7D8 <= 0.2f)
                    {
                        if (ok)
                            strcpy(ship1->m_534, m_ammo[i].m_name);
                    }
                }
            }
        }
    }
}

float PLANE::GetGroupRatio(int id, int * out1, int * out2)
{
    int sum = 0;
    int i = 0;
    int first = 0;
    int value = 0;
    int result = 0;
    if (m_count <= 0)
        return 0.0f;
    for (i = 0; i < m_count; ++i)
    {
        if (id == m_records[i].m_id)
        {
            if (i >= 0)
            {
                BuildTargeters(m_records[i].m_id, &first);
                int * target = m_records[i].m_targets;
                for (;;)
                {
                    int next = *target;
                    if (next <= 0)
                        break;
                    BuildTargeters(next, &value);
                    sum += value;
                    ++target;
                }
                result = sum;
                if (out1)
                    *out1 = sum;
                if (out2)
                    *out2 = first;
                return (float)result / ((float)first + 1.0f);
            }
            return 0.0f;
        }
    }
    return 0.0f;
}

int PLANE::BuildTargeters(int id, int * out)
{
    int count = 0;
    if (out)
        *out = 0;
    int total = m_count;
    if (total <= 0)
        return 0;
    int index = 0;
    PLANE_RECORD * scan = m_records;
    while (scan->m_id != id)
    {
        ++index;
        ++scan;
        if (index >= total)
            return 0;
    }
    if (index < 0)
        return 0;
    int i = 0;
    PLANE_RECORD * rec = m_records;
    for (;;)
    {
        if (rec->m_id != id && IsHostile(id, rec->m_id) &&
            rec->m_order == 5 && rec->m_orderArg == id)
        {
            m_records[index].m_targets[count] = rec->m_id;
            m_records[index].m_targets[count + 1] = -1;
            if (rec->m_ship && out)
                *out += rec->m_ship->m_51C;
            ++count;
        }
        ++rec;
        if (++i >= m_count)
            break;
    }
    return count;
}

void PLANE::ChooseShipOrder(int index)
{
    if (index < 0 || index > m_count)
        return;
    m_records[index].m_order = -1;
    m_records[index].m_orderArg = -1;
    if (IsHostile(m_currentId, m_records[index].m_id))
    {
        if (!m_records[index].m_extCmd)
            return;
        if (m_records[index].m_flags & 2)
            return;
        int freeCount = 0;
        PLANE_RECORD * rec = m_records;
        for (int i = 0; i < m_count; ++i, ++rec)
        {
            if (!IsHostile(m_currentId, rec->m_id))
                ++freeCount;
        }
        if (freeCount == 0)
            return;
        int tries = 0;
        do
        {
            ++tries;
            ++m_cursor34A0;
            if (m_cursor34A0 >= m_count)
                m_cursor34A0 = 0;
        }
        while (IsHostile(m_records[index].m_id,
                         m_records[m_cursor34A0].m_id) &&
               tries <= m_count);
        if (tries < m_count)
        {
            SetShipOrder(m_records[index].m_id, 5,
                (dword *)&m_records[m_cursor34A0].m_id);
            return;
        }
        return;
    }
    if (m_records[index].m_id == m_currentId)
        return;
    PLANE_ENTITY * ent = (PLANE_ENTITY *)m_api->v40(m_records[index].m_id);
    if (IsOwnShip(m_records[index].m_id))
    {
        SetShipOrder(m_records[index].m_id, 2, (dword *)&m_currentId);
        return;
    }
    if (!ent)
        return;
    int tries = 0;
    do
    {
        ++tries;
        ++m_168_cursor;
        if (m_168_cursor >= m_count)
            m_168_cursor = 0;
    }
    while (!IsHostile(m_records[index].m_id,
                      m_records[m_168_cursor].m_id) &&
           tries <= m_count);
    if (tries < m_count)
    {
        SetShipOrder(m_records[index].m_id, 5,
            (dword *)&m_records[m_168_cursor].m_id);
        return;
    }
    PLANE_ORDER_DATA data;
    data.v.code = 12;
    int rnd = rand() % 320 + 2240;
    data.v.zero = 0;
    float v = (float)rnd;
    data.v.x = v * ent->m_0A4 + ent->m_x;
    data.v.z = v * ent->m_0AC + ent->m_z;
    SetShipOrder(m_records[index].m_id, 4, data.d);
}

void PLANE::AdvanceGroupOrder(int index, int delta)
{
    int i, j;
    int sum = 0;
    int value;
    int total;
    if (!m_records[index].m_ship)
        return;
    GetGroupRatio(m_records[index].m_id, &sum, 0);
    if (sum - delta > -200)
        return;
    int added = 0;
    for (i = 0; i < m_count; ++i)
    {
        if (IsHostile(m_records[index].m_id, m_records[i].m_id))
            continue;
        int target = m_records[i].m_orderArg;
        if (target >= 0)
        {
            int found = 0;
            for (j = 0; j < m_count; ++j)
            {
                if (m_records[j].m_id == target)
                {
                    found = 1;
                    break;
                }
            }
            if (found)
                continue;
        }
        if (index >= 0 && index < m_count)
        {
            int skip = 0;
            int * p = m_records[index].m_targets;
            while (*p > 0)
            {
                if (*p == m_records[i].m_id)
                {
                    skip = 1;
                    break;
                }
                ++p;
            }
            if (skip)
                continue;
        }
        SetShipOrder(m_records[i].m_id, 5,
            (dword *)&m_records[index].m_targets[added]);
        ++added;
        m_records[i].m_issued = 1;
        if (m_records[index].m_targets[added] <= 0)
            added = 0;
        if (m_records[i].m_ship)
            sum += m_records[i].m_ship->m_51C;
        if (sum - delta > -200)
            return;
    }
    for (i = 0; i < m_count; ++i)
    {
        if (IsHostile(m_records[index].m_id, m_records[i].m_id) ||
            m_records[i].m_issued)
            continue;
        if (index >= 0 && index < m_count)
        {
            int skip = 0;
            int * p = m_records[index].m_targets;
            while (*p > 0)
            {
                if (*p == m_records[i].m_id)
                {
                    skip = 1;
                    break;
                }
                ++p;
            }
            if (skip)
                continue;
        }
        GetGroupRatio(m_records[i].m_id, &value, &total);
        if (m_records[i].m_ship)
            value -= m_records[i].m_ship->m_51C;
        if (value <= 0 || value >= total)
        {
            SetShipOrder(m_records[i].m_id, 5,
                (dword *)&m_records[index].m_targets[added]);
            ++added;
            m_records[i].m_issued = 1;
            if (m_records[index].m_targets[added] <= 0)
                added = 0;
            if (m_records[i].m_ship)
                sum += m_records[i].m_ship->m_51C;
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
    for (i = 0; i < m_count; ++i)
    {
        if (m_records[i].m_ship && IsHostile(m_currentId, m_records[i].m_id))
        {
            int value;
            float ratio = GetGroupRatio(m_records[i].m_id, 0, &value);
            if (ratio > 0.0f && ratio < 0.8f)
                AdvanceGroupOrder(i, value);
        }
    }
    return m_count;
}

void PLANE::UpdateFleetOrders()
{
    int total = 0;
    int best = -1;
    int max = 0;
    int countEnemy = 0;
    int countOther = 0;
    int sumOther = 0;
    if (m_count <= 0)
        return;
    int i;
    for (i = 0; i < m_count; ++i)
    {
        if (!m_records[i].m_ship)
            continue;
        if (IsHostile(m_currentId, m_records[i].m_id))
        {
            total += m_records[i].m_ship->m_51C;
            if (total > max)
            {
                best = i;
                max = total;
            }
            ++countEnemy;
        }
        else if (m_records[i].m_ship->m_flagsAC & 2)
        {
            sumOther += m_records[i].m_ship->m_51C;
            ++countOther;
        }
    }
    if (total > 0 &&
        (float)sumOther / (float)total >=
        (float)countEnemy / (float)countOther)
    {
        PLANE_ENTITY * cur = (PLANE_ENTITY *)m_api->v40(m_currentId);
        PLANE_ENTITY * target = (PLANE_ENTITY *)m_api->v40(m_records[best].m_id);
        if (target && cur)
        {
            PLANE_ORDER_DATA data;
            data.v.code = 12;
            data.v.zero = 0;
            data.v.x = (cur->m_x - target->m_x) * -150.0f;
            data.v.z = (cur->m_z - target->m_z) * -150.0f;
            int j;
            for (j = 0; j < m_count; ++j)
            {
                if (IsHostile(m_currentId, m_records[j].m_id) &&
                    m_records[j].m_extCmd)
                {
                    SetShipOrder(m_records[j].m_id, 4, data.d);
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
    for (i = 0; i < m_count; ++i)
    {
        PLANE_RECORD & r = m_records[i];
        PLANE_ENTITY * ent = (PLANE_ENTITY *)m_api->v40(r.m_id);
        if (!ent)
            continue;
        if (ent->m_flags & 2)
            SetShipOrder(r.m_id, 7, &ent->m_data1E0);
        if (ent->m_flags & 8)
            SetShipOrder(r.m_id, 2, &ent->m_data15C);
        dword flags = ent->m_flags;
        if (flags & 0x10)
            r.m_extCmd = 0;
        if (flags & 0x20)
            SetShipOrder(r.m_id, 10, &ent->m_data15C);
        if (ent->m_flags & 4)
            SetShipOrder(r.m_id, 5, &ent->m_data15C);
    }
    return m_count;
}

dword PLANE::Realize(dword delta)
{
    int i;
    if (m_16C_ship)
    {
        m_currentId = (int)m_16C_ship->m_1BC;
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
                PLANE_ENTITY * ent = (PLANE_ENTITY *)m_api->v40(m_records[i].m_id);
                if (ent)
                    m_records[i].m_ship = ent->m_ship;
            }
        }
        if (m_active3498)
        {
            if (m_164_mode == 0)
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

void PLANE::HandleCommand2000(int id, int cmd, dword * arg)
{
    int index;
    for (index = 0; index < m_count; ++index)
    {
        if (id == m_records[index].m_id)
        {
            if (index >= 0 && index < m_count)
            {
                m_records[index].m_extCmd = cmd;
                switch (cmd)
                {
                case 5:
                    m_records[index].m_extArg = (int)*arg;
                    m_records[index].m_flags &= ~6;
                    return;
                case 1:
                case 2:
                case 6:
                case 7:
                    m_records[index].m_extArg = (int)*arg;
                    return;
                }
            }
            break;
        }
    }
}

void PLANE::SetShipOrder(int id, int cmd, dword * arg)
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
                case 5:
                    if (IsOwnShip(m_records[index].m_id) ||
                        !m_records[index].m_ship ||
                        m_records[index].m_ship->m_7C0 != 7)
                    {
                        orderArg = (int)*arg;
                        m_records[index].m_order = cmd;
                        m_records[index].m_orderArg = orderArg;
                        m_records[index].m_flags &= ~6;
                        if (m_records[index].m_id != m_currentId)
                        {
                            m_api->v46(2007, m_records[index].m_id, m_04,
                                       "ll", cmd, orderArg);
                        }
                        if (orderArg != m_currentId)
                        {
                            PLANE_ENTITY * ent = (PLANE_ENTITY *)m_api->v40(orderArg);
                            PLANE_SHIP * targetShip = ent ? ent->m_ship : 0;
                            if (targetShip && m_16C_ship &&
                                targetShip->m_side != m_16C_ship->m_side)
                            {
                                for (k = 0; k < m_count; ++k)
                                {
                                    if (orderArg == m_records[k].m_id)
                                        break;
                                }
                                if (k < m_count)
                                {
                                    if (k >= 0 &&
                                        IsHostile(m_currentId, orderArg))
                                    {
                                        SetShipOrder(orderArg, 5,
                                                     (dword *)&m_currentId);
                                    }
                                }
                                for (k = 0; k < m_count; ++k)
                                {
                                    if (!IsHostile(orderArg,
                                                   m_records[k].m_id))
                                    {
                                        if (m_records[k].m_orderArg ==
                                                orderArg &&
                                            m_records[k].m_issued == 0 &&
                                            m_records[k].m_extCmd)
                                        {
                                            m_records[k].m_issued = 1;
                                            SetShipOrder(m_records[k].m_id, 5,
                                                         (dword *)&id);
                                        }
                                        m_records[k].m_flags &= ~2;
                                    }
                                }
                            }
                        }
                        return;
                    }
                    break;
                case 1:
                case 2:
                case 6:
                case 7:
                case 10:
                    if (IsOwnShip(m_records[index].m_id) ||
                        !m_records[index].m_ship ||
                        m_records[index].m_ship->m_7C0 != 7)
                    {
                        m_records[index].m_order = cmd;
                        m_records[index].m_orderArg = (int)*arg;
                        m_api->v46(2007, m_records[index].m_id, m_04,
                                   "ll", cmd, *arg);
                        return;
                    }
                    break;
                case 4:
                    m_records[index].m_order = cmd;
                    m_records[index].m_payload[0] = arg[1];
                    m_records[index].m_payload[1] = arg[2];
                    m_records[index].m_payload[2] = arg[3];
                    m_api->v46(2007, m_records[index].m_id, m_04, "ls",
                               cmd, 12, m_records[index].m_payload);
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
        PLANE_RECORD & r = m_records[i];
        PLANE_ENTITY * ent = (PLANE_ENTITY *)m_api->v40(r.m_id);
        if (!ent)
            continue;
        PLANE_SHIP * ship = ent->m_ship;
        if (!ship)
            continue;
        if (IsHostile(m_currentId, r.m_id))
            sumAll += (float)ship->m_51C;
        if (ship == m_16C_ship || IsOwnShip(r.m_id))
            sumOwn += (float)ship->m_51C;
    }
    return sumOwn / (sumAll + 1.0f);
}

int PLANE::UpdateTactics()
{
    int i, j;
    if (!m_16C_ship)
        return 0;
    m_cursor34A0 = -1;
    float ratio = GetFleetRatio();
    switch (m_command.m_mode)
    {
    case -1:
    case 0:
    case 1:
    case 8:
        for (i = 0; i < m_count; ++i)
        {
            PLANE_ENTITY * ent = (PLANE_ENTITY *)m_api->v40(m_records[i].m_id);
            if (!ent)
                continue;
            PLANE_SHIP * ship = ent->m_ship;
            if (!ship)
                continue;
            if (ship->m_1C4 == 2 &&
                (!IsHostile(m_currentId, m_records[i].m_id) ||
                 m_command.m_mode == 1))
            {
                m_records[i].m_flags |= 2;
            }
        }
        break;
    case 3:
    case 4:
        for (i = 0; i < m_count; ++i)
        {
            PLANE_ENTITY * ent = (PLANE_ENTITY *)m_api->v40(m_records[i].m_id);
            if (!ent)
                continue;
            PLANE_SHIP * ship = ent->m_ship;
            if (!ship)
                continue;
            if (ship->m_side == m_command.m_target &&
                ship->m_52C > m_16C_ship->m_52C)
            {
                for (j = 0; j < m_count; ++j)
                {
                    if (m_records[j].m_id == m_records[i].m_id)
                        continue;
                    PLANE_ENTITY * ent2 = (PLANE_ENTITY *)m_api->v40(m_records[j].m_id);
                    if (!ent2)
                        continue;
                    PLANE_SHIP * ship2 = ent2->m_ship;
                    if (!ship2)
                        continue;
                    if (ship2->m_side == m_command.m_target &&
                        ship2->m_7C0 != 7)
                    {
                        SetShipOrder(m_records[i].m_id, 10,
                                     (dword *)&m_currentId);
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
    if (m_command.m_mode == 9)
    {
        for (i = 0; i < m_count; ++i)
        {
            if (m_records[i].m_id != m_currentId &&
                !IsOwnShip(m_records[i].m_id))
            {
                m_records[i].m_flags = 0;
                m_records[i].m_extCmd = -1;
                ChooseShipOrder(i);
            }
        }
    }
    else
    {
        int limit = (int)m_16C_ship->m_3D8;
        for (i = 0; i < m_count; ++i)
        {
            if (m_records[i].m_id != m_currentId &&
                !IsOwnShip(m_records[i].m_id))
            {
                PLANE_ENTITY * ent = (PLANE_ENTITY *)m_api->v40(m_records[i].m_id);
                if (!ent)
                    continue;
                PLANE_SHIP * ship = ent->m_ship;
                if (!ship)
                    continue;
                int side = m_170_sideFlags[ship->m_side];
                if (m_command.m_mode != 1 && side == 0 && ratio < 0.9f &&
                    limit < -5)
                {
                    SetShipOrder(m_records[i].m_id, 5,
                                 (dword *)&m_currentId);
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
            m_records[i].m_extCmd = 7;
            m_records[i].m_extArg = m_currentId;
        }
    }
    m_active3498 = 0;
    return ProcessEngagements();
}

dword PLANE::ProcessMessage(MESSAGE * message)
{
    int i;
    if (!message)
        return 0;
    MESSAGE_HEAD head = message->head;
    int type = (int)head.type;
    switch (type)
    {
    case 2007:
        SetShipOrder((int)head.source, (int)message->reserved,
                     &message->argument);
        ProcessEngagements();
        return 1;
    case 2000:
        HandleCommand2000((int)head.source, (int)message->reserved,
                          &message->argument);
        return 1;
    case 2004:
        m_active3498 = 1;
        return 1;
    case 2026:
        m_currentId = (int)message->reserved;
        {
            PLANE_ENTITY * ent = (PLANE_ENTITY *)m_api->v40(message->reserved);
            if (ent)
            {
                m_16C_ship = ent->m_ship;
                if (m_16C_ship)
                    m_170_sideFlags = m_16C_ship->m_sideFlagsPtr;
            }
        }
        return 1;
    case 2300:
        for (i = 0; i < m_count; ++i)
        {
            if (m_records[i].m_id == (int)message->reserved)
                return (dword)&m_records[i];
        }
        return 0;
    case 3026:
        m_164_mode = 1;
        return 1;
    case 516:
        memcpy(&m_command, &message->argument, sizeof(m_command));
        return 1;
    case 21:
        switch (head.command)
        {
        case 1:
            AddShip((int)message->argument);
            return 1;
        case 2:
            {
                for (i = 0; i < m_count; ++i)
                {
                    if ((int)message->argument == m_records[i].m_id)
                    {
                        int last = m_count - 1;
                        m_records[i] = m_records[last];
                        if (i == last)
                            m_records[i].m_id = -1;
                        --m_count;
                        ProcessEngagements();
                        return 1;
                    }
                }
                return 1;
            }
        default:
            return 1;
        }
    default:
        return 1;
    }
}

int PLANE::AddShip(int id)
{
    int i;
    if (id == (int)m_04)
        return 0;
    PLANE_ENTITY * ent = (PLANE_ENTITY *)m_api->v40((dword)id);
    if (!ent)
        return 0;
    if (m_count >= 0x30)
        return 0;
    for (i = 0; i < m_count; ++i)
    {
        if (m_records[i].m_id == id)
            return 1;
    }
    memset(&m_records[m_count], 0, sizeof(PLANE_RECORD));
    m_records[m_count].m_id = id;
    m_records[m_count].m_ship = ent->m_ship;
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
    if (!m_16C_ship)
        return 0;
    PLANE_ENTITY * ent = (PLANE_ENTITY *)m_api->v40((dword)id);
    if (!ent)
        return 0;
    PLANE_SHIP * ship = ent->m_ship;
    if (!ship)
        return 0;
    PLANE_SHIP * cur = m_16C_ship;
    if (ship == cur)
        return 1;
    int index = 1;
    PLANE_SHIP ** group = cur->m_group;
    while (index < 8)
    {
        if (ship == *group)
            return 1;
        if (!*group)
            return 0;
        ++index;
        ++group;
    }
    return 0;
}

int PLANE::IsHostile(int idA, int idB)
{
    PLANE_SHIP * shipA;
    PLANE_SHIP * shipB;
    PLANE_ENTITY * entA;
    PLANE_ENTITY * entB;
    dword sideA;
    int neutral;
    if (idA <= 0)
        return 0;
    if (idB <= 0)
        return 0;
    entA = (PLANE_ENTITY *)m_api->v40((dword)idA);
    if (!entA)
        return 0;
    shipA = entA->m_ship;
    if (!shipA)
        return 0;
    entB = (PLANE_ENTITY *)m_api->v40((dword)idB);
    if (!entB)
        return 0;
    shipB = entB->m_ship;
    if (!shipB)
        return 0;
    sideA = shipA->m_side;
    if (sideA == 1 || shipB->m_side == 1)
    {
        neutral = 1;
    }
    else
    {
        neutral = 0;
        if (shipB->m_side == sideA)
            return 0;
    }
    if ((shipB->m_flagsAC & 2) &&
        (neutral ||
         sideA != m_16C_ship->m_side ||
         !m_170_sideFlags ||
         m_170_sideFlags[shipB->m_side] == 2))
        return 1;
    return 0;
}

dword PLANE::f5(dword a, dword b, dword c)
{
    (void)a;
    (void)b;
    (void)c;
    return 0;
}
