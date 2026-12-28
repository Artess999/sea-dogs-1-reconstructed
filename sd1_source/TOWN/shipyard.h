#ifndef _SHIPYARD_H_
#define _SHIPYARD_H_

#include "TOWN.h"
#include "ui_types.h"

// ---------------------------------------------------------------------------
// Game ship / region overlays used by the Shipyard screen.
// ---------------------------------------------------------------------------

struct TWN_REGION_ENTRY
{
    char name[0x48];             // +0x000
    byte stockA[0x80];           // +0x048
    byte stockB[0x80];           // +0x0C8
    unsigned short m_stock[32];  // +0x148 .. +0x187 trade-region stock
    byte pad_188[0x180];         // +0x188 .. +0x307
    dword m_lastDay;             // +0x308
    dword m_lastMonth;    // +0x30C
    dword m_lastYear;     // +0x310
};

struct TWN_REGION_TABLE
{
    int count;                    // +0x000
    TWN_REGION_ENTRY entries[1];  // +0x004
};

// Ship objects use the shared 0xA60 PLAYER layout.

// ---------------------------------------------------------------------------
// Shipyard data structures.
// ---------------------------------------------------------------------------

struct TWN_SHIPYARD_WEAPON
{
    char m_name[0x100];     // +0x000
    char m_filename[0x80];  // +0x100
    int m_price;            // +0x180
    int m_param0;           // +0x184
    int m_param1;           // +0x188
    int m_reload;           // +0x18C
    int m_image;            // +0x190
};

struct TWN_SHIPYARD_ALT
{
    int weapon;  // +0x00
    int cost;    // +0x04
};

// ---------------------------------------------------------------------------
// Shipyard window (reference object size 0x177C8, vtable 0x1001A168).
// ---------------------------------------------------------------------------

class TWN_SHIPYARD : public UI_WINDOW_BASE
{
public:
    TWN_SHIPYARD();
    ~TWN_SHIPYARD();

    virtual void Create();                      // slot 0  0x10003D10
    virtual void Show();                        // slot 1  0x10004CC0
    virtual int Activate();                     // slot 2  0x10004CB0
    virtual int Update();                       // slot 4  0x10005600
    virtual int MouseMove(int delta);           // slot 5  0x10006830
    virtual int Input(int event, int wParam, int lParam);  // slot 6  0x10006940
    virtual BOOL OnNotify(void *message);                  // slot 7  0x100068F0

    float GetRigPercent();            // 0x10005270
    void UpdateCost();                // 0x10005310
    void UpdateMode(int selectedRow);  // 0x100056C0
    void SelectItem(int index);  // 0x10005C00
    void UpdateWeaponDisplay();  // 0x10005F10
    void UpdateInfo();           // 0x10006120
    void ApplyRepair();          // 0x10006BA0
    int SelectShip(int index);   // 0x10006E10

    char m_goldFormat[0x100];            // +0x060
    char m_titleText[0x100];             // +0x160
    char m_shipDescriptions[64][0x200];  // +0x260 .. +0x825F
    dword m_shipImages[64];              // +0x8260 .. +0x835F
    int m_shipListShipIndex[64];         // +0x8360 .. +0x845F
    int m_islandLineCount;               // +0x8460
    char m_islandLines[64][0x40];        // +0x8464 .. +0x9463
    char m_boatWelcome[0x200];           // +0x9464 .. +0x9663
    int m_cannonCost;                    // +0x9664
    int m_selectedWeaponChoice;          // +0x9668
    int m_weaponChoiceCount;             // +0x966C
    TWN_SHIPYARD_ALT m_weaponAlts[2];    // +0x9670 .. +0x967F
    TWN_SHIPYARD_WEAPON m_weapons[3];    // +0x9680 .. +0x9B3B
    RECT m_weaponRects[3];               // +0x9B3C .. +0x9B6B
    UI_FORMAT_BLOCK m_buttonSlots[17];   // +0x9B6C .. +0xBA3B
    UI_FORMAT_BLOCK m_titleDescs[64];    // +0xBA3C .. +0x12E3B
    char m_shipNames[64][0x44];          // +0x12E3C .. +0x13F3B
    UI_EDITBOX_LAYOUT m_editLayout;      // +0x13F3C .. +0x13F8B
    byte pad_13F8C[4];                   // +0x13F8C .. +0x13F8F
    CScrollBar *m_scroll;                // +0x13F90
    RECT m_shipSpriteRect;               // +0x13F94 .. +0x13FA3
    CEdit *m_editHelp;                   // +0x13FA4
    CEdit *m_editDesc;                   // +0x13FA8
    CEdit *m_editTitle;                  // +0x13FAC
    CEdit *m_editShip;                   // +0x13FB0
    CEdit *m_editChar;                   // +0x13FB4
    CEdit *m_editBuy;                    // +0x13FB8
    CEdit *m_editHull;                   // +0x13FBC
    CEdit *m_editRig;                    // +0x13FC0
    void *unk_13FC4;                     // +0x13FC4
    void *unk_13FC8;                     // +0x13FC8
    CEdit *m_editHullSum;                // +0x13FCC
    CEdit *m_editRigSum;                 // +0x13FD0
    CEdit *m_editSumma;                  // +0x13FD4
    CEdit *m_editDamages;                // +0x13FD8
    CEdit *m_editSummaNew;               // +0x13FDC
    CEdit *m_editHelp2;                  // +0x13FE0
    CEdit *m_editShipType;               // +0x13FE4
    CEdit *m_editShipName;               // +0x13FE8
    CEdit *m_editCannon;                 // +0x13FEC
    int m_minClass;                      // +0x13FF0
    int m_weaponLevel;                   // +0x13FF4
    int m_fleetIndex;                    // +0x13FF8
    int m_dragTimer;                     // +0x13FFC
    int m_dragTarget;                    // +0x14000
    int m_selectedRow;                   // +0x14004
    int m_selectedShip;                  // +0x14008
    int m_actionMode;                    // +0x1400C
    int m_itemCount;                     // +0x14010
    int unk_14014;                       // +0x14014
    UI_FORMAT m_statDescs[36];           // +0x14018 .. +0x17467
    RECT m_shipRect;                     // +0x17468 .. +0x17477
    RECT unk_17478;                      // +0x17478 .. +0x17487
    RECT m_rCannonRect;                  // +0x17488 .. +0x17497
    UI_2D *m_ui2d;                       // +0x17498
    char m_buyButClassText[0x100];       // +0x1749C .. +0x1759B
    char m_buyButSellText[0x100];        // +0x1759C .. +0x1769B
    char m_buyButMoneyText[0x100];       // +0x1769C .. +0x1779B
    int m_hullTarget;                    // +0x1779C
    int m_rigTarget;                     // +0x177A0
    int m_hullBase;                      // +0x177A4
    int m_rigBase;                       // +0x177A8
    int m_hullRepairCost;                // +0x177AC
    int m_rigRepairCost;                 // +0x177B0
    int m_shipValue;                     // +0x177B4
    int m_hullRepairAllCost;             // +0x177B8
    int m_rigRepairAllCost;              // +0x177BC
    int m_sellPrice;                     // +0x177C0
    int m_buyPrice;                      // +0x177C4
};

void __fastcall TWN_ShipyardButtonNotify(CButton *button,
                                         TWN_SHIPYARD *self);  // 0x10006FA0
void __fastcall TWN_ShipyardEditNotify(CEdit *edit,
                                       TWN_SHIPYARD *self);  // 0x10007710
void __fastcall TWN_ShipyardEditBuyNotify(CEdit *edit,
                                          TWN_SHIPYARD *self);  // 0x10007860
void __fastcall TWN_ShipyardShipSelectNotify(CEdit *edit,
                                             TWN_SHIPYARD *self);  // 0x100079A0
void __fastcall TWN_ShipyardSumNotify(CEdit *edit,
                                      TWN_SHIPYARD *self);                // 0x10007A00
int __fastcall TWN_ShipyardDialogCallback(int callbackData, int button);  // 0x10007B00

#endif
