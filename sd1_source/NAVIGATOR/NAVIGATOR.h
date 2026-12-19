#ifndef _NAVIGATOR_H_
#define _NAVIGATOR_H_

#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "log.h"

class NAVIGATOR;
class NAVIGATOR_BASE;
class NAVIGATOR_IDF;
class NAVIGATOR_WORLD;
class NAVIGATOR_MAP;
class NAVIGATOR_UI;
class NAVIGATOR_KEYTABLE;
class NAVIGATOR_API;
class NAV_SERVICE2;
class NAV_SERVICE3;
struct NAV_ISLAND_TOWN_LIST;

struct NAV_VEC2
{
    float x;
    float y;
};

struct NAV_VEC3
{
    float x;
    float y;
    float z;
};

struct NAV_POINT
{
    int x;
    int y;
};

struct NAV_VERTEX
{
    float x;        // +0x00
    float y;        // +0x04
    float z;        // +0x08
    float rhw;      // +0x0C
    dword color;    // +0x10
    dword color2;   // +0x14
    float u;        // +0x18
    float v;        // +0x1C
};

struct NAV_ROUTE_POINT
{
    float x;        // +0x00
    float pad_04;   // +0x04
    float y;        // +0x08
};

// One IDF field record (0x84 bytes).
struct NAV_FIELD
{
    dword unk_00;           // +0x00
    char  name[0x40];       // +0x04
    char  value[0x40];      // +0x44
};

struct NAV_CACHE_ENTRY
{
    dword fieldCount;       // +0x000
    NAV_FIELD fields[32];   // +0x004
};

// Key table returned by event 0xBD4.
class NAVIGATOR_KEYTABLE
{
public:
    dword Find(dword a, dword b);

    byte  pad_000[0x104];   // +0x000 .. +0x103
    struct KEY_ENTRY
    {
        dword unk_00;       // +0x00
        dword unk_04;       // +0x04
        dword unk_08;       // +0x08
        dword key;          // +0x0C
        dword desc;         // +0x10
    } m_entries[96];        // +0x104 .. +0x883
};

// Record layouts shared by NAVIGATOR_WORLD.
struct NAV_SHIP_RECORD
{
    int   shipClass;              // +0x000
    char  type[0x40];             // +0x004
    int   capacity;               // +0x044
    int   maxCrew;                // +0x048
    int   minCrew;                // +0x04C
    int   length;                 // +0x050
    float speedRate;              // +0x054
    float turnRate;               // +0x058
    int   hitPoint;               // +0x05C
    int   draft[2];               // +0x060
    int   damageMin;              // +0x068
    int   cannonForward;          // +0x06C
    int   cannonBack[3];          // +0x070
    int   deckCannons[3];         // +0x07C
    int   deckCannonCount;        // +0x088
    int   cannonsTotal;           // +0x08C
    int   buyPrice;               // +0x090
    int   sellPrice;              // +0x094
    char  filename[0x40];         // +0x098
    int   name;                   // +0x0D8
    int   weaponType;             // +0x0DC
};

struct NAV_WEAPON_RECORD
{
    char  name[0x40];             // +0x00
    int   fireRange;              // +0x40
    float damage;                 // +0x44
    int   reloadTime;             // +0x48
    int   weight;                 // +0x4C
    int   price;                  // +0x50
    int   pad_54;                 // +0x54
    int   params[5];              // +0x58
    char  filename[0x40];         // +0x6C
};

struct NAV_NATION_RECORD
{
    char  name[0x40];             // +0x00
    char  filename[0x40];         // +0x40
    char  text[0x40];             // +0x80
    char  music[0x40];            // +0xC0
    byte  pad_100[0x0C];          // +0x100
};

struct NAV_ISLAND_RECORD
{
    char  className[0x40];        // +0x000
    char  name[0x40];             // +0x040
    char  town[0x40];             // +0x080
    char  tradeName[0x40];        // +0x0C0
    int   nation;                 // +0x100
    int   mapCell;                // +0x104
    int   type[3];                // +0x108
    int   pad_114[2];             // +0x114
};

struct NAV_OFFICER_RECORD
{
    char  name[0x40];             // +0x00
    int   officerClass;           // +0x40
    int   shipClass;              // +0x44
    int   gradation;              // +0x48
    int   minValue;               // +0x4C
    int   maxValue;               // +0x50
    char  text[0x40];             // +0x54
    char  noExitsText[0x40];      // +0x94
    char  filename[0x40];         // +0xD4
    int   salary;                 // +0x114
};

struct NAV_ITEM_RECORD
{
    char  name[0x44];             // +0x00
    char  filename[0x40];         // +0x44
    char  description[0x40];      // +0x84
};

struct NAV_SKILL_RECORD
{
    char  name[0x40];             // +0x00
    int   upgradePerPoint;        // +0x40
    char  filename[0x40];         // +0x44
    int   minValue;               // +0x84
    int   maxValue;               // +0x88
    char  text[0x40];             // +0x8C
};

// IDF file reader: 0x222C0 bytes, also the base of NAVIGATOR_WORLD.
class NAVIGATOR_IDF
{
public:
    NAVIGATOR_IDF();
    virtual ~NAVIGATOR_IDF();
    virtual int Open(const char * filename);

    void  Close();
    int   LoadIndex();
    int   LoadRecord(int index);
    int   FindRecord(const char * field, const char * value);
    const char * GetField(int index, const char * field);
    int   FindKey(const char * key);

    dword m_header0;              // +0x004
    int   m_recordCount;          // +0x008
    dword m_header2;              // +0x00C
    dword m_fieldCount;           // +0x010
    NAV_FIELD m_fields[32];       // +0x014 .. +0x1093
    dword m_cacheEnabled;         // +0x1094
    int   m_cacheCount;           // +0x1098
    int   m_cacheNext;            // +0x109C
    dword m_cacheIds[32];         // +0x10A0 .. +0x111F
    NAV_CACHE_ENTRY m_cache[32];  // +0x1120 .. +0x2219F
    HANDLE m_hFile;               // +0x221A0
    dword m_currentRecord;        // +0x221A4
    dword m_221A8;                // +0x221A8
    char  m_filename[MAX_PATH];   // +0x221AC .. +0x222AF
    dword *m_offsets;             // +0x222B0
    dword *m_keys;                // +0x222B4
    dword m_222B8;                // +0x222B8
    int   m_lastFieldIndex;       // +0x222BC
};

class NAVIGATOR_WORLD
{
public:
    NAVIGATOR_WORLD();
    ~NAVIGATOR_WORLD();

    inline const char * GetField(int index, const char * name);

    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    int RandomShip(int a, int flag);
    void LoadAll();

    NAVIGATOR_IDF m_idf;              // +0x000 .. +0x222BF
    NAV_SHIP_RECORD m_ships[64];      // +0x222C0 .. +0x25ABF
    int   m_shipCount;                // +0x25AC0
    int   m_maxShipClass;             // +0x25AC4
    byte  pad_25AC8[0x5C];            // +0x25AC8 .. +0x25B23
    int   m_25B24;                    // +0x25B24
    NAV_WEAPON_RECORD m_cannons[32];  // +0x25B28 .. +0x270A7
    int   m_cannonCount;              // +0x270A8
    NAV_NATION_RECORD m_nations[5];   // +0x270AC .. +0x275E7
    int   m_nationCount;              // +0x275E8
    NAV_ISLAND_RECORD m_islands[48];  // +0x275EC .. +0x2AB2B
    int   m_islandCount;              // +0x2AB2C
    int   m_2AB30;                    // +0x2AB30
    int   m_2AB34;                    // +0x2AB34
    NAV_OFFICER_RECORD m_officers[16];// +0x2AB38 .. +0x2BCB7
    int   m_officerCount;             // +0x2BCB8
    NAV_ITEM_RECORD m_items[128];     // +0x2BCBC .. +0x31EBB
    int   m_itemCount;                // +0x31EBC
    NAV_SKILL_RECORD m_skills[32];    // +0x31EC0 .. +0x3383F
    int   m_skillCount;               // +0x33840
    char  m_default[0x40];            // +0x33844 .. +0x33883
    char  m_statusText[0x100];            // outer 0x55CB0
    char  m_musicNames[4][0x40];          // outer 0x55DB0
    byte  pad_33A84[0x700];           // outer 0x55EB0 .. 0x565AF
    int   m_targetScanTimer;                   // outer 0x565B0
    int   m_targetsUpdateTimer;                   // outer 0x565B4
    char  m_mapName[0x40];             // outer 0x565B8
    char  m_mapPath[0x104];            // outer 0x565F8
    byte  m_mapGrid[256][256];        // outer 0x566FC
    float m_worldScale;                   // outer 0x666FC
    int   m_islandEntityId;                   // outer 0x66700
    int   m_auxEntityId;                   // outer 0x66704
};

// Helper view of the ship data object (same layout as other modules' ship).
struct NAVIGATOR_OFFICER_OBJ
{
    byte  pad_000[0x83C];   // +0x000
    int   m_stats[9];       // +0x83C
};

class NAVIGATOR_SHIP_DATA
{
public:
    int   GetItemCount(const char * name);
    int   GetSkill(int index);

    byte  pad_000[0x8C];            // +0x000 .. +0x08B
    NAVIGATOR_SHIP_DATA *m_flagship; // +0x08C
    dword *m_abordageResults;       // +0x090
    dword m_statusFlags;            // +0x094
    NAVIGATOR_SHIP_DATA *m_targetShip; // +0x098
    NAV_ISLAND_TOWN_LIST *m_islandTowns; // +0x09C
    byte  pad_A0[0x0C];             // +0x0A0 .. +0x0AB
    byte  m_boardingFlags;          // +0x0AC
    byte  pad_AD[0x3F];             // +0x0AD .. +0x0EB
    dword m_shipState;              // +0x0EC
    byte  pad_F0[0x3C];             // +0x0F0 .. +0x12B
    NAVIGATOR_SHIP_DATA *m_abordageShips[8]; // +0x12C .. +0x14B
    byte  pad_14C[0x04];            // +0x14C .. +0x14F
    byte  pad_150[0x20];            // +0x150 .. +0x16F
    float m_speed;                  // +0x170
    byte  pad_174[0x48];            // +0x174 .. +0x1BB
    int   m_entityId;               // +0x1BC
    byte  pad_1C0[0x04];            // +0x1C0 .. +0x1C3
    dword m_shipCategory;           // +0x1C4
    dword m_nation;                 // +0x1C8
    int   m_shipType;               // +0x1CC
    byte  pad_1D0[0x2E8];           // +0x1D0 .. +0x4B7
    dword m_viewMode;               // +0x4B8
    byte  pad_4BC[0x6C];            // +0x4BC .. +0x527
    int   m_528;                    // +0x528
    int   m_crewCount;              // +0x52C
    byte  pad_530[0x4];             // +0x530
    char  m_name[0x20];             // +0x534
    int   m_554;                    // +0x554
    byte  pad_558[0x8];             // +0x558
    int   m_itemCounts[128];        // +0x560
    byte  pad_760[0x60];            // +0x760 .. +0x7BF
    dword m_behaviorType;           // +0x7C0
    struct NAV_SHIP_GAUGE
    {
        int   m_value;              // +0x00
        float m_ratio;              // +0x04
    } m_gauges[4];                  // +0x7C4 .. +0x7E3
    byte  pad_7E4[0x58];            // +0x7E4 .. +0x83B
    int   m_skills[9];              // +0x83C
    int   m_penalty;                // +0x860
    byte  pad_864[0x1DC];           // +0x864 .. +0xA3F
    NAVIGATOR_OFFICER_OBJ *m_officers[6]; // +0xA40
    char *m_itemNames;              // +0xA58
};

// View of the island-town table returned by NAVIGATOR_SHIP_DATA::m_9C.
struct NAV_ISLAND_TOWN_ENTRY
{
    char  m_name[68];       // +0x000
    int   m_nation;         // +0x044
    byte  m_rest[716];      // +0x048 .. +0x313
};

struct NAV_ISLAND_TOWN_LIST
{
    int m_count;                                  // +0x000
    NAV_ISLAND_TOWN_ENTRY m_entries[1];           // +0x004
};

// View of the engine entity objects returned by NAVIGATOR_API::a40.
class NAV_ENTITY_OBJ
{
public:
    virtual ~NAV_ENTITY_OBJ();
    virtual dword Init(void * api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword LoadState(dword state);
    virtual dword CreateState(dword state, dword mode);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);
    virtual double GetValue(dword a);
    virtual void c12(dword a, float v);
    virtual dword c13(dword a);
    virtual dword c14(dword a, dword b);
    virtual void c15(dword a, float * v);
    virtual void c16(dword a, void * v);

    byte  pad_004[0x04];            // +0x004 .. +0x007
    int   m_shipClassId;            // +0x008
    byte  pad_00C[0x34];            // +0x00C .. +0x03F
    dword m_flags;                  // +0x040
    byte  pad_044[0x0C];            // +0x044 .. +0x04F
    NAVIGATOR_SHIP_DATA *m_shipData; // +0x050
    byte  pad_054[0x60];            // +0x054 .. +0x0B3
    float m_screenX;                // +0x0B4
    float m_screenY;                // +0x0B8
    float m_screenZ;                // +0x0BC
    byte  pad_0C0[0x2C];            // +0x0C0 .. +0x0EB
    dword m_EC;                     // +0x0EC
    byte  pad_0F0[0x24];            // +0x0F0 .. +0x113
    float m_waterLevel;             // +0x114
    byte  pad_118[0x04];            // +0x118 .. +0x11B
    float m_widthRadius;            // +0x11C
    float m_turnRate;               // +0x120
    float m_radius;                 // +0x124
    byte  pad_128[0x18];            // +0x128 .. +0x13F
    float m_worldX;                 // +0x140
    float m_worldY;                 // +0x144
    float m_worldZ;                 // +0x148
    float m_scaleX;                 // +0x14C
    float m_angle;                  // +0x150
    float m_scaleY;                 // +0x154
    byte  pad_158[0x44];            // +0x158 .. +0x19B
    float m_forwardScale;           // +0x19C
    byte  pad_1A0[0x1C];            // +0x1A0 .. +0x1BB
    void *m_1BC;                    // +0x1BC
    byte  pad_1C0[0x10];            // +0x1C0 .. +0x1CF
};

struct NAV_ENTITY_DESC
{
    byte  pad_000[0x4];
    dword id;       // +0x04
    byte  pad_008[0x38];
    byte  flags;    // +0x40
};

struct NAV_WAYPOINT
{
    int   id;       // +0x00
    float x1;       // +0x04
    float y1;       // +0x08
    float z1;       // +0x0C
    float x2;       // +0x10
    float y2;       // +0x14
    float z2;       // +0x18
};

struct NAV_TARGET_RECORD
{
    int   id;           // +0x00
    int   color;        // +0x04
    int   timer8;       // +0x08
    int   timerC;       // +0x0C
    int   timer10;      // +0x10
    float m_14;         // +0x14
    float m_18;         // +0x18
    byte  pad_1C[0x08]; // +0x1C .. +0x23
    union
    {
        char  name[0x40]; // +0x24 .. +0x63
        int   links[16];  // +0x24 .. +0x63
    };
    int   flag64;       // +0x64
    int   flag68;       // +0x68
    int   flag6C;       // +0x6C
    float m_70;         // +0x70
    float m_74;         // +0x74
    byte  pad_78[0x0C]; // +0x78 .. +0x83
};

// 2D map/pathfinding and UI state block at NAVIGATOR + 0x66708.
NAV_POINT * __stdcall NextDir(NAV_POINT * out, NAV_POINT * a, NAV_POINT * b,
                              int turn);

struct NAV_PANEL_BAR
{
    float m_u0;         // +0x00
    float m_v0;         // +0x04
    float m_u1;         // +0x08
    float m_v1;         // +0x0C
    float m_x0;         // +0x10
    float m_x1;         // +0x14
    float m_y0;         // +0x18
    float m_y1;         // +0x1C
    byte  pad_20[0x28]; // +0x20 .. +0x47
};

struct NAV_CHARGE_BAR
{
    float m_x0;         // +0x00
    float m_x1;         // +0x04
    float m_y0;         // +0x08
    float m_y1;         // +0x0C
    float m_u0;         // +0x10
    float m_v0;         // +0x14
    float m_u1;         // +0x18
    float m_v1;         // +0x1C
};

struct NAV_UI_ROW
{
    float m_x0;         // +0x00
    float m_x1;         // +0x04
    float m_y1;         // +0x08
    float m_y0;         // +0x0C
    float m_u0;         // +0x10
    float m_v0;         // +0x14
    float m_v1;         // +0x18
    float m_v0Next;     // +0x1C
};

struct NAV_MAP_DESCRIPTOR
{
    char  m_name[0x40]; // +0x00
    int   m_mode;       // +0x40
    int   m_subMode;    // +0x44
};

struct NAV_SKY_EVENT
{
    int   m_state;              // +0x00
    int   m_nationA;            // +0x04
    int   m_nationB;            // +0x08
    int   m_shipSlots[2][24];   // +0x0C .. +0xCB
    char  m_name[20];           // +0xCC .. +0xDF
    int   m_flags;              // +0xE0
    int   m_extra;              // +0xE4
};

struct NAV_DAMAGE_LAYOUT
{
    float m_unused0;            // +0x00
    float m_unused1;            // +0x04
    float m_bar0Left;           // +0x08
    float m_bar0Right;          // +0x0C
    float m_bar0Top;            // +0x10
    float m_bar0Bottom;         // +0x14
    float m_bar0AlphaLeft;      // +0x18
    float m_bar0AlphaRight;     // +0x1C
    float m_bar0UVLeft;         // +0x20
    float m_bar0UVRight;        // +0x24
    float m_bar1Top;            // +0x28
    float m_bar1Bottom;         // +0x2C
    float m_unused2;            // +0x30
    float m_unused3;            // +0x34
    float m_bar1UVLeft;         // +0x38
    float m_bar1UVRight;        // +0x3C
    float m_bar2Top;            // +0x40
    float m_bar2Bottom;         // +0x44
    float m_bar2Left;           // +0x48
    float m_bar2Right;          // +0x4C
    float m_bar2UVLeft;         // +0x50
    float m_bar2UVRight;        // +0x54
    float m_bar2AlphaLeft;      // +0x58
    float m_bar2AlphaRight;     // +0x5C
    float m_unused4;            // +0x60
    float m_unused5;            // +0x64
    int   m_extraInt0;          // +0x68
    int   m_extraInt1;          // +0x6C
    int   m_extraInt2;          // +0x70
};

struct NAV_MSG_WAYPOINT
{
    MESSAGE_HEAD head;          // +0x00
    int   m_id;                 // +0x10
    int   m_reserved;           // +0x14
    NAV_VEC3 m_to;              // +0x18
    int   m_pad;                // +0x24
    NAV_VEC3 m_from;            // +0x28
};

struct NAV_MSG_CAMERA
{
    MESSAGE_HEAD head;          // +0x00
    dword m_reserved;           // +0x10
    float m_x;                  // +0x14
    float m_y;                  // +0x18
    float m_z;                  // +0x1C
};

struct NAV_MSG_MAP_DESC
{
    MESSAGE_HEAD head;          // +0x00
    dword m_reserved;           // +0x10
    NAV_MAP_DESCRIPTOR m_desc;  // +0x14
};

struct NAV_MSG_SKY_EVENT
{
    MESSAGE_HEAD head;          // +0x00
    dword m_reserved;           // +0x10
    NAV_SKY_EVENT m_event;      // +0x14
};

struct NAV_MSG_ID
{
    MESSAGE_HEAD head;          // +0x00
    int   m_id;                 // +0x10
};

struct NAV_MSG_COMMAND
{
    MESSAGE_HEAD head;          // +0x00
    dword m_reserved;           // +0x10
    int   m_id;                 // +0x14
};

struct NAV_MSG_AMMO
{
    MESSAGE_HEAD head;          // +0x00
    dword m_reserved;           // +0x10
    char  m_name[1];            // +0x14
};

struct NAV_MSG_TARGET_POS
{
    MESSAGE_HEAD head;          // +0x00
    int   m_id;                 // +0x10
    dword m_reserved;           // +0x14
    NAV_VEC3 m_pos;             // +0x18
};

struct NAV_MSG_FLOAT
{
    MESSAGE_HEAD head;          // +0x00
    float m_value;              // +0x10
};

struct NAV_MSG_COMBAT
{
    MESSAGE_HEAD head;          // +0x00
    dword m_reserved;           // +0x10
    float m_angle;              // +0x14
    int   m_arg0;               // +0x18
    int   m_arg1;               // +0x1C
};

struct NAV_SCREEN_COORD
{
    int m_x;                    // +0x00
    int m_y;                    // +0x04
};

struct NAV_EVENT_PACKET
{
    MESSAGE m_message;          // +0x00; head.id is the packet byte size
    dword   m_payload[1];       // +0x18
};

class NAVIGATOR_MAP
{
public:
    NAVIGATOR_MAP();
    int  InitMap(byte * grid, int w, int h);
    NAV_POINT * StepDir(NAV_POINT * out, NAV_POINT * a, NAV_POINT * b, int turn);
    NAV_POINT * StepToClear(NAV_POINT * out, NAV_POINT * a);
    int  BuildPath(int a2, int a3, int a4, int a5);
    int  MarkPath(char value);
    int  AtTarget(char a2, char a3, char a4);
    int  Offscreen(char target, int * out);
    int  LineClear(int a2, int a3, int a4, int a5);
    int  LineClearTarget(int target, int x0, int y0, int x1, int y1);
    int  CheckPoint(int x0, int y0, int x1, int y1, int a6, int a7, int * out);
    int  ScanBlock(int x0, int y0, int x1, int y1, int * a6, int * a7, int * a8);
    int  FindPath2(int x0, int y0, int x1, int y1);
    int  FindPath3(int a2, int a3, int a4, int a5, int a6, int a7, int a8,
                   int * a9, int * a10);
    int  PrunePath();

    int m_valid; // outer 0x066708 rel +0x00000
    byte *m_grid; // outer 0x06670C rel +0x00004
    int m_width; // outer 0x066710 rel +0x00008
    int m_height; // outer 0x066714 rel +0x0000C
    NAV_POINT m_temp[0x800]; // outer 0x066718 rel +0x00010
    int m_tempCount; // outer 0x06A718 rel +0x04010
    NAV_POINT m_path[0x800]; // outer 0x06A71C rel +0x04014
    int m_pathCount; // outer 0x06E71C rel +0x08014
    float m_scale; // outer 0x06E720 rel +0x08018
    byte m_mapScratch[0x4000]; // outer 0x06E724: zeroed in Init, not otherwise accessed
    NAV_SKY_EVENT m_skyEvent; // outer 0x072724 .. 0x07280B
    int m_mapMode; // outer 0x07280C rel +0x0C104
    int m_combatStarted; // outer 0x072810 rel +0x0C108
    int m_skyEventActive; // outer 0x072814 rel +0x0C10C
    int m_combatState; // outer 0x072818 rel +0x0C110
    int m_classTextures[33]; // outer 0x07281C rel +0x0C114
    int m_selectTexture; // outer 0x0728A0 rel +0x0C198
    int m_classCount; // outer 0x0728A4 rel +0x0C19C
    NAV_WAYPOINT m_waypoints[32]; // outer 0x0728A8 rel +0x0C1A0
    int m_waypointCount; // outer 0x072C28 rel +0x0C520
    NAV_ROUTE_POINT m_routes[64]; // outer 0x072C2C rel +0x0C524
    NAV_VEC3 m_waypointTarget; // outer 0x072F2C .. 0x072F37
    NAV_ENTITY_OBJ *m_coordinator; // outer 0x072F38 rel +0x0C830
    int m_viewportId; // outer 0x072F3C rel +0x0C834
    int m_viewParam; // outer 0x072F40 rel +0x0C838
    int m_fortCannonId; // outer 0x072F44 rel +0x0C83C
    int m_fortId; // outer 0x072F48 rel +0x0C840
    int m_mapActive; // outer 0x072F4C rel +0x0C844
    int m_fortEventState; // outer 0x072F50 rel +0x0C848
    int m_fortEventTimer; // outer 0x072F54 rel +0x0C84C
    float m_viewBaseX0; // outer 0x072F58 rel +0x0C850
    float m_viewBaseX1; // outer 0x072F5C rel +0x0C854
    float m_viewBaseY0; // outer 0x072F60 rel +0x0C858
    float m_viewBaseY1; // outer 0x072F64 rel +0x0C85C
    float m_viewX0; // outer 0x072F68 rel +0x0C860
    float m_viewX1; // outer 0x072F6C rel +0x0C864
    float m_viewY0; // outer 0x072F70 rel +0x0C868
    float m_viewY1; // outer 0x072F74 rel +0x0C86C
    float m_viewVelX; // outer 0x072F78 rel +0x0C870
    float m_viewVelY; // outer 0x072F7C rel +0x0C874
    float m_viewVelZ; // outer 0x072F80 rel +0x0C878
    float m_viewVelW; // outer 0x072F84 rel +0x0C87C
    int m_compassCenterX; // outer 0x072F88 rel +0x0C880
    int m_compassCenterY; // outer 0x072F8C rel +0x0C884
    NAV_VERTEX m_verts[12]; // outer 0x072F90 rel +0x0C888
    int m_compassFanTexture; // outer 0x073110 rel +0x0CA08
    int m_targetMarkerTexture; // outer 0x073114 rel +0x0CA0C
    int m_mapTextureId; // outer 0x073118 rel +0x0CA10
    int m_mapFileData; // outer 0x07311C rel +0x0CA14
    int m_gridWidth; // outer 0x073120 rel +0x0CA18
    int m_gridHeight; // outer 0x073124 rel +0x0CA1C
    int m_gridStride; // outer 0x073128 rel +0x0CA20
    float m_worldToMapScale; // outer 0x07312C rel +0x0CA24
    float m_worldToMapScaleY; // outer 0x073130 rel +0x0CA28
    NAV_TARGET_RECORD m_targets[256]; // outer 0x073134 rel +0x0CA2C
    int m_targetCount; // outer 0x07B534 rel +0x14E2C
    int m_currentId; // outer 0x07B538 rel +0x14E30
    int m_currentIndex; // outer 0x07B53C rel +0x14E34
    int m_showCompass; // outer 0x07B540 rel +0x14E38
    int m_abordageTriggered; // outer 0x07B544 rel +0x14E3C
    NAV_VERTEX m_compassVerts[5]; // outer 0x07B548 rel +0x14E40
    int m_windTexture; // outer 0x07B5E8 rel +0x14EE0
    int m_enemySelectTexture; // outer 0x07B5EC rel +0x14EE4
    byte pad_7B5F0[0x550]; // outer 0x07B5F0: zeroed in Init, no other access
    int m_previousTargetId; // outer 0x07BB40 rel +0x15438
    int m_selectedTargetId; // outer 0x07BB44 rel +0x1543C
    char m_speedText[0x100]; // outer 0x07BB48 rel +0x15440
    char m_headingText[0x100]; // outer 0x07BC48 rel +0x15540
    char m_ammoText[0x100]; // outer 0x07BD48 rel +0x15640
    char m_chargeText[0x100]; // outer 0x07BE48 rel +0x15740
    NAV_PANEL_BAR m_panelBars[4]; // outer 0x07BF48 .. 0x07C067
    int m_compassGearTextureA; // outer 0x07C068 rel +0x15960
    int m_compassGearTextureB; // outer 0x07C06C rel +0x15964
    NAV_VERTEX m_compassA[84]; // outer 0x07C070 rel +0x15968
    NAV_VERTEX m_compassB[84]; // outer 0x07CAF0 rel +0x163E8
    NAV_VERTEX m_compassSrc[84]; // outer 0x07D570 rel +0x16E68
    byte pad_7DFF0[0x4]; // outer 0x07DFF0 rel +0x178E8
    float m_cannonSideX0; // outer 0x07DFF4 rel +0x178EC
    float m_cannonSideX1; // outer 0x07DFF8 rel +0x178F0
    float m_cannonSideX2; // outer 0x07DFFC rel +0x178F4
    float m_cannonSideY0; // outer 0x07E000 rel +0x178F8
    float m_cannonSideY1; // outer 0x07E004 rel +0x178FC
    float m_mapScaleFactor; // outer 0x07E008 rel +0x17900
    int m_cannonSideExtra; // outer 0x07E00C rel +0x17904
    byte pad_7E010[0xC]; // outer 0x07E010 .. 0x07E01B
    RECT_F m_chargeIndicator[3]; // outer 0x07E01C .. 0x07E04B
    byte pad_7E04C[0x10]; // outer 0x07E04C .. 0x07E05B
    int m_damagePanelCenterX; // outer 0x07E05C rel +0x17954
    int m_damagePanelCenterY; // outer 0x07E060 rel +0x17958
    int m_damagePanelExtra; // outer 0x07E064 rel +0x1795C
    int m_whiteTexture; // outer 0x07E068 rel +0x17960
    int m_reservedTexture; // outer 0x07E06C rel +0x17964
    int m_font; // outer 0x07E070 rel +0x17968
    int m_gunsStatusTexture; // outer 0x07E074 rel +0x1796C
    int m_gunsInfoTexture; // outer 0x07E078 rel +0x17970
    float m_compassRadius; // outer 0x07E07C rel +0x17974
    int m_cameraEntityId; // outer 0x07E080 rel +0x17978
    int m_cameraViewId; // outer 0x07E084 rel +0x1797C
    int m_cameraMode; // outer 0x07E088 rel +0x17980
    int m_cameraSubMode; // outer 0x07E08C rel +0x17984
    int m_trackTargets; // outer 0x07E090 rel +0x17988
    int m_targetInfoFlag; // outer 0x07E094 rel +0x1798C
    int m_trackedTargetId; // outer 0x07E098 rel +0x17990
    int m_objectLandTexture; // outer 0x07E09C rel +0x17994
    NAV_DAMAGE_LAYOUT m_damageLayout; // outer 0x07E0A0 .. 0x07E110
    NAV_CHARGE_BAR m_chargeBars[4]; // outer 0x07E114 .. 0x07E193
    int m_selectedAmmo; // outer 0x07E194 rel +0x17A8C
};

enum
{
    NAV_AMMO_CANNONBALLS = 0,
    NAV_AMMO_GRAPES = 1,
    NAV_AMMO_KNIPPELS = 2,
    NAV_AMMO_BOMBS = 3
};

// Second state block at NAVIGATOR + 0x7E198.
class NAVIGATOR_UI
{
public:
    NAVIGATOR_UI();
    ~NAVIGATOR_UI();

    byte pad_ui_0000[0xF0C]; // outer 0x07E198 rel +0x00000
    int m_lastSelectedIndex; // outer 0x07F0A4 rel +0x00F0C
    int m_lastSelectedSub; // outer 0x07F0A8 rel +0x00F10
    byte pad_ui_F14[0xD8]; // outer 0x07F0AC rel +0x00F14
    float m_commandLeft; // outer 0x07F184 rel +0x00FEC
    float m_commandRight; // outer 0x07F188 rel +0x00FF0
    float m_commandTop; // outer 0x07F18C rel +0x00FF4
    float m_commandBottom; // outer 0x07F190 rel +0x00FF8
    int m_commandState; // outer 0x07F194 rel +0x00FFC
    float m_commandUVLeft; // outer 0x07F198 rel +0x01000
    float m_commandUVTop; // outer 0x07F19C rel +0x01004
    int m_commandUVRight; // outer 0x07F1A0 rel +0x01008
    NAV_UI_ROW m_rows[6]; // outer 0x07F1A4 .. 0x07F263
    byte pad_ui_1264[0x40]; // outer 0x07F264 rel +0x010CC
    int m_scrollTop; // outer 0x07F2A4 rel +0x0110C
    int m_scrollBottom; // outer 0x07F2A8 rel +0x01110
    int m_commandLineHeight; // outer 0x07F2AC rel +0x01114
    int m_commandParam; // outer 0x07F2B0 rel +0x01118
    float m_uiScale; // outer 0x07F2B4 rel +0x0111C
    int m_showFriendlyNames; // outer 0x07F2B8 rel +0x01120
    int m_selectedClass; // outer 0x07F2BC rel +0x01124
    float m_nearestTargetDist; // outer 0x07F2C0 rel +0x01128
    float m_nearestOtherDist; // outer 0x07F2C4 rel +0x0112C
    float m_compassAngle; // outer 0x07F2C8 rel +0x01130
    int m_filterEnemies; // outer 0x07F2CC rel +0x01134
    int m_selectedAmmoType; // outer 0x07F2D0 rel +0x01138
    int m_mapButtonTexture; // outer 0x07F2D4 rel +0x0113C
    int m_cityButtonTexture; // outer 0x07F2D8 rel +0x01140
    int m_boardButtonTexture; // outer 0x07F2DC rel +0x01144
    int m_assaultButtonTexture; // outer 0x07F2E0 rel +0x01148
    int m_buttonExtra0; // outer 0x07F2E4 rel +0x0114C
    int m_buttonExtra1; // outer 0x07F2E8 rel +0x01150
    float m_mainButtonX0; // outer 0x07F2EC rel +0x01154
    float m_mainButtonX1; // outer 0x07F2F0 rel +0x01158
    float m_mainButtonY0; // outer 0x07F2F4 rel +0x0115C
    float m_mainButtonY1; // outer 0x07F2F8 rel +0x01160
    float m_mainButtonU0; // outer 0x07F2FC rel +0x01164
    float m_mainButtonU1; // outer 0x07F300 rel +0x01168
    float m_mainButtonV0; // outer 0x07F304 rel +0x0116C
    float m_mainButtonV1; // outer 0x07F308 rel +0x01170
    NAV_MAP_DESCRIPTOR m_startMap; // outer 0x07F30C .. 0x07F353
    NAV_MAP_DESCRIPTOR m_viewMap;  // outer 0x07F354 .. 0x07F39B
    int m_width; // outer 0x07F39C rel +0x01204
    int m_height; // outer 0x07F3A0 rel +0x01208
    float m_camX; // outer 0x07F3A4 rel +0x0120C
    float m_camY; // outer 0x07F3A8 rel +0x01210
    float m_camZ; // outer 0x07F3AC rel +0x01214
    int m_targetMode; // outer 0x07F3B0 rel +0x01218
    int m_fantomCount; // outer 0x07F3B4 rel +0x0121C
    int m_showLabels; // outer 0x07F3B8 rel +0x01220
    int m_interfaceActive; // outer 0x07F3BC rel +0x01224
    float m_zoom; // outer 0x07F3C0 rel +0x01228
    float m_zoomInX0; // outer 0x07F3C4 rel +0x0122C
    float m_zoomInX1; // outer 0x07F3C8 rel +0x01230
    float m_zoomInY1; // outer 0x07F3CC rel +0x01234
    float m_zoomInY0; // outer 0x07F3D0 rel +0x01238
    float m_zoomOutX0; // outer 0x07F3D4 rel +0x0123C
    float m_zoomOutX1; // outer 0x07F3D8 rel +0x01240
    float m_zoomOutY1; // outer 0x07F3DC rel +0x01244
    float m_zoomOutY0; // outer 0x07F3E0 rel +0x01248
    int m_zoomOutHeld; // outer 0x07F3E4 rel +0x0124C
    int m_zoomInHeld; // outer 0x07F3E8 rel +0x01250
    int m_ammoCounts[4]; // outer 0x07F3EC .. 0x07F3FB (cannonballs/grapes/knippels/bombs)
    float m_chargePosX0; // outer 0x07F3FC rel +0x01264
    float m_chargePosX1; // outer 0x07F400 rel +0x01268
    float m_chargePosY0; // outer 0x07F404 rel +0x0126C
    float m_chargePosY1; // outer 0x07F408 rel +0x01270
    NAVIGATOR_SHIP_DATA *m_currentShip; // outer 0x07F40C rel +0x01274
    NAVIGATOR_SHIP_DATA *m_selectedTargetShip; // outer 0x07F410 rel +0x01278
    float m_compassScale; // outer 0x07F414 rel +0x0127C
    int m_cameraActive; // outer 0x07F418 rel +0x01280
    float m_cameraDistance; // outer 0x07F41C rel +0x01284
    int m_dragX; // outer 0x07F420 rel +0x01288
    int m_dragY; // outer 0x07F424 rel +0x0128C
    int m_boardingSkill; // outer 0x07F428 rel +0x01290
    int m_boardingUpgradePerPoint; // outer 0x07F42C rel +0x01294
    int m_boardingUpgradeMin; // outer 0x07F430 rel +0x01298
    int m_boardingUpgradeMax; // outer 0x07F434 rel +0x0129C
};

// The base class: 11-slot interface, 0x158 bytes.
class NAVIGATOR_BASE : public Entity
{
public:
    NAVIGATOR_BASE();
    virtual ~NAVIGATOR_BASE() {}

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_id;                     // +0x004
    dword m_08;                     // +0x008
    dword m_flags;                  // +0x00C
    long  m_handle;                 // +0x010
    byte  pad_014[0x04];            // +0x014 .. +0x017
    dword m_18;                     // +0x018
    byte  pad_01C[0x18];            // +0x01C .. +0x033
    dword m_34;                     // +0x034
    byte  pad_038[0x18];            // +0x038 .. +0x04F
    void *m_50;                     // +0x050
    byte  pad_054[0x30];            // +0x054 .. +0x083
    float m_matrix[16];             // +0x084 .. +0x0C3
    byte  pad_0C4[0x40];            // +0x0C4 .. +0x103
    float m_104[3];                 // +0x104 .. +0x10F
    byte  pad_110[0x30];            // +0x110 .. +0x13F
    float m_value[6];               // +0x140 .. +0x157
};

// Forward declarations for helper interfaces.
class NAV_SERVICE1
{
public:
    virtual ~NAV_SERVICE1();
    virtual void s01();                    // +0x04
    virtual void s02();                    // +0x08
    virtual dword s03(const char * file);  // +0x0C
    virtual void s04();                    // +0x10
    virtual void s05();                    // +0x14
    virtual void s06();                    // +0x18
    virtual void s07();                    // +0x1C
    virtual void s08(dword id);            // +0x20
    virtual void s09(dword id, dword h);   // +0x24
    virtual void s10();                    // +0x28
    virtual void *s11(dword id);           // +0x2C
};

class NAV_SERVICE2
{
public:
    virtual ~NAV_SERVICE2();
    virtual dword s01(const char * name, int * out);
    virtual void s02(dword handle);
    virtual void *s03(dword handle, int * a, int * b, void ** out);
    virtual void s04(dword handle);
    virtual void s05(dword a, dword b);
    virtual dword s06(const char * name);
    virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11();
    virtual void s12(void * verts, dword texture);
    virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18();
    virtual void s19(); virtual void s20(); virtual void s21();
    virtual void s22(); virtual void s23(); virtual void s24();
    virtual void s25(); virtual void s26();
    virtual dword s27(dword a, dword b);
    virtual dword s28(dword a, void * out);
    virtual void s29(); virtual void s30();
    virtual dword s31(void * a, void * b, void * c, void * d, dword e, void * f);
    virtual void s32(); virtual void s33(); virtual void s34();
    virtual void s35(); virtual void s36();
    virtual void s37(dword a);
    virtual void s38(); virtual void s39(); virtual void s40();
    virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44();
};

class NAV_SERVICE3
{
public:
    virtual ~NAV_SERVICE3();
    virtual void s01(const char * name, dword a, dword b);
    virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05();
    virtual void s06(dword a);
    virtual void s07(char * out);
    virtual void s08(); virtual void s09();
    virtual dword s10();
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
};

class NAVIGATOR_API
{
public:
    virtual ~NAVIGATOR_API();
    virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a04();
    virtual dword a05(const char * name, dword a);
    virtual void a06();
    virtual void a07(); virtual void a08(); virtual void a09();
    virtual void a10(); virtual void a11(); virtual void a12();
    virtual void a13(); virtual void a14(); virtual void a15();
    virtual void a16(); virtual void a17(); virtual void a18();
    virtual void a19(); virtual void a20(); virtual void a21();
    virtual void a22(dword a);
    virtual void a23(float x0, float y0, float x1, float y1, dword flags);
    virtual void a24(); virtual void a25(); virtual void a26();
    virtual void a27(); virtual void a28();
    virtual dword a29(void * out);
    virtual void a30(); virtual void a31(); virtual void a32();
    virtual void a33(); virtual void a34();
    virtual dword a35(const char * name, dword a, dword b);
    virtual void a36();
    virtual dword a37(dword id);
    virtual dword a38();
    virtual NAV_ENTITY_DESC *a39(dword index);
    virtual NAV_ENTITY_OBJ *a40(dword id);
    virtual void a41();
    virtual dword a42(const char * name, dword a);
    virtual void a43(); virtual void a44(); virtual void a45();
    virtual dword a46(dword cmd, dword a, dword b, const char * fmt, ...);
    virtual NAV_EVENT_PACKET *a47(dword cmd, dword a, dword b, const char * fmt, ...);
    virtual void a48(); virtual void a49();
    virtual void *a50(dword kind);
    virtual void a51(); virtual void a52(); virtual void a53();
    virtual void a54(); virtual void a55(); virtual void a56();
    virtual void a57(); virtual void a58();
    virtual void *a59(void * src);
    virtual NAVIGATOR_API *a60(dword a);
    virtual void a61(); virtual void a62(dword a, dword b, dword c); virtual void a63();
    virtual dword a64(dword a, dword b, dword c, dword d, dword e);
    virtual void a65(); virtual void a66(); virtual void a67();
    virtual void a68(); virtual void a69(); virtual void a70();
    virtual void a71(); virtual void a72();
    virtual dword a73(dword a);
    virtual void a74();
    virtual dword a75(dword a);
    virtual void a76();
    virtual void a77(); virtual void a78(); virtual void a79();
    virtual void a80(); virtual void a81(); virtual void a82();
    virtual void a83(dword a);
    virtual dword a84(dword id, dword a, dword b, dword c);
    virtual void a85(); virtual void a86();
    virtual dword a87(const char * name, dword a, dword b);
    virtual void a88(dword font);
    virtual void a89(dword font);
    virtual void a90(); virtual void a91(); virtual void a92();
    virtual dword a93(const char * text);
    virtual void a94(dword a, dword b, const char * text);
};

// The exported entity: 11-slot vtable, 0x7F438 bytes.
void __stdcall BuildQuad(float a1, float a2, float a3, float a4, NAV_VERTEX * v);
void __stdcall BuildQuadColor(float a1, float a2, float a3, float a4,
                             float a5, float a6, float a7, float a8,
                             NAV_VERTEX * v);
void __stdcall BuildQuadU(float a1, float a2, float a3, float a4,
                         float a5, float a6, float a7, float a8,
                         NAV_VERTEX * v, float a10);
void __stdcall BuildQuadU2(float a1, float a2, float a3, float a4,
                          float a5, float a6, float a7, float a8,
                          NAV_VERTEX * v, float a10);
void __stdcall BuildQuadRot(float a1, float a2, float a3, float a4,
                           float a5, float a6, float a7, float a8,
                           NAV_VERTEX * v, int a10);
void __stdcall BuildRotatedQuad(float a1, float a2, float a3, float a4,
                                   float a5, float a6, float a7, float a8,
                                   NAV_VERTEX * v);

class NAVIGATOR : public NAVIGATOR_BASE
{
public:
    virtual ~NAVIGATOR();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword iMsg, dword wParam, dword lParam);
    virtual dword ProcessMessage(MESSAGE * message);

    int   UpdateModeText(int a2, int a3);
    void  UpdateCompass();
    int   LoadMap();
    int   BuildMapMask();
    void  SelectAmmo(char * name);
    int   InitMapTexture(char * path);
    int   DrawMap();
    int   AddTarget(int id);
    int   RemoveTarget(int id);
    int   BuildMapData();
    int   UpdateTargets(int delta);
    int   CanTarget(int id);
    int   IsFriendlyTarget(int id);
    int   SendTargetEvent(NAV_EVENT_PACKET * data, int a3, int a4);
    int   CheckTargets(int a2, NAV_VEC3 * pos);
    int   ReduceMip(unsigned short * pixels);
    NAV_VEC3 * FindNearbyPoint(NAV_VEC3 * out, int id, NAV_VEC3 * pos);
    int   UpdateGame(float a3, int a4, int a5);
    int   UpdateCompassUV(int id, void * unused, float scale);
    int   RotateCompassUV(int id, void * unused);

    NAVIGATOR_API *m_api;             // +0x158
    NAVIGATOR_API *m_dispatch;        // +0x15C
    NAV_SERVICE2 *m_service2;         // +0x160
    NAV_SERVICE3 *m_service3;         // +0x164
    NAV_SERVICE1 *m_168;              // +0x168
    NAVIGATOR_IDF m_idf;              // +0x16C
    NAVIGATOR_WORLD m_world;          // +0x2242C
    NAVIGATOR_MAP m_map;              // +0x66708
    NAVIGATOR_UI m_ui;                // +0x7E198
};

// Helpers compiled into the module object sequence.
const char * __stdcall NavParseInt(int * out, const char * text);
const char * __stdcall NavParseFloat(float * out, const char * text);

// Module globals shared by the drawing code.
extern int g_babaTopTexture;     // ref 0x10016F2C
extern int g_babaBottomTexture;  // ref 0x10016F28
extern NAVIGATOR_KEYTABLE * g_keyTable; // ref 0x10017AA8
extern int g_fantomId;           // ref 0x10016F30
extern int dword_100179A0;       // ref 0x100179A0
extern int dword_100179A4;       // ref 0x100179A4
extern void *dword_100179A8[64]; // ref 0x100179A8

// Standalone clock object embedded in the static manager.
class NAV_CLOCK
{
public:
    NAV_CLOCK();
    virtual ~NAV_CLOCK() {}

    dword m_04[6];       // +0x04 .. +0x1B
    dword m_1C[6];       // +0x1C .. +0x33
    dword m_34[6];       // +0x34 .. +0x4B
    float m_4C;          // +0x4C
    int   m_50;          // +0x50
    int   m_54;          // +0x54
    int   m_58;          // +0x58
    byte  pad_5C[0x1C];  // +0x5C .. +0x77
};

// Static manager object in the module .data (vtable 0x10014320).
class NAV_CLOCK_MANAGER : public Entity
{
public:
    NAV_CLOCK_MANAGER();
    virtual ~NAV_CLOCK_MANAGER() {}

    byte  pad_04[0x80];      // +0x004 .. +0x083
    int   m_84;              // +0x084
    int   m_88;              // +0x088
    byte  pad_8C[0x20];        // +0x08C .. +0x0AB
    byte  pad_AC[0x04];      // +0x0AC .. +0x0AF
    NAV_CLOCK m_clock;       // +0x0B0 .. +0x127
    int   m_128;             // +0x128
    byte  pad_12C[0x20];       // +0x12C .. +0x14B
    byte  pad_14C[0x2C];     // +0x14C .. +0x177
    struct
    {
        byte  pad_178[0x54]; // +0x178 .. +0x1CB
        int   m_state;       // +0x1CC
        byte  pad_1D0[0x2E0];// +0x1D0 .. +0x4AF
    } m_clockState;
    byte  pad_4B0[0x24];       // +0x4B0 .. +0x4D3
    byte  pad_4D4[0x2F0];      // +0x4D4 .. +0x7C3
    byte  pad_7C4[0x28];     // +0x7C4 .. +0x7EB
    byte  pad_7EC[0x50];       // +0x7EC .. +0x83B
    byte  pad_83C[0x200];      // +0x83C .. +0xA3B
    struct
    {
        int  value;          // +0xA3C
        byte pad[0x18];      // +0xA40 .. +0xA57
    } m_A3C;                 // +0xA3C .. +0xA57
    int   m_A58;             // +0xA58
    int   m_A5C;             // +0xA5C
};


#endif
