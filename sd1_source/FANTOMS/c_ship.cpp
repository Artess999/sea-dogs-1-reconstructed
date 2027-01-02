#include <windows.h>
#include <string.h>
#include "FANTOMS.h"

GAME_DATE::GAME_DATE()
{
    memset(&m_time, 0, sizeof(m_time));
    memset(m_divisors, 0, sizeof(m_divisors));
    memset(m_resets, 0, sizeof(m_resets));
    m_divisors[0] = 60000;
    m_rate = 1.0f;
    m_divisors[1] = 60;
    m_divisors[2] = 24;
    m_divisors[3] = 31;
    m_divisors[4] = 12;
    m_resets[0] = 0;
    m_resets[1] = 1;
    m_resets[2] = 0;
    m_resets[3] = 1;
    m_resets[4] = 1;
    m_resets[5] = 0;
    m_divisors[5] = -1;
    m_watchUnit = -1;
    m_rolloverFlag = 0;
    m_waitForSavedDate = 0;
}

PLAYER::PLAYER()
{
    memset(&m_profile, 0, sizeof(m_profile));
    memset(&m_ship, 0, sizeof(m_ship));
    memset(&m_shipSkills, 0, sizeof(m_shipSkills));
    memset(&m_rig, 0, sizeof(m_rig));
    memset(&m_block, 0, sizeof(m_block));
    m_goodsNames = 0;
    m_itemNames = 0;
    memset(m_children, 0, sizeof(m_children));
    memset(&m_pointers, 0, sizeof(m_pointers));
    m_parent = 0;
    m_levelUpPending = 0;
    memset(&m_slotBlock, 0, sizeof(m_slotBlock));
    m_nextRank = 3000;
    m_profile.m_rankNum = 1;
    m_slotBlock.m_slot = -1;
}

char (*PLAYER::SetTables(char (*goodsTable)[PLAYER_GOODS_NAME_CAPACITY],
                         char (*specialTable)[PLAYER_GOODS_NAME_CAPACITY])) [PLAYER_GOODS_NAME_CAPACITY]
{
    m_goodsNames = goodsTable;
    m_itemNames = specialTable;
    return goodsTable;
}

BOOL PLAYER::SetName(const char *name)
{
    if (!name)
        return 0;
    int nameLength = (int)strlen(name);
    if (nameLength >= PLAYER_PROFILE_NAME_CAPACITY)
        return 0;
    memset(m_profile.m_name, 0, sizeof(m_profile.m_name));
    memcpy(m_profile.m_name, name, nameLength);
    return 1;
}

int PLAYER::AddGood(const char *name, int goodsCount)
{
    if (m_goodsNames)
    {
        int itemIndex = 0;
        while (itemIndex < PLAYER_GOODS_CAPACITY)
        {
            if (!(m_goodsNames[itemIndex]))
                return 0;
            if (_strcmpi(name, m_goodsNames[itemIndex]) == 0)
            {
                if (itemIndex < 0 || itemIndex >= PLAYER_GOODS_CAPACITY)
                    return 0;
                m_ship.m_goods[itemIndex] += goodsCount;
                if (m_profile.m_items[itemIndex] < 0)
                    m_profile.m_items[itemIndex] = 0;
                return goodsCount;
            }
            ++itemIndex;
        }
    }
    return 0;
}

int PLAYER::RemoveGood(const char *name, int goodsCount)
{
    if (!m_goodsNames)
        return 0;
    int itemIndex = 0;
    while (itemIndex < PLAYER_GOODS_CAPACITY)
    {
        if (!(m_goodsNames[itemIndex]))
            return 0;
        if (_strcmpi(name, m_goodsNames[itemIndex]) == 0)
        {
            if (itemIndex < 0 || itemIndex >= PLAYER_GOODS_CAPACITY)
                return 0;
            int available = m_ship.m_goods[itemIndex];
            if (available >= goodsCount)
            {
                m_ship.m_goods[itemIndex] = available - goodsCount;
                return goodsCount;
            }
            m_ship.m_goods[itemIndex] = 0;
            return available;
        }
        ++itemIndex;
    }
    return 0;
}

int PLAYER::AddSpecial(const char *name, int specialCount)
{
    if (!m_itemNames)
        return 0;
    int itemIndex = 0;
    while (itemIndex < PLAYER_ITEM_CAPACITY)
    {
        if (!(m_itemNames[itemIndex]))
            return 0;
        if (_strcmpi(name, m_itemNames[itemIndex]) == 0)
        {
            if (itemIndex < 0 || itemIndex >= PLAYER_ITEM_CAPACITY)
                return 0;
            m_profile.m_items[itemIndex] += specialCount;
            if (m_profile.m_items[itemIndex] < 0)
                m_profile.m_items[itemIndex] = 0;
            return specialCount;
        }
        ++itemIndex;
    }
    return 0;
}

WORLD_DATA::WORLD_DATA()
{
    memset(m_ships, 0, sizeof(m_ships));
    memset(m_cannons, 0, sizeof(m_cannons));
    memset(m_nations, 0, sizeof(m_nations));
    memset(m_islands, 0, sizeof(m_islands));
    memset(m_officers, 0, sizeof(m_officers));
    memset(m_items, 0, sizeof(m_items));
    memset(m_skills, 0, sizeof(m_skills));
    memset(m_scratch, 0, sizeof(m_scratch));
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    m_islandCount = 0;
    m_officerCount = 0;
    m_itemCount = 0;
    m_skillCount = 0;
    unk_2AB34 = 0;
}

WORLD_DATA::~WORLD_DATA()
{
}
