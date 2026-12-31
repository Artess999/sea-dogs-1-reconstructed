#ifndef _MENU_W_MAINMENU_H_
#define _MENU_W_MAINMENU_H_

#include "MENU.h"

class MainMenuWindow : public MenuScreenBase
{
public:
    MainMenuWindow();
    ~MainMenuWindow();

    virtual void Create();
    virtual void Show();
    virtual int Update();
    virtual int Input(int msg, int wParam, int lParam);
    virtual BOOL OnNotify(void *notifyMessage);

    int m_currentButton;
    char m_exitText[0x200];
    char m_newGameText[0x200];
};

void __fastcall MainMenuButtonNotify(CButton *button, MainMenuWindow *window);
void __fastcall MainMenuConfirmNotify(int notifyData, int button);

#endif
