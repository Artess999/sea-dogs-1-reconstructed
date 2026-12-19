#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CANNON.h"
#include "CANNON_data.h"

CANNON_WORLD::CANNON_WORLD()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    m_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    m_2AB34 = 0;
}

CANNON_WORLD::~CANNON_WORLD()
{
}

int CANNON_WORLD::LoadShips()
{
    m_maxShipClass = -1;
    if (!m_idf.Open(g_aResourceWorlds_1))
        return 0;
    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));
    while (1)
    {
        CANNON_SHIP_RECORD *r = &m_ships[m_shipCount];
        if (!m_idf.GetField(m_shipCount, g_aClass))
            break;
        strcpy(m_default, g_a0);
        const char *v = m_idf.GetField(m_shipCount, g_aClass_0);
        if (!v)
            v = m_default;
        sscanf(v, g_aD, &r->shipClass);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aName_0);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_0, &r->name);
        v = m_idf.GetField(m_shipCount, g_aType);
        if (r)
        {
            if (v)
                strcpy(r->type, v);
            else
                r->type[0] = 0;
        }
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aCapacity);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_1, &r->capacity);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aMaxcrew);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_2, &r->maxCrew);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aMincrew);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_3, &r->minCrew);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aLength);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_4, &r->length);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aSpeedrate);
        if (!v)
            v = m_default;
        sscanf(v, g_s10013408, &r->speedRate);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aTurnrate);
        if (!v)
            v = m_default;
        sscanf(v, g_s10013418, &r->turnRate);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aHitpoint);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_5, &r->hitPoint);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aDraft);
        if (!v)
            v = m_default;
        sscanf(v, g_aDD, &r->draft[0], &r->draft[1]);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aDamagemin);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_6, &r->damageMin);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aCannonback);
        if (!v)
            v = m_default;
        sscanf(v, g_aDDD, &r->cannonBack[0], &r->cannonBack[1],
               &r->cannonBack[2]);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aCannonforward);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_7, &r->cannonForward);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aCannonstotal);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_8, &r->cannonsTotal);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aBuyprice);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_9, &r->buyPrice);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aSellprice);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_10, &r->sellPrice);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aWeaponType);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_11, &r->weaponType);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_shipCount, g_aDeckcannons);
        if (!v)
            v = m_default;
        sscanf(v, g_aDDD_0, &r->deckCannons[0], &r->deckCannons[1],
               &r->deckCannons[2]);
        v = m_idf.GetField(m_shipCount, g_aFilename);
        if (v)
            strcpy(r->filename, v);
        else
            r->filename[0] = 0;
        for (int i = 0; i < 3; ++i)
        {
            if (r->deckCannons[i])
                ++r->deckCannonCount;
        }
        if (r->shipClass > m_maxShipClass)
            m_maxShipClass = r->shipClass;
        ++m_shipCount;
    }
    m_idf.Close();
    return m_shipCount;
}

int CANNON_WORLD::LoadCannons()
{
    if (!m_idf.Open(g_aResourceWorlds_2))
        return 0;
    m_cannonCount = 0;
    while (1)
    {
        CANNON_WEAPON_RECORD *r = &m_cannons[m_cannonCount];
        const char *v = m_idf.GetField(m_cannonCount, g_aName_1);
        if (!v)
            break;
        strcpy(r->name, v);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_cannonCount, g_aFilename_0);
        if (!v)
            v = m_default;
        strcpy(r->filename, v);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_cannonCount, g_aFirerange_0);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_12, &r->fireRange);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_cannonCount, g_aDamage_0);
        if (!v)
            v = m_default;
        sscanf(v, g_s1001352C, &r->damage);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_cannonCount, g_aReloadtime_0);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_13, &r->reloadTime);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_cannonCount, g_aWeight);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_14, &r->weight);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_cannonCount, g_aPrice);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_15, &r->price);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_cannonCount, g_aParams);
        if (!v)
            v = m_default;
        sscanf(v, g_aDDDDD, &r->params[0], &r->params[1], &r->params[2],
               &r->params[3], &r->params[4]);
        v = m_idf.GetField(m_cannonCount, g_aFilename_1);
        if (v)
            strcpy(r->filename, v);
        else
            r->filename[0] = 0;
        ++m_cannonCount;
    }
    m_idf.Close();
    return m_cannonCount;
}

int CANNON_WORLD::LoadNations()
{
    if (!m_idf.Open(g_aResourceWorlds_3))
        return 0;
    m_nationCount = 0;
    while (1)
    {
        CANNON_NATION_RECORD *r = &m_nations[m_nationCount];
        const char *v = m_idf.GetField(m_nationCount, g_aName_2);
        if (!v || !strlen(v))
            break;
        strcpy(r->name, v);
        v = m_idf.GetField(m_nationCount, g_aFilename_2);
        if (v)
            strcpy(r->filename, v);
        else
            r->filename[0] = 0;
        v = m_idf.GetField(m_nationCount, g_aText);
        if (v)
            strcpy(r->text, v);
        else
            r->text[0] = 0;
        v = m_idf.GetField(m_nationCount, g_aMusic);
        if (v)
            strcpy(r->music, v);
        else
            r->music[0] = 0;
        ++m_nationCount;
    }
    m_idf.Close();
    return m_nationCount;
}

int CANNON_WORLD::LoadOfficers()
{
    if (!m_idf.Open(g_aResourceWorlds_4))
        return 0;
    m_officerCount = 0;
    while (1)
    {
        CANNON_OFFICER_RECORD *r = &m_officers[m_officerCount];
        memset(r, 0, sizeof(*r));
        const char *v = m_idf.GetField(m_officerCount, g_aName_3);
        if (!v)
            break;
        strcpy(r->name, v);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_officerCount, g_aClass_1);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_16, &r->officerClass);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_officerCount, g_aShipclass);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_17, &r->shipClass);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_officerCount, g_aGradation);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_18, &r->gradation);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_officerCount, g_aMin);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_19, &r->minValue);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_officerCount, g_aMax);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_25, &r->maxValue);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_officerCount, g_aSalary);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_26, &r->salary);
        v = m_idf.GetField(m_officerCount, g_aText_0);
        if (v)
            strcpy(r->text, v);
        else
            r->text[0] = 0;
        v = m_idf.GetField(m_officerCount, g_aNoExitsText);
        if (v)
            strcpy(r->noExitsText, v);
        else
            r->noExitsText[0] = 0;
        strcpy(m_default, g_a0);
        v = m_idf.GetField(m_officerCount, g_aFilename_3);
        if (!v)
            v = m_default;
        sscanf(v, g_aS_2, r->filename);
        ++m_officerCount;
    }
    m_idf.Close();
    return m_officerCount;
}

int CANNON_WORLD::LoadItems()
{
    memset(m_items, 0, sizeof(m_items));
    if (!m_idf.Open(g_aResourceWorlds_5))
        return 0;
    m_itemCount = 0;
    int index = 0;
    while (1)
    {
        CANNON_ITEM_RECORD *r = &m_items[index];
        const char *v = m_idf.GetField(index, g_aName_4);
        if (!v)
            break;
        strcpy(r->name, v);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aFilename_4);
        if (!v)
            v = m_default;
        sscanf(v, g_aS_3, r->filename);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aDescription);
        if (!v)
            v = m_default;
        sscanf(v, g_aS_4, r->description);
        ++index;
        ++m_itemCount;
    }
    m_itemCount = index;
    m_idf.Close();
    return index;
}

int CANNON_WORLD::LoadSkills()
{
    if (!m_idf.Open(g_aResourceWorlds_6))
        return 0;
    m_skillCount = 0;
    int index = 0;
    while (1)
    {
        CANNON_SKILL_RECORD *r = &m_skills[index];
        const char *v = m_idf.GetField(index, g_aName_5);
        if (!v)
            break;
        strcpy(r->name, v);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aFilename_5);
        if (!v)
            v = m_default;
        sscanf(v, g_aS_5, r->filename);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aUpgradePerPoin);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_20, &r->upgradePerPoint);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aMinValue);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_21, &r->minValue);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aMaxValue);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_22, &r->maxValue);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aText_1);
        if (!v)
            v = m_default;
        sscanf(v, g_aS_6, r->text);
        ++index;
        ++m_skillCount;
    }
    m_skillCount = index;
    m_idf.Close();
    return index;
}

int CANNON_WORLD::LoadIslands()
{
    if (!m_idf.Open(g_aResourceWorlds_7))
        return 0;
    m_islandCount = 0;
    int index = 0;
    while (1)
    {
        CANNON_ISLAND_RECORD *r = &m_islands[index];
        const char *v = m_idf.GetField(index, g_aName_6);
        if (!v)
            break;
        strcpy(r->name, v);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aClass_2);
        if (!v)
            v = m_default;
        strcpy(r->className, v);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aMapCell);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_23, &r->mapCell);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aType_0);
        if (!v)
            v = m_default;
        sscanf(v, g_aDDD_1, &r->type[0], &r->type[1], &r->type[2]);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aTradeName);
        if (!v)
            v = m_default;
        strcpy(r->tradeName, v);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aTown);
        if (!v)
            v = m_default;
        strcpy(r->town, v);
        strcpy(m_default, g_a0);
        v = m_idf.GetField(index, g_aNation);
        if (!v)
            v = m_default;
        sscanf(v, g_aD_24, &r->nation);
        if (r->type[0] <= 0)
            r->type[0] = 5;
        if (r->type[1] <= 0)
            r->type[1] = 5;
        ++index;
        ++m_islandCount;
    }
    m_islandCount = index;
    m_idf.Close();
    return index;
}

int CANNON_WORLD::FindSkill(const char * name)
{
    if (!name)
        return -1;
    if (m_skillCount <= 0)
        return -1;
    for (int i = 0; i < m_skillCount; ++i)
    {
        if (!_strcmpi(m_skills[i].name, name))
            return i;
    }
    return -1;
}

void CANNON_WORLD::LoadAll()
{
    if (LoadShips() <= 0)
        OutputDebugStringA(g_OutputString);
    if (LoadCannons() <= 0)
        OutputDebugStringA(g_aErrorCheckCann);
    if (LoadNations() <= 0)
        OutputDebugStringA(g_aErrorCheckNati);
    if (LoadOfficers() <= 0)
        OutputDebugStringA(g_aErrorCheckOffi);
    if (LoadItems() <= 0)
        OutputDebugStringA(g_aErrorCheckItem);
    if (LoadSkills() <= 0)
        OutputDebugStringA(g_aErrorCheckSkil);
    if (LoadIslands() <= 0)
        OutputDebugStringA(g_aErrorCheckIsla);
}


