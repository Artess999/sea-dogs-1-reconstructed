#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "FANTOMS.h"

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

int FantomsData::CheckShips()
{
    m_maxShipClass = -1;

    if (!m_idf.Open("RESOURCE\\WORLDS\\ships.idf"))
        return 0;

    m_shipCount = 0;
    memset(m_ships, 0, 0x3800);

    while (1)
    {
        FANTOMS_SHIP_RECORD * ship = &m_ships[m_shipCount];

        if (!m_idf.FindField(m_shipCount, "class"))
            break;

        sscanf(Field(m_shipCount, "class"), "%d", &ship->classId);
        sscanf(Field(m_shipCount, "name"), "%d", &ship->nameId);
        SetString(ship->type, m_idf.FindField(m_shipCount, "type"));
        sscanf(Field(m_shipCount, "capacity"), "%d", &ship->capacity);
        sscanf(Field(m_shipCount, "maxcrew"), "%d", &ship->maxcrew);
        sscanf(Field(m_shipCount, "mincrew"), "%d", &ship->mincrew);
        sscanf(Field(m_shipCount, "length"), "%d", &ship->length);
        sscanf(Field(m_shipCount, "speedrate"), "%f", &ship->speedrate);
        sscanf(Field(m_shipCount, "turnrate"), "%f", &ship->turnrate);
        sscanf(Field(m_shipCount, "hitpoint"), "%d", &ship->hitpoint);
        sscanf(Field(m_shipCount, "draft"), "%d,%d",
               &ship->draft[0], &ship->draft[1]);
        sscanf(Field(m_shipCount, "damagemin"), "%d", &ship->damagemin);
        sscanf(Field(m_shipCount, "cannonback"), "%d,%d,%d",
               &ship->cannonback[0], &ship->cannonback[1],
               &ship->cannonback[2]);
        sscanf(Field(m_shipCount, "cannonforward"), "%d",
               &ship->cannonforward);
        sscanf(Field(m_shipCount, "cannonstotal"), "%d",
               &ship->cannonstotal);
        sscanf(Field(m_shipCount, "buyprice"), "%d", &ship->buyprice);
        sscanf(Field(m_shipCount, "sellprice"), "%d", &ship->sellprice);
        sscanf(Field(m_shipCount, "weapon_type"), "%d", &ship->weaponType);
        sscanf(Field(m_shipCount, "deckcannons"), "%d,%d,%d",
               &ship->deckcannons[0], &ship->deckcannons[1],
               &ship->deckcannons[2]);
        SetString(ship->filename,
                  m_idf.FindField(m_shipCount, "filename"));

        for (int i = 0; i < 3; ++i)
        {
            if (ship->deckcannons[i])
                ++ship->deckcannonsCount;
        }

        if (ship->classId > m_maxShipClass)
            m_maxShipClass = ship->classId;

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
        FANTOMS_CANNON_RECORD * cannon = &m_cannons[m_cannonCount];

        const char * name = m_idf.FindField(m_cannonCount, "name");
        if (!name)
            break;

        SetString(cannon->name, name);
        SetString(cannon->filename, Field(m_cannonCount, "filename"));
        sscanf(Field(m_cannonCount, "firerange"), "%d",
               &cannon->firerange);
        sscanf(Field(m_cannonCount, "damage"), "%f", &cannon->damage);
        sscanf(Field(m_cannonCount, "reloadtime"), "%d",
               &cannon->reloadtime);
        sscanf(Field(m_cannonCount, "weight"), "%d", &cannon->weight);
        sscanf(Field(m_cannonCount, "price"), "%d", &cannon->price);
        sscanf(Field(m_cannonCount, "params"), "%d,%d,%d,%d,%d",
               &cannon->params[0], &cannon->params[1], &cannon->params[2],
               &cannon->params[3], &cannon->params[4]);
        SetString(cannon->filename,
                  m_idf.FindField(m_cannonCount, "filename"));
        ++m_cannonCount;
    }

    m_idf.Close();
    return m_cannonCount;
}

int CheckShells(FantomsData * data)
{
    char name[0x40];
    int value;
    if (!data->m_idf.Open("RESOURCE\\WORLDS\\shells.idf"))
        return 0;
    for (int i = 0; ; ++i)
    {
        if (!data->m_idf.FindField(i, "shelltypes"))
            break;
        sscanf(data->Field(i, "class"), "%d", &value);
        sprintf(name, "shell%d", value);
        sscanf(data->Field(i, "hull"), "%d", &value);
        sscanf(data->Field(i, "rigging"), "%d", &value);
        sscanf(data->Field(i, "crew"), "%d", &value);
        sscanf(data->Field(i, "weight"), "%d", &value);
        sscanf(data->Field(i, "buy"), "%d", &value);
        sscanf(data->Field(i, "sell"), "%d", &value);
        sscanf(data->Field(i, "rangeadjust"), "%d", &value);
        data->m_idf.FindField(i, "filename");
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
        FANTOMS_NATION_RECORD * nation = &m_nations[m_nationCount];
        const char * name = m_idf.FindField(m_nationCount, "name");
        if (!name || !strlen(name))
            break;

        SetString(nation->name, name);
        SetString(nation->filename,
                  m_idf.FindField(m_nationCount, "filename"));
        SetString(nation->text, m_idf.FindField(m_nationCount, "text"));
        SetString(nation->music, m_idf.FindField(m_nationCount, "music"));
        ++m_nationCount;
    }

    m_idf.Close();
    return m_nationCount;
}

int CheckCrew(FantomsData * data)
{
    char name[0x40];
    int value;
    if (!data->m_idf.Open("RESOURCE\\WORLDS\\crew.idf"))
        return 0;
    for (int i = 0; ; ++i)
    {
        if (!data->m_idf.FindField(i, "crewtypes"))
            break;
        sscanf(data->Field(i, "class"), "%d", &value);
        sprintf(name, "crew%d", value);
        sscanf(data->Field(i, "buy"), "%d", &value);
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
        FANTOMS_OFFICER_RECORD * officer = &m_officers[m_officerCount];
        memset(officer, 0, sizeof(FANTOMS_OFFICER_RECORD));

        const char * name = m_idf.FindField(m_officerCount, "name");
        if (!name)
            break;

        SetString(officer->name, name);
        sscanf(Field(m_officerCount, "class"), "%d", &officer->classId);
        sscanf(Field(m_officerCount, "shipclass"), "%d",
               &officer->shipclass);
        sscanf(Field(m_officerCount, "gradation"), "%d",
               &officer->gradation);
        sscanf(Field(m_officerCount, "min"), "%d", &officer->minValue);
        sscanf(Field(m_officerCount, "max"), "%d", &officer->maxValue);
        sscanf(Field(m_officerCount, "Salary"), "%d", &officer->salary);
        SetString(officer->text, m_idf.FindField(m_officerCount, "text"));
        SetString(officer->noExitsText,
                  m_idf.FindField(m_officerCount, "no_exits_text"));
        sscanf(Field(m_officerCount, "filename"), "%s", officer->filename);
        ++m_officerCount;
    }

    m_idf.Close();
    return m_officerCount;
}
