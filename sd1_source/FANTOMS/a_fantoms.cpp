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

BOOL FANTOMS::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!m_api)
        return 0;
    m_data.LoadAll();
    return 1;
}

long FANTOMS::Execute(dword delta)
{
    return 1;
}

void FANTOMS::LoadShipNames()
{
    ENGINE_CONFIG *world = (ENGINE_CONFIG *)m_api->GetGameConfig();
    char filePath[FANTOMS_PATH_CAPACITY];
    int nationIndex = 0;
    while (nationIndex < FANTOMS_NATION_LIMIT)
    {
        m_data.m_nameCounts[nationIndex] = 0;
        if (world)
        {
            sprintf(filePath, "RESOURCE\\TEXTS\\%s\\GOODS\\NATIONS\\names_%s.txt", world->language,
                    m_data.m_nations[nationIndex].m_name);
            FILE *file = fopen(filePath, "r");
            if (file)
            {
                while (m_data.m_nameCounts[nationIndex] < FANTOMS_NAME_ROWS)
                {
                    int nameRow = m_data.m_nameCounts[nationIndex];
                    m_data.m_names[nationIndex][nameRow].name[0] = 0;
                    if (!fgets(m_data.m_names[nationIndex][nameRow].name, FANTOMS_NAME_CAPACITY, file))
                    {
                        break;
                    }
                    char *entryName = m_data.m_names[nationIndex][nameRow].name;
                    while (strlen(entryName) > 0 && entryName[strlen(entryName) - 1] < ' ')
                        entryName[strlen(entryName) - 1] = 0;
                    if (!entryName[0])
                    {
                        continue;
                    }
                    m_data.m_names[nationIndex][nameRow].used = 0;
                    ++m_data.m_nameCounts[nationIndex];
                }
                fclose(file);
            }
        }
        ++nationIndex;
    }
}

dword FANTOMS::GetShipName(int nation, char *shipName)
{
    if (shipName)
    {
        if (nation < 0 || nation >= FANTOMS_NATION_LIMIT || m_data.m_nameCounts[nation] <= 0)
        {
            *shipName = 0;
            return (dword)shipName;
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
                strncpy(
                    shipName,
                    m_data.m_names[nation][rand() % m_data.m_nameCounts[nation]].name,
                    FANTOMS_CHECK_NAME_CAPACITY - 1);
                shipName[FANTOMS_CHECK_NAME_CAPACITY - 1] = 0;
                return 0;
            }
            m_data.m_names[nation][nameIndex].used = 1;
            strncpy(shipName, m_data.m_names[nation][nameIndex].name, FANTOMS_CHECK_NAME_CAPACITY - 1);
            shipName[FANTOMS_CHECK_NAME_CAPACITY - 1] = 0;
            return 1;
        }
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
    for (int recordIndex = 0; recordIndex < idf.m_recordCount && recordIndex < FANTOMS_GOODS_LIMIT; ++recordIndex)
    {
        if (!idf.FindField(recordIndex, "name"))
            break;
        sscanf(idf.FindField(recordIndex, "type"), "%d", &m_goodsType[recordIndex]);
        sscanf(idf.FindField(recordIndex, "weight"), "%d", &m_goodsWeight[recordIndex]);
    }
    idf.Close();
}

int FANTOMS::CalcWeight(PLAYER *ship)
{
    int totalWeight = 0;
    if (!ship)
        return totalWeight;
    int goodsIndex = 0;
    while (goodsIndex < (int)(FANTOMS_GOODS_LIMIT))
    {
        if (m_goodsType[goodsIndex] != GOODS_TYPE_AMMUNITION)
            totalWeight += m_goodsWeight[goodsIndex] * ship->m_ship.m_goods[goodsIndex];
        else
            totalWeight =
                (int)((float)m_goodsWeight[goodsIndex] * ship->m_ship.m_goods[goodsIndex] * g_lightGoodsWeightFactor
                      + totalWeight);
        ++goodsIndex;
    }
    return totalWeight;
}

long FANTOMS::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;
    dword *cursor = &((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
    if (((MESSAGE_CURSOR *)pData)->head.type != MSG_ENGINE_SET_DATA)
        return 1;

    int fantomNumber = 0;
    srand(GetTickCount());
    LoadShipNames();
    LoadGoods();

    PLAYER *owner = (PLAYER *)*cursor++;
    dword eventSize = *cursor++;
    if (eventSize != sizeof(m_event))
    {
        return 0;
    }
    memcpy(&m_event, cursor, sizeof(m_event));
    if (!owner)
        return 0;

    m_shipIndex = 0;
    for (int group = 0; group < (int)(FANTOMS_EVENT_GROUP_COUNT); ++group)
    {
        if (m_event.m_nation[group] >= 0 && m_event.m_nation[group] < FANTOMS_NATION_LIMIT)
        {
            for (int slot = 23; slot >= 0; --slot)
            {
                if (m_event.m_ships[group][slot] >= 0)
                {
                    if (m_shipIndex >= FANTOMS_ACTIVE_SHIP_CAPACITY)
                    {
                        continue;
                    }
                    int recordIndex = m_event.m_ships[group][slot];
                    if (recordIndex >= m_data.m_shipCount)
                    {
                        continue;
                    }
                    BOOL isLarge = slot < 12;
                    char shipName[FANTOMS_CHECK_NAME_CAPACITY];
                    GetShipName(m_event.m_nation[group], shipName);
                    m_ships[m_shipIndex] = new PLAYER;
                    if (m_ships[m_shipIndex])
                    {
                        m_ships[m_shipIndex]->SetTables(owner->m_goodsNames, owner->m_itemNames);
                        m_ships[m_shipIndex]->m_pointers.m_pMarqueStates = owner->m_pointers.m_pMarqueStates;
                        m_ships[m_shipIndex]->m_profile.m_nation = m_event.m_nation[group];
                        m_ships[m_shipIndex]->m_profile.m_isPlayer = PLAYER_KIND_AI;
                        char nameBuffer[FANTOMS_PATH_CAPACITY];
                        sprintf(nameBuffer, "fantom %d", fantomNumber++);
                        m_ships[m_shipIndex]->SetName(nameBuffer);
                        strncpy(
                            m_ships[m_shipIndex]->m_ship.m_model,
                            m_data.m_ships[recordIndex].m_filename,
                            sizeof(m_ships[m_shipIndex]->m_ship.m_model) - 1);
                        m_ships[m_shipIndex]->m_ship.m_model[sizeof(m_ships[m_shipIndex]->m_ship.m_model) - 1] = 0;
                        int shipClass = m_data.m_ships[recordIndex].m_class;
                        if (shipClass)
                        {
                            if (m_event.m_nation[group] == NATION_ENGLAND && !isLarge && shipClass <= 3)
                            {
                                char prefixedName[FANTOMS_PATH_CAPACITY];
                                sprintf(prefixedName, "HMS %s", shipName);
                                strncpy(shipName, prefixedName, sizeof(shipName) - 1);
                                shipName[sizeof(shipName) - 1] = 0;
                            }
                            if (shipClass != SHIP_CLASS_BOAT)
                            {
                                strncpy(
                                    m_ships[m_shipIndex]->m_ship.m_shipName,
                                    shipName,
                                    sizeof(m_ships[m_shipIndex]->m_ship.m_shipName) - 1);
                                m_ships[m_shipIndex]
                                    ->m_ship.m_shipName[sizeof(m_ships[m_shipIndex]->m_ship.m_shipName) - 1] = 0;
                            }
                            m_maxWeight = m_data.m_ships[recordIndex].m_capacity;
                            m_ships[m_shipIndex]->m_ship.m_shipClass = shipClass;
                            int maxHp = m_data.m_ships[recordIndex].m_hitpoint;
                            m_ships[m_shipIndex]->m_ship.m_hullMax = maxHp;
                            float scale = 5.0f;
                            if (m_event.m_eventType == MAP_MESSAGE_WAR)
                                scale = 1.5f;
                            int hp = maxHp - rand() % (int)((float)maxHp / scale);
                            m_ships[m_shipIndex]->m_ship.m_hullCur = hp;
                            m_ships[m_shipIndex]->m_ship.m_hullRatio =
                                (float)hp / (float)m_ships[m_shipIndex]->m_ship.m_hullMax;

                            int minCrew = m_data.m_ships[recordIndex].m_mincrew;
                            int maxCrew = m_data.m_ships[recordIndex].m_maxcrew;
                            m_ships[m_shipIndex]->m_ship.m_minCrew = minCrew;
                            scale = 4.0f;
                            if (m_event.m_eventType == MAP_MESSAGE_WAR)
                                scale = 1.5f;
                            m_ships[m_shipIndex]->m_ship.m_crewMax = maxCrew;
                            int crew = maxCrew - rand() % (int)((float)maxCrew / scale);
                            m_ships[m_shipIndex]->m_ship.m_crewCur = crew;
                            m_ships[m_shipIndex]->m_ship.m_crewRatio =
                                (float)crew / (float)m_ships[m_shipIndex]->m_ship.m_crewMax;

                            strcpy(m_ships[m_shipIndex]->m_ship.m_ammoName, "Cannonballs");

                            int bombsBase = 256 / shipClass;
                            int rumBase = bombsBase;
                            if (!isLarge)
                                rumBase = 32 / shipClass;
                            float classTraitScale = shipClass * g_traitClassFactor;
                            float traitBase = g_baseTraitValue - classTraitScale;
                            for (int traitIndex = 0; traitIndex < (int)(PLAYER_STATS_COUNT); ++traitIndex)
                            {
                                int traitFactor = 13 - owner->m_profile.m_rankNum;
                                if (traitFactor < 1)
                                    traitFactor = 1;
                                m_ships[m_shipIndex]->m_block.m_stats[traitIndex] =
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
                                if (!m_event.m_flag)
                                {
                                    classBonus = 7 - shipClass;
                                    m_ships[m_shipIndex]->AddSpecial("money", 200 * classBonus
                                                                                  + rand() % (3501 - 500 * shipClass));
                                }
                                else
                                {
                                    classBonus = 7 - shipClass;
                                    m_ships[m_shipIndex]->AddSpecial("money", 100 * classBonus
                                                                                  + rand() % (2101 - 300 * shipClass));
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
                                if (!m_event.m_flag)
                                {
                                    classBonus = 7 - shipClass;
                                    m_ships[m_shipIndex]->AddSpecial(
                                        "money", 2000 * classBonus + rand() % (14001 - 2000 * shipClass));
                                }
                                else
                                {
                                    classBonus = 7 - shipClass;
                                    m_ships[m_shipIndex]->AddSpecial("money", 400 * classBonus
                                                                                  + rand() % (1401 - 200 * shipClass));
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
                            m_ships[m_shipIndex]->m_profile.m_rankNum = statValue;
                            if (statValue < 1)
                                m_ships[m_shipIndex]->m_profile.m_rankNum = 1;
                            m_ships[m_shipIndex]->m_block.m_stats[6] =
                                (int)((float)(rand() % 3 - 1) + (g_maxTraitValue - classTraitScale));
                            for (int clampIndex = 0; clampIndex < (int)(PLAYER_STATS_COUNT); ++clampIndex)
                            {
                                if (m_ships[m_shipIndex]->m_block.m_stats[clampIndex] < 0)
                                    m_ships[m_shipIndex]->m_block.m_stats[clampIndex] = 0;
                                if (m_ships[m_shipIndex]->m_block.m_stats[clampIndex] > 9)
                                    m_ships[m_shipIndex]->m_block.m_stats[clampIndex] = 9;
                            }
                            if (m_ships[m_shipIndex]->m_block.m_stats[6] < 1)
                                m_ships[m_shipIndex]->m_block.m_stats[6] = 1;
                            m_ships[m_shipIndex]->m_state = 3;
                            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_CORE_SPAWN_PLAYER_ENTITY,
                                                          m_api->FindEntityByName("sea_sector", 0), m_id, "l",
                                                          m_ships[m_shipIndex]);
                        }
                    }
                    ++m_shipIndex;
                }
            }
        }
    }
    return 1;
}
