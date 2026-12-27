#include <windows.h>
#include "sound_api.h"
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "MENU.h"
#include "MENU_2d.h"
#include "MENU_helpers.h"
#include "MENU_font.h"
#include "MENU_path.h"
#include "MENU_world.h"
#include "w_controls.h"
#include "w_credits.h"
#include "w_loadgame.h"
#include "w_mainmenu.h"
#include "w_messagebox.h"
#include "w_options.h"
#include "w_savegame.h"
#include "w_entity.h"
#include "message_cursor.h"

// 0x10005740
__declspec(dllexport) Entity *CreateEntity(char *)
{
    return new MenuEntity;
}

// 0x100057D0 (non-deleting destructor; scalar deleting destructor 0x10005780
// is emitted by the compiler for the virtual destructor).
MenuEntity::~MenuEntity()
{
    FreeMenuHelpers();

    if (g_mainMenuWindow)
        delete g_mainMenuWindow;
    LOCALIZED_PATH *menuPath = g_menuPath;
    if (menuPath)
    {
        MenuEmptyCallback(menuPath);
        operator delete(menuPath);
    }
    if (g_menuFont)
        delete g_menuFont;
    if (g_saveGameWindow)
        delete g_saveGameWindow;
    if (g_loadGameWindow)
        delete g_loadGameWindow;
    if (g_optionsWindow)
        delete g_optionsWindow;
    if (g_messageBoxWindow)
        delete g_messageBoxWindow;
    if (g_keyControlsWindow)
        delete g_keyControlsWindow;
    if (g_creditsWindow)
        delete g_creditsWindow;
    if (g_menuWorld)
        delete g_menuWorld;
}

// 0x10005930
dword MenuEntity::Init(void *api)
{
    g_vapi = reinterpret_cast<VAPI *>(api);
    if (!g_vapi)
        return 0;

    g_vapiDispatch = reinterpret_cast<VAPI_DISPATCH_OBJECT *>(g_vapi->GetCoreInterface(0xFFFFFFFF));
    if (!g_vapiDispatch)
        return 0;

    g_api2d = reinterpret_cast<API2D *>(g_vapi->GetService(g_vapi->GetLayerId(), 1));
    InitMenuHelpers(g_api2d);

    g_vapi->SetWatcher(1, m_id, 0);

    g_soundApi = reinterpret_cast<SOUND_API *>(g_vapi->GetService(g_vapi->GetLayerId(), 3));
    if (!g_soundApi)
        return 0;

    g_unknownInterface = g_vapi->GetService(g_vapi->GetLayerId(), 4);
    if (!g_unknownInterface)
        return 0;

    m_flags = 1;
    g_primarySurface = 0xFFFFFFFF;
    m_cursorImage = 0xFFFFFFFF;

    int screenSize[2];
    g_vapi->GetScreenSize(screenSize);

    memset(&g_screenRect, 0, sizeof(RECT));
    g_screenRect.right = screenSize[0];
    g_screenRect.bottom = screenSize[1];

    g_primarySurface = (dword)CreateTrackedSurface(&g_screenRect);
    if ((int)g_primarySurface < 0)
        return 0;

    g_uiScaleX = (float)screenSize[0] * g_scaleBaseX;
    g_uiScaleY = (float)screenSize[1] * g_scaleBaseY;

    SetHelperSurface(g_primarySurface);
    SetHelperScale(g_uiScaleX, g_uiScaleY);
    SetHelperSurface(g_primarySurface);

    g_gameInfo = g_vapi->GetGameConfig();
    const char *language = reinterpret_cast<ENGINE_CONFIG *>(g_gameInfo)->language;
    if (!g_gameInfo)
        language = g_strEnglish;
    strcpy(g_currentLanguage, language);

    char Buffer[256];
    sprintf(Buffer, g_strResourceIniMenuIni);
    if (!MenuFileExists(Buffer))
    {
        OutputDebugStringA(g_strMenuIniNotFoundError);
        return 0;
    }

    g_menuPath = new LOCALIZED_PATH(Buffer, g_menuExtraDir, reinterpret_cast<ENGINE_CONFIG *>(g_gameInfo)->language);
    g_menuPath->ReadKey(g_strCommon, g_strPath, g_pathPrefix);
    m_cursorImage = (dword)LoadImageCached(g_menuPath->GetKey(g_strCommon_2, g_strCursor), g_pathPrefix);

    g_menuWorld = new WORLD_DATA;
    g_menuWorld->CheckAll();

    g_menuFont = new FONT(g_vapi, g_api2d);
    g_menuFont->m_scale = g_uiScaleY;

    g_mainMenuWindow = new MainMenuWindow;
    g_optionsWindow = new OptionsWindow;
    g_saveGameWindow = new SaveGameWindow;
    g_loadGameWindow = new LoadGameWindow;
    g_messageBoxWindow = new MessageBoxWindow;
    g_keyControlsWindow = new KeyControlsWindow;
    CreditsWindow *credits = new CreditsWindow;

    g_screenWindows[0] = g_mainMenuWindow;
    g_screenWindows[1] = g_optionsWindow;
    g_screenWindows[2] = g_saveGameWindow;
    g_screenWindows[3] = g_loadGameWindow;
    g_screenWindows[5] = g_keyControlsWindow;
    g_creditsWindow = credits;
    g_screenWindows[6] = credits;

    g_currentScreen = 0xFFFFFFFF;
    g_screenSwitchPending = 1;
    g_pendingScreen = 0;

    g_textShadowImage = LoadImageCached(g_strTrans137Tga, g_pathPrefix);
    g_whiteOverlayImage = LoadImageCached(g_strWhite137Tga, g_pathPrefix);

    g_menuPath->ReadKey(g_strCommon_3, g_strScrollUp, Buffer);
    g_scrollUpNormal = LoadSuffixedImage(Buffer, g_strNorTga, g_pathPrefix);
    g_scrollUpHot = LoadSuffixedImage(Buffer, g_strHiTga, g_pathPrefix);
    g_scrollUpDown = LoadSuffixedImage(Buffer, g_strDownTga, g_pathPrefix);

    g_menuPath->ReadKey(g_strCommon_4, g_strScrollDown, Buffer);
    g_scrollDownNormal = LoadSuffixedImage(Buffer, g_strNorTga_2, g_pathPrefix);
    g_scrollDownHot = LoadSuffixedImage(Buffer, g_strHiTga_2, g_pathPrefix);
    g_scrollDownDown = LoadSuffixedImage(Buffer, g_strDownTga_2, g_pathPrefix);

    for (int i = 0; i < 3; ++i)
    {
        sprintf(Buffer, g_strScrollPolzunD, i);
        g_sliderImages[i] = (dword)LoadImageCached(g_menuPath->GetKey(g_strCommon_5, Buffer), g_pathPrefix);
    }

    g_vapi->SetupCursor(1, 0);
    g_soundApi->SetMasterVolume(1.0f);
    srand(GetTickCount());
    return 1;
}

// 0x10006120
dword MenuEntity::Execute(dword delta)
{
    if (!g_gameObject)
    {
        g_gameObject = reinterpret_cast<void *>(VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 3013, 5, 0, 0));
        if (!g_gameObject)
            return 0;

        g_defaultFaceImage = (dword)LoadImageCached(g_strFace0Tga, g_strFaces);

        MENU_PLAYER *player = reinterpret_cast<MENU_PLAYER *>(g_gameObject);
        g_playerItems = reinterpret_cast<dword>(&player->m_profile.items[0]);
        strcpy(g_strJonhGorynuch, player->m_profile.title);
        g_playerExperience = (dword)player->m_profile.experience;
    }

    if (g_screenSwitchPending)
    {
        bool switchScreen = false;
        if ((int)g_currentScreen < 0)
        {
            switchScreen = true;
        }
        else
        {
            MenuWindowBase *oldWindow = g_screenWindows[(int)g_currentScreen];
            if (oldWindow->m_active)
            {
                g_uiManager.Remove(reinterpret_cast<MenuControl *>(oldWindow));
                switchScreen = true;
            }
        }

        if (switchScreen)
        {
            g_uiManager.Add(reinterpret_cast<MenuControl *>(g_screenWindows[(int)g_pendingScreen]));
            g_screenSwitchPending = 0;
            g_currentScreen = g_pendingScreen;
        }
    }

    POINT point;
    GetMenuCursorPos(&point);
    DrawDraggedImage();
    g_uiManager.MouseMove((int)delta);

    g_lastFrameDelta = delta;
    g_secondAccumulator += delta;
    ++g_frameCounter;
    if ((int)g_secondAccumulator >= 1000)
    {
        g_framesPerSecond = g_frameCounter;
        g_secondAccumulator = 0;
        g_frameCounter = 0;
    }
    return 1;
}

// 0x10006280
// The reference timing read after Update is an inline rdtsc that stores EAX
// back into the view-index slot (user-approved 2026-12-26; see notes/menu.md).
long MenuEntity::Realize(dword delta, long viewIndex)
{
    POINT point;
    GetMenuCursorPos(&point);
    if (g_vapi->GetCameraSlotByIndex(viewIndex))
        return 0;

    g_uiManager.Update();
    __asm
        {
        rdtsc
        mov viewIndex, eax
        }
    g_api2d->DrawSpriteBlend(0, (dword)-2, g_primarySurface, &g_screenRect, &g_screenRect, 0);
    return 1;
}

// 0x100062F0
dword MenuEntity::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    g_uiManager.Notify((int)pData);

    if (head.type == 23)
    {
        g_soundApi->SetMasterVolume(1.0f);
        g_gameObject = 0;
        VAPI_SEND_MESSAGE_OF(g_vapiDispatch)(g_vapiDispatch, 517, 5, 0, g_strSll, strlen(g_strMain_2) + 1, g_strMain,
                                             10, 600);
        if ((int)g_pendingScreen >= 0)
        {
            g_screenSwitchPending = 1;
            if ((int)g_currentScreen >= 0)
                g_screenWindows[(int)g_currentScreen]->Activate();
        }
        g_vapi->SetupCursor(1, 0);
    }
    return 1;
}

// 0x100063D0
dword MenuEntity::ProcessMessage(dword msg, dword wParam, dword lParam)
{
    g_uiManager.Dispatch((int)msg, (int)wParam, (int)lParam);
    return 1;
}
