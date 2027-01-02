#include <windows.h>
#include <string.h>
#include "TOOLS_SHIPEDITOR.h"

VAPI *g_widgetApi;
VAPI *g_api;
VAPI *g_extraApi;
SHIP_EDITOR_WORLD_DATA g_world;
PLAYER g_shipEditorState;
char g_goods[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
char g_items[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
char g_emptyText1[SHIPEDITOR_EMPTY_NAME_CAPACITY];
char g_emptyText2[SHIPEDITOR_EMPTY_INFO_CAPACITY];

GAME_DATE::GAME_DATE()
{
    memset(&m_time, 0, sizeof(m_time));
    memset(m_divisors, 0, sizeof(m_divisors));
    memset(m_resets, 0, sizeof(m_resets));

    m_divisors[0] = 60000;
    m_resets[0] = 0;
    m_resets[1] = 1;
    m_resets[2] = 0;
    m_resets[3] = 1;
    m_resets[4] = 1;
    m_resets[5] = 0;
    m_rate = 1.0f;
    m_divisors[1] = 60;
    m_divisors[2] = 24;
    m_divisors[3] = 31;
    m_divisors[4] = 12;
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

void PLAYER::SetTables(void *goods, void *items)
{
    m_goodsNames = (char (*)[PLAYER_GOODS_NAME_CAPACITY])goods;
    m_itemNames = (char (*)[PLAYER_GOODS_NAME_CAPACITY])items;
}

int PLAYER::GetGoodsCount(const char *name)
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
            if (itemIndex >= 0 && itemIndex < PLAYER_GOODS_CAPACITY)
                return m_ship.m_goods[itemIndex];
            return 0;
        }
        ++itemIndex;
    }
    return 0;
}

int PLAYER::AddGoodsCount(const char *name, int delta)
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
            if (itemIndex >= 0 && itemIndex < PLAYER_GOODS_CAPACITY)
            {
                m_ship.m_goods[itemIndex] += delta;
                if (m_ship.m_goods[itemIndex] < 0)
                {
                    m_ship.m_goods[itemIndex] = 0;
                }
                return delta;
            }
            return 0;
        }
        ++itemIndex;
    }
    return 0;
}
