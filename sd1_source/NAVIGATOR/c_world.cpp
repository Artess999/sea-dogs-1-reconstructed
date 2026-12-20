#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

inline const char *NAVIGATOR_WORLD::GetField(int index, const char *name)
{
    strcpy(m_default, g_defaultFieldValue);
    const char *value = m_idf.GetField(index, name);
    if (!value)
        return m_default;
    return value;
}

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

NAVIGATOR_WORLD::NAVIGATOR_WORLD()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

NAVIGATOR_WORLD::~NAVIGATOR_WORLD()
{
}

int NAVIGATOR_WORLD::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open(g_shipsIdfPath))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (1)
    {
        GAME_SHIP_RECORD *record = &m_ships[m_shipCount];
        if (!m_idf.GetField(m_shipCount, g_fieldShipClassCheck))
            break;
        sscanf(GetField(m_shipCount, g_fieldShipClass), g_formatShipClassInt, &record->shipClass);
        sscanf(GetField(m_shipCount, g_fieldShipName), g_formatShipNameInt, &record->name);
        SetString(record->type, m_idf.GetField(m_shipCount, g_fieldShipType));
        sscanf(GetField(m_shipCount, g_fieldShipCapacity), g_formatShipCapacityInt, &record->capacity);
        sscanf(GetField(m_shipCount, g_fieldShipMaxCrew), g_formatShipMaxCrewInt, &record->maxCrew);
        sscanf(GetField(m_shipCount, g_fieldShipMinCrew), g_formatShipMinCrewInt, &record->minCrew);
        sscanf(GetField(m_shipCount, g_fieldShipLength), g_formatShipLengthInt, &record->length);
        sscanf(GetField(m_shipCount, g_fieldShipSpeedRate), g_formatSpeedRate, &record->speedRate);
        sscanf(GetField(m_shipCount, g_fieldShipTurnRate), g_formatTurnRate, &record->turnRate);
        sscanf(GetField(m_shipCount, g_fieldShipHitPoint), g_formatShipHitPointInt, &record->hitPoint);
        sscanf(GetField(m_shipCount, g_fieldShipDraft), g_formatShipDraftPair, &record->draft[0], &record->draft[1]);
        sscanf(GetField(m_shipCount, g_fieldShipDamageMin), g_formatShipDamageMinInt, &record->damageMin);
        sscanf(GetField(m_shipCount, g_fieldShipCannonBack), g_formatShipCannonBackTriple, &record->cannonBack[0],
               &record->cannonBack[1], &record->cannonBack[2]);
        sscanf(GetField(m_shipCount, g_fieldShipCannonForward), g_formatShipCannonForwardInt, &record->cannonForward);
        sscanf(GetField(m_shipCount, g_fieldShipCannonsTotal), g_formatShipCannonsTotalInt, &record->cannonsTotal);
        sscanf(GetField(m_shipCount, g_fieldShipBuyPrice), g_formatShipBuyPriceInt, &record->buyPrice);
        sscanf(GetField(m_shipCount, g_fieldShipSellPrice), g_formatShipSellPriceInt, &record->sellPrice);
        sscanf(GetField(m_shipCount, g_fieldShipWeaponType), g_formatShipWeaponTypeInt, &record->weaponType);
        sscanf(GetField(m_shipCount, g_fieldShipDeckCannons), g_formatShipDeckCannonsTriple, &record->deckCannons[0],
               &record->deckCannons[1], &record->deckCannons[2]);
        SetString(record->filename, m_idf.GetField(m_shipCount, g_fieldShipFilename));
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

int NAVIGATOR_WORLD::LoadCannons()
{
    if (!m_idf.Open(g_cannonsIdfPath))
        return 0;
    m_cannonCount = 0;
    while (1)
    {
        GAME_CANNON_RECORD *record = &m_cannons[m_cannonCount];
        const char *name = m_idf.GetField(m_cannonCount, g_fieldCannonNameCheck);
        if (!name)
            break;
        SetString(record->name, name);
        SetString(record->filename, GetField(m_cannonCount, g_fieldCannonFilename));
        sscanf(GetField(m_cannonCount, g_fieldCannonFireRange), g_formatCannonFireRangeInt, &record->fireRange);
        sscanf(GetField(m_cannonCount, g_fieldCannonDamage), g_formatCannonDamage, &record->damage);
        sscanf(GetField(m_cannonCount, g_fieldCannonReloadTime), g_formatCannonReloadTimeInt, &record->reloadTime);
        sscanf(GetField(m_cannonCount, g_fieldCannonWeight), g_formatCannonWeightInt, &record->weight);
        sscanf(GetField(m_cannonCount, g_fieldCannonPrice), g_formatCannonPriceInt, &record->price);
        sscanf(GetField(m_cannonCount, g_fieldCannonParams), g_formatCannonParamsFiveInts, &record->params[0],
               &record->params[1], &record->params[2], &record->params[3], &record->params[4]);
        SetString(record->filename, m_idf.GetField(m_cannonCount, g_fieldCannonFilenameRaw));
        ++m_cannonCount;
    }
    m_idf.Close();
    return m_cannonCount;
}

int NAVIGATOR_WORLD::LoadNations()
{
    if (!m_idf.Open(g_nationsIdfPath))
        return 0;
    m_nationCount = 0;
    while (1)
    {
        GAME_NATION_RECORD *record = &m_nations[m_nationCount];
        const char *name = m_idf.GetField(m_nationCount, g_fieldNationName);
        if (!name || !strlen(name))
            break;
        SetString(record->name, name);
        SetString(record->filename, m_idf.GetField(m_nationCount, g_fieldNationFilename));
        SetString(record->text, m_idf.GetField(m_nationCount, g_fieldNationText));
        SetString(record->music, m_idf.GetField(m_nationCount, g_fieldNationMusic));
        ++m_nationCount;
    }
    m_idf.Close();
    return m_nationCount;
}

int NAVIGATOR_WORLD::LoadOfficers()
{
    if (!m_idf.Open(g_officersIdfPath))
        return 0;
    m_officerCount = 0;
    while (1)
    {
        GAME_OFFICER_RECORD *record = &m_officers[m_officerCount];
        memset(record, 0, sizeof(*record));
        const char *name = m_idf.GetField(m_officerCount, g_fieldOfficerName);
        if (!name)
            break;
        SetString(record->name, name);
        sscanf(GetField(m_officerCount, g_fieldOfficerClass), g_formatOfficerClassInt, &record->officerClass);
        sscanf(GetField(m_officerCount, g_fieldOfficerShipClass), g_formatOfficerShipClassInt, &record->shipClass);
        sscanf(GetField(m_officerCount, g_fieldOfficerGradation), g_formatOfficerGradationInt, &record->gradation);
        sscanf(GetField(m_officerCount, g_fieldOfficerMin), g_formatOfficerMinValueInt, &record->minValue);
        sscanf(GetField(m_officerCount, g_fieldOfficerMax), g_formatOfficerMaxValueInt, &record->maxValue);
        sscanf(GetField(m_officerCount, g_fieldOfficerSalary), g_formatOfficerSalaryInt, &record->salary);
        SetString(record->text, m_idf.GetField(m_officerCount, g_fieldOfficerText));
        SetString(record->noExitsText, m_idf.GetField(m_officerCount, g_fieldOfficerNoExitsText));
        sscanf(GetField(m_officerCount, g_fieldOfficerFilename), g_formatOfficerFilenameString, record->filename);
        ++m_officerCount;
    }
    m_idf.Close();
    return m_officerCount;
}

int NAVIGATOR_WORLD::LoadItems()
{
    int index = 0;
    memset(m_items, 0, sizeof(m_items));
    if (!m_idf.Open(g_itemsIdfPath))
        return 0;
    m_itemCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, g_fieldItemName);
        if (!name)
            break;
        GAME_ITEM_RECORD *item = &m_items[index];
        SetString(item->name, name);
        const char *filename = GetField(index, g_fieldItemFilename);
        if (filename)
            sscanf(filename, g_formatItemFilenameString, item->filename);
        const char *description = GetField(index, g_fieldItemDescription);
        if (description)
            sscanf(description, g_formatItemDescriptionString, item->description);
        ++index;
        ++m_itemCount;
    }
    m_itemCount = index;
    m_idf.Close();
    return index;
}

int NAVIGATOR_WORLD::LoadSkills()
{
    int index = 0;
    if (!m_idf.Open(g_skillsIdfPath))
        return 0;
    m_skillCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, g_fieldSkillName);
        if (!name)
            break;
        GAME_SKILL_RECORD *skill = &m_skills[index];
        SetString(skill->name, name);
        sscanf(GetField(index, g_fieldSkillFilename), g_formatSkillFilenameString, skill->filename);
        sscanf(GetField(index, g_fieldSkillUpgradePerPoint), g_formatSkillUpgradePerPointInt, &skill->upgradePerPoint);
        sscanf(GetField(index, g_fieldSkillMinValue), g_formatSkillMinValueInt, &skill->minValue);
        sscanf(GetField(index, g_fieldSkillMaxValue), g_formatSkillMaxValueInt, &skill->maxValue);
        sscanf(GetField(index, g_fieldSkillText), g_formatSkillTextString, skill->text);
        ++index;
        ++m_skillCount;
    }
    m_skillCount = index;
    m_idf.Close();
    return index;
}

int NAVIGATOR_WORLD::LoadIslands()
{
    int index = 0;
    if (!m_idf.Open(g_islandsIdfPath))
        return 0;
    m_islandCount = 0;
    while (1)
    {
        const char *name = m_idf.GetField(index, g_fieldIslandName);
        if (!name)
            break;
        GAME_ISLAND_RECORD *island = &m_islands[index];
        SetString(island->name, name);
        SetString(island->className, GetField(index, g_fieldIslandClass));
        sscanf(GetField(index, g_fieldIslandMapCell), g_formatIslandMapCellInt, &island->mapCell);
        sscanf(GetField(index, g_fieldIslandType), g_formatIslandTypesTriple, &island->type[0], &island->type[1],
               &island->type[2]);
        SetString(island->tradeName, GetField(index, g_fieldIslandTradeName));
        SetString(island->town, GetField(index, g_fieldIslandTown));
        sscanf(GetField(index, g_fieldIslandNation), g_formatIslandNationInt, &island->nation);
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

int NAVIGATOR_WORLD::RandomShip(int shipClass, int selectAny)
{
    int indices[128];
    int count = 0;
    if (selectAny)
    {
        for (int i = 0; i < m_shipCount; ++i)
        {
            if (m_ships[i].name & 2)
                indices[count++] = i;
        }
    }
    else
    {
        for (int j = 0; j < m_shipCount; ++j)
        {
            if (m_ships[j].shipClass == shipClass && (m_ships[j].name & 1))
                indices[count++] = j;
        }
    }
    if (count > 0)
        return indices[rand() % count];
    return -1;
}

void NAVIGATOR_WORLD::LoadAll()
{
    if (LoadShips() <= 0)
        OutputDebugStringA(g_errorShipsIdf);
    if (LoadCannons() <= 0)
        OutputDebugStringA(g_errorCannonsIdf);
    if (LoadNations() <= 0)
        OutputDebugStringA(g_errorNationsIdf);
    if (LoadOfficers() <= 0)
        OutputDebugStringA(g_errorOfficersIdf);
    if (LoadItems() <= 0)
        OutputDebugStringA(g_errorItemsIdf);
    if (LoadSkills() <= 0)
        OutputDebugStringA(g_errorSkillsIdf);
    if (LoadIslands() <= 0)
        OutputDebugStringA(g_errorIslandsIdf);
}
