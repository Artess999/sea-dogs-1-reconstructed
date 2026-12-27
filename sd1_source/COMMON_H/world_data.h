#ifndef _WORLD_DATA_H_
#define _WORLD_DATA_H_

#include "idf_reader.h"
#include "game_data.h"

// The canonical world-data table layout (0x33884 bytes). Modules with
// module-specific state derive from this class; module loader bodies stay in
// their owning module.
class WORLD_DATA
{
public:
    WORLD_DATA();
    ~WORLD_DATA();

    const char *GetField(int index, const char *name);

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

    IDF m_idf;                    // +0x00000 .. +0x222BF
    GAME_SHIP m_ships[64];        // +0x222C0 .. +0x25ABF
    int m_shipCount;              // +0x25AC0
    int m_maxShipClass;           // +0x25AC4
    byte unk_25AC8[0x5C];         // +0x25AC8 .. +0x25B23
    int unk_25B24;                // +0x25B24
    GAME_CANNON m_cannons[32];    // +0x25B28 .. +0x270A7
    int m_cannonCount;            // +0x270A8
    GAME_NATION m_nations[5];     // +0x270AC .. +0x275E7
    int m_nationCount;            // +0x275E8
    GAME_ISLAND m_islands[48];    // +0x275EC .. +0x2AB2B
    int m_islandCount;            // +0x2AB2C
    int unk_2AB30;                // +0x2AB30
    int unk_2AB34;                // +0x2AB34
    GAME_OFFICER m_officers[16];  // +0x2AB38 .. +0x2BCB7
    int m_officerCount;           // +0x2BCB8
    GAME_ITEM m_items[128];       // +0x2BCBC .. +0x31EBB
    int m_itemCount;              // +0x31EBC
    GAME_SKILL m_skills[32];      // +0x31EC0 .. +0x3383F
    int m_skillCount;             // +0x33840
    char m_scratch[0x40];         // +0x33844 .. +0x33883
};

#endif
