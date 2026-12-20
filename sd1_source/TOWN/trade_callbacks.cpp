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
void __fastcall TwnTradeButtonNotify(TWN_BUTTON *button, TWN_TRADE *trade)
{
    char Buffer[256];
    int clicked = (button->m_24 == 1);
    int dragStep = button->m_dragStep;
    button->m_dragStep = 0;
    button->m_24 = 0;

    TWN_BlitImage(static_cast<int>(trade->m_008),
                  static_cast<int>(reinterpret_cast<UI_BUTTON_STATE *>(button)->surfaces[button->m_20]),
                  button->m_rect.left, button->m_rect.top, 1);

    if (button->m_20 == 1)
    {
        switch (button->m_1C)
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
        trade->m_038 = 1;
        return;
    }

    switch (button->m_1C)
    {
        case 16:
            if (dragStep)
            {
                --trade->m_editDesc->m_topLine;
                trade->m_editDesc->GetCallback();
            }
            break;
        case 17:
            if (dragStep)
            {
                ++trade->m_editDesc->m_topLine;
                trade->m_editDesc->GetCallback();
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
            dword_1001F540 = dword_1001DBE8[trade->m_fleetShipIndex];
            dword_1001C168 = static_cast<dword>(TWN_FindShipIndex(dword_1001F540));
            if (trade->m_fleetShipIndex == 0)
                button->SetActive(0);
            TWN_SwitchScreen(1);
            trade->m_slotNextShip.widget->SetActive(1);
            break;
        case 10:
            ++trade->m_fleetShipIndex;
            dword_1001F540 = dword_1001DBE8[trade->m_fleetShipIndex];
            dword_1001C168 = static_cast<dword>(TWN_FindShipIndex(dword_1001F540));
            TWN_SwitchScreen(1);
            if (trade->m_fleetShipIndex >= static_cast<int>(dword_1001EC7C) - 1)
                button->SetActive(0);
            trade->m_slotPrevShip.widget->SetActive(1);
            break;
        case 1:
            if (trade->m_tradeMode >= 0)
            {
                trade->m_slotBCancel.widget->SetActive(0);
                trade->m_slotBuy.widget->SetActive(1);
                trade->m_slotAll.widget->SetActive(0);
                int row = trade->m_selectedRow;
                int quantity = trade->m_quantity;
                int totalSum = trade->m_totalSum;
                trade->m_tradeMode = -1;
                trade->DrawRowAdjust(row, quantity);
                TradeShip540()->cargo[row] -= quantity;
                *TradeGoldPtr() += totalSum;
                trade->m_totalSum = 0;
                trade->m_unitPrice = 0;
                unsigned short wordQuantity = static_cast<unsigned short>(quantity);
                trade->m_quantity = 0;
                TradeRegion528()->stock[row] = static_cast<unsigned short>(TradeRegion528()->stock[row] + wordQuantity);
                PlayTradeSound(aSell);
                trade->ResetTradeMode(0);
            }
            else
            {
                trade->m_slotBuy.widget->SetActive(0);
                trade->m_slotBCancel.widget->SetActive(1);
                trade->m_slotAll.widget->SetActive(1);
                trade->m_tradeMode = 1;
                trade->ResetTradeMode(1);
            }
            break;
        case 2:
            if (trade->m_tradeMode >= 0)
            {
                trade->m_slotSCancel.widget->SetActive(0);
                trade->m_slotSell.widget->SetActive(1);
                trade->m_slotAll.widget->SetActive(0);
                int row = trade->m_selectedRow;
                int quantity = trade->m_quantity;
                int totalSum = trade->m_totalSum;
                trade->m_tradeMode = -1;
                trade->DrawRowAdjust(row, quantity);
                TradeShip540()->cargo[row] += quantity;
                *TradeGoldPtr() += totalSum;
                trade->m_totalSum = 0;
                trade->m_unitPrice = 0;
                unsigned short wordQuantity = static_cast<unsigned short>(quantity);
                trade->m_quantity = 0;
                TradeRegion528()->stock[row] = static_cast<unsigned short>(TradeRegion528()->stock[row] - wordQuantity);
                PlayTradeSound(aBuy);
                trade->ResetTradeMode(0);
            }
            else
            {
                trade->m_slotSell.widget->SetActive(0);
                trade->m_slotAll.widget->SetActive(1);
                trade->m_slotSCancel.widget->SetActive(1);
                trade->m_tradeMode = 0;
                trade->ResetTradeMode(1);
            }
            break;
        case 3:
            trade->m_slotAll.widget->SetActive(0);
            trade->m_slotSCancel.widget->SetActive(0);
            trade->m_slotSell.widget->SetActive(1);
            trade->m_tradeMode = -1;
            trade->ResetTradeMode(0);
            trade->DrawRowAdjust(trade->m_selectedRow, 0);
            break;
        case 15:
            trade->ChangeQuantity(5000);
            break;
        case 4:
            trade->m_slotAll.widget->SetActive(0);
            trade->m_slotBCancel.widget->SetActive(0);
            trade->m_slotBuy.widget->SetActive(1);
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
    trade->m_038 = 1;
}

// 0x1000D5C0
void __fastcall TwnTradeTextDraw(TWN_TEXTPANEL *panel, TWN_TRADE *trade)
{
    trade->m_038 = 1;
    TWN_BlitScaled(static_cast<int>(trade->m_008), static_cast<int>(trade->m_004), &panel->m_rect, 0, 0, 0);
    if (panel->m_17C == 1234)
    {
        trade->m_slotPrevShip.widget->GetCallback();
        trade->m_slotNextShip.widget->GetCallback();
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
                TWN_DrawText(ArgList, panel->m_fontName, panel->m_fontSize, static_cast<int>(trade->m_008), x, y, 1, 1,
                             panel->m_color, aS_7, Destination);
            }
            ++lineIndex;
        } while (lineIndex < panel->m_topLine + panel->m_visibleLines);
    }
}

// 0x1000D7D0
int __fastcall TwnTradeEditNotify(TWN_TEXTPANEL *panel, TWN_TRADE *trade)
{
    int result = panel->m_24;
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
