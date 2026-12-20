// MAP entity (the exported game object) and player-state helpers.
#include <windows.h>
#include "log.h"
#include "sound_api.h"
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"

WorldData::WorldData()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    m_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    m_2AB34 = 0;
}

// ---------------------------------------------------------------------------
// Player state helpers (originally methods of the player object).
// ---------------------------------------------------------------------------
int MAP_PLAYER_TIME::TimeSet(float value)
{
    if (value < flt_1001ba38)
        return 0;
    rate = value;
    return 1;
}

void MAP_PLAYER_TIME::TimeUpdate(int arg)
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
                int * saved = savedParts + 5;
                int * date = dateParts + 5;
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
    int elapsed = (int)((float)arg * rate);
    unk_54 = 0;
    dateParts[0] += elapsed;
    int * parts = dateParts;
    int i = 0;
    do
    {
        unsigned int q = (unsigned int)(*parts) / (unsigned int)divisors[i];
        if (q == 0)
            return;
        ++i;
        if (unk_50 == i && q > 0)
            unk_54 = 1;
        *parts = resets[i - 1];
        parts[1] += (int)q;
        ++parts;
    } while (i < 5);
}

int MAP_PLAYER::FindItem(const char * name)
{
    if (!unk_A58)
        return 0;
    for (int i = 0; i < 128; ++i)
    {
        const char * entry = unk_A58[i];
        if (!entry)
            return 0;
        if (!_strcmpi(name, entry))
            return itemValues[i];
    }
    return 0;
}

void MAP_PLAYER::PlayerUpdate(int value)
{
    m_time.TimeUpdate(value);
    unk_AC &= ~4;
    if (unk_84 <= unk_1D0)
    {
        int count = unk_1CC + 1;
        unk_1CC = count;
        int i = 0;
        if (count > 0)
        {
            do
            {
                if (i == 0)
                    value = 3000;
                else
                    value = (int)((float)value * flt_1001baa0);
                ++i;
            } while (i < count);
        }
        unk_84 = value;
        unk_AC |= 4;
    }
}

int MAP_PLAYER::GetCount(int index)
{
    if (index == 9)
        return unk_860;
    if (index < 0 || index >= 9)
        return 1;
    int result = unk_83C[index];
    for (int i = 0; i < 6; ++i)
    {
        MAP_PLAYER_FLEET_SUB * sub = unk_A40[i];
        if (sub)
            result += sub->unk_83C[index];
    }
    result -= unk_860;
    if (result < 0)
        return 0;
    return result;
}

// ---------------------------------------------------------------------------
// MAP entity.
// ---------------------------------------------------------------------------
MAP::MAP()
{
}

__declspec(dllexport) Entity * CreateEntity(char *)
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

dword MAP::Init(void * api)
{
    VAPI * mapApi = (VAPI *)api;
    char buffer[256];
    int screen[2];

    g_log = (LOG *)mapApi->v12();
    if (!mapApi)
        return 0;
    g_api = mapApi;
    try
    {
        g_api2d = (API2D *)g_api->v59((dword)g_api->v50(), 1);
        if (!g_api2d)
            return 0;
        g_api3 = (SOUND_API *)g_api->v59((dword)g_api->v50(), 3);
        if (!g_api3)
            return 0;
        g_dispatch = (VAPI_DISPATCH_OBJECT *)g_api->v60(0xFFFFFFFF);
        if (!g_dispatch)
            return 0;
        MapRegisterApi2D(g_api2d);
        m_ready = 1;
        g_api->v62(1, (dword)m_004, 0);
        g_screenSurface = -1;
        g_207C8 = -1;
        g_api->v29(screen);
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
            g_uiScaleX = (float)screen[0] * flt_1001bb18;
            g_uiScaleY = (float)screen[1] * flt_1001bb14;
            MapSetCurrentSurface(g_screenSurface);
            MapSetScale(g_uiScaleX, g_uiScaleY);
            MapSetCurrentSurface(g_screenSurface);
            g_gameInfo = (MAP_GAME_INFO *)g_api->v31();
            sprintf(buffer, aResourceIniMap_5);
            if (!MapFileExists(buffer))
            {
                OutputDebugStringA(aErrorNotFoundI);
            }
            else
            {
                MAP_PATH * path = new MAP_PATH(buffer, g_emptyPath, g_gameInfo->name);
                g_path = path;
                if (g_path)
                {
                    g_path->GetKey(aCommon_7, aPath, ReturnedString);
                    const char * cursorName = g_path->GetKey(aCommon_8, aCursor);
                    g_cursorTex[0] = MapLoadImage(cursorName, ReturnedString);
                    g_api2d->v07(g_cursorTex[0], &g_55788Rect);
                    g_worldData.LoadAll();
                    g_font = new MAP_FONT(g_api, g_api2d);
                    g_font->m_scale = g_uiScaleY;
                    g_mainMapA = new CMainMap;
                    g_maps[0] = g_mainMapA;
                    g_prevMapIndex = -1;
                    g_mapActive = 1;
                    g_activeMapIndex = 0;
                    g_unk_10020774 = MapLoadImage(aTrans137Tga, ReturnedString);
                    g_207CC = MapLoadImage(aWhite137Tga, ReturnedString);
                    g_path->GetKey(aCommon_9, aScrollUp, buffer);
                    g_scrollUpTex[0] = MapLoadImageVariant(buffer, aNorTga, ReturnedString);
                    g_scrollUpTex[1] = MapLoadImageVariant(buffer, aHiTga, ReturnedString);
                    g_scrollUpTex[2] = MapLoadImageVariant(buffer, aDownTga, ReturnedString);
                    g_path->GetKey(aCommon_10, aScrollDown, buffer);
                    g_scrollDownTex[0] = MapLoadImageVariant(buffer, aNorTga_0, ReturnedString);
                    g_scrollDownTex[1] = MapLoadImageVariant(buffer, aHiTga_0, ReturnedString);
                    g_scrollDownTex[2] = MapLoadImageVariant(buffer, aDownTga_0, ReturnedString);
                    for (int si = 0; si < 3; ++si)
                    {
                        sprintf(buffer, aScrollPolzunD, si);
                        const char * key = g_path->GetKey(aCommon_11, buffer);
                        g_scrollTexUp[si] = MapLoadImage(key, ReturnedString);
                    }
                    memset(g_unk_10055888, 0, sizeof(g_unk_10055888));
                    for (int fi = 0; fi < 27; ++fi)
                    {
                        sprintf(buffer, aFacesFaceDTga, fi);
                        g_facesTex[fi] = MapLoadImage(buffer, g_emptyPath2);
                    }
                    for (int ni = 0; ni < g_worldData.m_nationCount; ++ni)
                    {
                        sprintf(buffer, aColorS, g_worldData.m_nations[ni].filename);
                        const char * key = g_path->GetKey(aCommon_12, buffer);
                        MapLoadImage(key, ReturnedString);
                    }
                    g_10054094 = 0;
                    g_10054098 = 0;
                    g_unk_10055544 = 0;
                    return 1;
                }
            }
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aMapInitVoidApi);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aMapInitVoidApi);
        throw;
    }
    return 0;
}

dword MAP::Realize(dword delta)
{
    if (!g_player)
    {
        g_player = (MAP_PLAYER *)m_owner;
        if (!g_player)
            return 1;
        g_playerF4 = g_player->m_time.dateParts[4];
    }
    if (g_mapActive)
    {
        if (g_prevMapIndex >= 0)
        {
            CMainMap * oldMap = g_maps[g_prevMapIndex];
            if (oldMap && oldMap->m_014)
                g_uiManager.UiRemove(oldMap);
        }
        CMainMap * map = g_maps[g_activeMapIndex];
        g_uiManager.UiAdd(map);
        g_prevMapIndex = g_activeMapIndex;
        g_mapActive = 0;
        if (g_mapFlag100559F4)
            g_mainMapA->OpenIsland(g_islandNameBuf, 0);
    }
    POINT pt;
    MapGetCursor(&pt);
    MapBlitBackground();
    g_uiManager.UiMouseMove((int)delta);
    g_559FC = (int)delta;
    int t = g_55A14 + (int)delta;
    int frames = g_55A18 + 1;
    g_55A14 = t;
    g_55A18 = frames;
    if (t >= 1000)
    {
        g_55A10 = frames;
        g_55A14 = 0;
        g_55A18 = 0;
    }
    return 1;
}

dword MAP::f4(dword, dword)
{
    POINT pt;
    MapGetCursor(&pt);
    if (g_player)
    {
        g_uiManager.UiUpdate();
        MapBlitImage(-2, g_screenSurface, 0, 0, 0);
        int x = g_10054094 + pt.x;
        int y = g_10054098 + pt.y;
        MapBlitImage(-2, g_cursorTex[g_unk_10055544], x, y, 1);
    }
    return 1;
}

dword MAP::f5(dword a, dword b, dword c)
{
    if ((a == 0x100 || a == 0x201 || a == 0x204) && g_mapFlag100559F4)
    {
        g_api->v77((dword)g_207C8, 0);
        g_mapFlag100559F4 = 0;
        g_dispatch->table->event(g_dispatch, 0xBBA, 5, 0, 0);
    }
    g_uiManager.UiDispatch((int)a, (int)b, (int)c);
    return 1;
}

dword MAP::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;
    dword type = message->head.type;
    g_uiManager.UiNotify(message);
    if (type == 0x0E)
    {
        char * name = (char *)((byte *)message + 0x14);
        if (_strcmpi(name, aMap_1) != 0)
        {
            g_mapFlag100559F4 = 1;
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
