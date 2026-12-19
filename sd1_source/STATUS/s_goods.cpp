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
    m_flag14 = 1;
    m_initialized = 0;
    m_surface4 = -1;
    m_surface8 = -1;
    unk_38 = 1;
    unk_40 = 0;
    unk_54 = 0;
    unk_58 = 0;
    unk_5C = 0;
    unk_3C = 1;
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
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aCsgoodsCsgoods);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aCsgoodsCsgoods);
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
        m_surface4 = LoadTextureName(lpFileName->GetString(aSgoods, aBackground_1),
                                     ReturnedString);
        unk_18 = 0;
        unk_1C = 0;
        m_wrapper->SetCallback(0, 0);
        m_screenRect = g_screenRect;
        m_surface8 = CreateSurface(&m_screenRect);
        dword backSurface = CreateSurface(&m_screenRect);
        BlitImageRect(backSurface, m_surface4, &g_screenRect, 0);
        g_api2d->v08(m_surface4);
        m_surface4 = backSurface;

        STATUS_CreateButton(aSgoods_0, aLbOk, m_surface4, 6, 0, 15,
                            (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_OK], m_wrapper);
        STATUS_CreateButton(aSgoods_1, aLbLeft, m_surface4, 7, 0, 15,
                            (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_LEFT], m_wrapper);
        STATUS_CreateButton(aSgoods_2, aLbRight, m_surface4, 8, 0, 15,
                            (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_RIGHT], m_wrapper);
        m_buttons[BUTTON_LEFT].m_control->m_28 |= 0x10;
        m_buttons[BUTTON_RIGHT].m_control->m_28 |= 0x10;

        STATUS_CreateButton(aSstuff_16, aLbChest_1, m_surface4, 4, 0, 15,
                            (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_CHEST], m_wrapper);
        STATUS_CreateButton(aSstuff_17, aLbStuff_1, m_surface4, 1, 0, 15,
                            (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_STUFF], m_wrapper);
        STATUS_CreateButton(aSstuff_18, aLbShip_1, m_surface4, 3, 0, 15,
                            (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_SHIP], m_wrapper);
        STATUS_CreateButton(aSstuff_19, aLbLogbook_1, m_surface4, 5, 0, 15,
                            (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_LOGBOOK], m_wrapper);
        STATUS_CreateButton(aSstuff_20, aLbGoods_1, m_surface4, 2, 0, 15,
                            (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_GOODS], m_wrapper);
        STATUS_CreateButton(aSstuff_21, aLbExit_1, m_surface4, 0, 0, 15,
                            (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_EXIT], m_wrapper);
        ((CButton *)m_buttons[BUTTON_GOODS].m_control)->SetState(0);

        STATUS_CreateButton(aSgoods_3, aLbItemup_0, m_surface4, 9, 0, 31,
                            (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_ITEMUP], m_wrapper);
        STATUS_CreateButton(aSgoods_4, aLbItemdown_0, m_surface4, 10, 0, 31,
                            (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_ITEMDOWN], m_wrapper);

        STATUS_CreateText(aSgoods_5, aTitle0_1, m_surface4, &m_titles[0]);
        STATUS_DrawFrame(aCommon_2, aVignetteDesc, m_surface4);
        STATUS_DrawFrame(aSgoods_6, aVignette1, m_surface4);
        STATUS_DrawFrame(aSgoods_7, aVignette2, m_surface4);

        char Buffer[256];
        for (int titleIndex = 1; titleIndex < 64; ++titleIndex)
        {
            sprintf(Buffer, aTitleD_1, titleIndex);
            if (!STATUS_CreateText(aSgoods_8, Buffer, m_surface4,
                                   &m_titles[titleIndex]))
                break;
        }

        m_editInvChars = STATUS_CreateEdit(aSgoods_9, aEditinvchars,
                                           m_surface4, 3,
                                           (int)&CSGoods::EditHelpCallback,
                                           this, m_wrapper);
        m_editInvChars->SetLineHeight(m_editInvChars->m_lineHeight - 2);

        m_editInvText = STATUS_CreateEdit(aSgoods_10, aEditinvtext_0,
                                          m_surface4, 3,
                                          (int)&STATUS_EditTextCallback,
                                          this, m_wrapper);
        m_editInvText->SetLineHeight(m_editInvText->m_lineHeight - 2);

        m_editTovarName = STATUS_CreateEdit(aSgoods_11, aEdittovarname,
                                            m_surface4, 3,
                                            (int)&CSGoods::EditHelpCallback,
                                            this, m_wrapper);
        m_editThrow = STATUS_CreateEdit(aSgoods_12, aEditthrow, m_surface4, 3,
                                        (int)&CSGoods::EditHelpCallback,
                                        this, m_wrapper);
        m_editThrow->SetScrollOffset(0);
        m_editThrow->SetIntText(0);

        STATUS_GetIniRect(aSgoods_13, aRamka_0, -1, 0, 0, m_surface4, 0);
        STATUS_GetIniRect(aSgoods_14, aRamkaTavern, -1, 0, 0, m_surface4, 0);
        STATUS_GetIniRect(aSgoods_15, aRamkaShip, -1, 0, 0, m_surface4, 0);

        m_editShipTovars = STATUS_CreateEdit(aSgoods_16, aEditshiptovars,
                                             m_surface4, 2,
                                             (int)&CSGoods::EditShipTovarCallback,
                                             this, m_wrapper);
        m_editShipTovars->SetScrollOffset(0);

        sscanf(lpFileName->GetString(aSgoods_17, aPShiptovarname), aD_44,
               &m_xTovarName);
        m_xTovarName = (int)((double)m_xTovarName * g_scaleXBase);
        sscanf(lpFileName->GetString(aSgoods_18, aPShipprice), aD_45,
               &m_xTovarPrice);
        m_xTovarPrice = (int)((double)m_xTovarPrice * g_scaleXBase);
        sscanf(lpFileName->GetString(aSgoods_19, aPShiponboard), aD_46,
               &m_xTovarOnBoard);
        m_xTovarOnBoard = (int)((double)m_xTovarOnBoard * g_scaleXBase);

        STATUS_IDF idf;
        idf.Open(aResourceWorlds_7);
        m_goodCount = 0;
        int goodIndex = 0;
        while (goodIndex < 32 && idf.FindField(goodIndex, aName_7))
        {
            const char * filename = idf.FindField(goodIndex, aFilename_6);
            sprintf(Buffer, aResourceTextsS_1, g_localeInfo->m_name, filename);
            STATUS_LoadTextFromFile(Buffer, m_goods[goodIndex].m_text, 0x200);

            sprintf(Buffer, aResourceTextsS_2, g_localeInfo->m_name, filename);
            STATUS_LoadTextFromFile(Buffer, m_goods[goodIndex].m_name, 0x40);

            char textureName[256];
            sprintf(textureName, aGoodsGoodsS138, filename);
            m_goods[goodIndex].m_texture =
                LoadCachedImage(textureName, (const char *)&g_field25F14);

            sscanf(idf.FindField(goodIndex, aType_4), aD_47,
                   &m_goods[goodIndex].m_type);
            sscanf(idf.FindField(goodIndex, aParams_0), aDDDDD_1,
                   &m_goods[goodIndex].m_params[0],
                   &m_goods[goodIndex].m_params[1],
                   &m_goods[goodIndex].m_params[2],
                   &m_goods[goodIndex].m_params[3],
                   &m_goods[goodIndex].m_params[4]);
            sscanf(idf.FindField(goodIndex, aWeight_1), aD_48,
                   &m_goods[goodIndex].m_weight);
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

        m_scroll = STATUS_CreateScroll(aSgoods_20, aScrollTovar, m_surface4,
                                       m_wrapper, 0, &unk_153C8,
                                       (int)&CSGoods::Scroll_Tovar, this);
        m_scroll->SetRange(0, 0, m_goodVisibleCount);
        m_scroll->SetPageSize(m_editShipTovars->m_visibleLines);

        STATUS_CreateLabel(aSgoods_21, aSMaxweight, -1, &m_labelMaxWeight,
                           0, 0, 1, 0);
        STATUS_CreateLabel(aSgoods_22, aSTotalweight, -1, &m_labelTotalWeight,
                           0, 0, 1, 0);

        lpFileName->GetRectWithText(aSgoods_23, aRect0, (int *)&m_rect0, 0);
        STATUS_ScaleRect(&m_rect0);
        lpFileName->GetRectWithText(aSgoods_24, aRect1, (int *)&m_rect1, 0);
        STATUS_ScaleRect(&m_rect1);

        for (int templateIndex = 0; templateIndex < 10; ++templateIndex)
        {
            sprintf(Buffer, aTDgoods, templateIndex);
            lpFileName->ResolveHashString(m_templates[templateIndex], Buffer);
            lpFileName->ExpandText(m_templates[templateIndex]);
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
        STATUS_DrawFrame(aCommon_3, aVignetteMain_0, m_surface4);
        m_redrawGoods = 1;
        return 1;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aVoidCsgoodsIni);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aVoidCsgoodsIni);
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
        BlitImageAuto(m_surface8, m_surface4, 0, 0, 0);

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
        unk_3C = 1;
        return result;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aVoidCsgoodsSta);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aVoidCsgoodsSta);
        throw;
    }
}

// 0x10008BA0
dword CSGoods::Realize()
{
    try
    {
        if (unk_3C)
        {
            BlitImageAuto(m_surface8, m_surface4, 0, 0, 0);
            m_wrapper->UpdateAll();
            unk_3C = 0;
            m_redrawGoods = 1;
            unk_38 = 1;

            int capacity = g_data->m_ships[g_field25EFC].m_capacity;
            STATUS_DrawText(ArgList, m_labelMaxWeight.m_fontName,
                            m_labelMaxWeight.m_fontSize, m_surface8,
                            m_labelMaxWeight.m_x, m_labelMaxWeight.m_y,
                            (char)m_labelMaxWeight.m_flags, 1,
                            m_labelMaxWeight.m_color, m_labelMaxWeight.m_text,
                            capacity);

            long weight = CalculateVirtualWeight();
            STATUS_DrawText(ArgList, m_labelTotalWeight.m_fontName,
                            m_labelTotalWeight.m_fontSize, m_surface8,
                            m_labelTotalWeight.m_x, m_labelTotalWeight.m_y,
                            (char)m_labelTotalWeight.m_flags, 1,
                            m_labelTotalWeight.m_color,
                            m_labelTotalWeight.m_text, weight);
        }

        isDrawTovars();
        if (unk_38)
            DrawImageRect(m_surface8, unk_18, unk_1C, 0);
        unk_38 = 0;
        return 1;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aBoolCsgoodsRea);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aBoolCsgoodsRea);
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
                total = (long)((double)g_player->m_goods[idx] *
                               (double)m_goods[idx].m_weight * g_flt005 +
                               (double)total);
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
        BlitRect(m_surface8, m_surface4, &m_editShipTovars->m_rect, 0, 0, 0);

        RECT sampleRect;
        g_api2d->v07(unk_F7A0, &sampleRect);

        int halfWidth;
        int lineHeight;
        ArgList->Measure(m_editShipTovars->m_fontName,
                         m_editShipTovars->m_fontSize, 1, aWicked_0,
                         &halfWidth, &lineHeight);

        for (int row = m_scroll->m_pos;
             row < m_scroll->m_pos + m_editShipTovars->m_visibleLines;
             ++row)
        {
            if (row < m_goodVisibleCount)
            {
                int y = m_editShipTovars->m_rect.top +
                        (row - m_scroll->m_pos) * lineHeight;
                if (row == m_selectedIndex)
                {
                    RECT selRect;
                    selRect.left = m_editShipTovars->m_rect.left;
                    selRect.right = m_editShipTovars->m_rect.right;
                    selRect.bottom = y + lineHeight;
                    selRect.top = y;
                    BlitImageRect(m_surface8, g_textureTrans, &selRect, 0);
                }

                int idx = m_goodIndexList[row];
                STATUS_DrawText(ArgList, m_editShipTovars->m_fontName,
                                m_editShipTovars->m_fontSize, m_surface8,
                                m_xTovarName, y, 0, 1,
                                m_editShipTovars->m_color,
                                m_goods[idx].m_name);

                int amount = g_player->m_goods[idx];
                int divisor = (m_goods[idx].m_type == 1) ? 20 : 1;
                int value = (amount / divisor) * m_goods[idx].m_weight;
                STATUS_DrawText(ArgList, m_editShipTovars->m_fontName,
                                m_editShipTovars->m_fontSize + 2, m_surface8,
                                m_xTovarOnBoard, y, 2, 1,
                                m_editShipTovars->m_color, aD_49, value);

                STATUS_DrawText(ArgList, m_editShipTovars->m_fontName,
                                m_editShipTovars->m_fontSize + 2, m_surface8,
                                m_xTovarPrice, y, 2, 1,
                                m_editShipTovars->m_color, aD_50, amount);
            }
        }

        if (m_goodVisibleCount > 0 && m_selectedIndex >= 0)
        {
            RECT iconRect;
            lpFileName->GetRectEx(aSgoods_25, aRectTovar, (int *)&iconRect,
                                  g_scaleXBase, g_scaleYBase);
            int idx = m_goodIndexList[m_selectedIndex];
            BlitImage(m_surface8, m_goods[idx].m_texture, &iconRect, 0, 0, 0);
        }
        unk_38 = 1;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aVoidCsgoodsDra);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aVoidCsgoodsDra);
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
        if (g_field25F10 > 1)
            g_field25F10 = 0;
        m_wrapper->ProcessMessage(&point, 275, delta, 0);
        return 1;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aBoolCsgoodsExe);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aBoolCsgoodsExe);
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
            unk_3C = 1;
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
            int delta = (int)((double)wheel * g_flt000833);
            for (int wheelStep = 0; wheelStep < abs(delta); ++wheelStep)
                ProcessMessage(0x100, delta <= 0 ? 40 : 38, 0);
        }

        if (iMsg == 0x100 || iMsg == 0x20A)
        {
            switch (wParam)
            {
        case 13:
        {
            CButton * button = (CButton *)m_buttons[BUTTON_OK].m_control;
            button->m_194 = 1;
            button->Update();
            break;
        }
        case 27:
            STATUS_SwitchScreen(10);
            break;
        case 37:
        {
            CButton * button = (CButton *)m_buttons[BUTTON_LEFT].m_control;
            button->m_194 = 1;
            button->Update();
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
                ++g_field25F10;
            }
            break;
        }
        case 39:
        {
            CButton * button = (CButton *)m_buttons[BUTTON_RIGHT].m_control;
            button->m_194 = 1;
            button->Update();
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
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aBoolCsgoodsPro);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aBoolCsgoodsPro);
        throw;
    }
}

// ---------------------------------------------------------------------------
// Callbacks
// ---------------------------------------------------------------------------

// 0x10009420 (IDA entry 0x100093f8 is the switch byte table in front of it)
void __fastcall CSGoods::ButtonCallback(CButton * b, char * Temp)
{
    CSGoods * self = (CSGoods *)Temp;
    try
    {
        int oldClicked = b->m_194;
        int wasPressed = (b->m_24 == 1) ? 1 : 0;
        b->m_194 = 0;
        b->m_24 = 0;

        BlitImageAuto(self->m_surface8,
                      self->m_buttons[b->m_1C].m_surfaces[b->m_20],
                      b->m_rect.left, b->m_rect.top, 1);

        int step = 1;
        if (GetAsyncKeyState(0x10) < 0)
            step = 10;

        if (wasPressed || oldClicked != 0)
        {
            switch (b->m_1C)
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
                self->unk_3C = 1;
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
        self->unk_38 = 1;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aVoidCsgoodsBut);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aVoidCsgoodsBut);
        throw;
    }
}

// 0x100096A0
void __fastcall CSGoods::EditHelpCallback(CEdit * e, char * Temp)
{
    CSGoods * self = (CSGoods *)Temp;
    try
    {
        self->unk_38 = 1;
        BlitRect(self->m_surface8, self->m_surface4, &e->m_rect, 0, 0, 0);

        int yOffset = e->m_rect.bottom - e->m_rect.top -
                      e->m_lineHeight * e->m_lineCount;
        yOffset = (int)((double)yOffset * g_flt05);
        for (int line = e->m_topLine;
             line < e->m_topLine + e->m_visibleLines; ++line)
        {
            if (line < e->m_lineCount)
            {
                char text[256];
                strncpy(text, e->m_lines[line].start, e->m_lines[line].count);
                text[e->m_lines[line].count] = 0;
                int x = (int)((double)(e->m_rect.right + e->m_rect.left) *
                              g_flt05);
                int y = yOffset + e->m_rect.top +
                        (line - e->m_topLine) * e->m_lineHeight;
                STATUS_DrawText(ArgList, e->m_fontName, e->m_fontSize,
                                self->m_surface8, x, y, 1, 1, e->m_color,
                                aS_7, text);
            }
        }
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aVoidCsgoodsEdi);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aVoidCsgoodsEdi);
        throw;
    }
}

// 0x10009840
void __fastcall CSGoods::Scroll_Tovar(CCustomControl * s, char * Temp)
{
    CSGoods * self = (CSGoods *)Temp;
    try
    {
        if (s->unk_1A4 == 0)
        {
            RECT rc;
            g_api2d->v07(g_field25BDC, &rc);
            BlitRect(self->m_surface8, self->m_surface4, &s->m_rect,
                     0, 0, 0);

            int thumbSize = s->m_thumbSize;
            if (thumbSize == 0)
                thumbSize = 1;
            BlitImageAuto(self->m_surface8, g_field25BD8, s->m_rect.left + 2,
                          s->m_thumbPos, 1);

            int y = s->m_thumbPos + 19;
            for (int part = 0; part < thumbSize - 1; part += 3)
            {
                BlitImageAuto(self->m_surface8, g_field25BDC,
                              s->m_rect.left + 2, y + part, 1);
            }
            BlitImageAuto(self->m_surface8, g_field25BE0, s->m_rect.left + 2,
                          y + thumbSize - 1, 1);
        }
        else if (s->unk_1A4 == 1)
        {
            for (int buttonIndex = 0; buttonIndex < 2; ++buttonIndex)
            {
                CControl * control;
                if (buttonIndex == 0)
                    control = (CControl *)s->unk_19C;
                else
                    control = (CControl *)s->unk_1A0;
                if (control)
                {
                    BlitRect(self->m_surface8, self->m_surface4,
                             &control->m_rect, 0, 0, 0);
                    int image = (&g_field25BEC)[5 * control->m_1C +
                                                control->m_20];
                    BlitImageAuto(self->m_surface8, image,
                                  control->m_rect.left,
                                  control->m_rect.top, 1);
                }
            }
        }
        if (s->m_dirty)
            self->m_redrawGoods = 1;
        self->unk_38 = 1;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aVoidCsgoodsScr);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aVoidCsgoodsScr);
        throw;
    }
}

// 0x10009A10
void CSGoods::NewTovarSelect(long numtovar)
{
    try
    {
        if (m_selectLockFlag < 0)
        {
            m_selectedIndex = (int)numtovar;
            int idx = m_goodIndexList[numtovar];
            m_redrawGoods = 1;
            m_pendingAmount = 0;
            m_editThrow->SetIntText(0);
            m_editTovarName->SetText(m_goods[idx].m_name);
            unk_38 = 1;
        }
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aVoidCsgoodsNew);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aVoidCsgoodsNew);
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
                sprintf(Buffer, m_templates[m_goods[idx].m_type],
                        m_goods[idx].m_params[0],
                        m_goods[idx].m_params[1],
                        m_goods[idx].m_params[2],
                        m_goods[idx].m_params[3],
                        m_goods[idx].m_params[4]);
                m_editInvChars->SetText(Buffer);
                m_editInvText->SetText(m_goods[idx].m_text);
                m_redrawGoods = 0;
            }
        }
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aVoidCsgoodsIsd);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aVoidCsgoodsIsd);
        throw;
    }
}

// 0x10009C60 (declared after use; prototype is in the class header)
void __fastcall CSGoods::EditShipTovarCallback(CEdit * e, char * Temp)
{
    CSGoods * self = (CSGoods *)Temp;
    try
    {
        if (e->m_24 == 100)
        {
            CCustomControl * scroll = self->m_scroll;
            int line = e->m_clickLine;
            int idx = line + scroll->m_pos;
            if (idx < self->m_goodVisibleCount && idx >= 0 &&
                line < scroll->m_pageSize &&
                self->m_selectedIndex != idx)
            {
                self->NewTovarSelect(idx);
            }
        }
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01((void *)aVoidCsgoodsEdi_0);
        throw;
    }
    catch (...)
    {
        g_log->v01((void *)aVoidCsgoodsEdi_0);
        throw;
    }
}
