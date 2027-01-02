#ifndef _FANTOMS_H_
#define _FANTOMS_H_

#include "engine_config.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "game_data.h"
#include "idf.h"
#include "idf_reader.h"
#include "entity.h"
#include "entity_base.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "game_codes.h"

#define FANTOMS_NATION_LIMIT 5
#define FANTOMS_NAME_ROWS 640
#define FANTOMS_NAME_CAPACITY 96
#define FANTOMS_PATH_CAPACITY 256
#define FANTOMS_CHECK_NAME_CAPACITY 64

#define FANTOMS_EVENT_SHIP_SLOT_COUNT 24
#define FANTOMS_EVENT_GROUP_COUNT 2
#define FANTOMS_SAVED_STATE_COUNT 6
#define FANTOMS_ACTIVE_SHIP_CAPACITY (FANTOMS_EVENT_GROUP_COUNT * FANTOMS_EVENT_SHIP_SLOT_COUNT)
struct FANTOMS_NAME_ROW
{
    char name[FANTOMS_NAME_CAPACITY];
    dword used;
};

extern char g_defaultFieldValue[];

#include "world_data.h"

#define FANTOMS_GOODS_LIMIT 128

inline const char *WORLD_DATA::GetField(int record, const char *name)
{
    strcpy(m_scratch, g_defaultFieldValue);
    const char *fieldValue = m_idf.FindField(record, name);
    return fieldValue ? fieldValue : m_scratch;
}

class FANTOMS_WORLD_DATA : public WORLD_DATA
{
public:
    FANTOMS_NAME_ROW m_names[FANTOMS_NATION_LIMIT][FANTOMS_NAME_ROWS];
    int m_nameCounts[FANTOMS_NATION_LIMIT];
};

struct FANTOMS_MAP_EVENT
{
    int m_eventType;
    int m_nation[FANTOMS_EVENT_GROUP_COUNT];
    int m_ships[FANTOMS_EVENT_GROUP_COUNT][FANTOMS_EVENT_SHIP_SLOT_COUNT];
    int m_savedState[FANTOMS_SAVED_STATE_COUNT];
    int m_flag;
};

extern const float g_lightGoodsWeightFactor;
extern const float g_maxTraitValue;
extern const float g_baseTraitValue;
extern const float g_traitClassFactor;

class FANTOMS : public Entity, public ENTITY_BASE_FIELDS
{
public:
    FANTOMS();
    virtual ~FANTOMS();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

    void LoadShipNames();
    dword GetShipName(int nation, char *shipName);
    void LoadGoods();
    int CalcWeight(PLAYER *ship);

    void AddCargo(PLAYER *ship, const char *name, int cargoCount)
    {
        if (!ship)
            return;
        ship->AddGood(name, cargoCount);
        if (CalcWeight(ship) > m_maxWeight)
        {
            ship->RemoveGood(name, cargoCount);
            while (cargoCount > 0)
            {
                ship->AddGood(name, 1);
                if (CalcWeight(ship) > m_maxWeight)
                {
                    ship->RemoveGood(name, 1);
                    break;
                }
                --cargoCount;
            }
        }
    }

    FANTOMS_WORLD_DATA m_data;
    IDF m_idf;
    FANTOMS_MAP_EVENT m_event;
    int m_goodsWeight[FANTOMS_GOODS_LIMIT];
    int m_goodsType[FANTOMS_GOODS_LIMIT];
    int m_random20;
    int m_shipIndex;
    int m_maxWeight;
    PLAYER *m_ships[FANTOMS_ACTIVE_SHIP_CAPACITY];
    VAPI *m_api;
};

inline FANTOMS::FANTOMS()
{
    m_shipIndex = 0;
    srand(GetTickCount());
    m_random20 = rand() % 20;
    memset(&m_event, 0, sizeof(m_event));
    memset(m_event.m_ships, 0xFF, sizeof(m_event.m_ships));
}

#endif
