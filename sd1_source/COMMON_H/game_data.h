#ifndef _GAME_DATA_H_
#define _GAME_DATA_H_

#include "d_types.h"
#include "game_vector.h"

struct GAME_SHIP
{
    int m_class;
    char m_type[0x40];
    int m_capacity;
    int m_maxcrew;
    int m_mincrew;
    int m_length;
    float m_speedrate;
    float m_turnrate;
    int m_hitpoint;
    int m_draft[2];
    int m_damagemin;
    int m_cannonforward;
    int m_cannonback[3];
    int m_deckcannons[3];
    int m_cannonDeckCount;
    int m_cannonstotal;
    int m_buyprice;
    int m_sellprice;
    char m_filename[0x40];
    int m_nameId;
    int m_weaponType;
};

struct GAME_CANNON
{
    char m_name[0x40];
    int m_firerange;
    float m_damage;
    int m_reloadtime;
    int m_weight;
    int m_price;
    int unk_54;
    int m_params[5];
    char m_filename[0x40];
};

struct GAME_NATION
{
    char m_name[0x40];
    char m_filename[0x40];
    char m_text[0x40];
    char m_music[0x4C];
};

struct GAME_OFFICER
{
    char m_name[0x40];
    int m_class;
    int m_shipclass;
    int m_gradation;
    int m_min;
    int m_max;
    char m_text[0x40];
    char m_noExitsText[0x40];
    char m_filename[0x40];
    int m_salary;
};

struct GAME_ITEM
{
    char m_name[0x44];
    char m_filename[0x40];
    char m_description[0x40];
};

struct GAME_SKILL
{
    char m_name[0x40];
    int m_upgradePerPoint;
    char m_filename[0x40];
    int m_minValue;
    int m_maxValue;
    char m_text[0x40];
};

struct GAME_ISLAND
{
    char m_class[0x40];
    char m_name[0x40];
    char m_town[0x40];
    char m_tradeName[0x40];
    int m_nation;
    int m_mapCell;
    int m_type[3];
    int unk_114;
    int unk_118;
};

struct GAME_GOODS
{
    char m_name[0x40];
    int m_sellPrice;
    int m_buyPrice;
    int m_unk_48;

    union
    {
        int m_state;
        int m_classMask;
    };

    int m_unk_50;
    char m_description[0x200];
    int m_params[5];
    int m_unk_268[5];
    int m_weight;
    int m_type;
    int m_image;
};

#endif
