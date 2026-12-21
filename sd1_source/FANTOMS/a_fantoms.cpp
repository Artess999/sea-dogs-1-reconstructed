#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "FANTOMS.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new FANTOMS;
}

FANTOMS::~FANTOMS()
{
}

dword FANTOMS::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!m_api)
        return 0;
    m_data.LoadAll();
    return 1;
}

dword FANTOMS::Execute(dword delta)
{
    return 1;
}

void FANTOMS::LoadShipNames()
{
    FANTOMS_WORLD *world = (FANTOMS_WORLD *)m_api->GetGameConfig();
    char filePath[256];
    int nationIndex = 0;
    while (nationIndex < FANTOMS_NATION_LIMIT)
    {
        m_data.m_nameCounts[nationIndex] = 0;
        if (world)
        {
            sprintf(filePath, "RESOURCE\\TEXTS\\%s\\GOODS\\NATIONS\\names_%s.txt", world->name,
                    m_data.m_nations[nationIndex].name);
            FILE *file = fopen(filePath, "r");
            if (file)
            {
                while (!feof(file))
                {
                    if (m_data.m_nameCounts[nationIndex] >= 639)
                        break;
                    m_data.m_names[nationIndex][m_data.m_nameCounts[nationIndex]].name[0] = 0;
                    fgets(m_data.m_names[nationIndex][m_data.m_nameCounts[nationIndex]].name, 96, file);
                    char *entryName = m_data.m_names[nationIndex][m_data.m_nameCounts[nationIndex]].name;
                    while (strlen(entryName) > 0 && entryName[strlen(entryName) - 1] < ' ')
                    {
                        entryName[strlen(entryName) - 1] = 0;
                    }
                    m_data.m_names[nationIndex][m_data.m_nameCounts[nationIndex]].used = 0;
                    ++m_data.m_nameCounts[nationIndex];
                }
                fclose(file);
                --m_data.m_nameCounts[nationIndex];
                if (m_data.m_nameCounts[nationIndex] < 0)
                    m_data.m_nameCounts[nationIndex] = 0;
            }
        }
        ++nationIndex;
    }
}

dword FANTOMS::GetShipName(int nation, char *result)
{
    if (result)
    {
        if (!(nation >= 0 || nation < FANTOMS_NATION_LIMIT) || m_data.m_nameCounts[nation] <= 0)
        {
            *result = 0;
            return (dword)result;
        }

        int attempts = 1;
        while (1)
        {
            int nameIndex = rand() % m_data.m_nameCounts[nation];
            if (m_data.m_names[nation][nameIndex].used)
            {
                int attempt = attempts++;
                if (attempt < 1024)
                    continue;
                strcpy(result, m_data.m_names[nation][rand() % m_data.m_nameCounts[nation]].name);
                return 0;
            }
            m_data.m_names[nation][nameIndex].used = 1;
            strcpy(result, m_data.m_names[nation][nameIndex].name);
            break;
        }
    }
}

void FANTOMS::LoadGoods()
{
    memset(m_goodsWeight, 0, sizeof(m_goodsWeight));
    memset(m_goodsType, 0, sizeof(m_goodsType));
    IDF idf;
    if (!idf.Open("resource\\worlds\\goods.idf"))
        return;
    for (int recordIndex = 0; recordIndex < idf.m_recordCount; ++recordIndex)
    {
        if (!idf.FindField(recordIndex, "name"))
            break;
        sscanf(idf.FindField(recordIndex, "type"), "%d", &m_goodsType[recordIndex]);
        sscanf(idf.FindField(recordIndex, "weight"), "%d", &m_goodsWeight[recordIndex]);
    }
    idf.Close();
}

int FANTOMS::CalcWeight(FantomShip *ship)
{
    int totalWeight = 0;
    if (!ship)
        return totalWeight;
    int goodsIndex = 0;
    while (goodsIndex < 128)
    {
        if (m_goodsType[goodsIndex] != 1)
            totalWeight += m_goodsWeight[goodsIndex] * ship->m_stats.goods[goodsIndex];
        else
            totalWeight =
                (int)((float)m_goodsWeight[goodsIndex] * ship->m_stats.goods[goodsIndex] * g_lightGoodsWeightFactor
                      + totalWeight);
        ++goodsIndex;
    }
    return totalWeight;
}

dword FANTOMS::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;
    FANTOMS_EVENT_MESSAGE *eventMessage = (FANTOMS_EVENT_MESSAGE *)&((MESSAGE_CURSOR *)pData)->payload.word.word0;
    if (((MESSAGE_CURSOR *)pData)->head.type != 0x0E)
        return 1;

    int fantomNumber = 0;
    srand(GetTickCount());
    LoadShipNames();
    LoadGoods();

    FANTOMS_SHIP_SOURCE *owner = eventMessage->owner;
    dword eventSize = eventMessage->payloadSize;
    if (eventSize != 232)
        MessageBoxA(NULL, "MapEvent size dismatch in fantoms", "ERROR", 0);
    memcpy(&m_event, eventMessage->payload, eventSize);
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
                    char shipName[64];
                    GetShipName(m_event.m_nation[group], shipName);
                    m_ships[m_shipIndex] = new FantomShip;
                    if (m_ships[m_shipIndex])
                    {
                        m_ships[m_shipIndex]->SetTables(owner->m_goodsTable, owner->m_specialTable);
                        m_ships[m_shipIndex]->unk_block08C.m_pMarqueStates = owner->m_pMarqueStates;
                        m_ships[m_shipIndex]->m_shipInfo.m_nation = m_event.m_nation[group];
                        m_ships[m_shipIndex]->m_shipInfo.unk_1C4 = 2;
                        char nameBuffer[256];
                        sprintf(nameBuffer, "fantom %d", fantomNumber++);
                        m_ships[m_shipIndex]->SetName(nameBuffer);
                        FANTOMS_SHIP_RECORD *shipRecord = &m_data.m_ships[m_event.m_ships[group * 24 + slot]];
                        strcpy(m_ships[m_shipIndex]->m_stats.filename, shipRecord->filename);
                        int shipClass = shipRecord->classId;
                        if (shipClass)
                        {
                            if (m_event.m_nation[group] == 0 && !isLarge && shipClass <= 3)
                            {
                                char prefixedName[256];
                                sprintf(prefixedName, "HMS %s", shipName);
                                strcpy(shipName, prefixedName);
                            }
                            if (shipClass != 7)
                                strcpy(m_ships[m_shipIndex]->m_stats.shipName, shipName);
                            m_maxWeight = shipRecord->capacity;
                            m_ships[m_shipIndex]->m_stats.shipClass = shipClass;
                            int maxHp = shipRecord->hitpoint;
                            m_ships[m_shipIndex]->m_stats.maxHp = maxHp;
                            float hpScale = (m_event.unk_00 == 9) ? 1.5f : 5.0f;
                            int hp = maxHp - rand() % (int)((float)maxHp / hpScale);
                            m_ships[m_shipIndex]->m_stats.hp = hp;
                            m_ships[m_shipIndex]->m_stats.hpRatio =
                                (float)hp / (float)m_ships[m_shipIndex]->m_stats.maxHp;

                            int maxCrew = shipRecord->maxcrew;
                            int minCrew = shipRecord->mincrew;
                            m_ships[m_shipIndex]->m_stats.maxCrew = maxCrew;
                            m_ships[m_shipIndex]->m_stats.minCrew = minCrew;
                            float crewScale = (m_event.unk_00 == 9) ? 1.5f : 4.0f;
                            int crew = maxCrew - rand() % (int)((float)maxCrew / crewScale);
                            m_ships[m_shipIndex]->m_stats.crew = crew;
                            m_ships[m_shipIndex]->m_stats.crewRatio =
                                (float)crew / (float)m_ships[m_shipIndex]->m_stats.maxCrew;

                            strcpy(m_ships[m_shipIndex]->m_stats.cannonType, "Cannonballs");

                            int bombsBase = 256 / shipClass;
                            int rumBase = isLarge ? (256 / shipClass) : (32 / shipClass);
                            float classTraitScale = shipClass * g_traitClassFactor;
                            float traitBase = g_baseTraitValue - classTraitScale;
                            int traitFactor = 13 - owner->m_rankNum;
                            if (traitFactor < 1)
                                traitFactor = 1;
                            for (int traitIndex = 0; traitIndex < 9; ++traitIndex)
                            {
                                m_ships[m_shipIndex]->m_traits.traits[traitIndex] =
                                    (int)(traitBase - (float)(rand() % (traitFactor / 3 + 1)));
                            }

                            int classBonus;
                            if (!isLarge)
                            {
                                int smallCargoBase = 32 / shipClass;
                                int count = smallCargoBase + rand() % (128 / shipClass + 1);
                                AddCargo(m_ships[m_shipIndex], "Planks", count);
                                count = smallCargoBase + rand() % (128 / shipClass + 1);
                                AddCargo(m_ships[m_shipIndex], "Sailcloth", count);
                                count = 2048 / shipClass + rand() % (1500 / shipClass + 1);
                                AddCargo(m_ships[m_shipIndex], "Cannonballs", count);
                                count = 1024 / shipClass + rand() % (1000 / shipClass + 1);
                                AddCargo(m_ships[m_shipIndex], "Grapes", count);
                                count = 512 / shipClass + rand() % (700 / shipClass + 1);
                                AddCargo(m_ships[m_shipIndex], "Knippels", count);
                                count = bombsBase + rand() % (bombsBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Bombs", count);
                                classBonus = 7 - shipClass;
                                if (m_event.m_flag)
                                {
                                    int baseMoney = 100 * classBonus;
                                    int bonusMoney = rand() % (2101 - 300 * shipClass);
                                    int money = baseMoney + bonusMoney;
                                    m_ships[m_shipIndex]->AddSpecial("money", money);
                                }
                                else
                                {
                                    int baseMoney = 200 * classBonus;
                                    int bonusMoney = rand() % (3501 - 500 * shipClass);
                                    int money = baseMoney + bonusMoney;
                                    m_ships[m_shipIndex]->AddSpecial("money", money);
                                }
                            }
                            else
                            {
                                int luxuryCargoBase = 192 / shipClass;
                                int rumVariety = rumBase + 1;
                                int count = rand() % (rumBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Ebony", count);
                                count = rand() % rumVariety;
                                AddCargo(m_ships[m_shipIndex], "Mahogany", count);
                                int plankBase = 64 / shipClass;
                                count = rand() % (plankBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Planks", count);
                                count = rand() % (plankBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Sailcloth", count);
                                int grapeBase = 512 / shipClass;
                                count = 1024 / shipClass + rand() % (grapeBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Cannonballs", count);
                                count = grapeBase + rand() % (grapeBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Grapes", count);
                                count = bombsBase + rand() % (bombsBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Knippels", count);
                                count = plankBase + rand() % (plankBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Bombs", count);
                                count = rand() % (luxuryCargoBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Chocolate", count);
                                count = rand() % (luxuryCargoBase + 1) + rand() % 11;
                                AddCargo(m_ships[m_shipIndex], "Sugar", count);
                                count = rand() % rumVariety;
                                AddCargo(m_ships[m_shipIndex], "Linen", count);
                                count = rand() % (luxuryCargoBase + 1) + rand() % 11;
                                AddCargo(m_ships[m_shipIndex], "Wine", count);
                                count = rand() % (luxuryCargoBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Tabacco", count);
                                count = rand() % (luxuryCargoBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Coffee", count);
                                count = rand() % (luxuryCargoBase + 1);
                                AddCargo(m_ships[m_shipIndex], "Wheat", count);
                                classBonus = 7 - shipClass;
                                if (m_event.m_flag)
                                {
                                    int baseMoney = 400 * classBonus;
                                    int bonusMoney = rand() % (1401 - 200 * shipClass);
                                    int money = baseMoney + bonusMoney;
                                    m_ships[m_shipIndex]->AddSpecial("money", money);
                                }
                                else
                                {
                                    int baseMoney = 2000 * classBonus;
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

                            int statValue = 2 * classBonus;
                            m_ships[m_shipIndex]->m_shipInfo.m_rankNum = statValue;
                            if (statValue < 1)
                                m_ships[m_shipIndex]->m_shipInfo.m_rankNum = 1;
                            m_ships[m_shipIndex]->m_traits.traits[6] =
                                (int)((float)(rand() % 3 - 1) + (g_maxTraitValue - classTraitScale));
                            for (int clampIndex = 0; clampIndex < 9; ++clampIndex)
                            {
                                if (m_ships[m_shipIndex]->m_traits.traits[clampIndex] < 0)
                                    m_ships[m_shipIndex]->m_traits.traits[clampIndex] = 0;
                                if (m_ships[m_shipIndex]->m_traits.traits[clampIndex] > 9)
                                    m_ships[m_shipIndex]->m_traits.traits[clampIndex] = 9;
                            }
                            if (m_ships[m_shipIndex]->m_traits.traits[6] < 1)
                                m_ships[m_shipIndex]->m_traits.traits[6] = 1;
                            m_ships[m_shipIndex]->unk_0AC = 3;
                            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 2001, m_api->FindEntityByName("sea_sector", 0), m_id,
                                                          "l", m_ships[m_shipIndex]);
                        }
                    }
                }
            }
        }
    }
    return 1;
}
