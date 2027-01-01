#ifndef _MENU_W_SAVEGAME_H_
#define _MENU_W_SAVEGAME_H_

#include "MENU.h"
#include "MENU_2d.h"
#include "MENU_ui.h"
#include "MENU_font.h"
#include "MENU_path.h"
#include "MENU_helpers.h"
#include "MENU_menu.h"

struct MENU_SAVE_FILE_RECORD
{
    int icon;
    char name[MAX_PATH];
    char description[MENU_SAVE_DESCRIPTION_CAPACITY];
    dword unk_208;
    FILETIME lastWrite;
};

extern char g_monthNames[GAME_MONTH_TABLE_ROW_COUNT][GAME_MONTH_NAME_CAPACITY];

class SaveGameWindow : public UI_WINDOW_BASE
{
public:
    SaveGameWindow();
    ~SaveGameWindow();

    virtual void Create();
    virtual void Show();
    virtual int Update();
    virtual int MouseMove(int delta);
    virtual int Input(int msg, int wParam, int lParam);
    BOOL RefreshFileList();
    BOOL DeleteSelectedFile();
    void RenderFileList();
    int SaveSelectedFile();

    int m_count;
    int m_selected;
    UI_EDITBOX_LAYOUT m_scrollLayout;
    int unk_B8;
    CScrollBar *m_scrollBox;
    CEdit *m_editFiles;
    dword unk_C4;
    CEdit *m_editFileName;
    CEdit *m_editFileText;
    CEdit *m_editDesc;
    MENU_SAVE_FILE_RECORD m_files[MENU_SAVE_FILE_CAPACITY];
    RECT m_iconsRect;
    RECT m_iconRect;
    RECT m_spriteRect;
    int m_columns;
    int m_rows;
    int m_icons[MENU_DIALOG_ICON_COUNT];
    RECT m_fileNameRect;
    RECT m_fileTextRect;
    RECT m_screenshotRect;
    int m_screenshotSurface;
    char m_deleteText[MENU_WINDOW_TEXT_CAPACITY];
    char m_overwriteText[MENU_WINDOW_TEXT_CAPACITY];
    char m_overNameText[MENU_WINDOW_TEXT_CAPACITY];
    MENU_UI_SLOT m_buttonSlots[MENU_DIALOG_SLOT_COUNT];
    MENU_UI_SLOT m_titles[MENU_TITLE_SLOT_CAPACITY];
    UI_2D *m_ui2d;
    dword m_lastClickTick;
};

void __fastcall SaveGameScrollNotify(CScrollBar *box, SaveGameWindow *window);
void __fastcall SaveGameButtonNotify(CButton *button, SaveGameWindow *window);
void __fastcall SaveGameFilesNotify(CEdit *panel, SaveGameWindow *window);
void __fastcall SaveGameDescNotify(CEdit *panel, SaveGameWindow *window);
void __fastcall SaveGameFileNameNotify(CEdit *panel, SaveGameWindow *window);
void __fastcall SaveGameFileTextNotify(CEdit *panel, SaveGameWindow *window);
void __fastcall SaveGameMessageNotify(int id, int button);

#endif
