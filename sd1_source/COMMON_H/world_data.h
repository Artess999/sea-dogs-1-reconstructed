#ifndef _WORLD_DATA_H_
#define _WORLD_DATA_H_

#include "idf_reader.h"
#include "game_data.h"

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
    GAME_SHIP m_ships[64];
    int m_shipCount;
    int m_maxShipClass;
    byte unk_25AC8[0x5C];
    int unk_25B24;
    GAME_CANNON m_cannons[32];
    int m_cannonCount;
    GAME_NATION m_nations[5];
    int m_nationCount;
    GAME_ISLAND m_islands[48];
    int m_islandCount;
    int unk_2AB30;
    int unk_2AB34;
    GAME_OFFICER m_officers[16];
    int m_officerCount;
    GAME_ITEM m_items[128];
    int m_itemCount;
    GAME_SKILL m_skills[32];
    int m_skillCount;
    char m_scratch[0x40];
};

#endif
