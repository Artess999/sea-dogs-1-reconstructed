#ifndef _S_SHIP_H_
#define _S_SHIP_H_

#include "STATUS.h"

#define STATUS_WEAPON_COUNT 3

#define STATUS_WEAPON_TEXT_CAPACITY 384
#define STATUS_SHIP_TYPE_NAME_CAPACITY 64
#define STATUS_SHIP_TEXT_CAPACITY 256
#define STATUS_SHIP_BUY_BUTTON_TEXT_CAPACITY 520

#define STATUS_SHIP_TYPE_COUNT 49
int __fastcall STATUS_FindShipIndex(PLAYER *player);
int __fastcall STATUS_CalcCargoWeight(PLAYER *player);
void __fastcall STATUS_ScaleRect(RECT *rect);
void __fastcall LoadTextFromFile(char *fileName, void *buffer, unsigned int elementSize);
void __fastcall STATUS_EditTextCallback(CEdit *edit, UI_PANEL *panel);

struct STATUS_WEAPON_INFO
{
    char m_text[STATUS_WEAPON_TEXT_CAPACITY];
    int m_price;
    int m_param0;
    int m_param1;
    int m_reloadtime;
    int m_image;
};

struct STATUS_SHIP_TYPE_ENTRY
{
    char m_name[STATUS_SHIP_TYPE_NAME_CAPACITY];
    int unk_40;
};

enum STATUS_SHIP_CAPACITY
{
    STATUS_SHIP_LIST_CAPACITY = 64,
    STATUS_SHIP_DESCRIPTION_CAPACITY = 512
};

class CSShip : public UI_PANEL
{
public:
    CSShip();
    ~CSShip();

    virtual void Init();
    virtual void Start();

    virtual BOOL Stop()
    {
        return 1;
    }

    virtual BOOL Realize();
    virtual BOOL Execute(DWORD DeltaTime);
    virtual BOOL ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam);

    void DrawInfo();
    static void __fastcall ButtonCallback(CButton *b, char *Temp);
    static void __fastcall EditHelpCallback(CEdit *e, char *Temp);
    static void __fastcall EditShipNameCallback(CEdit *e, char *Temp);

    char m_textGold[STATUS_SHIP_TEXT_CAPACITY];
    char m_textLeaking[STATUS_SHIP_TEXT_CAPACITY];
    char m_shipDesc[STATUS_SHIP_LIST_CAPACITY][STATUS_SHIP_DESCRIPTION_CAPACITY];
    STATUS_ITEM_DESC m_buttons[STATUS_TITLE_COUNT];
    STATUS_ITEM_DESC m_titles[STATUS_TITLE_COUNT];
    STATUS_SHIP_TYPE_ENTRY m_shipTypeNames[STATUS_SHIP_TYPE_COUNT];
    byte pad_17764[0x14];
    STATUS_WEAPON_INFO m_weapons[STATUS_WEAPON_COUNT];
    byte pad_17C34[0x0C];
    CEdit *m_editChar;
    byte pad_17C44[0x1C];
    CEdit *m_editShipName;
    CEdit *m_editHullPercent;
    CEdit *m_editRigPercent;
    CEdit *m_editHullHP;
    CEdit *m_editRigHP;
    CEdit *m_editHullRepair;
    CEdit *m_editRigRepair;
    CEdit *m_editLeaking;
    CEdit *m_editMastBroken;
    int pad_17C84;
    CEdit *m_editCannon;
    CEdit *m_editShipDesc;
    CEdit *m_editShipTypeName;
    char m_hullRepairText0[STATUS_SHIP_TEXT_CAPACITY];
    char m_hullRepairText1[STATUS_SHIP_TEXT_CAPACITY];
    char m_rigRepairText0[STATUS_SHIP_TEXT_CAPACITY];
    char m_rigRepairText1[STATUS_SHIP_TEXT_CAPACITY];
    char m_textHP[STATUS_SHIP_TEXT_CAPACITY];
    int unk_18194;
    int unk_18198;
    int unk_1819C;
    int unk_181A0;
    int unk_181A4;
    STATUS_LABEL_DESC m_labelClass;
    STATUS_LABEL_DESC unk_label_1831C;
    STATUS_LABEL_DESC m_labelSpeedrate;
    STATUS_LABEL_DESC m_labelTurnrate;
    STATUS_LABEL_DESC m_labelMaxcrew;
    STATUS_LABEL_DESC m_labelMincrew;
    STATUS_LABEL_DESC m_labelCapacity;
    STATUS_LABEL_DESC unk_label_18BD4;
    STATUS_LABEL_DESC m_labelGunports;
    STATUS_LABEL_DESC unk_label_18EBC;
    STATUS_LABEL_DESC unk_label_19030;
    STATUS_LABEL_DESC unk_label_191A4;
    STATUS_LABEL_DESC m_labelHull;
    STATUS_LABEL_DESC m_labelRig;
    STATUS_LABEL_DESC m_labelShipTypeName;
    STATUS_LABEL_DESC unk_label_19774;
    STATUS_LABEL_DESC unk_label_198E8;
    STATUS_LABEL_DESC unk_label_19A5C;
    STATUS_LABEL_DESC unk_label_19BD0;
    STATUS_LABEL_DESC m_labelWeight;
    STATUS_LABEL_DESC m_labelBoard;
    STATUS_LABEL_DESC m_labelStern;
    STATUS_LABEL_DESC m_labelCaliberSet;
    STATUS_LABEL_DESC m_labelCaliberAllowed;
    STATUS_LABEL_DESC m_labelShotweight;
    STATUS_LABEL_DESC m_labelFirerange;
    STATUS_LABEL_DESC m_labelReloadrate;
    RECT m_shipRect;
    RECT unk_rect_1A8F4;
    RECT m_shipSpriteRect;
    RECT m_cannonRect;
    UI_2D *m_wrapper;
    char m_buyButClass[STATUS_SHIP_BUY_BUTTON_TEXT_CAPACITY];
    int m_hullPercent;
    int m_rigPercent;
    byte pad_1AB38[0x0C];
};

extern char g_shipWeaponImagePrefix[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_shipSpriteImagePrefix[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_shipNoLeakText[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_shipNoMastBrokenText[STATUS_EMPTY_TEXT_CAPACITY];

#endif
