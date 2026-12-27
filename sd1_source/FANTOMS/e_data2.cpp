#include <windows.h>
#include "game_data.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "FANTOMS.h"

char g_defaultFieldValue[] = "0";

static void __fastcall SetString(char *dst, const char *src)
{
    if (dst)
    {
        if (src)
            strcpy(dst, src);
        else
            *dst = 0;
    }
}

int FantomsData::CheckItems()
{
    int itemIndex = 0;
    memset(m_items, 0, 0x6200);

    if (!m_idf.Open("RESOURCE\\WORLDS\\items.idf"))
        return 0;

    m_itemCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(itemIndex, "name");
        if (!name)
            break;

        GAME_ITEM *item = &m_items[itemIndex];
        SetString(item->m_name, name);

        const char *filename = Field(itemIndex, "filename");
        if (filename)
            sscanf(filename, "%s", item->m_filename);

        const char *description = Field(itemIndex, "description");
        if (description)
            sscanf(description, "%s", item->m_description);

        ++itemIndex;
        ++m_itemCount;
    }

    m_itemCount = itemIndex;
    m_idf.Close();
    return itemIndex;
}

int FantomsData::CheckSkills()
{
    int skillIndex = 0;

    if (!m_idf.Open("RESOURCE\\WORLDS\\skills.idf"))
        return 0;

    m_skillCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(skillIndex, "name");
        if (!name)
            break;

        GAME_SKILL *skill = &m_skills[skillIndex];
        SetString(skill->m_name, name);
        sscanf(Field(skillIndex, "filename"), "%s", skill->m_filename);
        sscanf(Field(skillIndex, "upgrade_per_point"), "%d", &skill->m_upgradePerPoint);
        sscanf(Field(skillIndex, "min_value"), "%d", &skill->m_minValue);
        sscanf(Field(skillIndex, "max_value"), "%d", &skill->m_maxValue);
        sscanf(Field(skillIndex, "text"), "%s", skill->m_text);
        ++skillIndex;
        ++m_skillCount;
    }

    m_skillCount = skillIndex;
    m_idf.Close();
    return skillIndex;
}

int FantomsData::CheckIslands()
{
    int islandIndex = 0;

    if (!m_idf.Open("RESOURCE\\WORLDS\\islands_x.idf"))
        return 0;

    m_islandCount = 0;

    while (1)
    {
        GAME_ISLAND *island = &m_islands[islandIndex];
        const char *name = m_idf.FindField(islandIndex, "name");
        if (!name)
            break;

        SetString(island->m_name, name);
        SetString(island->m_class, Field(islandIndex, "class"));
        sscanf(Field(islandIndex, "map_cell"), "%d", &island->m_mapCell);
        sscanf(Field(islandIndex, "type"), "%d,%d,%d", &island->m_type[0], &island->m_type[1], &island->m_type[2]);
        SetString(island->m_tradeName, Field(islandIndex, "trade_name"));
        SetString(island->m_town, Field(islandIndex, "town"));
        sscanf(Field(islandIndex, "nation"), "%d", &island->m_nation);
        if (island->m_type[0] <= 0)
            island->m_type[0] = 5;
        if (island->m_type[1] <= 0)
            island->m_type[1] = 5;
        ++islandIndex;
        ++m_islandCount;
    }

    m_islandCount = islandIndex;
    m_idf.Close();
    return islandIndex;
}

void FantomsData::LoadAll()
{
    if (CheckShips() <= 0)
        OutputDebugStringA("ERROR: Check ships.idf\n");
    if (CheckCannons() <= 0)
        OutputDebugStringA("ERROR: Check cannons.idf\n");
    if (CheckNations() <= 0)
        OutputDebugStringA("ERROR: Check Nations.idf\n");
    if (CheckOfficers() <= 0)
        OutputDebugStringA("ERROR: Check officers.idf\n");
    if (CheckItems() <= 0)
        OutputDebugStringA("ERROR: Check items.idf\n");
    if (CheckSkills() <= 0)
        OutputDebugStringA("ERROR: Check skills.idf\n");
    if (CheckIslands() <= 0)
        OutputDebugStringA("ERROR: Check islands_x.idf\n");
}
