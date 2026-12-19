// CMainMap::Init and rendering helpers.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"

void CMainMap::Init()
{
    char buffer[256];
    char key[256];
    char prefix[256];
    RECT rect;
    int point[2];
    try
    {
        m_2d = new MAP_2D(g_api, 0);
        const char * bgName = g_path->GetKey(aMainmap, aBackground);
        m_004 = MapLoadImage(bgName, ReturnedString);
        m_018 = 0;
        m_01C = 0;
        m_2d->SetViewport(0, 0);
        m_screenRect = g_screenRect;
        m_008 = MapCreateSurface(&g_screenRect);
        int copied = MapCreateSurface(&g_screenRect);
        MapBlitRect(copied, m_004, &g_screenRect, 0);
        m_004 = copied;

        for (int i = 0; i < 64; ++i)
        {
            sprintf(buffer, aTitleD, i);
            if (!MapParseFormat(aMainmap_0, buffer, m_004, &m_titles[i]))
                break;
        }
        MapLoadLayoutRect(aMainmap_1, aRamka0, -1, 0, 0, m_004, &rect);

        for (int ci = 0; ci < 8; ++ci)
        {
            const char * base = g_path->GetKey(aMainmap_2, aCursors);
            sprintf(buffer, aSDTga, base, ci);
            int tex = MapLoadImage(buffer, ReturnedString);
            g_cursorTex[ci + 1] = tex;
            g_api2d->v07(tex, &g_cursorRects[ci]);
        }
        m_anchorTexture = MapLoadImage(aYakorTga, ReturnedString);
        g_api2d->v07(m_anchorTexture, &m_anchorRect);

        m_167BE8 = MapLoadImage(aMapCloseTga, ReturnedString);
        g_api2d->v07(m_167BE8, &m_mapCloseRect);
        m_167BEC = MapCreateSurface(&m_mapCloseRect);
        MapBlitImage(m_167BEC, m_167BE8, 0, 0, 1);

        sprintf(prefix, aSS, ReturnedString, g_gameInfo->name);
        m_167BE4 = MapLoadImage(aMapOpenTga, prefix);
        m_56830 = (int)g_api->v78(0);

        int rectVals[4];
        g_path->GetRectKey(aMainmap_3, aMapRect, rectVals, g_uiScaleX, g_uiScaleY);
        m_mapRect.left = rectVals[0];
        m_mapRect.top = rectVals[1];
        m_mapRect.right = rectVals[2];
        m_mapRect.bottom = rectVals[3];
        g_path->GetPointKey(aMainmap_4, aMapPos, point, g_uiScaleX, g_uiScaleY);
        m_167BCC = (float)point[0];
        m_167BD0 = (float)point[1];
        m_167BD4 = 0.0f;
        m_167BD8 = 0.0f;

        m_167BF0 = MapLoadImage(aMaskBlackTga, ReturnedString);
        m_167BF8 = MapLoadImage(aMaskBlackIslan, ReturnedString);
        g_api2d->v07(m_167BF0, &rect);
        g_mapWidth = rect.right;
        g_mapHeight = rect.bottom;
        sscanf(g_path->GetKey(aMainmap_5, aDCell), aDD,
               &g_mapCellWidth, &g_mapCellHeight);
        m_2E938 = -1;
        m_167BF4 = MapLoadImage(aShipTga, ReturnedString);
        g_api2d->v07(m_167BF4, &m_shipRect);
        m_167BDC = 0;
        m_167BAC = 100.0f;
        m_167BB0 = 145.0f;

        MapCreateButton(aMainmap_6, aLbIslandup, m_004, 9, 0, 0x1F,
                        MapButtonCallback, (dword)this, &m_buttons[9], m_2d);
        MapCreateButton(aMainmap_7, aLbIslanddown, m_004, 10, 0, 0x1F,
                        MapButtonCallback, (dword)this, &m_buttons[10], m_2d);
        MapCreateButton(aMainmap_8, aLbExit, m_004, 0, 0, 0xF,
                        MapButtonCallback, (dword)this, &m_buttons[0], m_2d);
        MapCreateButton(aMainmap_9, aLbMenu, m_004, 1, 0, 0xF,
                        MapButtonCallback, (dword)this, &m_buttons[1], m_2d);
        MapCreateButton(aMainmap_10, aLbNavigations, m_004, 2, 0, 0xF,
                        MapButtonCallback, (dword)this, &m_buttons[2], m_2d);
        MapCreateButton(aMainmap_11, aLbSetanchor, m_004, 3, 0, 0xF,
                        MapButtonCallback, (dword)this, &m_buttons[3], m_2d);

        static_cast<CControl *>(m_buttons[2].widget)->SetActive(0);
        static_cast<CControl *>(m_buttons[3].widget)->SetActive(0);

        m_editDesc = MapCreateText(aMainmap_12, aEditdesc, m_004, 0,
                                  MapEditCallback, (dword)this, m_2d);
        m_editDesc->SetInputEnabled(0);
        m_editTime = MapCreateText(aMainmap_13, aEdittime, m_004, 0,
                                   MapEditCallback, (dword)this, m_2d);
        m_editTime->SetInputEnabled(0);
        m_editIsland = MapCreateText(aMainmap_14, aEditisland, m_004, 0,
                                     MapEditIslandCallback, (dword)this, m_2d);
        m_editAnchor = MapCreateText(aMainmap_15, aEditanchor, m_004, 0,
                                     MapEditAnchorCallback, (dword)this, m_2d);

        m_editIsland->SetActive(1);
        m_editIsland->OffsetPosition(m_editIsland->m_rect.left,
                                     static_cast<CControl *>(m_buttons[2].widget)->m_rect.bottom + 1);
        static_cast<CControl *>(m_buttons[3].widget)->OffsetPosition(
            static_cast<CControl *>(m_buttons[3].widget)->m_rect.left,
            m_editIsland->m_rect.bottom + 1);
        m_editAnchor->OffsetPosition(m_editAnchor->m_rect.left,
                                     static_cast<CControl *>(m_buttons[3].widget)->m_rect.bottom + 1);
        m_editAnchor->SetActive(1);
        m_editAnchor->OffsetPosition(m_editAnchor->m_rect.left,
                                     static_cast<CControl *>(m_buttons[3].widget)->m_rect.bottom + 1);

        m_scroll = MapCreateTextBox(aMainmap_16, aScrollIslands, m_004, m_2d, 0,
                                    &m_editLayout, 0, (dword)this);
        m_scroll->SetPageSize(m_editIsland->m_visibleLines);

        m_editMessages = MapCreateText(aMainmap_17, aEditmessages, m_004, 0,
                                       MapEditMessagesCallback, (dword)this, m_2d);
        m_editMessages->SetActive(0);
        m_editMessages->SetInputEnabled(0);
        m_editMessages->SetLineHeight(m_editMessages->m_lineHeight - 2);

        MapCreateButton(aMainmap_18, aLbOk, m_004, 4, 0, 0xF,
                        MapButtonCallback, (dword)this, &m_buttons[4], m_2d);
        MapCreateButton(aMainmap_19, aLbYes, m_004, 5, 0, 0xF,
                        MapButtonCallback, (dword)this, &m_buttons[5], m_2d);
        MapCreateButton(aMainmap_20, aLbNo, m_004, 6, 0, 0xF,
                        MapButtonCallback, (dword)this, &m_buttons[6], m_2d);
        MapCreateButton(aMainmap_21, aLbYes1, m_004, 0xB, 0, 0xF,
                        MapButtonCallback, (dword)this, &m_buttons[11], m_2d);
        MapCreateButton(aMainmap_22, aLbNo1, m_004, 0xC, 0, 0xF,
                        MapButtonCallback, (dword)this, &m_buttons[12], m_2d);
        MapCreateButton(aMainmap_23, aLbContinue, m_004, 7, 0, 0xF,
                        MapButtonCallback, (dword)this, &m_buttons[7], m_2d);
        MapCreateButton(aMainmap_24, aLbSail2island, m_004, 8, 0, 0xF,
                        MapButtonCallback, (dword)this, &m_buttons[8], m_2d);

        static_cast<CControl *>(m_buttons[7].widget)->SetActive(0);
        static_cast<CControl *>(m_buttons[8].widget)->SetActive(0);
        static_cast<CControl *>(m_buttons[4].widget)->SetActive(0);
        static_cast<CControl *>(m_buttons[5].widget)->SetActive(0);
        static_cast<CControl *>(m_buttons[6].widget)->SetActive(0);
        static_cast<CControl *>(m_buttons[11].widget)->SetActive(0);
        static_cast<CControl *>(m_buttons[12].widget)->SetActive(0);

        strcpy(m_armadaLabel, aTMaparmada);
        g_path->ResolveTemplate(m_armadaLabel);
        strcpy(m_fleetLabel, aTMapfleet);
        g_path->ResolveTemplate(m_fleetLabel);

        g_whiteMessagesTexture = MapLoadImage(aWhiteMessagesT, ReturnedString);
        m_5685C = MapLoadImage(g_path->GetKey(aMainmap_25, aMapMessageSpri), ReturnedString);
        g_api2d->v07(m_5685C, &m_messageRect);
        m_messageRect.right = (int)((float)m_messageRect.right * (float)g_screenRect.right * flt_1001ba9c);
        m_messageRect.bottom = (int)((float)m_messageRect.bottom * (float)g_screenRect.bottom * flt_1001ba98);
        int dx = (int)(g_uiScaleX * flt_1001ba8c - (float)m_messageRect.right * flt_1001ba90);
        int dy = (int)(g_uiScaleY * flt_1001ba94 - (float)m_messageRect.bottom * flt_1001ba90);
        OffsetRect(&m_messageRect, dx, dy);

        LoadFlags();
        memset(m_cells, 0, sizeof(m_cells));
        int imgW = 0;
        int imgH = 0;
        FILE * f = fopen(aResourceImages_0, aRb);
        if (f)
        {
            fread(&m_cells[0][0], 0x107AC0, 1, f);
            fclose(f);
            g_api2d->v07(m_167BE4, &rect);
            dword * pixels = (dword *)g_api2d->v11(m_167BE4);
            if ((int)pixels < 10000)
                MessageBoxA(0, aInitDwordApi2d, aError_0, 0);
            imgW = rect.right;
            imgH = rect.bottom;
            for (int py = 0; py < imgH; ++py)
            {
                for (int px = 0; px < imgW; ++px)
                {
                    dword * p = &pixels[py * imgW + px];
                    if (*p)
                    {
                        *p = (*p & 0xFFFFFF) | ((dword)m_cells[px][py] << 24);
                    }
                }
            }
        }
        for (int by = 0; by < imgH / g_mapCellHeight; ++by)
        {
            for (int bx = 0; bx < imgW / g_mapCellWidth; ++bx)
            {
                m_cells[bx][by] = (m_cells[bx * g_mapCellWidth][by * g_mapCellHeight] == 0xFF) ? 1 : 0;
            }
        }
        MapBlitImageRaw(m_167BE8, m_167BE4, 0, 0, 1);
        m_167C48 = 0;
        LoadMessages();
        LoadSprites();
        LoadIslands();
        LoadAnchors();
        LoadPatterns();
        UpdateIslandsLayer();
        m_321EC = 0;
        m_5682C = 0;
        m_currentIsland = -1;
        m_currentAnchor = -1;
        m_040 = 0;
        m_167C20 = 0;
        m_167C1C = 0;
        g_path->GetLocalized(m_repairText[0], aTHullstarted);
        g_path->GetLocalized(m_repairText[1], aTRigstarted);
        g_path->GetLocalized(m_repairText[2], aTCantrepairpla);
        g_path->GetLocalized(m_repairText[3], aTCantrepairsai);
        g_path->GetLocalized(m_repairText[4], aTCantrepairdam);
        g_path->GetLocalized(m_repairText[5], aTCantrepairski);
    }
    catch (int e)
    {
        if (g_log) { g_log->v01(&e); g_log->v01(aVoidCmainmapIn); }
        throw;
    }
    catch (...)
    {
        if (g_log) g_log->v01(aVoidCmainmapIn);
        throw;
    }
}
