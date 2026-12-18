#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "FANTOMS.h"

char g_zero[] = "0";

int FantomsData::CheckItems()
{
    int count = 0;
    memset(m_items, 0, 0x6200);
    if (!m_idf.Open("RESOURCE\\WORLDS\\items.idf"))
        return 0;
    m_itemCount = 0;
    while (1)
    {
        FANTOMS_ITEM_RECORD * item = &m_items[count];
        const char * value = m_idf.FindField(count, "name");
        if (!value)
            break;
        if (item)
            strcpy(item->name, value);

        value = Field(count, "filename");
        if (value)
            sscanf(value, "%s", item->filename);

        value = Field(count, "description");
        if (value)
            sscanf(value, "%s", item->description);
        ++count;
        ++m_itemCount;
    }
    m_itemCount = count;
    m_idf.Close();
    return count;
}

int FantomsData::CheckSkills()
{
    int count = 0;
    if (!m_idf.Open("RESOURCE\\WORLDS\\skills.idf"))
        return 0;
    m_skillCount = 0;
    while (1)
    {
        FANTOMS_SKILL_RECORD * skill = &m_skills[count];
        const char * value = m_idf.FindField(count, "name");
        if (!value)
            break;
        if (skill)
            strcpy(skill->name, value);

        sscanf(Field(count, "filename"), "%s", skill->filename);
        sscanf(Field(count, "upgrade_per_point"), "%d",
               &skill->upgradePerPoint);
        sscanf(Field(count, "min_value"), "%d", &skill->minValue);
        sscanf(Field(count, "max_value"), "%d", &skill->maxValue);
        sscanf(Field(count, "text"), "%s", skill->text);
        ++count;
        ++m_skillCount;
    }
    m_skillCount = count;
    m_idf.Close();
    return count;
}

int FantomsData::CheckIslands()
{
    int count = 0;
    if (!m_idf.Open("RESOURCE\\WORLDS\\islands_x.idf"))
        return 0;
    m_islandCount = 0;
    while (1)
    {
        FANTOMS_ISLAND_RECORD * island = &m_islands[count];
        const char * value = m_idf.FindField(count, "name");
        if (!value)
            break;
        if (island)
            strcpy(island->name, value);

        value = Field(count, "class");
        if (island)
        {
            if (value)
                strcpy(island->className, value);
            else
                island->className[0] = 0;
        }

        sscanf(Field(count, "map_cell"), "%d", &island->mapCell);
        sscanf(Field(count, "type"), "%d,%d,%d",
               &island->type[0], &island->type[1], &island->type[2]);

        value = Field(count, "trade_name");
        if (island)
        {
            if (value)
                strcpy(island->tradeName, value);
            else
                island->tradeName[0] = 0;
        }

        value = Field(count, "town");
        if (island)
        {
            if (value)
                strcpy(island->town, value);
            else
                island->town[0] = 0;
        }

        sscanf(Field(count, "nation"), "%d", &island->nation);
        if (island->type[0] <= 0)
            island->type[0] = 5;
        if (island->type[1] <= 0)
            island->type[1] = 5;
        ++count;
        ++m_islandCount;
    }
    m_islandCount = count;
    m_idf.Close();
    return count;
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
