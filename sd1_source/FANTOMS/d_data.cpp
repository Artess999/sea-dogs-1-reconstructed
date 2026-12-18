#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "FANTOMS.h"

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

        const char * value = m_idf.FindField(m_shipCount, "type");
        if (ship)
        {
            if (value)
                strcpy(ship->type, value);
            else
                ship->type[0] = 0;
        }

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

        value = m_idf.FindField(m_shipCount, "filename");
        if (ship)
        {
            if (value)
                strcpy(ship->filename, value);
            else
                ship->filename[0] = 0;
        }

        int count = 0;
        for (int i = 0; i < 3; ++i)
        {
            if (ship->deckcannons[i])
                ++count;
        }
        ship->deckcannonsCount = count;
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

    for (m_cannonCount = 0; ; ++m_cannonCount)
    {
        FANTOMS_CANNON_RECORD * cannon = &m_cannons[m_cannonCount];
        const char * value = m_idf.FindField(m_cannonCount, "name");
        if (!value)
            break;
        if (cannon)
            strcpy(cannon->name, value);

        value = Field(m_cannonCount, "filename");
        if (cannon)
        {
            if (value)
                strcpy(cannon->filename, value);
            else
                cannon->filename[0] = 0;
        }

        sscanf(Field(m_cannonCount, "firerange"), "%d", &cannon->firerange);
        sscanf(Field(m_cannonCount, "damage"), "%f", &cannon->damage);
        sscanf(Field(m_cannonCount, "reloadtime"), "%d",
               &cannon->reloadtime);
        sscanf(Field(m_cannonCount, "weight"), "%d", &cannon->weight);
        sscanf(Field(m_cannonCount, "price"), "%d", &cannon->price);
        sscanf(Field(m_cannonCount, "params"), "%d,%d,%d,%d,%d",
               &cannon->params[0], &cannon->params[1], &cannon->params[2],
               &cannon->params[3], &cannon->params[4]);

        value = m_idf.FindField(m_cannonCount, "filename");
        if (cannon)
        {
            if (value)
                strcpy(cannon->filename, value);
            else
                cannon->filename[0] = 0;
        }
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

    for (m_nationCount = 0; ; ++m_nationCount)
    {
        FANTOMS_NATION_RECORD * nation = &m_nations[m_nationCount];
        const char * value = m_idf.FindField(m_nationCount, "name");
        if (!value || !strlen(value))
            break;
        if (nation)
            strcpy(nation->name, value);

        value = m_idf.FindField(m_nationCount, "filename");
        if (nation)
        {
            if (value)
                strcpy(nation->filename, value);
            else
                nation->filename[0] = 0;
        }

        value = m_idf.FindField(m_nationCount, "text");
        if (nation)
        {
            if (value)
                strcpy(nation->text, value);
            else
                nation->text[0] = 0;
        }

        value = m_idf.FindField(m_nationCount, "music");
        if (nation)
        {
            if (value)
                strcpy(nation->music, value);
            else
                nation->music[0] = 0;
        }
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

    for (m_officerCount = 0; ; ++m_officerCount)
    {
        FANTOMS_OFFICER_RECORD * officer = &m_officers[m_officerCount];
        memset(officer, 0, sizeof(FANTOMS_OFFICER_RECORD));
        const char * value = m_idf.FindField(m_officerCount, "name");
        if (!value)
            break;
        if (officer)
            strcpy(officer->name, value);

        sscanf(Field(m_officerCount, "class"), "%d", &officer->classId);
        sscanf(Field(m_officerCount, "shipclass"), "%d",
               &officer->shipclass);
        sscanf(Field(m_officerCount, "gradation"), "%d",
               &officer->gradation);
        sscanf(Field(m_officerCount, "min"), "%d", &officer->minValue);
        sscanf(Field(m_officerCount, "max"), "%d", &officer->maxValue);
        sscanf(Field(m_officerCount, "Salary"), "%d", &officer->salary);

        value = m_idf.FindField(m_officerCount, "text");
        if (officer)
        {
            if (value)
                strcpy(officer->text, value);
            else
                officer->text[0] = 0;
        }

        value = m_idf.FindField(m_officerCount, "no_exits_text");
        if (officer)
        {
            if (value)
                strcpy(officer->noExitsText, value);
            else
                officer->noExitsText[0] = 0;
        }

        sscanf(Field(m_officerCount, "filename"), "%s", officer->filename);
    }
    m_idf.Close();
    return m_officerCount;
}
