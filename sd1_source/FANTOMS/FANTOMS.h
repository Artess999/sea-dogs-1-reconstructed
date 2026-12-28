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
#include "player_types.h"
#include "message.h"
#include "vapi.h"

#define FANTOMS_IDF_MAX_FIELDS 32
#define FANTOMS_IDF_FIELD_SIZE 132
#define FANTOMS_IDF_CACHE_SIZE 32
#define FANTOMS_SHIP_LIMIT 64
#define FANTOMS_CANNON_LIMIT 32
#define FANTOMS_NATION_LIMIT 5
#define FANTOMS_ISLAND_LIMIT 48
#define FANTOMS_OFFICER_LIMIT 16
#define FANTOMS_ITEM_LIMIT 128
#define FANTOMS_SKILL_LIMIT 32
#define FANTOMS_NAME_ROWS 640

struct FANTOMS_NAME_ROW
{
    char name[96];  // +0x00
    dword used;     // +0x60
};

extern char g_defaultFieldValue[];

// The global data object embedded at +0x84 of FANTOMS. Its first member is
// the IDF reader; the game tables loaded in Init follow it.
#include "world_data.h"

inline const char *WORLD_DATA::GetField(int record, const char *name)
{
    strcpy(m_scratch, g_defaultFieldValue);
    const char *value = m_idf.FindField(record, name);
    return value ? value : m_scratch;
}

class FANTOMS_WORLD_DATA : public WORLD_DATA
{
public:
    FANTOMS_NAME_ROW m_names[FANTOMS_NATION_LIMIT][FANTOMS_NAME_ROWS];  // +0x33884
    int m_nameCounts[FANTOMS_NATION_LIMIT];                             // +0x81A84
};

// Ships use the shared 0xA60 PLAYER layout and GAME_DATE calendar block.

struct FANTOMS_MAP_EVENT
{
    int m_eventType;      // +0x00
    int m_nation[2];      // +0x04
    int m_ships[48];      // +0x0C (2 groups of 24)
    int m_savedState[6];  // +0xCC
    int m_flag;           // +0xE4
};

// Shared floating constants (0x1000c110..0x1000c11f).
extern const float g_lightGoodsWeightFactor;
extern const float g_maxTraitValue;
extern const float g_baseTraitValue;
extern const float g_traitClassFactor;

class FANTOMS : public Entity
{
public:
    FANTOMS();
    virtual ~FANTOMS();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

    void LoadShipNames();
    dword GetShipName(int nation, char *result);
    void LoadGoods();
    int CalcWeight(PLAYER *ship);

    void AddCargo(PLAYER *ship, const char *name, int count)
    {
        if (!ship)
            return;
        ship->AddGood(name, count);
        if (CalcWeight(ship) > m_maxWeight)
        {
            ship->RemoveGood(name, count);
            while (count > 0)
            {
                if (CalcWeight(ship) <= m_maxWeight)
                    break;
                ship->AddGood(name, 1);
                --count;
            }
        }
    }

    dword m_id;                 // +0x004
    byte unk_008[0x7C];         // +0x008 .. +0x083
    FANTOMS_WORLD_DATA m_data;  // +0x084 .. +0x81B1B
    IDF m_idf;                  // +0x81B1C .. +0xA3DDB
    FANTOMS_MAP_EVENT m_event;  // +0xA3DDC .. +0xA3EC3
    int m_goodsWeight[128];     // +0xA3EC4 .. +0xA40C3
    int m_goodsType[128];       // +0xA40C4 .. +0xA42C3
    int m_random20;             // +0xA42C4
    int m_shipIndex;            // +0xA42C8
    int m_maxWeight;            // +0xA42CC
    PLAYER *m_ships[16];        // +0xA42D0 .. +0xA430F
    VAPI *m_api;                // +0xA4310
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
