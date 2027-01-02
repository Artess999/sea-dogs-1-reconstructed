#include "engine_config.h"
#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "camera.h"
#include "TARGET.h"

void TARGET_QUAD::Setup(RECT_F rect)
{
    memset(face, 0, sizeof(face));
    for (int faceIndex = 0; faceIndex < (int)(TEXTURED_QUAD_FACE_COUNT); ++faceIndex)
    {
        face[faceIndex].color = 0x00FFFFFF;
        face[faceIndex].back = 0xFF000000;
        face[faceIndex].v = 0.5f;
        face[faceIndex].u = 0.99999f;
    }

    face[0].x = rect.left;
    face[0].y = rect.top;
    face[0].a = 0.0f;
    face[0].b = 0.0f;
    face[1].x = rect.left;
    face[1].y = rect.bottom;
    face[1].a = 0.0f;
    face[1].b = 1.0f;
    face[2].x = rect.right;
    face[2].y = rect.top;
    face[2].a = 1.0f;
    face[2].b = 0.0f;
    face[3].x = rect.right;
    face[3].y = rect.top;
    face[3].a = 1.0f;
    face[3].b = 0.0f;
    face[4].x = rect.left;
    face[4].y = rect.bottom;
    face[4].a = 0.0f;
    face[4].b = 1.0f;
    face[5].x = rect.right;
    face[5].y = rect.bottom;
    face[5].a = 1.0f;
    face[5].b = 1.0f;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new TARGET;
}

BOOL TARGET::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_font = m_api->LoadFontPage("arial", 10, 2);
    g_targetData.CheckAll();

    char pathBuffer[256];
    int size[4];
    ENGINE_CONFIG *info = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (!info)
    {
        return 0;
    }
    if (info)
    {
        int entryIndex = 0;
        {
            GAME_SHIP *ship = g_targetData.m_ships;
            while (entryIndex < g_targetData.m_shipCount)
            {
                sprintf(pathBuffer, "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme", info->language, ship->m_filename);
                memset(ship->m_type, 0, sizeof(ship->m_type));
                FILE *file = fopen(pathBuffer, "rb");
                if (file)
                {
                    fread(ship->m_type, sizeof(ship->m_type), 1, file);
                    fclose(file);
                }
                ++entryIndex;
                ++ship;
            }
        }

        entryIndex = 0;
        {
            while (entryIndex < g_targetData.m_islandCount)
            {
                GAME_ISLAND *island = &g_targetData.m_islands[entryIndex];
                sprintf(pathBuffer, "resource\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.nme", info->language, island->m_name);
                memset(island->m_class, 0, sizeof(island->m_class));
                FILE *file = fopen(pathBuffer, "rb");
                if (file)
                {
                    fread(island->m_class, sizeof(island->m_class), 1, file);
                    fclose(file);
                }
                ++entryIndex;
            }
        }
    }

    m_flags = 0x213;
    m_refId = (dword)m_api->FindEntityByName("camera_follow", 0);
    m_handle = (long)m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, "pricel_ani.cff");
    m_scrollMax = (int)m_service->ComputeAnimation((dword)m_handle, 0.0f);

    {
        m_api->GetScreenSize(size);
        g_scaleX = (float)size[0] * 0.00125f;
        g_scaleY = (float)size[1] * 0.0016666667f;
    }

    m_service->GetBounds((dword)m_handle, m_boundsB.v, m_boundsA.v);

    m_value[2] = 5.0f;
    m_scroll = 0.0f;
    m_items = 0;
    unk_1C98 = 0;
    m_scrollSpeed = 1.0f;
    m_cameraEntityId = -1;
    m_stateA = 0;
    m_stateB = 0;

    g_textureFill = m_service->LoadTextureResource((dword) "truba.tf");
    g_textureTube = m_service->LoadTextureResource((dword) "toolbar\\white-zapolnenie.tf");

    UpdateGeometry();
    m_showFlag = 0;

    {
        m_api->GetScreenSize(size + 2);

        RECT panelRect = {0, 0, 0x100, 0x32};
        RECT sourceRect = {0, 1, 0x100, 0x34};
        RECT textureRect = {0, 0, 0x100, 0x40};
        OffsetRect(&panelRect, 5, 5);
        m_leftPanel.SetupTextured(m_service->LoadTextureResource((dword) "icons\\message_terminal.tf"), panelRect,
                                  m_service, textureRect, sourceRect);

        panelRect.left = 0;
        panelRect.top = 0;
        panelRect.right = 0x100;
        panelRect.bottom = 0x32;
        OffsetRect(&panelRect, size[2] - (TARGET_PANEL_WIDTH + TARGET_PANEL_MARGIN), 5);
        m_rightPanel.SetupTextured(m_service->LoadTextureResource((dword) "icons\\message_terminal.tf"), panelRect,
                                   m_service, textureRect, sourceRect);

        RECT smallSourceRect = {0, 1, 0x40, 0x34};
        RECT smallTextureRect = {0, 0, 0x40, 0x40};
        panelRect.left = 0;
        panelRect.top = 0;
        panelRect.bottom = 0x32;
        panelRect.right = size[2] - (TARGET_CENTER_PANEL_MARGIN * 2);
        if (panelRect.right < 0x40)
            panelRect.right = 0x50;
        OffsetRect(&panelRect, (size[2] - panelRect.right) / 2, 5);
        m_centerPanel.SetupTextured(m_service->LoadTextureResource((dword) "icons\\mt_segment.tf"), panelRect,
                                    m_service, smallTextureRect, smallSourceRect);
    }

    m_panelTimer = 0;

    m_path = new LOCALIZED_PATH(g_emptySub, g_emptyLogic, info->language);

    strcpy(m_fmtFortGarrison, "#_fort_garrison#");
    m_path->ResolveIni(m_fmtFortGarrison);
    strcpy(m_fmtFortCannons, "#_fort_cannons#");
    m_path->ResolveIni(m_fmtFortCannons);
    strcpy(m_fmtFortDestruct, "#_fort_destruct#");
    m_path->ResolveIni(m_fmtFortDestruct);
    strcpy(m_fmtFortLocation, "#_fort_location#");
    m_path->ResolveIni(m_fmtFortLocation);
    strcpy(m_fmtShipSkills, "#_ship_skills#");
    m_path->ResolveIni(m_fmtShipSkills);
    strcpy(m_fmtShipDamage, "#_ship_damage#");
    m_path->ResolveIni(m_fmtShipDamage);
    strcpy(m_fmtShipCrew, "#_ship_crew#");
    m_path->ResolveIni(m_fmtShipCrew);
    strcpy(m_fmtShipRealShip, "#_ship_real_ship#");
    m_path->ResolveIni(m_fmtShipRealShip);
    strcpy(m_fmtShipBoat, "#_ship_boat#");
    m_path->ResolveIni(m_fmtShipBoat);

    memset(m_goodsNames, 0, sizeof(m_goodsNames));

    IDF goodsFile;
    if (goodsFile.Open("RESOURCE\\WORLDS\\goods.idf"))
    {
        m_goodsCount = 0;
        int recordIndex = 0;
        while (m_goodsCount < TARGET_GOODS_TYPE_COUNT && goodsFile.FindField(recordIndex, "name"))
        {
            const char *fileName = goodsFile.FindField(recordIndex, "filename");
            if (fileName)
            {
                sprintf(pathBuffer, "resource\\TEXTS\\%s\\GOODS\\GOODS\\%s.nme", info->language, fileName);
                char *goodsName = m_goodsNames[m_goodsCount];
                memset(goodsName, 0, sizeof(m_goodsNames[0]));
                FILE *file = fopen(pathBuffer, "rb");
                if (file)
                {
                    fread(goodsName, sizeof(m_goodsNames[0]), 1, file);
                    fclose(file);
                }
                ++m_goodsCount;
            }
            ++recordIndex;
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
    ENGINE_CAMERA_RECORD *view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
    if (!view)
    {
        return;
    }

    top = (float)view->m_rect.top;
    Default.m_faces[0].u = 0.0f;
    Default.m_faces[0].a = 1.0f;
    Default.m_faces[0].b = 0.0f;
    top = top - 0.1f;
    bottom = (float)view->m_rect.bottom;
    Default.m_faces[0].v = 0.5f;
    Default.m_faces[0].color = 0x00FFFFFF;
    Default.m_faces[1].u = 0.0f;
    Default.m_faces[1].a = 0.0f;
    left = (float)view->m_rect.left;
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
    right = (float)view->m_rect.right;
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

long TARGET::Execute(dword delta)
{
    if (!m_items)
    {
        m_items = (TARGET_SYSTEMDATA *)m_owner;
        m_superiorIdx = m_items->FindItemType("Superior Glass");
        m_fineIdx = m_items->FindItemType("Fine-crafted Glass");
        m_goodIdx = m_items->FindItemType("Good Glass");
        m_ordinaryIdx = m_items->FindItemType("Ordinary Glass");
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
