#ifndef _RANSACK_TRANS_H_
#define _RANSACK_TRANS_H_

#include "RANSACK.h"
#include "ui_types.h"
#include "RANSACK_win.h"
#include "RANSACK_uifw.h"

struct RANSACK_TRANSFER_INT_OVERLAY
{
    int m_value;
};

class RansackTransfer : public UI_WINDOW_BASE
{
public:
    RansackTransfer();
    ~RansackTransfer();

    virtual void Create();
    virtual void Show();
    virtual int Activate();
    virtual int Update();
    virtual int MouseMove(int delta);
    virtual int Input(int event, int wParam, int lParam);
    virtual BOOL OnNotify(void *message);

    FONT *Render();
    int UpdateRow(int itemIndex, int moved);
    int RenderList();
    void AdjustItem(int amount, int itemIndex);
    int SelectItem(int index);

    UI_FORMAT_BLOCK m_slots[13];
    UI_FORMAT_BLOCK m_titles[64];
    byte pad_8BF0[0xA2C];

    union
    {
        RECT m_rect0;
        int m_rect0Coords[4];
    };

    union
    {
        RECT m_rect1;
        int m_rect1Coords[4];
    };

    byte pad_963C[0x10];

    union
    {
        RECT m_rectTovar;
        int m_rectTovarCoords[4];
    };

    int m_xShipTovarName;
    int m_xShipPrice;
    int m_xShipOnBoard;
    int m_xShopStore;
    int m_xShopBuyPrice;
    int m_xShopBalance;
    int m_selectedIndex;
    int m_xShipTovarName1;
    int m_titleSurface;
    int m_pixelSurface;
    int unk_9684;
    int m_itemPrices[63];
    GAME_GOODS m_items[32];
    int m_itemCount;
    int m_weightItemCount;
    int m_selectionLocked;
    int m_showFoundFlag;
    int unk_E894;
    int unk_E898;
    int unk_E89C;
    int m_prevHover;
    int m_hover;
    char m_moneyFormat[0x200];
    char m_itemFormat[0x200];
    char m_moreItemFormat[0x200];
    byte unk_EEA8[0x100];
    char m_typeFormats[10][0x100];
    UI_EDITBOX_LAYOUT m_scrollLayout;
    int unk_F9F8;
    CScrollBar *m_scrollBox;
    int unk_FA00;
    CEdit *m_editShipTovars;
    CEdit *m_editShopTovars;
    CEdit *m_editDesc;
    CEdit *m_editChars;
    byte pad_FA14[0x10];
    CEdit *m_editShipName;
    CEdit *m_editShopName;
    CEdit *m_editOurMoney;
    CEdit *m_editOurWeight;
    CEdit *m_editOurCapacity;
    CEdit *m_editEnemyWeight;
    CEdit *m_editEnemyCapacity;
    CEdit *m_editShipDesc;
    CEdit *m_editShopDesc;
    UI_2D *m_ui2d;
};

void __fastcall RansackTransferButtonNotify(CButton *button, RansackTransfer *transfer);
int __fastcall RansackTransferEditNotify(CEdit *edit, RansackTransfer *transfer);
int __fastcall RansackTransferShipDescNotify(CEdit *panel, RansackTransfer *transfer);
int __fastcall RansackTransferShopDescNotify(CEdit *panel, RansackTransfer *transfer);
void __fastcall RansackNoopCallback(void *);
int __fastcall RansackTransferListNotify(CEdit *panel, RansackTransfer *transfer);

#endif
