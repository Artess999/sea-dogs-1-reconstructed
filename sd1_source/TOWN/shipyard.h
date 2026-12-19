#ifndef _SHIPYARD_H_
#define _SHIPYARD_H_

#include "TOWN.h"
#include "ui_types.h"

// ---------------------------------------------------------------------------
// Game ship / region overlays used by the Shipyard screen.
// ---------------------------------------------------------------------------

struct TWN_REGION_ENTRY
{
    char  name[0x48];       // +0x000
    byte  stockA[0x80];     // +0x048
    byte  stockB[0x80];     // +0x0C8
    byte  pad_148[0x1C0];   // +0x148 .. +0x307
    dword field_308;        // +0x308
    dword field_30C;        // +0x30C
    dword field_310;        // +0x310
};

struct TWN_REGION_TABLE
{
    int             count;      // +0x000
    TWN_REGION_ENTRY entries[1];// +0x004
};

struct TWN_GAME_SHIP
{
    byte  pad_000[0x50];        // +0x000 .. +0x04F
    dword unk_050;              // +0x050
    byte  pad_054[0x30];        // +0x054 .. +0x083
    int   field_084;            // +0x084
    int   field_088;            // +0x088
    byte  pad_08C[0x10];        // +0x08C .. +0x09B
    TWN_REGION_TABLE * regions; // +0x09C
    byte  pad_0A0[0x50];        // +0x0A0 .. +0x0EF
    dword field_F0;             // +0x0F0
    dword field_F4;             // +0x0F4
    dword field_F8;             // +0x0F8
    byte  pad_0FC[0x2C];        // +0x0FC .. +0x127
    TWN_GAME_SHIP * field_128;  // +0x128
    byte  pad_12C[4];           // +0x12C .. +0x12F
    TWN_GAME_SHIP * fleet[7];   // +0x130 .. +0x14B
    byte  pad_14C[0x2C];        // +0x14C .. +0x177
    char  title[0x20];          // +0x178 .. +0x197
    byte  pad_198[0x2C];        // +0x198 .. +0x1C3
    int   field_1C4;            // +0x1C4
    byte  pad_1C8[4];           // +0x1C8 .. +0x1CB
    int   monthCount;           // +0x1CC
    int   timeAccum;            // +0x1D0
    int   items[128];           // +0x1D4 .. +0x3D3
    int   pad_3D4;              // +0x3D4
    int   field_3D8;            // +0x3D8
    byte  pad_3DC[4];           // +0x3DC .. +0x3DF
    int   field_3E0;            // +0x3E0
    byte  pad_3E4[0x84];        // +0x3E4 .. +0x467
    char  islandName[0x40];     // +0x468 .. +0x4A7
    int   field_4A8;            // +0x4A8
    byte  pad_4AC[0x2C];        // +0x4AC .. +0x4D7
    char  typeName[0x20];       // +0x4D8 .. +0x4F7
    char  filename[0x20];       // +0x4F8 .. +0x517
    int   hullMax;              // +0x518
    int   hullCur;              // +0x51C
    float hullRatio;            // +0x520
    int   crewMax;              // +0x524
    int   unk_528;              // +0x528
    int   crewCur;              // +0x52C
    float crewRatio;            // +0x530
    byte  pad_534[0x20];        // +0x534 .. +0x553
    int   field_554;            // +0x554
    byte  pad_558[0x228];       // +0x558 .. +0x77F
    int   field_780[16];        // +0x780 .. +0x7BF
    int   field_7C0;            // +0x7C0
    byte  pad_7C4[0x2C];        // +0x7C4 .. +0x7EF
    int   field_7F0;            // +0x7F0
    byte  pad_7F4[4];           // +0x7F4 .. +0x7F7
    float field_7F8;            // +0x7F8
    int   field_7FC[16];        // +0x7FC .. +0x83B
    int   field_83C[9];         // +0x83C .. +0x85F
    int   field_860;            // +0x860
    int   field_864;            // +0x864
    byte  pad_868[0x1D4];       // +0x868 .. +0xA3B
    int   field_A3C;            // +0xA3C
    TWN_GAME_SHIP * field_A40[6]; // +0xA40 .. +0xA57
    int   pad_A58;              // +0xA58 .. +0xA5B

    // 0x100021C0: remove a ship from the fleet array.
    int FleetRemove(TWN_GAME_SHIP * other);
    // 0x10002220: update crew/time progression for this ship and leaders.
    int UpdateCrew(int amount);
    // 0x10002380: assign a ship to one of the player's ship slots.
    int FleetAssign(TWN_GAME_SHIP * other);
    // 0x10002400: ship stat calculation used by TOWN::Realize.
    int TWN_ShipCalc(unsigned int index);
};

// ---------------------------------------------------------------------------
// Shipyard data structures.
// ---------------------------------------------------------------------------

struct TWN_SHIPYARD_WEAPON
{
    char  m_name[0x100];        // +0x000
    char  m_filename[0x80];     // +0x100
    int   m_price;              // +0x180
    int   m_param0;             // +0x184
    int   m_param1;             // +0x188
    int   m_reload;             // +0x18C
    int   m_image;              // +0x190
};

struct TWN_SHIPYARD_ALT
{
    int   weapon;               // +0x00
    int   cost;                 // +0x04
};

struct TWN_SHIPYARD_NOTIFY
{
    dword m_00;                 // +0x00
    dword m_command;            // +0x04
    dword m_08;                 // +0x08
    dword m_0C;                 // +0x0C
};

// 0x10005270: average rig condition percentage of dword_1001F540.
float TWN_GetRigPercent();

// ---------------------------------------------------------------------------
// Shipyard window (reference object size 0x177C8, vtable 0x1001A168).
// ---------------------------------------------------------------------------

class TWN_SHIPYARD : public TWN_WINDOW_BASE
{
public:
    TWN_SHIPYARD();
    ~TWN_SHIPYARD();

    virtual int Create();                       // slot 0  0x10003D10
    virtual void Show();                        // slot 1  0x10004CC0
    virtual int Activate();                     // slot 2  0x10004CB0
    virtual int Update();                       // slot 4  0x10005600
    virtual int MouseMove(int a2);              // slot 5  0x10006830
    virtual int Input(int a2, int a3, int a4);  // slot 6  0x10006940
    virtual BOOL OnNotify(void * p);            // slot 7  0x100068F0

    int UpdateCost();                           // 0x10005310
    int UpdateMode(int a2);                     // 0x100056C0
    void SelectItem(int index);                 // 0x10005C00
    int UpdateWeaponDisplay();                  // 0x10005F10
    int UpdateInfo();                           // 0x10006120
    int ApplyRepair();                          // 0x10006BA0
    int SelectShip(int index);                  // 0x10006E10

    char m_goldFormat[0x100];                   // +0x060
    char m_titleText[0x100];                    // +0x160
    char m_shipDescriptions[64][0x200];         // +0x260 .. +0x825F
    dword m_shipImages[64];                     // +0x8260 .. +0x835F
    int   m_shipListShipIndex[64];              // +0x8360 .. +0x845F
    int   m_islandLineCount;                    // +0x8460
    char  m_islandLines[64][0x40];              // +0x8464 .. +0x9463
    char  m_boatWelcome[0x200];                 // +0x9464 .. +0x9663
    int   m_cannonCost;                         // +0x9664
    int   m_selectedWeaponChoice;               // +0x9668
    int   m_weaponChoiceCount;                  // +0x966C
    TWN_SHIPYARD_ALT m_weaponAlts[2];           // +0x9670 .. +0x967F
    TWN_SHIPYARD_WEAPON m_weapons[3];           // +0x9680 .. +0x9B3B
    RECT  m_weaponRects[3];                     // +0x9B3C .. +0x9B6B
    TWN_UI_FORMAT m_buttonSlots[17];            // +0x9B6C .. +0xBA3B
    TWN_UI_FORMAT m_titleDescs[64];             // +0xBA3C .. +0x12E3B
    char  m_shipNames[64][0x44];                // +0x12E3C .. +0x13F3B
    UI_EDITBOX_LAYOUT m_editLayout;            // +0x13F3C .. +0x13F8B
    byte  pad_13F8C[4];                         // +0x13F8C .. +0x13F8F
    TWN_EDITBOX * m_scroll;                     // +0x13F90
    RECT  m_shipSpriteRect;                     // +0x13F94 .. +0x13FA3
    TWN_TEXTPANEL * m_editHelp;                 // +0x13FA4
    TWN_TEXTPANEL * m_editDesc;                 // +0x13FA8
    TWN_TEXTPANEL * m_editTitle;                // +0x13FAC
    TWN_TEXTPANEL * m_editShip;                 // +0x13FB0
    TWN_TEXTPANEL * m_editChar;                 // +0x13FB4
    TWN_TEXTPANEL * m_editBuy;                  // +0x13FB8
    TWN_TEXTPANEL * m_editHull;                 // +0x13FBC
    TWN_TEXTPANEL * m_editRig;                  // +0x13FC0
    void * unk_13FC4;                           // +0x13FC4
    void * unk_13FC8;                           // +0x13FC8
    TWN_TEXTPANEL * m_editHullSum;              // +0x13FCC
    TWN_TEXTPANEL * m_editRigSum;               // +0x13FD0
    TWN_TEXTPANEL * m_editSumma;                // +0x13FD4
    TWN_TEXTPANEL * m_editDamages;              // +0x13FD8
    TWN_TEXTPANEL * m_editSummaNew;             // +0x13FDC
    TWN_TEXTPANEL * m_editHelp2;                // +0x13FE0
    TWN_TEXTPANEL * m_editShipType;             // +0x13FE4
    TWN_TEXTPANEL * m_editShipName;             // +0x13FE8
    TWN_TEXTPANEL * m_editCannon;               // +0x13FEC
    int   m_minClass;                           // +0x13FF0
    int   m_weaponLevel;                        // +0x13FF4
    int   m_fleetIndex;                         // +0x13FF8
    int   m_dragTimer;                          // +0x13FFC
    int   m_dragTarget;                         // +0x14000
    int   m_selectedRow;                        // +0x14004
    int   m_selectedShip;                       // +0x14008
    int   m_actionMode;                         // +0x1400C
    int   m_itemCount;                          // +0x14010
    int   unk_14014;                            // +0x14014
    UI_FORMAT m_statDescs[36];           // +0x14018 .. +0x17467
    RECT  m_shipRect;                           // +0x17468 .. +0x17477
    RECT  unk_17478;                            // +0x17478 .. +0x17487
    RECT  m_rCannonRect;                        // +0x17488 .. +0x17497
    TWN_2D * m_2d;                              // +0x17498
    char  m_buyButClassText[0x100];             // +0x1749C .. +0x1759B
    char  m_buyButSellText[0x100];              // +0x1759C .. +0x1769B
    char  m_buyButMoneyText[0x100];             // +0x1769C .. +0x1779B
    int   m_hullTarget;                         // +0x1779C
    int   m_rigTarget;                          // +0x177A0
    int   m_hullBase;                           // +0x177A4
    int   m_rigBase;                            // +0x177A8
    int   m_hullRepairCost;                     // +0x177AC
    int   m_rigRepairCost;                      // +0x177B0
    int   m_shipValue;                          // +0x177B4
    int   m_hullRepairAllCost;                  // +0x177B8
    int   m_rigRepairAllCost;                   // +0x177BC
    int   m_sellPrice;                          // +0x177C0
    int   m_buyPrice;                           // +0x177C4
};

void __fastcall TWN_ShipyardButtonNotify(TWN_BUTTON * button,
                                         TWN_SHIPYARD * self);     // 0x10006FA0
void __fastcall TWN_ShipyardEditNotify(TWN_TEXTPANEL * edit,
                                       TWN_SHIPYARD * self);       // 0x10007710
void __fastcall TWN_ShipyardEditBuyNotify(TWN_TEXTPANEL * edit,
                                          TWN_SHIPYARD * self);    // 0x10007860
void __fastcall TWN_ShipyardShipSelectNotify(TWN_TEXTPANEL * edit,
                                             TWN_SHIPYARD * self); // 0x100079A0
void __fastcall TWN_ShipyardSumNotify(TWN_TEXTPANEL * edit,
                                      TWN_SHIPYARD * self);        // 0x10007A00
int __fastcall TWN_ShipyardDialogCallback(int arg, int button);   // 0x10007B00

#endif
