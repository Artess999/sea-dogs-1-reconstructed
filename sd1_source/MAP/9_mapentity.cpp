// MAP entity (the exported game object) and player-state helpers.
#include <windows.h>
#include "log.h"
#include "sound_api.h"
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"
#include "message_cursor.h"

WorldData::WorldData()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

// ---------------------------------------------------------------------------
// Player state helpers (originally methods of the player object).
// ---------------------------------------------------------------------------
int MAP_PLAYER_TIME::TimeSet(float value)
{
    if (value < g_zeroFloat)
        return 0;
    rate = value;
    return 1;
}

void MAP_PLAYER_TIME::TimeUpdate(int deltaTime)
{
    if (unk_58 != 0)
    {
        if (unk_5C != 0)
            unk_5C = 0;
        if (unk_58 != 0)
        {
            bool updateState = true;
            if (savedParts != 0)
            {
                int i = 5;
                int *saved = savedParts + 5;
                int *date = dateParts + 5;
                do
                {
                    int diff = *saved - *date;
                    if (diff != 0)
                    {
                        if (diff > 0)
                            updateState = false;
                        break;
                    }
                    --i;
                    --saved;
                    --date;
                } while (i >= 0);
            }
            if (updateState)
            {
                unk_5C = 1;
                unk_58 = 0;
            }
        }
    }
    int elapsed = (int)((float)deltaTime * rate);
    unk_54 = 0;
    dateParts[0] += elapsed;
    int *parts = dateParts;
    int i = 0;
    do
    {
        unsigned int carry = (unsigned int)(*parts) / (unsigned int)divisors[i];
        if (carry == 0)
            return;
        ++i;
        if (unk_50 == i && carry > 0)
            unk_54 = 1;
        *parts = resets[i - 1];
        parts[1] += (int)carry;
        ++parts;
    } while (i < 5);
}

int MAP_PLAYER::GetGoods(const char *name)
{
    if (m_goodsNames)
    {
        int index = 0;
        for (int offset = 0; offset < 4096; offset += 32, ++index)
        {
            if (!(m_goodsNames + offset))
                return 0;
            if (!_strcmpi(name, m_goodsNames + offset))
            {
                if (index < 0 || index >= 0x80)
                    return 0;
                return m_goods[index];
            }
        }
    }
    return 0;
}

void MAP_PLAYER::PlayerUpdate(int timeValue)
{
    m_time.TimeUpdate(timeValue);
    m_state &= ~4;
    if (m_nextRank <= m_experience)
    {
        int count = m_rankNum + 1;
        m_rankNum = count;
        int i = 0;
        if (count > 0)
        {
            do
            {
                if (i == 0)
                    timeValue = 3000;
                else
                    timeValue = (int)((float)timeValue * g_repairTimeFactor);
                ++i;
            } while (i < count);
        }
        m_nextRank = timeValue;
        m_state |= 4;
    }
}

int MAP_PLAYER::GetSkill(int index)
{
    if (index == 9)
        return m_level;
    if (index < 0 || index >= 9)
        return 1;
    int result = m_stats[index];
    for (int i = 0; i < 6; ++i)
    {
        MAP_PLAYER_FLEET_SUB *sub = m_officerStats[i];
        if (sub)
            result += sub->unk_83C[index];
    }
    result -= m_level;
    if (result < 0)
        result = 0;
    return result;
}

// ---------------------------------------------------------------------------
// MAP entity.
// ---------------------------------------------------------------------------
MAP::MAP()
{
}

__declspec(dllexport) Entity *CreateEntity(char *)
{
    return new MAP;
}

MAP::~MAP()
{
    if (g_mainMapA)
    {
        g_mainMapA->~CMainMap();
        operator delete(g_mainMapA);
        g_mainMapA = 0;
    }
    MapReleaseSurfaces();
    if (g_path)
    {
        operator delete(g_path);
        g_path = 0;
    }
    if (g_font)
    {
        g_font->~MAP_FONT();
        operator delete(g_font);
        g_font = 0;
    }
}

dword MAP::Init(void *__API)
{
    int Screen[2];
    int i;
    char Buffer[256];

    g_log = (LOG *)((VAPI *)__API)->GetLog();
    try
    {
        g_api = (VAPI *)__API;
        if (!g_api)
            return 0;
        g_api2d = (API2D *)g_api->GetService((dword)g_api->GetLayerId(), 1);
        if (!g_api2d)
            return 0;
        g_soundApi = (SOUND_API *)g_api->GetService((dword)g_api->GetLayerId(), 3);
        if (!g_soundApi)
            return 0;
        g_dispatch = (VAPI_DISPATCH_OBJECT *)g_api->GetCoreInterface(0xFFFFFFFF);
        if (!g_dispatch)
            return 0;
        MapRegisterApi2D(g_api2d);
        m_ready = 1;
        g_api->SetWatcher(1, (dword)unk_04, 0);
        g_screenSurface = -1;
        g_cursorTex[0] = -1;
        g_api->GetScreenSize(Screen);
        memset(&g_screenRect, 0, sizeof(g_screenRect));
        g_screenRect.right = Screen[0];
        g_screenRect.bottom = Screen[1];
        g_screenRect2 = g_screenRect;
        g_screenSurface = MapCreateSurface(&g_screenRect);
        if (g_screenSurface >= 0)
        {
            g_uiScaleX = (float)Screen[0] * g_uiBaseScaleX;
            g_uiScaleY = (float)Screen[1] * g_uiBaseScaleY;
            MapSetCurrentSurface(g_screenSurface);
            MapSetScale(g_uiScaleX, g_uiScaleY);
            MapSetCurrentSurface(g_screenSurface);
            g_gameInfo = (MAP_GAME_INFO *)g_api->GetGameConfig();
            sprintf(Buffer, g_mapIniPath);
            if (!MapFileExists(Buffer))
            {
                OutputDebugStringA(g_mapIniNotFoundMessage);
            }
            else
            {
                g_path = new MAP_PATH(Buffer, g_emptyPath, g_gameInfo->name);
                if (g_path)
                {
                    g_path->GetKey(g_commonSectionPath, g_pathKey, ReturnedString);
                    g_cursorTex[0] = MapLoadImage(g_path->GetKey(g_commonSectionCursor, g_cursorKey), ReturnedString);
                    g_api2d->GetSpriteRect(g_cursorTex[0], &g_cursorBaseRect);
                    g_worldData.LoadAll();
                    g_font = new MAP_FONT(g_api, g_api2d);
                    g_font->m_scale = g_uiScaleY;
                    g_mainMapA = new CMainMap;
                    g_maps[0] = g_mainMapA;
                    g_prevMapIndex = -1;
                    g_mapActive = 1;
                    g_activeMapIndex = 0;
                    g_shadowTexture = MapLoadImage(g_shadowTextureFile, ReturnedString);
                    g_highlightTexture = MapLoadImage(g_highlightTextureFile, ReturnedString);
                    g_path->GetKey(g_commonSectionScrollUp, g_scrollUpKey, Buffer);
                    g_scrollUpTex[0] = MapLoadImageVariant(Buffer, g_scrollUpNormalSuffix, ReturnedString);
                    g_scrollUpTex[1] = MapLoadImageVariant(Buffer, g_scrollUpHighlightSuffix, ReturnedString);
                    g_scrollUpTex[2] = MapLoadImageVariant(Buffer, g_scrollUpPressedSuffix, ReturnedString);
                    g_path->GetKey(g_commonSectionScrollDown, g_scrollDownKey, Buffer);
                    g_scrollDownTex[0] = MapLoadImageVariant(Buffer, g_scrollDownNormalSuffix, ReturnedString);
                    g_scrollDownTex[1] = MapLoadImageVariant(Buffer, g_scrollDownHighlightSuffix, ReturnedString);
                    g_scrollDownTex[2] = MapLoadImageVariant(Buffer, g_scrollDownPressedSuffix, ReturnedString);
                    for (i = 0; i < 3; ++i)
                    {
                        sprintf(Buffer, g_scrollThumbKeyFormat, i);
                        g_scrollTexUp[i] =
                            MapLoadImage(g_path->GetKey(g_commonSectionScrollThumb, Buffer), ReturnedString);
                    }
                    memset(g_unk_10055888, 0, sizeof(g_unk_10055888));
                    for (i = 0; i < 27; ++i)
                    {
                        sprintf(Buffer, g_faceTextureFormat, i);
                        g_facesTex[i] = MapLoadImage(Buffer, g_emptyPath2);
                    }
                    for (i = 0; i < g_worldData.m_nationCount; ++i)
                    {
                        sprintf(Buffer, g_nationColorKeyFormat, g_worldData.m_nations[i].filename);
                        MapLoadImage(g_path->GetKey(g_commonSectionNationColor, Buffer), ReturnedString);
                    }
                    g_cursorOffsetX = g_cursorOffsetY = g_cursorIndex = 0;
                    return 1;
                }
            }
        }
        return 0;
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace(g_logMapInit);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_logMapInit);
        throw;
    }
}

dword MAP::Execute(dword delta)
{
    if (!g_player)
    {
        g_player = (MAP_PLAYER *)m_owner;
        if (!g_player)
            return 0;
        g_playerMonth = g_player->m_time.dateParts[4];
    }
    if (g_mapActive)
    {
        if (g_prevMapIndex < 0 || g_maps[g_prevMapIndex]->m_active)
        {
            if (g_prevMapIndex >= 0)
                g_uiManager.UiRemove(g_maps[g_prevMapIndex]);
            CMainMap *map = g_maps[g_activeMapIndex];
            g_uiManager.UiAdd(map);
            g_prevMapIndex = g_activeMapIndex;
            g_mapActive = 0;
            if (g_pendingIslandOpen)
                g_mainMapA->OpenIsland(g_islandNameBuf, 0);
        }
    }
    POINT pt;
    MapGetCursor(&pt);
    MapBlitBackground();
    g_uiManager.UiMouseMove((int)delta);
    g_lastDelta = (int)delta;
    g_frameTimeAccum += (int)delta;
    g_frameCount++;
    if (g_frameTimeAccum >= 1000)
    {
        g_fps = g_frameCount;
        g_frameTimeAccum = 0;
        g_frameCount = 0;
    }
    return 1;
}

long MAP::Realize(dword, long)
{
    POINT pt;
    MapGetCursor(&pt);
    if (g_player)
    {
        g_uiManager.UiUpdate();
        MapBlitImage(-2, g_screenSurface, 0, 0, 0);
        int x = g_cursorOffsetX + pt.x;
        int y = g_cursorOffsetY + pt.y;
        MapBlitImage(-2, g_cursorTex[g_cursorIndex], x, y, 1);
    }
    return 1;
}

dword MAP::ProcessMessage(dword msg, dword wParam, dword lParam)
{
    switch (msg)
    {
        case WM_KEYDOWN:
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
            if (g_pendingIslandOpen)
            {
                g_api->SetupCursor((dword)g_savedCursorMode, 0);
                g_pendingIslandOpen = 0;
                g_dispatch->table->Send_Message(g_dispatch, 0xBBA, 5, 0, 0);
            }
            break;
    }
    g_uiManager.UiDispatch((int)msg, (int)wParam, (int)lParam);
    return 1;
}

dword MAP::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    char *payload = (char *)&((MESSAGE_CURSOR *)pData)->payload;
    g_uiManager.UiNotify(pData);
    switch (head.type)
    {
        case 0x0E:
            payload += 4;
            if (_strcmpi(payload, g_mapMessageName) != 0)
            {
                g_pendingIslandOpen = 1;
                strcpy(g_islandNameBuf, payload);
            }
            break;
        case 0x17:
        {
            int prevIndex = g_prevMapIndex;
            g_player = 0;
            if (prevIndex >= 0)
            {
                g_activeMapIndex = prevIndex;
                CMainMap *map = g_maps[prevIndex];
                g_mapActive = 1;
                map->Stop();
            }
            break;
        }
    }
    return 1;
}
