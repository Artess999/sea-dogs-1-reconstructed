#include <windows.h>
#include "ui_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "TOWN.h"
#include "trade.h"
#include "trade_internal.h"

// 0x1000CFC0
void __fastcall TwnTradeButtonNotify(CButton *button, TWN_TRADE *trade)
{
    char Buffer[256];
    int clicked = (button->m_result == 1);
    int dragStep = button->m_dragStep;
    button->m_dragStep = 0;
    button->m_result = 0;

    TWN_BlitImage(static_cast<int>(trade->m_screenSurface),
                  static_cast<int>(reinterpret_cast<UI_BUTTON_STATE *>(button)->surfaces[button->m_state]),
                  button->m_rect.left, button->m_rect.top, 1);

    if (button->m_state == 1)
    {
        switch (button->m_id)
        {
            case 2:
            {
                const char *fmt =
                    (trade->m_tradeMode == 0) ? trade->m_slotBuy.head.button.caption2 : trade->m_slotBuy.run;
                sprintf(Buffer, fmt, trade->m_goods[trade->m_selectedRow].name);
            }
            break;
            case 1:
            {
                const char *fmt =
                    (trade->m_tradeMode == 1) ? trade->m_slotSell.head.button.caption2 : trade->m_slotSell.run;
                sprintf(Buffer, fmt, trade->m_goods[trade->m_selectedRow].name);
            }
            break;
        }
    }

    if (!clicked && dragStep == 0)
    {
        trade->m_redraw = 1;
        return;
    }

    switch (button->m_id)
    {
        case 16:
            if (dragStep)
            {
                --trade->m_editDesc->m_topLine;
                trade->m_editDesc->Update();
            }
            break;
        case 17:
            if (dragStep)
            {
                ++trade->m_editDesc->m_topLine;
                trade->m_editDesc->Update();
            }
            break;
        case 11:
        case 13:
            if (trade->m_tradeMode == -1 && dragStep > 0)
            {
                for (int i = 0; i < dragStep; ++i)
                    trade->Input(256, 38, 0);
            }
            break;
        case 12:
        case 14:
            if (trade->m_tradeMode == -1 && dragStep > 0)
            {
                for (int i = 0; i < dragStep; ++i)
                    trade->Input(256, 40, 0);
            }
            break;
        case 9:
            --trade->m_fleetShipIndex;
            g_selectedShip = g_fleetShips[trade->m_fleetShipIndex];
            g_shipIndex = static_cast<dword>(TWN_FindShipIndex(reinterpret_cast<PLAYER *>(g_selectedShip)));
            if (trade->m_fleetShipIndex == 0)
                button->SetEnabled(0);
            TWN_SwitchScreen(1);
            static_cast<CButton *>(trade->m_slotNextShip.widget)->SetEnabled(1);
            break;
        case 10:
            ++trade->m_fleetShipIndex;
            g_selectedShip = g_fleetShips[trade->m_fleetShipIndex];
            g_shipIndex = static_cast<dword>(TWN_FindShipIndex(reinterpret_cast<PLAYER *>(g_selectedShip)));
            TWN_SwitchScreen(1);
            if (trade->m_fleetShipIndex >= static_cast<int>(g_fleetCount) - 1)
                button->SetEnabled(0);
            static_cast<CButton *>(trade->m_slotPrevShip.widget)->SetEnabled(1);
            break;
        case 1:
            if (trade->m_tradeMode < 0)
            {
                static_cast<CButton *>(trade->m_slotBuy.widget)->SetEnabled(0);
                static_cast<CButton *>(trade->m_slotBCancel.widget)->SetEnabled(1);
                static_cast<CButton *>(trade->m_slotAll.widget)->SetEnabled(1);
                trade->m_tradeMode = 1;
                trade->ResetTradeMode(1);
            }
            else
            {
                static_cast<CButton *>(trade->m_slotBCancel.widget)->SetEnabled(0);
                static_cast<CButton *>(trade->m_slotBuy.widget)->SetEnabled(1);
                static_cast<CButton *>(trade->m_slotAll.widget)->SetEnabled(0);
                trade->m_tradeMode = -1;
                trade->DrawRowAdjust(trade->m_selectedRow, trade->m_quantity);
                TradeSelectedShip()->m_ship.m_goods[trade->m_selectedRow] -= trade->m_quantity;
                *TradeGoldPtr() += trade->m_totalSum;
                trade->m_totalSum = 0;
                trade->m_unitPrice = 0;
                TradeRegionStock()->stock[trade->m_selectedRow] += static_cast<unsigned short>(trade->m_quantity);
                trade->m_quantity = 0;
                PlayTradeSound(g_strSell_2);
                trade->ResetTradeMode(0);
            }
            break;
        case 2:
            if (trade->m_tradeMode < 0)
            {
                static_cast<CButton *>(trade->m_slotSell.widget)->SetEnabled(0);
                static_cast<CButton *>(trade->m_slotAll.widget)->SetEnabled(1);
                static_cast<CButton *>(trade->m_slotSCancel.widget)->SetEnabled(1);
                trade->m_tradeMode = 0;
                trade->ResetTradeMode(1);
            }
            else
            {
                static_cast<CButton *>(trade->m_slotSCancel.widget)->SetEnabled(0);
                static_cast<CButton *>(trade->m_slotSell.widget)->SetEnabled(1);
                static_cast<CButton *>(trade->m_slotAll.widget)->SetEnabled(0);
                trade->m_tradeMode = -1;
                trade->DrawRowAdjust(trade->m_selectedRow, trade->m_quantity);
                TradeSelectedShip()->m_ship.m_goods[trade->m_selectedRow] += trade->m_quantity;
                *TradeGoldPtr() += trade->m_totalSum;
                trade->m_totalSum = 0;
                trade->m_unitPrice = 0;
                TradeRegionStock()->stock[trade->m_selectedRow] -= static_cast<unsigned short>(trade->m_quantity);
                trade->m_quantity = 0;
                PlayTradeSound(g_strBuy_3);
                trade->ResetTradeMode(0);
            }
            break;
        case 3:
            static_cast<CButton *>(trade->m_slotAll.widget)->SetEnabled(0);
            static_cast<CButton *>(trade->m_slotSCancel.widget)->SetEnabled(0);
            static_cast<CButton *>(trade->m_slotSell.widget)->SetEnabled(1);
            trade->m_tradeMode = -1;
            trade->ResetTradeMode(0);
            trade->DrawRowAdjust(trade->m_selectedRow, 0);
            break;
        case 15:
            trade->ChangeQuantity(5000);
            break;
        case 4:
            static_cast<CButton *>(trade->m_slotAll.widget)->SetEnabled(0);
            static_cast<CButton *>(trade->m_slotBCancel.widget)->SetEnabled(0);
            static_cast<CButton *>(trade->m_slotBuy.widget)->SetEnabled(1);
            trade->m_tradeMode = -1;
            trade->ResetTradeMode(0);
            trade->DrawRowAdjust(trade->m_selectedRow, 0);
            break;
        case 5:
            trade->ChangeQuantity(-dragStep);
            break;
        case 6:
            trade->ChangeQuantity(dragStep);
            break;
        case 0:
            TWN_SwitchScreen(15);
            break;
        default:
            break;
    }
    trade->m_redraw = 1;
}

// 0x1000D5C0
void __fastcall TwnTradeTextDraw(CEdit *panel, TWN_TRADE *trade)
{
    trade->m_redraw = 1;
    TWN_BlitScaled(static_cast<int>(trade->m_screenSurface), static_cast<int>(trade->m_backgroundSurface),
                   &panel->m_rect, 0, 0, 0);
    if (panel->m_tag == 1234)
    {
        static_cast<CButton *>(trade->m_slotPrevShip.widget)->Update();
        static_cast<CButton *>(trade->m_slotNextShip.widget)->Update();
    }

    int lineCount = panel->m_lineCount;
    int visibleLines = panel->m_visibleLines;
    int rectTop = panel->m_rect.top;
    if (lineCount > visibleLines)
        lineCount = visibleLines;
    int center = static_cast<int>((panel->m_rect.bottom - lineCount * panel->m_lineHeight - rectTop) * 0.5f);
    if (panel->m_topLine < panel->m_topLine + panel->m_visibleLines)
    {
        int lineIndex = panel->m_topLine;
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                TEXT_LINE *line = &panel->m_lines[lineIndex];
                char Destination[256];
                strncpy(Destination, line->start, line->count);
                Destination[line->count] = 0;
                int x = static_cast<int>((panel->m_rect.left + panel->m_rect.right) * 0.5f);
                int y = rectTop + center + panel->m_lineHeight * (lineIndex - panel->m_topLine);
                TWN_DrawText(g_townFont, panel->m_fontName, panel->m_fontSize, static_cast<int>(trade->m_screenSurface),
                             x, y, 1, 1, panel->m_color, g_strFormatStr_19, Destination);
            }
            ++lineIndex;
        } while (lineIndex < panel->m_topLine + panel->m_visibleLines);
    }
}

// 0x1000D7D0
int __fastcall TwnTradeEditNotify(CEdit *panel, TWN_TRADE *trade)
{
    int result = panel->m_result;
    if (result == 100)
    {
        int row = trade->m_scrollEdit->m_scrollPos + panel->m_clickLine;
        result = row;
        if (row < trade->m_goodsCount && row >= 0 && panel->m_clickLine < trade->m_scrollEdit->m_pageSize
            && trade->m_selectedRow != row)
        {
            return trade->SelectGoodsRow(row);
        }
    }
    return result;
}
