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
SHIP_EDITOR_STATE g_shipEditorState;
char g_goods[128][0x20];
char g_items[128][0x20];
char g_emptyText1[4];
char g_emptyText2[16];

SHIP_EDITOR_TIME::SHIP_EDITOR_TIME()
{
    memset(unk_34, 0, sizeof(unk_34));
    memset(m_timeUnits, 0, sizeof(m_timeUnits));
    memset(unk_1C, 0, sizeof(unk_1C));

    m_timeUnits[0] = 60000;
    unk_1C[0] = 0;
    unk_1C[1] = 1;
    unk_1C[2] = 0;
    unk_1C[3] = 1;
    unk_1C[4] = 1;
    unk_1C[5] = 0;
    unk_4C = 1.0f;
    m_timeUnits[1] = 60;
    m_timeUnits[2] = 24;
    m_timeUnits[3] = 31;
    m_timeUnits[4] = 12;
    m_timeUnits[5] = 0xFFFFFFFF;
    unk_50 = 0xFFFFFFFF;
    unk_54 = 0;
    unk_58 = 0;
}

SHIP_EDITOR_STATE::SHIP_EDITOR_STATE()
{
    memset(&m_body, 0, sizeof(m_body));
    memset(&m_state, 0, sizeof(m_state));
    memset(&m_skills, 0, sizeof(m_skills));
    memset(unk_7EC, 0, sizeof(unk_7EC));
    memset(unk_83C, 0, sizeof(unk_83C));
    m_goodsTable = 0;
    m_itemsTable = 0;
    memset(m_links, 0, sizeof(m_links));
    memset(unk_8C, 0, sizeof(unk_8C));
    unk_128 = 0;
    unk_88 = 0;
    memset(&m_tail, 0, sizeof(m_tail));
    unk_84 = 3000;
    m_body.m_playerSkill = 1;
    m_tail.unk_A3C = 0xFFFFFFFF;
}

void SHIP_EDITOR_STATE::SetTables(void *goods, void *items)
{
    m_goodsTable = (char *)goods;
    m_itemsTable = (char *)items;
}

int SHIP_EDITOR_STATE::GetGoodsCount(const char *name)
{
    if (!m_goodsTable)
        return 0;

    int itemIndex = 0;
    int byteOffset = 0;
    while (byteOffset < 0x1000)
    {
        if (!(m_goodsTable + byteOffset))
            return 0;
        if (_strcmpi(name, m_goodsTable + byteOffset) == 0)
        {
            if (itemIndex >= 0 && itemIndex < 0x80)
                return m_state.m_itemCounts[itemIndex];
            return 0;
        }
        byteOffset += 0x20;
        ++itemIndex;
    }
    return 0;
}

int SHIP_EDITOR_STATE::AddGoodsCount(const char *name, int delta)
{
    if (!m_goodsTable)
        return 0;

    int itemIndex = 0;
    int byteOffset = 0;
    while (byteOffset < 0x1000)
    {
        if (!(m_goodsTable + byteOffset))
            return 0;
        if (_strcmpi(name, m_goodsTable + byteOffset) == 0)
        {
            if (itemIndex >= 0 && itemIndex < 0x80)
            {
                m_state.m_itemCounts[itemIndex] += delta;
                if (m_body.m_itemCounts[itemIndex] < 0)
                    m_body.m_itemCounts[itemIndex] = 0;
                return delta;
            }
            return 0;
        }
        byteOffset += 0x20;
        ++itemIndex;
    }
    return 0;
}
