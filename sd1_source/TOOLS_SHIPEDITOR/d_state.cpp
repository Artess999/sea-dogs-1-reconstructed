#include <windows.h>
#include <string.h>
#include "TOOLS_SHIPEDITOR.h"

// ---------------------------------------------------------------------------
// Global module state (reference .bss order).
// ---------------------------------------------------------------------------
VAPI *g_widgetApi;
VAPI *g_api;
VAPI *g_extraApi;
SHIP_EDITOR_WORLD_DATA g_world;
PLAYER g_shipEditorState;
char g_goods[128][0x20];
char g_items[128][0x20];
char g_emptyText1[4];
char g_emptyText2[16];

GAME_DATE::GAME_DATE()
{
    memset(&m_unk_34, 0, 0x18);
    memset(m_unk_04, 0, sizeof(m_unk_04));
    memset(m_unk_1C, 0, sizeof(m_unk_1C));

    m_unk_04[0] = 60000;
    m_unk_1C[0] = 0;
    m_unk_1C[1] = 1;
    m_unk_1C[2] = 0;
    m_unk_1C[3] = 1;
    m_unk_1C[4] = 1;
    m_unk_1C[5] = 0;
    m_unk_4C = 1.0f;
    m_unk_04[1] = 60;
    m_unk_04[2] = 24;
    m_unk_04[3] = 31;
    m_unk_04[4] = 12;
    m_unk_04[5] = 0xFFFFFFFF;
    m_unk_50 = 0xFFFFFFFF;
    m_unk_54 = 0;
    m_unk_58 = 0;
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
    m_slotBlock.m_slot = 0xFFFFFFFF;
}

void PLAYER::SetTables(void *goods, void *items)
{
    m_goodsNames = (char *)goods;
    m_itemNames = (char *)items;
}

int PLAYER::GetGoodsCount(const char *name)
{
    if (!m_goodsNames)
        return 0;

    int itemIndex = 0;
    int byteOffset = 0;
    while (byteOffset < 0x1000)
    {
        if (!(m_goodsNames + byteOffset))
            return 0;
        if (_strcmpi(name, m_goodsNames + byteOffset) == 0)
        {
            if (itemIndex >= 0 && itemIndex < 0x80)
                return m_ship.m_goods[itemIndex];
            return 0;
        }
        byteOffset += 0x20;
        ++itemIndex;
    }
    return 0;
}

int PLAYER::AddGoodsCount(const char *name, int delta)
{
    if (!m_goodsNames)
        return 0;

    int itemIndex = 0;
    int byteOffset = 0;
    while (byteOffset < 0x1000)
    {
        if (!(m_goodsNames + byteOffset))
            return 0;
        if (_strcmpi(name, m_goodsNames + byteOffset) == 0)
        {
            if (itemIndex >= 0 && itemIndex < 0x80)
            {
                m_ship.m_goods[itemIndex] += delta;
                if (m_profile.m_items[itemIndex] < 0)
                    m_profile.m_items[itemIndex] = 0;
                return delta;
            }
            return 0;
        }
        byteOffset += 0x20;
        ++itemIndex;
    }
    return 0;
}
