#ifndef _RANSACK_DATA_H_
#define _RANSACK_DATA_H_

#include "RANSACK.h"
#include "game_data.h"
#include "RANSACK_idf.h"

// Record layouts shared by RansackWorld (same layout as NAVIGATOR_WORLD).

// View of the game ship object used by RansackFindShipIndex.
struct RANSACK_SHIP_MODEL_REF
{
    byte pad_000[0x4F8];   // +0x000 .. +0x4F7
    char filename[0x104];  // +0x4F8
};

// World data: 0x33884 bytes.  The IDF reader sits in place at offset 0.
class RansackWorld
{
public:
    RansackWorld();
    ~RansackWorld();

    const char *GetField(int index, const char *name)
    {
        strcpy(m_default, g_strZero);
        const char *value = m_idf.GetField(index, name);
        if (!value)
            return m_default;
        return value;
    }

    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    int FindShip(const char *filename);
    void CheckAll();

    RansackIdf m_idf;                    // +0x000 .. +0x222BF
    GAME_SHIP_RECORD m_ships[64];        // +0x222C0 .. +0x25ABF
    int m_shipCount;                     // +0x25AC0
    int m_maxShipClass;                  // +0x25AC4
    byte pad_25AC8[0x5C];                // +0x25AC8 .. +0x25B23
    int unk_25B24;                       // +0x25B24
    GAME_CANNON_RECORD m_cannons[32];    // +0x25B28 .. +0x270A7
    int m_cannonCount;                   // +0x270A8
    GAME_NATION_RECORD m_nations[5];     // +0x270AC .. +0x275E7
    int m_nationCount;                   // +0x275E8
    GAME_ISLAND_RECORD m_islands[48];    // +0x275EC .. +0x2AB2B
    int m_islandCount;                   // +0x2AB2C
    int unk_2AB30;                       // +0x2AB30
    int unk_2AB34;                       // +0x2AB34
    GAME_OFFICER_RECORD m_officers[16];  // +0x2AB38 .. +0x2BCB7
    int m_officerCount;                  // +0x2BCB8
    GAME_ITEM_RECORD m_items[128];       // +0x2BCBC .. +0x31EBB
    int m_itemCount;                     // +0x31EBC
    GAME_SKILL_RECORD m_skills[32];      // +0x31EC0 .. +0x3383F
    int m_skillCount;                    // +0x33840
    char m_default[0x40];                // +0x33844 .. +0x33883
};

// Reference 0x10004C80: find the world ship record whose filename matches
// the game ship object's filename string at +0x4F8.  Uses g_worldData.
int __fastcall RansackFindShipIndex(const void *shipObject);

#endif
