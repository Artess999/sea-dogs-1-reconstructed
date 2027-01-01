#include <windows.h>
#include "face.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "TOOLS_TACTIC.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new TACTIC;
}

BOOL TACTIC::Init(void *api)
{
    g_api = (VAPI *)api;
    if (!g_api)
        return 0;

    g_extraApi = (VAPI *)g_api->GetCoreInterface(-1);

    m_service = (SERVICE *)g_api->GetService(g_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_flags = 1;
    g_api->GetScreenSize(&g_screenWidth);

    memset(&g_mapPixelDataSize, 0, sizeof(TACTIC_MAP_FILE_HEADER));
    m_fortCount = 0;
    m_nationCount = 0;
    m_mapTexture = INVALID_TEXTURE;
    g_started = 0;
    g_api->SetWatcher(1, m_id, 2);

    float radius = (float)g_screenWidth;
    radius = radius * 13.25f;
    radius = radius * 0.01f;

    for (int sectorIndex = 0; sectorIndex < (int)(TACTIC_SECTOR_FACE_COUNT) / TACTIC_SECTOR_TRIANGLE_FACE_COUNT;
         ++sectorIndex)
    {
        float angle = (float)sectorIndex * 0.098174773f;
        for (int vertexIndex = 0; vertexIndex < TACTIC_SECTOR_TRIANGLE_FACE_COUNT; ++vertexIndex)
        {
            m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + vertexIndex].color = 0x00FFFFFF;
            m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + vertexIndex].back = 0xFF000000;
            m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + vertexIndex].v = 0.5f;
            m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + vertexIndex].u = 0.99999f;
        }

        double cosStart = cos(angle);

        m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + 0].x = 0.0f;
        m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + 0].y = 0.0f;
        m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + 0].a = 0.0f;
        m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + 0].b = 0.0f;

        m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + 1].x = (float)(radius * cosStart);
        double sinStart = sin(angle);
        m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + 1].y = (float)(radius * sinStart);
        m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + 1].a = (float)(cosStart * 0.5);
        m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + 1].b = (float)(sinStart * 0.5);

        angle += 0.098174773f;
        double cosEnd = cos(angle);
        m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + 2].x = (float)(radius * cosEnd);
        double sinEnd = sin(angle);
        m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + 2].y = (float)(radius * sinEnd);
        m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + 2].a = (float)(cosEnd * 0.5);
        m_sectors[sectorIndex * TACTIC_SECTOR_TRIANGLE_FACE_COUNT + 2].b = (float)(sinEnd * 0.5);
    }

    m_selectedShipIndex = -1;
    memset(m_selectedName, 0, sizeof(m_selectedName));
    m_tacticName[0] = 0;

    BuildUI();
    return 1;
}

long TACTIC::Execute(dword)
{
    if (g_started && (int)m_taskId >= 0)
    {
        g_api->SetupCursor(1, 0);
        g_started = 0;
        g_api->DestroyCore(m_taskId);
        m_taskId = -1;
        g_api->SetWorldState(2, (dword)g_api->GetLayerId(), 30);
    }
    return 0;
}

void TACTIC::OnMouseMove(float x, float y)
{
    POINT mousePos;
    mousePos.x = (long)x;
    mousePos.y = (long)y;
    if (g_mapRect.IsInside(mousePos.x, mousePos.y))
    {
        float centerX = (g_mapRect.right - g_mapRect.left) * 0.5f + g_mapRect.left + 0.01f;
        float centerY = (g_mapRect.bottom - g_mapRect.top) * 0.5f + g_mapRect.top;
        if (m_selectedMode == 0)
        {
            float deltaX = x - centerX;
            float angle;
            if (deltaX == 0.0f)
            {
                angle = 0.0f;
            }
            else
            {
                double slope = (y - centerY) / deltaX;
                if (x > centerX)
                    angle = (float)(1.5707963267948966 - atan(slope));
                else
                    angle = (float)(4.71238898038469 - atan(slope));
            }
            angle = (float)(angle - 3.141592653589793);
            if (angle >= 6.283185307179586)
                angle = (float)(angle - TruncToDouble(2 * (__int64)(angle * 0.15915494309189535)) * 3.141592653589793);
            if (angle < 0.0f)
                angle = (float)(TruncToDouble(-2 * (__int64)(angle * 0.15915494309189535)) * 3.141592653589793 + angle
                                + 6.283185307179586);
            m_compassAngle = angle;
        }
        if (m_selectedMode == 1)
        {
            if (m_mouseState == WM_LBUTTONDOWN)
            {
                float ourOriginX = m_ourX / g_mapScale + centerX + 0.01f;
                float ourOriginY = m_ourY / g_mapScale + centerY;
                float deltaX = x - ourOriginX;
                float angle;
                if (deltaX == 0.0f)
                {
                    angle = 0.0f;
                }
                else
                {
                    double slope = (y - ourOriginY) / deltaX;
                    if (x > ourOriginX)
                        angle = (float)(1.5707963267948966 - atan(slope));
                    else
                        angle = (float)(4.71238898038469 - atan(slope));
                }
                angle = (float)(angle - 3.141592653589793);
                if (angle >= 6.283185307179586)
                    angle =
                        (float)(angle - TruncToDouble(2 * (__int64)(angle * 0.15915494309189535)) * 3.141592653589793);
                if (angle < 0.0f)
                    angle = (float)(TruncToDouble(-2 * (__int64)(angle * 0.15915494309189535)) * 3.141592653589793
                                    + angle + 6.283185307179586);
                m_ourAngle = angle;
            }
            else
            {
                m_ourX = (x - centerX) * g_mapScale;
                m_ourY = (y - centerY) * g_mapScale;
            }
        }
        if (m_selectedMode == 2)
        {
            if (m_mouseState == WM_LBUTTONDOWN)
            {
                float enemyOriginX = m_enemyX / g_mapScale + centerX + 0.01f;
                float enemyOriginY = m_enemyY / g_mapScale + centerY;
                float deltaX = x - enemyOriginX;
                float angle;
                if (deltaX == 0.0f)
                {
                    angle = 0.0f;
                }
                else
                {
                    double slope = (y - enemyOriginY) / deltaX;
                    if (x > enemyOriginX)
                        angle = (float)(1.5707963267948966 - atan(slope));
                    else
                        angle = (float)(4.71238898038469 - atan(slope));
                }
                angle = (float)(angle - 3.141592653589793);
                if (angle >= 6.283185307179586)
                    angle =
                        (float)(angle - TruncToDouble(2 * (__int64)(angle * 0.15915494309189535)) * 3.141592653589793);
                if (angle < 0.0f)
                    angle = (float)(TruncToDouble(-2 * (__int64)(angle * 0.15915494309189535)) * 3.141592653589793
                                    + angle + 6.283185307179586);
                m_enemyAngle = angle;
            }
            else
            {
                m_enemyX = (x - centerX) * g_mapScale;
                m_enemyY = (y - centerY) * g_mapScale;
            }
        }
    }
}

long TACTIC::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    switch (msg)
    {
        case WM_KEYDOWN:
            switch (wparam)
            {
                case VK_ESCAPE:
                    if (g_extraApi)
                        (VAPI_SEND_MESSAGE_OF(g_extraApi))(g_extraApi, MSG_TOOLS_RETURN_TO_MENU, 3, m_id, 0);
                    return 0;
                case VK_ADD:
                    g_mapScale = g_mapScale - 0.02f;
                    if (g_mapScale <= 0.05f)
                        g_mapScale = 0.05f;
                    return 0;
                case VK_SUBTRACT:
                    g_mapScale = g_mapScale + 0.02f;
                    return 0;
            }
            return 0;

        case WM_MOUSEMOVE:
            if (m_mouseState >= 0)
            {
                float x = WordToFloat(lparam);
                float y = (float)HIWORD(lparam);
                OnMouseMove(x, y);
                return 0;
            }
            return 0;

        case WM_LBUTTONDOWN:
            m_mouseState = WM_LBUTTONDOWN;
            {
                float x = WordToFloat(lparam);
                float y = (float)HIWORD(lparam);
                OnMouseMove(x, y);
            }
            return 0;

        case WM_LBUTTONUP:
            m_mouseState = -1;
            return 0;

        case WM_RBUTTONDOWN:
            m_mouseState = WM_RBUTTONDOWN;
            {
                float x = WordToFloat(lparam);
                float y = (float)HIWORD(lparam);
                OnMouseMove(x, y);
            }
            return 0;

        case WM_RBUTTONUP:
            m_mouseState = -1;
            return 0;
    }
    return 0;
}

void TACTIC::BuildSaveBlock()
{
    memset(&m_save, 0, sizeof(m_save));

    m_save.weather = (dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_weatherSlider, -1, 0);
    m_save.fog = (dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_fogSlider, -1, 0);
    m_save.wind = (dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_windSlider, -1, 0);
    m_save.time = (dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_timeSlider, -1, 0);

    if ((dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_mapRadio, -1, 0) == 1)
    {
        dword fortIndex = (dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_fortSpin, -1, 0);
        strcpy(m_save.islandClass, m_forts[fortIndex].className);
        m_save.fortNation = (dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_nationSpin1, -1, 0);
    }

    m_save.ourFlags = (dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_nationSpin2, -1, 0);
    m_save.enemyFlags = (dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_nationSpin3, -1, 0);
    m_save.ourCount = (dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_ourCountSpin, -1, 0);
    m_save.enemyCount = (dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_enemyCountSpin, -1, 0);

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_rainCheck, -1, 0);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_tornadoCheck, -1, 0);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_lensflareCheck, -1, 0);

    m_save.rain = g_rainEnabled;
    m_save.tornado = g_tornadoEnabled;
    m_save.lensflare = g_lensflareEnabled;

    m_save.ourX = m_ourX;
    m_save.ourY = m_ourY;
    m_save.ourAngle = m_ourAngle;
    m_save.compassAngle = m_compassAngle + 3.141592653589793;
    m_save.enemyX = m_enemyX;
    m_save.enemyY = m_enemyY;
    m_save.enemyAngle = m_enemyAngle;

    for (int shipIndex = 0; shipIndex < TACTIC_SHIP_COUNT_PER_SIDE; ++shipIndex)
    {
        strcpy(m_save.ourNames[shipIndex], m_ourShipNames[shipIndex]);
        strcpy(m_save.enemyNames[shipIndex], m_enemyShipNames[shipIndex]);
    }

    m_save.task = (dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_taskRadio, -1, 0);
}

void TACTIC::SaveTactic()
{
    const char *profileName =
        (const char *)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_TEXT, m_profileEdit, -1, 0);
    if (!profileName)
        return;
    if (!strlen(profileName))
        return;

    BuildSaveBlock();

    char pathBuffer[256];
    sprintf(pathBuffer, "RESOURCE\\TACTICS\\%s.tct", profileName);

    int dirty = _strcmpi(m_tacticName, profileName) != 0;

    FILE *file = fopen(pathBuffer, "w+b");
    if (file)
    {
        fwrite(&m_save, sizeof(m_save), 1, file);
        fclose(file);
        if (dirty)
        {
            sprintf(pathBuffer, "%s.tct", profileName);
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_fileList, -1, "s", strlen(pathBuffer) + 1,
                                          pathBuffer);
        }
    }
    strcpy(m_tacticName, profileName);
}

void TACTIC::LoadTactic(const char *name)
{
    if (!name)
        return;

    char fileName[256];
    char pathBuffer[256];
    strcpy(fileName, name);
    sprintf(pathBuffer, "RESOURCE\\TACTICS\\%s", fileName);

    FILE *file = fopen(pathBuffer, "r+b");
    if (!file)
        return;

    fread(&m_save, sizeof(m_save), 1, file);
    fclose(file);

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_weatherSlider, -1, "l", m_save.weather);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_fogSlider, -1, "l", m_save.fog);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_windSlider, -1, "l", m_save.wind);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_ENGINE_SET_PARAMETER, m_timeSlider, -1, "l", m_save.time);

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_NOTIFY_ACTION, m_mapRadio, -1, "l",
                                  strlen(m_save.islandClass) > 0);

    for (int fortIndex = 0; fortIndex < m_fortCount; ++fortIndex)
    {
        if (_strcmpi(m_save.islandClass, m_forts[fortIndex].className) == 0)
        {
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_NOTIFY_ACTION, m_fortSpin, -1, "l", fortIndex);
            break;
        }
    }
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_NOTIFY_ACTION, m_nationSpin1, -1, "l", m_save.fortNation);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_NOTIFY_ACTION, m_nationSpin2, -1, "l", m_save.ourFlags);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_NOTIFY_ACTION, m_nationSpin3, -1, "l", m_save.enemyFlags);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_NOTIFY_ACTION, m_ourCountSpin, -1, "l", m_save.ourCount);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_NOTIFY_ACTION, m_enemyCountSpin, -1, "l", m_save.enemyCount);

    m_ourX = m_save.ourX;
    m_ourY = m_save.ourY;
    m_compassAngle = m_save.compassAngle - 3.141592653589793;
    m_ourAngle = m_save.ourAngle;
    m_enemyX = m_save.enemyX;
    m_enemyY = m_save.enemyY;
    m_enemyAngle = m_save.enemyAngle;

    for (int shipIndex = 0; shipIndex < TACTIC_SHIP_COUNT_PER_SIDE; ++shipIndex)
    {
        strcpy(m_ourShipNames[shipIndex], m_save.ourNames[shipIndex]);
        strcpy(m_enemyShipNames[shipIndex], m_save.enemyNames[shipIndex]);
    }

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_NOTIFY_ACTION, m_taskRadio, -1, "l", m_save.task);

    strcpy(pathBuffer, fileName);
    while (pathBuffer[strlen(pathBuffer) - 1] != '.')
        pathBuffer[strlen(pathBuffer) - 1] = 0;
    pathBuffer[strlen(pathBuffer) - 1] = 0;

    strcpy(m_tacticName, pathBuffer);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_profileEdit, -1, "s", strlen(pathBuffer) + 1,
                                  pathBuffer);
    RefreshShipMenus();
}

void TACTIC::RefreshShipMenus()
{
    char textBuffer[256];
    int shipIndex;

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_CLEAR_LIST, m_ourMenu, -1, 0);
    for (shipIndex = 0; shipIndex < TACTIC_SHIP_COUNT_PER_SIDE; ++shipIndex)
    {
        const char *shipName = m_ourShipNames[shipIndex];
        const char *text = strlen(shipName) ? shipName : " ";
        strcpy(textBuffer, text);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_ourMenu, -1, "s", strlen(textBuffer) + 1,
                                      textBuffer);
    }

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_CLEAR_LIST, m_enemyMenu, -1, 0);
    for (shipIndex = 0; shipIndex < TACTIC_SHIP_COUNT_PER_SIDE; ++shipIndex)
    {
        const char *shipName = m_enemyShipNames[shipIndex];
        const char *text = strlen(shipName) ? shipName : " ";
        strcpy(textBuffer, text);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_enemyMenu, -1, "s", strlen(textBuffer) + 1,
                                      textBuffer);
    }
}

int TACTIC::LoadMap(const char *name)
{
    char mapPath[256];
    strcpy(mapPath, "RESOURCE\\DGLMAPS\\");
    strcat(mapPath, name);
    strcat(mapPath, ".dlt");

    HANDLE fileHandle =
        CreateFileA(mapPath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return 0;

    dword texIndex;
    m_service->LoadTexture((dword) "t256x256.tf", (dword)&texIndex);
    if ((int)texIndex < 0)
        return 0;

    dword textureWidth, textureHeight, textureFormat;
    void *pixels =
        (void *)m_service->GetTextureInfo(texIndex, (dword)&textureWidth, (dword)&textureHeight, (dword)&textureFormat);
    if (!pixels)
        return 0;

    DWORD bytesRead;
    ReadFile(fileHandle, &g_mapPixelDataSize, sizeof(TACTIC_MAP_FILE_HEADER), &bytesRead, NULL);
    ReadFile(fileHandle, pixels, g_mapPixelDataSize, &bytesRead, NULL);
    CloseHandle(fileHandle);

    m_service->TextureSlotUnused(texIndex);
    m_service->BindTextureSlot(m_mapTexture, texIndex);
    return 1;
}

long TACTIC::ProcessMessage(LPBYTE pData)
{
    char textBuffer[256];

    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch (head.type)
    {
        case MSG_XWINDOWS_NOTIFY_ACTION:
        {
            int eventValue = (int)cursor.PeekWord();
            cursor.SkipWords(1);
            if (head.command == (dword)m_fileList)
            {
                cursor.SkipWords(2);
                LoadTactic(cursor.PeekText());
            }
            if (head.command == (dword)m_shipList)
            {
                cursor.SkipWords(2);
                m_selectedShipIndex = (int)eventValue;
                strcpy(m_selectedName, cursor.PeekText());
                return 0;
            }
            if (head.command == (dword)m_ourMenu)
            {
                const char *selectedName = m_selectedName;
                if (eventValue >= 0)
                {
                    if (strlen(selectedName))
                        strcpy(m_ourShipNames[eventValue], selectedName);
                    else
                        m_ourShipNames[eventValue][0] = 0;
                }
                RefreshShipMenus();
            }
            if (head.command == (dword)m_enemyMenu)
            {
                const char *selectedName = m_selectedName;
                if (eventValue >= 0)
                {
                    if (strlen(selectedName))
                        strcpy(m_enemyShipNames[eventValue], selectedName);
                    else
                        m_enemyShipNames[eventValue][0] = 0;
                }
                RefreshShipMenus();
            }
            if (head.command == (dword)m_fogSlider)
            {
                sprintf(textBuffer, "Fog (%d%%)", eventValue);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_fogLabel, -1, "s",
                                              strlen(textBuffer) + 1, textBuffer);
            }
            if (head.command == (dword)m_windSlider)
            {
                sprintf(textBuffer, "Wind Power (%d)", eventValue);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_windLabel, -1, "s",
                                              strlen(textBuffer) + 1, textBuffer);
            }
            if (head.command == (dword)m_weatherSlider)
            {
                sprintf(textBuffer, "Weather (%s)", g_strWeatherNames[eventValue]);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_weatherLabel, -1, "s",
                                              strlen(textBuffer) + 1, textBuffer);
            }
            if (head.command == (dword)m_timeSlider)
            {
                sprintf(textBuffer, "Time (%d:00)", eventValue);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_timeLabel, -1, "s",
                                              strlen(textBuffer) + 1, textBuffer);
            }
            if (head.command == (dword)m_ourCountSpin || head.command == (dword)m_enemyCountSpin)
            {
                sprintf(textBuffer, "%d", eventValue);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, head.command, -1, "s",
                                              strlen(textBuffer) + 1, textBuffer);
            }
            if (head.command == (dword)m_fortSpin)
            {
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_fortSpin, -1, "s",
                                              strlen(m_forts[eventValue].name) + 1, m_forts[eventValue].name);
                LoadMap(m_forts[eventValue].className);
            }
            if (head.command == (dword)m_nationSpin1 || head.command == (dword)m_nationSpin2
                || head.command == (dword)m_nationSpin3)
            {
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, head.command, -1, "s",
                                              strlen(m_nations[eventValue]) + 1, m_nations[eventValue]);
            }
            if (head.command == (dword)m_windButton)
            {
                m_selectedMode = 0;
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_FLAGS, m_windButton, -1, "l", 386);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_FLAGS, m_ourButton, -1, "l", 384);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_FLAGS, m_enemyButton, -1, "l", 384);
            }
            if (head.command == (dword)m_ourButton)
            {
                m_selectedMode = 1;
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_FLAGS, m_windButton, -1, "l", 384);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_FLAGS, m_ourButton, -1, "l", 386);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_FLAGS, m_enemyButton, -1, "l", 384);
            }
            if (head.command == (dword)m_enemyButton)
            {
                m_selectedMode = 2;
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_FLAGS, m_windButton, -1, "l", 384);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_FLAGS, m_ourButton, -1, "l", 384);
                (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_FLAGS, m_enemyButton, -1, "l", 386);
            }
            if (head.command == (dword)m_startButton)
            {
                BuildSaveBlock();
                dword taskId = g_api->CreateCore(0);
                m_taskId = taskId;
                if ((int)taskId >= 0)
                {
                    m_taskApi = (VAPI *)g_api->GetCoreInterface(taskId);
                    if (m_taskApi)
                    {
                        dword scriptHandle = m_taskApi->CreateEntityDefault("tacticlogic", 512, 0);
                        (VAPI_SEND_MESSAGE_OF(m_taskApi))(m_taskApi, MSG_TOOLS_TACTIC_START_TASK, scriptHandle, m_id,
                                                          "ls", g_api, sizeof(m_save), &m_save);
                    }
                }
            }
            if (head.command == (dword)m_menu)
            {
                if (eventValue == 0 || eventValue == 1)
                {
                    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_ENABLED, m_fileList, -1, "l",
                                                  eventValue == 0);
                    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_ENABLED, m_shipList, -1, "l", eventValue);
                }
                if (eventValue == 2 && g_extraApi)
                    (VAPI_SEND_MESSAGE_OF(g_extraApi))(g_extraApi, MSG_TOOLS_RETURN_TO_MENU, 3, m_id, 0);
            }
            if (head.command == (dword)m_saveButton)
                SaveTactic();
            break;
        }

        case MSG_XWINDOWS_NOTIFY_STATE:
        {
            int value = (int)cursor.PeekWord();
            if (head.command == (dword)m_rainCheck)
            {
                g_rainEnabled = value > 0;
                return 0;
            }
            if (head.command == (dword)m_tornadoCheck)
            {
                g_tornadoEnabled = value > 0;
                return 0;
            }
            if (head.command == (dword)m_lensflareCheck)
            {
                g_lensflareEnabled = value > 0;
                return 0;
            }
            if (head.command == (dword)m_ourMenu)
            {
                if (value >= 0)
                {
                    if (strlen(g_emptyText5))
                        strcpy(m_ourShipNames[value], g_emptyText5);
                    else
                        m_ourShipNames[value][0] = 0;
                }
                RefreshShipMenus();
            }
            if (head.command == (dword)m_enemyMenu)
            {
                if (value >= 0)
                {
                    if (strlen(g_emptyText6))
                        strcpy(m_enemyShipNames[value], g_emptyText6);
                    else
                        m_enemyShipNames[value][0] = 0;
                }
                RefreshShipMenus();
            }
            break;
        }

        case MSG_TOOLS_TACTIC_RETURN:
            g_started = 1;
            g_api->SetWorldState(2, (dword)g_api->GetLayerId(), 30);
            return 0;
    }

    return 0;
}
