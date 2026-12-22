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
        m_map2d = new MAP_2D(g_api, 0);
        const char *bgName = g_path->GetKey(g_mainMapSectionBackground, g_backgroundKey);
        m_backgroundSurface = MapLoadImage(bgName, ReturnedString);
        m_offsetX = 0;
        m_offsetY = 0;
        m_map2d->SetViewport(0, 0);
        m_screenRect = g_screenRect;
        m_canvasSurface = MapCreateSurface(&g_screenRect);
        int copied = MapCreateSurface(&g_screenRect);
        MapBlitRect(copied, m_backgroundSurface, &g_screenRect, 0);
        m_backgroundSurface = copied;

        for (int i = 0; i < 64; ++i)
        {
            sprintf(buffer, g_titleKeyFormat, i);
            if (!MapParseFormat(g_mainMapSectionTitles, buffer, m_backgroundSurface, &m_titles[i]))
                break;
        }
        MapLoadLayoutRect(g_mainMapSectionFrame, g_frameKey, -1, 0, 0, m_backgroundSurface, &rect);

        for (int cursorIndex = 0; cursorIndex < 8; ++cursorIndex)
        {
            const char *base = g_path->GetKey(g_mainMapSectionCursors, g_cursorsKey);
            sprintf(buffer, g_cursorTextureFormat, base, cursorIndex);
            int tex = MapLoadImage(buffer, ReturnedString);
            g_cursorTex[cursorIndex + 1] = tex;
            g_api2d->GetSpriteRect(tex, &g_cursorRects[cursorIndex]);
        }
        m_anchorTexture = MapLoadImage(g_anchorTextureFile, ReturnedString);
        g_api2d->GetSpriteRect(m_anchorTexture, &m_anchorRect);

        m_mapCloseImage = MapLoadImage(g_mapCloseTextureFile, ReturnedString);
        g_api2d->GetSpriteRect(m_mapCloseImage, &m_mapCloseRect);
        m_mapCloseSurface = MapCreateSurface(&m_mapCloseRect);
        MapBlitImage(m_mapCloseSurface, m_mapCloseImage, 0, 0, 1);

        sprintf(prefix, g_texturePrefixFormat, ReturnedString, g_gameInfo->name);
        m_mapOpenImage = MapLoadImage(g_mapOpenTextureFile, prefix);
        m_cursorMode = (int)g_api->GetCursorState(0);

        int rectVals[4];
        g_path->GetRectKey(g_mainMapSectionMapRect, g_mapRectKey, rectVals, g_uiScaleX, g_uiScaleY);
        m_mapRect.left = rectVals[0];
        m_mapRect.top = rectVals[1];
        m_mapRect.right = rectVals[2];
        m_mapRect.bottom = rectVals[3];
        g_path->GetPointKey(g_mainMapSectionMapPos, g_mapPosKey, point, g_uiScaleX, g_uiScaleY);
        m_mapPosX = (float)point[0];
        m_mapPosY = (float)point[1];
        m_mapShiftX = 0.0f;
        m_mapShiftY = 0.0f;

        m_maskBlackImage = MapLoadImage(g_maskBlackTextureFile, ReturnedString);
        m_islandMaskImage = MapLoadImage(g_maskBlackIslandTextureFile, ReturnedString);
        g_api2d->GetSpriteRect(m_maskBlackImage, &rect);
        g_mapWidth = rect.right;
        g_mapHeight = rect.bottom;
        sscanf(g_path->GetKey(g_mainMapSectionCellSize, g_mapCellSizeKey), g_mapCellSizeFormat, &g_mapCellWidth,
               &g_mapCellHeight);
        m_nearIsland = -1;
        m_shipImage = MapLoadImage(g_shipTextureFile, ReturnedString);
        g_api2d->GetSpriteRect(m_shipImage, &m_shipRect);
        m_moving = 0;
        m_shipX = 100.0f;
        m_shipY = 145.0f;

        MapCreateButton(g_mainMapSectionIslandUp, g_islandUpKey, m_backgroundSurface, 9, 0, 0x1F,
                        (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[9], m_map2d);
        MapCreateButton(g_mainMapSectionIslandDown, g_islandDownKey, m_backgroundSurface, 10, 0, 0x1F,
                        (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[10], m_map2d);
        MapCreateButton(g_mainMapSectionExit, g_exitButtonKey, m_backgroundSurface, 0, 0, 0xF,
                        (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[0], m_map2d);
        MapCreateButton(g_mainMapSectionMenu, g_menuButtonKey, m_backgroundSurface, 1, 0, 0xF,
                        (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[1], m_map2d);
        MapCreateButton(g_mainMapSectionNavigations, g_navigationsButtonKey, m_backgroundSurface, 2, 0, 0xF,
                        (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[2], m_map2d);
        MapCreateButton(g_mainMapSectionSetAnchor, g_setAnchorButtonKey, m_backgroundSurface, 3, 0, 0xF,
                        (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[3], m_map2d);

        static_cast<CControl *>(m_buttons[2].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[3].widget)->SetEnabled(0);

        m_editDesc = MapCreateText(g_mainMapSectionEditDesc, g_editDescKey, m_backgroundSurface, 0,
                                   (UI_NOTIFY)EditCallback, (dword)this, m_map2d);
        m_editDesc->SetInputEnabled(0);
        m_editTime = MapCreateText(g_mainMapSectionEditTime, g_editTimeKey, m_backgroundSurface, 0,
                                   (UI_NOTIFY)EditCallback, (dword)this, m_map2d);
        m_editTime->SetInputEnabled(0);
        m_editIsland = MapCreateText(g_mainMapSectionEditIsland, g_editIslandKey, m_backgroundSurface, 0,
                                     (UI_NOTIFY)EditIslandCallback, (dword)this, m_map2d);
        m_editAnchor = MapCreateText(g_mainMapSectionEditAnchor, g_editAnchorKey, m_backgroundSurface, 0,
                                     (UI_NOTIFY)EditAnchorCallback, (dword)this, m_map2d);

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

        m_scroll = MapCreateTextBox(g_mainMapSectionScrollIslands, g_scrollIslandsKey, m_backgroundSurface, m_map2d, 0,
                                    &m_editLayout, 0, (dword)this);
        m_scroll->SetPageSize(m_editIsland->m_visibleLines);

        m_editMessages = MapCreateText(g_mainMapSectionEditMessages, g_editMessagesKey, m_backgroundSurface, 0,
                                       (UI_NOTIFY)EditMessagesCallback, (dword)this, m_map2d);
        m_editMessages->SetEnabled(0);
        m_editMessages->SetInputEnabled(0);
        m_editMessages->SetLineHeight(m_editMessages->m_lineHeight - 2);

        MapCreateButton(g_mainMapSectionOk, g_okButtonKey, m_backgroundSurface, 4, 0, 0xF, (UI_NOTIFY)ButtonCallback,
                        (dword)this, &m_buttons[4], m_map2d);
        MapCreateButton(g_mainMapSectionYes, g_yesButtonKey, m_backgroundSurface, 5, 0, 0xF, (UI_NOTIFY)ButtonCallback,
                        (dword)this, &m_buttons[5], m_map2d);
        MapCreateButton(g_mainMapSectionNo, g_noButtonKey, m_backgroundSurface, 6, 0, 0xF, (UI_NOTIFY)ButtonCallback,
                        (dword)this, &m_buttons[6], m_map2d);
        MapCreateButton(g_mainMapSectionYes1, g_yes1ButtonKey, m_backgroundSurface, 0xB, 0, 0xF,
                        (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[11], m_map2d);
        MapCreateButton(g_mainMapSectionNo1, g_no1ButtonKey, m_backgroundSurface, 0xC, 0, 0xF,
                        (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[12], m_map2d);
        MapCreateButton(g_mainMapSectionContinue, g_continueButtonKey, m_backgroundSurface, 7, 0, 0xF,
                        (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[7], m_map2d);
        MapCreateButton(g_mainMapSectionSail2Island, g_sail2IslandButtonKey, m_backgroundSurface, 8, 0, 0xF,
                        (UI_NOTIFY)ButtonCallback, (dword)this, &m_buttons[8], m_map2d);

        static_cast<CControl *>(m_buttons[7].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[8].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[4].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[5].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[6].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[11].widget)->SetEnabled(0);
        static_cast<CControl *>(m_buttons[12].widget)->SetEnabled(0);

        strcpy(m_armadaLabel, g_armadaLabelTemplate);
        g_path->ResolveTemplate(m_armadaLabel);
        strcpy(m_fleetLabel, g_fleetLabelTemplate);
        g_path->ResolveTemplate(m_fleetLabel);

        g_whiteMessagesTexture = MapLoadImage(g_whiteMessagesTextureFile, ReturnedString);
        m_messageTexture =
            MapLoadImage(g_path->GetKey(g_mainMapSectionMessageSprite, g_messageSpriteKey), ReturnedString);
        g_api2d->GetSpriteRect(m_messageTexture, &m_messageRect);
        m_messageRect.right = (int)((float)m_messageRect.right * (float)g_screenRect.right * g_messageWidthScale);
        m_messageRect.bottom = (int)((float)m_messageRect.bottom * (float)g_screenRect.bottom * g_messageHeightScale);
        int dx = (int)(g_uiScaleX * g_designHalfWidth - (float)m_messageRect.right * g_half);
        int dy = (int)(g_uiScaleY * g_designHalfHeight - (float)m_messageRect.bottom * g_half);
        OffsetRect(&m_messageRect, dx, dy);

        LoadFlags();
        memset(m_cells, 0, sizeof(m_cells));
        int imgW = 0;
        int imgH = 0;
        FILE *f = fopen(g_mapDataReadPath, g_mapDataReadMode);
        if (f)
        {
            fread(&m_cells[0][0], 0x107AC0, 1, f);
            fclose(f);
            g_api2d->GetSpriteRect(m_mapOpenImage, &rect);
            dword *pixels = (dword *)g_api2d->LockSprite(m_mapOpenImage);
            if ((int)pixels < 10000)
                MessageBoxA(0, g_mapOpenLockErrorText, g_mapInitErrorCaption, 0);
            imgW = rect.right;
            imgH = rect.bottom;
            for (int py = 0; py < imgH; ++py)
            {
                for (int px = 0; px < imgW; ++px)
                {
                    dword *pixel = &pixels[py * imgW + px];
                    if (*pixel)
                    {
                        *pixel = (*pixel & 0xFFFFFF) | ((dword)m_cells[px][py] << 24);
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
        m_messageVisible = 0;
        unk_167C20 = 0;
        unk_167C1C = 0;
        g_path->GetLocalized(m_repairText[0], g_repairHullStartedKey);
        g_path->GetLocalized(m_repairText[1], g_repairRigStartedKey);
        g_path->GetLocalized(m_repairText[2], g_repairCannotPlanksKey);
        g_path->GetLocalized(m_repairText[3], g_repairCannotSailclothKey);
        g_path->GetLocalized(m_repairText[4], g_repairCannotDamagesKey);
        g_path->GetLocalized(m_repairText[5], g_repairCannotSkillKey);
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logInit);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logInit);
        throw;
    }
}
