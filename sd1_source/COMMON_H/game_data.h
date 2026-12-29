#ifndef _GAME_DATA_H_
#define _GAME_DATA_H_

#include "d_types.h"
#include "game_vector.h"

// Shared world record layouts for the game tables (ships.idf, cannons.idf,
// nations.idf, islands_x.idf, officer.idf, items.idf, skills.idf).

struct GAME_SHIP
{
    int m_class;            // +0x000
    char m_type[0x40];      // +0x004
    int m_capacity;         // +0x044
    int m_maxcrew;          // +0x048
    int m_mincrew;          // +0x04C
    int m_length;           // +0x050
    float m_speedrate;      // +0x054
    float m_turnrate;       // +0x058
    int m_hitpoint;         // +0x05C
    int m_draft[2];         // +0x060
    int m_damagemin;        // +0x068
    int m_cannonforward;    // +0x06C
    int m_cannonback[3];    // +0x070
    int m_deckcannons[3];   // +0x07C
    int m_cannons;          // +0x088
    int m_cannonstotal;     // +0x08C
    int m_buyprice;         // +0x090
    int m_sellprice;        // +0x094
    char m_filename[0x40];  // +0x098
    int m_nameId;           // +0x0D8
    int m_weaponType;       // +0x0DC
};  // size 0xE0

struct GAME_CANNON
{
    char m_name[0x40];      // +0x000
    int m_firerange;        // +0x040
    float m_damage;         // +0x044
    int m_reloadtime;       // +0x048
    int m_weight;           // +0x04C
    int m_price;            // +0x050
    int unk_54;             // +0x054
    int m_params[5];        // +0x058 .. +0x06B
    char m_filename[0x40];  // +0x06C .. +0x0AB
};  // size 0xAC

struct GAME_NATION
{
    char m_name[0x40];      // +0x000
    char m_filename[0x40];  // +0x040
    char m_text[0x40];      // +0x080
    char m_music[0x4C];     // +0x0C0 .. +0x10B
};  // size 0x10C

struct GAME_OFFICER
{
    char m_name[0x40];         // +0x000
    int m_class;               // +0x040
    int m_shipclass;           // +0x044
    int m_gradation;           // +0x048
    int m_min;                 // +0x04C
    int m_max;                 // +0x050
    char m_text[0x40];         // +0x054
    char m_noExitsText[0x40];  // +0x094
    char m_filename[0x40];     // +0x0D4
    int m_salary;              // +0x114
};  // size 0x118

struct GAME_ITEM
{
    char m_name[0x44];         // +0x000
    char m_filename[0x40];     // +0x044
    char m_description[0x40];  // +0x084
};  // size 0xC4

struct GAME_SKILL
{
    char m_name[0x40];      // +0x000
    int m_upgradePerPoint;  // +0x040
    char m_filename[0x40];  // +0x044
    int m_minValue;         // +0x084
    int m_maxValue;         // +0x088
    char m_text[0x40];      // +0x08C
};  // size 0xCC

struct GAME_ISLAND
{
    char m_class[0x40];      // +0x000
    char m_name[0x40];       // +0x040
    char m_town[0x40];       // +0x080
    char m_tradeName[0x40];  // +0x0C0
    int m_nation;            // +0x100
    int m_mapCell;           // +0x104
    int m_type[3];           // +0x108
    int unk_114;             // +0x114
    int unk_118;             // +0x118
};  // size 0x11C

struct GAME_GOODS
{
    char m_name[0x40];  // +0x000
    int m_sellPrice;    // +0x040
    int m_buyPrice;     // +0x044
    int m_unk_48;       // +0x048

    union
    {
        int m_state;      // +0x04C TOWN trade state (0 none, 1 export, 2 import)
        int m_classMask;  // +0x04C RANSACK class/nation mask
    };

    int m_unk_50;               // +0x050
    char m_description[0x200];  // +0x054
    int m_params[5];            // +0x254
    int m_unk_268[5];           // +0x268
    int m_weight;               // +0x27C
    int m_type;                 // +0x280
    int m_image;                // +0x284
};  // size 0x288

#endif
