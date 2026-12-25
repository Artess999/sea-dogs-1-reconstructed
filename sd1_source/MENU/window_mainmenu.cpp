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

// Typed view of the engine ship/player object at g_gameObject; only the
// fields reset when starting a new game are named.
struct MENU_GAME_SHIP_RIG_BLOCK
{
    dword unk_00;       // +0x00
    int maxRig;         // +0x04 rig hit points / scale
    float curRig;       // +0x08 current rig value
    float rigRatio;     // +0x0C current rig fraction
    byte unk_10[0x40];  // +0x10 .. +0x4F
};  // size 0x50

struct MENU_GAME_SHIP_STATE
{
    byte pad_000[0x518];                  // +0x000 .. +0x517
    int m_hullMax;                        // +0x518 hull hit points
    int m_hullCur;                        // +0x51C copied from +0x518
    float m_hullRatio;                    // +0x520 set to 1.0f
    int m_crewMax;                        // +0x524
    int m_minCrew;                        // +0x528
    int m_crewCur;                        // +0x52C copied from +0x524
    int m_crewRatio;                      // +0x530 set to 1.0f (float bits)
    byte pad_534[0x7EC - 0x534];          // +0x534 .. +0x7EB
    MENU_GAME_SHIP_RIG_BLOCK m_rigBlock;  // +0x7EC .. +0x83B
};

// ---------------------------------------------------------------------------
// Main menu screen (vtable 0x1001A1CC, 0x8A88 bytes).
// ---------------------------------------------------------------------------

// ref 0x10004D30
MainMenuWindow::MainMenuWindow()
{
    m_ui2d = 0;
}

// ref 0x10004D70
MainMenuWindow::~MainMenuWindow()
{
    Menu2D *d = m_ui2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
}

// ref 0x10004DA0 (slot 0)
void MainMenuWindow::Create()
{
    char Buffer[256];

    m_ui2d = new Menu2D(g_vapi, 0);
    m_backgroundSurface = LoadImageUncached(g_menuPath->GetKey(g_strMainMenu, g_strBackground_4), g_pathPrefix);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);

    m_screenRect = g_screenRect;
    m_screenSurface = CreateTrackedSurface(&m_screenRect);
    int backgroundSurface = CreateTrackedSurface(&m_screenRect);
    DrawImageRect(backgroundSurface, m_backgroundSurface, &g_screenRect, 0);
    g_api2d->ReleaseSprite(m_backgroundSurface);
    m_backgroundSurface = backgroundSurface;

    int i = 0;
    MENU_UI_SLOT *title = &m_titles[0];
    while (i < 0x40)
    {
        sprintf(Buffer, g_strTitleD_4, i);
        if (!ParseTextFormatSlot(g_strMainMenu_2, Buffer, m_backgroundSurface, title))
            break;
        ++i;
        ++title;
    }

    LoadLayoutRect(g_strMainMenu_3, g_strRamka_2, -1, 0, 0, m_backgroundSurface, 0);

    CreateLayoutButton(g_strMainMenu_4, g_strLbNewGame, m_backgroundSurface, 0, 0, 15, (int)MainMenuButtonNotify,
                       (int)this, &m_buttonSlots[0], m_ui2d);
    CreateLayoutButton(g_strMainMenu_5, g_strLbLoadGame, m_backgroundSurface, 1, 0, 15, (int)MainMenuButtonNotify,
                       (int)this, &m_buttonSlots[1], m_ui2d);
    CreateLayoutButton(g_strMainMenu_6, g_strLbSaveGame, m_backgroundSurface, 2, 0, 15, (int)MainMenuButtonNotify,
                       (int)this, &m_buttonSlots[2], m_ui2d);
    CreateLayoutButton(g_strMainMenu_7, g_strLbResumegame, m_backgroundSurface, 3, 0, 15, (int)MainMenuButtonNotify,
                       (int)this, &m_buttonSlots[3], m_ui2d);
    CreateLayoutButton(g_strMainMenu_8, g_strLbOptions, m_backgroundSurface, 4, 0, 15, (int)MainMenuButtonNotify,
                       (int)this, &m_buttonSlots[4], m_ui2d);
    CreateLayoutButton(g_strMainMenu_9, g_strLbCredits, m_backgroundSurface, 5, 0, 15, (int)MainMenuButtonNotify,
                       (int)this, &m_buttonSlots[5], m_ui2d);
    CreateLayoutButton(g_strMainMenu_10, g_strLbExit_3, m_backgroundSurface, 6, 0, 15, (int)MainMenuButtonNotify,
                       (int)this, &m_buttonSlots[6], m_ui2d);

    g_menuPath->ReadKey(g_strMainMenu_11, g_strExitConfirmKey, m_exitText);
    g_menuPath->GetKeyCopy(g_strMainMenu_12, g_strTNewGame, m_newGameText);
    m_currentButton = 0;
}

// ref 0x10005050 (slot 1)
void MainMenuWindow::Show()
{
    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
    int state = VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3012, 5, 0, 0) ? 0 : 3;
    ((MenuButton *)m_buttonSlots[3].m_widget)->SetState(state);
    ((MenuButton *)m_buttonSlots[2].m_widget)->SetState(state);
    m_ui2d->SetModal(0);
    m_ui2d->Reset();
    m_redraw = 1;
}

// ref 0x100050E0 (slot 4)
int MainMenuWindow::Update()
{
    if (m_refresh)
    {
        DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
        m_ui2d->Reset();
        m_refresh = 0;
        m_redraw = 1;
    }
    if (m_redraw)
        DrawSurfaceAt(m_screenSurface, m_offsetX, m_offsetY, 0);
    m_redraw = 0;
    return 1;
}

// ref 0x10005140 (slot 7)
BOOL MainMenuWindow::OnNotify(void *p)
{
    if (!p)
        return 0;
    MESSAGE_HEAD head = ((MESSAGE *)p)->head;
    if (head.type == 23)
    {
        int state = VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3012, 5, 0, 0) ? 0 : 3;
        ((MenuButton *)m_buttonSlots[3].m_widget)->SetState(state);
    }
    return 1;
}

// ref 0x100051B0 (slot 6)
int MainMenuWindow::Input(int msg, int wParam, int lParam)
{
    POINT point;
    GetMenuCursorPos(&point);

    if (msg == WM_KEYDOWN)
    {
        switch (wParam)
        {
            case VK_ESCAPE:
                if (VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3012, 5, 0, 0))
                {
                    VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3002, 5, 0, 0);
                }
                break;

            case VK_UP:
                if (m_currentButton >= 0)
                    ((MenuButton *)m_buttonSlots[m_currentButton].m_widget)->m_state = 0;
                do
                {
                    --m_currentButton;
                    if (m_currentButton < 0)
                        m_currentButton = 6;
                } while (!((MenuButton *)m_buttonSlots[m_currentButton].m_widget)->m_enabled
                         || ((MenuButton *)m_buttonSlots[m_currentButton].m_widget)->m_state == 3);
                m_refresh = 1;
                ((MenuButton *)m_buttonSlots[m_currentButton].m_widget)->m_state = 1;
                break;

            case VK_DOWN:
                if (m_currentButton >= 0)
                    ((MenuButton *)m_buttonSlots[m_currentButton].m_widget)->m_state = 0;
                do
                {
                    ++m_currentButton;
                    if (m_currentButton >= 7)
                        m_currentButton = 0;
                } while (!((MenuButton *)m_buttonSlots[m_currentButton].m_widget)->m_enabled
                         || ((MenuButton *)m_buttonSlots[m_currentButton].m_widget)->m_state == 3);
                ((MenuButton *)m_buttonSlots[m_currentButton].m_widget)->m_state = 1;
                m_refresh = 1;
                break;

            case VK_RETURN:
                if (m_currentButton >= 0)
                {
                    ((MenuButton *)m_buttonSlots[m_currentButton].m_widget)->m_clickCode = 1;
                    ((MenuButton *)m_buttonSlots[m_currentButton].m_widget)->Update();
                }
                break;

            default:
                break;
        }
    }

    m_ui2d->ProcessEvent(&point, msg, wParam, lParam);
    return 1;
}

// ref 0x100053D0
// 0x100053A8 (before this body) is the switch jump table for MainMenuWindow::
// Input; it is compiler-emitted data, not a function.
void __fastcall MainMenuButtonNotify(MenuButton *button, MainMenuWindow *window)
{
    BOOL clicked = button->m_clickCode == 1;
    int state = button->m_state;
    button->m_clickCode = 0;

    if (state == 1)
    {
        int previous = window->m_currentButton;
        if (previous != button->m_id)
        {
            window->m_currentButton = button->m_id;
            if (previous >= 0)
            {
                MenuButton *oldButton = (MenuButton *)window->m_buttonSlots[previous].m_widget;
                if (oldButton->m_state == 1)
                    oldButton->m_state = 0;
                oldButton->Update();
            }
        }
    }

    if (button->m_id == window->m_currentButton && state == 0)
        state = 1;
    DrawImageAt(window->m_screenSurface, window->m_buttonSlots[button->m_id].m_surfaces[state], button->m_rect.left,
                button->m_rect.top, 1);

    if (clicked)
    {
        switch (button->m_id)
        {
            case 1:
                RequestScreenSwitch(3);
                break;

            case 2:
                RequestScreenSwitch(2);
                break;

            case 3:
                VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3002, 5, 0, 0);
                break;

            case 0:
                if (VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3012, 5, 0, 0))
                {
                    g_messageBoxWindow->OpenDialog(window->m_screenSurface, window->m_newGameText, 0, 3,
                                                   (int)MainMenuConfirmNotify);
                }
                else
                {
                    SetFileAttributesA(g_strMapDataFile, 0x80);
                    SetFileAttributesA(g_strResourceIniMapparamIni, 0x80);
                    CopyFileA(g_strMapDataBackup, g_strMapDataTarget, 0);
                    CopyFileA(g_strResourceIniMapparamCpy, g_strResourceIniMapparamIni_2, 0);
                    if (g_gameObject)
                    {
                        reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_hullCur =
                            reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_hullMax;
                        reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_hullRatio = 1.0f;
                        reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_crewCur =
                            reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_crewMax;
                        reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_crewRatio = 0x3F800000;
                        memset(&reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_rigBlock, 0, 0x50);
                    }
                    VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3014, 5, 0, 0);
                }
                break;

            case 5:
                RequestScreenSwitch(6);
                break;

            case 4:
                RequestScreenSwitch(1);
                break;

            case 6:
                g_messageBoxWindow->OpenDialog(window->m_screenSurface, window->m_exitText, 6, 3,
                                               (int)MainMenuConfirmNotify);
                break;

            default:
                break;
        }
    }
    window->m_redraw = 1;
}

// ref 0x10005640
void __fastcall MainMenuConfirmNotify(int data, int button)
{
    switch (button)
    {
        case 1:
            if (data)
            {
                if (data == 6)
                {
                    VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 11, 2, 0, 0);
                }
            }
            else
            {
                SetFileAttributesA(g_strMapDataFile, 0x80);
                SetFileAttributesA(g_strResourceIniMapparamIni, 0x80);
                CopyFileA(g_strMapDataBackup, g_strMapDataTarget, 0);
                CopyFileA(g_strResourceIniMapparamCpy, g_strResourceIniMapparamIni_2, 0);
                if (g_gameObject)
                {
                    reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_hullCur =
                        reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_hullMax;
                    reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_hullRatio = 1.0f;
                    reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_crewCur =
                        reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_crewMax;
                    reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_crewRatio = 0x3F800000;
                    memset(&reinterpret_cast<MENU_GAME_SHIP_STATE *>(g_gameObject)->m_rigBlock, 0, 0x50);
                }
                VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3014, 5, 0, 0);
            }
            break;
        default:
            break;
    }
    g_mainMenuWindow->m_refresh = 1;
}
