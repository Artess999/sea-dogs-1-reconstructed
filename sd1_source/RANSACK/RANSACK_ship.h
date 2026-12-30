#ifndef _RANSACK_SHIP_H_
#define _RANSACK_SHIP_H_

#include "RANSACK.h"
#include "RANSACK_win.h"

struct RANSACK_NOTIFY_EVENT
{
    dword id;
    dword m_type;
    dword source;
    dword command;
};

struct RANSACK_STAT_TEXT
{
    char m_text[0x100];
    RECT m_rect;
    int m_x;
    int m_y;
    char m_fontName[0x40];
    int m_fontSize;
    dword m_flags;
    byte pad_160[0x10];
    dword m_color;
};

struct RANSACK_TITLE_DESC
{
    char m_text[0x100];
    char m_fontName[0x80];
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
    RANSACK_SHIP_DESCRIPTION_CAPACITY = 0x200,
    RANSACK_SHIP_NAME_CAPACITY = 0x44,
    RANSACK_SHIP_NAME_READ_CAPACITY = 0x40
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
    char m_goldText[0x100];
    char m_getShipButtonText[0x100];
    char m_shipDescriptions[RANSACK_SHIP_LIST_CAPACITY][RANSACK_SHIP_DESCRIPTION_CAPACITY];
    UI_DIALOG_SLOT m_buttonSlots[9];
    RANSACK_TITLE_DESC m_titleDescs[64];
    char m_shipNames[RANSACK_SHIP_LIST_CAPACITY][RANSACK_SHIP_NAME_CAPACITY];
    byte unk_117B4[0x58];
    CEdit *m_editHelp;
    CEdit *m_editDesc;
    byte unk_11814[4];
    CEdit *m_editChar;
    byte unk_1181C[0x24];
    CEdit *m_editHullPercent[2];
    CEdit *m_editRigPercent[2];
    CEdit *m_editHullHP[2];
    CEdit *m_editRigHP[2];
    CEdit *m_editHullRepair[2];
    CEdit *m_editRigRepair[2];
    byte unk_11870[0x10];
    CEdit *m_editHullUpgrade[2];
    CEdit *m_editCenterSName;
    CEdit *m_editCenterSType;
    byte unk_11890[0x0C];
    int m_shipCountPlus3;
    byte unk_118A0[4];
    RANSACK_STAT_TEXT m_statTexts[21];
    char m_hullRepair0Text[0x100];
    char m_hullRepair1Text[0x100];
    char m_rigRepair0Text[0x100];
    char m_rigRepair1Text[0x100];
    char m_changeButtonText[0x100];
    char m_prizeButtonText[0x100];
    int m_takePrizeFlag;
    RECT m_shipRect;
    byte unk_13D3C[0x10];
    RECT m_shipSpriteRect;
    UI_2D *m_ui2d;
    char m_actionFormat[0x300];
    POINT m_prevPos;
    POINT m_curPos;
    byte unk_14070[0x14];
};

void __fastcall RansackShipExchangeButtonNotify(CButton *button, RansackShipExchange *self);
int __fastcall RansackShipExchangeEditNotify(CEdit *edit, RansackShipExchange *self);
void __fastcall RansackShipExchangeSwapCallback(dword arg, dword button);

#endif
