#ifndef _WORLD_DATA_H_
#define _WORLD_DATA_H_

#include "idf_reader.h"
#include "game_data.h"

#define WORLD_SHIP_CAPACITY 64
#define WORLD_CANNON_CAPACITY 32
#define WORLD_NATION_CAPACITY 5
#define WORLD_ISLAND_CAPACITY 48
#define WORLD_OFFICER_CAPACITY 16
#define WORLD_ITEM_CAPACITY 128
#define WORLD_SKILL_CAPACITY 32
#define WORLD_SCRATCH_CAPACITY 64
class WORLD_DATA
{
public:
    WORLD_DATA();
    ~WORLD_DATA();

    const char *GetField(int recordIndex, const char *name);

    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    void LoadAll();
    void CheckAll();
    int CheckShips();
    int CheckCannons();
    int CheckNations();
    int CheckOfficers();
    int CheckItems();
    int CheckSkills();
    int CheckIslands();
    int FindSkill(const char *name);
    int FindIsland(const char *name);
    int FindShip(const char *name);
    int FindShipIndex(const char *name);
    int RandomShip(int shipClass, int selectAny);

    IDF m_idf;
    GAME_SHIP m_ships[WORLD_SHIP_CAPACITY];
    int m_shipCount;
    int m_maxShipClass;
    byte unk_25AC8[0x5C];
    int unk_25B24;
    GAME_CANNON m_cannons[WORLD_CANNON_CAPACITY];
    int m_cannonCount;
    GAME_NATION m_nations[WORLD_NATION_CAPACITY];
    int m_nationCount;
    GAME_ISLAND m_islands[WORLD_ISLAND_CAPACITY];
    int m_islandCount;
    int unk_2AB30;
    int unk_2AB34;
    GAME_OFFICER m_officers[WORLD_OFFICER_CAPACITY];
    int m_officerCount;
    GAME_ITEM m_items[WORLD_ITEM_CAPACITY];
    int m_itemCount;
    GAME_SKILL m_skills[WORLD_SKILL_CAPACITY];
    int m_skillCount;
    char m_scratch[WORLD_SCRATCH_CAPACITY];
};

#endif
