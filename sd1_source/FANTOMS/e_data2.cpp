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

        FANTOMS_ITEM_RECORD *item = &m_items[itemIndex];
        SetString(item->name, name);

        const char *filename = Field(itemIndex, "filename");
        if (filename)
            sscanf(filename, "%s", item->filename);

        const char *description = Field(itemIndex, "description");
        if (description)
            sscanf(description, "%s", item->description);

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

        GAME_SKILL_RECORD *skill = &m_skills[skillIndex];
        SetString(skill->name, name);
        sscanf(Field(skillIndex, "filename"), "%s", skill->filename);
        sscanf(Field(skillIndex, "upgrade_per_point"), "%d", &skill->upgradePerPoint);
        sscanf(Field(skillIndex, "min_value"), "%d", &skill->minValue);
        sscanf(Field(skillIndex, "max_value"), "%d", &skill->maxValue);
        sscanf(Field(skillIndex, "text"), "%s", skill->text);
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
        FANTOMS_ISLAND_RECORD *island = &m_islands[islandIndex];
        const char *name = m_idf.FindField(islandIndex, "name");
        if (!name)
            break;

        SetString(island->name, name);
        SetString(island->className, Field(islandIndex, "class"));
        sscanf(Field(islandIndex, "map_cell"), "%d", &island->mapCell);
        sscanf(Field(islandIndex, "type"), "%d,%d,%d", &island->type[0], &island->type[1], &island->type[2]);
        SetString(island->tradeName, Field(islandIndex, "trade_name"));
        SetString(island->town, Field(islandIndex, "town"));
        sscanf(Field(islandIndex, "nation"), "%d", &island->nation);
        if (island->type[0] <= 0)
            island->type[0] = 5;
        if (island->type[1] <= 0)
            island->type[1] = 5;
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
