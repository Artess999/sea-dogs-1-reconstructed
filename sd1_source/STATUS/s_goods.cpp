#include "engine_config.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "s_goods.h"
#include "ui_2d.h"

// ---------------------------------------------------------------------------
// CSGoods construction / destruction
// ---------------------------------------------------------------------------

// 0x10008040
CSGoods::CSGoods()
{
    m_wrapper = 0;
}

// 0x10008080
CSGoods::~CSGoods()
{
    try
    {
        UI_2D *wrapper = m_wrapper;
        if (wrapper)
        {
            wrapper->ReleaseWidgets();
            ::operator delete(wrapper);
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"CSGoods::~CSGoods()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"CSGoods::~CSGoods()");
        throw;
    }
}

// ---------------------------------------------------------------------------
// UI_PANEL interface
// ---------------------------------------------------------------------------

// 0x10008130
#pragma inline_depth(0)

void CSGoods::Init()
{
    try
    {
        m_wrapper = new UI_2D(g_api, 0);
        m_backgroundSurface = LoadTextureName(g_path->GetString("SGoods", "background"), g_texturePath);
        m_offsetX = 0;
        m_offsetY = 0;
        m_wrapper->SetViewport(0, 0);
        m_screenRect = g_screenRect;
        m_canvasSurface = CreateSurface(&m_screenRect);
        dword backSurface = CreateSurface(&m_screenRect);
        BlitImageRect(backSurface, m_backgroundSurface, &g_screenRect, 0);
        g_api2d->ReleaseSprite(m_backgroundSurface);
        m_backgroundSurface = backSurface;

        STATUS_CreateButton("SGoods", "lb_Ok", m_backgroundSurface, 6, 0, 15, (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_OK], m_wrapper);
        STATUS_CreateButton("SGoods", "lb_Left", m_backgroundSurface, 7, 0, 15, (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_LEFT], m_wrapper);
        STATUS_CreateButton("SGoods", "lb_Right", m_backgroundSurface, 8, 0, 15, (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_RIGHT], m_wrapper);
        m_buttons[BUTTON_LEFT].m_control->m_flags |= 0x10;
        m_buttons[BUTTON_RIGHT].m_control->m_flags |= 0x10;

        STATUS_CreateButton("SStuff", "lb_Chest", m_backgroundSurface, 4, 0, 15, (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_CHEST], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Stuff", m_backgroundSurface, 1, 0, 15, (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_STUFF], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Ship", m_backgroundSurface, 3, 0, 15, (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_SHIP], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_LogBook", m_backgroundSurface, 5, 0, 15, (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_LOGBOOK], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Goods", m_backgroundSurface, 2, 0, 15, (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_GOODS], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Exit", m_backgroundSurface, 0, 0, 15, (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_EXIT], m_wrapper);
        ((CButton *)m_buttons[BUTTON_GOODS].m_control)->SetEnabledState(0);

        STATUS_CreateButton("SGoods", "lb_ItemUp", m_backgroundSurface, 9, 0, 31, (int)&CSGoods::ButtonCallback, this,
                            &m_buttons[BUTTON_ITEMUP], m_wrapper);
        STATUS_CreateButton("SGoods", "lb_ItemDown", m_backgroundSurface, 10, 0, 31, (int)&CSGoods::ButtonCallback,
                            this, &m_buttons[BUTTON_ITEMDOWN], m_wrapper);

        STATUS_CreateText("SGoods", "title0", m_backgroundSurface, &m_titles[0]);
        STATUS_DrawFrame("Common", "vignette_desc", m_backgroundSurface);
        STATUS_DrawFrame("SGoods", "vignette1", m_backgroundSurface);
        STATUS_DrawFrame("SGoods", "vignette2", m_backgroundSurface);

        char Buffer[256];
        for (int titleIndex = 1; titleIndex < 64; ++titleIndex)
        {
            sprintf(Buffer, "title%d", titleIndex);
            if (!STATUS_CreateText("SGoods", Buffer, m_backgroundSurface, &m_titles[titleIndex]))
                break;
        }

        m_editInvChars = STATUS_CreateEdit("SGoods", "EditInvChars", m_backgroundSurface, 3,
                                           (int)&CSGoods::EditHelpCallback, this, m_wrapper);
        m_editInvChars->SetLineHeight(m_editInvChars->m_lineHeight - 2);

        m_editInvText = STATUS_CreateEdit("SGoods", "EditInvText", m_backgroundSurface, 3,
                                          (int)&STATUS_EditTextCallback, this, m_wrapper);
        m_editInvText->SetLineHeight(m_editInvText->m_lineHeight - 2);

        m_editTovarName = STATUS_CreateEdit("SGoods", "EditTovarName", m_backgroundSurface, 3,
                                            (int)&CSGoods::EditHelpCallback, this, m_wrapper);
        m_editThrow = STATUS_CreateEdit("SGoods", "EditThrow", m_backgroundSurface, 3, (int)&CSGoods::EditHelpCallback,
                                        this, m_wrapper);
        m_editThrow->SetInputEnabled(0);
        m_editThrow->SetIntText(0);

        STATUS_GetIniRect("SGoods", "ramka", -1, 0, 0, m_backgroundSurface, 0);
        STATUS_GetIniRect("SGoods", "ramka_tavern", -1, 0, 0, m_backgroundSurface, 0);
        STATUS_GetIniRect("SGoods", "ramka_ship", -1, 0, 0, m_backgroundSurface, 0);

        m_editShipTovars = STATUS_CreateEdit("SGoods", "EditShipTovars", m_backgroundSurface, 2,
                                             (int)&CSGoods::EditShipTovarCallback, this, m_wrapper);
        m_editShipTovars->SetInputEnabled(0);

        sscanf(g_path->GetString("SGoods", "p_ShipTovarName"), "%d", &m_xTovarName);
        m_xTovarName = (int)(m_xTovarName * g_scaleXBase);
        sscanf(g_path->GetString("SGoods", "p_ShipPrice"), "%d", &m_xTovarPrice);
        m_xTovarPrice = (int)(m_xTovarPrice * g_scaleXBase);
        sscanf(g_path->GetString("SGoods", "p_ShipOnBoard"), "%d", &m_xTovarOnBoard);
        m_xTovarOnBoard = (int)(m_xTovarOnBoard * g_scaleXBase);

        IDF idf;
        idf.Open("RESOURCE\\WORLDS\\goods.idf");
        m_goodCount = 0;
        int goodIndex = 0;
        while (goodIndex < 32 && idf.FindField(goodIndex, "name"))
        {
            const char *filename = idf.FindField(goodIndex, "filename");
            sprintf(Buffer, "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.txt", g_localeInfo->language, filename);
            LoadTextFromFile(Buffer, m_goods[goodIndex].m_description, 0x200);

            sprintf(Buffer, "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.nme", g_localeInfo->language, filename);
            LoadTextFromFile(Buffer, m_goods[goodIndex].m_name, 0x40);

            char textureName[256];
            sprintf(textureName, "GOODS\\GOODS\\%s138.tga", filename);
            m_goods[goodIndex].m_image = LoadCachedImage(textureName, (const char *)&g_goodsTexturePrefix);

            sscanf(idf.FindField(goodIndex, "type"), "%d", &m_goods[goodIndex].m_type);
            sscanf(idf.FindField(goodIndex, "params"), "%d,%d,%d,%d,%d", &m_goods[goodIndex].m_params[0],
                   &m_goods[goodIndex].m_params[1], &m_goods[goodIndex].m_params[2], &m_goods[goodIndex].m_params[3],
                   &m_goods[goodIndex].m_params[4]);
            sscanf(idf.FindField(goodIndex, "weight"), "%d", &m_goods[goodIndex].m_weight);
            ++goodIndex;
        }
        m_goodCount = goodIndex;

        int visible = 0;
        for (int goodSlot = 0; goodSlot < 32; ++goodSlot)
        {
            if (g_player->m_ship.m_goods[goodSlot] > 0)
                m_goodIndexList[visible++] = goodSlot;
        }
        m_goodVisibleCount = visible;
        m_selectedIndex = 0;
        m_selectLockFlag = -1;

        m_scroll = STATUS_CreateScroll("SGoods", "scroll_tovar", m_backgroundSurface, m_wrapper, 0, &m_scrollData,
                                       (int)&CSGoods::Scroll_Tovar, this);
        m_scroll->SetRange(0, 0, m_goodVisibleCount);
        m_scroll->SetPageSize(m_editShipTovars->m_visibleLines);

        STATUS_CreateLabel("SGoods", "s_MaxWeight", -1, &m_labelMaxWeight, 0, 0, 1, 0);
        STATUS_CreateLabel("SGoods", "s_TotalWeight", -1, &m_labelTotalWeight, 0, 0, 1, 0);

        g_path->GetRectWithText("SGoods", "rect_0", (int *)&m_rect0, 0);
        STATUS_ScaleRect(&m_rect0);
        g_path->GetRectWithText("SGoods", "rect_1", (int *)&m_rect1, 0);
        STATUS_ScaleRect(&m_rect1);

        for (int templateIndex = 0; templateIndex < 10; ++templateIndex)
        {
            sprintf(Buffer, "t_%dGoods", templateIndex);
            g_path->ResolveHashString(m_templates[templateIndex], Buffer);
            g_path->GetText(m_templates[templateIndex]);
        }

        RECT pixelRect;
        pixelRect.left = 0;
        pixelRect.right = 1;
        pixelRect.top = 0;
        pixelRect.bottom = 1;
        m_pixelSurface = CreateSurface(&pixelRect);

        unk_149C0 = 0;
        unk_149BC = 0;
        unk_149B8 = 0;
        STATUS_DrawFrame("Common", "vignette_main", m_backgroundSurface);
        m_redrawGoods = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"void CSGoods::Init()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"void CSGoods::Init()");
        throw;
    }
}

#pragma inline_depth()

// 0x10008A80
void CSGoods::Start()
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
            if (g_player->m_ship.m_goods[goodSlot] > 0)
                m_goodIndexList[visible++] = goodSlot;
        }
        m_goodVisibleCount = visible;
        m_selectedIndex = 0;
        m_scroll->SetRange(0, 0, m_goodVisibleCount);
        NewTovarSelect(m_selectedIndex);
        m_redrawGoods = 1;
        m_wrapper->SetModal(0);
        m_wrapper->Reset();
        m_rebuild = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"void CSGoods::Start()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"void CSGoods::Start()");
        throw;
    }
}

// 0x10008BA0
BOOL CSGoods::Realize()
{
    try
    {
        if (m_rebuild)
        {
            BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
            m_wrapper->Reset();
            m_rebuild = 0;
            m_redrawGoods = 1;
            m_redraw = 1;

            STATUS_DrawText(g_uiFont, m_labelMaxWeight.m_fontName, m_labelMaxWeight.m_fontSize, m_canvasSurface,
                            m_labelMaxWeight.m_x, m_labelMaxWeight.m_y, m_labelMaxWeight.m_flags, 1,
                            m_labelMaxWeight.m_color, m_labelMaxWeight.m_text,
                            g_data->m_ships[g_partyShipIndex].m_capacity);

            long weight = CalculateVirtualWeight();
            STATUS_DrawText(g_uiFont, m_labelTotalWeight.m_fontName, m_labelTotalWeight.m_fontSize, m_canvasSurface,
                            m_labelTotalWeight.m_x, m_labelTotalWeight.m_y, m_labelTotalWeight.m_flags, 1,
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
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"BOOL CSGoods::Realize()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"BOOL CSGoods::Realize()");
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
            if (m_goods[idx].m_type != 1)
            {
                total += m_goods[idx].m_weight * g_player->m_ship.m_goods[idx];
            }
            else
            {
                total =
                    (long)((double)g_player->m_ship.m_goods[idx] * (double)m_goods[idx].m_weight * g_cargoWeightScale
                           + (double)total);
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
        char *fontName = m_editShipTovars->m_fontName;
        int fontSize = m_editShipTovars->m_fontSize;
        g_uiFont->MeasureText(fontName, fontSize, 1, "WICKED", &halfWidth, &lineHeight);

        for (int row = m_scroll->m_pos; row < m_scroll->m_pos + m_editShipTovars->m_visibleLines; ++row)
        {
            if (row < m_goodVisibleCount)
            {
                int y = m_editShipTovars->m_rect.top + (row - m_scroll->m_pos) * lineHeight;
                sampleRect.top = row * lineHeight;
                sampleRect.bottom = (row + 1) * lineHeight;
                if (row == m_selectedIndex)
                {
                    RECT selRect;
                    selRect.left = m_editShipTovars->m_rect.left;
                    selRect.right = m_editShipTovars->m_rect.right;
                    selRect.bottom = y + lineHeight;
                    selRect.top = y;
                    BlitImageRect(m_canvasSurface, g_textureTrans, &selRect, 0);
                }

                STATUS_DrawText(g_uiFont, fontName, fontSize, m_canvasSurface, m_xTovarName, y, 0, 1,
                                m_editShipTovars->m_color, m_goods[m_goodIndexList[row]].m_name);

                STATUS_DrawText(g_uiFont, fontName, fontSize + 2, m_canvasSurface, m_xTovarOnBoard, y, 2, 1,
                                m_editShipTovars->m_color, "%d",
                                g_player->m_ship.m_goods[m_goodIndexList[row]]
                                    / ((m_goods[m_goodIndexList[row]].m_type == 1) ? 20 : 1)
                                    * m_goods[m_goodIndexList[row]].m_weight);

                STATUS_DrawText(g_uiFont, fontName, fontSize + 2, m_canvasSurface, m_xTovarPrice, y, 2, 1,
                                m_editShipTovars->m_color, "%d", g_player->m_ship.m_goods[m_goodIndexList[row]]);
            }
        }

        if (m_goodVisibleCount > 0 && m_selectedIndex >= 0)
        {
            RECT iconRect;
            g_path->GetRectEx("SGoods", "rect_tovar", (int *)&iconRect, g_scaleXBase, g_scaleYBase);
            BlitImage(m_canvasSurface, m_goods[m_goodIndexList[m_selectedIndex]].m_image, &iconRect, 0, 0, 0);
        }
        m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"void CSGoods::DrawTovars()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"void CSGoods::DrawTovars()");
        throw;
    }
}

// 0x100090C0
BOOL CSGoods::Execute(DWORD DeltaTime)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        if (g_goodsSelectCounter > 1)
            g_goodsSelectCounter = 0;
        m_wrapper->ProcessEvent(&point, 275, DeltaTime, 0);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"BOOL CSGoods::Execute(DWORD DeltaTime)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"BOOL CSGoods::Execute(DWORD DeltaTime)");
        throw;
    }
}

// 0x10009190
BOOL CSGoods::ProcessMessage(LPBYTE pMData)
{
    if (!pMData)
        return 0;
    MESSAGE_HEAD head;
    memcpy(&head, pMData, sizeof(head));
    if (head.type == 0x17)
        m_rebuild = 1;
    return 1;
}

// 0x100091D0
BOOL CSGoods::ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);

        if (iMsg == WM_KEYDOWN || iMsg == WM_MOUSEWHEEL)
        {
            if (iMsg == WM_MOUSEWHEEL)
            {
                short delta = (short)(wParam >> 16);
                int steps = (int)(delta * g_wheelDeltaScale);
                for (int wheelStep = 0; wheelStep < abs(steps); ++wheelStep)
                    ProcessMessage(WM_KEYDOWN, steps > 0 ? VK_UP : VK_DOWN, 0);
            }

            switch (wParam)
            {
                case VK_ESCAPE:
                    STATUS_SwitchScreen(10);
                    break;
                case VK_RETURN:
                {
                    ((CButton *)m_buttons[BUTTON_OK].m_control)->m_dragStep = 1;
                    ((CButton *)m_buttons[BUTTON_OK].m_control)->Update();
                    break;
                }
                case VK_LEFT:
                {
                    ((CButton *)m_buttons[BUTTON_LEFT].m_control)->m_dragStep = 1;
                    ((CButton *)m_buttons[BUTTON_LEFT].m_control)->Update();
                    break;
                }
                case VK_RIGHT:
                {
                    ((CButton *)m_buttons[BUTTON_RIGHT].m_control)->m_dragStep = 1;
                    ((CButton *)m_buttons[BUTTON_RIGHT].m_control)->Update();
                    break;
                }
                case VK_UP:
                {
                    if (m_selectedIndex > 0)
                    {
                        int oldSelection = m_selectedIndex;
                        m_selectedIndex = oldSelection - 1;
                        int pos = m_scroll->m_pos;
                        if (m_selectedIndex < pos)
                            m_scroll->SetPos(pos - 1);
                        NewTovarSelect(m_selectedIndex);
                        ++g_goodsSelectCounter;
                    }
                    break;
                }
                case VK_DOWN:
                {
                    if (m_selectedIndex < m_goodVisibleCount - 1)
                    {
                        int oldSelection = m_selectedIndex;
                        int next = oldSelection + 1;
                        m_selectedIndex = next;
                        int pos = m_scroll->m_pos;
                        if (next >= pos + m_scroll->m_pageSize)
                            m_scroll->SetPos(pos + 1);
                        NewTovarSelect(m_selectedIndex);
                    }
                    break;
                }
                default:
                    break;
            }
        }

        m_wrapper->ProcessEvent(&point, iMsg, wParam, lParam);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"BOOL CSGoods::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"BOOL CSGoods::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }
}

// ---------------------------------------------------------------------------
// Callbacks
// ---------------------------------------------------------------------------

// 0x10009420 (IDA entry 0x100093f8 is the switch byte table in front of it)
void __fastcall CSGoods::ButtonCallback(CButton *b, char *Temp)
{
    CSGoods *self = (CSGoods *)Temp;
    try
    {
        int clicked = (b->m_result == 1);
        int count = b->m_dragStep;
        b->m_dragStep = 0;
        b->m_result = 0;

        BlitImageAuto(self->m_canvasSurface, self->m_buttons[b->m_id].m_surfaces[b->m_state], b->m_rect.left,
                      b->m_rect.top, 1);

        int step = 1;
        if (GetAsyncKeyState(VK_SHIFT) < 0)
            step = 10;

        if (clicked != 0 || count != 0)
        {
            switch (b->m_id)
            {
                case BUTTON_OK:
                {
                    g_player->m_ship.m_goods[self->m_goodIndexList[self->m_selectedIndex]] -= self->m_pendingAmount;
                    self->m_pendingAmount = 0;
                    self->m_editThrow->SetIntText(0);
                    self->m_rebuild = 1;
                    break;
                }
                case BUTTON_LEFT:
                {
                    int decrease = step * count;
                    self->m_pendingAmount -= decrease;
                    if (self->m_pendingAmount < 0)
                        self->m_pendingAmount = 0;
                    self->m_editThrow->SetIntText(self->m_pendingAmount);
                    break;
                }
                case BUTTON_RIGHT:
                {
                    int increase = step * count;
                    self->m_pendingAmount += increase;
                    int idx = self->m_goodIndexList[self->m_selectedIndex];
                    int amount = g_player->m_ship.m_goods[idx];
                    if (self->m_pendingAmount > amount)
                        self->m_pendingAmount = amount;
                    self->m_editThrow->SetIntText(self->m_pendingAmount);
                    break;
                }
                case BUTTON_EXIT:
                    STATUS_SwitchScreen(10);
                    break;
                case BUTTON_STUFF:
                    STATUS_SwitchScreen(0);
                    break;
                case BUTTON_CHEST:
                    STATUS_SwitchScreen(3);
                    break;
                case BUTTON_SHIP:
                    STATUS_SwitchScreen(2);
                    break;
                case BUTTON_LOGBOOK:
                    STATUS_SwitchScreen(4);
                    break;
                case BUTTON_ITEMUP:
                {
                    for (int upStep = 0; upStep < count; ++upStep)
                        self->ProcessMessage(WM_KEYDOWN, VK_UP, 0);
                    break;
                }
                case BUTTON_ITEMDOWN:
                {
                    for (int downStep = 0; downStep < count; ++downStep)
                        self->ProcessMessage(WM_KEYDOWN, VK_DOWN, 0);
                    break;
                }
            }
        }
        self->m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"void CSGoods::ButtonCallback(CButton *b, char *Temp)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"void CSGoods::ButtonCallback(CButton *b, char *Temp)");
        throw;
    }
}

// 0x100096A0
void __fastcall CSGoods::EditHelpCallback(CEdit *e, char *Temp)
{
    CSGoods *self = (CSGoods *)Temp;
    try
    {
        self->m_redraw = 1;
        BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &e->m_rect, 0, 0, 0);

        int top = e->m_rect.top;
        int yOffset = e->m_rect.bottom - e->m_rect.top;
        int product = e->m_lineHeight * e->m_lineCount;
        yOffset -= product;
        yOffset = (int)((double)yOffset * g_half);
        for (int line = e->m_topLine; line < e->m_topLine + e->m_visibleLines; ++line)
        {
            if (line < e->m_lineCount)
            {
                char text[256];
                strncpy(text, e->m_lines[line].start, e->m_lines[line].count);
                text[e->m_lines[line].count] = 0;
                STATUS_DrawText(g_uiFont, e->m_fontName, e->m_fontSize, self->m_canvasSurface,
                                (int)((double)(e->m_rect.left + e->m_rect.right) * g_half),
                                (line - e->m_topLine) * e->m_lineHeight + yOffset + top, 1, 1, e->m_color, "%s", text);
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"void CSGoods::EditHelpCallback(CEdit *e, char *Temp)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"void CSGoods::EditHelpCallback(CEdit *e, char *Temp)");
        throw;
    }
}

// 0x10009840
void __fastcall CSGoods::Scroll_Tovar(CScroll *s, char *Temp)
{
    CSGoods *self = (CSGoods *)Temp;
    try
    {
        switch (s->m_drawMode)
        {
            case 0:
            {
                RECT rc;
                g_api2d->GetSpriteRect(g_scrollThumbMiddleImage, &rc);
                BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &s->m_rect, 0, 0, 0);

                int thumbSize = s->m_thumbSize;
                if ((thumbSize == 0) & 1)
                    thumbSize++;
                BlitImageAuto(self->m_canvasSurface, g_scrollThumbTopImage, s->m_rect.left + 2, s->m_thumbPos, 1);

                rc.top = s->m_thumbPos + 19;
                for (int part = 0; part < thumbSize - 1; part += 3)
                {
                    BlitImageAuto(self->m_canvasSurface, g_scrollThumbMiddleImage, s->m_rect.left + 2, rc.top + part,
                                  1);
                }
                rc.bottom = rc.top + thumbSize - 1;
                BlitImageAuto(self->m_canvasSurface, g_scrollThumbBottomImage, s->m_rect.left + 2, rc.bottom, 1);
                break;
            }
            case 1:
            {
                for (int buttonIndex = 0; buttonIndex < 2; ++buttonIndex)
                {
                    if (s->m_buttons[buttonIndex])
                    {
                        BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &s->m_buttons[buttonIndex]->m_rect,
                                 0, 0, 0);
                        BlitImageAuto(self->m_canvasSurface,
                                      (&g_scrollButtonImages)[5 * s->m_buttons[buttonIndex]->m_id
                                                              + s->m_buttons[buttonIndex]->m_state],
                                      s->m_buttons[buttonIndex]->m_rect.left, s->m_buttons[buttonIndex]->m_rect.top, 1);
                    }
                }
                break;
            }
        }
        if (s->m_dirty)
            self->m_redrawGoods = 1;
        self->m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"void CSGoods::Scroll_Tovar(CScroll *s, char *Temp)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"void CSGoods::Scroll_Tovar(CScroll *s, char *Temp)");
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
            STATUS_GOODS_ENTRY *good = &m_goods[m_goodIndexList[numtovar]];
            m_redrawGoods = 1;
            m_pendingAmount = 0;
            m_editThrow->SetIntText(0);
            m_editTovarName->SetText(good->m_name);
            m_redraw = 1;
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"void CSGoods::NewTovarSelect(long numtovar)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"void CSGoods::NewTovarSelect(long numtovar)");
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
            STATUS_GOODS_ENTRY *good = &m_goods[m_goodIndexList[m_selectedIndex]];
            if (m_redrawGoods)
            {
                DrawTovars();
                char Buffer[4096];
                sprintf(Buffer, m_templates[good->m_type], good->m_params[0], good->m_params[1], good->m_params[2],
                        good->m_params[3], good->m_params[4]);
                m_editInvChars->SetText(Buffer);
                m_editInvText->SetText(m_goods[m_goodIndexList[m_selectedIndex]].m_description);
                m_redrawGoods = 0;
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"void CSGoods::isDrawTovars()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"void CSGoods::isDrawTovars()");
        throw;
    }
}

// 0x10009C60 (declared after use; prototype is in the class header)
void __fastcall CSGoods::EditShipTovarCallback(CEdit *e, char *Temp)
{
    CSGoods *self = (CSGoods *)Temp;
    try
    {
        if (e->m_result == 100)
        {
            CScroll *scroll = self->m_scroll;
            int line = e->m_clickLine;
            int idx = line + scroll->m_pos;
            if (idx < self->m_goodVisibleCount && idx >= 0 && line < scroll->m_pageSize && self->m_selectedIndex != idx)
            {
                self->NewTovarSelect(idx);
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)"void CSGoods::EditShipTovarCallback(CEdit *e, char *Temp)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)"void CSGoods::EditShipTovarCallback(CEdit *e, char *Temp)");
        throw;
    }
}
