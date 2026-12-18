#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "TARGET.h"

TARGET_DATA::TARGET_DATA()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    m_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

TARGET_DATA::~TARGET_DATA()
{
}

int TARGET_DATA::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open(aResourceWorlds))
        return 0;

    memset(m_ships, 0, sizeof(m_ships));
    m_shipCount = 0;
    TARGET_SHIP * ship;
    while (1)
    {
        ship = &m_ships[m_shipCount];

        if (!m_idf.FindField(m_shipCount, String1))
            break;

        strcpy(m_scratch, a0);
        const char * p = m_idf.FindField(m_shipCount, aClass_0);
        if (!p)
            p = m_scratch;
        sscanf(p, aD, &ship->m_class);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aName);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_0, &ship->m_nameId);

        p = m_idf.FindField(m_shipCount, aType);
        if (p)
            strcpy(ship->m_name, p);
        else
            ship->m_name[0] = 0;

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aCapacity);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_1, &ship->m_capacity);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aMaxcrew);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_2, &ship->m_maxcrew);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aMincrew);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_3, &ship->m_mincrew);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aLength);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_4, &ship->m_length);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aSpeedrate);
        if (!p)
            p = m_scratch;
        sscanf(p, g_fmtF1, &ship->m_speedrate);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aTurnrate);
        if (!p)
            p = m_scratch;
        sscanf(p, g_fmtF2, &ship->m_turnrate);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aHitpoint);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_5, &ship->m_hitpoint);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aDraft);
        if (!p)
            p = m_scratch;
        sscanf(p, aDD, &ship->m_draft[0], &ship->m_draft[1]);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aDamagemin);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_6, &ship->m_damagemin);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aCannonback);
        if (!p)
            p = m_scratch;
        sscanf(p, aDDD, &ship->m_cannonback[0], &ship->m_cannonback[1],
               &ship->m_cannonback[2]);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aCannonforward);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_7, &ship->m_cannonforward);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aCannonstotal);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_8, &ship->m_cannonstotal);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aBuyprice);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_9, &ship->m_buyprice);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aSellprice);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_10, &ship->m_sellprice);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aWeaponType);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_11, &ship->m_weaponType);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_shipCount, aDeckcannons);
        if (!p)
            p = m_scratch;
        sscanf(p, aDDD_0, &ship->m_deckcannons[0], &ship->m_deckcannons[1],
               &ship->m_deckcannons[2]);

        p = m_idf.FindField(m_shipCount, aFilename);
        if (p)
            strcpy(ship->m_filename, p);
        else
            ship->m_filename[0] = 0;

        for (int k = 0; k < 3; ++k)
        {
            if (ship->m_deckcannons[k])
                ++ship->m_cannons;
        }

        if (ship->m_class > m_maxShipClass)
            m_maxShipClass = ship->m_class;

        ++m_shipCount;
    }

    m_idf.Close();
    return m_shipCount;
}

int TARGET_DATA::LoadCannons()
{
    if (!m_idf.Open(aResourceWorlds_0))
        return 0;

    m_cannonCount = 0;
    TARGET_CANNON * cannon;
    while (1)
    {
        cannon = &m_cannons[m_cannonCount];

        const char * p = m_idf.FindField(m_cannonCount, aName_0);
        if (!p)
            break;

        strcpy(cannon->m_name, p);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_cannonCount, aFilename_0);
        if (!p)
            p = m_scratch;
        if (p)
            strcpy(cannon->m_filename, p);
        else
            cannon->m_filename[0] = 0;

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_cannonCount, aFirerange);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_12, &cannon->m_firerange);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_cannonCount, aDamage);
        if (!p)
            p = m_scratch;
        sscanf(p, g_fmtF3, &cannon->m_damage);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_cannonCount, aReloadtime);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_13, &cannon->m_reloadtime);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_cannonCount, aWeight);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_14, &cannon->m_weight);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_cannonCount, aPrice);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_15, &cannon->m_price);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_cannonCount, aParams);
        if (!p)
            p = m_scratch;
        sscanf(p, aDDDDD, &cannon->m_params[0], &cannon->m_params[1],
               &cannon->m_params[2], &cannon->m_params[3],
               &cannon->m_params[4]);

        p = m_idf.FindField(m_cannonCount, aFilename_1);
        if (p)
            strcpy(cannon->m_filename, p);
        else
            cannon->m_filename[0] = 0;

        ++m_cannonCount;
    }

    m_idf.Close();
    return m_cannonCount;
}

int TARGET_DATA::LoadNations()
{
    if (!m_idf.Open(aResourceWorlds_1))
        return 0;

    m_nationCount = 0;
    TARGET_NATION * nation;
    while (1)
    {
        nation = &m_nations[m_nationCount];

        const char * p = m_idf.FindField(m_nationCount, aName_1);
        if (!p || !strlen(p))
            break;

        strcpy(nation->m_name, p);

        p = m_idf.FindField(m_nationCount, aFilename_2);
        if (p)
            strcpy(nation->m_filename, p);
        else
            nation->m_filename[0] = 0;

        p = m_idf.FindField(m_nationCount, aText);
        if (p)
            strcpy(nation->m_text, p);
        else
            nation->m_text[0] = 0;

        p = m_idf.FindField(m_nationCount, aMusic);
        if (p)
            strcpy(nation->m_music, p);
        else
            nation->m_music[0] = 0;

        ++m_nationCount;
    }

    m_idf.Close();
    return m_nationCount;
}

int TARGET_DATA::LoadOfficers()
{
    if (!m_idf.Open(aResourceWorlds_2))
        return 0;

    m_officerCount = 0;
    TARGET_OFFICER * officer;
    while (1)
    {
        officer = &m_officers[m_officerCount];

        memset(officer, 0, sizeof(TARGET_OFFICER));

        const char * p = m_idf.FindField(m_officerCount, aName_2);
        if (!p)
            break;

        strcpy(officer->m_name, p);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_officerCount, aClass_1);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_16, &officer->m_class);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_officerCount, aShipclass);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_17, &officer->m_shipclass);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_officerCount, aGradation);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_18, &officer->m_gradation);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_officerCount, aMin);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_19, &officer->m_min);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_officerCount, aMax);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_20, &officer->m_max);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_officerCount, aSalary);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_26, &officer->m_salary);

        p = m_idf.FindField(m_officerCount, aText_0);
        if (p)
            strcpy(officer->m_text, p);
        else
            officer->m_text[0] = 0;

        p = m_idf.FindField(m_officerCount, aNoExitsText);
        if (p)
            strcpy(officer->m_noExitsText, p);
        else
            officer->m_noExitsText[0] = 0;

        strcpy(m_scratch, a0);
        p = m_idf.FindField(m_officerCount, aFilename_3);
        if (!p)
            p = m_scratch;
        sscanf(p, aS, officer->m_filename);

        ++m_officerCount;
    }

    m_idf.Close();
    return m_officerCount;
}

int TARGET_DATA::LoadItems()
{
    int index = 0;
    TARGET_ITEM * item = &m_items[0];
    memset(m_items, 0, sizeof(m_items));

    if (!m_idf.Open(aResourceWorlds_3))
        return 0;

    m_itemCount = 0;

    while (1)
    {
        const char * p = m_idf.FindField(index, aName_3);
        if (!p)
            break;

        strcpy(item->m_name, p);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aFilename_4);
        if (!p)
            p = m_scratch;
        if (p)
            sscanf(p, aS_0, item->m_filename);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aDescription);
        if (!p)
            p = m_scratch;
        if (p)
            sscanf(p, aS_1, item->m_description);

        ++index;
        ++item;
        ++m_itemCount;
    }

    m_itemCount = index;
    m_idf.Close();
    return index;
}

int TARGET_DATA::LoadSkills()
{
    int index = 0;
    TARGET_SKILL * skill = &m_skills[0];

    if (!m_idf.Open(aResourceWorlds_4))
        return 0;

    m_skillCount = 0;

    while (1)
    {
        const char * p = m_idf.FindField(index, aName_4);
        if (!p)
            break;

        strcpy(skill->m_name, p);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aFilename_5);
        if (!p)
            p = m_scratch;
        sscanf(p, aS_2, skill->m_filename);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aUpgradePerPoin);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_21, &skill->m_upgradePerPoint);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aMinValue);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_22, &skill->m_minValue);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aMaxValue);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_23, &skill->m_maxValue);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aText_1);
        if (!p)
            p = m_scratch;
        sscanf(p, aS_3, skill->m_text);

        ++index;
        ++skill;
        ++m_skillCount;
    }

    m_skillCount = index;
    m_idf.Close();
    return index;
}

int TARGET_DATA::LoadIslands()
{
    int index = 0;
    TARGET_ISLAND * island = &m_islands[0];

    if (!m_idf.Open(aResourceWorlds_5))
        return 0;

    m_islandCount = 0;

    while (1)
    {
        const char * p = m_idf.FindField(index, aName_5);
        if (!p)
            break;

        strcpy(island->m_40, p);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aClass_2);
        if (!p)
            p = m_scratch;
        if (p)
            strcpy(island->m_00, p);
        else
            island->m_00[0] = 0;

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aMapCell);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_24, &island->m_mapCell);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aType_0);
        if (!p)
            p = m_scratch;
        sscanf(p, aDDD_1, &island->m_type[0], &island->m_type[1],
               &island->m_type[2]);

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aTradeName);
        if (!p)
            p = m_scratch;
        if (p)
            strcpy(island->m_C0, p);
        else
            island->m_C0[0] = 0;

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aTown);
        if (!p)
            p = m_scratch;
        if (p)
            strcpy(island->m_80, p);
        else
            island->m_80[0] = 0;

        strcpy(m_scratch, a0);
        p = m_idf.FindField(index, aNation);
        if (!p)
            p = m_scratch;
        sscanf(p, aD_25, &island->m_nation);

        if (island->m_type[0] <= 0)
            island->m_type[0] = 5;
        if (island->m_type[1] <= 0)
            island->m_type[1] = 5;

        ++index;
        ++island;
        ++m_islandCount;
    }

    m_islandCount = index;
    m_idf.Close();
    return index;
}

void TARGET_DATA::CheckAll()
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

int TARGET_DATA::FindShipClass(const char * name)
{
    if (!name)
        return -1;
    for (int i = 0; i < m_shipCount; ++i)
    {
        if (_strcmpi(m_ships[i].m_filename, name) == 0)
            return i;
    }
    return -1;
}

int TARGET_DATA::FindIsland(const char * name)
{
    if (!name)
        return -1;
    for (int i = 0; i < m_islandCount; ++i)
    {
        if (_strcmpi(m_islands[i].m_40, name) == 0)
            return i;
    }
    return -1;
}
