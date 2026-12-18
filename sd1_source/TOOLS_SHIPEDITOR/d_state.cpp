#include <windows.h>
#include <string.h>
#include "TOOLS_SHIPEDITOR.h"

// ---------------------------------------------------------------------------
// Global module state (reference .bss order).
// ---------------------------------------------------------------------------
VAPI * g_widgetApi;
VAPI * g_api;
VAPI * g_extraApi;
SHIP_EDITOR_WORLD g_world;
SHIP_EDITOR_STATE g_shipEditorState;
char g_goods[128][0x20];
char g_items[128][0x20];
char g_emptyText1[4];
char g_emptyText2[16];

SHIP_EDITOR_TIME::SHIP_EDITOR_TIME()
{
    memset(m_34, 0, sizeof(m_34));
    memset(m_04, 0, sizeof(m_04));
    memset(m_1C, 0, sizeof(m_1C));

    m_04[0] = 60000;
    m_1C[0] = 0;
    m_1C[1] = 1;
    m_1C[2] = 0;
    m_1C[3] = 1;
    m_1C[4] = 1;
    m_1C[5] = 0;
    m_4C = 1.0f;
    m_04[1] = 60;
    m_04[2] = 24;
    m_04[3] = 31;
    m_04[4] = 12;
    m_04[5] = (dword)-1;
    m_50 = (dword)-1;
    m_54 = 0;
    m_58 = 0;
}

SHIP_EDITOR_STATE::SHIP_EDITOR_STATE()
{
    memset(&m_body, 0, sizeof(m_body));
    memset(&m_state, 0, sizeof(m_state));
    memset(&m_skills, 0, sizeof(m_skills));
    memset(m_7EC, 0, sizeof(m_7EC));
    memset(m_83C, 0, sizeof(m_83C));
    m_A58 = 0;
    m_A5C = 0;
    memset(m_links, 0, sizeof(m_links));
    memset(m_8C, 0, sizeof(m_8C));
    m_128 = 0;
    m_88 = 0;
    memset(&m_tail, 0, sizeof(m_tail));
    m_84 = 3000;
    m_body.m_1CC = 1;
    m_tail.m_A3C = (dword)-1;
}

void SHIP_EDITOR_STATE::SetTables(void * goods, void * items)
{
    m_A58 = (char *)goods;
    m_A5C = (char *)items;
}

int SHIP_EDITOR_STATE::GetItemCount(const char * name)
{
    if (!m_A58)
        return 0;

    int index = 0;
    int offset = 0;
    while (offset < 0x1000)
    {
        if (!(m_A58 + offset))
            return 0;
        if (_strcmpi(name, m_A58 + offset) == 0)
        {
            if (index >= 0 && index < 0x80)
                return m_state.m_counts[index];
            return 0;
        }
        offset += 0x20;
        ++index;
    }
    return 0;
}

int SHIP_EDITOR_STATE::AddItemCount(const char * name, int delta)
{
    if (!m_A58)
        return 0;

    int index = 0;
    int offset = 0;
    while (offset < 0x1000)
    {
        if (!(m_A58 + offset))
            return 0;
        if (_strcmpi(name, m_A58 + offset) == 0)
        {
            if (index >= 0 && index < 0x80)
            {
                m_state.m_counts[index] += delta;
                if (m_body.m_1D4[index] < 0)
                    m_body.m_1D4[index] = 0;
                return delta;
            }
            return 0;
        }
        offset += 0x20;
        ++index;
    }
    return 0;
}
