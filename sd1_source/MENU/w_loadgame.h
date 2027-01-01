#ifndef _MENU_W_LOADGAME_H_
#define _MENU_W_LOADGAME_H_

#include "MENU.h"
#include "MENU_menu.h"

#define MENU_DELETE_FORMAT_CAPACITY 1024

struct MENU_SAVE_ENTRY
{
    int surface;
    char name[MAX_PATH];
    char description[MENU_SAVE_DESCRIPTION_CAPACITY];
    dword unk_208;
    FILETIME lastWrite;
};

class LoadGameWindow : public UI_WINDOW_BASE
{
public:
    LoadGameWindow();
    ~LoadGameWindow();

    virtual void Create();
    virtual void Show();
    virtual int Update();
    virtual int MouseMove(int delta);
    virtual int Input(int msg, int wParam, int lParam);
    int RefreshFiles();
    int DeleteSelectedFile();
    void RenderFiles();

    int m_count;
    int m_selected;
    UI_EDITBOX_LAYOUT m_scrollLayout;
    int unk_B8;
    CScrollBar *m_scrollBox;
    CEdit *m_editFiles;
    CEdit *m_editFileName;
    CEdit *m_editFileText;
    CEdit *m_editDesc;
    MENU_SAVE_ENTRY m_saveFiles[MENU_SAVE_FILE_CAPACITY];
    RECT m_iconsRect;
    RECT m_iconRect;
    RECT m_spriteRect;
    int m_columns;
    int m_rows;
    int m_icons[MENU_DIALOG_ICON_COUNT];
    RECT m_fileNameRect;
    RECT m_fileTextRect;
    MENU_UI_SLOT m_buttonSlots[MENU_DIALOG_SLOT_COUNT];
    MENU_UI_SLOT m_titles[MENU_TITLE_SLOT_CAPACITY];
    UI_2D *m_ui2d;
    char m_deleteFormat[MENU_DELETE_FORMAT_CAPACITY];
    dword m_lastClickTick;
};

void __fastcall LoadGameButtonNotify(CButton *button, LoadGameWindow *window);
void __fastcall LoadGameEditFilesNotify(CEdit *panel, LoadGameWindow *window);
void __fastcall LoadGameEditTextNotify(CEdit *panel, LoadGameWindow *window);
int __fastcall LoadGameEditFileNameNotify(CEdit *panel, LoadGameWindow *window);
void __fastcall LoadGameDeleteConfirm(int notifyData, int button);

#endif
