#include <windows.h>
#include "face.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "TOOLS_TACTIC.h"

char aT256x256Tf_0[12] = "t256x256.tf";
char aFogD[11] = "Fog (%d%%)";
char aS_32[2] = "s";
char aWindPowerD[16] = "Wind Power (%d)";
char aS_33[2] = "s";
char aWeatherS[13] = "Weather (%s)";
char aS_34[2] = "s";
char aTimeD00[13] = "Time (%d:00)";
char aS_35[2] = "s";
char aD[3] = "%d";
char aS_36[2] = "s";
char aS_37[2] = "s";
char aS_38[2] = "s";
char asc_1000EEB8[2] = "l";
char asc_1000EEBC[2] = "l";
char asc_1000EEC0[2] = "l";
char asc_1000EEC4[2] = "l";
char asc_1000EEC8[2] = "l";
char asc_1000EECC[2] = "l";
char asc_1000EED0[2] = "l";
char asc_1000EED4[2] = "l";
char asc_1000EED8[2] = "l";
char asc_1000EEDC[2] = "l";
char asc_1000EEE0[2] = "l";

int TACTIC::LoadIslands()
{
    TACTIC_IDF idf;
    if (!idf.Open(aResourceWorlds_0))
        return 0;

    memset(m_forts, 0, sizeof(m_forts));
    int count = 0;
    while (1)
    {
        const char * name = idf.FindField(count, String1);
        if (!name)
            break;

        m_forts[count].nation = rand() % 3;
        strcpy(m_forts[count].className, name);
        strcpy(m_forts[count].name, idf.FindField(count, aClass));
        sscanf(idf.FindField(count, aNation), Format, &m_forts[count].nation);
        ++count;
    }

    idf.Close();
    return count;
}

void TACTIC::DrawShips()
{
    float v2 = (g_mapRect.bottom - g_mapRect.top) * 0.5f;
    int ourCount = 0;
    float radiusSq;
    radiusSq = v2 * v2;
    float centerX = (g_mapRect.right - g_mapRect.left) * 0.5f + g_mapRect.left;
    float centerY = v2 + g_mapRect.top;

    int ourFormation = (int)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_ourCountSpin, (dword)-1, 0);
    int enemyFormation = (int)(VAPI_EVENT_OF(g_api))(
        g_api, 0x38E, m_enemyCountSpin, (dword)-1, 0);
    int enemyCount;
    enemyCount = 0;
    for (int n1 = 0; n1 < 8; ++n1)
    {
        if (strlen(m_ourShipNames[n1]))
            ++ourCount;
    }
    for (int n2 = 0; n2 < 8; ++n2)
    {
        if (strlen(m_enemyShipNames[n2]))
            ++enemyCount;
    }

    TEXTURED_FACE shipQuad[6];
    TEXTURED_FACE marker[5];

    for (int side = 0; side < 2; ++side)
    {
        int outside = 0;
        double angle = side == 0 ? m_ourAngle : m_enemyAngle;
        float cosA = (float)cos(angle);
        float sinA = (float)sin(angle);
        int formation = side == 0 ? ourFormation : enemyFormation;
        int count = side == 0 ? ourCount : enemyCount;
        if (count > 0)
        {
            float wx = side == 0 ? m_ourX : m_enemyX;
            float wy = side == 0 ? m_ourY : m_enemyY;
            float ox = wx / g_mapScale;
            float oy = wy / g_mapScale;
            dword texture = side == 0 ? m_ourTexture : m_enemyTexture;

            int column = 0;
            for (int n3 = 0; n3 < 8; ++n3)
            {
                const char * name = side == 0 ? m_ourShipNames[n3]
                                             : m_enemyShipNames[n3];
                if (!strlen(name))
                    continue;

                int cell;
                switch (count)
                {
                case 2:
                    cell = g_formation2[formation][column];
                    break;
                case 3:
                    cell = g_formation3[formation][column];
                    break;
                case 4:
                    cell = g_formation4[formation][column];
                    break;
                case 5:
                    cell = g_formation5[formation][column];
                    break;
                case 6:
                    cell = g_formation6[formation][column];
                    break;
                case 7:
                    cell = g_formation7[formation][column];
                    break;
                case 8:
                    cell = g_formation8[formation][column];
                    break;
                default:
                    cell = 40;
                    break;
                }

                double fx = (float)(cell % 9 - 4) * 3.0f;
                double fy = (float)(cell / 9 - 4) * 3.0f;
                float rx = fy * sinA + fx * cosA;
                float ry = fy * cosA - fx * sinA;
                float scale = g_mapScale / (g_drawScale * 1.25f);
                float px = rx / scale + ox;
                float py = ry / scale + oy;

                float qpts[4];
                qpts[0] = px + centerX;
                qpts[1] = px + centerX + 1.0f;
                qpts[3] = py + centerY;
                qpts[2] = py + centerY + 1.0f;
                if (py * py + px * px <= radiusSq)
                {
                    InitQuad(shipQuad, qpts[0], qpts[1], qpts[2], qpts[3]);
                    m_service->s12(&shipQuad[0], texture);
                    m_service->s12(&shipQuad[3], texture);
                    ++column;
                }
                else
                {
                    outside = 1;
                }
            }

            if (!outside)
            {
                dword color = side == 0 ? 0x000000FF : 0x0000FF00;
                float valsB[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
                float valsA[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
                for (int mi = 0; mi < 4; ++mi)
                {
                    marker[mi].a = valsB[mi];
                    marker[mi].b = valsA[mi];
                    marker[mi].color = color;
                    marker[mi].back = 0xFF000000;
                    marker[mi].v = 0.5f;
                    marker[mi].u = 0.99999f;
                }

                float xoff[4] = { -1.0f, 1.0f, 1.0f, -1.0f };
                float yoff[4] = { -1.0f, -1.0f, 1.0f, 1.0f };
                double w = (double)g_screenWidth;
                double h = (double)g_screenHeight;
                for (int mj = 0; mj < 4; ++mj)
                {
                    double dx = xoff[mj] * 0.0235;
                    double dy = yoff[mj] * 0.0435;
                    float ry = (float)(dy * cosA - dx * sinA);
                    marker[mj].y = (float)(ry * h + oy + centerY);
                    marker[mj].x = (float)((dy * sinA + dx * cosA) * w + ox + centerX);
                }
                marker[4] = marker[0];
                m_service->s12(&marker[0], m_windTexture);
                m_service->s12(&marker[2], m_windTexture);
            }
        }
    }
}

dword TACTIC::f4(dword, dword)
{
    dword saved1;
    dword saved2;
    dword old1 = m_service->s28(0x17, &saved1);
    dword old2 = m_service->s28(0x1B, &saved2);

    m_service->s27(0x17, 8);
    m_service->s27(0x1B, 1);
    m_service->s27(0x13, 2);
    m_service->s27(0x14, 2);

    TEXTURED_FACE q[5];
    float arrB[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
    float arrA[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
    for (int i = 0; i < 4; ++i)
    {
        q[i].a = arrA[i];
        q[i].b = arrB[i];
        q[i].color = 0x00FFFFFF;
        q[i].back = 0xFF000000;
        q[i].v = 0.5f;
        q[i].u = 0.99999f;
    }

    arrA[0] = -1.0f;
    arrA[1] = -1.0f;
    arrA[2] = 1.0f;
    arrA[3] = 1.0f;
    arrB[0] = -1.0f;
    arrB[1] = 1.0f;
    arrB[2] = 1.0f;
    arrB[3] = -1.0f;

    double centerX = (g_mapRect.right - g_mapRect.left) * 0.5f + g_mapRect.left;
    double centerY = (g_mapRect.bottom - g_mapRect.top) * 0.5f + g_mapRect.top;
    double cosA = cos(m_compassAngle);
    double sinA = sin(m_compassAngle);
    float w = (float)g_screenWidth;
    float h = (float)g_screenHeight;
    for (int fi = 0; fi < 4; ++fi)
    {
        double dx = arrB[fi] * 0.0635;
        double dy = arrA[fi] * 0.0635;
        float ry = (float)(dy * cosA - dx * sinA);
        q[fi].x = (float)((dy * sinA + dx * cosA) * w + centerX);
        q[fi].y = (float)(ry * h + centerY);
    }
    q[4] = q[0];
    m_service->s12(&q[0], m_windTexture);
    m_service->s12(&q[2], m_windTexture);

    if ((dword)(VAPI_EVENT_OF(g_api))(g_api, 0x38E, m_mapRadio,
                                      (dword)-1, 0) == 1)
    {
        float factor = g_drawScale * 1.25f;
        for (int gi = 0; gi < 192; ++gi)
        {
            m_sectors[gi].a = ((m_screen[gi].a - 0.5f) * g_mapScale) / factor + 0.5f;
            m_sectors[gi].b = ((m_screen[gi].b - 0.5f) * g_mapScale) / factor + 0.5f;
        }
        m_service->s27(3, 3);
        TEXTURED_FACE * p = m_sectors;
        for (int gk = 0; gk < 64; ++gk)
        {
            m_service->s12(p, m_mapTexture);
            p += 3;
        }
        m_service->s27(3, 1);
    }

    DrawShips();
    m_service->s27(0x1B, 0);

    TEXTURED_FACE border[6];
    InitQuad(border, g_mapRect.left, g_mapRect.right,
             g_mapRect.bottom, g_mapRect.top);
    m_service->s12(&border[0], g_compassTexture);
    m_service->s12(&border[3], g_compassTexture);

    if (!old1)
        m_service->s27(0x17, saved1);
    if (!old2)
        m_service->s27(0x1B, saved2);
    return 0;
}

static inline int LoadNationsInto(TACTIC * self)
{
    TACTIC_IDF idf;
    if (!idf.Open(aResourceWorlds))
        return 0;
    memset(self->m_nations, 0, sizeof(self->m_nations));
    int i = 0;
    while (1)
    {
        const char * name = idf.FindField(i, aName);
        if (!name)
            break;
        strcpy(self->m_nations[i], name);
        ++i;
    }
    idf.Close();
    return i;
}

int TACTIC::BuildUI()
{
    memset(m_ourShipNames, 0, sizeof(m_ourShipNames));
    memset(m_enemyShipNames, 0, sizeof(m_enemyShipNames));

    m_mouseState = -1;
    m_compassAngle = 0.0f;
    m_ourX = 0.0f;
    m_ourY = 10.0f;
    m_ourAngle = 0.0f;
    m_enemyAngle = 3.141592653589793f;
    m_enemyX = 0.0f;
    m_enemyY = -10.0f;

    g_compassTexture = (int)m_service->s06(aToolbarCompasB);
    m_windTexture = m_service->s06(aToolbarWindTf);
    m_mapTexture = m_service->s06(aT256x256Tf);
    m_ourTexture = m_service->s06(aTacticOurTf);
    m_enemyTexture = m_service->s06(aTacticEnemyTf);

    m_fortCount = LoadIslands();

    int nationCount = LoadNationsInto(this);
    m_nationCount = nationCount;

    SetWidgetContext(g_api, m_04);

    CreateListControl((dword *)&m_shipList, -1, 0.0f, 30.0f, 215.0f, 540.0f,
                      aShipList, 7);
    CreateListControl((dword *)&m_fileList, -1, 0.0f, 30.0f, 215.0f, 540.0f,
                      aFilesList, 7);
    (VAPI_EVENT_OF(g_api))(g_api, 0x398, m_fileList, (dword)-1,
                           asc_1000EC40, 0);
    CreateBackgroundControl(0x40, 220.0f, 30.0f, 579.0f, 540.0f, 3);

    g_mapRect.left = (float)g_screenWidth * 0.47499999f;
    g_mapRect.right = (float)g_screenWidth * 0.79416668f;
    g_mapRect.top = (float)g_screenHeight * 0.42500001f;
    g_mapRect.bottom = (float)g_screenHeight * 0.82249999f;

    float centerX = (g_mapRect.right - g_mapRect.left) * 0.5f + g_mapRect.left;
    float centerY = (g_mapRect.bottom - g_mapRect.top) * 0.5f + g_mapRect.top;
    for (int bi = 0; bi < 192; ++bi)
    {
        m_sectors[bi].x += centerX;
        m_sectors[bi].y += centerY;
        m_sectors[bi].a += 0.5f;
        m_sectors[bi].b = 1.0f - (m_sectors[bi].b + 0.5f);
        m_screen[bi] = m_sectors[bi];
    }

    WIN32_FIND_DATAA findData;
    HANDLE find = FindFirstFileA(FileName, &findData);
    if (find != INVALID_HANDLE_VALUE)
    {
        do
        {
            (VAPI_EVENT_OF(g_api))(
                g_api, 0x38B, m_shipList, (dword)-1, aS_12,
                strlen(findData.cFileName) + 1, findData.cFileName);
        }
        while (FindNextFileA(find, &findData));
        FindClose(find);
    }

    find = FindFirstFileA(aResourceTactic, &findData);
    if (find != INVALID_HANDLE_VALUE)
    {
        do
        {
            (VAPI_EVENT_OF(g_api))(
                g_api, 0x38B, m_fileList, (dword)-1, aS_13,
                strlen(findData.cFileName) + 1, findData.cFileName);
        }
        while (FindNextFileA(find, &findData));
        FindClose(find);
    }

    CreateEditControl(-1, 410.0f, 40.0f, 200.0f, 0.0f, aTACTICSCREEN, 0x2080);
    CreateEditControl(-1, 230.0f, 70.0f, 0.0f, 0.0f, aProfileName, 0x180);
    m_profileEdit = CreateEditControl(-1, 360.0f, 65.0f, 210.0f, 30.0f, g_emptyText0, 0x882);
    m_saveButton = CreateButtonControl(-1, 600.0f, 65.0f, 100.0f, 25.0f, aSaveTactic, 386);

    m_weatherLabel = CreateEditControl(-1, 230.0f, 105.0f, 100.0f, 30.0f, g_emptyText1, 0x180);
    m_fogLabel = CreateEditControl(-1, 230.0f, 139.0f, 100.0f, 30.0f, g_emptyText2, 0x180);
    m_windLabel = CreateEditControl(-1, 520.0f, 105.0f, 100.0f, 30.0f, g_emptyText3, 0x180);
    m_timeLabel = CreateEditControl(-1, 520.0f, 139.0f, 100.0f, 30.0f, g_emptyText4, 0x180);

    CreateSliderControl((dword *)&m_weatherSlider, 0, 0, 3, -1,
                        360.0f, 100.0f, 140.0f, 30.0f, 2);
    CreateSliderControl((dword *)&m_fogSlider, 0, 0, 100, -1,
                        360.0f, 132.0f, 140.0f, 30.0f, 2);
    CreateSliderControl((dword *)&m_windSlider, 12, 0, 12, -1,
                        640.0f, 100.0f, 140.0f, 30.0f, 2);
    CreateSliderControl((dword *)&m_timeSlider, 12, 0, 23, -1,
                        640.0f, 132.0f, 140.0f, 30.0f, 2);

    CreateEditControl(-1, 230.0f, 170.0f, 0.0f, 0.0f, aSfx, 0x180);
    m_rainCheck = CreateCheckControl(-1, 360.0f, 165.0f, 0.0f, 0.0f, 386);
    m_tornadoCheck = CreateCheckControl(-1, 420.0f, 165.0f, 0.0f, 0.0f, 386);
    m_lensflareCheck = CreateCheckControl(-1, 500.0f, 165.0f, 0.0f, 0.0f, 386);

    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_rainCheck, (dword)-1,
                           aS_14, strlen(aRain) + 1, aRain_0);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_tornadoCheck, (dword)-1,
                           aS_15, strlen(aTornado) + 1, aTornado_0);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_lensflareCheck, (dword)-1,
                           aS_16, strlen(aLensflare) + 1, aLensflare_0);

    m_mapRadio = CreateRadioControl(-1, 230.0f, 190.0f, 80.0f, 50.0f, 0);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_mapRadio, (dword)-1,
                           aS_17, strlen(aOcean) + 1, aOcean_0);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_mapRadio, (dword)-1,
                           aS_18, strlen(aIsland) + 1, aIsland_0);

    CreateSpinControl((dword *)&m_fortSpin, 0, 0, m_fortCount - 1, -1,
                      320.0f, 204.0f, 180.0f, 24.0f, 29186);
    CreateEditControl(-1, 520.0f, 210.0f, 0.0f, 0.0f, aFortNation, 0x180);
    CreateSpinControl((dword *)&m_nationSpin1, 0, 0, m_nationCount - 1, -1,
                      620.0f, 204.0f, 160.0f, 24.0f, 29186);
    CreateEditControl(-1, 265.0f, 250.0f, 0.0f, 0.0f, aOurShips, 0x180);
    CreateEditControl(-1, 635.0f, 250.0f, 0.0f, 0.0f, aEnemyShips, 0x180);
    CreateSpinControl((dword *)&m_nationSpin2, 0, 0, m_nationCount - 1, -1,
                      230.0f, 270.0f, 140.0f, 24.0f, 29186);
    CreateSpinControl((dword *)&m_nationSpin3, 1, 0, m_nationCount - 1, -1,
                      640.0f, 270.0f, 140.0f, 24.0f, 29186);
    CreateSpinControl((dword *)&m_ourCountSpin, 0, 0, 5, -1,
                      230.0f, 295.0f, 140.0f, 24.0f, 29186);
    CreateSpinControl((dword *)&m_enemyCountSpin, 0, 0, 5, -1,
                      640.0f, 295.0f, 140.0f, 24.0f, 29186);

    CreateVMenuControl((dword *)&m_ourMenu, -1, 230.0f, 320.0f,
                       140.0f, 144.0f, 130);
    CreateVMenuControl((dword *)&m_enemyMenu, -1, 640.0f, 320.0f,
                       140.0f, 144.0f, 130);

    m_windButton = CreateButtonControl(-1, 430.0f, 230.0f, 190.0f, 30.0f, aWind, 386);
    m_ourButton = CreateButtonControl(-1, 490.0f, 230.0f, 190.0f, 30.0f, aOur, 384);
    m_enemyButton = CreateButtonControl(-1, 540.0f, 230.0f, 190.0f, 30.0f, aEnemy, 384);

    m_selectedMode = 0;
    for (int mi = 0; mi < 8; ++mi)
    {
        (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_ourMenu, (dword)-1,
                               aS_19, 2, asc_1000ED2C);
        (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_enemyMenu, (dword)-1,
                               aS_20, 2, asc_1000ED34);
    }

    CreateHMenuControl((dword *)&m_menu, -1, 0.0f, 0.0f, 799.0f, 25.0f, 3);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_menu, (dword)-1,
                           aS_21, strlen(aFilesList_0) + 1, aFilesList_1);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_menu, (dword)-1,
                           aS_22, strlen(aShipsList) + 1, aShipsList_0);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_menu, (dword)-1,
                           aS_23, strlen(aExit) + 1, aExit_0);

    CreateEditControl(-1, 230.0f, 475.0f, 0.0f, 0.0f, aYourTask, 0x180);
    m_taskRadio = CreateRadioControl(-1, 250.0f, 490.0f, 160.0f, 50.0f, 128);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_taskRadio, (dword)-1,
                           aS_24, strlen(aKillEmAll_0) + 1, aKillEmAll);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_taskRadio, (dword)-1,
                           aS_25, strlen(aKillFort) + 1, aKillFort_0);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_taskRadio, (dword)-1,
                           aS_26, strlen(aKillEnemyShips) + 1,
                           aKillEnemyShips_0);
    (VAPI_EVENT_OF(g_api))(g_api, 0x38B, m_taskRadio, (dword)-1,
                           aS_27, strlen(aAbordage) + 1, aAbordage_0);

    m_startButton = CreateButtonControl(-1, 650.0f, 505.0f, 100.0f, 25.0f, aStartEngine, 386);
    return 1;
}
