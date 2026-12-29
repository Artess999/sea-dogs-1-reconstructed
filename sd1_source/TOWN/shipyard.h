#ifndef _SHIPYARD_H_
#define _SHIPYARD_H_

#include "TOWN.h"
#include "ui_types.h"

struct TWN_REGION_ENTRY
{
    char name[0x48];
    byte stockA[0x80];
    byte stockB[0x80];
    unsigned short m_stock[32];
    byte pad_188[0x180];
    dword m_lastDay;
    dword m_lastMonth;
    dword m_lastYear;
};

struct TWN_REGION_TABLE
{
    int count;
    TWN_REGION_ENTRY entries[1];
};

struct TWN_SHIPYARD_WEAPON
{
    char m_name[0x100];
    char m_filename[0x80];
    int m_price;
    int m_param0;
    int m_param1;
    int m_reload;
    int m_image;
};

struct TWN_SHIPYARD_ALT
{
    int weapon;
    int cost;
};

class TWN_SHIPYARD : public UI_WINDOW_BASE
{
public:
    TWN_SHIPYARD();
    ~TWN_SHIPYARD();

    virtual void Create();
    virtual void Show();
    virtual int Activate();
    virtual int Update();
    virtual int MouseMove(int delta);
    virtual int Input(int event, int wParam, int lParam);
    virtual BOOL OnNotify(void *message);

    float GetRigPercent();
    void UpdateCost();
    void UpdateMode(int selectedRow);
    void SelectItem(int index);
    void UpdateWeaponDisplay();
    void UpdateInfo();
    void ApplyRepair();
    int SelectShip(int index);

    char m_goldFormat[0x100];
    char m_titleText[0x100];
    char m_shipDescriptions[64][0x200];
    dword m_shipImages[64];
    int m_shipListShipIndex[64];
    int m_islandLineCount;
    char m_islandLines[64][0x40];
    char m_boatWelcome[0x200];
    int m_cannonCost;
    int m_selectedWeaponChoice;
    int m_weaponChoiceCount;
    TWN_SHIPYARD_ALT m_weaponAlts[2];
    TWN_SHIPYARD_WEAPON m_weapons[3];
    RECT m_weaponRects[3];
    UI_FORMAT_BLOCK m_buttonSlots[17];
    UI_FORMAT_BLOCK m_titleDescs[64];
    char m_shipNames[64][0x44];
    UI_EDITBOX_LAYOUT m_editLayout;
    byte pad_13F8C[4];
    CScrollBar *m_scroll;
    RECT m_shipSpriteRect;
    CEdit *m_editHelp;
    CEdit *m_editDesc;
    CEdit *m_editTitle;
    CEdit *m_editShip;
    CEdit *m_editChar;
    CEdit *m_editBuy;
    CEdit *m_editHull;
    CEdit *m_editRig;
    void *unk_13FC4;
    void *unk_13FC8;
    CEdit *m_editHullSum;
    CEdit *m_editRigSum;
    CEdit *m_editSumma;
    CEdit *m_editDamages;
    CEdit *m_editSummaNew;
    CEdit *m_editHelp2;
    CEdit *m_editShipType;
    CEdit *m_editShipName;
    CEdit *m_editCannon;
    int m_minClass;
    int m_weaponLevel;
    int m_fleetIndex;
    int m_dragTimer;
    int m_dragTarget;
    int m_selectedRow;
    int m_selectedShip;
    int m_actionMode;
    int m_itemCount;
    int unk_14014;
    UI_FORMAT m_statDescs[36];
    RECT m_shipRect;
    RECT unk_17478;
    RECT m_rCannonRect;
    UI_2D *m_ui2d;
    char m_buyButClassText[0x100];
    char m_buyButSellText[0x100];
    char m_buyButMoneyText[0x100];
    int m_hullTarget;
    int m_rigTarget;
    int m_hullBase;
    int m_rigBase;
    int m_hullRepairCost;
    int m_rigRepairCost;
    int m_shipValue;
    int m_hullRepairAllCost;
    int m_rigRepairAllCost;
    int m_sellPrice;
    int m_buyPrice;
};

void __fastcall TWN_ShipyardButtonNotify(CButton *button, TWN_SHIPYARD *self);
void __fastcall TWN_ShipyardEditNotify(CEdit *edit, TWN_SHIPYARD *self);
void __fastcall TWN_ShipyardEditBuyNotify(CEdit *edit, TWN_SHIPYARD *self);
void __fastcall TWN_ShipyardShipSelectNotify(CEdit *edit, TWN_SHIPYARD *self);
void __fastcall TWN_ShipyardSumNotify(CEdit *edit, TWN_SHIPYARD *self);
int __fastcall TWN_ShipyardDialogCallback(int callbackData, int button);

#endif
