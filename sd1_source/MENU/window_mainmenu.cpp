#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "MENU.h"
#include "MENU_path.h"
#include "MENU_menu.h"
#include "MENU_2d.h"
#include "MENU_ui.h"
#include "MENU_helpers.h"
#include "w_messagebox.h"
#include "w_mainmenu.h"

// Typed view of the engine ship/player object at dword_1001F7A8; only the
// fields reset when starting a new game are named.
struct MENU_GAME_SHIP_RIG_BLOCK
{
    dword unk_00;               // +0x00
    int   maxRig;               // +0x04 rig hit points / scale
    float curRig;               // +0x08 current rig value
    float rigRatio;             // +0x0C current rig fraction
    byte  unk_10[0x40];         // +0x10 .. +0x4F
};                              // size 0x50

struct MENU_GAME_SHIP_STATE
{
    byte  pad_000[0x518];       // +0x000 .. +0x517
    int   m_hitPoints;          // +0x518 hull hit points
    int   m_hullPoints;         // +0x51C copied from +0x518
    float m_hullRatio;          // +0x520 set to 1.0f
    int   unk_524;              // +0x524
    int   unk_528;              // +0x528
    int   unk_52C;              // +0x52C copied from +0x524
    int   unk_530;              // +0x530 set to 1.0f (float bits)
    byte  pad_534[0x7EC - 0x534]; // +0x534 .. +0x7EB
    MENU_GAME_SHIP_RIG_BLOCK m_rigBlock; // +0x7EC .. +0x83B
};

// ---------------------------------------------------------------------------
// Main menu screen (vtable 0x1001A1CC, 0x8A88 bytes).
// ---------------------------------------------------------------------------

// ref 0x10004D30
MainMenuWindow::MainMenuWindow()
{
    m_2d = 0;
}

// ref 0x10004D70
MainMenuWindow::~MainMenuWindow()
{
    Menu2D * d = m_2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
}

// ref 0x10004DA0 (slot 0)
int MainMenuWindow::Create()
{
    m_2d = new Menu2D(dword_1001F768, 0);
    m_004 = sub_10011AA0(lpFileName->GetKey(aMainmenu, aBackground_2),
                         ReturnedString);
    m_018 = 0;
    m_01C = 0;
    m_2d->SetViewport(0, 0);

    m_screenRect = dword_1001DB90;
    m_008 = sub_10011A70(&m_screenRect);
    int backgroundSurface = sub_10011A70(&m_screenRect);
    sub_10012180(backgroundSurface, m_004, &dword_1001DB90, 0);
    dword_1001F770->v08(m_004);
    m_004 = backgroundSurface;

    char Buffer[256];
    int i = 0;
    MENU_UI_SLOT * title = &m_titles[0];
    do
    {
        sprintf(Buffer, aTitleD_2, i);
        if (!sub_10006630(aMainmenu_0, Buffer, m_004, title))
            break;
        ++i;
        ++title;
    }
    while (i < 0x40);

    sub_10006000(aMainmenu_1, aRamka_0, -1, 0, 0, m_004, 0);

    sub_100072E0(aMainmenu_2, aLbNewgame, m_004, 0, 0, 15,
                 (int)MainMenuButtonNotify, (int)this, &m_buttonSlots[0], m_2d);
    sub_100072E0(aMainmenu_3, aLbLoadgame, m_004, 1, 0, 15,
                 (int)MainMenuButtonNotify, (int)this, &m_buttonSlots[1], m_2d);
    sub_100072E0(aMainmenu_4, aLbSavegame, m_004, 2, 0, 15,
                 (int)MainMenuButtonNotify, (int)this, &m_buttonSlots[2], m_2d);
    sub_100072E0(aMainmenu_5, aLbResumegame, m_004, 3, 0, 15,
                 (int)MainMenuButtonNotify, (int)this, &m_buttonSlots[3], m_2d);
    sub_100072E0(aMainmenu_6, aLbOptions, m_004, 4, 0, 15,
                 (int)MainMenuButtonNotify, (int)this, &m_buttonSlots[4], m_2d);
    sub_100072E0(aMainmenu_7, aLbCredits, m_004, 5, 0, 15,
                 (int)MainMenuButtonNotify, (int)this, &m_buttonSlots[5], m_2d);
    sub_100072E0(aMainmenu_8, aLbExit_1, m_004, 6, 0, 15,
                 (int)MainMenuButtonNotify, (int)this, &m_buttonSlots[6], m_2d);

    lpFileName->ReadKey(aMainmenu_9, KeyName, m_exitText);
    const char * result = lpFileName->GetKeyCopy(aMainmenu_10, aTNewgame,
                                                 m_newGameText);
    m_currentButton = 0;
    return (int)result;
}

// ref 0x10005050 (slot 1)
void MainMenuWindow::Show()
{
    if (!m_010)
    {
        Create();
        m_010 = 1;
    }
    sub_10012060(m_008, m_004, 0, 0, 0);
    int state = MenuEventOf(dword_1001F76C)(
        dword_1001F76C, 3012, 5, 0, 0) ? 0 : 3;
    ((MenuButton *)m_buttonSlots[3].m_widget)->SetState(state);
    ((MenuButton *)m_buttonSlots[2].m_widget)->SetState(state);
    m_2d->SetModal(0);
    m_2d->Reset();
    m_038 = 1;
}


// ref 0x100050E0 (slot 4)
int MainMenuWindow::Update()
{
    if (m_03C)
    {
        sub_10012060(m_008, m_004, 0, 0, 0);
        m_2d->Reset();
        m_03C = 0;
        m_038 = 1;
    }
    if (m_038)
        sub_10011FD0(m_008, m_018, m_01C, 0);
    m_038 = 0;
    return 1;
}


// ref 0x10005140 (slot 7)
BOOL MainMenuWindow::OnNotify(void * p)
{
    if (!p)
        return 0;
    MESSAGE_HEAD head = ((MESSAGE *)p)->head;
    if (head.type == 23)
    {
        int state = MenuEventOf(dword_1001F76C)(
            dword_1001F76C, 3012, 5, 0, 0) ? 0 : 3;
        ((MenuButton *)m_buttonSlots[3].m_widget)->SetState(state);
    }
    return 1;
}

// ref 0x100051B0 (slot 6)
int MainMenuWindow::Input(int a2, int a3, int a4)
{
    POINT point;
    sub_10011960(&point);

    if (a2 == 256)
    {
        switch (a3)
        {
        case 13:
        {
            int current = m_currentButton;
            if (current >= 0)
            {
                MenuButton * button =
                    (MenuButton *)m_buttonSlots[current].m_widget;
                button->m_24 = 1;
                button->GetCallback();
            }
            break;
        }

        case 27:
            if (MenuEventOf(dword_1001F76C)(
                    dword_1001F76C, 3012, 5, 0, 0))
            {
                MenuEventOf(dword_1001F76C)(
                    dword_1001F76C, 3002, 5, 0, 0);
            }
            break;

        case 38:
        {
            int current = m_currentButton;
            if (current >= 0)
                ((MenuButton *)m_buttonSlots[current].m_widget)->m_20 = 0;
            MenuButton * button;
            do
            {
                --current;
                if (current < 0)
                    current = 6;
                m_currentButton = current;
                button = (MenuButton *)m_buttonSlots[current].m_widget;
            }
            while (!button->m_enabled || button->m_20 == 3);
            m_03C = 1;
            button->m_20 = 1;
            break;
        }

        case 40:
        {
            int current = m_currentButton;
            if (current >= 0)
                ((MenuButton *)m_buttonSlots[current].m_widget)->m_20 = 0;
            MenuButton * button;
            do
            {
                ++current;
                if (current >= 7)
                    current = 0;
                m_currentButton = current;
                button = (MenuButton *)m_buttonSlots[current].m_widget;
            }
            while (!button->m_enabled || button->m_20 == 3);
            m_03C = 1;
            button->m_20 = 1;
            break;
        }

        default:
            break;
        }
    }

    m_2d->ProcessEvent(&point, a2, a3, a4);
    return 1;
}

// ref 0x100053D0
// 0x100053A8 (before this body) is the switch jump table for MainMenuWindow::
// Input; it is compiler-emitted data, not a function.
int __fastcall MainMenuButtonNotify(MenuButton * button,
                                    MainMenuWindow * window)
{
    int state = button->m_20;
    BOOL clicked = button->m_24 == 1;
    int id = button->m_1C;
    button->m_24 = 0;

    if (state == 1)
    {
        int previous = window->m_currentButton;
        if (previous != id)
        {
            window->m_currentButton = id;
            if (previous >= 0)
            {
                MenuButton * oldButton =
                    (MenuButton *)window->m_buttonSlots[previous].m_widget;
                if (oldButton->m_20 == 1)
                    oldButton->m_20 = 0;
                oldButton->GetCallback();
            }
        }
    }

    int drawState = state;
    if (button->m_1C == window->m_currentButton && drawState == 0)
        drawState = 1;
    int left = button->m_rect.left;
    int top = button->m_rect.top;
    sub_10012060(window->m_008,
                 window->m_buttonSlots[button->m_1C].m_surfaces[drawState],
                 left, top, 1);

    int result = 0;
    if (clicked)
    {
        switch (button->m_1C)
        {
        case 0:
            if (MenuEventOf(dword_1001F76C)(
                    dword_1001F76C, 3012, 5, 0, 0))
            {
                result = dword_1001F79C->OpenDialog(
                    window->m_008, window->m_newGameText, 0, 3,
                    (int)MainMenuConfirmNotify);
            }
            else
            {
                SetFileAttributesA(FileName, 0x80);
                SetFileAttributesA(aResourceIniMap, 0x80);
                CopyFileA(ExistingFileName, NewFileName, 0);
                CopyFileA(aResourceIniMap_1, aResourceIniMap_0, 0);
                if (dword_1001F7A8)
                {
                    MENU_GAME_SHIP_STATE * ship =
                        reinterpret_cast<MENU_GAME_SHIP_STATE *>(
                            dword_1001F7A8);
                    ship->m_hullPoints = ship->m_hitPoints;
                    ship->m_hullRatio = 1.0f;
                    ship->unk_52C = ship->unk_524;
                    ship->unk_530 = 0x3F800000;
                    memset(&ship->m_rigBlock, 0, 0x50);
                }
                result = MenuEventOf(dword_1001F76C)(
                    dword_1001F76C, 3014, 5, 0, 0);
            }
            break;

        case 1:
            result = sub_100060F0(3);
            break;

        case 2:
            result = sub_100060F0(2);
            break;

        case 3:
            result = MenuEventOf(dword_1001F76C)(
                dword_1001F76C, 3002, 5, 0, 0);
            break;

        case 4:
            result = sub_100060F0(1);
            break;

        case 5:
            result = sub_100060F0(6);
            break;

        case 6:
            result = dword_1001F79C->OpenDialog(
                window->m_008, window->m_exitText, 6, 3,
                (int)MainMenuConfirmNotify);
            break;

        default:
            break;
        }
    }
    window->m_038 = 1;
    return result;
}

// ref 0x10005640
void __fastcall MainMenuConfirmNotify(int data, int button)
{
    if (button == 1)
    {
        if (data)
        {
            if (data == 6)
            {
                MenuEventOf(dword_1001F76C)(
                    dword_1001F76C, 11, 2, 0, 0);
            }
            dword_1001F788->m_03C = 1;
        }
        else
        {
            SetFileAttributesA(FileName, 0x80);
            SetFileAttributesA(aResourceIniMap, 0x80);
            CopyFileA(ExistingFileName, NewFileName, 0);
            CopyFileA(aResourceIniMap_1, aResourceIniMap_0, 0);
            if (dword_1001F7A8)
            {
                MENU_GAME_SHIP_STATE * ship =
                    reinterpret_cast<MENU_GAME_SHIP_STATE *>(
                        dword_1001F7A8);
                ship->m_hullPoints = ship->m_hitPoints;
                ship->m_hullRatio = 1.0f;
                ship->unk_52C = ship->unk_524;
                ship->unk_530 = 0x3F800000;
                memset(&ship->m_rigBlock, 0, 0x50);
            }
            MenuEventOf(dword_1001F76C)(
                dword_1001F76C, 3014, 5, 0, 0);
            dword_1001F788->m_03C = 1;
        }
    }
    else
    {
        dword_1001F788->m_03C = 1;
    }
}
