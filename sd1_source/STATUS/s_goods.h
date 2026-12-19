#ifndef _STATUS_S_GOODS_H_
#define _STATUS_S_GOODS_H_

#include "STATUS.h"

// One row of the goods table loaded from RESOURCE\WORLDS\goods.idf (0x28C bytes).
struct STATUS_GOODS_ENTRY
{
    char  m_name[0x40];         // +0x000 (loaded from GOODS\GOODS\<file>.nme)
    byte  unk_40[0x14];         // +0x040
    char  m_text[0x200];        // +0x054 (loaded from GOODS\GOODS\<file>.txt)
    int   m_params[5];          // +0x254
    byte  unk_268[0x14];        // +0x268
    int   m_weight;             // +0x27C
    int   m_type;               // +0x280
    int   m_texture;            // +0x284
    int   unk_288;              // +0x288
};

// ---------------------------------------------------------------------------
// The CSGoods panel (0x15458 bytes), vtable 0x1001da3c.
// ---------------------------------------------------------------------------
class CSGoods : public UI_PANEL
{
public:
    CSGoods();
    ~CSGoods();

    virtual dword Init();
    virtual dword Start();
    virtual dword Realize();
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(LPBYTE pMData);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);

    long CalculateVirtualWeight();
    void DrawTovars();
    void NewTovarSelect(long numtovar);
    void isDrawTovars();

    static void __fastcall ButtonCallback(CButton * b, char * Temp);
    static void __fastcall EditHelpCallback(CEdit * e, char * Temp);
    static void __fastcall Scroll_Tovar(CCustomControl * s, char * Temp);
    static void __fastcall EditShipTovarCallback(CEdit * e, char * Temp);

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

    STATUS_ITEM_DESC m_buttons[64];         // +0x0060 .. +0x745F
    STATUS_ITEM_DESC m_titles[64];          // +0x7460 .. +0xE85F
    byte  unk_E860[0xBFC];                  // +0xE860 .. +0xF45B
    STATUS_LABEL_DESC m_labelMaxWeight;     // +0xF45C .. +0xF5CF
    STATUS_LABEL_DESC m_labelTotalWeight;   // +0xF5D0 .. +0xF743
    RECT  m_rect0;                          // +0xF744 .. +0xF753
    RECT  m_rect1;                          // +0xF754 .. +0xF763
    byte  unk_F764[0x20];                   // +0xF764 .. +0xF783
    int   m_xTovarName;                     // +0xF784
    int   m_xTovarPrice;                    // +0xF788
    int   m_xTovarOnBoard;                  // +0xF78C
    byte  unk_F790[0xC];                    // +0xF790 .. +0xF79B
    int   m_selectedIndex;                  // +0xF79C
    int   unk_F7A0;                         // +0xF7A0
    int   m_pixelSurface;                   // +0xF7A4
    int   m_goodIndexList[32];              // +0xF7A8 .. +0xF827
    STATUS_GOODS_ENTRY m_goods[32];         // +0xF828 .. +0x149A7
    int   m_goodCount;                      // +0x149A8
    int   m_goodVisibleCount;               // +0x149AC
    int   m_selectLockFlag;                 // +0x149B0
    int   m_pendingAmount;                  // +0x149B4
    int   unk_149B8;                        // +0x149B8
    int   unk_149BC;                        // +0x149BC
    int   unk_149C0;                        // +0x149C0
    char  m_templates[10][0x100];           // +0x149C4 .. +0x153C3
    int   m_redrawGoods;                    // +0x153C4
    byte  unk_153C8[0x54];                  // +0x153C8 .. +0x1541B
    CCustomControl *m_scroll;               // +0x1541C
    int   unk_15420;                        // +0x15420
    CEdit *m_editShipTovars;                // +0x15424
    byte  unk_15428[0x1C];                  // +0x15428 .. +0x15443
    CEdit *m_editThrow;                     // +0x15444
    CEdit *m_editInvText;                   // +0x15448
    CEdit *m_editTovarName;                 // +0x1544C
    CEdit *m_editInvChars;                  // +0x15450
    STATUS_UI_WRAPPER *m_wrapper;           // +0x15454
};

// Module helpers implemented outside this translation unit (reference addresses).
// Names/signatures match the shared declarations in s_chest.h / s_ship.h.
void __fastcall STATUS_EditTextCallback(CEdit * edit, UI_PANEL * panel); // 0x100068C0
CCustomControl * __fastcall STATUS_CreateScroll(
    const char * app, const char * key, int surface,
    STATUS_UI_WRAPPER * wrapper, int id, void * unusedRect, int callback,
    void * user);                                                         // 0x10006C90
void __fastcall STATUS_LoadTextFromFile(char * fileName, void * buffer,
                                        unsigned int size);              // 0x10012E90
void __fastcall STATUS_ScaleRect(RECT * rect);                           // 0x10012BA0

#endif
