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

WORLD_DATA::WORLD_DATA()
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
static __inline dword *PlayerDateParts(MAP_PLAYER_TIME *time)
{
    return &time->m_milliseconds;
}

int MAP_PLAYER_TIME::TimeSet(float value)
{
    if (value < g_zeroFloat)
        return 0;
    m_rate = value;
    return 1;
}

void MAP_PLAYER_TIME::TimeUpdate(int deltaTime)
{
    if (m_waitForSavedDate)
    {
        if (m_timeTail.m_savedDateReached)
            m_timeTail.m_savedDateReached = 0;
    }
    if (m_waitForSavedDate)
    {
        bool updateState = true;
        int *savedBase = m_timeTail.m_savedParts;
        if (savedBase != 0)
        {
            int i = 5;
            int *saved = &savedBase[5];
            while (i >= 0)
            {
                int diff = *saved - PlayerDateParts(this)[i];
                if (diff)
                {
                    if (diff > 0)
                        updateState = false;
                    break;
                }
                --i;
                --saved;
            }
        }
        if (updateState)
        {
            m_timeTail.m_savedDateReached = 1;
            m_waitForSavedDate = 0;
        }
    }
    int elapsed = (int)((float)deltaTime * m_rate);
    PlayerDateParts(this)[0] += elapsed;
    m_rolloverFlag = 0;
    int i = 0;
    while (i < 5)
    {
        unsigned int carry = (unsigned int)PlayerDateParts(this)[i] / (unsigned int)m_divisors[i];
        if (carry == 0)
            return;
        if (m_watchUnit == i + 1 && carry > 0)
            m_rolloverFlag = 1;
        PlayerDateParts(this)[i] = m_resets[i];
        PlayerDateParts(this)[i + 1] += (int)carry;
        ++i;
    }
}

int PLAYER::GetGoods(const char *name)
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
                return m_ship.m_goods[index];
            }
        }
    }
    return 0;
}

void PLAYER::PlayerUpdate(int timeValue)
{
    ((MAP_PLAYER_TIME *)&m_date)->TimeUpdate(timeValue);
    m_state &= ~4;
    if (m_profile.m_experience >= m_nextRank)
    {
        int count = ++m_profile.m_rankNum;
        int delay;
        for (int i = 0; i < count; ++i)
        {
            if (i == 0)
                delay = 3000;
            else
                delay = (int)((float)delay * g_repairTimeFactor);
        }
        m_nextRank = delay;
        m_state |= 4;
    }
}

int PLAYER::GetSkill(int index)
{
    if (index == 9)
        return m_block.m_level;
    if (index < 0 || index >= 9)
        return 1;
    int result = m_block.m_stats[index];
    for (int i = 0; i < 6; ++i)
    {
        PLAYER *sub = m_slots[i];
        if (sub)
            result += sub->m_block.m_stats[index];
    }
    result -= m_block.m_level;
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
        delete g_mainMapA;
    MapReleaseSurfaces();
    if (g_path)
        delete g_path;
    if (g_font)
        delete g_font;
}

BOOL MAP::Init(void *__API)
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
        g_dispatch = (VAPI_DISPATCH_OBJECT *)g_api->GetCoreInterface(-1);
        if (!g_dispatch)
            return 0;
        MapRegisterApi2D(g_api2d);
        m_flags = 1;
        g_api->SetWatcher(1, (dword)m_id, 0);
        g_screenSurface = -1;
        g_cursorTex[0] = INVALID_TEXTURE;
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
            g_gameInfo = (ENGINE_CONFIG *)g_api->GetGameConfig();
            sprintf(Buffer, g_mapIniPath);
            if (!MapFileExists(Buffer))
            {
                OutputDebugStringA(g_mapIniNotFoundMessage);
            }
            else
            {
                g_path = new LOCALIZED_PATH(Buffer, g_emptyPath, g_gameInfo->language);
                if (g_path)
                {
                    g_path->GetKey(g_commonSectionPath, g_pathKey, ReturnedString);
                    g_cursorTex[0] = MapLoadImage(g_path->GetKey(g_commonSectionCursor, g_cursorKey), ReturnedString);
                    g_api2d->GetSpriteRect(g_cursorTex[0], &g_cursorBaseRect);
                    g_worldData.LoadAll();
                    g_font = new FONT(g_api, g_api2d);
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
                        sprintf(Buffer, g_nationColorKeyFormat, g_worldData.m_nations[i].m_filename);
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

long MAP::Execute(dword delta)
{
    if (!g_player)
    {
        g_player = (PLAYER *)m_owner;
        if (!g_player)
            return 0;
        g_playerMonth = ((MAP_PLAYER_TIME *)&g_player->m_date)->m_month;
    }
    if (g_mapActive)
    {
        if (g_prevMapIndex < 0 || g_maps[g_prevMapIndex]->m_stopRequested)
        {
            if (g_prevMapIndex >= 0)
                g_uiManager.Remove(g_maps[g_prevMapIndex]);
            CMainMap *map = g_maps[g_activeMapIndex];
            g_uiManager.Add(map);
            g_prevMapIndex = g_activeMapIndex;
            g_mapActive = 0;
            if (g_pendingIslandOpen)
                g_mainMapA->OpenIsland(g_islandNameBuf, 0);
        }
    }
    POINT pt;
    MapGetCursor(&pt);
    MapBlitBackground();
    g_uiManager.MouseMove((int)delta);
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
        g_uiManager.Update();
        MapBlitImage(-2, g_screenSurface, 0, 0, 0);
        int x = g_cursorOffsetX + pt.x;
        int y = g_cursorOffsetY + pt.y;
        MapBlitImage(-2, g_cursorTex[g_cursorIndex], x, y, 1);
    }
    return 1;
}

long MAP::ProcessMessage(dword msg, dword wParam, dword lParam)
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
    g_uiManager.Dispatch((int)msg, (int)wParam, (int)lParam);
    return 1;
}

long MAP::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    char *payload = (char *)&((MESSAGE_CURSOR *)pData)->payload;
    g_uiManager.Notify(pData);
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
