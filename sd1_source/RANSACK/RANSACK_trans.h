#ifndef _RANSACK_TRANS_H_
#define _RANSACK_TRANS_H_

#include "RANSACK.h"
#include "ui_types.h"
#include "RANSACK_win.h"
#include "RANSACK_uifw.h"

// Typed view of the locale/environment object in dword_1001BE74; only the
// language/theme folder name at +0x74 is read by RansackTransfer.
struct RANSACK_TRANSFER_LOCALE_OVERLAY
{
    byte pad_000[0x74];         // +0x000 .. +0x073
    char m_language[0x40];      // +0x074 language/theme folder name
};

// Typed view of the game ship/player object reached through dword_1001C064
// (own ship) and dword_1001C068 (shop/other ship).
struct RANSACK_TRANSFER_SHIP_OVERLAY
{
    byte pad_000[0x14C];        // +0x000 .. +0x14B
    char m_islandName[0x40];    // +0x14C home island name ("name" lookup)
    byte pad_18C[0x48];         // +0x18C .. +0x1D3
    int  m_money;               // +0x1D4 gold (object +0x1D4 via dword_1001C06C)
    int  m_itemFlags[127];      // +0x1D8 .. +0x3D3 per-item flags (world items 1..127)
    byte pad_3D4[0x104];        // +0x3D4 .. +0x4D7
    char m_displayName[0x20];   // +0x4D8 .. +0x4F7 ship display name
    byte pad_4F8[0x68];         // +0x4F8 .. +0x55F
    int  m_goods[128];          // +0x560 .. +0x75F cargo quantities
};

// Typed view of the int pointed to by dword_1001C06C (own ship gold).
struct RANSACK_TRANSFER_INT_OVERLAY
{
    int m_value;                // +0x00
};

// One goods catalog entry loaded from goods.idf (0x288 bytes).
struct RANSACK_TRANSFER_ITEM
{
    char m_name[0x40];          // +0x000 .. +0x03F localized name
    byte pad_040[0x0C];         // +0x040 .. +0x04B
    int  m_classMask;           // +0x04C class/nation mask
    int  pad_050;               // +0x050
    char m_description[0x200];  // +0x054 .. +0x253 localized description
    int  m_params[5];           // +0x254 .. +0x267 t_%d format arguments
    byte pad_268[0x14];         // +0x268 .. +0x27B
    int  m_weight;              // +0x27C cargo weight
    int  m_type;                // +0x280 t_%d format index
    int  m_image;               // +0x284 loaded goods image handle
};

// RansackTransfer window (0xFA4C bytes) behind vtable 0x100171D8.
class RansackTransfer : public RansackWindowBase
{
public:
    RansackTransfer();
    ~RansackTransfer();

    virtual int Create();
    virtual void Show();
    virtual int Activate();
    virtual int Update();
    virtual int MouseMove(int a2);
    virtual int Input(int a2, int a3, int a4);
    virtual BOOL OnNotify(void * p);

    // Helper bodies in the reference address order.
    RansackFont * Render();                           // 0x100093E0
    int UpdateRow(int itemIndex, int moved);          // 0x10009610
    int RenderList();                                 // 0x100097D0
    int AdjustItem(int amount, int itemIndex);        // 0x10009DC0
    int SelectItem(int index);                        // 0x1000A7B0

    // +0x060: button/text descriptors (13 slots; slot 6 and slot 12 unused).
    RANSACK_UI_FORMAT m_slots[13];      // +0x060 .. +0x17EF (0x1D0 each)
    // +0x17F0: title descriptors (title0 is stored at m_titles[63],
    // title1..title63 at m_titles[0..62]).
    RANSACK_UI_FORMAT m_titles[64];     // +0x17F0 .. +0x8BEF
    byte pad_8BF0[0xA2C];               // +0x8BF0 .. +0x961B
    union
    {
        RECT m_rect0;                   // +0x961C .. +0x962B (rect_0)
        int  m_rect0Coords[4];
    };
    union
    {
        RECT m_rect1;                   // +0x962C .. +0x963B (rect_1)
        int  m_rect1Coords[4];
    };
    byte pad_963C[0x10];                // +0x963C .. +0x964B
    union
    {
        RECT m_rectTovar;               // +0x964C .. +0x965B (rect_tovar)
        int  m_rectTovarCoords[4];
    };
    int  m_xShipTovarName;              // +0x965C p_ShipTovarName
    int  m_xShipPrice;                  // +0x9660 p_ShipPrice
    int  m_xShipOnBoard;                // +0x9664 p_ShipOnBoard
    int  m_xShopStore;                  // +0x9668 p_ShopStore
    int  m_xShopBuyPrice;               // +0x966C p_ShopBuyPrice
    int  m_xShopBalance;                // +0x9670 p_ShopBalance
    int  m_selectedIndex;               // +0x9674 selected goods index
    int  m_xShipTovarName1;             // +0x9678 p_ShipTovarName1
    int  m_titleSurface;                // +0x967C render surface handle (-1)
    int  m_surface9680;                 // +0x9680 1x1 temp surface handle
    int  m_unk9684;                     // +0x9684 unused padding
    int  m_itemPrices[63];              // +0x9688 .. +0x9783 stride-2 price slots
    RANSACK_TRANSFER_ITEM m_items[32];  // +0x9784 .. +0xE883
    int  m_itemCount;                   // +0xE884 goods count
    int  m_weightItemCount;             // +0xE888 goods count for weight loops
    int  m_selectionLocked;             // +0xE88C <0 allows SelectItem (-1)
    int  m_showFoundFlag;               // +0xE890 show found-items message (1)
    int  m_unkE894;                     // +0xE894
    int  m_unkE898;                     // +0xE898
    int  m_unkE89C;                     // +0xE89C
    int  m_prevHover;                   // +0xE8A0 previous hover button id
    int  m_hover;                       // +0xE8A4 current hover button id (-1)
    char m_moneyFormat[0x200];          // +0xE8A8 "#RansackMoneyFound#" template
    char m_itemFormat[0x200];           // +0xEAA8 "#RansackItemFound#" template
    char m_moreItemFormat[0x200];       // +0xECA8 "#RansackMoreItemFound#" template
    byte m_unkEEA8[0x100];              // +0xEEA8 .. +0xEFA7 unused padding
    char m_typeFormats[10][0x100];      // +0xEFA8 .. +0xF9A7 t_%d templates
    UI_EDITBOX_LAYOUT m_scrollLayout; // +0xF9A8 .. +0xF9F7
    int  m_unkF9F8;                     // +0xF9F8
    RansackEditBox * m_scrollBox;       // +0xF9FC scrollbar/edit widget
    int  m_unkFA00;                     // +0xFA00
    RansackTextPanel * m_editShipTovars;    // +0xFA04
    RansackTextPanel * m_editShopTovars;    // +0xFA08
    RansackTextPanel * m_editDesc;          // +0xFA0C
    RansackTextPanel * m_editChars;         // +0xFA10
    byte pad_FA14[0x10];                    // +0xFA14 .. +0xFA23
    RansackTextPanel * m_editShipName;      // +0xFA24
    RansackTextPanel * m_editShopName;      // +0xFA28
    RansackTextPanel * m_editOurMoney;      // +0xFA2C
    RansackTextPanel * m_editOurWeight;     // +0xFA30
    RansackTextPanel * m_editOurCapacity;   // +0xFA34
    RansackTextPanel * m_editEnemyWeight;   // +0xFA38
    RansackTextPanel * m_editEnemyCapacity; // +0xFA3C
    RansackTextPanel * m_editShipDesc;      // +0xFA40
    RansackTextPanel * m_editShopDesc;      // +0xFA44
    Ransack2D * m_2d;                       // +0xFA48
};

int __fastcall RansackTransferButtonNotify(RansackButton * button,
                                           RansackTransfer * transfer);   // 0x1000A170
int __fastcall RansackTransferEditNotify(RansackTextPanel * panel,
                                         RansackTransfer * transfer);     // 0x1000A3D0
int __fastcall RansackTransferShipDescNotify(RansackTextPanel * panel,
                                             RansackTransfer * transfer); // 0x1000A520
int __fastcall RansackTransferShopDescNotify(RansackTextPanel * panel,
                                             RansackTransfer * transfer); // 0x1000A660
void __fastcall RansackNullSub1(void *);                                  // 0x1000A7A0
int __fastcall RansackTransferListNotify(RansackTextPanel * panel,
                                         RansackTransfer * transfer);     // 0x1000A870

#endif
