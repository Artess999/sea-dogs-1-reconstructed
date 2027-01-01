#ifndef _STATUS_S_GOODS_H_
#define _STATUS_S_GOODS_H_

#include "STATUS.h"

#define STATUS_GOODS_CAPACITY 32
#define STATUS_GOODS_TEMPLATE_COUNT 10
#define STATUS_GOODS_TEMPLATE_CAPACITY 256
#define STATUS_GOODS_SCROLL_DATA_CAPACITY 84

struct STATUS_GOODS_ENTRY : public GAME_GOODS
{
    int unk_288;
};

class CSGoods : public UI_PANEL
{
public:
    CSGoods();
    ~CSGoods();

    virtual void Init();
    virtual void Start();
    virtual BOOL Realize();
    virtual BOOL Execute(DWORD DeltaTime);
    virtual BOOL ProcessMessage(LPBYTE pMData);
    virtual BOOL ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam);

    long CalculateVirtualWeight();
    void DrawTovars();
    void NewTovarSelect(long numtovar);
    void isDrawTovars();

    static void __fastcall ButtonCallback(CButton *b, char *Temp);
    static void __fastcall EditHelpCallback(CEdit *e, char *Temp);
    static void __fastcall Scroll_Tovar(CScroll *s, char *Temp);
    static void __fastcall EditShipTovarCallback(CEdit *e, char *Temp);

    enum
    {
        BUTTON_EXIT = 0,
        BUTTON_STUFF = 1,
        BUTTON_GOODS = 2,
        BUTTON_SHIP = 3,
        BUTTON_CHEST = 4,
        BUTTON_LOGBOOK = 5,
        BUTTON_OK = 6,
        BUTTON_LEFT = 7,
        BUTTON_RIGHT = 8,
        BUTTON_ITEMUP = 9,
        BUTTON_ITEMDOWN = 10
    };

    STATUS_ITEM_DESC m_buttons[STATUS_TITLE_COUNT];
    STATUS_ITEM_DESC m_titles[STATUS_TITLE_COUNT];
    byte unk_E860[0xBFC];
    STATUS_LABEL_DESC m_labelMaxWeight;
    STATUS_LABEL_DESC m_labelTotalWeight;
    RECT m_rect0;
    RECT m_rect1;
    byte unk_F764[0x20];
    int m_xTovarName;
    int m_xTovarPrice;
    int m_xTovarOnBoard;
    byte unk_F790[0xC];
    int m_selectedIndex;
    int m_sampleSpriteId;
    int m_pixelSurface;
    int m_goodIndexList[STATUS_GOODS_CAPACITY];
    STATUS_GOODS_ENTRY m_goods[STATUS_GOODS_CAPACITY];
    int m_goodCount;
    int m_goodVisibleCount;
    int m_selectLockFlag;
    int m_pendingAmount;
    int unk_149B8;
    int unk_149BC;
    int unk_149C0;
    char m_templates[STATUS_GOODS_TEMPLATE_COUNT][STATUS_GOODS_TEMPLATE_CAPACITY];
    int m_redrawGoods;
    byte m_scrollData[STATUS_GOODS_SCROLL_DATA_CAPACITY];
    CScroll *m_scroll;
    int unk_15420;
    CEdit *m_editShipTovars;
    byte unk_15428[0x1C];
    CEdit *m_editThrow;
    CEdit *m_editInvText;
    CEdit *m_editTovarName;
    CEdit *m_editInvChars;
    UI_2D *m_wrapper;
};

void __fastcall STATUS_EditTextCallback(CEdit *edit, UI_PANEL *panel);
CScroll *__fastcall STATUS_CreateScroll(const char *app, const char *key, int surface, UI_2D *wrapper, int id, void *,
                                        int callback, void *user);
void __fastcall LoadTextFromFile(char *fileName, void *buffer, unsigned int size);
void __fastcall STATUS_ScaleRect(RECT *rect);

#endif
