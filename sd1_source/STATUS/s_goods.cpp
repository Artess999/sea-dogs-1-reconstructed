#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "s_goods.h"

// ---------------------------------------------------------------------------
// CSGoods construction / destruction
// ---------------------------------------------------------------------------

// 0x10008040
CSGoods::CSGoods()
{
    m_stopRequested = 1;
    m_initialized = 0;
    m_backgroundSurface = -1;
    m_canvasSurface = -1;
    m_redraw = 1;
    unk_40 = 0;
    m_canBringToFront = 0;
    m_modal = 0;
    unk_5C = 0;
    m_rebuild = 1;
    m_wrapper = 0;
}

// 0x10008080
CSGoods::~CSGoods()
{
    try
    {
        if (m_wrapper)
        {
            m_wrapper->ReleaseWidgets();
            ::operator delete(m_wrapper);
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsDestructor);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsDestructor);
        throw;
    }
}

// ---------------------------------------------------------------------------
// UI_PANEL interface
// ---------------------------------------------------------------------------

// 0x10008130
dword CSGoods::Init()
{
    try
    {
        m_wrapper = new STATUS_UI_WRAPPER(g_api, 0);
        m_backgroundSurface = LoadTextureName(g_path->GetString(g_strSGoods, g_strBackground_1), g_scratchBuffer);
        m_offsetX = 0;
        m_offsetY = 0;
        m_wrapper->SetCallback(0, 0);
        m_screenRect = g_screenRect;
        m_canvasSurface = CreateSurface(&m_screenRect);
        dword backSurface = CreateSurface(&m_screenRect);
        BlitImageRect(backSurface, m_backgroundSurface, &g_screenRect, 0);
        g_api2d->ReleaseSprite(m_backgroundSurface);
        m_backgroundSurface = backSurface;

        STATUS_CreateButton(g_strSGoods_0, g_strLbOk, m_backgroundSurface, 6, 0, 15, (int)&CSGoods::ButtonCallback,
                            this, &m_buttons[BUTTON_OK], m_wrapper);
        STATUS_CreateButton(g_strSGoods_1, g_strLbLeft, m_backgroundSurface, 7, 0, 15, (int)&CSGoods::ButtonCallback,
                            this, &m_buttons[BUTTON_LEFT], m_wrapper);
        STATUS_CreateButton(g_strSGoods_2, g_strLbRight, m_backgroundSurface, 8, 0, 15, (int)&CSGoods::ButtonCallback,
                            this, &m_buttons[BUTTON_RIGHT], m_wrapper);
        m_buttons[BUTTON_LEFT].m_control->m_flags |= 0x10;
        m_buttons[BUTTON_RIGHT].m_control->m_flags |= 0x10;

        STATUS_CreateButton(g_strSStuff_16, g_strLbChest_1, m_backgroundSurface, 4, 0, 15,
                            (int)&CSGoods::ButtonCallback, this, &m_buttons[BUTTON_CHEST], m_wrapper);
        STATUS_CreateButton(g_strSStuff_17, g_strLbStuff_1, m_backgroundSurface, 1, 0, 15,
                            (int)&CSGoods::ButtonCallback, this, &m_buttons[BUTTON_STUFF], m_wrapper);
        STATUS_CreateButton(g_strSStuff_18, g_strLbShip_1, m_backgroundSurface, 3, 0, 15, (int)&CSGoods::ButtonCallback,
                            this, &m_buttons[BUTTON_SHIP], m_wrapper);
        STATUS_CreateButton(g_strSStuff_19, g_strLbLogBook_1, m_backgroundSurface, 5, 0, 15,
                            (int)&CSGoods::ButtonCallback, this, &m_buttons[BUTTON_LOGBOOK], m_wrapper);
        STATUS_CreateButton(g_strSStuff_20, g_strLbGoods_1, m_backgroundSurface, 2, 0, 15,
                            (int)&CSGoods::ButtonCallback, this, &m_buttons[BUTTON_GOODS], m_wrapper);
        STATUS_CreateButton(g_strSStuff_21, g_strLbExit_1, m_backgroundSurface, 0, 0, 15, (int)&CSGoods::ButtonCallback,
                            this, &m_buttons[BUTTON_EXIT], m_wrapper);
        ((CButton *)m_buttons[BUTTON_GOODS].m_control)->SetState(0);

        STATUS_CreateButton(g_strSGoods_3, g_strLbItemUp_0, m_backgroundSurface, 9, 0, 31,
                            (int)&CSGoods::ButtonCallback, this, &m_buttons[BUTTON_ITEMUP], m_wrapper);
        STATUS_CreateButton(g_strSGoods_4, g_strLbItemDown_0, m_backgroundSurface, 10, 0, 31,
                            (int)&CSGoods::ButtonCallback, this, &m_buttons[BUTTON_ITEMDOWN], m_wrapper);

        STATUS_CreateText(g_strSGoods_5, g_strTitle0_1, m_backgroundSurface, &m_titles[0]);
        STATUS_DrawFrame(g_strCommon_2, g_strVignetteDesc, m_backgroundSurface);
        STATUS_DrawFrame(g_strSGoods_6, g_strVignette1, m_backgroundSurface);
        STATUS_DrawFrame(g_strSGoods_7, g_strVignette2, m_backgroundSurface);

        char Buffer[256];
        for (int titleIndex = 1; titleIndex < 64; ++titleIndex)
        {
            sprintf(Buffer, g_strTitleD_1, titleIndex);
            if (!STATUS_CreateText(g_strSGoods_8, Buffer, m_backgroundSurface, &m_titles[titleIndex]))
                break;
        }

        m_editInvChars = STATUS_CreateEdit(g_strSGoods_9, g_strEditInvChars, m_backgroundSurface, 3,
                                           (int)&CSGoods::EditHelpCallback, this, m_wrapper);
        m_editInvChars->SetLineHeight(m_editInvChars->m_lineHeight - 2);

        m_editInvText = STATUS_CreateEdit(g_strSGoods_10, g_strEditInvText_0, m_backgroundSurface, 3,
                                          (int)&STATUS_EditTextCallback, this, m_wrapper);
        m_editInvText->SetLineHeight(m_editInvText->m_lineHeight - 2);

        m_editTovarName = STATUS_CreateEdit(g_strSGoods_11, g_strEditTovarName, m_backgroundSurface, 3,
                                            (int)&CSGoods::EditHelpCallback, this, m_wrapper);
        m_editThrow = STATUS_CreateEdit(g_strSGoods_12, g_strEditThrow, m_backgroundSurface, 3,
                                        (int)&CSGoods::EditHelpCallback, this, m_wrapper);
        m_editThrow->SetScrollOffset(0);
        m_editThrow->SetIntText(0);

        STATUS_GetIniRect(g_strSGoods_13, g_strRamka_0, -1, 0, 0, m_backgroundSurface, 0);
        STATUS_GetIniRect(g_strSGoods_14, g_strRamkaTavern, -1, 0, 0, m_backgroundSurface, 0);
        STATUS_GetIniRect(g_strSGoods_15, g_strRamkaShip, -1, 0, 0, m_backgroundSurface, 0);

        m_editShipTovars = STATUS_CreateEdit(g_strSGoods_16, g_strEditShipTovars, m_backgroundSurface, 2,
                                             (int)&CSGoods::EditShipTovarCallback, this, m_wrapper);
        m_editShipTovars->SetScrollOffset(0);

        sscanf(g_path->GetString(g_strSGoods_17, g_strPositionShipTovarName), g_strFormatInt_44, &m_xTovarName);
        m_xTovarName = (int)((double)m_xTovarName * g_scaleXBase);
        sscanf(g_path->GetString(g_strSGoods_18, g_strPositionShipPrice), g_strFormatInt_45, &m_xTovarPrice);
        m_xTovarPrice = (int)((double)m_xTovarPrice * g_scaleXBase);
        sscanf(g_path->GetString(g_strSGoods_19, g_strPositionShipOnBoard), g_strFormatInt_46, &m_xTovarOnBoard);
        m_xTovarOnBoard = (int)((double)m_xTovarOnBoard * g_scaleXBase);

        STATUS_IDF idf;
        idf.Open(g_strResourceWorldsGoodsIdf);
        m_goodCount = 0;
        int goodIndex = 0;
        while (goodIndex < 32 && idf.FindField(goodIndex, g_strName_7))
        {
            const char *filename = idf.FindField(goodIndex, g_strFilename_6);
            sprintf(Buffer, g_strResourceTextsGoodsGoodsTxt, g_localeInfo->m_language, filename);
            STATUS_LoadTextFromFile(Buffer, m_goods[goodIndex].m_text, 0x200);

            sprintf(Buffer, g_strResourceTextsGoodsGoodsNme, g_localeInfo->m_language, filename);
            STATUS_LoadTextFromFile(Buffer, m_goods[goodIndex].m_name, 0x40);

            char textureName[256];
            sprintf(textureName, g_strGoodsGoodsS138Tga, filename);
            m_goods[goodIndex].m_texture = LoadCachedImage(textureName, (const char *)&g_goodsTexturePrefix);

            sscanf(idf.FindField(goodIndex, g_strType_4), g_strFormatInt_47, &m_goods[goodIndex].m_type);
            sscanf(idf.FindField(goodIndex, g_strParams_0), g_strFormatInt5_1, &m_goods[goodIndex].m_params[0],
                   &m_goods[goodIndex].m_params[1], &m_goods[goodIndex].m_params[2], &m_goods[goodIndex].m_params[3],
                   &m_goods[goodIndex].m_params[4]);
            sscanf(idf.FindField(goodIndex, g_strWeight_1), g_strFormatInt_48, &m_goods[goodIndex].m_weight);
            ++goodIndex;
        }
        m_goodCount = goodIndex;

        int visible = 0;
        for (int goodSlot = 0; goodSlot < 32; ++goodSlot)
        {
            if (g_player->m_goods[goodSlot] > 0)
                m_goodIndexList[visible++] = goodSlot;
        }
        m_goodVisibleCount = visible;
        m_selectedIndex = 0;
        m_selectLockFlag = -1;

        m_scroll = STATUS_CreateScroll(g_strSGoods_20, g_strScrollTovar, m_backgroundSurface, m_wrapper, 0, &unk_153C8,
                                       (int)&CSGoods::Scroll_Tovar, this);
        m_scroll->SetRange(0, 0, m_goodVisibleCount);
        m_scroll->SetPageSize(m_editShipTovars->m_visibleLines);

        STATUS_CreateLabel(g_strSGoods_21, g_strKeyMaxWeight, -1, &m_labelMaxWeight, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSGoods_22, g_strKeyTotalWeight, -1, &m_labelTotalWeight, 0, 0, 1, 0);

        g_path->GetRectWithText(g_strSGoods_23, g_strRect0, (int *)&m_rect0, 0);
        STATUS_ScaleRect(&m_rect0);
        g_path->GetRectWithText(g_strSGoods_24, g_strRect1, (int *)&m_rect1, 0);
        STATUS_ScaleRect(&m_rect1);

        for (int templateIndex = 0; templateIndex < 10; ++templateIndex)
        {
            sprintf(Buffer, g_strFormatTemplateGoodsKey, templateIndex);
            g_path->ResolveHashString(m_templates[templateIndex], Buffer);
            g_path->ExpandText(m_templates[templateIndex]);
        }

        RECT pixelRect;
        pixelRect.left = 0;
        pixelRect.top = 0;
        pixelRect.right = 1;
        pixelRect.bottom = 1;
        m_pixelSurface = CreateSurface(&pixelRect);

        unk_149B8 = 0;
        unk_149BC = 0;
        unk_149C0 = 0;
        STATUS_DrawFrame(g_strCommon_3, g_strVignetteMain_0, m_backgroundSurface);
        m_redrawGoods = 1;
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsInit);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsInit);
        throw;
    }
}

// 0x10008A80
dword CSGoods::Start()
{
    try
    {
        if (!m_initialized)
        {
            Init();
            m_initialized = 1;
        }
        BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);

        int visible = 0;
        m_pendingAmount = 0;
        for (int goodSlot = 0; goodSlot < 32; ++goodSlot)
        {
            if (g_player->m_goods[goodSlot] > 0)
                m_goodIndexList[visible++] = goodSlot;
        }
        m_goodVisibleCount = visible;
        m_selectedIndex = 0;
        m_scroll->SetRange(0, 0, m_goodVisibleCount);
        NewTovarSelect(m_selectedIndex);
        m_redrawGoods = 1;
        m_wrapper->SetModal(0);
        dword result = m_wrapper->UpdateAll();
        m_rebuild = 1;
        return result;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsStart);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsStart);
        throw;
    }
}

// 0x10008BA0
dword CSGoods::Realize()
{
    try
    {
        if (m_rebuild)
        {
            BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
            m_wrapper->UpdateAll();
            m_rebuild = 0;
            m_redrawGoods = 1;
            m_redraw = 1;

            int capacity = g_data->m_ships[g_partyShipIndex].m_capacity;
            STATUS_DrawText(g_uiFont, m_labelMaxWeight.m_fontName, m_labelMaxWeight.m_fontSize, m_canvasSurface,
                            m_labelMaxWeight.m_x, m_labelMaxWeight.m_y, (char)m_labelMaxWeight.m_flags, 1,
                            m_labelMaxWeight.m_color, m_labelMaxWeight.m_text, capacity);

            long weight = CalculateVirtualWeight();
            STATUS_DrawText(g_uiFont, m_labelTotalWeight.m_fontName, m_labelTotalWeight.m_fontSize, m_canvasSurface,
                            m_labelTotalWeight.m_x, m_labelTotalWeight.m_y, (char)m_labelTotalWeight.m_flags, 1,
                            m_labelTotalWeight.m_color, m_labelTotalWeight.m_text, weight);
        }

        isDrawTovars();
        if (m_redraw)
            DrawImageRect(m_canvasSurface, m_offsetX, m_offsetY, 0);
        m_redraw = 0;
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsRealize);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsRealize);
        throw;
    }
}

// 0x10008D30
long CSGoods::CalculateVirtualWeight()
{
    long total = 0;
    int count = m_goodVisibleCount;
    if (count > 0)
    {
        for (int listIndex = 0; listIndex < count; ++listIndex)
        {
            int idx = m_goodIndexList[listIndex];
            if (m_goods[idx].m_type == 1)
            {
                total = (long)((double)g_player->m_goods[idx] * (double)m_goods[idx].m_weight * g_cargoWeightScale
                               + (double)total);
            }
            else
            {
                total += m_goods[idx].m_weight * g_player->m_goods[idx];
            }
        }
    }
    return total;
}

// 0x10008DC0
void CSGoods::DrawTovars()
{
    try
    {
        BlitRect(m_canvasSurface, m_backgroundSurface, &m_editShipTovars->m_rect, 0, 0, 0);

        RECT sampleRect;
        g_api2d->GetSpriteRect(unk_F7A0, &sampleRect);

        int halfWidth;
        int lineHeight;
        g_uiFont->Measure(m_editShipTovars->m_fontName, m_editShipTovars->m_fontSize, 1, g_strSampleWicked_0,
                          &halfWidth, &lineHeight);

        for (int row = m_scroll->m_pos; row < m_scroll->m_pos + m_editShipTovars->m_visibleLines; ++row)
        {
            if (row < m_goodVisibleCount)
            {
                int y = m_editShipTovars->m_rect.top + (row - m_scroll->m_pos) * lineHeight;
                if (row == m_selectedIndex)
                {
                    RECT selRect;
                    selRect.left = m_editShipTovars->m_rect.left;
                    selRect.right = m_editShipTovars->m_rect.right;
                    selRect.bottom = y + lineHeight;
                    selRect.top = y;
                    BlitImageRect(m_canvasSurface, g_textureTrans, &selRect, 0);
                }

                int idx = m_goodIndexList[row];
                STATUS_DrawText(g_uiFont, m_editShipTovars->m_fontName, m_editShipTovars->m_fontSize, m_canvasSurface,
                                m_xTovarName, y, 0, 1, m_editShipTovars->m_color, m_goods[idx].m_name);

                int amount = g_player->m_goods[idx];
                int divisor = (m_goods[idx].m_type == 1) ? 20 : 1;
                int value = (amount / divisor) * m_goods[idx].m_weight;
                STATUS_DrawText(g_uiFont, m_editShipTovars->m_fontName, m_editShipTovars->m_fontSize + 2,
                                m_canvasSurface, m_xTovarOnBoard, y, 2, 1, m_editShipTovars->m_color, g_strFormatInt_49,
                                value);

                STATUS_DrawText(g_uiFont, m_editShipTovars->m_fontName, m_editShipTovars->m_fontSize + 2,
                                m_canvasSurface, m_xTovarPrice, y, 2, 1, m_editShipTovars->m_color, g_strFormatInt_50,
                                amount);
            }
        }

        if (m_goodVisibleCount > 0 && m_selectedIndex >= 0)
        {
            RECT iconRect;
            g_path->GetRectEx(g_strSGoods_25, g_strRectTovar, (int *)&iconRect, g_scaleXBase, g_scaleYBase);
            int idx = m_goodIndexList[m_selectedIndex];
            BlitImage(m_canvasSurface, m_goods[idx].m_texture, &iconRect, 0, 0, 0);
        }
        m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsDrawTovars);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsDrawTovars);
        throw;
    }
}

// 0x100090C0
dword CSGoods::Execute(dword delta)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        if (g_goodsSelectCounter > 1)
            g_goodsSelectCounter = 0;
        m_wrapper->ProcessMessage(&point, 275, delta, 0);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsExecute);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsExecute);
        throw;
    }
}

// 0x10009190
dword CSGoods::ProcessMessage(LPBYTE pMData)
{
    if (pMData)
    {
        MESSAGE_HEAD head;
        memcpy(&head, pMData, sizeof(head));
        if (head.type == 0x17)
            m_rebuild = 1;
        return 1;
    }
    return 0;
}

// 0x100091D0
dword CSGoods::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);

        if (iMsg == 0x20A)
        {
            int wheel = (short)(wParam >> 16);
            int delta = (int)((double)wheel * g_wheelDeltaScale);
            for (int wheelStep = 0; wheelStep < abs(delta); ++wheelStep)
                ProcessMessage(0x100, delta <= 0 ? 40 : 38, 0);
        }

        if (iMsg == 0x100 || iMsg == 0x20A)
        {
            switch (wParam)
            {
                case 13:
                {
                    CButton *okButton = (CButton *)m_buttons[BUTTON_OK].m_control;
                    okButton->m_dragStep = 1;
                    okButton->Update();
                    break;
                }
                case 27:
                    STATUS_SwitchScreen(10);
                    break;
                case 37:
                {
                    CButton *leftButton = (CButton *)m_buttons[BUTTON_LEFT].m_control;
                    leftButton->m_dragStep = 1;
                    leftButton->Update();
                    break;
                }
                case 38:
                {
                    if (m_selectedIndex > 0)
                    {
                        int selected = m_selectedIndex - 1;
                        m_selectedIndex = selected;
                        int pos = m_scroll->m_pos;
                        if (selected < pos)
                        {
                            --pos;
                            m_scroll->SetPos(pos);
                        }
                        NewTovarSelect(m_selectedIndex);
                        ++g_goodsSelectCounter;
                    }
                    break;
                }
                case 39:
                {
                    CButton *rightButton = (CButton *)m_buttons[BUTTON_RIGHT].m_control;
                    rightButton->m_dragStep = 1;
                    rightButton->Update();
                    break;
                }
                case 40:
                {
                    if (m_selectedIndex < m_goodVisibleCount - 1)
                    {
                        int selected = m_selectedIndex + 1;
                        m_selectedIndex = selected;
                        int pos = m_scroll->m_pos;
                        if (selected >= pos + m_scroll->m_pageSize)
                        {
                            ++pos;
                            m_scroll->SetPos(pos);
                        }
                        NewTovarSelect(m_selectedIndex);
                    }
                    break;
                }
                default:
                    break;
            }
        }

        m_wrapper->ProcessMessage(&point, iMsg, wParam, lParam);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsProcessMessage);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsProcessMessage);
        throw;
    }
}

// ---------------------------------------------------------------------------
// Callbacks
// ---------------------------------------------------------------------------

// 0x10009420 (IDA entry 0x100093f8 is the switch byte table in front of it)
void __fastcall CSGoods::ButtonCallback(CButton *button, char *userData)
{
    CSGoods *self = (CSGoods *)userData;
    try
    {
        int oldClicked = button->m_dragStep;
        int wasPressed = (button->m_result == 1) ? 1 : 0;
        button->m_dragStep = 0;
        button->m_result = 0;

        BlitImageAuto(self->m_canvasSurface, self->m_buttons[button->m_id].m_surfaces[button->m_state],
                      button->m_rect.left, button->m_rect.top, 1);

        int step = 1;
        if (GetAsyncKeyState(0x10) < 0)
            step = 10;

        if (wasPressed || oldClicked != 0)
        {
            switch (button->m_id)
            {
                case BUTTON_EXIT:
                    STATUS_SwitchScreen(10);
                    break;
                case BUTTON_STUFF:
                    STATUS_SwitchScreen(0);
                    break;
                case BUTTON_GOODS:
                    break;
                case BUTTON_SHIP:
                    STATUS_SwitchScreen(2);
                    break;
                case BUTTON_CHEST:
                    STATUS_SwitchScreen(3);
                    break;
                case BUTTON_LOGBOOK:
                    STATUS_SwitchScreen(4);
                    break;
                case BUTTON_OK:
                {
                    int idx = self->m_goodIndexList[self->m_selectedIndex];
                    int amount = g_player->m_goods[idx] - self->m_pendingAmount;
                    self->m_pendingAmount = 0;
                    g_player->m_goods[idx] = amount;
                    self->m_editThrow->SetIntText(0);
                    self->m_rebuild = 1;
                    break;
                }
                case BUTTON_LEFT:
                {
                    int decrease = step * oldClicked;
                    self->m_pendingAmount -= decrease;
                    if (self->m_pendingAmount < 0)
                        self->m_pendingAmount = 0;
                    self->m_editThrow->SetIntText(self->m_pendingAmount);
                    break;
                }
                case BUTTON_RIGHT:
                {
                    int increase = step * oldClicked;
                    self->m_pendingAmount += increase;
                    int idx = self->m_goodIndexList[self->m_selectedIndex];
                    int amount = g_player->m_goods[idx];
                    if (self->m_pendingAmount > amount)
                        self->m_pendingAmount = amount;
                    self->m_editThrow->SetIntText(self->m_pendingAmount);
                    break;
                }
                case BUTTON_ITEMUP:
                {
                    for (int upStep = 0; upStep < oldClicked; ++upStep)
                        self->ProcessMessage(0x100, 38, 0);
                    break;
                }
                case BUTTON_ITEMDOWN:
                {
                    for (int downStep = 0; downStep < oldClicked; ++downStep)
                        self->ProcessMessage(0x100, 40, 0);
                    break;
                }
                default:
                    break;
            }
        }
        self->m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsButtonCallback);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsButtonCallback);
        throw;
    }
}

// 0x100096A0
void __fastcall CSGoods::EditHelpCallback(CEdit *edit, char *userData)
{
    CSGoods *self = (CSGoods *)userData;
    try
    {
        self->m_redraw = 1;
        BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &edit->m_rect, 0, 0, 0);

        int yOffset = edit->m_rect.bottom - edit->m_rect.top - edit->m_lineHeight * edit->m_lineCount;
        yOffset = (int)((double)yOffset * g_half);
        for (int line = edit->m_topLine; line < edit->m_topLine + edit->m_visibleLines; ++line)
        {
            if (line < edit->m_lineCount)
            {
                char text[256];
                strncpy(text, edit->m_lines[line].start, edit->m_lines[line].count);
                text[edit->m_lines[line].count] = 0;
                int x = (int)((double)(edit->m_rect.right + edit->m_rect.left) * g_half);
                int y = yOffset + edit->m_rect.top + (line - edit->m_topLine) * edit->m_lineHeight;
                STATUS_DrawText(g_uiFont, edit->m_fontName, edit->m_fontSize, self->m_canvasSurface, x, y, 1, 1,
                                edit->m_color, g_strFormatStr_7, text);
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsEditHelpCallback);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsEditHelpCallback);
        throw;
    }
}

// 0x10009840
void __fastcall CSGoods::Scroll_Tovar(CCustomControl *scroll, char *userData)
{
    CSGoods *self = (CSGoods *)userData;
    try
    {
        if (scroll->m_drawMode == 0)
        {
            RECT rc;
            g_api2d->GetSpriteRect(g_scrollThumbMiddleImage, &rc);
            BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &scroll->m_rect, 0, 0, 0);

            int thumbSize = scroll->m_thumbSize;
            if (thumbSize == 0)
                thumbSize = 1;
            BlitImageAuto(self->m_canvasSurface, g_scrollThumbTopImage, scroll->m_rect.left + 2, scroll->m_thumbPos, 1);

            int y = scroll->m_thumbPos + 19;
            for (int part = 0; part < thumbSize - 1; part += 3)
            {
                BlitImageAuto(self->m_canvasSurface, g_scrollThumbMiddleImage, scroll->m_rect.left + 2, y + part, 1);
            }
            BlitImageAuto(self->m_canvasSurface, g_scrollThumbBottomImage, scroll->m_rect.left + 2, y + thumbSize - 1,
                          1);
        }
        else if (scroll->m_drawMode == 1)
        {
            for (int buttonIndex = 0; buttonIndex < 2; ++buttonIndex)
            {
                CControl *control;
                if (buttonIndex == 0)
                    control = (CControl *)scroll->m_firstButton;
                else
                    control = (CControl *)scroll->m_secondButton;
                if (control)
                {
                    BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &control->m_rect, 0, 0, 0);
                    int image = (&g_scrollButtonImages)[5 * control->m_id + control->m_state];
                    BlitImageAuto(self->m_canvasSurface, image, control->m_rect.left, control->m_rect.top, 1);
                }
            }
        }
        if (scroll->m_dirty)
            self->m_redrawGoods = 1;
        self->m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsScrollTovar);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsScrollTovar);
        throw;
    }
}

// 0x10009A10
void CSGoods::NewTovarSelect(long index)
{
    try
    {
        if (m_selectLockFlag < 0)
        {
            m_selectedIndex = (int)index;
            int idx = m_goodIndexList[index];
            m_redrawGoods = 1;
            m_pendingAmount = 0;
            m_editThrow->SetIntText(0);
            m_editTovarName->SetText(m_goods[idx].m_name);
            m_redraw = 1;
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsNewTovarSelect);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsNewTovarSelect);
        throw;
    }
}

// 0x10009B00
void CSGoods::isDrawTovars()
{
    try
    {
        if (m_goodVisibleCount > 0)
        {
            int idx = m_goodIndexList[m_selectedIndex];
            if (m_redrawGoods)
            {
                DrawTovars();
                char Buffer[4096];
                sprintf(Buffer, m_templates[m_goods[idx].m_type], m_goods[idx].m_params[0], m_goods[idx].m_params[1],
                        m_goods[idx].m_params[2], m_goods[idx].m_params[3], m_goods[idx].m_params[4]);
                m_editInvChars->SetText(Buffer);
                m_editInvText->SetText(m_goods[idx].m_text);
                m_redrawGoods = 0;
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsIsDrawTovars);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsIsDrawTovars);
        throw;
    }
}

// 0x10009C60 (declared after use; prototype is in the class header)
void __fastcall CSGoods::EditShipTovarCallback(CEdit *edit, char *userData)
{
    CSGoods *self = (CSGoods *)userData;
    try
    {
        if (edit->m_result == 100)
        {
            CCustomControl *scroll = self->m_scroll;
            int line = edit->m_clickLine;
            int idx = line + scroll->m_pos;
            if (idx < self->m_goodVisibleCount && idx >= 0 && line < scroll->m_pageSize && self->m_selectedIndex != idx)
            {
                self->NewTovarSelect(idx);
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace(&errorCode);
        g_log->AppendTrace((void *)g_strLogCSGoodsEditShipTovarCallback);
        throw;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSGoodsEditShipTovarCallback);
        throw;
    }
}
