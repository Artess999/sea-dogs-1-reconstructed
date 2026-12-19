#ifndef _MENU_W_MAINMENU_H_
#define _MENU_W_MAINMENU_H_

#include "MENU.h"

// ---------------------------------------------------------------------------
// Main menu screen (0x8A88 bytes, reference vtable 0x1001A1CC).
// ---------------------------------------------------------------------------
class MainMenuWindow : public MenuScreenBase
{
public:
    MainMenuWindow();                           // 0x10004D30
    ~MainMenuWindow();                          // 0x10004D70

    virtual int Create();                       // slot 0  0x10004DA0
    virtual void Show();                        // slot 1  0x10005050
    virtual int Update();                       // slot 4  0x100050E0
    virtual int Input(int a2, int a3, int a4);  // slot 6  0x100051B0
    virtual BOOL OnNotify(void * p);            // slot 7  0x10005140

    int  m_currentButton;           // +0x8684 selected button id
    char m_exitText[0x200];         // +0x8688 "t_Exit" confirmation text
    char m_newGameText[0x200];      // +0x8888 "t_NewGame" confirmation text
};                                  // size 0x8A88

// 0x100053D0 button notification callback.
int __fastcall MainMenuButtonNotify(MenuButton * button, MainMenuWindow * window);
// 0x10005640 NewGame/Exit confirmation dialog callback.
void __fastcall MainMenuConfirmNotify(int data, int button);

#endif
