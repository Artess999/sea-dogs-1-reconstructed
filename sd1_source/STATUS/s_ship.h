#ifndef _S_SHIP_H_
#define _S_SHIP_H_

#include "STATUS.h"

// ---------------------------------------------------------------------------
// Helpers implemented outside this translation unit (reference addresses in
// comments).  These are the pieces CSShip calls that are shared with the other
// STATUS panels.
// ---------------------------------------------------------------------------
int __fastcall STATUS_FindShipIndex(STATUS_PLAYER *player);    // 0x10006CF0
int __fastcall STATUS_CalcCargoWeight(STATUS_PLAYER *player);  // 0x10006E80
void __fastcall STATUS_ScaleRect(RECT *rect);                  // 0x10012BA0
void __fastcall STATUS_LoadTextFromFile(char *fileName, void *buffer,
                                        unsigned int elementSize);      // 0x10012E90
void __fastcall STATUS_EditTextCallback(CEdit *edit, UI_PANEL *panel);  // 0x100068C0

// ---------------------------------------------------------------------------
// Player fields the ship panel reads.  STATUS_PLAYER in STATUS.h does not
// expose the ship-name / weapon-array offsets at their physical positions, so
// this view carries the named fields; offsets follow the reference exactly.
// ---------------------------------------------------------------------------
struct STATUS_PLAYER_SHIP_VIEW
{
    byte unk_000[0x4D8];    // +0x000 .. +0x4D7
    char m_shipName[0x20];  // +0x4D8 .. +0x4F7
    char m_model[0x20];     // +0x4F8 .. +0x517
    int m_hullMax;          // +0x518
    int m_hullCur;          // +0x51C
    float m_hullRatio;      // +0x520
    byte unk_524[0x30];     // +0x524 .. +0x553
    int m_weaponIndex;      // +0x554
    byte unk_558[0x298];    // +0x558 .. +0x7EF
    int m_weaponCount;      // +0x7F0
    float unk_7F4;          // +0x7F4
    float unk_7F8;          // +0x7F8
    int m_weaponMasks[16];  // +0x7FC .. +0x83B
};

// One ShipYard weapon row (0x194 bytes).
struct STATUS_WEAPON_INFO
{
    char m_text[0x180];  // +0x000 .. +0x17F
    int m_price;         // +0x180
    int m_param0;        // +0x184
    int m_param1;        // +0x188
    int m_reloadtime;    // +0x18C
    int m_image;         // +0x190
};

// One ship-type name entry (0x44 bytes, the .nme file fills the first 0x40).
struct STATUS_SHIP_TYPE_ENTRY
{
    char m_name[0x40];  // +0x00 .. +0x3F
    int unk_40;         // +0x40
};

// ---------------------------------------------------------------------------
// The CSShip panel (0x1AB44 bytes), vtable 0x1001dc34.
// ---------------------------------------------------------------------------
class CSShip : public UI_PANEL
{
public:
    CSShip();
    ~CSShip();

    virtual dword Init();
    virtual dword Start();

    virtual dword Stop()
    {
        return 1;
    }

    virtual dword Realize();
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);

    void DrawInfo();
    static void __fastcall ButtonCallback(CButton *button, CSShip *self);
    static void __fastcall EditHelpCallback(CEdit *edit, CSShip *self);
    static void __fastcall EditShipNameCallback(CEdit *edit, CSShip *self);

    char m_textGold[0x100];                      // +0x060 .. +0x15F
    char m_textLeaking[0x100];                   // +0x160 .. +0x25F
    char m_shipDesc[64][0x200];                  // +0x260 .. +0x825F
    STATUS_ITEM_DESC m_buttons[64];              // +0x8260 .. +0xF65F
    STATUS_ITEM_DESC m_titles[64];               // +0xF660 .. +0x16A5F
    STATUS_SHIP_TYPE_ENTRY m_shipTypeNames[49];  // +0x16A60 .. +0x17763
    byte pad_17764[0x14];                        // +0x17764 .. +0x17777
    STATUS_WEAPON_INFO m_weapons[3];             // +0x17778 .. +0x17C33
    byte pad_17C34[0x0C];                        // +0x17C34 .. +0x17C3F
    CEdit *m_editChar;                           // +0x17C40
    byte pad_17C44[0x1C];                        // +0x17C44 .. +0x17C5F
    CEdit *m_editShipName;                       // +0x17C60
    CEdit *m_editHullPercent;                    // +0x17C64
    CEdit *m_editRigPercent;                     // +0x17C68
    CEdit *m_editHullHP;                         // +0x17C6C
    CEdit *m_editRigHP;                          // +0x17C70
    CEdit *m_editHullRepair;                     // +0x17C74
    CEdit *m_editRigRepair;                      // +0x17C78
    CEdit *m_editLeaking;                        // +0x17C7C
    CEdit *m_editMastBroken;                     // +0x17C80
    int pad_17C84;                               // +0x17C84
    CEdit *m_editCannon;                         // +0x17C88
    CEdit *m_editShipDesc;                       // +0x17C8C
    CEdit *m_editShipTypeName;                   // +0x17C90
    char m_hullRepairText0[0x100];               // +0x17C94 .. +0x17D93
    char m_hullRepairText1[0x100];               // +0x17D94 .. +0x17E93
    char m_rigRepairText0[0x100];                // +0x17E94 .. +0x17F93
    char m_rigRepairText1[0x100];                // +0x17F94 .. +0x18093
    char m_textHP[0x100];                        // +0x18094 .. +0x18193
    int unk_18194;                               // +0x18194
    int unk_18198;                               // +0x18198
    int unk_1819C;                               // +0x1819C
    int unk_181A0;                               // +0x181A0
    int unk_181A4;                               // +0x181A4
    STATUS_LABEL_DESC m_labelClass;              // +0x181A8
    STATUS_LABEL_DESC unk_label_1831C;           // +0x1831C
    STATUS_LABEL_DESC m_labelSpeedrate;          // +0x18490
    STATUS_LABEL_DESC m_labelTurnrate;           // +0x18604
    STATUS_LABEL_DESC m_labelMaxcrew;            // +0x18778
    STATUS_LABEL_DESC m_labelMincrew;            // +0x188EC
    STATUS_LABEL_DESC m_labelCapacity;           // +0x18A60
    STATUS_LABEL_DESC unk_label_18BD4;           // +0x18BD4
    STATUS_LABEL_DESC m_labelGunports;           // +0x18D48
    STATUS_LABEL_DESC unk_label_18EBC;           // +0x18EBC
    STATUS_LABEL_DESC unk_label_19030;           // +0x19030
    STATUS_LABEL_DESC unk_label_191A4;           // +0x191A4
    STATUS_LABEL_DESC m_labelHull;               // +0x19318
    STATUS_LABEL_DESC m_labelRig;                // +0x1948C
    STATUS_LABEL_DESC m_labelShipTypeName;       // +0x19600
    STATUS_LABEL_DESC unk_label_19774;           // +0x19774
    STATUS_LABEL_DESC unk_label_198E8;           // +0x198E8
    STATUS_LABEL_DESC unk_label_19A5C;           // +0x19A5C
    STATUS_LABEL_DESC unk_label_19BD0;           // +0x19BD0
    STATUS_LABEL_DESC m_labelWeight;             // +0x19D44
    STATUS_LABEL_DESC m_labelBoard;              // +0x19EB8
    STATUS_LABEL_DESC m_labelStern;              // +0x1A02C
    STATUS_LABEL_DESC m_labelCaliberSet;         // +0x1A1A0
    STATUS_LABEL_DESC m_labelCaliberAllowed;     // +0x1A314
    STATUS_LABEL_DESC m_labelShotweight;         // +0x1A488
    STATUS_LABEL_DESC m_labelFirerange;          // +0x1A5FC
    STATUS_LABEL_DESC m_labelReloadrate;         // +0x1A770
    RECT m_shipRect;                             // +0x1A8E4
    RECT unk_rect_1A8F4;                         // +0x1A8F4
    RECT m_shipSpriteRect;                       // +0x1A904
    RECT m_cannonRect;                           // +0x1A914
    STATUS_UI_WRAPPER *m_wrapper;                // +0x1A924
    char m_buyButClass[0x208];                   // +0x1A928 .. +0x1AB2F
    int m_hullPercent;                           // +0x1AB30
    int m_rigPercent;                            // +0x1AB34
    byte pad_1AB38[0x0C];                        // +0x1AB38 .. +0x1AB43
};

// Panel-local empty buffers (reference .bss locations).
extern char g_shipWeaponImagePrefix[4];  // 0x10025F18
extern char g_shipSpriteImagePrefix[4];  // 0x10025F1C
extern char g_shipNoLeakText[4];         // 0x10025F20
extern char g_shipNoMastBrokenText[4];   // 0x10025F24

#endif
