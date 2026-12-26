#include <windows.h>
#include "face.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "TOOLS_TACTIC.h"

char g_strMapLoadTexturePath[12] = "t256x256.tf";
char g_strFogFormat[11] = "Fog (%d%%)";
char g_strFogLabelTextProp[2] = "s";
char g_strWindPowerFormat[16] = "Wind Power (%d)";
char g_strWindLabelTextProp[2] = "s";
char g_strWeatherFormat[13] = "Weather (%s)";
char g_strWeatherLabelTextProp[2] = "s";
char g_strTimeFormat[13] = "Time (%d:00)";
char g_strTimeLabelTextProp[2] = "s";
char g_strCountFormat[3] = "%d";
char g_strCountLabelTextProp[2] = "s";
char g_strFortNameTextProp[2] = "s";
char g_strNationNameTextProp[2] = "s";
char g_strWindButtonActiveStyleProp[2] = "l";
char g_strOurButtonInactiveStyleProp1[2] = "l";
char g_strEnemyButtonInactiveStyleProp1[2] = "l";
char g_strWindButtonInactiveStyleProp1[2] = "l";
char g_strOurButtonActiveStyleProp[2] = "l";
char g_strEnemyButtonInactiveStyleProp2[2] = "l";
char g_strWindButtonInactiveStyleProp2[2] = "l";
char g_strOurButtonInactiveStyleProp2[2] = "l";
char g_strEnemyButtonActiveStyleProp[2] = "l";
char g_strFileListVisibleProp[2] = "l";
char g_strShipListVisibleProp[2] = "l";

int TACTIC::LoadIslands()
{
    IDF idf;
    if (!idf.Open(g_strIslandsWorldsIdfPath))
        return 0;

    memset(m_forts, 0, sizeof(m_forts));
    int count = 0;
    while (1)
    {
        const char *name = idf.FindField(count, g_strIslandClassNameField);
        if (!name)
            break;

        m_forts[count].nation = rand() % 3;
        strcpy(m_forts[count].className, name);
        strcpy(m_forts[count].name, idf.FindField(count, g_strIslandDisplayNameField));
        sscanf(idf.FindField(count, g_strIslandNationField), g_strIntegerScanFormat, &m_forts[count].nation);
        ++count;
    }

    idf.Close();
    return count;
}

void TACTIC::DrawShips()
{
    float halfHeight = (g_mapRect.bottom - g_mapRect.top) * 0.5f;
    float radiusSq;
    radiusSq = halfHeight * halfHeight;
    float centerX = (g_mapRect.right - g_mapRect.left) * 0.5f + g_mapRect.left;
    float centerY = halfHeight + g_mapRect.top;

    int ourFormation = (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_ourCountSpin, 0xFFFFFFFF, 0);
    int enemyFormation = (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_enemyCountSpin, 0xFFFFFFFF, 0);
    int ourCount = 0;
    int enemyCount = 0;
    for (int ourShipIndex = 0; ourShipIndex < 8; ++ourShipIndex)
    {
        if (strlen(m_ourShipNames[ourShipIndex]))
            ++ourCount;
    }
    for (int enemyShipIndex = 0; enemyShipIndex < 8; ++enemyShipIndex)
    {
        if (strlen(m_enemyShipNames[enemyShipIndex]))
            ++enemyCount;
    }

    TEXTURED_FACE shipQuad[6];
    TEXTURED_FACE marker[5];

    for (int side = 0; side < 2; ++side)
    {
        int outOfBounds = 0;
        double angle = side == 0 ? m_ourAngle : m_enemyAngle;
        float cosAngle = (float)cos(angle);
        float sinAngle = (float)sin(angle);
        int formation = side == 0 ? ourFormation : enemyFormation;
        int count = side == 0 ? ourCount : enemyCount;
        if (count > 0)
        {
            float worldX = side == 0 ? m_ourX : m_enemyX;
            float worldY = side == 0 ? m_ourY : m_enemyY;
            float originX = worldX / g_mapScale;
            float originY = worldY / g_mapScale;
            dword texture = side == 0 ? m_ourTexture : m_enemyTexture;

            int column = 0;
            for (int shipNameIndex = 0; shipNameIndex < 8; ++shipNameIndex)
            {
                const char *name = side == 0 ? m_ourShipNames[shipNameIndex] : m_enemyShipNames[shipNameIndex];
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

                float gridX = (float)(cell % 9 - 4) * 3.0f;
                float gridY = (float)(cell / 9 - 4) * 3.0f;
                float rotatedY = gridY * cosAngle - gridX * sinAngle;
                float scale = g_mapScale / (g_drawScale * 1.25f);
                float rotatedX = gridY * sinAngle + gridX * cosAngle;
                float pixelX = rotatedX / scale + originX;
                float pixelY = rotatedY / scale + originY;
                RECT_F quadCoords;
                quadCoords.left = pixelX + centerX;
                quadCoords.right = pixelX + centerX + 1.0f;
                quadCoords.top = pixelY + centerY;
                quadCoords.bottom = pixelY + centerY + 1.0f;
                if ((rotatedY / scale + originY) * (rotatedY / scale + originY)
                        + (rotatedX / scale + originX) * (rotatedX / scale + originX)
                    > radiusSq)
                {
                    outOfBounds = 1;
                }
                else
                {
                    InitQuad(shipQuad, quadCoords);
                    m_service->DrawProjectedTriangles((dword)&shipQuad[0], texture);
                    m_service->DrawProjectedTriangles((dword)&shipQuad[3], texture);
                    ++column;
                }
            }

            if (!outOfBounds)
            {
                dword color = side == 0 ? 0x000000FF : 0x0000FF00;
                float markerACoords[4] = {0.0f, 1.0f, 1.0f, 0.0f};
                float markerBCoords[4] = {0.0f, 0.0f, 1.0f, 1.0f};
                for (int markerIndex = 0; markerIndex < 4; ++markerIndex)
                {
                    marker[markerIndex].a = markerACoords[markerIndex];
                    marker[markerIndex].b = markerBCoords[markerIndex];
                    marker[markerIndex].color = color;
                    marker[markerIndex].back = 0xFF000000;
                    marker[markerIndex].v = 0.5f;
                    marker[markerIndex].u = 0.99999f;
                }

                float cornerXOffsets[4] = {-1.0f, 1.0f, 1.0f, -1.0f};
                float cornerYOffsets[4] = {-1.0f, -1.0f, 1.0f, 1.0f};
                double screenWidth = (double)g_screenWidth;
                double screenHeight = (double)g_screenHeight;
                for (int cornerIndex = 0; cornerIndex < 4; ++cornerIndex)
                {
                    float offsetX = cornerXOffsets[cornerIndex] * 0.0235;
                    float offsetY = cornerYOffsets[cornerIndex] * 0.0435;
                    float rotatedY = (float)(offsetY * cosAngle - offsetX * sinAngle);
                    marker[cornerIndex].x =
                        (float)((offsetY * sinAngle + offsetX * cosAngle) * screenWidth + originX + centerX);
                    marker[cornerIndex].y = (float)(rotatedY * screenHeight + originY + centerY);
                }
                marker[4] = marker[0];
                m_service->DrawProjectedTriangles((dword)&marker[0], m_windTexture);
                m_service->DrawProjectedTriangles((dword)&marker[2], m_windTexture);
            }
        }
    }
}

long TACTIC::Realize(dword, long)
{
    dword savedState17;
    dword savedState1B;
    dword state17Set = m_service->GetRenderState(RENDER_STATE_ZFUNC, (dword)&savedState17);
    dword state1BSet = m_service->GetRenderState(RENDER_STATE_ALPHABLENDENABLE, (dword)&savedState1B);

    m_service->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_ALWAYS);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);

    TEXTURED_FACE windFaces[5];
    float cornerYOffsets[4] = {0.0f, 1.0f, 1.0f, 0.0f};
    float cornerXOffsets[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    for (int windFaceIndex = 0; windFaceIndex < 4; ++windFaceIndex)
    {
        windFaces[windFaceIndex].a = cornerYOffsets[windFaceIndex];
        windFaces[windFaceIndex].b = cornerXOffsets[windFaceIndex];
        windFaces[windFaceIndex].color = 0x00FFFFFF;
        windFaces[windFaceIndex].back = 0xFF000000;
        windFaces[windFaceIndex].v = 0.5f;
        windFaces[windFaceIndex].u = 0.99999f;
    }

    cornerXOffsets[0] = -1.0f;
    cornerXOffsets[1] = 1.0f;
    cornerXOffsets[2] = 1.0f;
    cornerXOffsets[3] = -1.0f;
    cornerYOffsets[0] = -1.0f;
    cornerYOffsets[1] = -1.0f;
    cornerYOffsets[2] = 1.0f;
    cornerYOffsets[3] = 1.0f;

    double centerX = (g_mapRect.right - g_mapRect.left) * 0.5f + g_mapRect.left;
    double centerY = (g_mapRect.bottom - g_mapRect.top) * 0.5f + g_mapRect.top;
    double cosAngle = cos(m_compassAngle);
    double sinAngle = sin(m_compassAngle);
    float screenWidth = (float)g_screenWidth;
    float screenHeight = (float)g_screenHeight;
    for (int cornerIndex = 0; cornerIndex < 4; ++cornerIndex)
    {
        double offsetY = cornerYOffsets[cornerIndex] * 0.0635;
        double offsetX = cornerXOffsets[cornerIndex] * 0.0635;
        float rotatedY = (float)(offsetY * cosAngle - offsetX * sinAngle);
        windFaces[cornerIndex].x = (float)((offsetY * sinAngle + offsetX * cosAngle) * screenWidth + centerX);
        windFaces[cornerIndex].y = (float)(rotatedY * screenHeight + centerY);
    }
    windFaces[4] = windFaces[0];
    m_service->DrawProjectedTriangles((dword)&windFaces[0], m_windTexture);
    m_service->DrawProjectedTriangles((dword)&windFaces[2], m_windTexture);

    if ((dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38E, m_mapRadio, 0xFFFFFFFF, 0) == 1)
    {
        float mapFactor = g_drawScale * 1.25f;
        for (int sectorIndex = 0; sectorIndex < 192; ++sectorIndex)
        {
            m_sectors[sectorIndex].a = ((m_screen[sectorIndex].a - 0.5f) * g_mapScale) / mapFactor + 0.5f;
            m_sectors[sectorIndex].b = ((m_screen[sectorIndex].b - 0.5f) * g_mapScale) / mapFactor + 0.5f;
        }
        m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_CLAMP);
        TEXTURED_FACE *sector = m_sectors;
        for (int drawIndex = 0; drawIndex < 64; ++drawIndex)
        {
            m_service->DrawProjectedTriangles((dword)sector, m_mapTexture);
            sector += 3;
        }
        m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_WRAP);
    }

    DrawShips();
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);

    TEXTURED_FACE mapBorder[6];
    InitQuad(mapBorder, g_mapRect);
    m_service->DrawProjectedTriangles((dword)&mapBorder[0], g_compassTexture);
    m_service->DrawProjectedTriangles((dword)&mapBorder[3], g_compassTexture);

    if (!state17Set)
        m_service->SetRenderState(RENDER_STATE_ZFUNC, savedState17);
    if (!state1BSet)
        m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, savedState1B);
    return 0;
}

static inline int LoadNationsInto(TACTIC *self)
{
    IDF idf;
    if (!idf.Open(g_strNationsWorldsIdfPath))
        return 0;
    memset(self->m_nations, 0, sizeof(self->m_nations));
    int nationIndex = 0;
    while (1)
    {
        const char *name = idf.FindField(nationIndex, g_strNationNameField);
        if (!name)
            break;
        strcpy(self->m_nations[nationIndex], name);
        ++nationIndex;
    }
    idf.Close();
    return nationIndex;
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

    g_compassTexture = (int)m_service->LoadTextureResource((dword)g_strCompassTexturePath);
    m_windTexture = m_service->LoadTextureResource((dword)g_strWindTexturePath);
    m_mapTexture = m_service->LoadTextureResource((dword)g_strMapTexturePath);
    m_ourTexture = m_service->LoadTextureResource((dword)g_strOurTexturePath);
    m_enemyTexture = m_service->LoadTextureResource((dword)g_strEnemyTexturePath);

    m_fortCount = LoadIslands();

    int nationCount = LoadNationsInto(this);
    m_nationCount = nationCount;

    SetWidgetContext(g_api, m_id);

    CreateListControl((dword *)&m_shipList, -1, 0.0f, 30.0f, 215.0f, 540.0f, g_strShipListTitle, 7);
    CreateListControl((dword *)&m_fileList, -1, 0.0f, 30.0f, 215.0f, 540.0f, g_strFileListTitle, 7);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x398, m_fileList, 0xFFFFFFFF, g_strFileListSelectionProp, 0);
    CreateBackgroundControl(0x40, 220.0f, 30.0f, 579.0f, 540.0f, 3);

    g_mapRect.left = (float)g_screenWidth * 0.47499999f;
    g_mapRect.right = (float)g_screenWidth * 0.79416668f;
    g_mapRect.top = (float)g_screenHeight * 0.42500001f;
    g_mapRect.bottom = (float)g_screenHeight * 0.82249999f;

    float centerX = (g_mapRect.right - g_mapRect.left) * 0.5f + g_mapRect.left;
    float centerY = (g_mapRect.bottom - g_mapRect.top) * 0.5f + g_mapRect.top;
    for (int sectorIndex = 0; sectorIndex < 192; ++sectorIndex)
    {
        m_sectors[sectorIndex].x += centerX;
        m_sectors[sectorIndex].y += centerY;
        m_sectors[sectorIndex].a += 0.5f;
        m_sectors[sectorIndex].b = 1.0f - (m_sectors[sectorIndex].b + 0.5f);
        m_screen[sectorIndex] = m_sectors[sectorIndex];
    }

    WIN32_FIND_DATAA findData;
    HANDLE findHandle = FindFirstFileA(g_strShipFilesFilter, &findData);
    if (findHandle != INVALID_HANDLE_VALUE)
    {
        do
        {
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_shipList, 0xFFFFFFFF, g_strShipListTextProp,
                                          strlen(findData.cFileName) + 1, findData.cFileName);
        } while (FindNextFileA(findHandle, &findData));
        FindClose(findHandle);
    }

    findHandle = FindFirstFileA(g_strTacticFilesFilter, &findData);
    if (findHandle != INVALID_HANDLE_VALUE)
    {
        do
        {
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_fileList, 0xFFFFFFFF, g_strTacticListTextProp,
                                          strlen(findData.cFileName) + 1, findData.cFileName);
        } while (FindNextFileA(findHandle, &findData));
        FindClose(findHandle);
    }

    CreateEditControl(-1, 410.0f, 40.0f, 200.0f, 0.0f, g_strTacticScreenTitle, 0x2080);
    CreateEditControl(-1, 230.0f, 70.0f, 0.0f, 0.0f, g_strProfileNameLabel, 0x180);
    m_profileEdit = CreateEditControl(-1, 360.0f, 65.0f, 210.0f, 30.0f, g_emptyText0, 0x882);
    m_saveButton = CreateButtonControl(-1, 600.0f, 65.0f, 100.0f, 25.0f, g_strSaveTacticLabel, 386);

    m_weatherLabel = CreateEditControl(-1, 230.0f, 105.0f, 100.0f, 30.0f, g_emptyText1, 0x180);
    m_fogLabel = CreateEditControl(-1, 230.0f, 139.0f, 100.0f, 30.0f, g_emptyText2, 0x180);
    m_windLabel = CreateEditControl(-1, 520.0f, 105.0f, 100.0f, 30.0f, g_emptyText3, 0x180);
    m_timeLabel = CreateEditControl(-1, 520.0f, 139.0f, 100.0f, 30.0f, g_emptyText4, 0x180);

    CreateSliderControl((dword *)&m_weatherSlider, 0, 0, 3, -1, 360.0f, 100.0f, 140.0f, 30.0f, 2);
    CreateSliderControl((dword *)&m_fogSlider, 0, 0, 100, -1, 360.0f, 132.0f, 140.0f, 30.0f, 2);
    CreateSliderControl((dword *)&m_windSlider, 12, 0, 12, -1, 640.0f, 100.0f, 140.0f, 30.0f, 2);
    CreateSliderControl((dword *)&m_timeSlider, 12, 0, 23, -1, 640.0f, 132.0f, 140.0f, 30.0f, 2);

    CreateEditControl(-1, 230.0f, 170.0f, 0.0f, 0.0f, g_strSfxLabel, 0x180);
    m_rainCheck = CreateCheckControl(-1, 360.0f, 165.0f, 0.0f, 0.0f, 386);
    m_tornadoCheck = CreateCheckControl(-1, 420.0f, 165.0f, 0.0f, 0.0f, 386);
    m_lensflareCheck = CreateCheckControl(-1, 500.0f, 165.0f, 0.0f, 0.0f, 386);

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_rainCheck, 0xFFFFFFFF, g_strRainLabelProp, strlen(g_strRainLabel) + 1,
                                  g_strRainDisplayLabel);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_tornadoCheck, 0xFFFFFFFF, g_strTornadoLabelProp,
                                  strlen(g_strTornadoLabel) + 1, g_strTornadoDisplayLabel);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_lensflareCheck, 0xFFFFFFFF, g_strLensflareLabelProp,
                                  strlen(g_strLensflareLabel) + 1, g_strLensflareDisplayLabel);

    m_mapRadio = CreateRadioControl(-1, 230.0f, 190.0f, 80.0f, 50.0f, 0);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_mapRadio, 0xFFFFFFFF, g_strOceanLabelProp, strlen(g_strOceanLabel) + 1,
                                  g_strOceanDisplayLabel);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_mapRadio, 0xFFFFFFFF, g_strIslandLabelProp,
                                  strlen(g_strIslandLabel) + 1, g_strIslandDisplayLabel);

    CreateSpinControl((dword *)&m_fortSpin, 0, 0, m_fortCount - 1, -1, 320.0f, 204.0f, 180.0f, 24.0f, 29186);
    CreateEditControl(-1, 520.0f, 210.0f, 0.0f, 0.0f, g_strFortNationLabel, 0x180);
    CreateSpinControl((dword *)&m_nationSpin1, 0, 0, m_nationCount - 1, -1, 620.0f, 204.0f, 160.0f, 24.0f, 29186);
    CreateEditControl(-1, 265.0f, 250.0f, 0.0f, 0.0f, g_strOurShipsLabel, 0x180);
    CreateEditControl(-1, 635.0f, 250.0f, 0.0f, 0.0f, g_strEnemyShipsLabel, 0x180);
    CreateSpinControl((dword *)&m_nationSpin2, 0, 0, m_nationCount - 1, -1, 230.0f, 270.0f, 140.0f, 24.0f, 29186);
    CreateSpinControl((dword *)&m_nationSpin3, 1, 0, m_nationCount - 1, -1, 640.0f, 270.0f, 140.0f, 24.0f, 29186);
    CreateSpinControl((dword *)&m_ourCountSpin, 0, 0, 5, -1, 230.0f, 295.0f, 140.0f, 24.0f, 29186);
    CreateSpinControl((dword *)&m_enemyCountSpin, 0, 0, 5, -1, 640.0f, 295.0f, 140.0f, 24.0f, 29186);

    CreateVMenuControl((dword *)&m_ourMenu, -1, 230.0f, 320.0f, 140.0f, 144.0f, 130);
    CreateVMenuControl((dword *)&m_enemyMenu, -1, 640.0f, 320.0f, 140.0f, 144.0f, 130);

    m_windButton = CreateButtonControl(-1, 430.0f, 230.0f, 190.0f, 30.0f, g_strWindButtonLabel, 386);
    m_ourButton = CreateButtonControl(-1, 490.0f, 230.0f, 190.0f, 30.0f, g_strOurButtonLabel, 384);
    m_enemyButton = CreateButtonControl(-1, 540.0f, 230.0f, 190.0f, 30.0f, g_strEnemyButtonLabel, 384);

    m_selectedMode = 0;
    for (int menuIndex = 0; menuIndex < 8; ++menuIndex)
    {
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_ourMenu, 0xFFFFFFFF, g_strOurMenuTextProp, 2,
                                      g_strOurMenuItemBlank);
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_enemyMenu, 0xFFFFFFFF, g_strEnemyMenuTextProp, 2,
                                      g_strEnemyMenuItemBlank);
    }

    CreateHMenuControl((dword *)&m_menu, -1, 0.0f, 0.0f, 799.0f, 25.0f, 3);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_menu, 0xFFFFFFFF, g_strMenuTextProp, strlen(g_strFilesMenuTitle) + 1,
                                  g_strFilesMenuItemText);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_menu, 0xFFFFFFFF, g_strShipsMenuTextProp,
                                  strlen(g_strShipsMenuTitle) + 1, g_strShipsMenuItemText);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_menu, 0xFFFFFFFF, g_strExitMenuTextProp,
                                  strlen(g_strExitMenuTitle) + 1, g_strExitMenuItemText);

    CreateEditControl(-1, 230.0f, 475.0f, 0.0f, 0.0f, g_strYourTaskLabel, 0x180);
    m_taskRadio = CreateRadioControl(-1, 250.0f, 490.0f, 160.0f, 50.0f, 128);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_taskRadio, 0xFFFFFFFF, g_strKillEmAllTaskProp,
                                  strlen(g_strKillEmAllTaskTitle) + 1, g_strKillEmAllTaskItemText);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_taskRadio, 0xFFFFFFFF, g_strKillFortTaskProp,
                                  strlen(g_strKillFortTaskTitle) + 1, g_strKillFortTaskItemText);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_taskRadio, 0xFFFFFFFF, g_strKillEnemyShipsTaskProp,
                                  strlen(g_strKillEnemyShipsTaskTitle) + 1, g_strKillEnemyShipsTaskItemText);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, 0x38B, m_taskRadio, 0xFFFFFFFF, g_strAbordageTaskProp,
                                  strlen(g_strAbordageTaskTitle) + 1, g_strAbordageTaskItemText);

    m_startButton = CreateButtonControl(-1, 650.0f, 505.0f, 100.0f, 25.0f, g_strStartEngineLabel, 386);
    return 1;
}
