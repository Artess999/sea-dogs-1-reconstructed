#ifndef _MENU_WORLD_H_
#define _MENU_WORLD_H_

#include "MENU_idf.h"

// World record layouts for RESOURCE\WORLDS\*.idf (MENU.dll).
struct MENU_SHIP_RECORD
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
};                                // size 0x0E0

struct MENU_CANNON_RECORD
{
    char  name[0x40];             // +0x000
    int   fireRange;              // +0x040
    float damage;                 // +0x044
    int   reloadTime;             // +0x048
    int   weight;                 // +0x04C
    int   price;                  // +0x050
    int   unk_54;                 // +0x054
    int   params[5];              // +0x058
    char  filename[0x40];         // +0x06C
};                                // size 0x0AC

struct MENU_NATION_RECORD
{
    char  name[0x40];             // +0x000
    char  filename[0x40];         // +0x040
    char  text[0x40];             // +0x080
    char  music[0x40];            // +0x0C0
    byte  pad_100[0x0C];          // +0x100
};                                // size 0x10C

struct MENU_ISLAND_RECORD
{
    char  className[0x40];        // +0x000
    char  name[0x40];             // +0x040
    char  town[0x40];             // +0x080
    char  tradeName[0x40];        // +0x0C0
    int   nation;                 // +0x100
    int   mapCell;                // +0x104
    int   type[3];                // +0x108
    int   pad_114[2];             // +0x114
};                                // size 0x11C

struct MENU_OFFICER_RECORD
{
    char  name[0x40];             // +0x000
    int   officerClass;           // +0x040
    int   shipClass;              // +0x044
    int   gradation;              // +0x048
    int   minValue;               // +0x04C
    int   maxValue;               // +0x050
    char  text[0x40];             // +0x054
    char  noExitsText[0x40];      // +0x094
    char  filename[0x40];         // +0x0D4
    int   salary;                 // +0x114
};                                // size 0x118

struct MENU_ITEM_RECORD
{
    char  name[0x44];             // +0x000
    char  filename[0x40];         // +0x044
    char  description[0x40];      // +0x084
};                                // size 0x0C4

struct MENU_SKILL_RECORD
{
    char  name[0x40];             // +0x000
    int   upgradePerPoint;        // +0x040
    char  filename[0x40];         // +0x044
    int   minValue;               // +0x084
    int   maxValue;               // +0x088
    char  text[0x40];             // +0x08C
};                                // size 0x0CC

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
    MENU_SHIP_RECORD m_ships[64]; // +0x222C0 .. +0x25ABF
    int   m_shipCount;            // +0x25AC0
    int   m_maxShipClass;         // +0x25AC4
    byte  pad_25AC8[0x5C];        // +0x25AC8 .. +0x25B23
    int   unk_25B24;              // +0x25B24
    MENU_CANNON_RECORD m_cannons[32]; // +0x25B28 .. +0x270A7
    int   m_cannonCount;          // +0x270A8
    MENU_NATION_RECORD m_nations[5]; // +0x270AC .. +0x275E7
    int   m_nationCount;          // +0x275E8
    MENU_ISLAND_RECORD m_islands[48]; // +0x275EC .. +0x2AB2B
    int   m_islandCount;          // +0x2AB2C
    int   unk_2AB30;              // +0x2AB30
    int   unk_2AB34;              // +0x2AB34
    MENU_OFFICER_RECORD m_officers[16]; // +0x2AB38 .. +0x2BCB7
    int   m_officerCount;         // +0x2BCB8
    MENU_ITEM_RECORD m_items[128]; // +0x2BCBC .. +0x31EBB
    int   m_itemCount;            // +0x31EBC
    MENU_SKILL_RECORD m_skills[32]; // +0x31EC0 .. +0x3383F
    int   m_skillCount;           // +0x33840
    char  m_default[0x40];        // +0x33844 .. +0x33883
};                                // size 0x33884

#endif
