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

inline void *operator new(unsigned int, void *placement)
{
    return placement;
}

// 0x100022D0
__declspec(dllexport) Entity *CreateEntity(char *)
{
    return new RansackEntity;
}

// 0x10002340
RansackEntity::~RansackEntity()
{
    RansackReleaseSurfaces();
    if (g_ransackPath)
        delete g_ransackPath;
    if (g_ransackFont)
        delete g_ransackFont;
    if (g_transferWindow)
        delete static_cast<RansackTransfer *>(g_transferWindow);
    if (g_shipExchangeWindow)
        delete static_cast<RansackShipExchange *>(g_shipExchangeWindow);
    if (g_dialogWindow)
        delete static_cast<RansackWindow *>(g_dialogWindow);
    if (g_worldData)
        delete g_worldData;
    g_api->RemoveCamera(unk_88);
}

// 0x10002410
dword RansackEntity::Init(void *api)
{
    g_api = reinterpret_cast<VAPI *>(api);
    if (!api)
        return 0;

    g_dispatch = reinterpret_cast<VAPI_DISPATCH_OBJECT *>(g_api->GetCoreInterface(0xFFFFFFFF));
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
    g_mainSurface = 0xFFFFFFFF;
    m_cursorImage = 0xFFFFFFFF;

    int screen[2];
    g_api->GetScreenSize(screen);
    RECT *screenRect = reinterpret_cast<RECT *>(&g_screenLeft);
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

    g_gameInfo = (dword)g_api->GetGameConfig();

    char Buffer[256];
    char frameBuffer[256];
    sprintf(Buffer, g_strResourceIniRansackIni);
    if (!RansackFileExists(Buffer))
    {
        OutputDebugStringA(g_strErrorNotFoundIniRansackIni);
        return 0;
    }

    g_ransackPath = new RansackPath(Buffer, g_emptyPathDir, reinterpret_cast<ENGINE_CONFIG *>(g_gameInfo)->language);
    g_ransackPath->ReadKey(g_strCommon, g_strPath, g_pathPrefix);
    m_cursorImage = (dword)RansackLoadImage(g_ransackPath->GetKey(g_strCommon_2, g_strCursor), g_pathPrefix);

    g_worldData = new RansackWorld;
    g_worldData->CheckAll();

    g_ransackFont = new RansackFont(g_api, g_api2d);
    g_ransackFont->m_scale = g_uiScaleY;

    void *transferMem = ::operator new(0xFA4C);
    if (transferMem)
        g_transferWindow = new (transferMem) RansackTransfer();
    else
        g_transferWindow = 0;

    void *exchangeMem = ::operator new(0x14084);
    if (exchangeMem)
        g_shipExchangeWindow = new (exchangeMem) RansackShipExchange();
    else
        g_shipExchangeWindow = 0;

    g_dialogWindow = new RansackWindow;

    g_screenSwitchPending = 1;
    g_screenWindows[1] = g_shipExchangeWindow;
    g_screenWindows[0] = g_transferWindow;
    g_activeScreen = 0xFFFFFFFF;
    g_requestedScreen = 0;

    for (int row = 0; row < 32; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            sprintf(frameBuffer, g_strFramesSTga, g_strUpLine[col], row);
            g_frameImages[row][col] = (dword)RansackLoadImage(frameBuffer, g_emptyFramePrefix);
        }
    }

    for (int decorRow = 0; decorRow < 10; ++decorRow)
    {
        for (int decorCol = 0; decorCol < 7; ++decorCol)
        {
            sprintf(frameBuffer, g_strFramesDecorSTga, g_strLeft[decorCol], decorRow);
            g_decorImages[decorRow][decorCol] = (dword)RansackLoadImage(frameBuffer, g_emptyDecorPrefix);
        }
    }

    g_shadowImage = (dword)RansackLoadImage(g_strTrans137Tga, g_pathPrefix);
    g_whiteImage = (dword)RansackLoadImage(g_strWhite137Tga, g_pathPrefix);

    g_ransackPath->ReadKey(g_strCommon_3, g_strScrollUp, Buffer);
    g_scrollUpNormal = (dword)RansackLoadImageVariant(Buffer, g_strNorTga, g_pathPrefix);
    g_scrollUpHot = (dword)RansackLoadImageVariant(Buffer, g_strHiTga, g_pathPrefix);
    g_scrollUpDown = (dword)RansackLoadImageVariant(Buffer, g_strDownTga, g_pathPrefix);
    g_ransackPath->ReadKey(g_strCommon_4, g_strScrollDown, Buffer);
    g_scrollDownNormal = (dword)RansackLoadImageVariant(Buffer, g_strNorTga_2, g_pathPrefix);
    g_scrollDownHot = (dword)RansackLoadImageVariant(Buffer, g_strHiTga_2, g_pathPrefix);
    g_scrollDownDown = (dword)RansackLoadImageVariant(Buffer, g_strDownTga_2, g_pathPrefix);

    for (int slider = 0; slider < 3; ++slider)
    {
        sprintf(Buffer, g_strScrollPolzunD, slider);
        g_sliderImages[slider] = (dword)RansackLoadImage(g_ransackPath->GetKey(g_strCommon_5, Buffer), g_pathPrefix);
    }

    g_api->SetupCursor(1, 0);
    srand(GetTickCount());
    return 1;
}

// 0x10002B70
#pragma warning(push)
#pragma warning(disable : 4715)
int __fastcall RansackSwitchScreen(int index)
{
    if (index >= 0)
    {
        int active = (int)g_activeScreen;
        g_screenSwitchPending = 1;
        g_requestedScreen = (dword)index;
        if (active >= 0)
            return static_cast<RansackWindowBase *>(g_screenWindows[g_activeScreen])->Activate();
    }
}

#pragma warning(pop)

// 0x10002BA0
dword RansackEntity::Execute(dword delta)
{
    if (!g_targetShip)
        return 0;

    if (!g_ownShip)
    {
        g_ownShip = (void *)m_ship;
        if (!g_ownShip)
            return 0;

        PLAYER *player = reinterpret_cast<PLAYER *>(g_ownShip);
        g_goldPtr = (dword)&player->m_profile.m_items[0];
        strcpy(g_strJonhGorynuch, player->m_profile.m_title);
        g_playerRankNum = (dword)player->m_profile.m_rankNum;
        g_crewCurPtr = (dword)&player->m_ship.m_crewCur;

        int shipIndex;
        int targetShipIndex;
        if (player)
        {
            shipIndex = 0;
            if (g_worldData->m_shipCount > 0)
            {
                while (1)
                {
                    if (!_strcmpi(g_worldData->m_ships[shipIndex].filename, player->m_ship.m_model))
                        break;
                    ++shipIndex;
                    if (shipIndex >= g_worldData->m_shipCount)
                    {
                        shipIndex = -1;
                        break;
                    }
                }
            }
            else
            {
                shipIndex = -1;
            }
        }
        else
        {
            shipIndex = -1;
        }
        g_ownShipIndex = (dword)shipIndex;

        if (g_targetShip)
        {
            targetShipIndex = 0;
            if (g_worldData->m_shipCount > 0)
            {
                PLAYER *target = reinterpret_cast<PLAYER *>(g_targetShip);
                while (1)
                {
                    if (!_strcmpi(g_worldData->m_ships[targetShipIndex].filename, target->m_ship.m_model))
                        break;
                    ++targetShipIndex;
                    if (targetShipIndex >= g_worldData->m_shipCount)
                    {
                        targetShipIndex = -1;
                        break;
                    }
                }
            }
            else
            {
                targetShipIndex = -1;
            }
        }
        else
        {
            targetShipIndex = -1;
        }
        g_targetShipIndex = (dword)targetShipIndex;
    }

    if (g_requestedScreen == 15)
    {
        if (g_targetShip && g_clearTargetHullOnExit)
            (reinterpret_cast<PLAYER *>(g_targetShip))->m_ship.m_hullCur = 0;
        VAPI_SEND_MESSAGE_OF(g_dispatch)(g_dispatch, 3002, 5, 0, 0);
        return 1;
    }

    if (g_screenSwitchPending)
    {
        if ((int)g_activeScreen < 0 || static_cast<RansackWindowBase *>(g_screenWindows[g_activeScreen])->m_active)
        {
            if ((int)g_activeScreen >= 0)
                g_uiManager.UiRemove(g_screenWindows[g_activeScreen]);
            g_uiManager.UiAdd(g_screenWindows[g_requestedScreen]);
            g_screenSwitchPending = 0;
            g_activeScreen = g_requestedScreen;
        }
    }

    POINT Point;
    RansackGetCursor(&Point);
    RansackBlitBackground();
    g_uiManager.UiMouseMove((int)delta);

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

// 0x10002DD0
// The reference timing read after UiUpdate is an inline rdtsc that stores EAX
// back into the view-index slot (user-approved 2026-12-26; see notes/ransack.md).
long RansackEntity::Realize(dword delta, long viewIndex)
{
    POINT Point;
    RansackGetCursor(&Point);
    if (!g_targetShip)
        return 0;
    if (g_api->GetCameraSlotByIndex(viewIndex))
        return 0;
    g_uiManager.UiUpdate();
    __asm
        {
        rdtsc
        mov viewIndex, eax
        }
    g_api2d->DrawSpriteBlend(0, (dword)-2, g_mainSurface, (RECT *)&g_screenLeft, (RECT *)&g_screenLeft, 0);
    return 1;
}

// 0x10002E50
dword RansackEntity::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    g_uiManager.UiNotify((int)pData);
    switch (head.type)
    {
        case 23:
            g_soundApi->SetMasterVolume(1.0f);
            g_api->SetupCursor(1, 0);
            g_screenSwitchPending = 1;
            g_requestedScreen = 0;
            if ((int)g_activeScreen >= 0)
                static_cast<RansackWindowBase *>(g_screenWindows[g_activeScreen])->Activate();
            (reinterpret_cast<RANSACK_TRANSFER_OVERLAY *>(g_transferWindow))->m_showFoundFlag = 1;
            break;
        case 2001:
        {
            g_targetShip = (void *)((MESSAGE_CURSOR *)pData)->payload.word.word0;
            if (!g_targetShip)
                break;

            PLAYER *target = reinterpret_cast<PLAYER *>(g_targetShip);
            target->m_state &= ~2u;
            if (g_dispatch && target->m_profile.m_isPlayer != 2)
            {
                VAPI_SEND_MESSAGE_OF(g_dispatch)(g_dispatch, 21, 5, 0, g_strLl, 2011, target);
            }
            reinterpret_cast<PLAYER *>(g_targetShip)->m_ship.m_goods[0] = 0;
            reinterpret_cast<PLAYER *>(g_targetShip)->m_ship.m_goods[1] = 0;
            reinterpret_cast<PLAYER *>(g_targetShip)->m_ship.m_goods[2] = 0;
            break;
        }
    }
    return 1;
}

// 0x10002F80 (its shared return-1 epilogue is 0x10002FA2)
dword RansackEntity::ProcessMessage(dword event, dword wParam, dword lParam)
{
    if (g_targetShip)
        g_uiManager.UiDispatch((int)event, (int)wParam, (int)lParam);
    return 1;
}
