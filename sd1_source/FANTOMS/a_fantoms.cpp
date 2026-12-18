#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "FANTOMS.h"

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    return new FANTOMS;
}

FANTOMS::~FANTOMS()
{
}

dword FANTOMS::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!m_api)
        return 0;
    m_data.LoadAll();
    return 1;
}

dword FANTOMS::Realize(dword delta)
{
    return 1;
}

void FANTOMS::LoadShipNames()
{
    FANTOMS_WORLD * world = (FANTOMS_WORLD *)m_api->v31();
    char path[256];
    int i = 0;
    while (i < FANTOMS_NATION_LIMIT)
    {
        m_data.m_nameCounts[i] = 0;
        if (world)
        {
            sprintf(path, "RESOURCE\\TEXTS\\%s\\GOODS\\NATIONS\\names_%s.txt",
                    world->name, m_data.m_nations[i].name);
            FILE * f = fopen(path, "r");
            if (f)
            {
                while (!feof(f))
                {
                    if (m_data.m_nameCounts[i] >= 639)
                        break;
                    m_data.m_names[i][m_data.m_nameCounts[i]].name[0] = 0;
                    fgets(m_data.m_names[i][m_data.m_nameCounts[i]].name, 96, f);
                    char * name = m_data.m_names[i][m_data.m_nameCounts[i]].name;
                    while (strlen(name) > 0 && name[strlen(name) - 1] < ' ')
                    {
                        name[strlen(name) - 1] = 0;
                    }
                    m_data.m_names[i][m_data.m_nameCounts[i]].used = 0;
                    ++m_data.m_nameCounts[i];
                }
                fclose(f);
                --m_data.m_nameCounts[i];
                if (m_data.m_nameCounts[i] < 0)
                    m_data.m_nameCounts[i] = 0;
            }
        }
        ++i;
    }
}

dword FANTOMS::GetShipName(int nation, char * result)
{
    if (result)
    {
        if (!(nation >= 0 || nation < FANTOMS_NATION_LIMIT) ||
            m_data.m_nameCounts[nation] <= 0)
        {
            *result = 0;
            return (dword)result;
        }

        int tries = 1;
        dword ret;
        while (1)
        {
            int index = rand() % m_data.m_nameCounts[nation];
            if (m_data.m_names[nation][index].used)
            {
                int count = tries++;
                if (count < 1024)
                    continue;
                strcpy(result,
                       m_data.m_names[nation][rand() % m_data.m_nameCounts[nation]].name);
                return 0;
            }
            m_data.m_names[nation][index].used = 1;
            char * name = m_data.m_names[nation][index].name;
            ret = strlen(name) + 1;
            strcpy(result, name);
            break;
        }
        return ret;
    }
    return 0;
}

void FANTOMS::LoadGoods()
{
    memset(m_goodsWeight, 0, sizeof(m_goodsWeight));
    memset(m_goodsType, 0, sizeof(m_goodsType));
    IDF idf;
    if (!idf.Open("resource\\worlds\\goods.idf"))
        return;
    for (int i = 0; i < idf.m_recordCount; ++i)
    {
        if (!idf.FindField(i, "name"))
            break;
        sscanf(idf.FindField(i, "type"), "%d", &m_goodsType[i]);
        sscanf(idf.FindField(i, "weight"), "%d", &m_goodsWeight[i]);
    }
    idf.Close();
}

int FANTOMS::CalcWeight(FantomShip * ship)
{
    int total = 0;
    if (!ship)
        return total;
    int i = 0;
    while (i < 128)
    {
        if (m_goodsType[i] != 1)
            total += m_goodsWeight[i] * ship->m_block4D4.goods[i];
        else
            total = (int)((float)m_goodsWeight[i] *
                          ship->m_block4D4.goods[i] *
                          g_fantoms_005 + total);
        ++i;
    }
    return total;
}

dword FANTOMS::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;
    FANTOMS_EVENT_MESSAGE * msg =
        (FANTOMS_EVENT_MESSAGE *)&message->reserved;
    if (message->head.type != 0x0E)
        return 1;

    int fantomNumber = 0;
    srand(GetTickCount());
    LoadShipNames();
    LoadGoods();

    FANTOMS_SHIP_SOURCE * owner = msg->owner;
    dword eventSize = msg->payloadSize;
    if (eventSize != 232)
        MessageBoxA(NULL, "MapEvent size dismatch in fantoms", "ERROR", 0);
    memcpy(&m_event, msg->payload, eventSize);
    if (!owner)
        return 0;

    for (int group = 0; group < 2; ++group)
    {
        if (m_event.m_nation[group] >= 0)
        {
            for (int slot = 23; slot >= 0; --slot)
            {
                if (m_event.m_ships[group * 24 + slot] >= 0)
                {
                    BOOL isLarge = slot < 12;
                    char name[64];
                    GetShipName(m_event.m_nation[group], name);
                    m_ships[m_shipIndex] = new FantomShip;
                    if (m_ships[m_shipIndex])
                    {
                        m_ships[m_shipIndex]->SetTables(owner->m_tableA, owner->m_tableB);
                        m_ships[m_shipIndex]->m_block08C.m_090 = owner->m_090;
                        m_ships[m_shipIndex]->m_block178.m_1C8 = m_event.m_nation[group];
                        m_ships[m_shipIndex]->m_block178.m_1C4 = 2;
                        char buffer[256];
                        sprintf(buffer, "fantom %d", fantomNumber++);
                        m_ships[m_shipIndex]->SetName(buffer);
                        FANTOMS_SHIP_RECORD * record =
                            &m_data.m_ships[m_event.m_ships[group * 24 + slot]];
                        strcpy(m_ships[m_shipIndex]->m_block4D4.filename, record->filename);
                        int shipClass = record->classId;
                        if (shipClass)
                        {
                            if (m_event.m_nation[group] == 0 && !isLarge &&
                                shipClass <= 3)
                            {
                                char temp[256];
                                sprintf(temp, "HMS %s", name);
                                strcpy(name, temp);
                            }
                            if (shipClass != 7)
                                strcpy(m_ships[m_shipIndex]->m_block4D4.shipName, name);
                            m_maxWeight = record->capacity;
                            m_ships[m_shipIndex]->m_block4D4.shipClass = shipClass;
                            int maxHp = record->hitpoint;
                            m_ships[m_shipIndex]->m_block4D4.maxHp = maxHp;
                            float hpScale = (m_event.m_00 == 9) ? 1.5f : 5.0f;
                            int hp = maxHp -
                                rand() % (int)((float)maxHp / hpScale);
                            m_ships[m_shipIndex]->m_block4D4.hp = hp;
                            m_ships[m_shipIndex]->m_block4D4.hpRatio =
                                (float)hp / (float)m_ships[m_shipIndex]->m_block4D4.maxHp;

                            int maxCrew = record->maxcrew;
                            int minCrew = record->mincrew;
                            m_ships[m_shipIndex]->m_block4D4.maxCrew = maxCrew;
                            m_ships[m_shipIndex]->m_block4D4.minCrew = minCrew;
                            float crewScale = (m_event.m_00 == 9) ? 1.5f : 4.0f;
                            int crew = maxCrew -
                                rand() % (int)((float)maxCrew / crewScale);
                            m_ships[m_shipIndex]->m_block4D4.crew = crew;
                            m_ships[m_shipIndex]->m_block4D4.crewRatio =
                                (float)crew / (float)m_ships[m_shipIndex]->m_block4D4.maxCrew;

                            strcpy(m_ships[m_shipIndex]->m_block4D4.cannonType, "Cannonballs");

                            int bombsBase = 256 / shipClass;
                            int rumBase = isLarge ? (256 / shipClass) :
                                (32 / shipClass);
                            float class15 = shipClass * g_fantoms_1p5;
                            float traitBase = g_fantoms_12 - class15;
                            int factor = 13 - owner->m_1CC;
                            if (factor < 1)
                                factor = 1;
                            for (int i = 0; i < 9; ++i)
                            {
                                m_ships[m_shipIndex]->m_block83C.traits[i] =
                                    (int)(traitBase -
                                          (float)(rand() % (factor / 3 + 1)));
                            }

                            int v52;
                            if (!isLarge)
                            {
                                int v207 = 32 / shipClass;
                                int count = v207 +
                                    rand() % (128 / shipClass + 1);
                                AddCargo(m_ships[m_shipIndex], "Planks", count);
                                count = v207 +
                                    rand() % (128 / shipClass + 1);
                                AddCargo(m_ships[m_shipIndex], "Sailcloth", count);
                                count = 2048 / shipClass +
                                    rand() % (1500 / shipClass + 1);
                                AddCargo(m_ships[m_shipIndex], "Cannonballs", count);
                                count = 1024 / shipClass +
                                    rand() % (1000 / shipClass + 1);
                                AddCargo(m_ships[m_shipIndex], "Grapes", count);
                                count = 512 / shipClass +
                                    rand() % (700 / shipClass + 1);
                                AddCargo(m_ships[m_shipIndex], "Knippels", count);
                                count = bombsBase +
                                    rand() % (bombsBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Bombs", count);
                                v52 = 7 - shipClass;
                                if (m_event.m_flag)
                                {
                                    int baseMoney = 100 * v52;
                                    int bonusMoney = rand() % (2101 - 300 * shipClass);
                                    int money = baseMoney + bonusMoney;
                                    m_ships[m_shipIndex]->AddSpecial("money", money);
                                }
                                else
                                {
                                    int baseMoney = 200 * v52;
                                    int bonusMoney = rand() % (3501 - 500 * shipClass);
                                    int money = baseMoney + bonusMoney;
                                    m_ships[m_shipIndex]->AddSpecial("money", money);
                                }
                            }
                            else
                            {
                                int v220 = 192 / shipClass;
                                int v199 = rumBase + 1;
                                int count = rand() % (rumBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Ebony", count);
                                count = rand() % v199;
                                AddCargo(m_ships[m_shipIndex], "Mahogany", count);
                                int v208 = 64 / shipClass;
                                count = rand() % (v208 + 1);
                                AddCargo(m_ships[m_shipIndex], "Planks", count);
                                count = rand() % (v208 + 1);
                                AddCargo(m_ships[m_shipIndex], "Sailcloth", count);
                                int v225 = 512 / shipClass;
                                count = 1024 / shipClass +
                                    rand() % (v225 + 1);
                                AddCargo(m_ships[m_shipIndex], "Cannonballs", count);
                                count = v225 + rand() % (v225 + 1);
                                AddCargo(m_ships[m_shipIndex], "Grapes", count);
                                count = bombsBase +
                                    rand() % (bombsBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Knippels", count);
                                count = v208 + rand() % (v208 + 1);
                                AddCargo(m_ships[m_shipIndex], "Bombs", count);
                                count = rand() % (v220 + 1);
                                AddCargo(m_ships[m_shipIndex], "Chocolate", count);
                                count = rand() % (v220 + 1) + rand() % 11;
                                AddCargo(m_ships[m_shipIndex], "Sugar", count);
                                count = rand() % v199;
                                AddCargo(m_ships[m_shipIndex], "Linen", count);
                                count = rand() % (v220 + 1) + rand() % 11;
                                AddCargo(m_ships[m_shipIndex], "Wine", count);
                                count = rand() % (v220 + 1);
                                AddCargo(m_ships[m_shipIndex], "Tabacco", count);
                                count = rand() % (v220 + 1);
                                AddCargo(m_ships[m_shipIndex], "Coffee", count);
                                count = rand() % (v220 + 1);
                                AddCargo(m_ships[m_shipIndex], "Wheat", count);
                                v52 = 7 - shipClass;
                                if (m_event.m_flag)
                                {
                                    int baseMoney = 400 * v52;
                                    int bonusMoney = rand() % (1401 - 200 * shipClass);
                                    int money = baseMoney + bonusMoney;
                                    m_ships[m_shipIndex]->AddSpecial("money", money);
                                }
                                else
                                {
                                    int baseMoney = 2000 * v52;
                                    int bonusMoney = rand() % (14001 - 2000 * shipClass);
                                    int money = baseMoney + bonusMoney;
                                    m_ships[m_shipIndex]->AddSpecial("money", money);
                                }
                            }

                            int rumCount = rand() % (rumBase + 1);
                            AddCargo(m_ships[m_shipIndex], "Rum", rumCount);

                            int hasGlass = 0;
                            if (shipClass <= 1)
                            {
                                int glassRoll = rand() % 200;
                                BOOL gotGlass = glassRoll > 150;
                                hasGlass = gotGlass;
                                m_ships[m_shipIndex]->AddSpecial("Superior Glass", gotGlass);
                            }
                            if (shipClass <= 2 && !hasGlass)
                            {
                                int glassRoll = rand() % 200;
                                BOOL gotGlass = glassRoll > 150;
                                hasGlass = gotGlass;
                                m_ships[m_shipIndex]->AddSpecial("Fine-crafted Glass", gotGlass);
                            }
                            if (shipClass <= 3 && !hasGlass)
                            {
                                int glassRoll = rand() % 200;
                                BOOL gotGlass = glassRoll > 150;
                                hasGlass = gotGlass;
                                m_ships[m_shipIndex]->AddSpecial("Good Glass", gotGlass);
                            }
                            if (shipClass <= 4 && !hasGlass)
                            {
                                int roll = rand();
                                BOOL ordinary = roll % 200 > 150;
                                m_ships[m_shipIndex]->AddSpecial("Ordinary Glass", ordinary);
                            }

                            int value = 2 * v52;
                            m_ships[m_shipIndex]->m_block178.m_1CC = value;
                            if (value < 1)
                                m_ships[m_shipIndex]->m_block178.m_1CC = 1;
                            m_ships[m_shipIndex]->m_block83C.traits[6] =
                                (int)((float)(rand() % 3 - 1) +
                                      (g_fantoms_9 - class15));
                            for (int j = 0; j < 9; ++j)
                            {
                                if (m_ships[m_shipIndex]->m_block83C.traits[j] < 0)
                                    m_ships[m_shipIndex]->m_block83C.traits[j] = 0;
                                if (m_ships[m_shipIndex]->m_block83C.traits[j] > 9)
                                    m_ships[m_shipIndex]->m_block83C.traits[j] = 9;
                            }
                            if (m_ships[m_shipIndex]->m_block83C.traits[6] < 1)
                                m_ships[m_shipIndex]->m_block83C.traits[6] = 1;
                            m_ships[m_shipIndex]->m_0AC = 3;
                            (VAPI_EVENT_OF(m_api))(m_api, 2001,
                                m_api->v42("sea_sector", 0), m_04, "l",
                                m_ships[m_shipIndex]);
                        }
                    }
                }
            }
        }
    }
    return 1;
}
