#ifndef _S_CHEST_H_
#define _S_CHEST_H_

#include "STATUS.h"

struct CHEST_ITEM_DESC
{
    char m_text[0x80];
    char m_altText[0x80];
    char m_fontName[0x80];
    int m_dx;
    int m_dy;
    int unk_188;
    int unk_18C;
    int m_type;
    int m_surfaces[4];
    int unk_1A4[10];
    CControl *m_control;
};

class CSChest : public UI_PANEL
{
public:
    CSChest();
    ~CSChest();

    virtual void Init();
    virtual void Start();
    virtual BOOL Stop();
    virtual BOOL Realize();
    virtual BOOL Execute(DWORD DeltaTime);
    virtual BOOL ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam);

    void DrawInventory();
    void NewInventorySelect(long clikstr);
    static void __fastcall ButtonCallback(CButton *b, char *Temp);
    static void __fastcall EditInventoryCallback(CEdit *e, char *Temp);
    static void __fastcall Scroll_Tovar(CScroll *s, char *Temp);

    CHEST_ITEM_DESC m_buttons[64];
    CHEST_ITEM_DESC m_titles[64];
    CHEST_ITEM_DESC m_itemDesc;
    int m_inventoryItems[128];
    int m_inventoryImage;
    RECT m_inventoryPictRect;
    byte pad_EC44[0x94];
    int m_scrollData;
    byte pad_ECDC[0x54];
    CScroll *m_scroll;
    int m_selectedItem;
    int m_inventoryCount;
    byte pad_ED3C[0x14];
    CEdit *m_editInventory;
    CEdit *m_editInvText;
    UI_2D *m_wrapper;
};

void __fastcall STATUS_EditTextCallback(CEdit *edit, UI_PANEL *panel);
CScroll *__fastcall STATUS_CreateScroll(const char *app, const char *key, int surface, UI_2D *wrapper, int id, void *,
                                        int callback, void *user);
int __fastcall STATUS_FindShipIndex(PLAYER *player);
int __fastcall STATUS_CalcCargoWeight(PLAYER *player);

void __fastcall STATUS_SwitchScreen(int screen);
void __fastcall LoadTextFromFile(char *fileName, void *buffer, unsigned int size);

extern int g_chestGoodsWeight[128];
extern int g_chestGoodsType[128];
extern char g_chestEmptyText[4];
extern char g_chestTexturePrefix[4];

#endif
