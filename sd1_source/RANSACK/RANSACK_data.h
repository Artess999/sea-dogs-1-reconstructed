#ifndef _RANSACK_DATA_H_
#define _RANSACK_DATA_H_

#include "RANSACK.h"
#include "RANSACK_idf.h"

// Record layouts shared by RansackWorld (same layout as NAVIGATOR_WORLD).
struct RANSACK_SHIP_RECORD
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

struct RANSACK_WEAPON_RECORD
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

struct RANSACK_NATION_RECORD
{
    char  name[0x40];             // +0x00
    char  filename[0x40];         // +0x40
    char  text[0x40];             // +0x80
    char  music[0x40];            // +0xC0
    byte  pad_100[0x0C];          // +0x100
};

struct RANSACK_ISLAND_RECORD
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

struct RANSACK_OFFICER_RECORD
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

struct RANSACK_ITEM_RECORD
{
    char  name[0x44];             // +0x00
    char  filename[0x40];         // +0x44
    char  description[0x40];      // +0x84
};

struct RANSACK_SKILL_RECORD
{
    char  name[0x40];             // +0x00
    int   upgradePerPoint;        // +0x40
    char  filename[0x40];         // +0x44
    int   minValue;               // +0x84
    int   maxValue;               // +0x88
    char  text[0x40];             // +0x8C
};

// View of the game ship object used by RansackFindShipIndex.
struct RANSACK_SHIP_MODEL_REF
{
    byte  pad_000[0x4F8];         // +0x000 .. +0x4F7
    char  filename[0x104];        // +0x4F8
};

// World data: 0x33884 bytes.  The IDF reader sits in place at offset 0.
class RansackWorld
{
public:
    RansackWorld();
    ~RansackWorld();

    const char * GetField(int index, const char * name)
    {
        strcpy(m_default, a0);
        const char * value = m_idf.GetField(index, name);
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
    int FindShip(const char * filename);
    void CheckAll();

    RansackIdf m_idf;                 // +0x000 .. +0x222BF
    RANSACK_SHIP_RECORD m_ships[64];  // +0x222C0 .. +0x25ABF
    int   m_shipCount;                // +0x25AC0
    int   m_maxShipClass;             // +0x25AC4
    byte  pad_25AC8[0x5C];            // +0x25AC8 .. +0x25B23
    int   unk_25B24;                    // +0x25B24
    RANSACK_WEAPON_RECORD m_cannons[32]; // +0x25B28 .. +0x270A7
    int   m_cannonCount;              // +0x270A8
    RANSACK_NATION_RECORD m_nations[5];  // +0x270AC .. +0x275E7
    int   m_nationCount;              // +0x275E8
    RANSACK_ISLAND_RECORD m_islands[48]; // +0x275EC .. +0x2AB2B
    int   m_islandCount;              // +0x2AB2C
    int   unk_2AB30;                    // +0x2AB30
    int   unk_2AB34;                    // +0x2AB34
    RANSACK_OFFICER_RECORD m_officers[16]; // +0x2AB38 .. +0x2BCB7
    int   m_officerCount;             // +0x2BCB8
    RANSACK_ITEM_RECORD m_items[128]; // +0x2BCBC .. +0x31EBB
    int   m_itemCount;                // +0x31EBC
    RANSACK_SKILL_RECORD m_skills[32]; // +0x31EC0 .. +0x3383F
    int   m_skillCount;               // +0x33840
    char  m_default[0x40];            // +0x33844 .. +0x33883
};

// Reference 0x10004C80: find the world ship record whose filename matches
// the game ship object's filename string at +0x4F8.  Uses dword_1001A894.
int __fastcall RansackFindShipIndex(const void * shipObject);

#endif
