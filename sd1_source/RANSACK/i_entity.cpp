#include <windows.h>
#include "sound_api.h"
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "RANSACK.h"
#include "RANSACK_2d.h"
#include "RANSACK_path.h"
#include "RANSACK_data.h"
#include "RANSACK_win.h"
#include "RANSACK_widget.h"
#include "RANSACK_ship.h"
#include "RANSACK_trans.h"
#include "RANSACK_entity.h"
#include "message_cursor.h"
#include "game_codes.h"

inline void *operator new(unsigned int, void *placement)
{
    return placement;
}

__declspec(dllexport) Entity *CreateEntity(char *)
{
    return new RansackEntity;
}

RansackEntity::RansackEntity()
{
    m_cursorImage = -1;
    m_viewId = (dword)-1;
}

RansackEntity::~RansackEntity()
{
    RansackReleaseSurfaces();
    if (g_ransackPath)
        delete g_ransackPath;
    if (g_ransackFont)
        delete g_ransackFont;
    if (g_transferWindow)
        delete g_transferWindow;
    if (g_shipExchangeWindow)
        delete g_shipExchangeWindow;
    if (g_dialogWindow)
        delete g_dialogWindow;
    if (g_worldData)
        delete g_worldData;
    if (g_api && m_viewId != (dword)-1)
    {
        g_api->RemoveCamera(m_viewId);
    }
}

BOOL RansackEntity::Init(void *api)
{
    g_api = reinterpret_cast<VAPI *>(api);
    if (!api)
        return 0;

    g_dispatch = reinterpret_cast<VAPI_DISPATCH_OBJECT *>(g_api->GetCoreInterface(-1));
    if (!g_dispatch)
        return 0;

    g_api2d = reinterpret_cast<API2D *>(g_api->GetService(g_api->GetLayerId(), 1));
    if (!g_api2d)
        return 0;
    RansackRegisterApi2D(g_api2d);
    g_api->SetWatcher(1, m_id, 0);

    g_soundApi = reinterpret_cast<SOUND_API *>(g_api->GetService(g_api->GetLayerId(), 3));
    if (!g_soundApi)
        return 0;
    g_soundApi->SetMasterVolume(1.0f);
    g_soundApi->PlayMusic(g_strMain, 1);

    m_flags = 1;
    g_mainSurface = -1;
    m_cursorImage = -1;

    int screen[2];
    g_api->GetScreenSize(screen);
    RECT *screenRect = &g_screenRect;
    memset(screenRect, 0, sizeof(RECT));
    screenRect->right = screen[0];
    screenRect->bottom = screen[1];

    dword surface = (dword)RansackCreateSurface(screenRect);
    g_mainSurface = surface;
    if ((int)surface < 0)
        return 0;

    g_uiScaleX = (float)screen[0] * 0.00125f;
    g_uiScaleY = (float)screen[1] * 0.0016666667f;
    RansackSetCurrentSurface(surface);
    RansackSetScale(g_uiScaleX, g_uiScaleY);
    RansackSetCurrentSurface(g_mainSurface);

    g_gameInfo = (ENGINE_CONFIG *)g_api->GetGameConfig();
    if (!g_gameInfo)
    {
        return 0;
    }

    char Buffer[256];
    char frameBuffer[256];
    sprintf(Buffer, "RESOURCE\\INI\\ransack.ini");
    if (!RansackFileExists(Buffer))
    {
        OutputDebugStringA("ERROR: Not found INI\\ransack.ini\n");
        return 0;
    }

    g_ransackPath = new RansackPath(Buffer, g_emptyPathDir, g_gameInfo->language);
    g_ransackPath->ReadKey("Common", "PATH", g_pathPrefix, sizeof(g_pathPrefix));
    m_cursorImage = RansackLoadImage(g_ransackPath->GetKey("Common", "cursor"), g_pathPrefix);

    g_worldData = new WORLD_DATA;
    g_worldData->CheckAll();

    g_ransackFont = new FONT(g_api, g_api2d);
    g_ransackFont->m_scale = g_uiScaleY;

    void *transferMem = ::operator new(sizeof(RansackTransfer));
    if (transferMem)
        g_transferWindow = new (transferMem) RansackTransfer();
    else
        g_transferWindow = 0;

    void *exchangeMem = ::operator new(sizeof(RansackShipExchange));
    if (exchangeMem)
        g_shipExchangeWindow = new (exchangeMem) RansackShipExchange();
    else
        g_shipExchangeWindow = 0;

    g_dialogWindow = new UI_DIALOG_WINDOW;

    g_screenSwitchPending = 1;
    g_screenWindows[1] = g_shipExchangeWindow;
    g_screenWindows[0] = g_transferWindow;
    g_activeScreen = -1;
    g_requestedScreen = 0;

    for (int row = 0; row < (int)(RANSACK_FRAME_IMAGE_COUNT); ++row)
    {
        for (int col = 0; col < (int)(RANSACK_FRAME_IMAGE_COLUMN_COUNT); ++col)
        {
            sprintf(frameBuffer, "frames\\%s%d.tga", g_strUpLine[col], row);
            g_frameImages[row][col] = (dword)RansackLoadImage(frameBuffer, g_emptyFramePrefix);
        }
    }

    for (int decorRow = 0; decorRow < (int)(RANSACK_DECOR_IMAGE_COUNT); ++decorRow)
    {
        for (int decorCol = 0; decorCol < (int)(RANSACK_DECOR_NAME_COUNT); ++decorCol)
        {
            sprintf(frameBuffer, "frames\\decor\\%s%d.tga", g_strLeft[decorCol], decorRow);
            g_decorImages[decorRow][decorCol] = (dword)RansackLoadImage(frameBuffer, g_emptyDecorPrefix);
        }
    }

    g_shadowImage = (dword)RansackLoadImage("trans_137.tga", g_pathPrefix);
    g_whiteImage = (dword)RansackLoadImage("white_137.tga", g_pathPrefix);

    g_ransackPath->ReadKey("Common", "scroll_up", Buffer, sizeof(Buffer));
    g_scrollUpNormal = (dword)RansackLoadImageVariant(Buffer, "-nor.tga", g_pathPrefix);
    g_scrollUpHot = (dword)RansackLoadImageVariant(Buffer, "-hi.tga", g_pathPrefix);
    g_scrollUpDown = (dword)RansackLoadImageVariant(Buffer, "-down.tga", g_pathPrefix);
    g_ransackPath->ReadKey("Common", "scroll_down", Buffer, sizeof(Buffer));
    g_scrollDownNormal = (dword)RansackLoadImageVariant(Buffer, "-nor.tga", g_pathPrefix);
    g_scrollDownHot = (dword)RansackLoadImageVariant(Buffer, "-hi.tga", g_pathPrefix);
    g_scrollDownDown = (dword)RansackLoadImageVariant(Buffer, "-down.tga", g_pathPrefix);

    for (int slider = 0; slider < (int)(UI_SLIDER_IMAGE_COUNT); ++slider)
    {
        sprintf(Buffer, "scroll_polzun%d", slider);
        g_sliderImages[slider] = (dword)RansackLoadImage(g_ransackPath->GetKey("Common", Buffer), g_pathPrefix);
    }

    g_api->SetupCursor(1, 0);
    srand(GetTickCount());
    return 1;
}

int __fastcall RansackSwitchScreen(int index)
{
    if (index < 0)
    {
        return 0;
    }
    int active = g_activeScreen;
    g_screenSwitchPending = 1;
    g_requestedScreen = index;
    if (active >= 0)
    {
        return g_screenWindows[g_activeScreen]->Activate();
    }
    return 1;
}

int __fastcall RansackFindShipIndex(const void *shipObject)
{
    if (!shipObject)
        return -1;
    const PLAYER *ship = reinterpret_cast<const PLAYER *>(shipObject);
    for (int i = 0; i < g_worldData->m_shipCount; ++i)
    {
        if (!_strcmpi(g_worldData->m_ships[i].m_filename, ship->m_ship.m_model))
            return i;
    }
    return -1;
}

long RansackEntity::Execute(dword delta)
{
    if (!g_targetShip)
        return 0;

    if (!g_ownShip)
    {
        g_ownShip = m_owner;
        if (!g_ownShip)
            return 0;

        PLAYER *player = g_ownShip;
        g_goldPtr = &player->m_profile.m_items[0];
        strcpy(g_strJonhGorynuch, player->m_profile.m_title);
        g_playerRankNum = (dword)player->m_profile.m_rankNum;
        g_crewCurPtr = &player->m_ship.m_crewCur;

        g_ownShipIndex = RansackFindShipIndex(player);
        g_targetShipIndex = RansackFindShipIndex(g_targetShip);
    }

    if (g_requestedScreen == 15)
    {
        if (g_targetShip && g_clearTargetHullOnExit)
            g_targetShip->m_ship.m_hullCur = 0;
        VAPI_SEND_MESSAGE_OF(g_dispatch)(g_dispatch, MSG_CORE_RETURN_TO_MAIN_MENU, 5, 0, 0);
        return 1;
    }

    if (g_screenSwitchPending)
    {
        if (g_activeScreen < 0 || g_screenWindows[g_activeScreen]->m_active)
        {
            if (g_activeScreen >= 0)
                g_uiManager.Remove(g_screenWindows[g_activeScreen]);
            g_uiManager.Add(g_screenWindows[g_requestedScreen]);
            g_screenSwitchPending = 0;
            g_activeScreen = g_requestedScreen;
        }
    }

    POINT Point;
    RansackGetCursor(&Point);
    RansackBlitBackground();
    g_uiManager.MouseMove((int)delta);

    g_lastFrameDelta = delta;
    g_secondAccumulator += delta;
    g_frameCounter++;
    if ((int)g_secondAccumulator >= 1000)
    {
        g_framesPerSecond = g_frameCounter;
        g_secondAccumulator = 0;
        g_frameCounter = 0;
    }
    return 1;
}

long RansackEntity::Realize(dword delta, long viewIndex)
{
    POINT Point;
    RansackGetCursor(&Point);
    if (!g_targetShip)
        return 0;
    if (g_api->GetCameraSlotByIndex(viewIndex))
        return 0;
    g_uiManager.Update();
    g_api2d->DrawSpriteBlend(0, (dword)-2, g_mainSurface, &g_screenRect, &g_screenRect, 0);
    return 1;
}

long RansackEntity::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    g_uiManager.Notify(pData);
    switch (head.type)
    {
        case MSG_ENGINE_DEACTIVATE_INTERFACE:
            g_soundApi->SetMasterVolume(1.0f);
            g_api->SetupCursor(1, 0);
            g_screenSwitchPending = 1;
            g_requestedScreen = 0;
            if (g_activeScreen >= 0)
                g_screenWindows[g_activeScreen]->Activate();
            g_transferWindow->m_showFoundFlag = 1;
            break;
        case MSG_CORE_SPAWN_PLAYER_ENTITY:
        {
            g_targetShip = reinterpret_cast<PLAYER *>(((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
            if (!g_targetShip)
                break;

            PLAYER *target = g_targetShip;
            target->m_state &= ~2u;
            if (g_dispatch && target->m_profile.m_isPlayer != PLAYER_KIND_AI)
            {
                VAPI_SEND_MESSAGE_OF(g_dispatch)(g_dispatch, MSG_ENGINE_EVENT, 5, 0, "ll",
                                                 ENGINE_EVENT_PLAYER_SHIP_DESTROYED, target);
            }
            g_targetShip->m_ship.m_goods[0] = 0;
            g_targetShip->m_ship.m_goods[1] = 0;
            g_targetShip->m_ship.m_goods[2] = 0;
            break;
        }
    }
    return 1;
}

long RansackEntity::ProcessMessage(dword event, dword wParam, dword lParam)
{
    if (g_targetShip)
        g_uiManager.Dispatch((int)event, (int)wParam, (int)lParam);
    return 1;
}
