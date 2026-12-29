// CMainMap::Init and rendering helpers.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"

void CMainMap::Init()
{
    try
    {
        int flags = 0x0F;
        char textLine[256];
        char basePrefix[256];
        RECT frameRect;
        int mapCoord[2];
        int curIdx, cellX;
        int cloneSurface;
        FILE *fpFile;
        dword *surfaceAddr;
        dword *elementPtr;
        int pixRow, innerX;
        int pixelWidth;
        int tileY, xCell;

        m_map2d = new UI_2D(g_api, 0);
        m_backgroundSurface = MapLoadImage(g_path->GetKey("MainMap", "background"), ReturnedString);
        m_offsetX = 0;
        m_offsetY = 0;
        m_map2d->SetViewport(0, 0);
        m_screenRect = g_screenRect;
        m_canvasSurface = MapCreateSurface(&g_screenRect);
        cloneSurface = MapCreateSurface(&g_screenRect);
        MapBlitRect(cloneSurface, m_backgroundSurface, &g_screenRect, 0);
        m_backgroundSurface = cloneSurface;

        for (curIdx = 0; curIdx < 64; ++curIdx)
        {
            sprintf(textLine, "title%d", curIdx);
            if (!MapParseFormat("MainMap", textLine, m_backgroundSurface, &m_titles[curIdx]))
                break;
        }
        MapLoadLayoutRect("MainMap", "ramka0", -1, 0, 0, m_backgroundSurface, &frameRect);

        for (curIdx = 0; curIdx < 8; ++curIdx)
        {
            sprintf(textLine, "%s%d.tga", g_path->GetKey("MainMap", "cursors"), curIdx);
            g_cursorTex[curIdx + 1] = MapLoadImage(textLine, ReturnedString);
            g_api2d->GetSpriteRect(g_cursorTex[curIdx + 1], &g_cursorRects[curIdx]);
        }
        m_anchorTexture = MapLoadImage("yakor.tga", ReturnedString);
        g_api2d->GetSpriteRect(m_anchorTexture, &m_anchorRect);

        m_mapCloseImage = MapLoadImage("map_close.tga", ReturnedString);
        g_api2d->GetSpriteRect(m_mapCloseImage, &m_mapCloseRect);
        m_mapCloseSurface = MapCreateSurface(&m_mapCloseRect);
        MapBlitImage(m_mapCloseSurface, m_mapCloseImage, 0, 0, 1);

        sprintf(basePrefix, "%s%s\\", ReturnedString, g_gameInfo->language);
        m_mapOpenImage = MapLoadImage("map_open.tga", basePrefix);
        m_cursorMode = (int)g_api->GetCursorState(0);

        g_path->GetRectKey("MainMap", "map_rect", (int *)&m_mapRect, g_uiScaleX, g_uiScaleY);
        g_path->GetPoint("MainMap", "map_pos", mapCoord, g_uiScaleX, g_uiScaleY);
        m_mapPosX = (float)mapCoord[0];
        m_mapPosY = (float)mapCoord[1];
        m_mapShiftX = 0.0f;
        m_mapShiftY = 0.0f;

        m_maskBlackImage = MapLoadImage("mask_black.tga", ReturnedString);
        m_islandMaskImage = MapLoadImage("mask_black_island.tga", ReturnedString);
        g_api2d->GetSpriteRect(m_maskBlackImage, &frameRect);
        g_mapWidth = frameRect.right;
        g_mapHeight = frameRect.bottom;
        sscanf(g_path->GetKey("MainMap", "D_CELL"), "%d,%d", &g_mapCellWidth, &g_mapCellHeight);
        m_nearIsland = -1;
        m_shipImage = MapLoadImage("ship.tga", ReturnedString);
        g_api2d->GetSpriteRect(m_shipImage, &m_shipRect);
        m_moving = 0;
        m_shipX = 200.0f;
        m_shipY = 145.0f;

        MapCreateButton("MainMap", "lb_IslandUp", m_backgroundSurface, 9, 0, flags | 0x10, (UI_NOTIFY)ButtonCallback,
                        (dword)this, &m_buttons[9], m_map2d);
        MapCreateButton("MainMap", "lb_IslandDown", m_backgroundSurface, 10, 0, flags | 0x10, (UI_NOTIFY)ButtonCallback,
                        (dword)this, &m_buttons[10], m_map2d);
        MapCreateButton("MainMap", "lb_Exit", m_backgroundSurface, 0, 0, flags, (UI_NOTIFY)ButtonCallback, (dword)this,
                        &m_buttons[0], m_map2d);
        MapCreateButton("MainMap", "lb_Menu", m_backgroundSurface, 1, 0, flags, (UI_NOTIFY)ButtonCallback, (dword)this,
                        &m_buttons[1], m_map2d);
        MapCreateButton("MainMap", "lb_Navigations", m_backgroundSurface, 2, 0, flags, (UI_NOTIFY)ButtonCallback,
                        (dword)this, &m_buttons[2], m_map2d);
        MapCreateButton("MainMap", "lb_SetAnchor", m_backgroundSurface, 3, 0, flags, (UI_NOTIFY)ButtonCallback,
                        (dword)this, &m_buttons[3], m_map2d);

        static_cast<CControl *>(m_buttons[2].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[3].widget)->SetEnabled(0);

        m_editDesc =
            MapCreateText("MainMap", "EditDesc", m_backgroundSurface, 0, (UI_NOTIFY)EditCallback, (dword)this, m_map2d);
        m_editDesc->SetInputEnabled(0);
        m_editTime =
            MapCreateText("MainMap", "EditTime", m_backgroundSurface, 0, (UI_NOTIFY)EditCallback, (dword)this, m_map2d);
        m_editTime->SetInputEnabled(0);
        m_editIsland = MapCreateText("MainMap", "EditIsland", m_backgroundSurface, 0, (UI_NOTIFY)EditIslandCallback,
                                     (dword)this, m_map2d);
        m_editAnchor = MapCreateText("MainMap", "EditAnchor", m_backgroundSurface, 0, (UI_NOTIFY)EditAnchorCallback,
                                     (dword)this, m_map2d);

        m_editIsland->SetEnabled(1);
        m_editIsland->OffsetRect(m_editIsland->m_rect.left,
                                 static_cast<CControl *>(m_buttons[2].widget)->m_rect.bottom + 1);
        static_cast<CControl *>(m_buttons[3].widget)
            ->OffsetRect(static_cast<CControl *>(m_buttons[3].widget)->m_rect.left, m_editIsland->m_rect.bottom + 1);
        m_editAnchor->OffsetRect(m_editAnchor->m_rect.left,
                                 static_cast<CControl *>(m_buttons[3].widget)->m_rect.bottom + 1);
        m_editAnchor->SetEnabled(1);
        m_editAnchor->OffsetRect(m_editAnchor->m_rect.left,
                                 static_cast<CControl *>(m_buttons[3].widget)->m_rect.bottom + 1);

        m_scroll = MapCreateTextBox("MainMap", "scroll_islands", m_backgroundSurface, m_map2d, 0, &m_editLayout, 0,
                                    (dword)this);
        m_scroll->SetPageSize(m_editIsland->m_visibleLines);

        m_editMessages = MapCreateText("MainMap", "EditMessages", m_backgroundSurface, 0,
                                       (UI_NOTIFY)EditMessagesCallback, (dword)this, m_map2d);
        m_editMessages->SetEnabled(0);
        m_editMessages->SetInputEnabled(0);
        m_editMessages->SetLineHeight(m_editMessages->m_lineHeight - 2);

        MapCreateButton("MainMap", "lb_Ok", -1, 4, 0, flags, (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[4],
                        m_map2d);
        MapCreateButton("MainMap", "lb_Yes", -1, 5, 0, flags, (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[5],
                        m_map2d);
        MapCreateButton("MainMap", "lb_No", -1, 6, 0, flags, (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[6],
                        m_map2d);
        MapCreateButton("MainMap", "lb_Yes1", -1, 0xB, 0, flags, (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[11],
                        m_map2d);
        MapCreateButton("MainMap", "lb_No1", -1, 0xC, 0, flags, (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[12],
                        m_map2d);
        MapCreateButton("MainMap", "lb_Continue", -1, 7, 0, flags, (UI_NOTIFY)ButtonCallback, (dword)this,
                        &m_buttons[7], m_map2d);
        MapCreateButton("MainMap", "lb_Sail2Island", -1, 8, 0, flags, (UI_NOTIFY)ButtonCallback, (dword)this,
                        &m_buttons[8], m_map2d);

        static_cast<CControl *>(m_buttons[7].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[8].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[4].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[5].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[6].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[11].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[12].widget)->SetEnabled(0);

        strcpy(m_armadaLabel, "#t_MapArmada#");
        g_path->ResolveTemplate(m_armadaLabel);
        strcpy(m_fleetLabel, "#t_MapFleet#");
        g_path->ResolveTemplate(m_fleetLabel);

        g_whiteMessagesTexture = MapLoadImage("white_messages.tga", ReturnedString);
        m_messageTexture = MapLoadImage(g_path->GetKey("MainMap", "map_message_sprite"), ReturnedString);
        g_api2d->GetSpriteRect(m_messageTexture, &m_messageRect);
        m_messageRect.right = (int)(((float)m_messageRect.right * 1.0f) * g_screenRect.right * g_messageWidthScale);
        m_messageRect.bottom = (int)(((float)m_messageRect.bottom * 1.0f) * g_screenRect.bottom * g_messageHeightScale);
        OffsetRect(&m_messageRect, (int)((g_uiScaleX * 1.0f) * g_designHalfWidth - (float)m_messageRect.right * g_half),
                   (int)((g_uiScaleY * 1.0f) * g_designHalfHeight - (float)m_messageRect.bottom * g_half));

        LoadFlags();
        for (curIdx = 0; curIdx < 1200; ++curIdx)
        {
            for (cellX = 0; cellX < 900; ++cellX)
                m_cells[curIdx][cellX] = 0;
        }
        fpFile = fopen("RESOURCE\\IMAGES\\MAP\\map.dat", "rb");
        if (fpFile)
        {
            fread(&m_cells[0][0], 0x107AC0, 1, fpFile);
            fclose(fpFile);
            g_api2d->GetSpriteRect(m_mapOpenImage, &frameRect);
            surfaceAddr = (dword *)g_api2d->LockSprite(m_mapOpenImage);
            if ((int)surfaceAddr < 10000)
                MessageBoxA(0, "Init (DWORD*)_API_2D->SpriteLock(map_open) return < 10000", "Error", 0);
            pixelWidth = frameRect.right;
            for (pixRow = 0; pixRow < frameRect.bottom; ++pixRow)
            {
                for (innerX = 0; innerX < frameRect.right; ++innerX)
                {
                    elementPtr = &surfaceAddr[pixRow * pixelWidth + innerX];
                    if (*elementPtr)
                    {
                        *elementPtr &= 0xFFFFFF;
                        *elementPtr |= (dword)m_cells[innerX][pixRow] << 24;
                    }
                }
            }
        }
        for (tileY = 0; tileY < frameRect.bottom / g_mapCellHeight; ++tileY)
        {
            for (xCell = 0; xCell < frameRect.right / g_mapCellWidth; ++xCell)
            {
                m_cells[xCell][tileY] = (m_cells[g_mapCellWidth * xCell][g_mapCellHeight * tileY] == 0xFF) ? 1 : 0;
            }
        }
        MapBlitImageRaw(m_mapCloseImage, m_mapOpenImage, 0, 0, 1);
        m_crewAngryFlag = 0;
        LoadMessages();
        LoadSprites();
        LoadIslands();
        LoadAnchors();
        LoadPatterns();
        UpdateIslandsLayer();
        unk_321EC = 0;
        unk_5682C = 0;
        m_currentIsland = -1;
        m_currentAnchor = -1;
        m_messageOpen = 0;
        unk_167C20 = 0;
        unk_167C1C = 0;
        g_path->ResolveKey(m_repairText[0], "t_HullStarted");
        g_path->ResolveKey(m_repairText[1], "t_RigStarted");
        g_path->ResolveKey(m_repairText[2], "t_CantRepairPlanks");
        g_path->ResolveKey(m_repairText[3], "t_CantRepairSailcloth");
        g_path->ResolveKey(m_repairText[4], "t_CantRepairDamages");
        g_path->ResolveKey(m_repairText[5], "t_CantRepairSkill");
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace("void CMainMap::Init()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("void CMainMap::Init()");
        throw;
    }
}
