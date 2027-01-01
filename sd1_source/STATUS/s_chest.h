#ifndef _S_CHEST_H_
#define _S_CHEST_H_

#include "STATUS.h"

#define STATUS_CHEST_GOODS_TYPE_COUNT 128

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

    STATUS_ITEM_DESC m_buttons[STATUS_TITLE_COUNT];
    STATUS_ITEM_DESC m_titles[STATUS_TITLE_COUNT];
    STATUS_ITEM_DESC m_itemDesc;
    int m_inventoryItems[STATUS_CHEST_GOODS_TYPE_COUNT];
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

extern int g_chestGoodsWeight[STATUS_CHEST_GOODS_TYPE_COUNT];
extern int g_chestGoodsType[STATUS_CHEST_GOODS_TYPE_COUNT];
extern char g_chestEmptyText[STATUS_EMPTY_TEXT_CAPACITY];
extern char g_chestTexturePrefix[STATUS_EMPTY_TEXT_CAPACITY];

#endif
