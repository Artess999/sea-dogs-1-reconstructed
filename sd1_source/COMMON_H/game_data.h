#ifndef _GAME_DATA_H_
#define _GAME_DATA_H_

#include "d_types.h"
#include "game_vector.h"

#define GAME_DECK_CANNON_COUNT 3

#define GAME_RECORD_NAME_CAPACITY 64
#define GAME_RECORD_FILENAME_CAPACITY 64
#define GAME_RECORD_TEXT_CAPACITY 64
#define GAME_NATION_MUSIC_CAPACITY 76
#define GAME_ITEM_NAME_CAPACITY 68
#define GAME_RECORD_DESCRIPTION_CAPACITY 64
#define GAME_RECORD_CLASS_NAME_CAPACITY 64
#define GAME_GOODS_DESCRIPTION_CAPACITY 512
#define GAME_RECORD_PARAM_COUNT 5

#define GAME_SHIP_DRAFT_COUNT 2
#define GAME_ISLAND_TYPE_COUNT 3
struct GAME_SHIP
{
    int m_class;
    char m_type[GAME_RECORD_NAME_CAPACITY];
    int m_capacity;
    int m_maxcrew;
    int m_mincrew;
    int m_length;
    float m_speedrate;
    float m_turnrate;
    int m_hitpoint;
    int m_draft[GAME_SHIP_DRAFT_COUNT];
    int m_damagemin;
    int m_cannonforward;
    int m_cannonback[GAME_DECK_CANNON_COUNT];
    int m_deckcannons[GAME_DECK_CANNON_COUNT];
    int m_cannonDeckCount;
    int m_cannonstotal;
    int m_buyprice;
    int m_sellprice;
    char m_filename[GAME_RECORD_FILENAME_CAPACITY];
    int m_nameId;
    int m_weaponType;
};

struct GAME_CANNON
{
    char m_name[GAME_RECORD_NAME_CAPACITY];
    float m_firerange;
    float m_damage;
    int m_reloadtime;
    int m_weight;
    int m_price;
    int unk_54;
    int m_params[GAME_RECORD_PARAM_COUNT];
    char m_filename[GAME_RECORD_FILENAME_CAPACITY];
};

struct GAME_NATION
{
    char m_name[GAME_RECORD_NAME_CAPACITY];
    char m_filename[GAME_RECORD_FILENAME_CAPACITY];
    char m_text[GAME_RECORD_TEXT_CAPACITY];
    char m_music[GAME_NATION_MUSIC_CAPACITY];
};

struct GAME_OFFICER
{
    char m_name[GAME_RECORD_NAME_CAPACITY];
    int m_class;
    int m_shipclass;
    int m_gradation;
    int m_min;
    int m_max;
    char m_text[GAME_RECORD_TEXT_CAPACITY];
    char m_noExitsText[GAME_RECORD_TEXT_CAPACITY];
    char m_filename[GAME_RECORD_FILENAME_CAPACITY];
    int m_salary;
};

struct GAME_ITEM
{
    char m_name[GAME_ITEM_NAME_CAPACITY];
    char m_filename[GAME_RECORD_FILENAME_CAPACITY];
    char m_description[GAME_RECORD_DESCRIPTION_CAPACITY];
};

struct GAME_SKILL
{
    char m_name[GAME_RECORD_NAME_CAPACITY];
    int m_upgradePerPoint;
    char m_filename[GAME_RECORD_FILENAME_CAPACITY];
    int m_minValue;
    int m_maxValue;
    char m_text[GAME_RECORD_TEXT_CAPACITY];
};

struct GAME_ISLAND
{
    char m_class[GAME_RECORD_CLASS_NAME_CAPACITY];
    char m_name[GAME_RECORD_NAME_CAPACITY];
    char m_town[GAME_RECORD_NAME_CAPACITY];
    char m_tradeName[GAME_RECORD_NAME_CAPACITY];
    int m_nation;
    int m_mapCell;
    int m_type[GAME_ISLAND_TYPE_COUNT];
    int unk_114;
    int unk_118;
};

struct GAME_GOODS
{
    char m_name[GAME_RECORD_NAME_CAPACITY];
    int m_sellPrice;
    int m_buyPrice;
    int m_unk_48;

    union
    {
        int m_state;
        int m_classMask;
    };

    int m_unk_50;
    char m_description[GAME_GOODS_DESCRIPTION_CAPACITY];
    int m_params[GAME_RECORD_PARAM_COUNT];
    int m_unk_268[5];
    int m_weight;
    int m_type;
    int m_image;
};

#endif
