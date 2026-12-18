#ifndef _TOOLS_SHIPEDITOR_H_
#define _TOOLS_SHIPEDITOR_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "TOOLS_SHIPEDITOR_strings.h"

// ---------------------------------------------------------------------------
// Binary IDF reader (0x222C0 bytes).
// ---------------------------------------------------------------------------
struct SHIP_EDITOR_IDF_FIELD
{
    dword id;               // +0x00
    char  name[0x40];       // +0x04 .. +0x43
    char  value[0x40];      // +0x44 .. +0x83
};

struct SHIP_EDITOR_IDF_CACHE
{
    dword fieldCount;                  // +0x00
    SHIP_EDITOR_IDF_FIELD fields[32];  // +0x04 .. +0x1083
};

class SHIP_EDITOR_IDF
{
public:
    SHIP_EDITOR_IDF();
    virtual ~SHIP_EDITOR_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;                        // +0x0004
    int   m_recordCount;                    // +0x0008
    dword m_header2;                        // +0x000C
    dword m_fieldCount;                     // +0x0010
    SHIP_EDITOR_IDF_FIELD m_fields[32];     // +0x0014 .. +0x1093
    dword m_cacheEnabled;                   // +0x1094
    int   m_cacheCount;                     // +0x1098
    int   m_cacheNext;                      // +0x109C
    dword m_cacheIds[32];                   // +0x10A0 .. +0x111F
    SHIP_EDITOR_IDF_CACHE m_cache[32];      // +0x1120 .. +0x2219F
    HANDLE m_hFile;                         // +0x221A0
    dword m_currentRecord;                  // +0x221A4
    dword unk_221A8;                        // +0x221A8
    char  m_filename[MAX_PATH];             // +0x221AC .. +0x222AF
    dword *m_offsets;                       // +0x222B0
    dword *m_keys;                          // +0x222B4
    dword unk_222B8;                        // +0x222B8
    int   m_lastFieldIndex;                 // +0x222BC
};

// ---------------------------------------------------------------------------
// World data tables.
// ---------------------------------------------------------------------------
struct SHIP_EDITOR_SHIP
{
    int   m_class;              // +0x000
    char  m_type[0x40];         // +0x004 .. +0x043
    int   m_capacity;           // +0x044
    int   m_maxCrew;            // +0x048
    int   m_minCrew;            // +0x04C
    int   m_length;             // +0x050
    float m_speedRate;          // +0x054
    float m_turnRate;           // +0x058
    int   m_hitPoint;           // +0x05C
    int   m_draft[2];           // +0x060 .. +0x067
    int   m_damageMin;          // +0x068
    int   m_cannonForward;      // +0x06C
    int   m_cannonBack[3];      // +0x070 .. +0x07B
    int   m_deckCannons[3];     // +0x07C .. +0x087
    int   m_cannonCount;        // +0x088
    int   m_cannonTotal;        // +0x08C
    int   m_buyPrice;           // +0x090
    int   m_sellPrice;          // +0x094
    char  m_filename[0x40];     // +0x098 .. +0x0D7
    int   m_nameId;             // +0x0D8
    int   m_weaponType;         // +0x0DC
};

struct SHIP_EDITOR_CANNON
{
    char  m_name[0x40];         // +0x000 .. +0x03F
    int   m_fireRange;          // +0x040
    float m_damage;             // +0x044
    int   m_reloadTime;         // +0x048
    int   m_weight;             // +0x04C
    int   m_price;              // +0x050
    int   unk_54;               // +0x054
    int   m_params[5];          // +0x058 .. +0x06B
    char  m_filename[0x40];     // +0x06C .. +0x0AB
};

struct SHIP_EDITOR_NATION
{
    char  m_name[0x40];         // +0x000 .. +0x03F
    char  m_filename[0x40];     // +0x040 .. +0x07F
    char  m_text[0x40];         // +0x080 .. +0x0BF
    char  m_music[0x4C];        // +0x0C0 .. +0x10B
};

struct SHIP_EDITOR_ISLAND
{
    char  m_class[0x40];        // +0x000 .. +0x03F
    char  m_name[0x40];         // +0x040 .. +0x07F
    char  m_town[0x40];         // +0x080 .. +0x0BF
    char  m_tradeName[0x40];    // +0x0C0 .. +0x0FF
    int   m_nation;             // +0x100
    int   m_mapCell;            // +0x104
    int   m_type[3];            // +0x108 .. +0x113
    int   m_114;                // +0x114
    int   m_118;                // +0x118
};

struct SHIP_EDITOR_OFFICER
{
    char  m_name[0x40];         // +0x000 .. +0x03F
    int   m_class;              // +0x040
    int   m_shipclass;          // +0x044
    int   m_gradation;          // +0x048
    int   m_min;                // +0x04C
    int   m_max;                // +0x050
    char  m_text[0x40];         // +0x054 .. +0x093
    char  m_noExitsText[0x40];  // +0x094 .. +0x0D3
    char  m_filename[0x40];     // +0x0D4 .. +0x113
    int   m_salary;             // +0x114
};

struct SHIP_EDITOR_ITEM
{
    char  m_name[0x40];         // +0x000 .. +0x03F
    dword unk_40;               // +0x040
    char  m_filename[0x40];     // +0x044 .. +0x083
    char  m_description[0x40];  // +0x084 .. +0x0C3
};

struct SHIP_EDITOR_SKILL
{
    char  m_name[0x40];         // +0x000 .. +0x03F
    int   m_upgradePerPoint;    // +0x040
    char  m_filename[0x40];     // +0x044 .. +0x083
    int   m_minValue;           // +0x084
    int   m_maxValue;           // +0x088
    char  m_text[0x40];         // +0x08C .. +0x0CB
};

class SHIP_EDITOR_WORLD
{
public:
    SHIP_EDITOR_WORLD();
    ~SHIP_EDITOR_WORLD();

    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    void CheckAll();

    inline const char * GetField(int index, const char * name)
    {
        strcpy(m_scratch, a0);
        const char * value = m_idf.FindField(index, name);
        if (!value)
            return m_scratch;
        return value;
    }

    SHIP_EDITOR_IDF m_idf;                  // +0x00000 .. +0x222BF
    SHIP_EDITOR_SHIP m_ships[64];           // +0x222C0 .. +0x25ABF
    int   m_shipCount;                      // +0x25AC0
    int   m_shipMaxClass;                   // +0x25AC4
    byte  unk_25AC8[0x5C];                  // +0x25AC8 .. +0x25B23
    dword m_25B24;                          // +0x25B24
    SHIP_EDITOR_CANNON m_cannons[32];       // +0x25B28 .. +0x270A7
    int   m_cannonCount;                    // +0x270A8
    SHIP_EDITOR_NATION m_nations[5];        // +0x270AC .. +0x275E7
    int   m_nationCount;                    // +0x275E8
    SHIP_EDITOR_ISLAND m_islands[48];       // +0x275EC .. +0x2AB2B
    int   m_islandCount;                    // +0x2AB2C
    dword unk_2AB30;                        // +0x2AB30
    dword unk_2AB34;                        // +0x2AB34
    SHIP_EDITOR_OFFICER m_officers[16];     // +0x2AB38 .. +0x2BCB7
    int   m_officerCount;                   // +0x2BCB8
    SHIP_EDITOR_ITEM m_items[128];          // +0x2BCBC .. +0x31EBB
    int   m_itemCount;                      // +0x31EBC
    SHIP_EDITOR_SKILL m_skills[32];         // +0x31EC0 .. +0x3383F
    int   m_skillCount;                     // +0x33840
    char  m_scratch[0x44];                  // +0x33844 .. +0x33887
};

// ---------------------------------------------------------------------------
// Editor state helper objects (global at 0x100453C8).
// ---------------------------------------------------------------------------
class SHIP_EDITOR_TIME
{
public:
    SHIP_EDITOR_TIME();
    virtual ~SHIP_EDITOR_TIME() {}

    dword m_04[6];          // +0x04 .. +0x1B
    dword m_1C[6];          // +0x1C .. +0x33
    dword m_34[6];          // +0x34 .. +0x4B
    float m_4C;             // +0x4C
    dword m_50;             // +0x50
    dword m_54;             // +0x54
    dword m_58;             // +0x58
};

struct SHIP_EDITOR_BODY
{
    byte  pad00[0x44];      // +0x178 .. +0x1BB
    long  m_handle;         // +0x1BC
    dword m_1C0;            // +0x1C0
    dword m_1C4;            // +0x1C4
    dword m_1C8;            // +0x1C8
    int   m_1CC;            // +0x1CC (player skill)
    dword m_1D0;            // +0x1D0
    int   m_1D4[128];       // +0x1D4 .. +0x3D3
    byte  pad3D4[0x338 - 0x25C]; // +0x3D4 .. +0x4AF
};

struct SHIP_EDITOR_STATE_DATA
{
    byte  pad00[4];             // +0x4D4 .. +0x4D7
    char  profileName[0x20];    // +0x4D8 .. +0x4F7
    char  shipFile[0x20];       // +0x4F8 .. +0x517
    int   m_518;                // +0x518 (ship hit points)
    int   m_51C;                // +0x51C (hull value)
    float m_520;                // +0x520 (hull ratio)
    int   m_524;                // +0x524 (ship max crew)
    int   m_528;                // +0x528 (ship min crew)
    int   m_52C;                // +0x52C (crew value)
    float m_530;                // +0x530 (crew ratio)
    byte  pad534[0x20];         // +0x534 .. +0x553
    int   m_554;                // +0x554 (weapon type)
    byte  pad558[8];            // +0x558 .. +0x55F
    int   m_counts[128];        // +0x560 .. +0x75F
    byte  pad760[0x60];         // +0x760 .. +0x7BF
    int   m_7C0;                // +0x7C0 (ship class)
};

struct SHIP_EDITOR_TAIL
{
    dword m_A3C;                // +0xA3C
    byte  pad[0x18];            // +0xA40 .. +0xA57
};

struct SHIP_EDITOR_SKILLS
{
    byte  pad00[0x0C];          // +0x4B0 .. +0x4BB
    int   m_4BC;                // +0x4BC (soldier skill)
    int   m_4C0;                // +0x4C0 (cannoneer skill)
    int   m_4C4;                // +0x4C4 (sailor skill)
    float m_4C8;                // +0x4C8
    float m_4CC;                // +0x4CC
    float m_4D0;                // +0x4D0
};

class SHIP_EDITOR_STATE : public Entity
{
public:
    SHIP_EDITOR_STATE();

    void SetTables(void * goods, void * items);
    int  GetItemCount(const char * name);
    int  AddItemCount(const char * name, int delta);

    byte  m_pad04[0x80];            // +0x004 .. +0x083
    dword m_84;                     // +0x084 (3000)
    dword m_88;                     // +0x088
    byte  m_8C[0x20];               // +0x08C .. +0x0AB
    dword m_AC;                     // +0x0AC
    SHIP_EDITOR_TIME m_time;        // +0x0B0 .. +0x10B
    byte  m_pad10C[0x1C];           // +0x10C .. +0x127
    dword m_128;                    // +0x128
    byte  m_links[0x20];            // +0x12C .. +0x14B
    byte  m_pad14C[0x2C];           // +0x14C .. +0x177
    SHIP_EDITOR_BODY m_body;        // +0x178 .. +0x4AF
    SHIP_EDITOR_SKILLS m_skills;    // +0x4B0 .. +0x4D3
    SHIP_EDITOR_STATE_DATA m_state; // +0x4D4 .. +0x7C3
    byte  m_pad7C4[0x28];           // +0x7C4 .. +0x7EB
    byte  m_7EC[0x50];              // +0x7EC .. +0x83B
    byte  m_83C[0x200];             // +0x83C .. +0xA3B
    SHIP_EDITOR_TAIL m_tail;        // +0xA3C .. +0xA57
    char *m_A58;                    // +0xA58
    char *m_A5C;                    // +0xA5C
};

// ---------------------------------------------------------------------------
// Main ship editor entity (0x28E18 bytes).
// ---------------------------------------------------------------------------
struct SHIP_EDITOR_GOOD
{
    char  m_name[0x27C];    // +0x000 .. +0x27B
    int   m_weight;         // +0x27C
    int   m_type;           // +0x280
    dword pad;              // +0x284
};

// Cursor over the payload starting at MESSAGE::reserved (+0x10).
union SHIP_EDITOR_MESSAGE_CURSOR
{
    dword * words;
    char * text;
};

class SHIP_EDITOR : public Entity
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    int  LoadNameTables();
    void LoadGoods();
    int  BuildUI();
    void UpdateFromControls();
    void OnControlChanged(dword control, dword value, dword arg);
    void SaveShip();
    void LoadShip(const char * name);

    dword m_id;                     // +0x004
    dword m_08;                     // +0x008
    dword m_0C;                     // +0x00C
    byte  m_pad10[0x74];            // +0x010 .. +0x083
    int   m_84;                     // +0x084
    int   m_dirty;                  // +0x088
    long  m_list;                   // +0x08C
    long  m_nameEdit;               // +0x090
    long  m_shipTypeSpin;           // +0x094
    long  m_crewSpin;               // +0x098
    long  m_infoEdit;               // +0x09C
    long  m_playerSkillSpin;        // +0x0A0
    long  m_rigSpin;                // +0x0A4
    long  m_hullSpin;               // +0x0A8
    long  m_cannon12Spin;           // +0x0AC
    long  m_cannon16Spin;           // +0x0B0
    long  m_cannon24Spin;           // +0x0B4
    long  m_cannoneerSpin;          // +0x0B8
    long  m_soldierSpin;            // +0x0BC
    long  m_sailorSpin;             // +0x0C0
    dword m_0C4;                    // +0x0C4
    long  m_ammoSpin1;              // +0x0C8
    long  m_ammoSpin2;              // +0x0CC
    long  m_ammoSpin3;              // +0x0D0
    long  m_ammoSpin4;              // +0x0D4
    byte  m_padD8[0x0C];            // +0x0D8 .. +0x0E3
    long  m_menu;                   // +0x0E4
    long  m_weaponSpin;             // +0x0E8
    char  m_currentShipName[0x100]; // +0x0EC .. +0x1EB
    int   m_selectedWorldShip;      // +0x1EC
    int   m_nationCount;            // +0x1F0
    dword m_1F4;                    // +0x1F4
    int   m_selectedShipIndex;      // +0x1F8
    char  m_nations[16][0x40];      // +0x1FC .. +0x5FB
    SHIP_EDITOR_GOOD m_goods[256];  // +0x5FC .. +0x28DFB
    int   m_goodsCount;             // +0x28DFC
    byte  m_pad28E00[0x18];         // +0x28E00 .. +0x28E17
};

// ---------------------------------------------------------------------------
// Globals and widget helpers.
// ---------------------------------------------------------------------------
extern const float g_inv600;
extern const float g_inv800;

extern int g_eventOwner;
extern VAPI * g_widgetApi;
extern VAPI * g_api;
extern VAPI * g_extraApi;
extern SHIP_EDITOR_WORLD g_world;
extern SHIP_EDITOR_STATE g_shipEditorState;
extern char g_goods[128][0x20];
extern char g_items[128][0x20];
extern char g_emptyText1[4];
extern char g_emptyText2[16];

void __fastcall SetWidgetContext(VAPI * api, dword owner);
int __fastcall CreateEditControl(int id, const char * text,
                                 float x, float y, float w, float h,
                                 int param);
int __fastcall CreateBackgroundControl(int id, int style,
                                       float x, float y, float w, float h);
int __fastcall CreateSpinControl(dword * out, int value, int low, int high,
                                 int id, float x, float y, float w, float h,
                                 int param);
int __fastcall CreateMenuControl(dword * out, int id, float x, float y,
                                 float w, float h, int param);
int __fastcall CreateListControl(dword * out, int id, float x, float y,
                                 float w, float h, const char * title,
                                 int rows);

#endif
