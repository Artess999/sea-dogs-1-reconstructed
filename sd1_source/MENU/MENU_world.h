#ifndef _MENU_WORLD_H_
#define _MENU_WORLD_H_

#include "MENU_idf.h"
#include "game_data.h"

// World record layouts for RESOURCE\WORLDS\*.idf (MENU.dll).
                                // size 0x0E0

                                // size 0x0AC

                                // size 0x10C

                                // size 0x11C

                                // size 0x118

                                // size 0x0C4

                                // size 0x0CC

// World data: 0x33884 bytes (0x1000C570).
// The MenuIdf reader occupies +0x000 .. +0x222BF.
class MenuWorld
{
public:
    MenuWorld();
    ~MenuWorld();

    const char * GetField(int index, const char * name)
    {
        strcpy(m_default, a0);
        const char * value = m_idf.GetField(index, name);
        if (!value)
            return m_default;
        return value;
    }

    int LoadShips();              // 0x1000C5C0
    int LoadCannons();            // 0x1000CD20
    int LoadNations();            // 0x1000D080
    int LoadOfficers();           // 0x1000D200
    int LoadItems();              // 0x1000D580
    int FindIsland(const char * name); // 0x1000D6F0
    int LoadSkills();             // 0x1000D750
    int LoadIslands();            // 0x1000D990
    void CheckAll();              // 0x1000DCC0

    MenuIdf m_idf;                // +0x000 .. +0x222BF
    GAME_SHIP_RECORD m_ships[64]; // +0x222C0 .. +0x25ABF
    int   m_shipCount;            // +0x25AC0
    int   m_maxShipClass;         // +0x25AC4
    byte  pad_25AC8[0x5C];        // +0x25AC8 .. +0x25B23
    int   unk_25B24;              // +0x25B24
    GAME_CANNON_RECORD m_cannons[32]; // +0x25B28 .. +0x270A7
    int   m_cannonCount;          // +0x270A8
    GAME_NATION_RECORD m_nations[5]; // +0x270AC .. +0x275E7
    int   m_nationCount;          // +0x275E8
    GAME_ISLAND_RECORD m_islands[48]; // +0x275EC .. +0x2AB2B
    int   m_islandCount;          // +0x2AB2C
    int   unk_2AB30;              // +0x2AB30
    int   unk_2AB34;              // +0x2AB34
    GAME_OFFICER_RECORD m_officers[16]; // +0x2AB38 .. +0x2BCB7
    int   m_officerCount;         // +0x2BCB8
    GAME_ITEM_RECORD m_items[128]; // +0x2BCBC .. +0x31EBB
    int   m_itemCount;            // +0x31EBC
    GAME_SKILL_RECORD m_skills[32]; // +0x31EC0 .. +0x3383F
    int   m_skillCount;           // +0x33840
    char  m_default[0x40];        // +0x33844 .. +0x33883
};                                // size 0x33884

#endif
