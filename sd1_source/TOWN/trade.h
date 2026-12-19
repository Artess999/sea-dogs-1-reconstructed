#ifndef _TRADE_H_
#define _TRADE_H_

#include "TOWN.h"

// Engine ship object view used by the trade screen (offset-compatible with
// the ship object stored in dword_1001F53C / dword_1001F540 / dword_1001DBE8).
struct TWN_TRADE_SHIP_VIEW
{
    byte  unk_000[0x468];   // +0x000 .. +0x467
    char  islandName[0x40]; // +0x468
    byte  unk_4A8[0x30];    // +0x4A8 .. +0x4D7
    char  name[0x20];       // +0x4D8
    byte  unk_4F8[0x68];    // +0x4F8 .. +0x55F
    int   cargo[32];        // +0x560 .. +0x5DF
    byte  unk_5E0[0x45C];   // +0x5E0 .. +0xA3B
    int   field_A3C;        // +0xA3C
};

// Region/port stock entry addressed by dword_1001F528.
struct TWN_TRADE_REGION_VIEW
{
    byte          unk_000[0x48];  // +0x000 .. +0x047
    signed char   stockA[0x80];   // +0x048
    signed char   stockB[0x80];   // +0x0C8
    unsigned short stock[32];     // +0x148
};

// One trade good entry (reference stride 0x288).
struct TWN_TRADE_GOOD
{
    char  name[0x40];         // +0x000
    int   sellPrice;          // +0x040
    int   buyPrice;           // +0x044
    int   unk_48;             // +0x048
    int   state;              // +0x04C (0 none, 1 export, 2 import)
    int   unk_50;             // +0x050
    char  description[0x200]; // +0x054
    int   params[5];          // +0x254
    int   unk_268[5];         // +0x268
    int   weight;             // +0x27C
    int   type;               // +0x280
    int   image;              // +0x284
};

class TWN_TRADE : public TWN_WINDOW_BASE
{
public:
    TWN_TRADE();
    ~TWN_TRADE();

    virtual int Create();
    virtual void Show();
    virtual int Activate();
    virtual int Update();
    virtual int MouseMove(int a2);
    virtual int Input(int a2, int a3, int a4);
    virtual BOOL OnNotify(void * p);

    void GenerateGoods(int a2, int a3, int a4, int a5);

    void   BuildGoodsOverlay();
    void   DrawRowAdjust(int row, int delta);
    int    CalcShipWeight();
    void   DrawGoodsRows();
    void   DrawTradeInfo();
    void   ResetTradeMode(int active);
    void   ChangeQuantity(int delta);
    int    SelectGoodsRow(int row);

    TWN_UI_FORMAT m_slotExit;        // +0x060
    TWN_UI_FORMAT m_slotSell;        // +0x230
    TWN_UI_FORMAT m_slotBuy;         // +0x400
    TWN_UI_FORMAT m_slotSCancel;     // +0x5D0
    TWN_UI_FORMAT m_slotBCancel;     // +0x7A0
    TWN_UI_FORMAT m_slotLeft;        // +0x970
    TWN_UI_FORMAT m_slotRight;       // +0xB40
    TWN_UI_FORMAT m_slotWOnboard;    // +0xD10
    TWN_UI_FORMAT m_slotWAllowed;    // +0xEE0
    TWN_UI_FORMAT m_slotPrevShip;    // +0x10B0
    TWN_UI_FORMAT m_slotNextShip;    // +0x1280
    TWN_UI_FORMAT m_slotTovarUp;     // +0x1450
    TWN_UI_FORMAT m_slotTovarDown;   // +0x1620
    TWN_UI_FORMAT m_slotTovarUp1;    // +0x17F0
    TWN_UI_FORMAT m_slotTovarDown1;  // +0x19C0
    TWN_UI_FORMAT m_slotAll;         // +0x1B90
    TWN_UI_FORMAT m_slotDescUp;      // +0x1D60
    TWN_UI_FORMAT m_slotDescDown;    // +0x1F30
    TWN_UI_FORMAT m_slotReserved;    // +0x2100
    TWN_UI_FORMAT m_titleSlots[64];  // +0x22D0 .. +0x96CF

    TWN_UI_FORMAT_EX m_fmtQuant;     // +0x96D0
    TWN_UI_FORMAT_EX m_fmtSum;       // +0x9844
    TWN_UI_FORMAT_EX m_fmtCost;      // +0x99B8
    TWN_UI_FORMAT_EX m_fmtQuantity;  // +0x9B2C
    TWN_UI_FORMAT_EX m_fmtMoney;     // +0x9CA0
    TWN_UI_FORMAT_EX m_fmtWeight;    // +0x9E14
    TWN_UI_FORMAT_EX m_fmtCapacity;  // +0x9F88

    RECT  m_rect0;                  // +0xA0FC
    RECT  m_rect1;                  // +0xA10C
    RECT  m_rect2;                  // +0xA11C
    RECT  m_rectTovar;              // +0xA12C
    RECT  m_rectReserved;           // +0xA13C

    int   m_pShipTovarName;         // +0xA14C
    int   m_pShipPrice;             // +0xA150
    int   m_pShipOnBoard;           // +0xA154
    int   m_pShopStore;             // +0xA158
    int   m_pShopBuyPrice;          // +0xA15C
    int   m_pShopBalance;           // +0xA160
    int   m_selectedRow;            // +0xA164
    int   m_goodsSurface;           // +0xA168
    int   m_pixelSurface;           // +0xA16C
    char  m_exportLabel[256];       // +0xA170
    char  m_importLabel[256];       // +0xA270
    char  m_moneyFmt[512];          // +0xA370
    TWN_TRADE_GOOD m_goods[32];     // +0xA570 .. +0xF66F

    int   m_goodsCount;             // +0xF670
    int   m_goodsCount2;            // +0xF674
    int   m_tradeMode;              // +0xF678 (-1 none, 0 buy, 1 sell)
    int   m_unitPrice;              // +0xF67C
    int   m_quantity;               // +0xF680
    int   m_totalSum;               // +0xF684
    int   m_fleetShipIndex;         // +0xF688
    char  m_titleTxt[256];          // +0xF68C
    char  m_tradeText[10][256];     // +0xF78C .. +0x1018B
    TWN_EDITBOX_LAYOUT m_editBoxLayout; // +0x1018C
    byte  pad_101DC[4];             // +0x101DC
    TWN_EDITBOX * m_scrollEdit;     // +0x101E0
    TWN_TEXTPANEL * m_editHelp;     // +0x101E4
    TWN_TEXTPANEL * m_editShipTovars; // +0x101E8
    TWN_TEXTPANEL * m_editShopTovars; // +0x101EC
    TWN_TEXTPANEL * m_editDesc;     // +0x101F0
    TWN_TEXTPANEL * m_editChars;    // +0x101F4
    byte  pad_101F8[0x0C];          // +0x101F8
    TWN_TEXTPANEL * m_editTitle;    // +0x10204
    TWN_TEXTPANEL * m_editShipName; // +0x10208
    TWN_TEXTPANEL * m_editShopName; // +0x1020C
    dword pad_10210;                // +0x10210
    TWN_2D * m_2d;                  // +0x10214
};

void __fastcall TwnTradeButtonNotify(TWN_BUTTON * button, TWN_TRADE * trade);
void __fastcall TwnTradeTextDraw(TWN_TEXTPANEL * panel, TWN_TRADE * trade);
int __fastcall TwnTradeEditNotify(TWN_TEXTPANEL * panel, TWN_TRADE * trade);

#endif
