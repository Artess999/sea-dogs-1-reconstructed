#ifndef _MENU_W_LOADGAME_H_
#define _MENU_W_LOADGAME_H_

#include "MENU.h"
#include "MENU_menu.h"

// One save slot loaded from RESOURCE\SAVES\*.sav (532 bytes, 0x214).
struct MENU_SAVE_ENTRY
{
    dword    surface;       // +0x000 preview tile surface from ..\SAVES\<name>.tga
    char     name[0x104];   // +0x004 file name without ".sav"
    char     description[0x100]; // +0x108 first 256 bytes of RESOURCE\SAVES\<name>.txt
    dword    unk_208;       // +0x208 padding
    FILETIME lastWrite;     // +0x20C file timestamp used for sorting
};                          // size 0x214

// ---------------------------------------------------------------------------
// Load game screen (0x29648 bytes, reference vtable 0x1001A1A0).
// ---------------------------------------------------------------------------
class LoadGameWindow : public MenuWindowBase
{
public:
    LoadGameWindow();                           // 0x100034E0
    ~LoadGameWindow();                          // 0x10003530

    virtual int Create();                       // slot 0  0x10003560
    virtual void Show();                        // slot 1  0x10003C40
    virtual int Update();                       // slot 4  0x10003C90
    virtual int MouseMove(int a2);              // slot 5  0x10003D40
    virtual int Input(int a2, int a3, int a4);  // slot 6  0x10003EF0
    int  RefreshFiles();                        // 0x100039A0
    int  DeleteSelectedFile();                  // 0x10003E00
    void RenderFiles();                         // 0x100043D0

    int  m_count;                   // +0x060 number of saves
    int  m_selected;                // +0x064 selected save index
    MENU_EDITBOX_LAYOUT m_scrollLayout; // +0x068 .. +0x0B7 scroll box layout
    int  m_unkB8;                   // +0x0B8
    MenuEditBox * m_scrollBox;      // +0x0BC scrollbar/edit box widget
    MenuTextPanel * m_editFiles;    // +0x0C0 EditFiles list panel
    MenuTextPanel * m_editFileName; // +0x0C4 EditFileName panel
    MenuTextPanel * m_editFileText; // +0x0C8 EditFileText panel
    MenuTextPanel * m_editDesc;     // +0x0CC EditDesc panel
    MENU_SAVE_ENTRY m_saveFiles[256]; // +0x0D0 .. +0x214CF save entries
    RECT m_iconsRect;               // +0x214D0 "IconsRect" icon grid rectangle
    RECT m_iconRect;                // +0x214E0 icon1 surface rect (right += 10)
    RECT m_spriteRect;              // +0x214F0 "savesprite_rect" preview rect
    int  m_columns;                 // +0x21500 (icons rect width / cell width)
    int  m_rows;                    // +0x21504 (icons rect height / cell height)
    int  m_icon1;                   // +0x21508 selected tile surface ("icon1")
    int  m_icon2;                   // +0x2150C normal tile surface ("icon2")
    RECT m_fileNameRect;            // +0x21510 "FileNameRect"
    RECT m_fileTextRect;            // +0x21520 "FileTextRect"
    MENU_UI_SLOT m_buttonSlots[5];  // +0x21530 .. +0x21E3F: 0 Exit,1 Load,2 Up,3 Down,4 Delete
    MENU_UI_SLOT m_titles[0x40];    // +0x21E40 .. +0x2923F title%d descriptors
    Menu2D * m_2d;                  // +0x29240 overlay manager
    char m_deleteFormat[0x400];     // +0x29244 "#SaveTDelete#" template
    dword m_lastClickTick;          // +0x29644 last click/double-click tick
};                                  // size 0x29648

// 0x100046C0 button notification callback.
int __fastcall LoadGameButtonNotify(MenuButton * button, LoadGameWindow * window);
// 0x100048A0 EditFiles list notification callback.
int __fastcall LoadGameEditFilesNotify(MenuTextPanel * panel, LoadGameWindow * window);
// 0x100049E0 EditFileText / EditDesc render callback.
int __fastcall LoadGameEditTextNotify(MenuTextPanel * panel, LoadGameWindow * window);
// 0x10004B20 EditFileName render callback (single line plus cursor).
int __fastcall LoadGameEditFileNameNotify(MenuTextPanel * panel,
                                          LoadGameWindow * window);
// 0x10004CF0 delete-confirmation dialog callback.
void __fastcall LoadGameDeleteConfirm(int data, int button);

#endif
