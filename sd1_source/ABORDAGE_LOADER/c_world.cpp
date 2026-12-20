#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ABORDAGE_LOADER.h"

// Module strings in reference .data order.
static char g_shipsIdfPath[26] = "RESOURCE\\WORLDS\\ships.idf";
static char g_classKey[6] = "class";
static char g_shipClassFormat[3] = "%d";
static char g_shipClassKey[6] = "class";
static char g_shipNameFormat[3] = "%d";
static char g_shipNameKey[5] = "name";
static char g_shipTypeKey[5] = "type";
static char g_shipCapacityFormat[3] = "%d";
static char g_shipCapacityKey[9] = "capacity";
static char g_shipMaxCrewFormat[3] = "%d";
static char g_shipMaxCrewKey[8] = "maxcrew";
static char g_shipMinCrewFormat[3] = "%d";
static char g_shipMinCrewKey[8] = "mincrew";
static char g_shipLengthFormat[3] = "%d";
static char g_shipLengthKey[7] = "length";
static char g_shipSpeedRateFormat[3] = "%f";
static char g_shipSpeedRateKey[10] = "speedrate";
static char g_shipTurnRateFormat[3] = "%f";
static char g_shipTurnRateKey[9] = "turnrate";
static char g_shipHitPointFormat[3] = "%d";
static char g_shipHitPointKey[9] = "hitpoint";
static char g_shipDraftFormat[6] = "%d,%d";
static char g_shipDraftKey[6] = "draft";
static char g_shipDamageMinFormat[3] = "%d";
static char g_shipDamageMinKey[10] = "damagemin";
static char g_shipCannonBackFormat[9] = "%d,%d,%d";
static char g_shipCannonBackKey[11] = "cannonback";
static char g_shipCannonForwardFormat[3] = "%d";
static char g_shipCannonForwardKey[14] = "cannonforward";
static char g_shipCannonTotalFormat[3] = "%d";
static char g_shipCannonTotalKey[13] = "cannonstotal";
static char g_shipBuyPriceFormat[3] = "%d";
static char g_shipBuyPriceKey[9] = "buyprice";
static char g_shipSellPriceFormat[3] = "%d";
static char g_shipSellPriceKey[10] = "sellprice";
static char g_shipWeaponTypeFormat[3] = "%d";
static char g_shipWeaponTypeKey[12] = "weapon_type";
static char g_shipDeckCannonsFormat[9] = "%d,%d,%d";
static char g_shipDeckCannonsKey[12] = "deckcannons";
static char g_shipFilenameKey[9] = "filename";
static char g_cannonsIdfPath[28] = "RESOURCE\\WORLDS\\cannons.idf";
static char g_cannonNameKey[5] = "name";
static char g_cannonFilenameLookupKey[9] = "filename";
static char g_cannonFireRangeFormat[3] = "%d";
static char g_cannonFireRangeKey[10] = "firerange";
static char g_cannonDamageFormat[3] = "%f";
static char g_cannonDamageKey[7] = "damage";
static char g_cannonReloadTimeFormat[3] = "%d";
static char g_cannonReloadTimeKey[11] = "reloadtime";
static char g_cannonWeightFormat[3] = "%d";
static char g_cannonWeightKey[7] = "weight";
static char g_cannonPriceFormat[3] = "%d";
static char g_cannonPriceKey[6] = "price";
static char g_cannonParamsFormat[15] = "%d,%d,%d,%d,%d";
static char g_cannonParamsKey[7] = "params";
static char g_cannonFilenameKey[9] = "filename";
static char g_nationsIdfPath[28] = "RESOURCE\\WORLDS\\nations.idf";
static char g_nationNameKey[5] = "name";
static char g_nationFilenameKey[9] = "filename";
static char g_nationTextKey[5] = "text";
static char g_nationMusicKey[6] = "music";
static char g_officersIdfPath[28] = "RESOURCE\\WORLDS\\officer.idf";
static char g_officerNameKey[5] = "name";
static char g_officerClassFormat[3] = "%d";
static char g_officerClassKey[6] = "class";
static char g_officerShipClassFormat[3] = "%d";
static char g_officerShipClassKey[10] = "shipclass";
static char g_officerGradationFormat[3] = "%d";
static char g_officerGradationKey[10] = "gradation";
static char g_officerMinFormat[3] = "%d";
static char g_officerMinKey[4] = "min";
static char g_officerMaxFormat[3] = "%d";
static char g_officerMaxKey[4] = "max";
static char g_officerSalaryFormat[3] = "%d";
static char g_officerSalaryKey[7] = "Salary";
static char g_officerTextKey[5] = "text";
static char g_officerNoExitsTextKey[14] = "no_exits_text";
static char g_officerFilenameFormat[3] = "%s";
static char g_officerFilenameKey[9] = "filename";
static char g_defaultFieldValue[2] = "0";
static char g_itemsIdfPath[26] = "RESOURCE\\WORLDS\\items.idf";
static char g_itemNameKey[5] = "name";
static char g_itemFilenameKey[9] = "filename";
static char g_itemFilenameFormat[3] = "%s";
static char g_itemDescriptionKey[12] = "description";
static char g_itemDescriptionFormat[3] = "%s";
static char g_skillsIdfPath[27] = "RESOURCE\\WORLDS\\skills.idf";
static char g_skillNameKey[5] = "name";
static char g_skillFilenameFormat[3] = "%s";
static char g_skillFilenameKey[9] = "filename";
static char g_skillUpgradePerPointFormat[3] = "%d";
static char g_skillUpgradePerPointKey[18] = "upgrade_per_point";
static char g_skillMinValueFormat[3] = "%d";
static char g_skillMinValueKey[10] = "min_value";
static char g_skillMaxValueFormat[3] = "%d";
static char g_skillMaxValueKey[10] = "max_value";
static char g_skillTextFormat[3] = "%s";
static char g_skillTextKey[5] = "text";
static char g_islandsIdfPath[30] = "RESOURCE\\WORLDS\\islands_x.idf";
static char g_islandNameKey[5] = "name";
static char g_islandClassKey[6] = "class";
static char g_islandMapCellFormat[3] = "%d";
static char g_islandMapCellKey[9] = "map_cell";
static char g_islandTypeFormat[9] = "%d,%d,%d";
static char g_islandTypeKey[5] = "type";
static char g_islandTradeNameKey[11] = "trade_name";
static char g_islandTownKey[5] = "town";
static char g_islandNationFormat[3] = "%d";
static char g_islandNationKey[7] = "nation";
static char g_errorShipsIdf[24] = "ERROR: Check ships.idf\n";
static char g_errorCannonsIdf[26] = "ERROR: Check cannons.idf\n";
static char g_errorNationsIdf[26] = "ERROR: Check Nations.idf\n";
static char g_errorOfficersIdf[27] = "ERROR: Check officers.idf\n";
static char g_errorItemsIdf[24] = "ERROR: Check items.idf\n";
static char g_errorSkillsIdf[25] = "ERROR: Check skills.idf\n";
static char g_errorIslandsIdf[28] = "ERROR: Check islands_x.idf\n";

static void __fastcall SetString(char *destination, const char *source)
{
    if (destination)
    {
        if (source)
            strcpy(destination, source);
        else
            *destination = 0;
    }
}

ABORDAGE_LOADER_WORLD::ABORDAGE_LOADER_WORLD()
{
    nationCount = 0;
    cannonCount = 0;
    unk_25B24 = 0;
    shipMaxClass = 0;
    shipCount = 0;
    unk_2AB34 = 0;
}

ABORDAGE_LOADER_WORLD::~ABORDAGE_LOADER_WORLD()
{
}

const char *ABORDAGE_LOADER_WORLD::GetField(int recordIndex, const char *fieldName)
{
    strcpy(defaultField, g_defaultFieldValue);

    const char *value = m_idf.FindField(recordIndex, fieldName);

    if (!value)
        return defaultField;

    return value;
}

int ABORDAGE_LOADER_WORLD::LoadShips()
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

int ABORDAGE_LOADER_WORLD::LoadCannons()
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

int ABORDAGE_LOADER_WORLD::LoadNations()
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

int ABORDAGE_LOADER_WORLD::LoadOfficers()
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

int ABORDAGE_LOADER_WORLD::LoadItems()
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

int ABORDAGE_LOADER_WORLD::LoadSkills()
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

int ABORDAGE_LOADER_WORLD::LoadIslands()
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

void ABORDAGE_LOADER_WORLD::LoadAll()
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
