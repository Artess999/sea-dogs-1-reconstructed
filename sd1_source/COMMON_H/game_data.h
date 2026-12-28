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

// Target entity data block embedded by drunkard/twn_fontoms.
struct GAME_TARGET
{
    byte unk_000[0x0C];
    dword flags;
    dword m_animHandle;
    byte unk_014[0xD0];
    float unk_E4;
    byte unk_0E8[0x28];
    GAME_VECTOR m_boundsA;
    GAME_VECTOR m_boundsB;
    GAME_VECTOR unk_128;
    float m_boundsRadius;
    byte unk_138[8];
    float m_x;
    float m_y;
    float m_z;
    float unk_14C;
    float m_angle;
};

#endif
