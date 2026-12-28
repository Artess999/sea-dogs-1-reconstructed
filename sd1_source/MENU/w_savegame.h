#ifndef _MENU_W_SAVEGAME_H_
#define _MENU_W_SAVEGAME_H_

#include "MENU.h"
#include "MENU_2d.h"
#include "MENU_ui.h"
#include "MENU_font.h"
#include "MENU_path.h"
#include "MENU_helpers.h"
#include "MENU_menu.h"

// One save file loaded from RESOURCE\SAVES\*.sav (532 bytes, 0x214).
struct MENU_SAVE_FILE_RECORD
{
    int icon;                 // +0x000 preview tile surface
    char name[0x104];         // +0x004 file name / formatted display name
    char description[0x100];  // +0x108 RESOURCE\SAVES\<name>.txt contents
    dword unk_208;            // +0x208 padding
    FILETIME lastWrite;       // +0x20C file timestamp used for sorting
};  // size 0x214

// Typed view of the engine game-info object (g_gameObject) fields used by
// the save screen; the leading part is ENGINE_CONFIG.
struct MENU_SAVEGAME_GAMEINFO
{
    byte pad_000[0xF0];     // +0x000 .. +0x0EF
    int m_day;              // +0x0F0 current game day (PLAYER m_date.m_day)
    int m_month;            // +0x0F4 current game month 1..12 (PLAYER m_date.m_month)
    int m_year;             // +0x0F8 current game year (PLAYER m_date.m_year)
    byte pad_0FC[0x36C];    // +0x0FC .. +0x467
    char islandName[0x40];  // +0x468 current island name / location
};

// Extra module table at 0x1001C3DC: 13 NUL-padded 32-byte month names.
extern char g_monthNames[13][32];

// ---------------------------------------------------------------------------
// Save game screen (0x29860 bytes, reference vtable 0x1001A2BC).
// ---------------------------------------------------------------------------
class SaveGameWindow : public UI_WINDOW_BASE
{
public:
    SaveGameWindow();   // 0x1000A700
    ~SaveGameWindow();  // 0x1000A750

    virtual void Create();                      // slot 0  0x1000A7B0
    virtual void Show();                        // slot 1  0x1000B0B0
    virtual int Update();                       // slot 4  0x1000B100
    virtual int MouseMove(int delta);           // slot 5  0x1000B1B0
    virtual int Input(int msg, int wParam, int lParam);  // slot 6  0x1000B350
    BOOL RefreshFileList();                     // 0x1000AC90
    BOOL DeleteSelectedFile();                  // 0x1000B250
    void RenderFileList();                      // 0x1000B950
    int SaveSelectedFile();                     // 0x1000BE70

    int m_count;                         // +0x060 number of entries (last is new slot)
    int m_selected;                      // +0x064 selected entry index
    UI_EDITBOX_LAYOUT m_scrollLayout;    // +0x068 .. +0x0B7 scroll box layout
    int unk_B8;                          // +0x0B8
    CScrollBar *m_scrollBox;             // +0x0BC scroll_files edit box
    CEdit *m_editFiles;                  // +0x0C0 EditFiles list panel
    dword unk_C4;                        // +0x0C4
    CEdit *m_editFileName;               // +0x0C8 EditFileName panel
    CEdit *m_editFileText;               // +0x0CC EditFileText panel
    CEdit *m_editDesc;                   // +0x0D0 EditDesc panel
    MENU_SAVE_FILE_RECORD m_files[256];  // +0x0D4 .. +0x214D3 save entries
    RECT m_iconsRect;                    // +0x214D4 "IconsRect" grid rectangle
    RECT m_iconRect;                     // +0x214E4 icon1 surface rect (right += 10)
    RECT m_spriteRect;                   // +0x214F4 "savesprite_rect" preview rect
    int m_columns;                       // +0x21504 grid columns
    int m_rows;                          // +0x21508 grid rows
    int m_icons[2];                      // +0x2150C selected ("icon1") / normal ("icon2") tile surfaces
    RECT m_fileNameRect;                 // +0x21514 "FileNameRect"
    RECT m_fileTextRect;                 // +0x21524 "FileTextRect"
    RECT m_screenshotRect;               // +0x21534 "screenshot_rect"
    int m_screenshotSurface;             // +0x21544 captured screenshot surface
    char m_deleteText[0x200];            // +0x21548 "#SaveTDelete#" template
    char m_overwriteText[0x200];         // +0x21748 "#SaveTOverwrite#" template
    char m_overNameText[0x200];          // +0x21948 "#SaveTOverName#" template
    MENU_UI_SLOT m_buttonSlots[5];       // +0x21B48 0 Exit,1 Save,2 Up,3 Down,4 Delete
    MENU_UI_SLOT m_titles[0x40];         // +0x22458 .. +0x29857 title%d descriptors
    UI_2D *m_ui2d;                       // +0x29858 overlay manager
    dword m_lastClickTick;               // +0x2985C last click tick
};  // size 0x29860

// 0x1000BC40 scroll box notification callback.
void __fastcall SaveGameScrollNotify(CScrollBar *box, SaveGameWindow *window);
// 0x1000BC50 button notification callback.
void __fastcall SaveGameButtonNotify(CButton *button, SaveGameWindow *window);
// 0x1000BF70 EditFiles list notification callback.
void __fastcall SaveGameFilesNotify(CEdit *panel, SaveGameWindow *window);
// 0x1000BFF0 EditDesc render callback.
void __fastcall SaveGameDescNotify(CEdit *panel, SaveGameWindow *window);
// 0x1000C210 EditFileName render callback.
void __fastcall SaveGameFileNameNotify(CEdit *panel, SaveGameWindow *window);
// 0x1000C3E0 EditFileText render callback.
void __fastcall SaveGameFileTextNotify(CEdit *panel, SaveGameWindow *window);
// 0x1000C520 message box confirmation callback.
void __fastcall SaveGameMessageNotify(int id, int button);

#endif
