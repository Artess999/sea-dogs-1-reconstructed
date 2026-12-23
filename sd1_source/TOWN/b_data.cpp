#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TOWN.h"

static __inline void SetString(char *dst, const char *src)
{
    if (dst)
    {
        if (src)
            strcpy(dst, src);
        else
            *dst = 0;
    }
}

TWN_DATA::TWN_DATA()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

TWN_DATA::~TWN_DATA()
{
}

int TWN_DATA::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open(g_strResourceWorldsShipsIdf))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (1)
    {
        GAME_SHIP_RECORD *record = &m_ships[m_shipCount];
        if (!m_idf.GetField(m_shipCount, g_strClass))
            break;
        sscanf(GetField(m_shipCount, g_strClass_2), g_strFormatInt, &record->shipClass);
        sscanf(GetField(m_shipCount, g_strName), g_strFormatInt_2, &record->name);
        SetString(record->type, m_idf.GetField(m_shipCount, g_strType));
        sscanf(GetField(m_shipCount, g_strCapacity), g_strFormatInt_3, &record->capacity);
        sscanf(GetField(m_shipCount, g_strMaxcrew), g_strFormatInt_4, &record->maxCrew);
        sscanf(GetField(m_shipCount, g_strMincrew), g_strFormatInt_5, &record->minCrew);
        sscanf(GetField(m_shipCount, g_strLength), g_strFormatInt_6, &record->length);
        sscanf(GetField(m_shipCount, g_strSpeedrate), g_fmtSpeedrate, &record->speedRate);
        sscanf(GetField(m_shipCount, g_strTurnrate), g_fmtTurnrate, &record->turnRate);
        sscanf(GetField(m_shipCount, g_strHitpoint), g_strFormatInt_7, &record->hitPoint);
        sscanf(GetField(m_shipCount, g_strDraft), g_strFormatInt2, &record->draft[0], &record->draft[1]);
        sscanf(GetField(m_shipCount, g_strDamagemin), g_strFormatInt_8, &record->damageMin);
        sscanf(GetField(m_shipCount, g_strCannonback), g_strFormatInt3, &record->cannonBack[0], &record->cannonBack[1],
               &record->cannonBack[2]);
        sscanf(GetField(m_shipCount, g_strCannonforward), g_strFormatInt_9, &record->cannonForward);
        sscanf(GetField(m_shipCount, g_strCannonstotal), g_strFormatInt_10, &record->cannonsTotal);
        sscanf(GetField(m_shipCount, g_strBuyprice), g_strFormatInt_11, &record->buyPrice);
        sscanf(GetField(m_shipCount, g_strSellprice), g_strFormatInt_12, &record->sellPrice);
        sscanf(GetField(m_shipCount, g_strWeaponType), g_strFormatInt_13, &record->weaponType);
        sscanf(GetField(m_shipCount, g_strDeckcannons), g_strFormatInt3_2, &record->deckCannons[0],
               &record->deckCannons[1], &record->deckCannons[2]);
        SetString(record->filename, m_idf.GetField(m_shipCount, g_strFilename));
        for (int i = 0; i < 3; ++i)
        {
            if (record->deckCannons[i])
                ++record->deckCannonCount;
        }
        if (record->shipClass > m_maxShipClass)
            m_maxShipClass = record->shipClass;
        ++m_shipCount;
    }
    m_idf.Close();
    return m_shipCount;
}

int TWN_DATA::LoadCannons()
{
    if (!m_idf.Open(g_strResourceWorldsCannonsIdf))
        return 0;
    m_cannonCount = 0;
    while (1)
    {
        GAME_CANNON_RECORD *record = &m_cannons[m_cannonCount];
        const char *name = m_idf.GetField(m_cannonCount, g_strName_2);
        if (!name)
        {
            m_idf.Close();
            return m_cannonCount;
        }
        SetString(record->name, name);
        SetString(record->filename, GetField(m_cannonCount, g_strFilename_2));
        sscanf(GetField(m_cannonCount, g_strFirerange), g_strFormatInt_14, &record->fireRange);
        sscanf(GetField(m_cannonCount, g_strDamage), g_fmtDamage, &record->damage);
        sscanf(GetField(m_cannonCount, g_strReloadtime), g_strFormatInt_15, &record->reloadTime);
        sscanf(GetField(m_cannonCount, g_strWeight), g_strFormatInt_16, &record->weight);
        sscanf(GetField(m_cannonCount, g_strPrice), g_strFormatInt_17, &record->price);
        sscanf(GetField(m_cannonCount, g_strParams), g_strFormatInt5, &record->params[0], &record->params[1],
               &record->params[2], &record->params[3], &record->params[4]);
        SetString(record->filename, m_idf.GetField(m_cannonCount, g_strFilename_3));
        ++m_cannonCount;
    }
}

int TWN_DATA::LoadNations()
{
    if (!m_idf.Open(g_strResourceWorldsNationsIdf))
        return 0;
    m_nationCount = 0;
    while (1)
    {
        GAME_NATION_RECORD *record = &m_nations[m_nationCount];
        const char *name = m_idf.GetField(m_nationCount, g_strName_3);
        if (!name || !strlen(name))
        {
            m_idf.Close();
            return m_nationCount;
        }
        SetString(record->name, name);
        SetString(record->filename, m_idf.GetField(m_nationCount, g_strFilename_5));
        SetString(record->text, m_idf.GetField(m_nationCount, g_strText));
        SetString(record->music, m_idf.GetField(m_nationCount, g_strMusic));
        ++m_nationCount;
    }
}

int TWN_DATA::LoadOfficers()
{
    if (!m_idf.Open(g_strResourceWorldsOfficerIdf))
        return 0;
    m_officerCount = 0;
    while (1)
    {
        GAME_OFFICER_RECORD *record = &m_officers[m_officerCount];
        memset(record, 0, sizeof(*record));
        const char *name = m_idf.GetField(m_officerCount, g_strName_4);
        if (!name)
            break;
        SetString(record->name, name);
        sscanf(GetField(m_officerCount, g_strClass_5), g_strFormatInt_28, &record->officerClass);
        sscanf(GetField(m_officerCount, g_strShipclass), g_strFormatInt_29, &record->shipClass);
        sscanf(GetField(m_officerCount, g_strGradation), g_strFormatInt_30, &record->gradation);
        sscanf(GetField(m_officerCount, g_strMin), g_strFormatInt_31, &record->minValue);
        sscanf(GetField(m_officerCount, g_strMax), g_strFormatInt_32, &record->maxValue);
        sscanf(GetField(m_officerCount, g_strSalary), g_strFormatInt_33, &record->salary);
        SetString(record->text, m_idf.GetField(m_officerCount, g_strText_2));
        SetString(record->noExitsText, m_idf.GetField(m_officerCount, g_strNoExitsText));
        sscanf(GetField(m_officerCount, g_strFilename_6), g_strFormatStr_2, record->filename);
        ++m_officerCount;
    }
    m_idf.Close();
    return m_officerCount;
}

int TWN_DATA::LoadItems()
{
    int index = 0;
    memset(m_items, 0, sizeof(m_items));
    if (!m_idf.Open(g_strResourceWorldsItemsIdf))
        return 0;
    m_itemCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, g_strName_5);
        if (!name)
            break;
        GAME_ITEM_RECORD *item = &m_items[index];
        SetString(item->name, name);
        const char *filename = GetField(index, g_strFilename_7);
        if (filename)
            sscanf(filename, g_strFormatStr_3, item->filename);
        const char *description = GetField(index, g_strDescription);
        if (description)
            sscanf(description, g_strFormatStr_4, item->description);
        ++index;
        ++m_itemCount;
    }
    m_itemCount = index;
    m_idf.Close();
    return index;
}

int TWN_DATA::LoadSkills()
{
    int index = 0;
    if (!m_idf.Open(g_strResourceWorldsSkillsIdf))
        return 0;
    m_skillCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, g_strName_6);
        if (!name)
            break;
        GAME_SKILL_RECORD *skill = &m_skills[index];
        SetString(skill->name, name);
        sscanf(GetField(index, g_strFilename_8), g_strFormatStr_5, skill->filename);
        sscanf(GetField(index, g_strUpgradePerPoint), g_strFormatInt_34, &skill->upgradePerPoint);
        sscanf(GetField(index, g_strMinValue), g_strFormatInt_35, &skill->minValue);
        sscanf(GetField(index, g_strMaxValue), g_strFormatInt_36, &skill->maxValue);
        sscanf(GetField(index, g_strText_3), g_strFormatStr_6, skill->text);
        ++index;
        ++m_skillCount;
    }
    m_skillCount = index;
    m_idf.Close();
    return index;
}

int TWN_DATA::LoadIslands()
{
    int index = 0;
    if (!m_idf.Open(g_strResourceWorldsIslandsIdf))
        return 0;
    m_islandCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, g_strName_7);
        if (!name)
            break;
        GAME_ISLAND_RECORD *island = &m_islands[index];
        SetString(island->name, name);
        SetString(island->className, GetField(index, g_strClass_6));
        sscanf(GetField(index, g_strMapCell), g_strFormatInt_37, &island->mapCell);
        sscanf(GetField(index, g_strType_2), g_strFormatInt3_3, &island->type[0], &island->type[1], &island->type[2]);
        SetString(island->tradeName, GetField(index, g_strTradeName));
        SetString(island->town, GetField(index, g_strTown));
        sscanf(GetField(index, g_strNation), g_strFormatInt_38, &island->nation);
        if (island->type[0] <= 0)
            island->type[0] = 5;
        if (island->type[1] <= 0)
            island->type[1] = 5;
        ++index;
        ++m_islandCount;
    }
    m_islandCount = index;
    m_idf.Close();
    return index;
}

int TWN_DATA::FindShip(const char *filename)
{
    if (!filename)
        return -1;
    for (int i = 0; i < m_shipCount; ++i)
    {
        if (!_strcmpi(m_ships[i].filename, filename))
            return i;
    }
    return -1;
}

int TWN_DATA::FindIsland(const char *name)
{
    if (!name)
        return -1;
    for (int i = 0; i < m_islandCount; ++i)
    {
        if (!_strcmpi(m_islands[i].name, name))
            return i;
    }
    return -1;
}

void TWN_DATA::CheckAll()
{
    if (LoadShips() <= 0)
        OutputDebugStringA(g_strErrorCheckShipsIdf);
    if (LoadCannons() <= 0)
        OutputDebugStringA(g_strErrorCheckCannonsIdf);
    if (LoadNations() <= 0)
        OutputDebugStringA(g_strErrorCheckNationsIdf);
    if (LoadOfficers() <= 0)
        OutputDebugStringA(g_strErrorCheckOfficersIdf);
    if (LoadItems() <= 0)
        OutputDebugStringA(g_strErrorCheckItemsIdf);
    if (LoadSkills() <= 0)
        OutputDebugStringA(g_strErrorCheckSkillsIdf);
    if (LoadIslands() <= 0)
        OutputDebugStringA(g_strErrorCheckIslandsXIdf);
}

int __fastcall TWN_FindShipIndex(const void *shipObject)
{
    if (!shipObject)
        return -1;
    const TOWN_SHIP_MODEL_REF *ship = reinterpret_cast<const TOWN_SHIP_MODEL_REF *>(shipObject);
    for (int i = 0; i < g_worldData->m_shipCount; ++i)
    {
        if (!_strcmpi(g_worldData->m_ships[i].filename, ship->filename))
            return i;
    }
    return -1;
}
