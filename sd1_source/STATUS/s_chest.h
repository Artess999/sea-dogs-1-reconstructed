#ifndef _S_CHEST_H_
#define _S_CHEST_H_

#include "STATUS.h"

// The reference STATUS_ITEM_DESC is 0x1D0 bytes: the four surface handles
// at +0x194..+0x1A3 (the first one aliases m_surface) are followed by
// unk_1A4[10] and m_control at +0x1CC. Kept local so this TU's offsets are
// not distorted by the separate m_surface field in STATUS.h.
struct CHEST_ITEM_DESC
{
    char  m_text[0x80];         // +0x000
    char  m_altText[0x80];      // +0x080
    char  m_fontName[0x80];     // +0x100
    int   m_dx;                 // +0x180
    int   m_dy;                 // +0x184
    int   unk_188;              // +0x188
    int   unk_18C;              // +0x18C
    int   m_type;               // +0x190
    int   m_surfaces[4];        // +0x194 .. +0x1A3
    int   unk_1A4[10];          // +0x1A4 .. +0x1CB
    CControl *m_control;        // +0x1CC
};

// Overlay for the player ship-model string at +0x4F8. STATUS_PLAYER in
// STATUS.h declares m_model before unk_4D4, which would place it at +0x4D4.
struct CHEST_PLAYER_MODEL
{
    byte unk_000[0x4F8];        // +0x000 .. +0x4F7
    char m_model[0x20];         // +0x4F8 .. +0x517
};

class CSChest : public UI_PANEL
{
public:
    CSChest();
    ~CSChest();

    virtual dword Init();
    virtual dword Start();
    virtual dword Stop();
    virtual dword Realize();
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);

    void DrawInventory();
    void NewInventorySelect(long clickstr);
    static void __fastcall ButtonCallback(CButton *b, char *Temp);
    static void __fastcall EditInventoryCallback(CEdit *e, char *Temp);
    static void __fastcall Scroll_Tovar(void *s, char *Temp);

    CHEST_ITEM_DESC m_buttons[64];      // +0x0060 .. +0x745F
    CHEST_ITEM_DESC m_titles[64];       // +0x7460 .. +0xE85F
    CHEST_ITEM_DESC m_unk_E860;         // +0xE860 .. +0xEA2F
    int   m_inventoryItems[128];        // +0xEA30 .. +0xEC2F
    int   m_inventoryImage;             // +0xEC30
    RECT  m_inventoryPictRect;          // +0xEC34 .. +0xEC43
    byte  pad_EC44[0x94];               // +0xEC44 .. +0xECD7
    int   m_scrollData;                 // +0xECD8 (address passed to scroll helper)
    byte  pad_ECDC[0x54];               // +0xECDC .. +0xED2F
    CCustomControl *m_scroll;           // +0xED30
    int   m_selectedItem;               // +0xED34
    int   m_inventoryCount;             // +0xED38
    byte  pad_ED3C[0x14];               // +0xED3C .. +0xED4F
    CEdit *m_editInventory;             // +0xED50
    CEdit *m_editInvText;               // +0xED54
    STATUS_UI_WRAPPER *m_wrapper;       // +0xED58
};

// Shared helpers reconstructed from the reference bodies (defined in
// s_chest.cpp). Other translation units declare these extern themselves.
void __fastcall STATUS_EditTextCallback(CEdit *edit, UI_PANEL *panel);        // 0x100068C0
CCustomControl * __fastcall STATUS_CreateScroll(
    const char * app, const char * key, int surface,
    STATUS_UI_WRAPPER * wrapper, int id, void * unusedRect, int callback,
    void * user);                                                             // 0x10006C90
int __fastcall STATUS_FindShipIndex(STATUS_PLAYER * player);                  // 0x10006CF0
int __fastcall STATUS_CalcCargoWeight(STATUS_PLAYER * player);                // 0x10006E80

// Helpers used by CSChest and implemented by other STATUS translation units.
void __fastcall STATUS_SwitchScreen(int screen);                              // 0x10004AB0
void __fastcall STATUS_LoadTextFromFile(char * fileName, void * buffer,
                                        unsigned int size);                   // 0x10012E90

// Module globals introduced here (reference addresses).
extern int g_chest_goodsWeight[128];    // 0x100240AC
extern int g_chest_goodsType[128];      // 0x1002431C
extern char g_chest_emptyString[4];     // 0x10025F08
extern char g_chest_texturePrefix[4];   // 0x10025F0C

#endif
