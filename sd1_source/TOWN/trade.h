#ifndef _TRADE_H_
#define _TRADE_H_

#include "TOWN.h"
#include "ui_types.h"

#define TOWN_TRADE_TITLE_COUNT 64
#define TOWN_TRADE_TEXT_COUNT 10
#define TOWN_GOODS_COUNT 32
#define TOWN_TRADE_GOODS_LIST_CAPACITY 64
#define TOWN_TRADE_GOODS_LINE_CAPACITY 64

#define TOWN_TRADE_TEXT_CAPACITY 256
#define TOWN_TRADE_MONEY_FORMAT_CAPACITY 512

class TWN_TRADE : public UI_WINDOW_BASE
{
public:
    TWN_TRADE();
    ~TWN_TRADE();

    virtual void Create();
    virtual void Show();
    virtual int Activate();
    virtual int Update();
    virtual int MouseMove(int delta);
    virtual int Input(int event, int wParam, int lParam);
    virtual BOOL OnNotify(void *message);

    void GenerateGoods(int elapsedDays, int lastYear, int lastMonth, int lastDay);

    void BuildGoodsOverlay();
    void DrawRowAdjust(int row, int delta);
    int CalcShipWeight();
    void DrawGoodsRows();
    void DrawTradeInfo();
    void ResetTradeMode(int active);
    void ChangeQuantity(int delta);
    int SelectGoodsRow(int row);

    UI_FORMAT_BLOCK m_slotExit;
    UI_FORMAT_BLOCK m_slotSell;
    UI_FORMAT_BLOCK m_slotBuy;
    UI_FORMAT_BLOCK m_slotSCancel;
    UI_FORMAT_BLOCK m_slotBCancel;
    UI_FORMAT_BLOCK m_slotLeft;
    UI_FORMAT_BLOCK m_slotRight;
    UI_FORMAT_BLOCK m_slotWOnboard;
    UI_FORMAT_BLOCK m_slotWAllowed;
    UI_FORMAT_BLOCK m_slotPrevShip;
    UI_FORMAT_BLOCK m_slotNextShip;
    UI_FORMAT_BLOCK m_slotTovarUp;
    UI_FORMAT_BLOCK m_slotTovarDown;
    UI_FORMAT_BLOCK m_slotTovarUp1;
    UI_FORMAT_BLOCK m_slotTovarDown1;
    UI_FORMAT_BLOCK m_slotAll;
    UI_FORMAT_BLOCK m_slotDescUp;
    UI_FORMAT_BLOCK m_slotDescDown;
    UI_FORMAT_BLOCK m_slotReserved;
    UI_FORMAT_BLOCK m_titleSlots[TOWN_TRADE_TITLE_COUNT];

    UI_FORMAT m_fmtQuant;
    UI_FORMAT m_fmtSum;
    UI_FORMAT m_fmtCost;
    UI_FORMAT m_fmtQuantity;
    UI_FORMAT m_fmtMoney;
    UI_FORMAT m_fmtWeight;
    UI_FORMAT m_fmtCapacity;

    RECT m_rect0;
    RECT m_rect1;
    RECT m_rect2;
    RECT m_rectTovar;
    RECT m_rectReserved;

    int m_xShipTovarName;
    int m_xShipPrice;
    int m_xShipOnBoard;
    int m_xShopStore;
    int m_xShopBuyPrice;
    int m_xShopBalance;
    int m_selectedRow;
    int m_goodsSurface;
    int m_pixelSurface;
    char m_exportLabel[TOWN_TRADE_TEXT_CAPACITY];
    char m_importLabel[TOWN_TRADE_TEXT_CAPACITY];
    char m_moneyFmt[TOWN_TRADE_MONEY_FORMAT_CAPACITY];
    GAME_GOODS m_goods[TOWN_GOODS_COUNT];

    int m_goodsCount;
    int m_goodsCount2;
    int m_tradeMode;
    int m_unitPrice;
    int m_quantity;
    int m_totalSum;
    int m_fleetShipIndex;
    char m_titleTxt[TOWN_TRADE_TEXT_CAPACITY];
    char m_tradeText[TOWN_TRADE_TEXT_COUNT][TOWN_TRADE_TEXT_CAPACITY];
    UI_EDITBOX_LAYOUT m_editBoxLayout;
    byte pad_101DC[4];
    CScrollBar *m_scrollEdit;
    CEdit *m_editHelp;
    CEdit *m_editShipTovars;
    CEdit *m_editShopTovars;
    CEdit *m_editDesc;
    CEdit *m_editChars;
    byte pad_101F8[0x0C];
    CEdit *m_editTitle;
    CEdit *m_editShipName;
    CEdit *m_editShopName;
    dword pad_10210;
    UI_2D *m_ui2d;
};

void __fastcall TwnTradeButtonNotify(CButton *button, TWN_TRADE *trade);
void __fastcall TwnTradeTextDraw(CEdit *panel, TWN_TRADE *trade);
int __fastcall TwnTradeEditNotify(CEdit *panel, TWN_TRADE *trade);

#endif
