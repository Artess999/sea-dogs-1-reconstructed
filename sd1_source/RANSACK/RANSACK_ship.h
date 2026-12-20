#ifndef _RANSACK_SHIP_H_
#define _RANSACK_SHIP_H_

#include "RANSACK.h"
#include "RANSACK_win.h"

// ---------------------------------------------------------------------------
// Engine callbacks / overlays used by ShipExchange.
// ---------------------------------------------------------------------------

// Notification packet passed to RansackUiNotify / window OnNotify.  Only the
// command word at +0x04 is inspected by ShipExchange::OnNotify (0x10007760).
struct RANSACK_NOTIFY_EVENT
{
    dword m_00;       // +0x00
    dword m_command;  // +0x04
    dword m_08;       // +0x08
    dword m_0C;       // +0x0C
};

// One ship sub-component object returned by the engine host's GetObject().
// The fleet code only updates its owning-ship pointer at +0x50.
struct RANSACK_SHIP_COMPONENT
{
    byte unk_000[0x50];  // +0x000 .. +0x04F
    void *m_owner;       // +0x050 owning game ship object
};

// The 0x2F0-byte ship data block at game-ship +0x4D4 (swapped wholesale by
// ShipExchange::SwapShips, and copied from the target ship to the prize ship).
struct RANSACK_SHIP_BLOCK_4D4
{
    dword unk_000;          // +0x4D4
    char m_typeName[0x20];  // +0x4D8 localized type/name shown on screen
    char m_filename[0x20];  // +0x4F8 ship model filename
    int m_hitPoints;        // +0x518 hull hit points
    int unk_51C;            // +0x51C
    float m_hullRatio;      // +0x520 hull condition fraction
    int m_524;              // +0x524
    int m_528;              // +0x528
    int m_52C;              // +0x52C
    int unk_530;            // +0x530
    char m_name[0x100];     // +0x534 ship name string
    byte unk_634[0x18C];    // +0x634 .. +0x7BF
    int m_7C0;              // +0x7C0 prize-ship limit / fleet value
};

// The 0x28-byte ship data block at +0x7C4 (swapped wholesale).
struct RANSACK_SHIP_BLOCK_7C4
{
    dword unk_00[10];  // +0x7C4 .. +0x7EB
};

// The 0x50-byte ship data block at +0x7EC (swapped wholesale).
struct RANSACK_SHIP_BLOCK_7EC
{
    dword unk_00;       // +0x7EC
    int m_maxRig;       // +0x7F0 rig hit points / scale
    float m_curRig;     // +0x7F4 current rig value
    float m_rigRatio;   // +0x7F8 current rig fraction
    byte unk_10[0x40];  // +0x7FC .. +0x83B
};

// View of the game ship objects held in dword_1001C064 / dword_1001C068 and
// dword_1001C064+0xA40 (the prize ship).  Fields not touched by this screen
// are kept as typed padding with their reference offsets.
struct RANSACK_GAME_SHIP
{
    byte unk_000[0xAC];                 // +0x000 .. +0x0AB
    int m_actionType;                   // +0x0AC type/task flag set to 3 for a prize
    byte unk_0B0[0x1BC - 0x0B0];        // +0x0B0 .. +0x1BB
    int m_shipId;                       // +0x1BC engine object id
    int unk_1C0;                        // +0x1C0
    int unk_1C4;                        // +0x1C4
    int m_1C8;                          // +0x1C8 copied to the prize ship
    byte unk_1CC[0x4D4 - 0x1CC];        // +0x1CC .. +0x4D3
    RANSACK_SHIP_BLOCK_4D4 m_stats;     // +0x4D4 .. +0x7C3
    RANSACK_SHIP_BLOCK_7C4 m_block7C4;  // +0x7C4 .. +0x7EB
    RANSACK_SHIP_BLOCK_7EC m_block7EC;  // +0x7EC .. +0x83B
    byte unk_83C[0x860 - 0x83C];        // +0x83C .. +0x85F
    int m_860;                          // +0x860 updated ship slot offset
    byte unk_864[0xA3C - 0x864];        // +0x864 .. +0xA3B
    int m_A3C;                          // +0xA3C cleared on the prize ship
    void *m_prizeShip;                  // +0xA40 captured prize ship object
    byte unk_A44[0x4ADC - 0xA44];       // +0xA44 .. +0x4ADB
    int m_navHandle;                    // +0x4ADC engine navigator/event field
    byte unk_4AE0[0x26E1C - 0x4AE0];    // +0x4AE0 .. +0x26E1B
    int m_cameraHandle;                 // +0x26E1C engine camera field
};

// Host interface returned by dispatch event (3018, 5, 0, 0) and kept at
// ShipExchange+0x60.  Only the used virtual slots are named; the other
// slots are required to keep the reference vtable offsets 0xA0/0xA8/0xB8/0x154.
class RANSACK_SHIP_HOST
{
public:
    virtual void slot_00();                                                  // +0x00
    virtual void slot_04();                                                  // +0x04
    virtual void slot_08();                                                  // +0x08
    virtual void slot_0C();                                                  // +0x0C
    virtual void slot_10();                                                  // +0x10
    virtual void slot_14();                                                  // +0x14
    virtual void slot_18();                                                  // +0x18
    virtual void slot_1C();                                                  // +0x1C
    virtual void slot_20();                                                  // +0x20
    virtual void slot_24();                                                  // +0x24
    virtual void slot_28();                                                  // +0x28
    virtual void slot_2C();                                                  // +0x2C
    virtual void slot_30();                                                  // +0x30
    virtual void slot_34();                                                  // +0x34
    virtual void slot_38();                                                  // +0x38
    virtual void slot_3C();                                                  // +0x3C
    virtual void slot_40();                                                  // +0x40
    virtual void slot_44();                                                  // +0x44
    virtual void slot_48();                                                  // +0x48
    virtual void slot_4C();                                                  // +0x4C
    virtual void slot_50();                                                  // +0x50
    virtual void slot_54();                                                  // +0x54
    virtual void slot_58();                                                  // +0x58
    virtual void slot_5C();                                                  // +0x5C
    virtual void slot_60();                                                  // +0x60
    virtual void slot_64();                                                  // +0x64
    virtual void slot_68();                                                  // +0x68
    virtual void slot_6C();                                                  // +0x6C
    virtual void slot_70();                                                  // +0x70
    virtual void slot_74();                                                  // +0x74
    virtual void slot_78();                                                  // +0x78
    virtual void slot_7C();                                                  // +0x7C
    virtual void slot_80();                                                  // +0x80
    virtual void slot_84();                                                  // +0x84
    virtual void slot_88();                                                  // +0x88
    virtual void slot_8C();                                                  // +0x8C
    virtual void slot_90();                                                  // +0x90
    virtual void slot_94();                                                  // +0x94
    virtual void slot_98();                                                  // +0x98
    virtual void slot_9C();                                                  // +0x9C
    virtual void *GetObject(int id);                                         // +0xA0
    virtual void slot_A4();                                                  // +0xA4
    virtual int Invoke(const char *name, int a);                             // +0xA8
    virtual void slot_AC();                                                  // +0xAC
    virtual void slot_B0();                                                  // +0xB0
    virtual void slot_B4();                                                  // +0xB4
    virtual dword Event(dword cmd, dword a, dword b, const char *fmt, ...);  // +0xB8
    virtual void slot_BC();                                                  // +0xBC
    virtual void slot_C0();                                                  // +0xC0
    virtual void slot_C4();                                                  // +0xC4
    virtual void slot_C8();                                                  // +0xC8
    virtual void slot_CC();                                                  // +0xCC
    virtual void slot_D0();                                                  // +0xD0
    virtual void slot_D4();                                                  // +0xD4
    virtual void slot_D8();                                                  // +0xD8
    virtual void slot_DC();                                                  // +0xDC
    virtual void slot_E0();                                                  // +0xE0
    virtual void slot_E4();                                                  // +0xE4
    virtual void slot_E8();                                                  // +0xE8
    virtual void slot_EC();                                                  // +0xEC
    virtual void slot_F0();                                                  // +0xF0
    virtual void slot_F4();                                                  // +0xF4
    virtual void slot_F8();                                                  // +0xF8
    virtual void slot_FC();                                                  // +0xFC
    virtual void slot_100();                                                 // +0x100
    virtual void slot_104();                                                 // +0x104
    virtual void slot_108();                                                 // +0x108
    virtual void slot_10C();                                                 // +0x10C
    virtual void slot_110();                                                 // +0x110
    virtual void slot_114();                                                 // +0x114
    virtual void slot_118();                                                 // +0x118
    virtual void slot_11C();                                                 // +0x11C
    virtual void slot_120();                                                 // +0x120
    virtual void slot_124();                                                 // +0x124
    virtual void slot_128();                                                 // +0x128
    virtual void slot_12C();                                                 // +0x12C
    virtual void slot_130();                                                 // +0x130
    virtual void slot_134();                                                 // +0x134
    virtual void slot_138();                                                 // +0x138
    virtual void slot_13C();                                                 // +0x13C
    virtual void slot_140();                                                 // +0x140
    virtual void slot_144();                                                 // +0x144
    virtual void slot_148();                                                 // +0x148
    virtual void slot_14C();                                                 // +0x14C
    virtual void slot_150();                                                 // +0x150
    virtual int *GetCompartments(int shipId, int *count);                    // +0x154
};

// ---------------------------------------------------------------------------
// Text layout descriptors embedded in ShipExchange.
// ---------------------------------------------------------------------------

// One stat display descriptor produced by RansackParseFormatEx (10003970),
// 0x174 bytes.  21 consecutive entries live at ShipExchange+0x118A4.
struct RANSACK_STAT_TEXT
{
    char m_text[0x100];     // +0x000 text/template
    RECT m_rect;            // +0x100 measured/offset rectangle
    int m_x;                // +0x110 layout x
    int m_y;                // +0x114 layout y
    char m_fontName[0x40];  // +0x118 font face
    int m_fontSize;         // +0x158 font size
    dword m_flags;          // +0x15C anchor flags
    byte pad_160[0x10];     // +0x160 .. +0x16F
    dword m_color;          // +0x170 text color
};

// One title/vignette descriptor produced by RansackParseFormat (100031E0),
// 0x1D0 bytes.  64 entries live at ShipExchange+0x92B4.
struct RANSACK_TITLE_DESC
{
    char m_text[0x100];     // +0x000 text/template
    char m_fontName[0x80];  // +0x100 font face
    int m_x;                // +0x180 layout x
    int m_y;                // +0x184 layout y
    byte pad_188[8];        // +0x188 .. +0x18F
    int m_type;             // +0x190 image/type index
    int m_surface;          // +0x194 rendered image surface
    byte pad_198[0x38];     // +0x198 .. +0x1CF
};

// ---------------------------------------------------------------------------
// ShipExchange window (reference object size 0x14084, vtable 0x100171A8).
// ---------------------------------------------------------------------------
class RansackShipExchange : public RansackWindowBase
{
public:
    RansackShipExchange();
    ~RansackShipExchange();

    virtual int Create();                       // slot 0  0x10006530
    virtual void Show();                        // slot 1  0x10006FE0
    virtual int Activate();                     // slot 2  0x10006FD0
    virtual int Update();                       // slot 4  0x10007640
    virtual int MouseMove(int a2);              // slot 5  0x100076D0
    virtual int Input(int a2, int a3, int a4);  // slot 6  0x100077A0
    virtual BOOL OnNotify(void *p);             // slot 7  0x10007760

    void UpdateShipDisplay(void *shipPtr);        // 0x10006EF0
    int UpdateShipInfo(void *shipPtr, int side);  // 0x10007100
    int SwapShips();                              // 0x10007800

    RANSACK_SHIP_HOST *m_host;               // +0x060 host interface handle
    char m_goldText[0x100];                  // +0x064 t_gold key text
    char m_getShipButtonText[0x100];         // +0x164 #RanSack_GetShipButSkills#
    char m_shipDescriptions[64][0x200];      // +0x264 .. +0x8263 ship .txt data
    RANSACK_DIALOG_SLOT m_buttonSlots[9];    // +0x8264 .. +0x92B3 (ids 0..8)
    RANSACK_TITLE_DESC m_titleDescs[64];     // +0x92B4 .. +0x106B3
    char m_shipNames[64][0x44];              // +0x106B4 .. +0x117B3
    byte unk_117B4[0x58];                    // +0x117B4 .. +0x1180B
    RansackTextPanel *m_editHelp;            // +0x1180C
    RansackTextPanel *m_editDesc;            // +0x11810
    byte unk_11814[4];                       // +0x11814 .. +0x11817
    RansackTextPanel *m_editChar;            // +0x11818
    byte unk_1181C[0x24];                    // +0x1181C .. +0x1183F
    RansackTextPanel *m_editHullPercent[2];  // +0x11840 .. +0x11847
    RansackTextPanel *m_editRigPercent[2];   // +0x11848 .. +0x1184F
    RansackTextPanel *m_editHullHP[2];       // +0x11850 .. +0x11857
    RansackTextPanel *m_editRigHP[2];        // +0x11858 .. +0x1185F
    RansackTextPanel *m_editHullRepair[2];   // +0x11860 .. +0x11867
    RansackTextPanel *m_editRigRepair[2];    // +0x11868 .. +0x1186F
    byte unk_11870[0x10];                    // +0x11870 .. +0x1187F
    RansackTextPanel *m_editHullUpgrade[2];  // +0x11880 .. +0x11887
    RansackTextPanel *m_editCenterSName;     // +0x11888
    RansackTextPanel *m_editCenterSType;     // +0x1188C
    byte unk_11890[0x0C];                    // +0x11890 .. +0x1189B
    int m_shipCountPlus3;                    // +0x1189C world ship count + 3
    byte unk_118A0[4];                       // +0x118A0 .. +0x118A3
    RANSACK_STAT_TEXT m_statTexts[21];       // +0x118A4 .. +0x13727
    char m_hullRepair0Text[0x100];           // +0x13728
    char m_hullRepair1Text[0x100];           // +0x13828
    char m_rigRepair0Text[0x100];            // +0x13928
    char m_rigRepair1Text[0x100];            // +0x13A28
    char m_changeButtonText[0x100];          // +0x13B28 #RansackChangeButClass#
    char m_prizeButtonText[0x100];           // +0x13C28 #RanShip_PrizeButCrew#
    int m_takePrizeFlag;                     // +0x13D28
    RECT m_shipRect;                         // +0x13D2C s_rect
    byte unk_13D3C[0x10];                    // +0x13D3C .. +0x13D4B
    RECT m_shipSpriteRect;                   // +0x13D4C shipsprite_rect
    Ransack2D *m_2d;                         // +0x13D5C
    char m_actionFormat[0x300];              // +0x13D60 #RanShip_BuyButClass#
    POINT m_prevPos;                         // +0x14060 .. +0x14067
    POINT m_curPos;                          // +0x14068 .. +0x1406F
    byte unk_14070[0x14];                    // +0x14070 .. +0x14083
};

void __fastcall RansackShipExchangeButtonNotify(RansackButton *button,
                                                RansackShipExchange *self);  // 0x10007BC0
int __fastcall RansackShipExchangeEditNotify(RansackTextPanel *edit,
                                             RansackShipExchange *self);  // 0x10007F60
void __fastcall RansackShipExchangeSwapCallback(dword arg,
                                                dword button);  // 0x100080B0

#endif
