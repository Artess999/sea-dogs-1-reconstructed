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

int FantomsData::CheckShips()
{
    m_maxShipClass = -1;

    if (!m_idf.Open("RESOURCE\\WORLDS\\ships.idf"))
        return 0;

    m_shipCount = 0;
    memset(m_ships, 0, 0x3800);

    while (1)
    {
        GAME_SHIP *ship = &m_ships[m_shipCount];

        if (!m_idf.FindField(m_shipCount, "class"))
            break;

        sscanf(Field(m_shipCount, "class"), "%d", &ship->m_class);
        sscanf(Field(m_shipCount, "name"), "%d", &ship->m_nameId);
        SetString(ship->m_type, m_idf.FindField(m_shipCount, "type"));
        sscanf(Field(m_shipCount, "capacity"), "%d", &ship->m_capacity);
        sscanf(Field(m_shipCount, "maxcrew"), "%d", &ship->m_maxcrew);
        sscanf(Field(m_shipCount, "mincrew"), "%d", &ship->m_mincrew);
        sscanf(Field(m_shipCount, "length"), "%d", &ship->m_length);
        sscanf(Field(m_shipCount, "speedrate"), "%f", &ship->m_speedrate);
        sscanf(Field(m_shipCount, "turnrate"), "%f", &ship->m_turnrate);
        sscanf(Field(m_shipCount, "hitpoint"), "%d", &ship->m_hitpoint);
        sscanf(Field(m_shipCount, "draft"), "%d,%d", &ship->m_draft[0], &ship->m_draft[1]);
        sscanf(Field(m_shipCount, "damagemin"), "%d", &ship->m_damagemin);
        sscanf(Field(m_shipCount, "cannonback"), "%d,%d,%d", &ship->m_cannonback[0], &ship->m_cannonback[1],
               &ship->m_cannonback[2]);
        sscanf(Field(m_shipCount, "cannonforward"), "%d", &ship->m_cannonforward);
        sscanf(Field(m_shipCount, "cannonstotal"), "%d", &ship->m_cannonstotal);
        sscanf(Field(m_shipCount, "buyprice"), "%d", &ship->m_buyprice);
        sscanf(Field(m_shipCount, "sellprice"), "%d", &ship->m_sellprice);
        sscanf(Field(m_shipCount, "weapon_type"), "%d", &ship->m_weaponType);
        sscanf(Field(m_shipCount, "deckcannons"), "%d,%d,%d", &ship->m_deckcannons[0], &ship->m_deckcannons[1],
               &ship->m_deckcannons[2]);
        SetString(ship->m_filename, m_idf.FindField(m_shipCount, "filename"));

        for (int deckIndex = 0; deckIndex < 3; ++deckIndex)
        {
            if (ship->m_deckcannons[deckIndex])
                ++ship->m_cannons;
        }

        if (ship->m_class > m_maxShipClass)
            m_maxShipClass = ship->m_class;

        ++m_shipCount;
    }

    m_idf.Close();
    return m_shipCount;
}

int FantomsData::CheckCannons()
{
    if (!m_idf.Open("RESOURCE\\WORLDS\\cannons.idf"))
        return 0;

    m_cannonCount = 0;

    while (1)
    {
        GAME_CANNON *cannon = &m_cannons[m_cannonCount];

        const char *name = m_idf.FindField(m_cannonCount, "name");
        if (!name)
            break;

        SetString(cannon->m_name, name);
        SetString(cannon->m_filename, Field(m_cannonCount, "filename"));
        sscanf(Field(m_cannonCount, "firerange"), "%d", &cannon->m_firerange);
        sscanf(Field(m_cannonCount, "damage"), "%f", &cannon->m_damage);
        sscanf(Field(m_cannonCount, "reloadtime"), "%d", &cannon->m_reloadtime);
        sscanf(Field(m_cannonCount, "weight"), "%d", &cannon->m_weight);
        sscanf(Field(m_cannonCount, "price"), "%d", &cannon->m_price);
        sscanf(Field(m_cannonCount, "params"), "%d,%d,%d,%d,%d", &cannon->m_params[0], &cannon->m_params[1],
               &cannon->m_params[2], &cannon->m_params[3], &cannon->m_params[4]);
        SetString(cannon->m_filename, m_idf.FindField(m_cannonCount, "filename"));
        ++m_cannonCount;
    }

    m_idf.Close();
    return m_cannonCount;
}

int CheckShells(FantomsData *data)
{
    char name[0x40];
    int value;
    if (!data->m_idf.Open("RESOURCE\\WORLDS\\shells.idf"))
        return 0;
    for (int recordIndex = 0;; ++recordIndex)
    {
        if (!data->m_idf.FindField(recordIndex, "shelltypes"))
            break;
        sscanf(data->Field(recordIndex, "class"), "%d", &value);
        sprintf(name, "shell%d", value);
        sscanf(data->Field(recordIndex, "hull"), "%d", &value);
        sscanf(data->Field(recordIndex, "rigging"), "%d", &value);
        sscanf(data->Field(recordIndex, "crew"), "%d", &value);
        sscanf(data->Field(recordIndex, "weight"), "%d", &value);
        sscanf(data->Field(recordIndex, "buy"), "%d", &value);
        sscanf(data->Field(recordIndex, "sell"), "%d", &value);
        sscanf(data->Field(recordIndex, "rangeadjust"), "%d", &value);
        data->m_idf.FindField(recordIndex, "filename");
    }
    data->m_idf.Close();
    return 0;
}

int FantomsData::CheckNations()
{
    if (!m_idf.Open("RESOURCE\\WORLDS\\nations.idf"))
        return 0;

    m_nationCount = 0;

    while (1)
    {
        GAME_NATION *nation = &m_nations[m_nationCount];
        const char *name = m_idf.FindField(m_nationCount, "name");
        if (!name || !strlen(name))
            break;

        SetString(nation->m_name, name);
        SetString(nation->m_filename, m_idf.FindField(m_nationCount, "filename"));
        SetString(nation->m_text, m_idf.FindField(m_nationCount, "text"));
        SetString(nation->m_music, m_idf.FindField(m_nationCount, "music"));
        ++m_nationCount;
    }

    m_idf.Close();
    return m_nationCount;
}

int CheckCrew(FantomsData *data)
{
    char name[0x40];
    int value;
    if (!data->m_idf.Open("RESOURCE\\WORLDS\\crew.idf"))
        return 0;
    for (int recordIndex = 0;; ++recordIndex)
    {
        if (!data->m_idf.FindField(recordIndex, "crewtypes"))
            break;
        sscanf(data->Field(recordIndex, "class"), "%d", &value);
        sprintf(name, "crew%d", value);
        sscanf(data->Field(recordIndex, "buy"), "%d", &value);
    }
    data->m_idf.Close();
    return 0;
}

int FantomsData::CheckOfficers()
{
    if (!m_idf.Open("RESOURCE\\WORLDS\\officer.idf"))
        return 0;

    m_officerCount = 0;

    while (1)
    {
        GAME_OFFICER *officer = &m_officers[m_officerCount];
        memset(officer, 0, sizeof(GAME_OFFICER));

        const char *name = m_idf.FindField(m_officerCount, "name");
        if (!name)
            break;

        SetString(officer->m_name, name);
        sscanf(Field(m_officerCount, "class"), "%d", &officer->m_class);
        sscanf(Field(m_officerCount, "shipclass"), "%d", &officer->m_shipclass);
        sscanf(Field(m_officerCount, "gradation"), "%d", &officer->m_gradation);
        sscanf(Field(m_officerCount, "min"), "%d", &officer->m_min);
        sscanf(Field(m_officerCount, "max"), "%d", &officer->m_max);
        sscanf(Field(m_officerCount, "Salary"), "%d", &officer->m_salary);
        SetString(officer->m_text, m_idf.FindField(m_officerCount, "text"));
        SetString(officer->m_noExitsText, m_idf.FindField(m_officerCount, "no_exits_text"));
        sscanf(Field(m_officerCount, "filename"), "%s", officer->m_filename);
        ++m_officerCount;
    }

    m_idf.Close();
    return m_officerCount;
}
