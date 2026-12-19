#ifndef _GAME_DATA_H_
#define _GAME_DATA_H_

#include "d_types.h"

// GAME_SHIP_RECORD
struct GAME_SHIP_RECORD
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

// GAME_CANNON_RECORD
struct GAME_CANNON_RECORD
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

// GAME_NATION_RECORD
struct GAME_NATION_RECORD
{
    char  name[0x40];             // +0x00
    char  filename[0x40];         // +0x40
    char  text[0x40];             // +0x80
    char  music[0x40];            // +0xC0
    byte  pad_100[0x0C];          // +0x100
};

// GAME_ISLAND_RECORD
struct GAME_ISLAND_RECORD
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

// GAME_OFFICER_RECORD
struct GAME_OFFICER_RECORD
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

// GAME_ITEM_RECORD
struct GAME_ITEM_RECORD
{
    char  name[0x44];             // +0x00
    char  filename[0x40];         // +0x44
    char  description[0x40];      // +0x84
};

// GAME_SKILL_RECORD
struct GAME_SKILL_RECORD
{
    char  name[0x40];             // +0x00
    int   upgradePerPoint;        // +0x40
    char  filename[0x40];         // +0x44
    int   minValue;               // +0x84
    int   maxValue;               // +0x88
    char  text[0x40];             // +0x8C
};

// GAME_SHIP
struct GAME_SHIP
{
    int   m_class;              // +0x000
    char  m_type[0x40];         // +0x004
    int   m_capacity;           // +0x044
    int   m_maxcrew;            // +0x048
    int   m_mincrew;            // +0x04C
    int   m_length;             // +0x050
    float m_speedrate;          // +0x054
    float m_turnrate;           // +0x058
    int   m_hitpoint;           // +0x05C
    int   m_draft[2];           // +0x060
    int   m_damagemin;          // +0x068
    int   m_cannonforward;      // +0x06C
    int   m_cannonback[3];      // +0x070
    int   m_deckcannons[3];     // +0x07C
    int   m_cannons;            // +0x088
    int   m_cannonstotal;       // +0x08C
    int   m_buyprice;           // +0x090
    int   m_sellprice;          // +0x094
    char  m_filename[0x40];     // +0x098
    int   m_nameId;             // +0x0D8
    int   m_weaponType;         // +0x0DC
};

// GAME_CANNON
struct GAME_CANNON
{
    char  m_name[0x40];         // +0x000
    int   m_firerange;          // +0x040
    float m_damage;             // +0x044
    int   m_reloadtime;         // +0x048
    int   m_weight;             // +0x04C
    int   m_price;              // +0x050
    int   m_54;                 // +0x054
    int   m_params[5];          // +0x058 .. +0x06B
    char  m_filename[0x40];     // +0x06C .. +0x0AB
};

// GAME_NATION
struct GAME_NATION
{
    char  m_name[0x40];         // +0x000
    char  m_filename[0x40];     // +0x040
    char  m_text[0x40];         // +0x080
    char  m_music[0x4C];        // +0x0C0 .. +0x10B
};

// GAME_OFFICER
struct GAME_OFFICER
{
    char  m_name[0x40];         // +0x000
    int   m_class;              // +0x040
    int   m_shipclass;          // +0x044
    int   m_gradation;          // +0x048
    int   m_min;                // +0x04C
    int   m_max;                // +0x050
    char  m_text[0x40];         // +0x054
    char  m_noExitsText[0x40];  // +0x094
    char  m_filename[0x40];     // +0x0D4
    int   m_salary;             // +0x114
};

// GAME_ITEM
struct GAME_ITEM
{
    char  m_name[0x40];         // +0x000
    dword m_40;                 // +0x040
    char  m_filename[0x40];     // +0x044
    char  m_description[0x40];  // +0x084
};

// GAME_SKILL
struct GAME_SKILL
{
    char  m_name[0x40];         // +0x000
    int   m_upgradePerPoint;    // +0x040
    char  m_filename[0x40];     // +0x044
    int   m_minValue;           // +0x084
    int   m_maxValue;           // +0x088
    char  m_text[0x40];         // +0x08C
};

// GAME_ISLAND_DATA
struct GAME_ISLAND_DATA
{
    char  m_class[0x40];        // +0x000
    char  m_name[0x40];         // +0x040
    char  m_town[0x40];         // +0x080
    char  m_tradeName[0x40];    // +0x0C0
    int   m_nation;             // +0x100
    int   m_mapCell;            // +0x104
    int   m_type[3];            // +0x108
    int   m_114;                // +0x114
    int   m_118;                // +0x118
};

// GAME_EDITOR_SHIP
struct GAME_EDITOR_SHIP
{
    int   m_class;             // +0x00
    char  m_type[0x40];        // +0x04 .. +0x43
    int   m_capacity;          // +0x44
    int   m_maxCrew;           // +0x48
    int   m_minCrew;           // +0x4C
    int   m_length;            // +0x50
    float m_speedRate;         // +0x54
    float m_turnRate;          // +0x58
    int   m_hitPoint;          // +0x5C
    int   m_draft[2];          // +0x60 .. +0x67
    int   m_damageMin;         // +0x68
    int   m_cannonForward;     // +0x6C
    int   m_cannonBack[3];     // +0x70 .. +0x7B
    int   m_deckCannons[3];    // +0x7C .. +0x87
    int   m_cannonCount;       // +0x88
    int   m_cannonTotal;       // +0x8C
    int   m_buyPrice;          // +0x90
    int   m_sellPrice;         // +0x94
    char  m_filename[0x40];    // +0x98 .. +0xD7
    int   m_nameId;            // +0xD8
    int   m_weaponType;        // +0xDC
};

// GAME_EDITOR_CANNON
struct GAME_EDITOR_CANNON
{
    char  m_name[0x40];        // +0x00 .. +0x3F
    int   m_fireRange;         // +0x40
    float m_damage;            // +0x44
    int   m_reloadTime;        // +0x48
    int   m_weight;            // +0x4C
    int   m_price;             // +0x50
    int   unk_54;              // +0x54
    int   m_params[5];         // +0x58 .. +0x6B
    char  m_filename[0x40];    // +0x6C .. +0xAB
};

// GAME_EDITOR_ITEM
struct GAME_EDITOR_ITEM
{
    char  m_name[0x40];        // +0x00 .. +0x3F
    dword unk_40;              // +0x40
    char  m_filename[0x40];    // +0x44 .. +0x83
    char  m_description[0x40]; // +0x84 .. +0xC3
};

// GAME_EDITOR_NATION
struct GAME_EDITOR_NATION
{
    char  m_name[0x40];        // +0x00 .. +0x3F
    char  m_filename[0x40];    // +0x40 .. +0x7F
    char  m_text[0x40];        // +0x80 .. +0xBF
    char  m_music[0x40];       // +0xC0 .. +0xFF
    byte  unk_100[0x0C];       // +0x100 .. +0x10B
};

// GAME_EDITOR_OFFICER
struct GAME_EDITOR_OFFICER
{
    char  m_name[0x40];        // +0x00 .. +0x3F
    int   m_class;             // +0x40
    int   m_shipClass;         // +0x44
    int   m_gradation;         // +0x48
    int   m_min;               // +0x4C
    int   m_max;               // +0x50
    char  m_text[0x40];        // +0x54 .. +0x93
    char  m_noExitsText[0x40]; // +0x94 .. +0xD3
    char  m_filename[0x40];    // +0xD4 .. +0x113
    int   m_salary;            // +0x114
};

// GAME_EDITOR_ISLAND
struct GAME_EDITOR_ISLAND
{
    char  m_class[0x40];       // +0x00 .. +0x3F
    char  m_name[0x40];        // +0x40 .. +0x7F
    char  m_town[0x40];        // +0x80 .. +0xBF
    char  m_tradeName[0x40];   // +0xC0 .. +0xFF
    int   m_nation;            // +0x100
    int   m_mapCell;           // +0x104
    int   m_type[3];           // +0x108 .. +0x113
    byte  unk_114[0x08];       // +0x114 .. +0x11B
};


// Shared game-info prefix (VAPI::v31()). The flags/name aliases match the
// module-local spellings used before consolidation.
struct GAME_INFO
{
    byte  unk_00[0x14];
    union
    {
        dword flags;
        dword m_flags14;
    };
    byte  unk_18[0x5C];
    union
    {
        char name[1];
        char m_name[1];
    };
};

// Island record view used by INTRODUCTION/TARGET.
struct GAME_ISLAND_VIEW
{
    char  m_00[0x40];
    char  m_40[0x40];
    char  m_80[0x40];
    char  m_C0[0x40];
    int   m_nation;
    int   m_mapCell;
    int   m_type[3];
    int   m_114;
    int   m_118;
};


// Target entity data block embedded by drunkard/twn_fontoms.
struct GAME_TARGET
{
    byte  unk_000[0x0C];
    dword flags;
    dword m_010;
    byte  unk_014[0xD0];
    float m_E4;
    byte  unk_0E8[0x28];
    float m_110[3];
    float m_11C[3];
    float m_128[3];
    float m_134;
    byte  unk_138[8];
    float m_140;
    float m_144;
    float m_148;
    float m_14C;
    float m_150;
};

#endif
