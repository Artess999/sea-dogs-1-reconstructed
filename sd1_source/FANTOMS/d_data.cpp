#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "FANTOMS.h"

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

int WORLD_DATA::CheckShips()
{
    m_maxShipClass = -1;

    if (!m_idf.Open("RESOURCE\\WORLDS\\ships.idf"))
        return 0;

    m_shipCount = 0;
    memset(m_ships, 0, sizeof(m_ships));

    while (m_shipCount < WORLD_SHIP_CAPACITY)
    {
        GAME_SHIP *ship = &m_ships[m_shipCount];
        memset(ship, 0, sizeof(*ship));

        if (!m_idf.FindField(m_shipCount, "class"))
            break;

        sscanf(GetField(m_shipCount, "class"), "%d", &ship->m_class);
        sscanf(GetField(m_shipCount, "name"), "%d", &ship->m_nameId);
        SetString(ship->m_type, m_idf.FindField(m_shipCount, "type"));
        sscanf(GetField(m_shipCount, "capacity"), "%d", &ship->m_capacity);
        sscanf(GetField(m_shipCount, "maxcrew"), "%d", &ship->m_maxcrew);
        sscanf(GetField(m_shipCount, "mincrew"), "%d", &ship->m_mincrew);
        sscanf(GetField(m_shipCount, "length"), "%d", &ship->m_length);
        sscanf(GetField(m_shipCount, "speedrate"), "%f", &ship->m_speedrate);
        sscanf(GetField(m_shipCount, "turnrate"), "%f", &ship->m_turnrate);
        sscanf(GetField(m_shipCount, "hitpoint"), "%d", &ship->m_hitpoint);
        sscanf(GetField(m_shipCount, "draft"), "%d,%d", &ship->m_draft[0], &ship->m_draft[1]);
        sscanf(GetField(m_shipCount, "damagemin"), "%d", &ship->m_damagemin);
        sscanf(GetField(m_shipCount, "cannonback"), "%d,%d,%d", &ship->m_cannonback[0], &ship->m_cannonback[1],
               &ship->m_cannonback[2]);
        sscanf(GetField(m_shipCount, "cannonforward"), "%d", &ship->m_cannonforward);
        sscanf(GetField(m_shipCount, "cannonstotal"), "%d", &ship->m_cannonstotal);
        sscanf(GetField(m_shipCount, "buyprice"), "%d", &ship->m_buyprice);
        sscanf(GetField(m_shipCount, "sellprice"), "%d", &ship->m_sellprice);
        sscanf(GetField(m_shipCount, "weapon_type"), "%d", &ship->m_weaponType);
        sscanf(GetField(m_shipCount, "deckcannons"), "%d,%d,%d", &ship->m_deckcannons[0], &ship->m_deckcannons[1],
               &ship->m_deckcannons[2]);
        SetString(ship->m_filename, m_idf.FindField(m_shipCount, "filename"));

        for (int deckIndex = 0; deckIndex < GAME_DECK_CANNON_COUNT; ++deckIndex)
        {
            if (ship->m_deckcannons[deckIndex])
                ++ship->m_cannonDeckCount;
        }

        if (ship->m_class > m_maxShipClass)
            m_maxShipClass = ship->m_class;

        ++m_shipCount;
    }

    m_idf.Close();
    return m_shipCount;
}

int WORLD_DATA::CheckCannons()
{
    if (!m_idf.Open("RESOURCE\\WORLDS\\cannons.idf"))
        return 0;

    m_cannonCount = 0;

    while (m_cannonCount < WORLD_CANNON_CAPACITY)
    {
        GAME_CANNON *cannon = &m_cannons[m_cannonCount];
        memset(cannon, 0, sizeof(*cannon));

        const char *name = m_idf.FindField(m_cannonCount, "name");
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, GetField(m_cannonCount, "filename"));
        sscanf(GetField(m_cannonCount, "firerange"), "%f", &cannon->m_firerange);
        sscanf(GetField(m_cannonCount, "damage"), "%f", &cannon->m_damage);
        sscanf(GetField(m_cannonCount, "reloadtime"), "%d", &cannon->m_reloadtime);
        sscanf(GetField(m_cannonCount, "weight"), "%d", &cannon->m_weight);
        sscanf(GetField(m_cannonCount, "price"), "%d", &cannon->m_price);
        sscanf(GetField(m_cannonCount, "params"), "%d,%d,%d,%d,%d", &cannon->m_params[0], &cannon->m_params[1],
               &cannon->m_params[2], &cannon->m_params[3], &cannon->m_params[4]);
        SetString(cannon->m_filename, m_idf.FindField(m_cannonCount, "filename"));
        ++m_cannonCount;
    }

    m_idf.Close();
    return m_cannonCount;
}

int CheckShells(WORLD_DATA *worldData)
{
    char name[FANTOMS_CHECK_NAME_CAPACITY];
    int parsedValue;
    if (!worldData->m_idf.Open("RESOURCE\\WORLDS\\shells.idf"))
        return 0;
    for (int recordIndex = 0;; ++recordIndex)
    {
        if (!worldData->m_idf.FindField(recordIndex, "shelltypes"))
            break;
        sscanf(worldData->GetField(recordIndex, "class"), "%d", &parsedValue);
        sprintf(name, "shell%d", parsedValue);
        sscanf(worldData->GetField(recordIndex, "hull"), "%d", &parsedValue);
        sscanf(worldData->GetField(recordIndex, "rigging"), "%d", &parsedValue);
        sscanf(worldData->GetField(recordIndex, "crew"), "%d", &parsedValue);
        sscanf(worldData->GetField(recordIndex, "weight"), "%d", &parsedValue);
        sscanf(worldData->GetField(recordIndex, "buy"), "%d", &parsedValue);
        sscanf(worldData->GetField(recordIndex, "sell"), "%d", &parsedValue);
        sscanf(worldData->GetField(recordIndex, "rangeadjust"), "%d", &parsedValue);
        worldData->m_idf.FindField(recordIndex, "filename");
    }
    worldData->m_idf.Close();
    return 0;
}

int WORLD_DATA::CheckNations()
{
    if (!m_idf.Open("RESOURCE\\WORLDS\\nations.idf"))
        return 0;

    m_nationCount = 0;

    while (m_nationCount < WORLD_NATION_CAPACITY)
    {
        GAME_NATION *nation = &m_nations[m_nationCount];
        memset(nation, 0, sizeof(*nation));
        const char *name = m_idf.FindField(m_nationCount, "name");
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename, 0);
        SetString(nation->m_text, m_idf.FindField(m_nationCount, "text"));
        SetString(nation->m_music, m_idf.FindField(m_nationCount, "music"));
        ++m_nationCount;
    }

    m_idf.Close();
    return m_nationCount;
}

int CheckCrew(WORLD_DATA *worldData)
{
    char name[FANTOMS_CHECK_NAME_CAPACITY];
    int parsedValue;
    if (!worldData->m_idf.Open("RESOURCE\\WORLDS\\crew.idf"))
        return 0;
    for (int recordIndex = 0;; ++recordIndex)
    {
        if (!worldData->m_idf.FindField(recordIndex, "crewtypes"))
            break;
        sscanf(worldData->GetField(recordIndex, "class"), "%d", &parsedValue);
        sprintf(name, "crew%d", parsedValue);
        sscanf(worldData->GetField(recordIndex, "buy"), "%d", &parsedValue);
    }
    worldData->m_idf.Close();
    return 0;
}

int WORLD_DATA::CheckOfficers()
{
    if (!m_idf.Open("RESOURCE\\WORLDS\\officer.idf"))
        return 0;

    m_officerCount = 0;

    while (m_officerCount < (int)(WORLD_OFFICER_CAPACITY))
    {
        const char *name = m_idf.FindField(m_officerCount, "name");
        if (!name)
            break;

        GAME_OFFICER *officer = &m_officers[m_officerCount];
        memset(officer, 0, sizeof(GAME_OFFICER));
        SetString(officer->m_name, name);
        sscanf(GetField(m_officerCount, "class"), "%d", &officer->m_class);
        sscanf(GetField(m_officerCount, "shipclass"), "%d", &officer->m_shipclass);
        sscanf(GetField(m_officerCount, "gradation"), "%d", &officer->m_gradation);
        sscanf(GetField(m_officerCount, "min"), "%d", &officer->m_min);
        sscanf(GetField(m_officerCount, "max"), "%d", &officer->m_max);
        sscanf(GetField(m_officerCount, "Salary"), "%d", &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(m_officerCount, "text"));
        SetString(officer->m_noExitsText, m_idf.FindField(m_officerCount, "no_exits_text"));
        sscanf(GetField(m_officerCount, "filename"), "%s", officer->m_filename);
        ++m_officerCount;
    }

    m_idf.Close();
    return m_officerCount;
}
