#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "TOOLS_SHIPEDITOR.h"

static void __fastcall SetString(char * dst, const char * src)
{
    if (dst)
    {
        if (src)
            strcpy(dst, src);
        else
            *dst = 0;
    }
}

SHIP_EDITOR_WORLD::SHIP_EDITOR_WORLD()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    m_25B24 = 0;
    m_shipMaxClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

SHIP_EDITOR_WORLD::~SHIP_EDITOR_WORLD()
{
}

int SHIP_EDITOR_WORLD::LoadShips()
{
    m_shipMaxClass = -1;

    if (!m_idf.Open(aResourceWorlds))
        return 0;

    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));

    while (1)
    {
        SHIP_EDITOR_SHIP * ship = &m_ships[m_shipCount];

        if (!m_idf.FindField(m_shipCount, aClass))
            break;

        sscanf(GetField(m_shipCount, aClass_0), Format, &ship->m_class);
        sscanf(GetField(m_shipCount, aName), aD_0, &ship->m_nameId);
        SetString(ship->m_type, m_idf.FindField(m_shipCount, aType));
        sscanf(GetField(m_shipCount, aCapacity), aD_1, &ship->m_capacity);
        sscanf(GetField(m_shipCount, aMaxcrew), aD_2, &ship->m_maxCrew);
        sscanf(GetField(m_shipCount, aMincrew), aD_3, &ship->m_minCrew);
        sscanf(GetField(m_shipCount, aLength), aD_4, &ship->m_length);
        sscanf(GetField(m_shipCount, aSpeedrate), aF_0, &ship->m_speedRate);
        sscanf(GetField(m_shipCount, aTurnrate), aF_1, &ship->m_turnRate);
        sscanf(GetField(m_shipCount, aHitpoint), aD_5, &ship->m_hitPoint);
        sscanf(GetField(m_shipCount, aDraft), aDD, &ship->m_draft[0],
               &ship->m_draft[1]);
        sscanf(GetField(m_shipCount, aDamagemin), aD_6, &ship->m_damageMin);
        sscanf(GetField(m_shipCount, aCannonback), aDDD,
               &ship->m_cannonBack[0], &ship->m_cannonBack[1],
               &ship->m_cannonBack[2]);
        sscanf(GetField(m_shipCount, aCannonforward), aD_7,
               &ship->m_cannonForward);
        sscanf(GetField(m_shipCount, aCannonstotal), aD_8,
               &ship->m_cannonTotal);
        sscanf(GetField(m_shipCount, aBuyprice), aD_9, &ship->m_buyPrice);
        sscanf(GetField(m_shipCount, aSellprice), aD_10, &ship->m_sellPrice);
        sscanf(GetField(m_shipCount, aWeaponType), aD_11,
               &ship->m_weaponType);
        sscanf(GetField(m_shipCount, aDeckcannons), aDDD_0,
               &ship->m_deckCannons[0], &ship->m_deckCannons[1],
               &ship->m_deckCannons[2]);
        SetString(ship->m_filename, m_idf.FindField(m_shipCount, aFilename));

        for (int i = 0; i < 3; ++i)
        {
            if (ship->m_deckCannons[i])
                ++ship->m_cannonCount;
        }

        if (ship->m_class > m_shipMaxClass)
            m_shipMaxClass = ship->m_class;

        ++m_shipCount;
    }

    m_idf.Close();
    return m_shipCount;
}

int SHIP_EDITOR_WORLD::LoadCannons()
{
    if (!m_idf.Open(aResourceWorlds_0))
        return 0;

    m_cannonCount = 0;

    while (1)
    {
        SHIP_EDITOR_CANNON * cannon = &m_cannons[m_cannonCount];

        const char * name = m_idf.FindField(m_cannonCount, aName_0);
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(m_cannonCount, aFilename_0));
        sscanf(GetField(m_cannonCount, aFirerange), aD, &cannon->m_fireRange);
        sscanf(GetField(m_cannonCount, aDamage), aF_2, &cannon->m_damage);
        sscanf(GetField(m_cannonCount, aReloadtime), aD_12,
               &cannon->m_reloadTime);
        sscanf(GetField(m_cannonCount, aWeight), aD_13, &cannon->m_weight);
        sscanf(GetField(m_cannonCount, aPrice), aD_14, &cannon->m_price);
        sscanf(GetField(m_cannonCount, aParams), aDDDDD,
               &cannon->m_params[0], &cannon->m_params[1],
               &cannon->m_params[2], &cannon->m_params[3],
               &cannon->m_params[4]);
        SetString(cannon->m_filename,
                  m_idf.FindField(m_cannonCount, aFilename_1));
        ++m_cannonCount;
    }

    m_idf.Close();
    return m_cannonCount;
}

int SHIP_EDITOR_WORLD::LoadNations()
{
    if (!m_idf.Open(aResourceWorlds_1))
        return 0;

    m_nationCount = 0;

    while (1)
    {
        SHIP_EDITOR_NATION * nation = &m_nations[m_nationCount];
        const char * name = m_idf.FindField(m_nationCount, aName_1);
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename,
                  m_idf.FindField(m_nationCount, aFilename_2));
        SetString(nation->m_text, m_idf.FindField(m_nationCount, aText));
        SetString(nation->m_music, m_idf.FindField(m_nationCount, aMusic));
        ++m_nationCount;
    }

    m_idf.Close();
    return m_nationCount;
}

int SHIP_EDITOR_WORLD::LoadOfficers()
{
    if (!m_idf.Open(aResourceWorlds_2))
        return 0;

    m_officerCount = 0;

    while (1)
    {
        SHIP_EDITOR_OFFICER * officer = &m_officers[m_officerCount];

        memset(officer, 0, sizeof(SHIP_EDITOR_OFFICER));

        const char * name = m_idf.FindField(m_officerCount, aName_2);
        if (!name)
            break;

        SetString(officer->m_name, name);
        sscanf(GetField(m_officerCount, aClass_1), aD_15, &officer->m_class);
        sscanf(GetField(m_officerCount, aShipclass), aD_16,
               &officer->m_shipclass);
        sscanf(GetField(m_officerCount, aGradation), aD_17,
               &officer->m_gradation);
        sscanf(GetField(m_officerCount, aMin), aD_18, &officer->m_min);
        sscanf(GetField(m_officerCount, aMax), aD_19, &officer->m_max);
        sscanf(GetField(m_officerCount, aSalary), aD_25, &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(m_officerCount, aText_0));
        SetString(officer->m_noExitsText,
                  m_idf.FindField(m_officerCount, aNoExitsText));
        sscanf(GetField(m_officerCount, aFilename_3), aS_6,
               officer->m_filename);
        ++m_officerCount;
    }

    m_idf.Close();
    return m_officerCount;
}

int SHIP_EDITOR_WORLD::LoadItems()
{
    int i = 0;
    memset(m_items, 0, sizeof(m_items));

    if (!m_idf.Open(aResourceWorlds_3))
        return 0;

    m_itemCount = 0;

    while (1)
    {
        const char * name = m_idf.FindField(i, aName_3);
        if (!name)
            break;

        SHIP_EDITOR_ITEM * item = &m_items[i];
        SetString(item->m_name, name);

        const char * filename = GetField(i, aFilename_4);
        if (filename)
            sscanf(filename, aS_7, item->m_filename);

        const char * description = GetField(i, aDescription);
        if (description)
            sscanf(description, aS_8, item->m_description);

        ++i;
        ++m_itemCount;
    }

    m_itemCount = i;
    m_idf.Close();
    return i;
}

int SHIP_EDITOR_WORLD::LoadSkills()
{
    int i = 0;

    if (!m_idf.Open(aResourceWorlds_4))
        return 0;

    m_skillCount = 0;

    while (1)
    {
        const char * name = m_idf.FindField(i, aName_4);
        if (!name)
            break;

        SHIP_EDITOR_SKILL * skill = &m_skills[i];
        SetString(skill->m_name, name);
        sscanf(GetField(i, aFilename_5), aS_9, skill->m_filename);
        sscanf(GetField(i, aUpgradePerPoin), aD_20,
               &skill->m_upgradePerPoint);
        sscanf(GetField(i, aMinValue), aD_21, &skill->m_minValue);
        sscanf(GetField(i, aMaxValue), aD_22, &skill->m_maxValue);
        sscanf(GetField(i, aText_1), aS_10, skill->m_text);
        ++i;
        ++m_skillCount;
    }

    m_skillCount = i;
    m_idf.Close();
    return i;
}

int SHIP_EDITOR_WORLD::LoadIslands()
{
    int i = 0;

    if (!m_idf.Open(aResourceWorlds_5))
        return 0;

    m_islandCount = 0;

    while (1)
    {
        const char * name = m_idf.FindField(i, aName_5);
        if (!name)
            break;

        SHIP_EDITOR_ISLAND * island = &m_islands[i];
        SetString(island->m_name, name);
        SetString(island->m_class, GetField(i, aClass_2));
        sscanf(GetField(i, aMapCell), aD_23, &island->m_mapCell);
        sscanf(GetField(i, aType_0), aDDD_1, &island->m_type[0],
               &island->m_type[1], &island->m_type[2]);
        SetString(island->m_tradeName, GetField(i, aTradeName));
        SetString(island->m_town, GetField(i, aTown));
        sscanf(GetField(i, aNation), aD_24, &island->m_nation);

        if (island->m_type[0] <= 0)
            island->m_type[0] = 5;
        if (island->m_type[1] <= 0)
            island->m_type[1] = 5;

        ++i;
        ++m_islandCount;
    }

    m_islandCount = i;
    m_idf.Close();
    return i;
}

void SHIP_EDITOR_WORLD::CheckAll()
{
    if (LoadShips() <= 0)
        OutputDebugStringA(OutputString);
    if (LoadCannons() <= 0)
        OutputDebugStringA(aErrorCheckCann);
    if (LoadNations() <= 0)
        OutputDebugStringA(aErrorCheckNati);
    if (LoadOfficers() <= 0)
        OutputDebugStringA(aErrorCheckOffi);
    if (LoadItems() <= 0)
        OutputDebugStringA(aErrorCheckItem);
    if (LoadSkills() <= 0)
        OutputDebugStringA(aErrorCheckSkil);
    if (LoadIslands() <= 0)
        OutputDebugStringA(aErrorCheckIsla);
}
