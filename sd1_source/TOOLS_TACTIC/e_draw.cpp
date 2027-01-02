#include <windows.h>
#include "face.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "TOOLS_TACTIC.h"

int TACTIC::LoadIslands()
{
    IDF idf;
    if (!idf.Open("RESOURCE\\WORLDS\\islands.idf"))
        return 0;

    memset(m_forts, 0, sizeof(m_forts));
    int islandCount = 0;
    while (islandCount < TACTIC_FORT_COUNT)
    {
        const char *nameField = idf.FindField(islandCount, "name");
        if (!nameField)
        {
            break;
        }

        m_forts[islandCount].nation = rand() % 3;
        const char *classField = idf.FindField(islandCount, "class");
        strncpy(m_forts[islandCount].className, nameField, TACTIC_FORT_CLASS_NAME_CAPACITY - 1);
        m_forts[islandCount].className[TACTIC_FORT_CLASS_NAME_CAPACITY - 1] = 0;
        strncpy(m_forts[islandCount].name, classField ? classField : "", TACTIC_FORT_NAME_CAPACITY - 1);
        m_forts[islandCount].name[TACTIC_FORT_NAME_CAPACITY - 1] = 0;
        const char *nationField = idf.FindField(islandCount, "nation");
        if (nationField)
        {
            sscanf(nationField, "%d", &m_forts[islandCount].nation);
        }
        ++islandCount;
    }

    idf.Close();
    return islandCount;
}

void TACTIC::DrawShips()
{
    float halfHeight = (g_mapRect.bottom - g_mapRect.top) * 0.5f;
    float radiusSq;
    radiusSq = halfHeight * halfHeight;
    float centerX = (g_mapRect.right - g_mapRect.left) * 0.5f + g_mapRect.left;
    float centerY = halfHeight + g_mapRect.top;

    int ourFormation = (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_ourCountSpin, -1, 0);
    int enemyFormation = (int)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_enemyCountSpin, -1, 0);
    int ourCount = 0;
    int enemyCount = 0;
    for (int ourShipIndex = 0; ourShipIndex < TACTIC_SHIP_COUNT_PER_SIDE; ++ourShipIndex)
    {
        if (strlen(m_ourShipNames[ourShipIndex]))
            ++ourCount;
    }
    for (int enemyShipIndex = 0; enemyShipIndex < TACTIC_SHIP_COUNT_PER_SIDE; ++enemyShipIndex)
    {
        if (strlen(m_enemyShipNames[enemyShipIndex]))
            ++enemyCount;
    }

    TEXTURED_FACE shipQuad[TEXTURED_QUAD_FACE_COUNT];
    TEXTURED_FACE marker[5];

    for (int side = 0; side < 2; ++side)
    {
        int outOfBounds = 0;
        double angle = side == 0 ? m_ourAngle : m_enemyAngle;
        float cosAngle = (float)cos(angle);
        float sinAngle = (float)sin(angle);
        int formation = side == 0 ? ourFormation : enemyFormation;
        int shipCount = side == 0 ? ourCount : enemyCount;
        if (shipCount > 0)
        {
            float worldX = side == 0 ? m_ourX : m_enemyX;
            float worldY = side == 0 ? m_ourY : m_enemyY;
            float originX = worldX / g_mapScale;
            float originY = worldY / g_mapScale;
            dword texture = side == 0 ? m_ourTexture : m_enemyTexture;

            int column = 0;
            for (int shipNameIndex = 0; shipNameIndex < TACTIC_SHIP_COUNT_PER_SIDE; ++shipNameIndex)
            {
                const char *name = side == 0 ? m_ourShipNames[shipNameIndex] : m_enemyShipNames[shipNameIndex];
                if (!strlen(name))
                    continue;

                int cell;
                switch (shipCount)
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
                float markerACoords[TACTIC_MARKER_COORD_COUNT] = {0.0f, 1.0f, 1.0f, 0.0f};
                float markerBCoords[TACTIC_MARKER_COORD_COUNT] = {0.0f, 0.0f, 1.0f, 1.0f};
                for (int markerIndex = 0; markerIndex < (int)(TACTIC_MARKER_COORD_COUNT); ++markerIndex)
                {
                    marker[markerIndex].a = markerACoords[markerIndex];
                    marker[markerIndex].b = markerBCoords[markerIndex];
                    marker[markerIndex].color = color;
                    marker[markerIndex].back = 0xFF000000;
                    marker[markerIndex].v = 0.5f;
                    marker[markerIndex].u = 0.99999f;
                }

                float cornerXOffsets[TACTIC_CORNER_OFFSET_COUNT] = {-1.0f, 1.0f, 1.0f, -1.0f};
                float cornerYOffsets[TACTIC_CORNER_OFFSET_COUNT] = {-1.0f, -1.0f, 1.0f, 1.0f};
                double screenWidth = (double)g_screenWidth;
                double screenHeight = (double)g_screenHeight;
                for (int cornerIndex = 0; cornerIndex < (int)(TACTIC_CORNER_OFFSET_COUNT); ++cornerIndex)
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

long TACTIC::Realize(dword DeltaTime, long viewportCode)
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
    float cornerYOffsets[TACTIC_CORNER_OFFSET_COUNT] = {0.0f, 1.0f, 1.0f, 0.0f};
    float cornerXOffsets[TACTIC_CORNER_OFFSET_COUNT] = {0.0f, 0.0f, 1.0f, 1.0f};
    for (int windFaceIndex = 0; windFaceIndex < (int)(TACTIC_CORNER_OFFSET_COUNT); ++windFaceIndex)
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
    for (int cornerIndex = 0; cornerIndex < (int)(TACTIC_CORNER_OFFSET_COUNT); ++cornerIndex)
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

    if ((dword)(VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_GET_VALUE, m_mapRadio, -1, 0) == 1)
    {
        float mapFactor = g_drawScale * 1.25f;
        for (int sectorIndex = 0; sectorIndex < (int)(TACTIC_SECTOR_FACE_COUNT); ++sectorIndex)
        {
            m_sectors[sectorIndex].a = ((m_screen[sectorIndex].a - 0.5f) * g_mapScale) / mapFactor + 0.5f;
            m_sectors[sectorIndex].b = ((m_screen[sectorIndex].b - 0.5f) * g_mapScale) / mapFactor + 0.5f;
        }
        m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_CLAMP);
        TEXTURED_FACE *sector = m_sectors;
        for (int drawIndex = 0; drawIndex < (int)(TACTIC_SECTOR_FACE_COUNT) / TACTIC_SECTOR_TRIANGLE_FACE_COUNT;
             ++drawIndex)
        {
            m_service->DrawProjectedTriangles((dword)sector, m_mapTexture);
            sector += TACTIC_SECTOR_TRIANGLE_FACE_COUNT;
        }
        m_service->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_WRAP);
    }

    DrawShips();
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);

    TEXTURED_FACE mapBorder[TEXTURED_QUAD_FACE_COUNT];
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
    if (!idf.Open("RESOURCE\\WORLDS\\nations.idf"))
        return 0;
    memset(self->m_nations, 0, sizeof(self->m_nations));
    int nationIndex = 0;
    while (nationIndex < TACTIC_NATION_CAPACITY)
    {
        const char *name = idf.FindField(nationIndex, "name");
        if (!name)
            break;
        strncpy(self->m_nations[nationIndex], name, TACTIC_NATION_NAME_CAPACITY - 1);
        self->m_nations[nationIndex][TACTIC_NATION_NAME_CAPACITY - 1] = 0;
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

    g_compassTexture = (int)m_service->LoadTextureResource((dword) "toolbar\\compas-best.tf");
    m_windTexture = m_service->LoadTextureResource((dword) "toolbar\\wind.tf");
    m_mapTexture = m_service->LoadTextureResource((dword) "t256x256.tf");
    m_ourTexture = m_service->LoadTextureResource((dword) "tactic-our.tf");
    m_enemyTexture = m_service->LoadTextureResource((dword) "tactic-enemy.tf");

    m_fortCount = LoadIslands();

    int nationCount = LoadNationsInto(this);
    m_nationCount = nationCount;

    SetWidgetContext(g_api, m_id);

    CreateListControl((dword *)&m_shipList, -1, 0.0f, 30.0f, 215.0f, 540.0f, "Ship List", 7);
    CreateListControl((dword *)&m_fileList, -1, 0.0f, 30.0f, 215.0f, 540.0f, "Files List", 7);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_ENABLED, m_fileList, -1, "l", 0);
    CreateBackgroundControl(0x40, 220.0f, 30.0f, 579.0f, 540.0f, 3);

    g_mapRect.left = (float)g_screenWidth * 0.47499999f;
    g_mapRect.right = (float)g_screenWidth * 0.79416668f;
    g_mapRect.top = (float)g_screenHeight * 0.42500001f;
    g_mapRect.bottom = (float)g_screenHeight * 0.82249999f;

    float centerX = (g_mapRect.right - g_mapRect.left) * 0.5f + g_mapRect.left;
    float centerY = (g_mapRect.bottom - g_mapRect.top) * 0.5f + g_mapRect.top;
    for (int sectorIndex = 0; sectorIndex < (int)(TACTIC_SECTOR_FACE_COUNT); ++sectorIndex)
    {
        m_sectors[sectorIndex].x += centerX;
        m_sectors[sectorIndex].y += centerY;
        m_sectors[sectorIndex].a += 0.5f;
        m_sectors[sectorIndex].b = 1.0f - (m_sectors[sectorIndex].b + 0.5f);
        m_screen[sectorIndex] = m_sectors[sectorIndex];
    }

    WIN32_FIND_DATAA findData;
    HANDLE findHandle = FindFirstFileA("RESOURCE\\SHIPS\\*.shp", &findData);
    if (findHandle != INVALID_HANDLE_VALUE)
    {
        do
        {
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_shipList, -1, "s",
                                          strlen(findData.cFileName) + 1, findData.cFileName);
        } while (FindNextFileA(findHandle, &findData));
        FindClose(findHandle);
    }

    findHandle = FindFirstFileA("RESOURCE\\TACTICS\\*.tct", &findData);
    if (findHandle != INVALID_HANDLE_VALUE)
    {
        do
        {
            (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_fileList, -1, "s",
                                          strlen(findData.cFileName) + 1, findData.cFileName);
        } while (FindNextFileA(findHandle, &findData));
        FindClose(findHandle);
    }

    CreateEditControl(-1, 410.0f, 40.0f, 200.0f, 0.0f, "T A C T I C  S C R E E N", 0x2080);
    CreateEditControl(-1, 230.0f, 70.0f, 0.0f, 0.0f, "Profile name:", 0x180);
    m_profileEdit = CreateEditControl(-1, 360.0f, 65.0f, 210.0f, 30.0f, g_emptyText0, 0x882);
    m_saveButton = CreateButtonControl(-1, 600.0f, 65.0f, 100.0f, 25.0f, "Save tactic", 386);

    m_weatherLabel = CreateEditControl(-1, 230.0f, 105.0f, 100.0f, 30.0f, g_emptyText1, 0x180);
    m_fogLabel = CreateEditControl(-1, 230.0f, 139.0f, 100.0f, 30.0f, g_emptyText2, 0x180);
    m_windLabel = CreateEditControl(-1, 520.0f, 105.0f, 100.0f, 30.0f, g_emptyText3, 0x180);
    m_timeLabel = CreateEditControl(-1, 520.0f, 139.0f, 100.0f, 30.0f, g_emptyText4, 0x180);

    CreateSliderControl((dword *)&m_weatherSlider, 0, 0, 3, -1, 360.0f, 100.0f, 140.0f, 30.0f, 2);
    CreateSliderControl((dword *)&m_fogSlider, 0, 0, 100, -1, 360.0f, 132.0f, 140.0f, 30.0f, 2);
    CreateSliderControl((dword *)&m_windSlider, 12, 0, 12, -1, 640.0f, 100.0f, 140.0f, 30.0f, 2);
    CreateSliderControl((dword *)&m_timeSlider, 12, 0, 23, -1, 640.0f, 132.0f, 140.0f, 30.0f, 2);

    CreateEditControl(-1, 230.0f, 170.0f, 0.0f, 0.0f, "SFX : ", 0x180);
    m_rainCheck = CreateCheckControl(-1, 360.0f, 165.0f, 0.0f, 0.0f, 386);
    m_tornadoCheck = CreateCheckControl(-1, 420.0f, 165.0f, 0.0f, 0.0f, 386);
    m_lensflareCheck = CreateCheckControl(-1, 500.0f, 165.0f, 0.0f, 0.0f, 386);

    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_rainCheck, -1, "s", strlen("Rain") + 1, "Rain");
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_tornadoCheck, -1, "s", strlen("Tornado") + 1,
                                  "Tornado");
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_lensflareCheck, -1, "s", strlen("Lensflare") + 1,
                                  "Lensflare");

    m_mapRadio = CreateRadioControl(-1, 230.0f, 190.0f, 80.0f, 50.0f, 0);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_mapRadio, -1, "s", strlen("Ocean") + 1, "Ocean");
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_mapRadio, -1, "s", strlen("Island") + 1, "Island");

    CreateSpinControl((dword *)&m_fortSpin, 0, 0, m_fortCount - 1, -1, 320.0f, 204.0f, 180.0f, 24.0f, 29186);
    CreateEditControl(-1, 520.0f, 210.0f, 0.0f, 0.0f, "Fort nation:", 0x180);
    CreateSpinControl((dword *)&m_nationSpin1, 0, 0, m_nationCount - 1, -1, 620.0f, 204.0f, 160.0f, 24.0f, 29186);
    CreateEditControl(-1, 265.0f, 250.0f, 0.0f, 0.0f, "Our Ships", 0x180);
    CreateEditControl(-1, 635.0f, 250.0f, 0.0f, 0.0f, "Enemy Ships", 0x180);
    CreateSpinControl((dword *)&m_nationSpin2, 0, 0, m_nationCount - 1, -1, 230.0f, 270.0f, 140.0f, 24.0f, 29186);
    CreateSpinControl((dword *)&m_nationSpin3, 1, 0, m_nationCount - 1, -1, 640.0f, 270.0f, 140.0f, 24.0f, 29186);
    CreateSpinControl((dword *)&m_ourCountSpin, 0, 0, 5, -1, 230.0f, 295.0f, 140.0f, 24.0f, 29186);
    CreateSpinControl((dword *)&m_enemyCountSpin, 0, 0, 5, -1, 640.0f, 295.0f, 140.0f, 24.0f, 29186);

    CreateVMenuControl((dword *)&m_ourMenu, -1, 230.0f, 320.0f, 140.0f, 144.0f, 130);
    CreateVMenuControl((dword *)&m_enemyMenu, -1, 640.0f, 320.0f, 140.0f, 144.0f, 130);

    m_windButton = CreateButtonControl(-1, 430.0f, 230.0f, 190.0f, 30.0f, "Wind", 386);
    m_ourButton = CreateButtonControl(-1, 490.0f, 230.0f, 190.0f, 30.0f, "Our", 384);
    m_enemyButton = CreateButtonControl(-1, 540.0f, 230.0f, 190.0f, 30.0f, "Enemy", 384);

    m_selectedMode = 0;
    for (int menuIndex = 0; menuIndex < 8; ++menuIndex)
    {
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_ourMenu, -1, "s", sizeof(" "), " ");
        (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_enemyMenu, -1, "s", sizeof(" "), " ");
    }

    CreateHMenuControl((dword *)&m_menu, -1, 0.0f, 0.0f, 799.0f, 25.0f, 3);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_menu, -1, "s", strlen("Files List") + 1,
                                  "Files List");
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_menu, -1, "s", strlen("Ships List") + 1,
                                  "Ships List");
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_menu, -1, "s", strlen("Exit") + 1, "Exit ");

    CreateEditControl(-1, 230.0f, 475.0f, 0.0f, 0.0f, "Your Task:", 0x180);
    m_taskRadio = CreateRadioControl(-1, 250.0f, 490.0f, 160.0f, 50.0f, 128);
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_taskRadio, -1, "s", strlen("Kill'em all") + 1,
                                  "Kill'em all");
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_taskRadio, -1, "s", strlen("Kill fort") + 1,
                                  "Kill fort");
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_taskRadio, -1, "s", strlen("Kill enemy ships") + 1,
                                  "Kill enemy ships");
    (VAPI_SEND_MESSAGE_OF(g_api))(g_api, MSG_XWINDOWS_SET_STRING, m_taskRadio, -1, "s", strlen("Abordage") + 1,
                                  "Abordage");

    m_startButton = CreateButtonControl(-1, 650.0f, 505.0f, 100.0f, 25.0f, "Start engine", 386);
    return 1;
}
