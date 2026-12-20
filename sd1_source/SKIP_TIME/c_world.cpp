#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SKIP_TIME.h"

inline const char *SKIP_TIME_WORLD::GetField(int recordIndex, const char *fieldName)
{
    strcpy(defaultField, g_defaultFieldValue);

    const char *value = m_idf.FindField(recordIndex, fieldName);
    if (!value)
        return defaultField;
    return value;
}

static __inline void SetString(char *destination, const char *source)
{
    if (destination)
    {
        if (source)
            strcpy(destination, source);
        else
            *destination = 0;
    }
}

SKIP_TIME_WORLD::SKIP_TIME_WORLD()
{
    nationCount = 0;
    cannonCount = 0;
    unk_25B24 = 0;
    shipMaxClass = 0;
    shipCount = 0;
    unk_2AB34 = 0;
}

SKIP_TIME_WORLD::~SKIP_TIME_WORLD()
{
}

int SKIP_TIME_WORLD::FindShipIndex(const char *name)
{
    if (!name)
        return -1;
    for (int shipIndex = 0; shipIndex < shipCount; ++shipIndex)
    {
        if (_strcmpi(ships[shipIndex].m_filename, name) == 0)
            return shipIndex;
    }
    return -1;
}

int SKIP_TIME_WORLD::LoadShips()
{
    shipMaxClass = -1;

    if (!m_idf.Open(g_shipsIdfPath))
        return 0;

    shipCount = 0;
    memset(ships, 0, sizeof(ships));

    while (1)
    {
        GAME_EDITOR_SHIP *ship = &ships[shipCount];

        if (!m_idf.FindField(shipCount, g_classKey))
            break;

        sscanf(GetField(shipCount, g_shipClassKey), g_shipClassFormat, &ship->m_class);
        sscanf(GetField(shipCount, g_shipNameKey), g_shipNameFormat, &ship->m_nameId);
        SetString(ship->m_type, m_idf.FindField(shipCount, g_shipTypeKey));
        sscanf(GetField(shipCount, g_shipCapacityKey), g_shipCapacityFormat, &ship->m_capacity);
        sscanf(GetField(shipCount, g_shipMaxCrewKey), g_shipMaxCrewFormat, &ship->m_maxCrew);
        sscanf(GetField(shipCount, g_shipMinCrewKey), g_shipMinCrewFormat, &ship->m_minCrew);
        sscanf(GetField(shipCount, g_shipLengthKey), g_shipLengthFormat, &ship->m_length);
        sscanf(GetField(shipCount, g_shipSpeedRateKey), g_shipSpeedRateFormat, &ship->m_speedRate);
        sscanf(GetField(shipCount, g_shipTurnRateKey), g_shipTurnRateFormat, &ship->m_turnRate);
        sscanf(GetField(shipCount, g_shipHitPointKey), g_shipHitPointFormat, &ship->m_hitPoint);
        sscanf(GetField(shipCount, g_shipDraftKey), g_shipDraftFormat, &ship->m_draft[0], &ship->m_draft[1]);
        sscanf(GetField(shipCount, g_shipDamageMinKey), g_shipDamageMinFormat, &ship->m_damageMin);
        sscanf(GetField(shipCount, g_shipCannonBackKey), g_shipCannonBackFormat, &ship->m_cannonBack[0],
               &ship->m_cannonBack[1], &ship->m_cannonBack[2]);
        sscanf(GetField(shipCount, g_shipCannonForwardKey), g_shipCannonForwardFormat, &ship->m_cannonForward);
        sscanf(GetField(shipCount, g_shipCannonTotalKey), g_shipCannonTotalFormat, &ship->m_cannonTotal);
        sscanf(GetField(shipCount, g_shipBuyPriceKey), g_shipBuyPriceFormat, &ship->m_buyPrice);
        sscanf(GetField(shipCount, g_shipSellPriceKey), g_shipSellPriceFormat, &ship->m_sellPrice);
        sscanf(GetField(shipCount, g_shipWeaponTypeKey), g_shipWeaponTypeFormat, &ship->m_weaponType);
        sscanf(GetField(shipCount, g_shipDeckCannonsKey), g_shipDeckCannonsFormat, &ship->m_deckCannons[0],
               &ship->m_deckCannons[1], &ship->m_deckCannons[2]);
        SetString(ship->m_filename, m_idf.FindField(shipCount, g_shipFilenameKey));

        for (int deckIndex = 0; deckIndex < 3; ++deckIndex)
        {
            if (ship->m_deckCannons[deckIndex])
                ++ship->m_cannonCount;
        }

        if (ship->m_class > shipMaxClass)
            shipMaxClass = ship->m_class;

        ++shipCount;
    }

    m_idf.Close();
    return shipCount;
}

int SKIP_TIME_WORLD::LoadCannons()
{
    if (!m_idf.Open(g_cannonsIdfPath))
        return 0;

    cannonCount = 0;

    while (1)
    {
        GAME_EDITOR_CANNON *cannon = &cannons[cannonCount];

        const char *name = m_idf.FindField(cannonCount, g_cannonNameKey);
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(cannonCount, g_cannonFilenameLookupKey));
        sscanf(GetField(cannonCount, g_cannonFireRangeKey), g_cannonFireRangeFormat, &cannon->m_fireRange);
        sscanf(GetField(cannonCount, g_cannonDamageKey), g_cannonDamageFormat, &cannon->m_damage);
        sscanf(GetField(cannonCount, g_cannonReloadTimeKey), g_cannonReloadTimeFormat, &cannon->m_reloadTime);
        sscanf(GetField(cannonCount, g_cannonWeightKey), g_cannonWeightFormat, &cannon->m_weight);
        sscanf(GetField(cannonCount, g_cannonPriceKey), g_cannonPriceFormat, &cannon->m_price);
        sscanf(GetField(cannonCount, g_cannonParamsKey), g_cannonParamsFormat, &cannon->m_params[0],
               &cannon->m_params[1], &cannon->m_params[2], &cannon->m_params[3], &cannon->m_params[4]);
        SetString(cannon->m_filename, m_idf.FindField(cannonCount, g_cannonFilenameKey));
        ++cannonCount;
    }

    m_idf.Close();
    return cannonCount;
}

int SKIP_TIME_WORLD::LoadNations()
{
    if (!m_idf.Open(g_nationsIdfPath))
        return 0;

    nationCount = 0;

    while (1)
    {
        GAME_EDITOR_NATION *nation = &nations[nationCount];
        const char *name = m_idf.FindField(nationCount, g_nationNameKey);
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename, m_idf.FindField(nationCount, g_nationFilenameKey));
        SetString(nation->m_text, m_idf.FindField(nationCount, g_nationTextKey));
        SetString(nation->m_music, m_idf.FindField(nationCount, g_nationMusicKey));
        ++nationCount;
    }

    m_idf.Close();
    return nationCount;
}

int SKIP_TIME_WORLD::LoadOfficers()
{
    if (!m_idf.Open(g_officersIdfPath))
        return 0;

    officerCount = 0;

    while (1)
    {
        GAME_EDITOR_OFFICER *officer = &officers[officerCount];

        memset(officer, 0, sizeof(GAME_EDITOR_OFFICER));

        const char *name = m_idf.FindField(officerCount, g_officerNameKey);
        if (!name)
            break;

        SetString(officer->m_name, name);
        sscanf(GetField(officerCount, g_officerClassKey), g_officerClassFormat, &officer->m_class);
        sscanf(GetField(officerCount, g_officerShipClassKey), g_officerShipClassFormat, &officer->m_shipClass);
        sscanf(GetField(officerCount, g_officerGradationKey), g_officerGradationFormat, &officer->m_gradation);
        sscanf(GetField(officerCount, g_officerMinKey), g_officerMinFormat, &officer->m_min);
        sscanf(GetField(officerCount, g_officerMaxKey), g_officerMaxFormat, &officer->m_max);
        sscanf(GetField(officerCount, g_officerSalaryKey), g_officerSalaryFormat, &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(officerCount, g_officerTextKey));
        SetString(officer->m_noExitsText, m_idf.FindField(officerCount, g_officerNoExitsTextKey));
        sscanf(GetField(officerCount, g_officerFilenameKey), g_officerFilenameFormat, officer->m_filename);
        ++officerCount;
    }

    m_idf.Close();
    return officerCount;
}

int SKIP_TIME_WORLD::LoadItems()
{
    int recordIndex = 0;
    memset(items, 0, sizeof(items));

    if (!m_idf.Open(g_itemsIdfPath))
        return 0;

    itemCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(recordIndex, g_itemNameKey);
        if (!name)
            break;

        GAME_EDITOR_ITEM *item = &items[recordIndex];
        SetString(item->m_name, name);

        const char *filename = GetField(recordIndex, g_itemFilenameKey);
        if (filename)
            sscanf(filename, g_itemFilenameFormat, item->m_filename);

        const char *description = GetField(recordIndex, g_itemDescriptionKey);
        if (description)
            sscanf(description, g_itemDescriptionFormat, item->m_description);

        ++recordIndex;
        ++itemCount;
    }

    itemCount = recordIndex;
    m_idf.Close();
    return recordIndex;
}

int SKIP_TIME_WORLD::LoadSkills()
{
    int recordIndex = 0;

    if (!m_idf.Open(g_skillsIdfPath))
        return 0;

    skillCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(recordIndex, g_skillNameKey);
        if (!name)
            break;

        GAME_SKILL *skill = &skills[recordIndex];
        SetString(skill->m_name, name);
        sscanf(GetField(recordIndex, g_skillFilenameKey), g_skillFilenameFormat, skill->m_filename);
        sscanf(GetField(recordIndex, g_skillUpgradePerPointKey), g_skillUpgradePerPointFormat,
               &skill->m_upgradePerPoint);
        sscanf(GetField(recordIndex, g_skillMinValueKey), g_skillMinValueFormat, &skill->m_minValue);
        sscanf(GetField(recordIndex, g_skillMaxValueKey), g_skillMaxValueFormat, &skill->m_maxValue);
        sscanf(GetField(recordIndex, g_skillTextKey), g_skillTextFormat, skill->m_text);
        ++recordIndex;
        ++skillCount;
    }

    skillCount = recordIndex;
    m_idf.Close();
    return recordIndex;
}

int SKIP_TIME_WORLD::LoadIslands()
{
    int recordIndex = 0;

    if (!m_idf.Open(g_islandsIdfPath))
        return 0;

    islandCount = 0;

    while (1)
    {
        const char *name = m_idf.FindField(recordIndex, g_islandNameKey);
        if (!name)
            break;

        GAME_EDITOR_ISLAND *island = &islands[recordIndex];
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(recordIndex, g_islandClassKey));
        sscanf(GetField(recordIndex, g_islandMapCellKey), g_islandMapCellFormat, &island->m_mapCell);
        sscanf(GetField(recordIndex, g_islandTypeKey), g_islandTypeFormat, &island->m_type[0], &island->m_type[1],
               &island->m_type[2]);
        SetString(island->m_tradeName, GetField(recordIndex, g_islandTradeNameKey));
        SetString(island->m_town, GetField(recordIndex, g_islandTownKey));
        sscanf(GetField(recordIndex, g_islandNationKey), g_islandNationFormat, &island->m_nation);

        if (island->m_type[0] <= 0)
            island->m_type[0] = 5;
        if (island->m_type[1] <= 0)
            island->m_type[1] = 5;

        ++recordIndex;
        ++islandCount;
    }

    islandCount = recordIndex;
    m_idf.Close();
    return recordIndex;
}

void SKIP_TIME_WORLD::LoadAll()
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
