#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "TARGET.h"

void TARGET_QUAD::Setup(float left, float right, float bottom, float top)
{
    memset(face, 0, sizeof(face));
    for (int faceIndex = 0; faceIndex < 6; ++faceIndex)
    {
        face[faceIndex].color = 0x00FFFFFF;
        face[faceIndex].back = 0xFF000000;
        face[faceIndex].v = 0.5f;
        face[faceIndex].u = 0.99999f;
    }

    face[0].x = left;
    face[0].y = top;
    face[0].a = 0.0f;
    face[0].b = 0.0f;
    face[1].x = left;
    face[1].y = bottom;
    face[1].a = 0.0f;
    face[1].b = 1.0f;
    face[2].x = right;
    face[2].y = top;
    face[2].a = 1.0f;
    face[2].b = 0.0f;
    face[3].x = right;
    face[3].y = top;
    face[3].a = 1.0f;
    face[3].b = 0.0f;
    face[4].x = left;
    face[4].y = bottom;
    face[4].a = 0.0f;
    face[4].b = 1.0f;
    face[5].x = right;
    face[5].y = bottom;
    face[5].a = 1.0f;
    face[5].b = 1.0f;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new TARGET;
}

dword TARGET::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_font = m_api->LoadFontPage(g_strFontNameArial, 10, 2);
    g_targetData.CheckAll();

    char pathBuffer[256];
    int size[4];
    GAME_INFO *info = (GAME_INFO *)m_api->GetGameConfig();
    if (info)
    {
        int entryIndex = 0;
        {
            TARGET_SHIP *ship = g_targetData.m_ships;
            while (entryIndex < g_targetData.m_shipCount)
            {
                sprintf(pathBuffer, g_strPathShipsNme, info->m_language, ship->m_filename);
                memset(ship->m_name, 0, 0x40);
                FILE *file = fopen(pathBuffer, g_strFileModeReadBinary);
                if (file)
                {
                    fread(ship->m_name, 0x40, 1, file);
                    fclose(file);
                }
                ++entryIndex;
                ++ship;
            }
        }

        entryIndex = 0;
        {
            GAME_ISLAND_VIEW *island = g_targetData.m_islands;
            while (entryIndex < g_targetData.m_islandCount)
            {
                sprintf(pathBuffer, g_strPathIslandsNme, info->m_language, island->m_name);
                memset(island->m_class, 0, 0x40);
                FILE *file = fopen(pathBuffer, g_strFileModeReadBinary);
                if (file)
                {
                    fread(island->m_class, 0x40, 1, file);
                    fclose(file);
                }
                ++entryIndex;
                ++island;
            }
        }
    }

    m_flags = 0x213;
    m_cameraFollowId = (dword)m_api->FindEntityByName(g_strCameraFollowEntity, 0);
    m_handle = (long)m_api->LoadResourceByName(1, g_strPriceListAnimationFile);
    m_scrollMax = (int)m_service->ComputeAnimation((dword)m_handle, 0.0f);

    {
        m_api->GetScreenSize(size);
        g_scaleX = (float)size[0] * 0.00125f;
        g_scaleY = (float)size[1] * 0.0016666667f;
    }

    m_service->GetBounds(DwordBitsToFloat((dword)m_handle), PointerBitsToFloat(m_boundsA),
                         PointerBitsToFloat(m_boundsB));

    m_value[2] = 5.0f;
    m_scroll = 0.0f;
    m_items = 0;
    unk_1C98 = 0;
    m_scrollSpeed = 1.0f;
    m_cameraEntityId = -1;
    m_stateA = 0;
    m_stateB = 0;

    g_textureFill = m_service->LoadTextureResource((dword)g_strTrubaTextureFile);
    g_textureTube = m_service->LoadTextureResource((dword)g_strToolbarWhiteFillTextureFile);

    UpdateGeometry();
    m_showFlag = 0;

    {
        m_api->GetScreenSize(size + 2);

        {
            RECT destRect = {0, 0, 0x100, 0x32};
            RECT textureRect = {0, 0, 0x100, 0x40};
            RECT sourceRect = {0, 1, 0x100, 0x34};
            OffsetRect(&destRect, 5, 5);
            m_leftPanel.SetupTextured(m_service->LoadTextureResource((dword)g_strMessageTerminalTexture), destRect,
                                      m_service, textureRect, sourceRect);
        }

        {
            RECT textureRect = {0, 0, 0x100, 0x40};
            RECT sourceRect = {0, 1, 0x100, 0x34};
            RECT smallTextureRect = {0, 0, 0x40, 0x40};
            RECT smallSourceRect = {0, 1, 0x40, 0x34};
            RECT panelRect = {0, 0, 0x100, 0x32};
            OffsetRect(&panelRect, size[2] - 0x105, 5);
            m_rightPanel.SetupTextured(m_service->LoadTextureResource((dword)g_strMessageTerminalTexture_0), panelRect,
                                       m_service, textureRect, sourceRect);

            int width = size[2] - 0x1FA;
            if (width < 0x40)
                width = 0x50;
            panelRect.left = 0;
            panelRect.top = 0;
            panelRect.right = width;
            panelRect.bottom = 0x32;
            OffsetRect(&panelRect, (size[2] - width) / 2, 5);
            m_centerPanel.SetupTextured(m_service->LoadTextureResource((dword)g_strMessageTerminalSegmentTexture),
                                        panelRect, m_service, smallTextureRect, smallSourceRect);
        }
    }

    m_panelTimer = 0;

    m_path = new TARGET_PATH(g_emptySub, g_emptyLogic, info->m_language);

    strcpy(m_fmtFortGarrison, g_strKeyFortGarrison);
    m_path->ResolveIni(m_fmtFortGarrison);
    strcpy(m_fmtFortCannons, g_strKeyFortCannons);
    m_path->ResolveIni(m_fmtFortCannons);
    strcpy(m_fmtFortDestruct, g_strKeyFortDestruct);
    m_path->ResolveIni(m_fmtFortDestruct);
    strcpy(m_fmtFortLocation, g_strKeyFortLocation);
    m_path->ResolveIni(m_fmtFortLocation);
    strcpy(m_fmtShipSkills, g_strKeyShipSkills);
    m_path->ResolveIni(m_fmtShipSkills);
    strcpy(m_fmtShipDamage, g_strKeyShipDamage);
    m_path->ResolveIni(m_fmtShipDamage);
    strcpy(m_fmtShipCrew, g_strKeyShipCrew);
    m_path->ResolveIni(m_fmtShipCrew);
    strcpy(m_fmtShipRealShip, g_strKeyShipRealShip);
    m_path->ResolveIni(m_fmtShipRealShip);
    strcpy(m_fmtShipBoat, g_strKeyShipBoat);
    m_path->ResolveIni(m_fmtShipBoat);

    memset(m_goodsNames, 0, sizeof(m_goodsNames));

    TARGET_IDF goodsFile;
    if (goodsFile.Open(g_strWorldsGoodsIdf))
    {
        m_goodsCount = 0;
        while (1)
        {
            if (m_goodsCount >= 32 || !goodsFile.FindField(m_goodsCount, g_strFieldName_6))
                break;
            const char *fileName = goodsFile.FindField(m_goodsCount, g_strFieldFilename_6);
            if (fileName)
            {
                sprintf(pathBuffer, g_strPathGoodsNme, info->m_language, fileName);
                memset(m_goodsNames[m_goodsCount], 0, 0x40);
                FILE *file = fopen(pathBuffer, g_strFileModeReadBinary);
                if (file)
                {
                    fread(m_goodsNames[m_goodsCount], 0x40, 1, file);
                    fclose(file);
                }
                ++m_goodsCount;
            }
        }
        goodsFile.Close();
    }
    return 1;
}

void TARGET::UpdateGeometry()
{
    int size[2];
    float top, bottom, left, right, bandHeight, bandWidth, innerLeft, innerTop, innerRight, innerBottom;

    m_api->GetScreenSize(size);
    TARGET_VIEW *view = (TARGET_VIEW *)m_api->GetCamera(0);

    top = (float)view->top;
    Default.m_faces[0].u = 0.0f;
    Default.m_faces[0].a = 1.0f;
    Default.m_faces[0].b = 0.0f;
    top = top - 0.1f;
    bottom = (float)view->bottom;
    Default.m_faces[0].v = 0.5f;
    Default.m_faces[0].color = 0x00FFFFFF;
    Default.m_faces[1].u = 0.0f;
    Default.m_faces[1].a = 0.0f;
    left = (float)view->left;
    Default.m_faces[1].b = 0.0f;
    Default.m_faces[1].v = 0.5f;
    Default.m_faces[1].color = 0x00FFFFFF;
    Default.m_faces[2].u = 0.0f;
    Default.m_faces[2].a = 1.0f;
    Default.m_faces[2].b = 1.0f;
    Default.m_faces[2].v = 0.5f;
    Default.m_faces[2].color = 0x00FFFFFF;
    Default.m_faces[4].u = 0.0f;
    Default.m_faces[4].a = 0.0f;
    left = left - 0.1f;
    right = (float)view->right;
    Default.m_faces[0].x = left;
    Default.m_faces[0].back = 0xFF000000;
    Default.m_faces[1].back = 0xFF000000;
    Default.m_faces[2].x = left;
    Default.m_faces[2].back = 0xFF000000;
    Default.m_faces[4].b = 0.0f;
    Default.m_faces[4].v = 0.5f;
    Default.m_faces[4].color = 0x00FFFFFF;
    Default.m_faces[4].back = 0xFF000000;
    Default.m_faces[5].u = 0.0f;
    Default.m_faces[5].a = 1.0f;
    Default.m_faces[5].b = 0.0f;
    bandHeight = (bottom - top) * 0.77100003f;
    bandWidth = g_scaleX * 256.0f;
    Default.m_faces[5].v = 0.5f;
    Default.m_faces[0].y = top;
    innerLeft = bandWidth + left;
    Default.m_faces[1].x = innerLeft;
    Default.m_faces[1].y = top;
    innerTop = bandHeight + top;
    Default.m_faces[2].y = innerTop;
    innerRight = right - bandWidth;
    Default.m_faces[4].x = innerRight;
    Default.m_faces[4].y = top;
    Default.m_faces[5].x = right;
    Default.m_faces[5].y = top;
    Default.m_faces[6].x = right;
    Default.m_faces[6].y = innerTop;
    Default.m_faces[8].x = right;
    Default.m_faces[9].x = right;
    Default.m_faces[9].y = bottom;
    Default.m_faces[10].x = innerRight;
    Default.m_faces[10].y = bottom;
    Default.m_faces[12].x = left;
    Default.m_faces[13].x = innerLeft;
    innerBottom = bottom - bandHeight;
    Default.m_faces[8].y = innerBottom;
    Default.m_faces[12].y = innerBottom;
    Default.m_faces[5].back = 0xFF000000;
    Default.m_faces[6].back = 0xFF000000;
    Default.m_faces[8].back = 0xFF000000;
    Default.m_faces[9].back = 0xFF000000;
    Default.m_faces[10].back = 0xFF000000;
    Default.m_faces[12].back = 0xFF000000;
    Default.m_faces[13].back = 0xFF000000;
    Default.m_faces[13].y = bottom;
    Default.m_faces[5].color = 0x00FFFFFF;
    Default.m_faces[6].u = 0.0f;
    Default.m_faces[6].a = 1.0f;
    Default.m_faces[6].b = 1.0f;
    Default.m_faces[6].v = 0.5f;
    Default.m_faces[6].color = 0x00FFFFFF;
    Default.m_faces[8].u = 0.0f;
    Default.m_faces[8].a = 1.0f;
    Default.m_faces[8].b = 1.0f;
    Default.m_faces[8].v = 0.5f;
    Default.m_faces[8].color = 0x00FFFFFF;
    Default.m_faces[9].u = 0.0f;
    Default.m_faces[9].a = 1.0f;
    Default.m_faces[9].b = 0.0f;
    Default.m_faces[9].v = 0.5f;
    Default.m_faces[9].color = 0x00FFFFFF;
    Default.m_faces[10].u = 0.0f;
    Default.m_faces[10].a = 0.0f;
    Default.m_faces[10].b = 0.0f;
    Default.m_faces[10].v = 0.5f;
    Default.m_faces[10].color = 0x00FFFFFF;
    Default.m_faces[12].u = 0.0f;
    Default.m_faces[12].a = 1.0f;
    Default.m_faces[12].b = 1.0f;
    Default.m_faces[12].v = 0.5f;
    Default.m_faces[12].color = 0x00FFFFFF;
    Default.m_faces[13].u = 0.0f;
    Default.m_faces[13].a = 0.0f;
    Default.m_faces[13].b = 0.0f;
    Default.m_faces[13].v = 0.5f;
    Default.m_faces[13].color = 0x00FFFFFF;

    SetupFace(&Default.m_faces[14], 0x00FFFFFF, left, bottom, 0.0f, 0.5f, 1.0f, 0.0f, 0xFF000000);
}

dword TARGET::Execute(dword delta)
{
    if (!m_items)
    {
        m_items = m_systemData;
        m_superiorIdx = m_items->FindItemType(g_strGoodsSuperiorGlass);
        m_fineIdx = m_items->FindItemType(g_strGoodsFineCraftedGlass);
        m_goodIdx = m_items->FindItemType(g_strGoodsGoodGlass);
        m_ordinaryIdx = m_items->FindItemType(g_strGoodsOrdinaryGlass);
    }

    if (m_stateB != 0 || m_scroll != 0.0f)
    {
        float step = (float)(m_scrollMax * delta) * 0.005f;
        m_scroll = step * m_scrollSpeed + m_scroll;
        float limit = (float)m_scrollMax;
        if (m_scroll >= limit - 1.0f)
        {
            m_scrollSpeed = -m_scrollSpeed;
            m_scroll = limit - 1.1f;
        }
        if (m_scroll < 0.0f)
        {
            m_scrollSpeed = -m_scrollSpeed;
            m_scroll = 0.0f;
        }
        m_service->ComputeAnimation((dword)m_handle, m_scroll);
    }
    return 0;
}
