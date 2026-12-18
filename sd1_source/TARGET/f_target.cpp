#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "TARGET.h"

void TARGET_QUAD::Setup(float left, float right, float bottom, float top)
{
    memset(face, 0, sizeof(face));
    for (int i = 0; i < 6; ++i)
    {
        face[i].color = 0x00FFFFFF;
        face[i].back = 0xFF000000;
        face[i].v = 0.5f;
        face[i].u = 0.99999f;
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

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new TARGET;
}

dword TARGET::Init(void * api)
{
    m_api = (TARGET_API *)api;
    if (!api)
        return 0;

    m_service = (TARGET_SERVICE *)m_api->v59(m_api->v50(2));
    if (!m_service)
        return 0;

    m_font = m_api->v87(aArial, 10, 2);
    g_targetData.CheckAll();

    char Buffer[256];
    TARGET_GAMEINFO * info = (TARGET_GAMEINFO *)m_api->v31();
    if (info)
    {
        int i = 0;
        {
            TARGET_SHIP * ship = g_targetData.m_ships;
            while (i < g_targetData.m_shipCount)
            {
                sprintf(Buffer, aResourceTextsS, info->name, ship->m_filename);
                memset(ship->m_name, 0, 0x40);
                FILE * f = fopen(Buffer, aRb);
                if (f)
                {
                    fread(ship->m_name, 0x40, 1, f);
                    fclose(f);
                }
                ++i;
                ++ship;
            }
        }

        i = 0;
        {
            TARGET_ISLAND * island = g_targetData.m_islands;
            while (i < g_targetData.m_islandCount)
            {
                sprintf(Buffer, aResourceTextsS_0, info->name, island->m_40);
                memset(island->m_00, 0, 0x40);
                FILE * f = fopen(Buffer, aRb);
                if (f)
                {
                    fread(island->m_00, 0x40, 1, f);
                    fclose(f);
                }
                ++i;
                ++island;
            }
        }
    }

    m_flags = 0x213;
    m_20 = (dword)m_api->v42(aCameraFollow, 0);
    m_handle = (long)m_api->v06(1, aPricelAniCff);
    m_scrollMax = (int)m_service->v23((dword)m_handle, 0.0f);

    {
        int size[2];
        m_api->v29(size);
        g_scaleX = (float)size[0] * 0.00125f;
        g_scaleY = (float)size[1] * 0.0016666667f;
    }

    m_service->v19((dword)m_handle, m_110, m_11C);

    m_value[2] = 5.0f;
    m_scroll = 0.0f;
    m_items = 0;
    m_1C98 = 0;
    m_scrollSpeed = 1.0f;
    m_cameraEntityId = -1;
    m_stateA = 0;
    m_stateB = 0;

    g_textureFill = m_service->v06(aTrubaTf);
    g_textureTube = m_service->v06(aToolbarWhiteZa);

    UpdateGeometry();
    m_showFlag = 0;

    {
        int size[2];
        m_api->v29(size);

        {
            RECT rc = {0, 0, 0x100, 0x32};
            OffsetRect(&rc, 5, 5);
            RECT rcB = {0, 0, 0x100, 0x40};
            RECT rcC = {0, 1, 0x100, 0x34};
            m_panel1.SetupTextured(m_service->v06(aIconsMessageTe), rc, m_service,
                                   rcB, rcC);
        }

        {
            RECT rc2 = {0, 0, 0x100, 0x32};
            OffsetRect(&rc2, size[0] - 0x105, 5);
            RECT rcB = {0, 0, 0x100, 0x40};
            RECT rcC = {0, 1, 0x100, 0x34};
            m_panel2.SetupTextured(m_service->v06(aIconsMessageTe_0), rc2, m_service,
                                   rcB, rcC);

            int width = size[0] - 0x1FA;
            if (width < 0x40)
                width = 0x50;
            rc2.left = 0;
            rc2.top = 0;
            rc2.right = width;
            rc2.bottom = 0x32;
            OffsetRect(&rc2, (size[0] - width) / 2, 5);
            RECT rcB3 = {0, 0, 0x40, 0x40};
            RECT rcC3 = {0, 1, 0x40, 0x34};
            m_panel3.SetupTextured(m_service->v06(aIconsMtSegment), rc2, m_service,
                                   rcB3, rcC3);
        }
    }

    m_panelTimer = 0;

    m_path = new TARGET_PATH(g_emptyB, g_emptyA, info->name);

    strcpy(m_fmtFortGarrison, aFortGarrison);
    m_path->ResolveIni(m_fmtFortGarrison);
    strcpy(m_fmtFortCannons, aFortCannons);
    m_path->ResolveIni(m_fmtFortCannons);
    strcpy(m_fmtFortDestruct, aFortDestruct);
    m_path->ResolveIni(m_fmtFortDestruct);
    strcpy(m_fmtFortLocation, aFortLocation);
    m_path->ResolveIni(m_fmtFortLocation);
    strcpy(m_fmtShipSkills, aShipSkills);
    m_path->ResolveIni(m_fmtShipSkills);
    strcpy(m_fmtShipDamage, aShipDamage);
    m_path->ResolveIni(m_fmtShipDamage);
    strcpy(m_fmtShipCrew, aShipCrew);
    m_path->ResolveIni(m_fmtShipCrew);
    strcpy(m_fmtShipRealShip, aShipRealShip);
    m_path->ResolveIni(m_fmtShipRealShip);
    strcpy(m_fmtShipBoat, aShipBoat);
    m_path->ResolveIni(m_fmtShipBoat);

    memset(m_goodsNames, 0, sizeof(m_goodsNames));

    TARGET_IDF goodsFile;
    if (goodsFile.Open(FileName))
    {
        m_goodsCount = 0;
        while (1)
        {
            if (m_goodsCount >= 32 || !goodsFile.FindField(m_goodsCount, aName_6))
                break;
            const char * fn = goodsFile.FindField(m_goodsCount, aFilename_6);
            if (fn)
            {
                sprintf(Buffer, aResourceTextsS_1, info->name, fn);
                memset(m_goodsNames[m_goodsCount], 0, 0x40);
                FILE * f = fopen(Buffer, aRb);
                if (f)
                {
                    fread(m_goodsNames[m_goodsCount], 0x40, 1, f);
                    fclose(f);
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
    float fA, fB, fC, fD, fE, fE2, fF, fG, fH, fI, fJ;

    m_api->v29(size);
    TARGET_VIEW * view = (TARGET_VIEW *)m_api->v75(0);

    fA = (float)view->m_34;
    Default.m_faces[0].u = 0.0f;
    Default.m_faces[0].a = 1.0f;
    Default.m_faces[0].b = 0.0f;
    fA = fA - 0.1f;
    fB = (float)view->m_3C;
    Default.m_faces[0].v = 0.5f;
    Default.m_faces[0].color = 0x00FFFFFF;
    Default.m_faces[1].u = 0.0f;
    Default.m_faces[1].a = 0.0f;
    fC = (float)view->m_30;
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
    fC = fC - 0.1f;
    fD = (float)view->m_38;
    Default.m_faces[0].x = fC;
    Default.m_faces[0].back = 0xFF000000;
    Default.m_faces[1].back = 0xFF000000;
    Default.m_faces[2].x = fC;
    Default.m_faces[2].back = 0xFF000000;
    Default.m_faces[4].b = 0.0f;
    Default.m_faces[4].v = 0.5f;
    Default.m_faces[4].color = 0x00FFFFFF;
    Default.m_faces[4].back = 0xFF000000;
    Default.m_faces[5].u = 0.0f;
    Default.m_faces[5].a = 1.0f;
    Default.m_faces[5].b = 0.0f;
    fE = (fB - fA) * 0.77100003f;
    fE2 = fE;
    fF = g_scaleX * 256.0f;
    Default.m_faces[5].v = 0.5f;
    Default.m_faces[0].y = fA;
    fG = fF + fC;
    Default.m_faces[1].x = fG;
    Default.m_faces[1].y = fA;
    fH = fE + fA;
    Default.m_faces[2].y = fH;
    fI = fD - fF;
    Default.m_faces[4].x = fI;
    Default.m_faces[4].y = fA;
    Default.m_faces[5].x = fD;
    Default.m_faces[5].y = fA;
    Default.m_faces[6].x = fD;
    Default.m_faces[6].y = fH;
    Default.m_faces[8].x = fD;
    Default.m_faces[9].x = fD;
    Default.m_faces[9].y = fB;
    Default.m_faces[10].x = fI;
    Default.m_faces[10].y = fB;
    Default.m_faces[12].x = fC;
    Default.m_faces[13].x = fG;
    fJ = fB - fE2;
    Default.m_faces[8].y = fJ;
    Default.m_faces[12].y = fJ;
    Default.m_faces[5].back = 0xFF000000;
    Default.m_faces[6].back = 0xFF000000;
    Default.m_faces[8].back = 0xFF000000;
    Default.m_faces[9].back = 0xFF000000;
    Default.m_faces[10].back = 0xFF000000;
    Default.m_faces[12].back = 0xFF000000;
    Default.m_faces[13].back = 0xFF000000;
    Default.m_faces[13].y = fB;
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

    SetupFace(&Default.m_faces[14], 0x00FFFFFF, fC, fB, 0.0f, 0.5f,
              1.0f, 0.0f, 0xFF000000);
}

dword TARGET::Realize(dword delta)
{
    if (!m_items)
    {
        m_items = m_50;
        m_superiorIdx = m_items->FindTypeB(aSuperiorGlass);
        m_fineIdx = m_items->FindTypeB(aFineCraftedGla);
        m_goodIdx = m_items->FindTypeB(aGoodGlass);
        m_ordinaryIdx = m_items->FindTypeB(aOrdinaryGlass);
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
        m_service->v23((dword)m_handle, m_scroll);
    }
    return 0;
}
