#include <windows.h>
#include "sound_api.h"
#include "api2d.h"
#include <stdio.h>
#include <string.h>
#include "TOWN.h"
#include "trade.h"
#include "shipyard.h"
#include "message_cursor.h"

class TOWN : public Entity
{
public:
    virtual ~TOWN();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword delta, long key);
    virtual dword ProcessMessage(dword event, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE pData);

    dword m_id;           // +0x04
    dword unk_08;         // +0x08
    dword m_flags;        // +0x0C
    byte pad_010[0x40];   // +0x10 .. +0x4F
    void *m_ship;         // +0x50
    byte pad_054[0x30];   // +0x54 .. +0x83
    dword m_cursorImage;  // +0x84
};

__declspec(dllexport) Entity *__cdecl CreateEntity(char *)
{
    return new TOWN;
}

TOWN::~TOWN()
{
    TWN_ReleaseSurfaces();
    if (g_townPath)
        delete g_townPath;
    if (g_townFont)
        delete g_townFont;
    if (g_dialogWindow)
        delete static_cast<TWN_WINDOW *>(g_dialogWindow);
    if (g_tradeWindow)
        delete static_cast<TWN_TRADE *>(g_tradeWindow);
    if (g_shipyardWindow)
        delete static_cast<TWN_SHIPYARD *>(g_shipyardWindow);
    if (g_worldData)
        delete static_cast<TWN_DATA *>(g_worldData);
}

void __fastcall TWN_NoopCallback(void *)
{
}

dword TOWN::Init(void *apiArg)
{
    g_api = reinterpret_cast<VAPI *>(apiArg);
    if (!apiArg)
        return 0;

    g_api2d = reinterpret_cast<API2D *>(g_api->GetService(g_api->GetLayerId(), 1));
    if (!g_api2d)
        return 0;

    g_soundApi = reinterpret_cast<SOUND_API *>(g_api->GetService(g_api->GetLayerId(), 3));
    if (!g_soundApi)
        return 0;

    g_dispatch = reinterpret_cast<VAPI_DISPATCH_OBJECT *>(g_api->GetCoreInterface(0xFFFFFFFF));
    if (!g_dispatch)
        return 0;

    TWN_RegisterApi2D(g_api2d);
    g_api->SetWatcher(1, m_id, 0);
    m_flags = 1;
    g_mainSurface = 0xFFFFFFFF;
    m_cursorImage = 0xFFFFFFFF;

    int screen[2];
    g_api->GetScreenSize(screen);
    RECT *screenRect = reinterpret_cast<RECT *>(&g_screenLeft);
    memset(screenRect, 0, sizeof(RECT));
    screenRect->right = screen[0];
    screenRect->bottom = screen[1];

    dword surface = (dword)TWN_CreateSurface(screenRect);
    g_mainSurface = surface;
    if ((int)surface < 0)
        return 0;

    g_uiScaleX = (float)screen[0] * 0.00125f;
    g_uiScaleY = (float)screen[1] * 0.0016666667f;
    TWN_SetCurrentSurface(surface);
    TWN_SetScale(g_uiScaleX, g_uiScaleY);
    TWN_SetCurrentSurface(g_mainSurface);

    g_gameInfo = reinterpret_cast<dword>(g_api->GetGameConfig());

    char Buffer[256];
    char framePath[256];
    sprintf(Buffer, g_strResourceIniTownIni);
    if (!TWN_FileExists(Buffer))
    {
        OutputDebugStringA(g_strErrorNotFoundIniTownIni);
        return 0;
    }

    g_townPath = new TWN_PATH(Buffer, g_emptyPathDir, reinterpret_cast<TOWN_GAME_INFO *>(g_gameInfo)->m_name);
    g_townPath->ReadKey(g_strCommon_5, g_strPath, g_pathPrefix);
    m_cursorImage = (dword)TWN_LoadImage(g_townPath->GetKey(g_strCommon_6, g_strCursor), g_pathPrefix);

    g_worldData = new TWN_DATA;
    g_worldData->CheckAll();

    g_townFont = new TWN_FONT(g_api, g_api2d);
    g_townFont->m_scale = g_uiScaleY;

    g_tradeWindow = new TWN_TRADE;
    g_shipyardWindow = new TWN_SHIPYARD;
    g_dialogWindow = new TWN_WINDOW;

    g_activeScreen = 0xFFFFFFFF;
    g_screenSwitchPending = 1;
    g_requestedScreen = 1;
    g_screenWindows[1] = static_cast<TWN_TRADE *>(g_tradeWindow);
    g_screenWindows[2] = static_cast<TWN_SHIPYARD *>(g_shipyardWindow);

    for (int row = 0; row < 32; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            sprintf(framePath, g_strFramesSDTga, g_frameLineNames[col], row);
            g_frameImages[row][col] = (dword)TWN_LoadImage(framePath, g_emptyFramePrefix);
        }
    }
    for (int decorRow = 0; decorRow < 10; ++decorRow)
    {
        for (int decorCol = 0; decorCol < 7; ++decorCol)
        {
            sprintf(framePath, g_strFramesDecorSDTga, g_strDecorNames[decorCol], decorRow);
            g_decorImages[decorRow][decorCol] = (dword)TWN_LoadImage(framePath, g_emptyDecorPrefix);
        }
    }

    g_transparentOverlay = (dword)TWN_LoadImage(g_strTrans137Tga, g_pathPrefix);
    g_whiteOverlayImage = (dword)TWN_LoadImage(g_strWhite137Tga, g_pathPrefix);

    g_townPath->ReadKey(g_strCommon_7, g_strScrollUp, Buffer);
    g_scrollUpNormal = (dword)TWN_LoadImageVariant(Buffer, g_strNorTga, g_pathPrefix);
    g_scrollUpHot = (dword)TWN_LoadImageVariant(Buffer, g_strHiTga, g_pathPrefix);
    g_scrollUpDown = (dword)TWN_LoadImageVariant(Buffer, g_strDownTga, g_pathPrefix);

    g_townPath->ReadKey(g_strCommon_8, g_strScrollDown, Buffer);
    g_scrollDownNormal = (dword)TWN_LoadImageVariant(Buffer, g_strNorTga_2, g_pathPrefix);
    g_scrollDownHot = (dword)TWN_LoadImageVariant(Buffer, g_strHiTga_2, g_pathPrefix);
    g_scrollDownDown = (dword)TWN_LoadImageVariant(Buffer, g_strDownTga_2, g_pathPrefix);

    for (int i = 0; i < 3; ++i)
    {
        sprintf(Buffer, g_strScrollPolzunD, i);
        g_sliderImages[i] = (dword)TWN_LoadImage(g_townPath->GetKey(g_strCommon_9, Buffer), g_pathPrefix);
    }

    g_api->SetupCursor(1, 0);
    DWORD tick = GetTickCount();
    srand((unsigned)tick);
    g_soundApi->SetMasterVolume(1.0f);
    return 1;
}

dword TOWN::Execute(dword delta)
{
    if (!g_playerShip)
    {
        g_playerShip = reinterpret_cast<TWN_GAME_SHIP *>(m_ship);
        if (!g_playerShip)
            return 0;

        g_selectedShip = g_playerShip;
        g_unk_1F550 = 0;

        int modifierValue = g_playerShip->m_reputationScore;
        int roundedValue = (modifierValue < 0) ? modifierValue - 5 : modifierValue + 5;
        int roundedModifier = 10 * (roundedValue / 10);
        g_priceModifier = roundedModifier;
        if (roundedModifier < -30)
            g_priceModifier = (dword)-30;
        else if (roundedModifier > 30)
            g_priceModifier = 30;

        g_tradeSkillBonus = (dword)(5 * g_playerShip->GetSkill(2u));
        if ((int)g_tradeSkillBonus > 95)
            g_tradeSkillBonus = 95;

        TWN_REGION_TABLE *regions = g_playerShip->regions;
        if (regions)
        {
            for (int index = 0; index < regions->count; ++index)
            {
                if (_strcmpi(g_playerShip->islandName, regions->entries[index].name))
                    continue;
                TWN_REGION_ENTRY *entry = &regions->entries[index];
                g_regionEntry = (dword)entry;
                dword day = g_playerShip->m_day;
                dword month = g_playerShip->m_month;
                dword year = g_playerShip->m_year;
                if (!entry->m_lastYear)
                {
                    entry->m_lastYear = year;
                    entry->m_lastMonth = month - 1;
                    entry->m_lastDay = day;
                }
                TWN_TRADE *trade = static_cast<TWN_TRADE *>(g_tradeWindow);
                trade->GenerateGoods((int)(day + 367 * (year - entry->m_lastYear) + 31 * (month - entry->m_lastMonth)
                                           - entry->m_lastDay),
                                     (int)entry->m_lastYear, (int)entry->m_lastMonth, (int)entry->m_lastDay);
                entry = reinterpret_cast<TWN_REGION_ENTRY *>(g_regionEntry);
                entry->m_lastYear = year;
                entry->m_lastDay = day;
                entry->m_lastMonth = month;
                break;
            }
        }

        g_faceImage = (dword)TWN_LoadImage(g_strFace0Tga, g_strFaces);
        g_goldPtr = reinterpret_cast<dword>(&g_playerShip->items[0]);
        strcpy(g_strJonhGorynuch, g_playerShip->title);
        g_shipRankNumPtr = &g_playerShip->m_rankNum;
        g_crewCurPtr = &g_playerShip->crewCur;

        int shipIndex;
        if (g_playerShip)
        {
            for (shipIndex = 0; shipIndex < g_worldData->m_shipCount; ++shipIndex)
            {
                if (!_strcmpi(g_worldData->m_ships[shipIndex].filename, g_playerShip->filename))
                    break;
            }
            if (shipIndex == g_worldData->m_shipCount)
                shipIndex = -1;
        }
        else
        {
            shipIndex = -1;
        }
        g_shipIndex = shipIndex;
        g_fleetShips[0] = g_playerShip;
        g_fleetCount = 1;
        int count = 1;
        for (int i = 0; i < 7; ++i)
        {
            TWN_GAME_SHIP *other = g_playerShip->fleet[i];
            if (other && strlen(other->filename))
            {
                g_fleetShips[count++] = other;
            }
        }
        g_fleetCount = count;
    }

    if (g_screenSwitchPending)
    {
        if ((int)g_activeScreen < 0 || g_screenWindows[g_activeScreen]->m_active)
        {
            if ((int)g_activeScreen >= 0)
                g_uiManager.UiRemove(g_screenWindows[g_activeScreen]);
            g_uiManager.UiAdd(g_screenWindows[g_requestedScreen]);
            g_screenSwitchPending = 0;
            g_activeScreen = g_requestedScreen;
        }
    }

    POINT Point;
    TWN_GetCursor(&Point);
    TWN_BlitBackground();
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

// The reference timing read after UiUpdate is an inline rdtsc that stores EAX
// back into the key slot (user-approved 2026-12-26; see notes/town.md).
long TOWN::Realize(dword, long key)
{
    POINT Point;
    TWN_GetCursor(&Point);
    if (!g_playerShip)
        return 0;
    if (g_api->GetCameraSlotByIndex(key))
        return 0;
    g_uiManager.UiUpdate();
    __asm
        {
        rdtsc
        mov key, eax
        }
    g_api2d->DrawSpriteBlend(0, (dword)-2, g_mainSurface, reinterpret_cast<RECT *>(&g_screenLeft),
                             reinterpret_cast<RECT *>(&g_screenLeft), 0);
    return 1;
}

dword TOWN::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    char *message = reinterpret_cast<char *>(&((MESSAGE_CURSOR *)pData)->payload.word.word0);
    g_uiManager.UiNotify((int)pData);
    switch ((int)head.type)
    {
        case 14:
        {
            message = ((MESSAGE_PAYLOAD_STRING *)message)->text;
            g_unk_1F550 = 0;
            g_selectedShip = g_playerShip;
            if (!_strcmpi(message, g_strTrade))
            {
                g_screenSwitchPending = 1;
                g_requestedScreen = 1;
                if ((int)g_activeScreen >= 0)
                    g_screenWindows[g_activeScreen]->Activate();
            }
            else if (!_strcmpi(message, g_strShipyard))
            {
                g_screenSwitchPending = 1;
                g_requestedScreen = 2;
                if ((int)g_activeScreen >= 0)
                    g_screenWindows[g_activeScreen]->Activate();
            }
            break;
        }
        case 23:
            g_soundApi->SetMasterVolume(1.0f);
            g_playerShip = 0;
            if ((int)g_activeScreen >= 0)
            {
                if (g_activeScreen == 15)
                {
                    VAPI_SEND_MESSAGE_OF(g_dispatch)(g_dispatch, 3002, 5, 0, 0);
                }
                else
                {
                    g_requestedScreen = g_activeScreen;
                    TWN_WINDOW_BASE *window = g_screenWindows[g_activeScreen];
                    g_screenSwitchPending = 1;
                    window->Activate();
                }
            }
            g_api->SetupCursor(1, 0);
            break;
    }
    return 1;
}

dword TOWN::ProcessMessage(dword event, dword wParam, dword lParam)
{
    g_uiManager.UiDispatch((int)event, (int)wParam, (int)lParam);
    return 1;
}

int __fastcall TWN_SwitchScreen(int index)
{
    if (index >= 0)
    {
        if (index == 15)
        {
            return (int)VAPI_SEND_MESSAGE_OF(g_dispatch)(g_dispatch, 3002, 5, 0, 0);
        }
        g_screenSwitchPending = 1;
        g_requestedScreen = (dword)index;
        if ((int)g_activeScreen >= 0)
            return g_screenWindows[g_activeScreen]->Activate();
    }
}
