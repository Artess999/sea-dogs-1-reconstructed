#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "TOOLS_TACTIC.h"

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    return new TACTIC;
}

dword TACTIC::Init(void * api)
{
    g_api = (TACTIC_API *)api;
    if (!g_api)
        return 0;

    g_extraApi = ((TACTIC_API *)api)->v60((void *)-1);

    m_service = (TACTIC_SERVICE *)g_api->v59(g_api->v50(2));
    if (!m_service)
        return 0;

    m_visible = 1;
    g_api->v29(&g_screenWidth);

    g_state_fbe0 = 0;
    g_state_fbe4 = 0;
    g_state_fbe8 = 0;
    g_state_fbec = 0;
    m_fortCount = 0;
    m_nationCount = 0;
    g_drawScale = 0;
    m_mapTexture = (dword)-1;
    g_started = 0;
    g_api->v62(1, m_04, 2);

    float radius = (float)g_screenWidth;
    radius = radius * 13.25f;
    radius = radius * 0.01f;

    TACTIC_VERTEX * cell = m_sectors;
    for (int i = 0; i < 64; ++i)
    {
        float angle = (float)i * 0.098174773f;
        for (int j = 0; j < 3; ++j)
        {
            cell[j].color = 0x00FFFFFF;
            cell[j].back = 0xFF000000;
            cell[j].v = 0.5f;
            cell[j].u = 0.99999f;
        }

        double c1 = cos(angle);

        cell[0].x = 0.0f;
        cell[0].y = 0.0f;
        cell[0].a = 0.0f;
        cell[0].b = 0.0f;

        cell[1].x = (float)(radius * c1);
        double s1 = sin(angle);
        cell[1].y = (float)(radius * s1);
        cell[1].a = (float)(c1 * 0.5);
        cell[1].b = (float)(s1 * 0.5);

        angle += 0.098174773f;
        double c2 = cos(angle);
        cell[2].x = (float)(radius * c2);
        double s2 = sin(angle);
        cell[2].y = (float)(radius * s2);
        cell[2].a = (float)(c2 * 0.5);
        cell[2].b = (float)(s2 * 0.5);

        cell += 3;
    }

    m_selectedShipIndex = -1;
    memset(m_selectedName, 0, sizeof(m_selectedName));
    m_tacticName[0] = 0;

    BuildUI();
    return 1;
}

dword TACTIC::Realize(dword delta)
{
    (void)delta;
    if (g_started && (int)m_taskId >= 0)
    {
        g_api->v77(1, 0);
        g_started = 0;
        g_api->v52(m_taskId);
        m_taskId = (dword)-1;
        g_api->v49(2, (dword)g_api->v50(30));
    }
    return 0;
}

void TACTIC::OnMouseMove(float x, float y)
{
    if (g_mapRect.IsInside((long)x, (long)y))
    {
        float cx = (g_mapRect.right - g_mapRect.left) * 0.5f +
                   g_mapRect.left + 0.01f;
        float cy = (g_mapRect.bottom - g_mapRect.top) * 0.5f + g_mapRect.top;
        if (m_selectedMode == 0)
        {
            float dx = x - cx;
            float a;
            if (dx == 0.0f)
            {
                a = 0.0f;
            }
            else
            {
                int right = (x > cx);
                a = atan((y - cy) / dx);
                if (x > cx)
                    a = (float)(1.5707963267948966 - a);
                else
                    a = (float)(4.71238898038469 - a);
            }
            a = (float)(a - 3.141592653589793);
            if (a >= 6.283185307179586)
                a = (float)(a - (double)(int)(2 * (__int64)(a * 0.15915494309189535)) *
                                3.141592653589793);
            if (a < 0.0f)
                a = (float)((double)(int)(-2 * (__int64)(a * 0.15915494309189535)) *
                                3.141592653589793 + a + 6.283185307179586);
            m_compassAngle = a;
        }
        if (m_selectedMode == 1)
        {
            if (m_mouseState == 0x201)
            {
                float ox = m_ourX / g_mapScale + cx + 0.01f;
                float oy = m_ourY / g_mapScale + cy;
                float dx = x - ox;
                float a;
                if (dx == 0.0f)
                {
                    a = 0.0f;
                }
                else
                {
                    a = atan((y - oy) / dx);
                    if (x > ox)
                        a = (float)(1.5707963267948966 - a);
                    else
                        a = (float)(4.71238898038469 - a);
                }
                a = (float)(a - 3.141592653589793);
                if (a >= 6.283185307179586)
                    a = (float)(a - (double)(int)(2 * (__int64)(a * 0.15915494309189535)) *
                                    3.141592653589793);
                if (a < 0.0f)
                    a = (float)((double)(int)(-2 * (__int64)(a * 0.15915494309189535)) *
                                    3.141592653589793 + a + 6.283185307179586);
                m_ourAngle = a;
            }
            else
            {
                m_ourX = (x - cx) * g_mapScale;
                m_ourY = (y - cy) * g_mapScale;
            }
        }
        if (m_selectedMode == 2)
        {
            if (m_mouseState == 0x201)
            {
                float ex = m_enemyX / g_mapScale + cx + 0.01f;
                float ey = m_enemyY / g_mapScale + cy;
                float dx = x - ex;
                float a;
                if (dx == 0.0f)
                {
                    a = 0.0f;
                }
                else
                {
                    a = atan((y - ey) / dx);
                    if (x > ex)
                        a = (float)(1.5707963267948966 - a);
                    else
                        a = (float)(4.71238898038469 - a);
                }
                a = (float)(a - 3.141592653589793);
                if (a >= 6.283185307179586)
                    a = (float)(a - (double)(int)(2 * (__int64)(a * 0.15915494309189535)) *
                                    3.141592653589793);
                if (a < 0.0f)
                    a = (float)((double)(int)(-2 * (__int64)(a * 0.15915494309189535)) *
                                    3.141592653589793 + a + 6.283185307179586);
                m_enemyAngle = a;
            }
            else
            {
                m_enemyX = (x - cx) * g_mapScale;
                m_enemyY = (y - cy) * g_mapScale;
            }
        }
    }
}

dword TACTIC::f5(dword msg, dword wparam, dword lparam)
{
    switch (msg)
    {
    case 0x100:
        switch (wparam)
        {
        case 27:
            if (g_extraApi)
                (VAPI_EVENT_OF(g_extraApi))(g_extraApi, 0x391, 3, m_04, 0);
            return 0;
        case 107:
            g_mapScale = g_mapScale - 0.02f;
            if (g_mapScale <= 0.05f)
                g_mapScale = 0.05f;
            return 0;
        case 109:
            g_mapScale = g_mapScale + 0.02f;
            return 0;
        }
        return 0;

    case 0x200:
        if (m_mouseState >= 0)
        {
            float x = (float)(unsigned short)lparam;
            float y = (float)HIWORD(lparam);
            OnMouseMove(x, y);
            return 0;
        }
        return 0;

    case 0x201:
        m_mouseState = 0x201;
        {
            float x = (float)(unsigned short)lparam;
            float y = (float)HIWORD(lparam);
            OnMouseMove(x, y);
        }
        return 0;

    case 0x202:
        m_mouseState = -1;
        return 0;

    case 0x204:
        m_mouseState = 0x204;
        {
            float x = (float)(unsigned short)lparam;
            float y = (float)HIWORD(lparam);
            OnMouseMove(x, y);
        }
        return 0;

    case 0x205:
        m_mouseState = -1;
        return 0;
    }
    return 0;
}

void TACTIC::BuildSaveBlock()
{
    memset(&m_save, 0, sizeof(m_save));

    m_save.weather = (dword)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_weatherSlider, (dword)-1, 0);
    m_save.fog = (dword)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_fogSlider, (dword)-1, 0);
    m_save.wind = (dword)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_windSlider, (dword)-1, 0);
    m_save.time = (dword)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_timeSlider, (dword)-1, 0);

    if ((dword)(VAPI_EVENT_OF(g_api))(g_api, 0x38E, m_mapRadio,
                                      (dword)-1, 0) == 1)
    {
        dword idx = (dword)(VAPI_EVENT_OF(g_api))(
            g_api, 0x38E, m_fortSpin, (dword)-1, 0);
        strcpy(m_save.islandClass, m_forts[idx].className);
        m_save.fortNation = (dword)(VAPI_EVENT_OF(g_api))(
            g_api, 0x38E, m_nationSpin1, (dword)-1, 0);
    }

    m_save.ourFlags = (dword)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_nationSpin2, (dword)-1, 0);
    m_save.enemyFlags = (dword)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_nationSpin3, (dword)-1, 0);
    m_save.ourCount = (dword)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_ourCountSpin, (dword)-1, 0);
    m_save.enemyCount = (dword)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_enemyCountSpin, (dword)-1, 0);

    (VAPI_EVENT_OF(g_api))(g_api, 0x38E, m_rainCheck, (dword)-1, 0);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38E, m_tornadoCheck, (dword)-1, 0);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38E, m_lensflareCheck, (dword)-1, 0);

    m_save.rain = g_rainEnabled;
    m_save.tornado = g_tornadoEnabled;
    m_save.lensflare = g_lensflareEnabled;

    m_save.ourX = m_ourX;
    m_save.ourY = m_ourY;
    m_save.ourAngle = m_ourAngle;
    m_save.compassAngle = (float)(m_compassAngle + 3.141592653589793);
    m_save.enemyX = m_enemyX;
    m_save.enemyY = m_enemyY;
    m_save.enemyAngle = m_enemyAngle;

    for (int i = 0; i < 8; ++i)
    {
        strcpy(m_save.ourNames[i], m_ourShipNames[i]);
        strcpy(m_save.enemyNames[i], m_enemyShipNames[i]);
    }

    m_save.task = (dword)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_taskRadio, (dword)-1, 0);
}

void TACTIC::SaveTactic()
{
    const char * name = (const char *)(VAPI_EVENT_OF(g_api))(
        g_api, 0x390, m_profileEdit, (dword)-1, 0);
    if (!name)
        return;
    if (!strlen(name))
        return;

    BuildSaveBlock();

    char Buffer[256];
    sprintf(Buffer, aResourceTactic_0, name);

    int dirty = _strcmpi(m_tacticName, name) != 0;

    FILE * f = fopen(Buffer, aWB);
    if (f)
    {
        fwrite(&m_save, 0x550, 1, f);
        fclose(f);
        if (dirty)
        {
            sprintf(Buffer, aSTct, name);
            (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_fileList, (dword)-1,
                                   aS_28, strlen(Buffer) + 1, Buffer);
        }
    }
    strcpy(m_tacticName, name);
}

void TACTIC::LoadTactic(const char * name)
{
    if (!name)
        return;

    char v23[256];
    char Buffer[256];
    strcpy(v23, name);
    sprintf(Buffer, aResourceTactic_1, v23);

    FILE * f = fopen(Buffer, aRB);
    if (!f)
        return;

    fread(&m_save, 0x550, 1, f);
    fclose(f);

    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_weatherSlider, (dword)-1,
                           asc_1000EAFC, m_save.weather);
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_fogSlider, (dword)-1,
                           asc_1000EB00, m_save.fog);
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_windSlider, (dword)-1,
                           asc_1000EB04, m_save.wind);
    (VAPI_EVENT_OF(g_api))(g_api, 0x0D, m_timeSlider, (dword)-1,
                           asc_1000EB08, m_save.time);

    (VAPI_EVENT_OF(g_api))(g_api, 0x38D, m_mapRadio, (dword)-1,
                           asc_1000EB0C, strlen(m_save.islandClass) > 0);

    for (int fi = 0; fi < m_fortCount; ++fi)
    {
        if (_strcmpi(m_save.islandClass, m_forts[fi].className) == 0)
        {
            (VAPI_EVENT_OF(g_api))(g_api, 0x38D, m_fortSpin, (dword)-1,
                                   asc_1000EB10, fi);
            break;
        }
    }
    (VAPI_EVENT_OF(g_api))(g_api, 0x38D, m_nationSpin1, (dword)-1,
                           asc_1000EB14, m_save.fortNation);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38D, m_nationSpin2, (dword)-1,
                           asc_1000EB18, m_save.ourFlags);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38D, m_nationSpin3, (dword)-1,
                           asc_1000EB1C, m_save.enemyFlags);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38D, m_ourCountSpin, (dword)-1,
                           asc_1000EB20, m_save.ourCount);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38D, m_enemyCountSpin, (dword)-1,
                           asc_1000EB24, m_save.enemyCount);

    m_compassAngle = (float)(m_save.compassAngle - 3.141592653589793);
    m_ourX = m_save.ourX;
    m_ourY = m_save.ourY;
    m_ourAngle = m_save.ourAngle;
    m_enemyX = m_save.enemyX;
    m_enemyY = m_save.enemyY;
    m_enemyAngle = m_save.enemyAngle;

    for (int ni = 0; ni < 8; ++ni)
    {
        strcpy(m_ourShipNames[ni], m_save.ourNames[ni]);
        strcpy(m_enemyShipNames[ni], m_save.enemyNames[ni]);
    }

    (VAPI_EVENT_OF(g_api))(g_api, 0x38D, m_taskRadio, (dword)-1,
                           asc_1000EB28, m_save.task);

    strcpy(Buffer, v23);
    while (Buffer[strlen(Buffer) - 1] != '.')
        Buffer[strlen(Buffer) - 1] = 0;
    Buffer[strlen(Buffer) - 1] = 0;

    strcpy(m_tacticName, Buffer);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_profileEdit, (dword)-1,
                           aS_29, strlen(Buffer) + 1, Buffer);
    RefreshShipMenus();
}

void TACTIC::RefreshShipMenus()
{
    char Buffer[256];

    (VAPI_EVENT_OF(g_api))(g_api, 0x392, m_ourMenu, (dword)-1, 0);
    const char * p = m_ourShipNames[0];
    int count = 8;
    do
    {
        const char * text = strlen(p) ? p : asc_1000EE24;
        strcpy(Buffer, text);
        (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_ourMenu, (dword)-1,
                               aS_30, strlen(Buffer) + 1, Buffer);
        p += 0x100;
    }
    while (--count);

    (VAPI_EVENT_OF(g_api))(g_api, 0x392, m_enemyMenu, (dword)-1, 0);
    p = m_enemyShipNames[0];
    count = 8;
    do
    {
        const char * text = strlen(p) ? p : asc_1000EE2C;
        strcpy(Buffer, text);
        (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_enemyMenu, (dword)-1,
                               aS_31, strlen(Buffer) + 1, Buffer);
        p += 0x100;
    }
    while (--count);
}

int TACTIC::LoadMap(const char * name)
{
    char FileName[256];
    strcpy(FileName, aResourceDglmap);
    strcat(FileName, name);
    strcat(FileName, ".dlt");

    HANDLE hFile = CreateFileA(FileName, GENERIC_READ, FILE_SHARE_READ, NULL,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    dword texIndex;
    m_service->s01(aT256x256Tf_0, &texIndex);
    if ((int)texIndex < 0)
        return 0;

    dword a, b, c;
    void * pixels = m_service->s03(texIndex, &a, &b, &c);
    if (!pixels)
        return 0;

    DWORD read;
    ReadFile(hFile, &g_state_fbe0, 0x14, &read, NULL);
    ReadFile(hFile, pixels, g_state_fbe0, &read, NULL);
    CloseHandle(hFile);

    m_service->s04(texIndex);
    m_service->s05(m_mapTexture, texIndex);
    return 1;
}

dword TACTIC::ProcessMessage(MESSAGE * message)
{
    char Buffer[256];

    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    TACTIC_MESSAGE_CURSOR cursor = { &message->reserved };

    switch (head.type)
    {
    case 0x38D:
    {
        int reserved = (int)*cursor.words++;
        if (head.command == (dword)m_fileList)
        {
            cursor.words += 2;
            LoadTactic(cursor.text);
        }
        if (head.command == (dword)m_shipList)
        {
            cursor.words += 2;
            m_selectedShipIndex = (int)reserved;
            strcpy(m_selectedName, cursor.text);
            return 0;
        }
        if (head.command == (dword)m_ourMenu)
        {
            if ((int)reserved >= 0)
            {
                if (strlen(m_selectedName))
                    strcpy(m_ourShipNames[reserved], m_selectedName);
                else
                    m_ourShipNames[reserved][0] = 0;
            }
            RefreshShipMenus();
        }
        if (head.command == (dword)m_enemyMenu)
        {
            if ((int)reserved >= 0)
            {
                if (strlen(m_selectedName))
                    strcpy(m_enemyShipNames[reserved], m_selectedName);
                else
                    m_enemyShipNames[reserved][0] = 0;
            }
            RefreshShipMenus();
        }
        if (head.command == (dword)m_fogSlider)
        {
            sprintf(Buffer, aFogD, reserved);
            (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_fogLabel, (dword)-1,
                                   aS_32, strlen(Buffer) + 1, Buffer);
        }
        if (head.command == (dword)m_windSlider)
        {
            sprintf(Buffer, aWindPowerD, reserved);
            (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_windLabel, (dword)-1,
                                   aS_33, strlen(Buffer) + 1, Buffer);
        }
        if (head.command == (dword)m_weatherSlider)
        {
            sprintf(Buffer, aWeatherS, aFair[reserved]);
            (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_weatherLabel, (dword)-1,
                                   aS_34, strlen(Buffer) + 1, Buffer);
        }
        if (head.command == (dword)m_timeSlider)
        {
            sprintf(Buffer, aTimeD00, reserved);
            (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_timeLabel, (dword)-1,
                                   aS_35, strlen(Buffer) + 1, Buffer);
        }
        if (head.command == (dword)m_ourCountSpin ||
            head.command == (dword)m_enemyCountSpin)
        {
            sprintf(Buffer, aD, reserved);
            (VAPI_EVENT_OF(g_api))(g_api, 0x38B, head.command, (dword)-1,
                                   aS_36, strlen(Buffer) + 1, Buffer);
        }
        if (head.command == (dword)m_fortSpin)
        {
            (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_fortSpin, (dword)-1,
                                   aS_37, strlen(m_forts[reserved].name) + 1,
                                   m_forts[reserved].name);
            LoadMap(m_forts[reserved].className);
        }
        if (head.command == (dword)m_nationSpin1 ||
            head.command == (dword)m_nationSpin2 ||
            head.command == (dword)m_nationSpin3)
        {
            (VAPI_EVENT_OF(g_api))(g_api, 0x38B, head.command, (dword)-1,
                                   aS_38, strlen(m_nations[reserved]) + 1,
                                   m_nations[reserved]);
        }
        if (head.command == (dword)m_windButton)
        {
            m_selectedMode = 0;
            (VAPI_EVENT_OF(g_api))(g_api, 0x385, m_windButton, (dword)-1,
                                   asc_1000EEB8, 386);
            (VAPI_EVENT_OF(g_api))(g_api, 0x385, m_ourButton, (dword)-1,
                                   asc_1000EEBC, 384);
            (VAPI_EVENT_OF(g_api))(g_api, 0x385, m_enemyButton, (dword)-1,
                                   asc_1000EEC0, 384);
        }
        if (head.command == (dword)m_ourButton)
        {
            m_selectedMode = 1;
            (VAPI_EVENT_OF(g_api))(g_api, 0x385, m_windButton, (dword)-1,
                                   asc_1000EEC4, 384);
            (VAPI_EVENT_OF(g_api))(g_api, 0x385, m_ourButton, (dword)-1,
                                   asc_1000EEC8, 386);
            (VAPI_EVENT_OF(g_api))(g_api, 0x385, m_enemyButton, (dword)-1,
                                   asc_1000EECC, 384);
        }
        if (head.command == (dword)m_enemyButton)
        {
            m_selectedMode = 2;
            (VAPI_EVENT_OF(g_api))(g_api, 0x385, m_windButton, (dword)-1,
                                   asc_1000EED0, 384);
            (VAPI_EVENT_OF(g_api))(g_api, 0x385, m_ourButton, (dword)-1,
                                   asc_1000EED4, 384);
            (VAPI_EVENT_OF(g_api))(g_api, 0x385, m_enemyButton, (dword)-1,
                                   asc_1000EED8, 386);
        }
        if (head.command == (dword)m_startButton)
        {
            BuildSaveBlock();
            dword id = g_api->v51(0);
            m_taskId = id;
            if ((int)id >= 0)
            {
                m_taskApi = g_api->v60((void *)id);
                if (m_taskApi)
                {
                    dword handle = m_taskApi->v35(aTacticlogic, 512, 0);
                    (VAPI_EVENT_OF(m_taskApi))(m_taskApi, 3000, handle, m_04,
                                               aLs, g_api, 1360, &m_save);
                }
            }
        }
        if (head.command == (dword)m_menu)
        {
            if ((dword)reserved <= 1)
            {
                (VAPI_EVENT_OF(g_api))(
                    g_api, 0x398, m_fileList, (dword)-1,
                    asc_1000EEDC, reserved == 0);
                (VAPI_EVENT_OF(g_api))(
                    g_api, 0x398, m_shipList, (dword)-1,
                    asc_1000EEE0, reserved);
            }
            if (reserved == 2 && g_extraApi)
                (VAPI_EVENT_OF(g_extraApi))(g_extraApi, 0x391, 3, m_04, 0);
        }
        if (head.command == (dword)m_saveButton)
            SaveTactic();
        break;
    }

    case 0x38F:
    {
        int value = (int)*cursor.words;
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
            if ((int)value >= 0)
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
            if ((int)value >= 0)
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

    case 0x391:
        g_started = 1;
        g_api->v49(2, (dword)g_api->v50(30));
        return 0;
    }

    return 0;
}
