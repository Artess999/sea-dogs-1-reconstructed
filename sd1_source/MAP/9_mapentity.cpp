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
    VAPI *mapApi = (VAPI *)__API;
    char buffer[256];
    int screen[2];

    g_log = (LOG *)mapApi->GetLog();
    if (!mapApi)
        return 0;
    g_api = mapApi;
    try
    {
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
        g_savedCursorMode = -1;
        g_api->GetScreenSize(screen);
        g_screenRect.left = 0;
        g_screenRect.top = 0;
        g_screenRect.right = screen[0];
        g_screenRect.bottom = screen[1];
        g_screenRect2.left = 0;
        g_screenRect2.top = 0;
        g_screenRect2.right = screen[0];
        g_screenRect2.bottom = screen[1];
        g_screenSurface = MapCreateSurface(&g_screenRect);
        if (g_screenSurface >= 0)
        {
            g_uiScaleX = (float)screen[0] * g_uiBaseScaleX;
            g_uiScaleY = (float)screen[1] * g_uiBaseScaleY;
            MapSetCurrentSurface(g_screenSurface);
            MapSetScale(g_uiScaleX, g_uiScaleY);
            MapSetCurrentSurface(g_screenSurface);
            g_gameInfo = (MAP_GAME_INFO *)g_api->GetGameConfig();
            sprintf(buffer, g_mapIniPath);
            if (!MapFileExists(buffer))
            {
                OutputDebugStringA(g_mapIniNotFoundMessage);
            }
            else
            {
                MAP_PATH *path = new MAP_PATH(buffer, g_emptyPath, g_gameInfo->name);
                g_path = path;
                if (g_path)
                {
                    g_path->GetKey(g_commonSectionPath, g_pathKey, ReturnedString);
                    const char *cursorName = g_path->GetKey(g_commonSectionCursor, g_cursorKey);
                    g_cursorTex[0] = MapLoadImage(cursorName, ReturnedString);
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
                    g_path->GetKey(g_commonSectionScrollUp, g_scrollUpKey, buffer);
                    g_scrollUpTex[0] = MapLoadImageVariant(buffer, g_scrollUpNormalSuffix, ReturnedString);
                    g_scrollUpTex[1] = MapLoadImageVariant(buffer, g_scrollUpHighlightSuffix, ReturnedString);
                    g_scrollUpTex[2] = MapLoadImageVariant(buffer, g_scrollUpPressedSuffix, ReturnedString);
                    g_path->GetKey(g_commonSectionScrollDown, g_scrollDownKey, buffer);
                    g_scrollDownTex[0] = MapLoadImageVariant(buffer, g_scrollDownNormalSuffix, ReturnedString);
                    g_scrollDownTex[1] = MapLoadImageVariant(buffer, g_scrollDownHighlightSuffix, ReturnedString);
                    g_scrollDownTex[2] = MapLoadImageVariant(buffer, g_scrollDownPressedSuffix, ReturnedString);
                    for (int scrollIndex = 0; scrollIndex < 3; ++scrollIndex)
                    {
                        sprintf(buffer, g_scrollThumbKeyFormat, scrollIndex);
                        const char *key = g_path->GetKey(g_commonSectionScrollThumb, buffer);
                        g_scrollTexUp[scrollIndex] = MapLoadImage(key, ReturnedString);
                    }
                    memset(g_unk_10055888, 0, sizeof(g_unk_10055888));
                    for (int faceIndex = 0; faceIndex < 27; ++faceIndex)
                    {
                        sprintf(buffer, g_faceTextureFormat, faceIndex);
                        g_facesTex[faceIndex] = MapLoadImage(buffer, g_emptyPath2);
                    }
                    for (int nationIndex = 0; nationIndex < g_worldData.m_nationCount; ++nationIndex)
                    {
                        sprintf(buffer, g_nationColorKeyFormat, g_worldData.m_nations[nationIndex].filename);
                        const char *key = g_path->GetKey(g_commonSectionNationColor, buffer);
                        MapLoadImage(key, ReturnedString);
                    }
                    g_cursorOffsetX = 0;
                    g_cursorOffsetY = 0;
                    g_cursorIndex = 0;
                    return 1;
                }
            }
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logMapInit);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logMapInit);
        throw;
    }
    return 0;
}

dword MAP::Execute(dword delta)
{
    if (!g_player)
    {
        g_player = (MAP_PLAYER *)m_owner;
        if (!g_player)
            return 1;
        g_playerMonth = g_player->m_time.dateParts[4];
    }
    if (g_mapActive)
    {
        if (g_prevMapIndex >= 0)
        {
            CMainMap *oldMap = g_maps[g_prevMapIndex];
            if (oldMap && oldMap->m_active)
                g_uiManager.UiRemove(oldMap);
        }
        CMainMap *map = g_maps[g_activeMapIndex];
        g_uiManager.UiAdd(map);
        g_prevMapIndex = g_activeMapIndex;
        g_mapActive = 0;
        if (g_pendingIslandOpen)
            g_mainMapA->OpenIsland(g_islandNameBuf, 0);
    }
    POINT pt;
    MapGetCursor(&pt);
    MapBlitBackground();
    g_uiManager.UiMouseMove((int)delta);
    g_lastDelta = (int)delta;
    int elapsedMs = g_frameTimeAccum + (int)delta;
    int frameCount = g_frameCount + 1;
    g_frameTimeAccum = elapsedMs;
    g_frameCount = frameCount;
    if (elapsedMs >= 1000)
    {
        g_fps = frameCount;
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
    dword type = ((MESSAGE_CURSOR *)pData)->head.type;
    g_uiManager.UiNotify(pData);
    if (type == 0x0E)
    {
        char *name = (char *)&((MESSAGE_CURSOR *)pData)->payload.word.word1;
        if (_strcmpi(name, g_mapMessageName) != 0)
        {
            g_pendingIslandOpen = 1;
            strcpy(g_islandNameBuf, name);
        }
    }
    else if (type == 0x17)
    {
        g_player = 0;
        if (g_prevMapIndex >= 0)
        {
            g_activeMapIndex = g_prevMapIndex;
            g_maps[g_activeMapIndex]->Stop();
            g_mapActive = 1;
        }
    }
    return 1;
}
