#include "engine_config.h"
#include <windows.h>
#include "log.h"
#include "api2d.h"
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS.h"
#include "s_chest.h"
#include "s_goods.h"
#include "s_ship.h"
#include "s_stuff.h"
#include "message_cursor.h"

// 0x10004AB0
void __fastcall STATUS_SwitchScreen(int screen)
{
    if (screen < 0)
        return;
    g_screenChanged = 1;
    g_currentScreen = screen;
    if (g_prevScreen >= 0)
        g_screens[g_prevScreen]->Stop();
}

// 0x10004360
__declspec(dllexport) Entity *CreateEntity(char *)
{
    return new STATUS;
}

// 0x100043D0
STATUS::~STATUS()
{
    ReleaseSurfaces();
    delete g_path;
    delete g_uiFont;
    delete g_stuff;
    delete g_chest;
    delete g_ship;
    delete g_goods;
    delete g_logBook;
    delete g_data;
}

// 0x10004500
BOOL STATUS::Init(void *__api)
{
    VAPI *api = (VAPI *)__api;
    g_log = (LOG *)api->GetLog();
    DeleteFileA("status.err");
    try
    {
        g_api = api;
        if (!api)
            return 0;

        g_dispatch = (VAPI_DISPATCH_OBJECT *)g_api->GetCoreInterface(-1);
        if (!g_dispatch)
            return 0;

        g_api2d = (API2D *)g_api->GetService(g_api->GetLayerId(), 1);
        if (!g_api2d)
            return 0;

        RegisterApi2D(g_api2d);
        g_api->SetWatcher(1, m_id, 0);
        m_flags = 1;
        g_mainSurface = -1;
        m_cursorImage = -1;

        struct
        {
            int width;
            int height;
        } size;

        g_api->GetScreenSize(&size);
        memset(&g_screenRect, 0, sizeof(g_screenRect));
        g_screenRect.right = size.width;
        g_screenRect.bottom = size.height;

        g_mainSurface = (int)CreateSurface(&g_screenRect);
        if (g_mainSurface < 0)
            return 0;

        g_scaleXBase = (float)size.width * g_scaleXBaseFactor;
        g_scaleYBase = (float)size.height * g_scaleYBaseFactor;
        SetCurrentSurface((dword)g_mainSurface);
        SetRenderScale(g_scaleXBase, g_scaleYBase);
        SetCurrentSurface((dword)g_mainSurface);

        g_localeInfo = (ENGINE_CONFIG *)g_api->GetGameConfig();
        const char *lang = g_localeInfo ? g_localeInfo->language : "ENGLISH";
        strcpy(g_languageName, lang);

        char buffer[256];
        sprintf(buffer, "RESOURCE\\INI\\status.ini");
        if (!STATUS_FileExists(buffer))
        {
            OutputDebugStringA("ERROR: Not found INI\\status.ini\n");
            return 0;
        }

        g_path = new LOCALIZED_PATH(buffer, g_emptyPathDir, g_localeInfo ? g_localeInfo->language : "ENGLISH");
        g_path->GetKey("Common", "PATH", g_texturePath);
        const char *cursor = g_path->GetString("Common", "cursor");
        m_cursorImage = LoadCachedImage(cursor, g_texturePath);

        g_data = new WORLD_DATA();
        g_data->CheckAll();

        g_uiFont = new FONT(g_api, g_api2d);
        g_uiFont->m_scale = g_scaleYBase;

        g_stuff = new CSStuff();
        g_goods = new CSGoods();
        g_ship = new CSShip();
        g_chest = new CSChest();
        g_logBook = new CLogBook();

        g_screens[0] = g_stuff;
        g_screens[1] = g_goods;
        g_screens[2] = g_ship;
        g_screens[3] = g_chest;
        g_screens[4] = g_logBook;
        g_prevScreen = -1;
        g_screenChanged = 1;
        g_currentScreen = 0;

        g_textureTrans = LoadCachedImage("trans_137.tga", g_texturePath);
        g_textureWhite = LoadCachedImage("white_137.tga", g_texturePath);

        memset(g_unk_25D68, 0, sizeof(g_unk_25D68));
        STATUS_LoadGoods();
        g_api->SetupCursor(1, 0);
        srand(GetTickCount());
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace("BOOL STATUS::Init(void * __api)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("BOOL STATUS::Init(void * __api)");
        throw;
    }
}

// 0x10004AE0 (slot 3: Execute/Realize in the reference source)
long STATUS::Execute(dword DeltaTime)
{
    try
    {
        if (!g_player)
        {
            int i;
            STATUS_TAVERN_LIST *list;
            PLAYER *player;
            try
            {
                g_player = (PLAYER *)g_dispatch->table->Send_Message(g_dispatch, 0xBC5, 5, 0, 0);
                if (!g_player)
                    return 0;

                g_partyPlayer = g_player;
                g_fontScale = 0;
                g_faceImage = LoadCachedImage("ourface.tga", "FACES\\");
                g_playerGoldPtr = &g_player->m_profile.m_items[0];
                strcpy(g_playerTitle, g_player->m_profile.m_title);
                player = g_player;
                g_playerRankNumPtr = &player->m_profile.m_rankNum;
                g_playerCrewPtr = &player->m_ship.m_crewCur;

                {
                    if (player)
                    {
                        for (i = 0; i < g_data->m_shipCount; ++i)
                        {
                            if (!_strcmpi(g_data->m_ships[i].m_filename, player->m_ship.m_model))
                                goto found_ship;
                        }
                        i = -1;
                    }
                    else
                        i = -1;
                }
found_ship:
                g_partyShipIndex = i;
                i = 0;

                list = (STATUS_TAVERN_LIST *)g_player->m_pWorldTable;
            }
            catch (int errorCode)
            {
                g_log->AppendTrace((void *)errorCode);
                g_log->AppendTrace("Status - Get player");
                throw 0;
            }
            catch (...)
            {
                g_log->AppendTrace("Status - Get player");
                throw;
            }

            try
            {
                if (list)
                {
                    for (; i < list->m_count; ++i)
                    {
                        if (!_strcmpi(g_player->m_profile.m_location.m_name, list->m_entries[i].m_name))
                        {
                            int islandIndex = g_data->FindIsland(g_player->m_profile.m_location.m_name);
                            if (islandIndex < 0)
                                break;
                            g_tavernInfo = &list->m_entries[i];

                            int day = (int)g_player->m_date.m_day;
                            int month = (int)g_player->m_date.m_month;
                            int year = (int)g_player->m_date.m_year;
                            if (!g_tavernInfo->m_year)
                            {
                                g_tavernInfo->m_year = year;
                                g_tavernInfo->m_month = month - 1;
                                g_tavernInfo->m_day = day;
                            }
                            int days = (month - g_tavernInfo->m_month) * 31 + (year - g_tavernInfo->m_year) * 367
                                       - g_tavernInfo->m_day + day;
                            for (int dayIndex = 0; dayIndex < days; ++dayIndex)
                            {
                                g_tavernInfo->m_crewAvailable +=
                                    rand() % (g_data->m_islands[islandIndex].m_type[0] + 1);
                                g_tavernInfo->m_crewAvailable -=
                                    rand() % (g_data->m_islands[islandIndex].m_type[1] + 1);
                                if (g_tavernInfo->m_crewAvailable < 0)
                                    g_tavernInfo->m_crewAvailable = 0;
                                if (rand() % 14 == 7)
                                {
                                    g_tavernInfo->m_crewAvailable =
                                        g_tavernInfo->m_crewAvailable - rand() % (g_tavernInfo->m_crewAvailable + 1);
                                }
                                if (g_tavernInfo->m_crewAvailable < 0)
                                    g_tavernInfo->m_crewAvailable = 0;
                                if (g_tavernInfo->m_crewAvailable > 800)
                                    g_tavernInfo->m_crewAvailable = 800 - rand() % 200;
                            }
                            g_tavernInfo->m_year = year;
                            g_tavernInfo->m_day = day;
                            g_tavernInfo->m_month = month;
                            break;
                        }
                    }
                }
                if (g_tavernInfo && g_tavernInfo->m_crewAvailable < 0)
                    g_tavernInfo->m_crewAvailable = 0;
            }
            catch (int errorCode)
            {
                g_log->AppendTrace((void *)errorCode);
                g_log->AppendTrace("Status - Get island info");
                throw 0;
            }
            catch (...)
            {
                g_log->AppendTrace("Status - Get island info");
                throw;
            }

            try
            {
                g_party[0] = g_player;
                g_partyCount = 1;
                g_partyIndex = 0;
                for (int i = 1; i < 8; ++i)
                {
                    PLAYER *child = g_player->m_children[i];
                    if (!child)
                        continue;
                    if (!strlen(child->m_ship.m_model))
                        continue;
                    g_party[g_partyCount++] = child;
                }
            }
            catch (...)
            {
            }
        }

        if (g_currentScreen == 0x0A)
        {
            g_dispatch->table->Send_Message(g_dispatch, 0xBBA, 5, 0, 0);
            return 1;
        }

        if (g_screenChanged)
        {
            int prev = g_prevScreen;
            bool doSwitch = true;
            if (prev >= 0)
            {
                UI_PANEL *oldPanel = g_screens[prev];
                if (!oldPanel->m_stopRequested)
                    doSwitch = false;
                else
                    g_ui.Remove(oldPanel);
            }
            if (doSwitch)
            {
                g_ui.Add(g_screens[g_currentScreen]);
                g_screenChanged = 0;
                g_prevScreen = g_currentScreen;
            }
        }

        POINT pt;
        GetCursorPoint(&pt);
        g_ui.Execute(DeltaTime);
        g_screenFlag = (int)DeltaTime;
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace("STATUS::Execute(DWORD DeltaTime)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("STATUS::Execute(DWORD DeltaTime)");
        throw;
    }
}

// 0x10005000 (slot 4: Realize in the reference source)
long STATUS::Realize(dword DeltaTime, long viewport_index)
{
    try
    {
        POINT pt;
        GetCursorPoint(&pt);
        if (g_api->GetCameraSlotByIndex(viewport_index))
            return 0;
        g_ui.Realize();
        g_api2d->DrawSpriteBlend(0, 0xFFFFFFFE, (dword)g_mainSurface, &g_screenRect, &g_screenRect, 0);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace("STATUS::Realize(DWORD DeltaTime,long viewport_index)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("STATUS::Realize(DWORD DeltaTime,long viewport_index)");
        throw;
    }
}

// 0x100050F0 (slot 6: ProcessMessage(LPBYTE pMData))
long STATUS::ProcessMessage(LPBYTE pMData)
{
    try
    {
        if (!pMData)
            return 0;
        MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pMData)->head;
        g_ui.Broadcast((dword)pMData);
        if (head.type == 0x17)
        {
            int prev = g_prevScreen;
            g_player = 0;
            if (prev >= 0)
            {
                g_currentScreen = prev;
                g_screenChanged = 1;
                UI_PANEL *panel = g_screens[prev];
                panel->Stop();
            }
            g_api->SetupCursor(1, 0);
        }
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace("STATUS::ProcessMessage(LPBYTE pMData)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("STATUS::ProcessMessage(LPBYTE pMData)");
        throw;
    }
}

// 0x10005200 (slot 5: ProcessMessage(DWORD,DWORD,DWORD))
long STATUS::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        g_ui.Dispatch(iMsg, wParam, lParam);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace("STATUS::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("STATUS::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }
}
