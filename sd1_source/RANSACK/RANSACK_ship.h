#ifndef _RANSACK_SHIP_H_
#define _RANSACK_SHIP_H_

#include "RANSACK.h"
#include "RANSACK_win.h"

#define RANSACK_STAT_TEXT_CAPACITY 256
#define RANSACK_STAT_FONT_CAPACITY 64
#define RANSACK_TITLE_TEXT_CAPACITY 256
#define RANSACK_TITLE_FONT_CAPACITY 128
#define RANSACK_SHIP_TEXT_CAPACITY 256
#define RANSACK_ACTION_FORMAT_CAPACITY 768

#define RANSACK_SHIP_TITLE_COUNT 64
#define RANSACK_SHIP_BUTTON_COUNT 9
#define RANSACK_SHIP_PAIR_COUNT 2
#define RANSACK_SHIP_STAT_COUNT 21
struct RANSACK_NOTIFY_EVENT
{
    dword id;
    dword m_type;
    dword source;
    dword command;
};

struct RANSACK_STAT_TEXT
{
    char m_text[RANSACK_STAT_TEXT_CAPACITY];
    RECT m_rect;
    int m_x;
    int m_y;
    char m_fontName[RANSACK_STAT_FONT_CAPACITY];
    int m_fontSize;
    dword m_flags;
    byte pad_160[0x10];
    dword m_color;
};

struct RANSACK_TITLE_DESC
{
    char m_text[RANSACK_TITLE_TEXT_CAPACITY];
    char m_fontName[RANSACK_TITLE_FONT_CAPACITY];
    int m_x;
    int m_y;
    byte pad_188[8];
    int m_type;
    int m_surface;
    byte pad_198[0x38];
};

enum RANSACK_SHIP_CAPACITY
{
    RANSACK_SHIP_LIST_CAPACITY = 64,
    RANSACK_SHIP_DESCRIPTION_CAPACITY = 512,
    RANSACK_SHIP_NAME_CAPACITY = 68,
    RANSACK_SHIP_NAME_READ_CAPACITY = 64
};

class RansackShipExchange : public UI_WINDOW_BASE
{
public:
    RansackShipExchange();
    ~RansackShipExchange();

    virtual void Create();
    virtual void Show();
    virtual int Activate();
    virtual int Update();
    virtual int MouseMove(int delta);
    virtual int Input(int event, int wParam, int lParam);
    virtual BOOL OnNotify(void *message);

    void UpdateShipDisplay(void *shipPtr);
    int UpdateShipInfo(void *shipPtr, int side);
    int SwapShips();

    VAPI *m_host;
    char m_goldText[RANSACK_SHIP_TEXT_CAPACITY];
    char m_getShipButtonText[RANSACK_SHIP_TEXT_CAPACITY];
    char m_shipDescriptions[RANSACK_SHIP_LIST_CAPACITY][RANSACK_SHIP_DESCRIPTION_CAPACITY];
    UI_DIALOG_SLOT m_buttonSlots[RANSACK_SHIP_BUTTON_COUNT];
    RANSACK_TITLE_DESC m_titleDescs[RANSACK_SHIP_TITLE_COUNT];
    char m_shipNames[RANSACK_SHIP_LIST_CAPACITY][RANSACK_SHIP_NAME_CAPACITY];
    byte unk_117B4[0x58];
    CEdit *m_editHelp;
    CEdit *m_editDesc;
    byte unk_11814[4];
    CEdit *m_editChar;
    byte unk_1181C[0x24];
    CEdit *m_editHullPercent[RANSACK_SHIP_PAIR_COUNT];
    CEdit *m_editRigPercent[RANSACK_SHIP_PAIR_COUNT];
    CEdit *m_editHullHP[RANSACK_SHIP_PAIR_COUNT];
    CEdit *m_editRigHP[RANSACK_SHIP_PAIR_COUNT];
    CEdit *m_editHullRepair[RANSACK_SHIP_PAIR_COUNT];
    CEdit *m_editRigRepair[RANSACK_SHIP_PAIR_COUNT];
    byte unk_11870[0x10];
    CEdit *m_editHullUpgrade[RANSACK_SHIP_PAIR_COUNT];
    CEdit *m_editCenterSName;
    CEdit *m_editCenterSType;
    byte unk_11890[0x0C];
    int m_shipCountPlus3;
    byte unk_118A0[4];
    RANSACK_STAT_TEXT m_statTexts[RANSACK_SHIP_STAT_COUNT];
    char m_hullRepair0Text[RANSACK_SHIP_TEXT_CAPACITY];
    char m_hullRepair1Text[RANSACK_SHIP_TEXT_CAPACITY];
    char m_rigRepair0Text[RANSACK_SHIP_TEXT_CAPACITY];
    char m_rigRepair1Text[RANSACK_SHIP_TEXT_CAPACITY];
    char m_changeButtonText[RANSACK_SHIP_TEXT_CAPACITY];
    char m_prizeButtonText[RANSACK_SHIP_TEXT_CAPACITY];
    int m_takePrizeFlag;
    RECT m_shipRect;
    byte unk_13D3C[0x10];
    RECT m_shipSpriteRect;
    UI_2D *m_ui2d;
    char m_actionFormat[RANSACK_ACTION_FORMAT_CAPACITY];
    POINT m_prevPos;
    POINT m_curPos;
    byte unk_14070[0x14];
};

void __fastcall RansackShipExchangeButtonNotify(CButton *button, RansackShipExchange *self);
int __fastcall RansackShipExchangeEditNotify(CEdit *edit, RansackShipExchange *self);
void __fastcall RansackShipExchangeSwapCallback(dword arg, dword button);

#endif
