#ifndef _FANTOMS_H_
#define _FANTOMS_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

#define FANTOMS_IDF_MAX_FIELDS   32
#define FANTOMS_IDF_FIELD_SIZE   132
#define FANTOMS_IDF_CACHE_SIZE   32
#define FANTOMS_SHIP_LIMIT       64
#define FANTOMS_CANNON_LIMIT     32
#define FANTOMS_NATION_LIMIT     5
#define FANTOMS_ISLAND_LIMIT     48
#define FANTOMS_OFFICER_LIMIT    16
#define FANTOMS_ITEM_LIMIT       128
#define FANTOMS_SKILL_LIMIT      32
#define FANTOMS_NAME_ROWS        640

// One field of an IDF record (132 bytes): a leading dword, 64-byte name,
// 64-byte value.
struct FANTOMS_IDF_FIELD
{
    dword unk_00;           // +0x00
    char  name[0x40];       // +0x04
    char  value[0x40];      // +0x44
};

struct FANTOMS_IDF_CACHE_ENTRY
{
    dword                 fieldCount;                  // +0x00
    FANTOMS_IDF_FIELD     fields[FANTOMS_IDF_MAX_FIELDS]; // +0x04
};

// The binary IDF record reader shared with twn_fontoms (0x222C0 bytes).
class IDF
{
public:
    IDF();
    virtual ~IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;        // +0x0004
    int   m_recordCount;    // +0x0008
    dword m_header2;        // +0x000C
    dword m_fieldCount;     // +0x0010
    FANTOMS_IDF_FIELD m_fields[FANTOMS_IDF_MAX_FIELDS]; // +0x0014
    dword m_cacheEnabled;   // +0x1094
    int   m_cacheCount;     // +0x1098
    int   m_cacheNext;      // +0x109C
    dword m_cacheIds[FANTOMS_IDF_CACHE_SIZE];           // +0x10A0
    FANTOMS_IDF_CACHE_ENTRY m_cache[FANTOMS_IDF_CACHE_SIZE]; // +0x1120
    HANDLE m_hFile;         // +0x221A0
    dword m_currentRecord;  // +0x221A4
    dword unk_221A8;        // +0x221A8
    char  m_filename[MAX_PATH]; // +0x221AC
    dword *m_offsets;       // +0x222B0
    dword *m_sizes;         // +0x222B4
    dword unk_222B8;        // +0x222B8
    int   m_lastFieldIndex; // +0x222BC
};

struct FANTOMS_SHIP_RECORD
{
    int   classId;              // +0x00
    char  type[0x40];           // +0x04
    int   capacity;             // +0x44
    int   maxcrew;              // +0x48
    int   mincrew;              // +0x4C
    int   length;               // +0x50
    float speedrate;            // +0x54
    float turnrate;             // +0x58
    int   hitpoint;             // +0x5C
    int   draft[2];             // +0x60
    int   damagemin;            // +0x68
    int   cannonforward;        // +0x6C
    int   cannonback[3];        // +0x70
    int   deckcannons[3];       // +0x7C
    int   deckcannonsCount;     // +0x88
    int   cannonstotal;         // +0x8C
    int   buyprice;             // +0x90
    int   sellprice;            // +0x94
    char  filename[0x40];       // +0x98
    int   nameId;               // +0xD8
    int   weaponType;           // +0xDC
};

struct FANTOMS_CANNON_RECORD
{
    char  name[0x40];           // +0x00
    int   firerange;            // +0x40
    float damage;               // +0x44
    int   reloadtime;           // +0x48
    int   weight;               // +0x4C
    int   price;                // +0x50
    int   unk_54;               // +0x54
    int   params[5];            // +0x58
    char  filename[0x40];       // +0x6C
};

struct FANTOMS_NATION_RECORD
{
    char  name[0x40];           // +0x00
    char  filename[0x40];       // +0x40
    char  text[0x40];           // +0x80
    char  music[0x40];          // +0xC0
    byte  pad[0x0C];            // +0x100
};

struct FANTOMS_ISLAND_RECORD
{
    char  className[0x40];      // +0x00
    char  name[0x40];           // +0x40
    char  town[0x40];           // +0x80
    char  tradeName[0x40];      // +0xC0
    int   nation;               // +0x100
    int   mapCell;              // +0x104
    int   type[3];              // +0x108
    byte  pad[8];               // +0x114
};

struct FANTOMS_OFFICER_RECORD
{
    char  name[0x40];           // +0x00
    int   classId;              // +0x40
    int   shipclass;            // +0x44
    int   gradation;            // +0x48
    int   minValue;             // +0x4C
    int   maxValue;             // +0x50
    char  text[0x40];           // +0x54
    char  noExitsText[0x40];    // +0x94
    char  filename[0x40];       // +0xD4
    int   salary;               // +0x114
};

struct FANTOMS_ITEM_RECORD
{
    char  name[0x40];           // +0x00
    byte  unk_40[4];            // +0x40
    char  filename[0x40];       // +0x44
    char  description[0x40];    // +0x84
};

struct FANTOMS_SKILL_RECORD
{
    char  name[0x40];           // +0x00
    int   upgradePerPoint;      // +0x40
    char  filename[0x40];       // +0x44
    int   minValue;             // +0x84
    int   maxValue;             // +0x88
    char  text[0x40];           // +0x8C
};

struct FANTOMS_NAME_ROW
{
    char  name[96];             // +0x00
    dword used;                 // +0x60
};

extern char g_zero[];

// The global data object embedded at +0x84 of FANTOMS. Its first member is
// the IDF reader; the game tables loaded in Init follow it.
class FantomsData
{
public:
    FantomsData();
    ~FantomsData();

    const char * Field(int record, const char * name)
    {
        strcpy(m_scratch, g_zero);
        const char * value = m_idf.FindField(record, name);
        return value ? value : m_scratch;
    }

    int CheckShips();
    int CheckCannons();
    int CheckNations();
    int CheckOfficers();
    int CheckItems();
    int CheckSkills();
    int CheckIslands();
    void LoadAll();

    IDF m_idf;                                                  // +0x00000
    FANTOMS_SHIP_RECORD m_ships[FANTOMS_SHIP_LIMIT];          // +0x222C0
    int m_shipCount;                                            // +0x25AC0
    int m_maxShipClass;                                         // +0x25AC4
    byte unk_25AC8[0x5C];                                       // +0x25AC8
    int unk_25B24;                                              // +0x25B24
    FANTOMS_CANNON_RECORD m_cannons[FANTOMS_CANNON_LIMIT];      // +0x25B28
    int m_cannonCount;                                          // +0x270A8
    FANTOMS_NATION_RECORD m_nations[FANTOMS_NATION_LIMIT];      // +0x270AC
    int m_nationCount;                                          // +0x275E8
    FANTOMS_ISLAND_RECORD m_islands[FANTOMS_ISLAND_LIMIT];      // +0x275EC
    int m_islandCount;                                          // +0x2AB2C
    int unk_2AB30;                                              // +0x2AB30
    int unk_2AB34;                                              // +0x2AB34
    FANTOMS_OFFICER_RECORD m_officers[FANTOMS_OFFICER_LIMIT];   // +0x2AB38
    int m_officerCount;                                         // +0x2BCB8
    FANTOMS_ITEM_RECORD m_items[FANTOMS_ITEM_LIMIT];            // +0x2BCBC
    int m_itemCount;                                            // +0x31EBC
    FANTOMS_SKILL_RECORD m_skills[FANTOMS_SKILL_LIMIT];         // +0x31EC0
    int m_skillCount;                                           // +0x33840
    char m_scratch[0x40];                                       // +0x33844
    FANTOMS_NAME_ROW m_names[FANTOMS_NATION_LIMIT][FANTOMS_NAME_ROWS]; // +0x33884
    int m_nameCounts[FANTOMS_NATION_LIMIT];                     // +0x81A84
};

struct FANTOMS_CARGO_BLOCK_04
{
    int m_04;                   // +0x04
    int m_08;                   // +0x08
    int m_0C;                   // +0x0C
    int m_10;                   // +0x10
    int m_14;                   // +0x14
    int m_18;                   // +0x18
};

struct FANTOMS_CARGO_BLOCK_1C
{
    int m_1C;                   // +0x1C
    int m_20;                   // +0x20
    int m_24;                   // +0x24
    int m_28;                   // +0x28
    int m_2C;                   // +0x2C
    int m_30;                   // +0x30
};

struct FANTOMS_CARGO_BLOCK_34
{
    int m_34[6];                // +0x34
};

// The cargo/statistics member embedded at +0xB0 of FantomShip.
class FantomCargo
{
public:
    FantomCargo();
    virtual ~FantomCargo() {}

    FANTOMS_CARGO_BLOCK_04 m_block04; // +0x04
    FANTOMS_CARGO_BLOCK_1C m_block1C; // +0x1C
    FANTOMS_CARGO_BLOCK_34 m_block34; // +0x34
    float m_4C;                 // +0x4C
    int   m_50;                 // +0x50
    int   m_54;                 // +0x54
    int   m_58;                 // +0x58
    byte  unk_5C[0x1C];         // +0x5C .. +0x77
};

class FantomShip;

struct FANTOMS_SHIP_BLOCK_08C
{
    byte  unk_08C[4];           // +0x08C
    dword m_090;                // +0x090
    byte  unk_094[0x18];        // +0x094
};

struct FANTOMS_SHIP_BLOCK_178
{
    byte  unk_178[0x20];        // +0x178
    char  name[0x20];           // +0x198
    byte  unk_1B8[0x0C];        // +0x1B8
    int   m_1C4;                // +0x1C4
    int   m_1C8;                // +0x1C8
    int   m_1CC;                // +0x1CC
    int   unk_1D0;              // +0x1D0
    int   special[128];         // +0x1D4
    byte  unk_3D4[0xDC];        // +0x3D4
};

struct FANTOMS_SHIP_BLOCK_4D4
{
    byte  unk_4D4[4];           // +0x4D4
    char  shipName[0x20];       // +0x4D8
    char  filename[0x20];       // +0x4F8
    int   maxHp;                // +0x518
    int   hp;                   // +0x51C
    float hpRatio;              // +0x520
    int   maxCrew;              // +0x524
    int   minCrew;              // +0x528
    int   crew;                 // +0x52C
    float crewRatio;            // +0x530
    char  cannonType[0x2C];     // +0x534
    int   goods[128];           // +0x560
    byte  unk_760[0x60];        // +0x760
    int   shipClass;            // +0x7C0
};

struct FANTOMS_SHIP_BLOCK_83C
{
    int   traits[9];            // +0x83C
    byte  unk_860[0x1DC];       // +0x860
};

struct FANTOMS_SHIP_BLOCK_A3C
{
    int   m_A3C;                // +0xA3C
    byte  unk_A40[0x18];        // +0xA40
};

// One generated "fantom" ship (0xA60 bytes): Entity prefix, cargo member,
// generated stat blocks and item-name table pointers.
class FantomShip : public Entity
{
public:
    FantomShip();

    void * SetTables(void * tableA, void * tableB);
    BOOL SetName(const char * name);
    int AddGood(const char * name, int count);
    int RemoveGood(const char * name, int count);
    int AddSpecial(const char * name, int count);

    byte  unk_004[0x80];        // +0x004 .. +0x083
    int   m_084;                // +0x084
    int   m_088;                // +0x088
    FANTOMS_SHIP_BLOCK_08C m_block08C; // +0x08C .. +0x0AB
    int   m_0AC;                // +0x0AC
    FantomCargo m_cargo;        // +0x0B0 .. +0x127
    int   m_128;                // +0x128
    byte  unk_12C[0x20];        // +0x12C .. +0x14B
    byte  unk_14C[0x2C];        // +0x14C .. +0x177
    FANTOMS_SHIP_BLOCK_178 m_block178; // +0x178 .. +0x4AF
    byte  unk_4B0[0x24];        // +0x4B0 .. +0x4D3
    FANTOMS_SHIP_BLOCK_4D4 m_block4D4; // +0x4D4 .. +0x7C3
    byte  unk_7C4[0x28];        // +0x7C4 .. +0x7EB
    byte  unk_7EC[0x50];        // +0x7EC .. +0x83B
    FANTOMS_SHIP_BLOCK_83C m_block83C; // +0x83C .. +0xA3B
    FANTOMS_SHIP_BLOCK_A3C m_blockA3C; // +0xA3C .. +0xA57
    void * m_tableA;            // +0xA58
    void * m_tableB;            // +0xA5C
};

struct FANTOMS_MAP_EVENT
{
    int m_00;                   // +0x00
    int m_nation[2];            // +0x04
    int m_ships[48];            // +0x0C (2 groups of 24)
    int m_unk_CC[6];            // +0xCC
    int m_flag;                 // +0xE4
};

// Layout of the object referenced by message->reserved for map events.
struct FANTOMS_SHIP_SOURCE
{
    byte  unk_000[0x90];        // +0x000
    dword m_090;                // +0x090
    byte  unk_094[0x138];       // +0x094 .. +0x1CB
    int   m_1CC;                // +0x1CC
    byte  unk_1D0[0x888];       // +0x1D0 .. +0xA57
    void *m_tableA;             // +0xA58
    void *m_tableB;             // +0xA5C
};

struct FANTOMS_EVENT_MESSAGE
{
    MESSAGE_HEAD head;          // +0x00
    FANTOMS_SHIP_SOURCE *owner;// +0x10 (reserved)
    dword payloadSize;          // +0x14 (argument)
    byte  payload[1];           // +0x18
};

struct FANTOMS_WORLD
{
    byte pad[0x74];             // +0x00
    char name[1];               // +0x74
};

// Shared floating constants (0x1000c110..0x1000c11f).
extern const float g_fantoms_005;
extern const float g_fantoms_9;
extern const float g_fantoms_12;
extern const float g_fantoms_1p5;

class FANTOMS : public Entity
{
public:
    FANTOMS();
    virtual ~FANTOMS();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword ProcessMessage(MESSAGE * message);

    void LoadShipNames();
    dword GetShipName(int nation, char * result);
    void LoadGoods();
    int CalcWeight(FantomShip * ship);
    void AddCargo(FantomShip * ship, const char * name, int count)
    {
        if (ship)
        {
            ship->AddGood(name, count);
            if (CalcWeight(ship) > m_maxWeight)
            {
                ship->RemoveGood(name, count);
                for (; count > 0; --count)
                {
                    if (CalcWeight(ship) <= m_maxWeight)
                        break;
                    ship->AddGood(name, 1);
                }
            }
        }
    }

    dword m_04;                 // +0x004
    byte  unk_008[0x7C];        // +0x008 .. +0x083
    FantomsData m_data;         // +0x084 .. +0x81B1B
    IDF m_idf;                  // +0x81B1C .. +0xA3DDB
    FANTOMS_MAP_EVENT m_event;  // +0xA3DDC .. +0xA3EC3
    int m_goodsWeight[128];     // +0xA3EC4 .. +0xA40C3
    int m_goodsType[128];       // +0xA40C4 .. +0xA42C3
    int m_random20;             // +0xA42C4
    int m_shipIndex;            // +0xA42C8
    int m_maxWeight;            // +0xA42CC
    FantomShip * m_ships[16];   // +0xA42D0 .. +0xA430F
    VAPI * m_api;               // +0xA4310
};

inline FANTOMS::FANTOMS()
{
    m_shipIndex = 0;
    srand(GetTickCount());
    m_random20 = rand() % 20;
    memset(&m_event, 0, sizeof(m_event));
    for (int i = 0; i < 48; ++i)
        m_event.m_ships[i] = -1;
}

#endif
