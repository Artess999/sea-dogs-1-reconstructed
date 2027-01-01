#ifndef _SHIPYARD_H_
#define _SHIPYARD_H_

#include "TOWN.h"
#include "ui_types.h"

#define TOWN_SHIP_WEAPON_COUNT 3

#define TOWN_SHIPYARD_FILENAME_CAPACITY 128
#define TOWN_WELCOME_TEXT_CAPACITY 512

#define TOWN_SHIPYARD_WEAPON_ALT_COUNT 2
#define TOWN_SHIPYARD_BUTTON_SLOT_COUNT 17
#define TOWN_SHIPYARD_STAT_DESC_COUNT 36

enum TWN_SHIPYARD_CAPACITY
{
    TOWN_TEXT_CAPACITY = 256,
    TOWN_SHIP_DESCRIPTION_CAPACITY = 512,
    TOWN_SHIP_LIST_CAPACITY = 64,
    TOWN_ISLAND_LINE_CAPACITY = 64,
    TOWN_SHIP_NAME_CAPACITY = 68,
    TOWN_SHIP_NAME_READ_CAPACITY = 64
};

struct TWN_SHIPYARD_WEAPON
{
    char m_name[TOWN_TEXT_CAPACITY];
    char m_filename[TOWN_SHIPYARD_FILENAME_CAPACITY];
    int m_price;
    int m_param0;
    int m_param1;
    int m_reloadtime;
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

    char m_goldFormat[TOWN_TEXT_CAPACITY];
    char m_titleText[TOWN_TEXT_CAPACITY];
    char m_shipDescriptions[TOWN_SHIP_LIST_CAPACITY][TOWN_SHIP_DESCRIPTION_CAPACITY];
    dword m_shipImages[TOWN_SHIP_LIST_CAPACITY];
    int m_shipListShipIndex[TOWN_SHIP_LIST_CAPACITY];
    int m_islandLineCount;
    char m_islandLines[TOWN_SHIP_LIST_CAPACITY][TOWN_ISLAND_LINE_CAPACITY];
    char m_boatWelcome[TOWN_WELCOME_TEXT_CAPACITY];
    int m_cannonCost;
    int m_selectedWeaponChoice;
    int m_weaponChoiceCount;
    TWN_SHIPYARD_ALT m_weaponAlts[TOWN_SHIPYARD_WEAPON_ALT_COUNT];
    TWN_SHIPYARD_WEAPON m_weapons[TOWN_SHIP_WEAPON_COUNT];
    RECT m_weaponRects[TOWN_SHIP_WEAPON_COUNT];
    UI_FORMAT_BLOCK m_buttonSlots[TOWN_SHIPYARD_BUTTON_SLOT_COUNT];
    UI_FORMAT_BLOCK m_titleDescs[TOWN_SHIP_LIST_CAPACITY];
    char m_shipNames[TOWN_SHIP_LIST_CAPACITY][TOWN_SHIP_NAME_CAPACITY];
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
    UI_FORMAT m_statDescs[TOWN_SHIPYARD_STAT_DESC_COUNT];
    RECT m_shipRect;
    RECT unk_17478;
    RECT m_rCannonRect;
    UI_2D *m_ui2d;
    char m_buyButClassText[TOWN_TEXT_CAPACITY];
    char m_buyButSellText[TOWN_TEXT_CAPACITY];
    char m_buyButMoneyText[TOWN_TEXT_CAPACITY];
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
