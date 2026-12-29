#include <windows.h>
#include "ui_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "TOWN.h"
#include "trade.h"
#include "trade_internal.h"

// 0x1000A720
TWN_TRADE::TWN_TRADE() : UI_WINDOW_BASE()
{
    m_ui2d = 0;
    m_goodsSurface = -1;
}

// 0x1000A770
int TWN_TRADE::Activate()
{
    m_active = 1;
    return 1;
}

// 0x1000A780
TWN_TRADE::~TWN_TRADE()
{
    UI_2D *ui2d = m_ui2d;
    if (ui2d)
    {
        ui2d->~UI_2D();
        operator delete(ui2d);
    }
    if (m_goodsSurface >= 0)
        g_api2d->ReleaseSprite(static_cast<dword>(m_goodsSurface));
}

// 0x1000A7C0
void TWN_TRADE::Create()
{
    char Buffer[256];

    m_ui2d = new UI_2D(g_api, 0);
    m_backgroundSurface = TWN_CreateImage(g_townPath->GetKey("Trade", "background"), g_pathPrefix);

    m_screenRect = *reinterpret_cast<RECT *>(&g_screenLeft);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);

    m_screenSurface = TWN_CreateSurface(&m_screenRect);
    int newSurface = TWN_CreateSurface(&m_screenRect);
    TWN_BlitRect(newSurface, m_backgroundSurface, reinterpret_cast<RECT *>(&g_screenLeft), 0);
    g_api2d->ReleaseSprite(m_backgroundSurface);
    m_backgroundSurface = newSurface;

    TWN_SyncLayoutRect("Common", "vignette_desc", m_backgroundSurface);
    TWN_SyncLayoutRect("Common", "vignette_main", m_backgroundSurface);
    TWN_SyncLayoutRect("Trade", "vignette2", m_backgroundSurface);
    TWN_SyncLayoutRect("Trade", "vignette3", m_backgroundSurface);

    int callback = reinterpret_cast<int>(TwnTradeButtonNotify);
    int owner = reinterpret_cast<int>(this);

    TWN_CreateButton("Trade", "lb_WOnboard", m_backgroundSurface, 7, 0, 15, callback, owner, &m_slotWOnboard, m_ui2d);
    ClearTradeButtonSurfaces(static_cast<CButton *>(m_slotWOnboard.widget));
    TWN_CreateButton("Trade", "lb_WAllowed", m_backgroundSurface, 8, 0, 15, callback, owner, &m_slotWAllowed, m_ui2d);
    ClearTradeButtonSurfaces(static_cast<CButton *>(m_slotWAllowed.widget));
    TWN_CreateButton("Trade", "lb_Exit", m_backgroundSurface, 0, 0, 15, callback, owner, &m_slotExit, m_ui2d);
    TWN_CreateButton("Trade", "lb_Sell", m_backgroundSurface, 1, 0, 15, callback, owner, &m_slotSell, m_ui2d);
    TWN_CreateButton("Trade", "lb_All", m_backgroundSurface, 15, 0, 15, callback, owner, &m_slotAll, m_ui2d);
    TWN_CreateButton("Trade", "lb_Buy", m_backgroundSurface, 2, 0, 15, callback, owner, &m_slotBuy, m_ui2d);
    TWN_CreateButton("Trade", "lb_SCancel", m_backgroundSurface, 3, 0, 15, callback, owner, &m_slotSCancel, m_ui2d);
    TWN_CreateButton("Trade", "lb_BCancel", m_backgroundSurface, 4, 0, 15, callback, owner, &m_slotBCancel, m_ui2d);
    TWN_CreateButton("Trade", "lb_Left", m_backgroundSurface, 5, 0, 31, callback, owner, &m_slotLeft, m_ui2d);
    TWN_CreateButton("Trade", "lb_Right", m_backgroundSurface, 6, 0, 31, callback, owner, &m_slotRight, m_ui2d);
    TWN_CreateButton("Trade", "lb_TovarUp", m_backgroundSurface, 11, 0, 31, callback, owner, &m_slotTovarUp, m_ui2d);
    TWN_CreateButton("Trade", "lb_TovarDown", m_backgroundSurface, 12, 0, 31, callback, owner, &m_slotTovarDown,
                     m_ui2d);
    TWN_CreateButton("Trade", "lb_TovarUp1", m_backgroundSurface, 13, 0, 31, callback, owner, &m_slotTovarUp1, m_ui2d);
    TWN_CreateButton("Trade", "lb_TovarDown1", m_backgroundSurface, 14, 0, 31, callback, owner, &m_slotTovarDown1,
                     m_ui2d);
    TWN_CreateButton("Trade", "lb_PrevShip", -1, 9, 0, 15, callback, owner, &m_slotPrevShip, m_ui2d);
    TWN_CreateButton("Trade", "lb_NextShip", -1, 10, 0, 15, callback, owner, &m_slotNextShip, m_ui2d);
    TWN_CreateButton("Trade", "lb_DescUp", m_backgroundSurface, 16, 0, 31, callback, owner, &m_slotDescUp, m_ui2d);
    TWN_CreateButton("Trade", "lb_DescDown", m_backgroundSurface, 17, 0, 31, callback, owner, &m_slotDescDown, m_ui2d);

    static_cast<CButton *>(m_slotPrevShip.widget)->SetEnabled(0);
    if (g_fleetCount == 1)
        static_cast<CButton *>(m_slotNextShip.widget)->SetEnabled(0);
    static_cast<CButton *>(m_slotSCancel.widget)->SetEnabled(0);
    static_cast<CButton *>(m_slotBCancel.widget)->SetEnabled(0);
    static_cast<CButton *>(m_slotAll.widget)->SetEnabled(0);
    static_cast<CButton *>(m_slotLeft.widget)->SetEnabled(0);
    static_cast<CButton *>(m_slotRight.widget)->SetEnabled(0);

    for (int i = 1; i < 64; ++i)
    {
        sprintf(Buffer, "title%d", i);
        if (!TWN_ParseFormat("Trade", Buffer, m_backgroundSurface, &m_titleSlots[i - 1]))
            break;
    }

    int textCallback = reinterpret_cast<int>(TwnTradeTextDraw);
    m_editTitle = reinterpret_cast<CEdit *>(
        TWN_CreateText("Common", "EditTitle", m_backgroundSurface, 0, textCallback, owner, m_ui2d));
    g_townPath->ReadKey("Trade", "TitleTxt", m_titleTxt);
    m_editHelp = reinterpret_cast<CEdit *>(
        TWN_CreateText("Common", "EditHelp", m_backgroundSurface, 0, textCallback, owner, m_ui2d));
    m_editDesc = reinterpret_cast<CEdit *>(
        TWN_CreateText("Trade", "EditDesc", m_backgroundSurface, 1, textCallback, owner, m_ui2d));
    m_editDesc->SetLineHeight(m_editDesc->m_lineHeight - 2);
    m_editChars = reinterpret_cast<CEdit *>(
        TWN_CreateText("Trade", "EditChars", m_backgroundSurface, 2, textCallback, owner, m_ui2d));
    m_editChars->SetText(g_emptyCharsText);

    TWN_LoadLayoutRect("Trade", "ramka", -1, 0, 0, m_backgroundSurface, 0);
    g_townPath->GetRectKey("Trade", "rect_tovar", reinterpret_cast<int *>(&m_rectTovar), g_uiScaleX, g_uiScaleY);
    TWN_LoadLayoutRect("Trade", "ramka_tavern", -1, 0, 0, m_backgroundSurface, 0);
    TWN_LoadLayoutRect("Trade", "ramka_ship", -1, 0, 0, m_backgroundSurface, 0);

    int editCallback = reinterpret_cast<int>(TwnTradeEditNotify);
    m_editShipTovars = reinterpret_cast<CEdit *>(
        TWN_CreateText("Trade", "EditShipTovars", m_backgroundSurface, 2, editCallback, owner, m_ui2d));
    m_editShopTovars = reinterpret_cast<CEdit *>(
        TWN_CreateText("Trade", "EditShopTovars", m_backgroundSurface, 2, editCallback, owner, m_ui2d));

    sscanf(g_townPath->GetKey("Trade", "p_ShipTovarName"), "%d", &m_pShipTovarName);
    m_pShipTovarName = static_cast<int>(m_pShipTovarName * g_uiScaleX);
    sscanf(g_townPath->GetKey("Trade", "p_ShipPrice"), "%d", &m_pShipPrice);
    m_pShipPrice = static_cast<int>(m_pShipPrice * g_uiScaleX);
    sscanf(g_townPath->GetKey("Trade", "p_ShipOnBoard"), "%d", &m_pShipOnBoard);
    m_pShipOnBoard = static_cast<int>(m_pShipOnBoard * g_uiScaleX);
    sscanf(g_townPath->GetKey("Trade", "p_ShopStore"), "%d", &m_pShopStore);
    m_pShopStore = static_cast<int>(m_pShopStore * g_uiScaleX);
    sscanf(g_townPath->GetKey("Trade", "p_ShopBuyPrice"), "%d", &m_pShopBuyPrice);
    m_pShopBuyPrice = static_cast<int>(m_pShopBuyPrice * g_uiScaleX);
    sscanf(g_townPath->GetKey("Trade", "p_ShopBalance"), "%d", &m_pShopBalance);
    m_pShopBalance = static_cast<int>(m_pShopBalance * g_uiScaleX);

    strcpy(m_moneyFmt, "#t_TradeMoney#");
    g_townPath->ResolveTemplate(m_moneyFmt);

    m_fleetShipIndex = 0;
    m_scrollEdit = reinterpret_cast<CScrollBar *>(
        TWN_CreateTextBox("Trade", "scroll_tovar", reinterpret_cast<void *>(m_backgroundSurface), m_ui2d, 0,
                          &m_editBoxLayout, reinterpret_cast<int>(TWN_NoopCallback), owner));
    m_scrollEdit->SetScrollRange(0, 3, m_goodsCount);
    m_scrollEdit->SetPageSize(m_editShipTovars->m_visibleLines);
    m_goodsSurface = -1;
    m_tradeMode = -1;
    m_selectedRow = m_scrollEdit->m_scrollMin;

    TWN_ParseFormatEx("Trade", "s_Weight", m_backgroundSurface, &m_fmtWeight, 0, 0, 1, 0);
    TWN_ParseFormatEx("Trade", "s_Capacity", m_backgroundSurface, &m_fmtCapacity, 0, 0, 1, 0);
    TWN_ParseFormatEx("Trade", "s_Money", m_backgroundSurface, &m_fmtMoney, 0, 0, 1, 0);
    TWN_ParseFormatEx("Trade", "s_Quant", m_backgroundSurface, &m_fmtQuant, 0, 0, 1, 0);
    TWN_ParseFormatEx("Trade", "s_Sum", m_backgroundSurface, &m_fmtSum, 0, 0, 1, 0);
    TWN_ParseFormatEx("Trade", "s_Cost", m_backgroundSurface, &m_fmtCost, 0, 0, 1, 0);
    TWN_ParseFormatEx("Trade", "s_Quantity", m_backgroundSurface, &m_fmtQuantity, 0, 0, 1, 0);

    m_editShipName = reinterpret_cast<CEdit *>(
        TWN_CreateText("Trade", "EditShipName", m_backgroundSurface, 1234, textCallback, owner, m_ui2d));
    m_editShopName = reinterpret_cast<CEdit *>(
        TWN_CreateText("Trade", "EditShopName", m_backgroundSurface, 0, textCallback, owner, m_ui2d));

    g_townPath->GetRectKey("Trade", "rect_0", reinterpret_cast<int *>(&m_rect0), g_uiScaleX, g_uiScaleY);
    g_townPath->GetRectKey("Trade", "rect_1", reinterpret_cast<int *>(&m_rect1), g_uiScaleX, g_uiScaleY);
    g_townPath->GetRectKey("Trade", "rect_2", reinterpret_cast<int *>(&m_rect2), g_uiScaleX, g_uiScaleY);

    for (int t = 0; t < 10; ++t)
    {
        sprintf(Buffer, "t_%d", t);
        g_townPath->GetKey("Trade", Buffer, m_tradeText[t]);
    }

    RECT pixelRect;
    pixelRect.left = 0;
    pixelRect.right = 1;
    pixelRect.top = 0;
    pixelRect.bottom = 1;
    m_pixelSurface = TWN_CreateSurface(&pixelRect);

    m_totalSum = 0;
    m_quantity = 0;
    m_unitPrice = 0;
    strcpy(m_exportLabel, "#TradeExporting#");
    g_townPath->ResolveTemplate(m_exportLabel);
    strcpy(m_importLabel, "#TradeImporting#");
    g_townPath->ResolveTemplate(m_importLabel);
}

// 0x1000B2E0
void TWN_TRADE::GenerateGoods(int elapsedDays, int lastYear, int lastMonth, int lastDay)
{
    IDF goodsIdf;
    IDF islandsIdf;
    char Buffer[512];
    char goodName[512];
    char ImageName[512];
    char bangList[64][64];
    char minusList[64][64];
    char plusList[64][64];

    int islandIndex = g_worldData->FindIsland(TradePlayerShip()->m_profile.m_location.m_name);
    g_regionFlags = 0;
    int minusCount = 0;
    int plusCount = 0;
    int bangCount = 0;

    sprintf(Buffer, "RESOURCE\\IMAGES\\GOODS\\ISLANDS\\%s.gst", TradePlayerShip()->m_profile.m_location.m_name);
    FILE *fp = fopen(Buffer, "r");
    if (fp)
    {
        char *bangPtr = bangList[0];
        char *minusPtr = minusList[0];
        char *plusPtr = plusList[0];
        while (1)
        {
            if (feof(fp))
                break;
            fgets(Buffer, 64, fp);
            while (strlen(Buffer) && static_cast<signed char>(Buffer[strlen(Buffer) - 1]) < 32)
            {
                Buffer[strlen(Buffer) - 1] = 0;
            }
            if (strlen(Buffer))
            {
                if (Buffer[0] == '+')
                {
                    strcpy(plusPtr, Buffer + 1);
                    ++plusCount;
                    plusPtr += 64;
                }
                else if (Buffer[0] == '-')
                {
                    strcpy(minusPtr, Buffer + 1);
                    ++minusCount;
                    minusPtr += 64;
                }
                else if (Buffer[0] == '!')
                {
                    strcpy(bangPtr, Buffer + 1);
                    ++bangCount;
                    bangPtr += 64;
                }
            }
        }
    }

    if (goodsIdf.Open("RESOURCE\\WORLDS\\goods.idf"))
    {
        m_goodsCount = 0;
        int goodIndex = 0;
        while (goodIndex < 32)
        {
            const char *name = goodsIdf.FindField(goodIndex, "name");
            if (!name)
                break;
            strcpy(goodName, name);
            const char *filename = goodsIdf.FindField(goodIndex, "filename");
            sprintf(Buffer, "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.txt", TradeGameLanguage(), filename);
            sprintf(ImageName, "GOODS\\GOODS\\%s64.tga", filename);

            int goodClass;
            sscanf(goodsIdf.FindField(goodIndex, "class"), "%d", &goodClass);
            sscanf(goodsIdf.FindField(goodIndex, "type"), "%d", &m_goods[goodIndex].m_type);
            sscanf(goodsIdf.FindField(goodIndex, "params"), "%d,%d,%d,%d,%d", &m_goods[goodIndex].m_params[0],
                   &m_goods[goodIndex].m_params[1], &m_goods[goodIndex].m_params[2], &m_goods[goodIndex].m_params[3],
                   &m_goods[goodIndex].m_params[4]);
            sscanf(goodsIdf.FindField(goodIndex, "weight"), "%d", &m_goods[goodIndex].m_weight);

            int foundPlus = 0;
            int foundMinus = 0;
            int foundBang = 0;
            int j;
            for (j = 0; j < plusCount; ++j)
            {
                if (!_strcmpi(goodName, plusList[j]))
                {
                    foundPlus = 1;
                    break;
                }
            }
            for (j = 0; j < minusCount; ++j)
            {
                if (!_strcmpi(goodName, minusList[j]))
                {
                    foundMinus = 1;
                    break;
                }
            }
            for (j = 0; j < bangCount; ++j)
            {
                if (!_strcmpi(goodName, bangList[j]))
                {
                    foundBang = 1;
                    break;
                }
            }

            TWN_ReadFile(Buffer, m_goods[goodIndex].m_description, 0x200);
            sprintf(Buffer, "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.nme", TradeGameLanguage(), filename);
            TWN_ReadFile(Buffer, m_goods[goodIndex].m_name, 0x40);

            int price;
            sscanf(goodsIdf.FindField(goodIndex, "price"), "%d", &price);
            if (islandIndex >= 0)
            {
                price = static_cast<int>((static_cast<float>(g_worldData->m_islands[islandIndex].m_type[2]) * 0.01f)
                                         * price);
            }

            int baseQuantity = 0;
            float priceFactor;
            if (foundPlus)
            {
                baseQuantity = rand() % 250 + 300;
                priceFactor = static_cast<float>(static_cast<float>(price)
                                                 / (static_cast<float>(rand() % 17) * 0.028571429f + 1.3f));
            }
            if (foundMinus)
            {
                baseQuantity = rand() % 50 + 80;
                priceFactor = static_cast<float>((static_cast<float>(rand() % 35) * 0.028571429f + 2.0f) * price);
            }
            if (!foundPlus && !foundMinus)
            {
                baseQuantity = rand() % 50 + 100;
                if (foundBang)
                    baseQuantity = 0;
                priceFactor = static_cast<float>((static_cast<float>(rand() % 28 - 14) * 0.028571429f + 1.0f) * price);
            }

            int day = lastDay;
            int month = lastMonth;
            int quantity = baseQuantity;
            if (m_goods[goodIndex].m_type == 1)
                quantity = 30 * baseQuantity;
            if (m_goods[goodIndex].m_type == 3)
                quantity = 5 * baseQuantity;
            int baseStock = quantity / m_goods[goodIndex].m_weight;

            TWN_TRADE_REGION_VIEW *region = TradeRegionStock();
            m_goods[goodIndex].m_buyPrice = region->stockA[goodIndex];
            m_goods[goodIndex].m_sellPrice = region->stockB[goodIndex];

            if (elapsedDays > 0)
            {
                for (int i = elapsedDays; i; --i)
                {
                    if (day == 1 || day == 15 || !TradeRegionStock()->stockA[goodIndex])
                    {
                        m_goods[goodIndex].m_buyPrice = static_cast<int>(priceFactor);
                        m_goods[goodIndex].m_sellPrice =
                            static_cast<int>(static_cast<float>(m_goods[goodIndex].m_buyPrice)
                                             / (static_cast<float>(rand() % 10) * 0.04f + 1.4f));
                        signed char buyByte = static_cast<signed char>(m_goods[goodIndex].m_buyPrice);
                        signed char sellByte = static_cast<signed char>(m_goods[goodIndex].m_sellPrice);
                        TradeRegionStock()->stockB[goodIndex] = sellByte;
                        TradeRegionStock()->stockA[goodIndex] = buyByte;
                    }
                    ++day;
                    if (day > 31)
                    {
                        day = 1;
                        if (++month > 12)
                            month = 1;
                    }
                    if ((goodClass & static_cast<int>(g_regionFlags)) != 0)
                    {
                        if (day != 10 && day != 26)
                            continue;
                    }
                    else
                    {
                        if (day != 1 && day != 16)
                            continue;
                    }
                    TradeRegionStock()->stock[goodIndex] = static_cast<unsigned short>(
                        TradeRegionStock()->stock[goodIndex] + static_cast<unsigned short>(baseStock));
                }
            }

            unsigned short *stockPtr = &TradeRegionStock()->stock[goodIndex];
            if (*stockPtr > baseStock)
            {
                *stockPtr = static_cast<unsigned short>(baseStock - rand() % (baseStock / 3 + 1));
            }

            int buy = m_goods[goodIndex].m_buyPrice;
            float priceDelta = static_cast<float>(static_cast<int>(g_priceModifier + g_tradeSkillBonus));
            m_goods[goodIndex].m_buyPrice =
                static_cast<int>(static_cast<float>(buy) - static_cast<float>(price - buy) * priceDelta * 0.01f);
            m_goods[goodIndex].m_sellPrice = static_cast<int>(
                static_cast<float>(m_goods[goodIndex].m_buyPrice - m_goods[goodIndex].m_sellPrice) * priceDelta * 0.01f
                + static_cast<float>(m_goods[goodIndex].m_sellPrice));

            if (m_goods[goodIndex].m_buyPrice < 1)
                m_goods[goodIndex].m_buyPrice = 1;
            if (m_goods[goodIndex].m_sellPrice <= 1)
                m_goods[goodIndex].m_sellPrice = 1;
            if (m_goods[goodIndex].m_sellPrice > m_goods[goodIndex].m_buyPrice)
                m_goods[goodIndex].m_sellPrice = m_goods[goodIndex].m_buyPrice;
            if (m_goods[goodIndex].m_buyPrice == m_goods[goodIndex].m_sellPrice)
                m_goods[goodIndex].m_sellPrice -= rand() % 2;
            if (m_goods[goodIndex].m_sellPrice <= 1)
                m_goods[goodIndex].m_sellPrice = 1;

            m_goods[goodIndex].m_state = 0;
            if (foundPlus)
                m_goods[goodIndex].m_state = 1;
            if (foundMinus)
                m_goods[goodIndex].m_state = 2;
            m_goods[goodIndex].m_image = TWN_LoadImage(ImageName, g_emptyGoodsPrefix);

            ++goodIndex;
        }
        goodsIdf.Close();
        m_goodsCount = goodIndex;
        m_goodsCount2 = goodIndex;
    }
}
// 0x1000BB60
void TWN_TRADE::Show()
{
    IDF idf;
    char Source[256];
    char Buffer[256];
    char nameText[256];

    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    BuildGoodsOverlay();
    TWN_BlitImage(m_screenSurface, m_backgroundSurface, 0, 0, 0);
    g_selectedShip = g_fleetShips[m_fleetShipIndex];
    g_shipIndex = TWN_FindShipIndex(reinterpret_cast<PLAYER *>(g_selectedShip));
    if (!m_fleetShipIndex)
        static_cast<CButton *>(m_slotPrevShip.widget)->SetEnabled(0);
    static_cast<CButton *>(m_slotNextShip.widget)->SetEnabled(m_fleetShipIndex < static_cast<int>(g_fleetCount) - 1);
    m_editTitle->SetText(g_emptyTitleText);
    m_editShipName->SetText(g_emptyShipNameText);
    m_editShopName->SetText(g_emptyShopNameText);

    if (idf.Open("RESOURCE\\WORLDS\\islands_x.idf"))
    {
        if (strlen(TradePlayerShip()->m_profile.m_location.m_name))
        {
            int index = idf.FindRecord("name", TradePlayerShip()->m_profile.m_location.m_name);
            if (index >= 0)
            {
                strcpy(Source, idf.FindField(index, "type"));
                const char *name = idf.FindField(index, "name");
                sprintf(Buffer, "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.nme", TradeGameLanguage(), name);
                TWN_ReadFile(Buffer, nameText, 0x100);
                sprintf(Source, m_titleTxt, nameText);
                m_editTitle->SetText(Source);
            }
        }
        idf.Close();
    }

    sprintf(Source, "%s", TradeSelectedShip()->m_ship.m_shipName);
    m_editShipName->SetText(Source);
    SelectGoodsRow(m_selectedRow);
    m_ui2d->SetModal(0);
    m_ui2d->Reset();
    m_refresh = 1;
}

// 0x1000BDB0
int TWN_TRADE::Update()
{
    if (m_refresh)
    {
        TWN_BlitImage(m_screenSurface, m_backgroundSurface, 0, 0, 0);
        DrawGoodsRows();
        DrawTradeInfo();
        m_ui2d->Reset();
        m_refresh = 0;
        m_redraw = 1;
    }
    if (m_redraw)
    {
        TWN_Blit(m_screenSurface, m_offsetX, m_offsetY, 0);
    }
    m_redraw = 0;
    return 1;
}

// 0x1000BE20
void TWN_TRADE::BuildGoodsOverlay()
{
    RECT rect = {0, 0, 0, 0};
    int width;
    int height;
    char *faceName = m_editShipTovars->m_fontName;
    int fontSize = m_editShipTovars->m_fontSize;

    g_townFont->m_hasAvg = 1;
    g_townFont->m_avgR = 160;
    g_townFont->m_avgG = 129;
    g_townFont->m_avgB = 95;

    g_townFont->MeasureText(faceName, fontSize, 1, "WICKED", &width, &height);
    rect.right = static_cast<int>(g_uiScaleX * 800.0f);
    rect.bottom = height * (m_goodsCount + 1);

    if (m_goodsSurface >= 0)
        g_api2d->ReleaseSprite(static_cast<dword>(m_goodsSurface));
    m_goodsSurface = static_cast<int>(g_api2d->CreateSprite(&rect));

    for (int i = 0; i < m_goodsCount; ++i)
    {
        int y = height * i;
        TWN_DrawText(g_townFont, faceName, fontSize + 2, m_goodsSurface, m_pShipPrice, y, 2, 1,
                     m_editShipTovars->m_color, "%d", m_goods[i].m_sellPrice);
        TWN_DrawText(g_townFont, faceName, fontSize + 2, m_goodsSurface, m_pShipOnBoard, y, 2, 1,
                     m_editShipTovars->m_color, "%d", TradeSelectedShip()->m_ship.m_goods[i]);
        TWN_DrawText(g_townFont, faceName, fontSize + 2, m_goodsSurface, m_pShopStore, y, 2, 1,
                     m_editShipTovars->m_color, "%d", static_cast<int>(TradeRegionStock()->stock[i]));
        TWN_DrawText(g_townFont, faceName, fontSize + 2, m_goodsSurface, m_pShopBuyPrice, y, 2, 1,
                     m_editShipTovars->m_color, "%d", m_goods[i].m_buyPrice);
    }

    m_editDesc->SetText(m_goods[m_selectedRow].m_description);
    g_townFont->m_hasAvg = 0;
}

// 0x1000C070
void TWN_TRADE::DrawRowAdjust(int row, int delta)
{
    g_townFont->m_hasAvg = 1;
    g_townFont->m_avgR = 160;
    g_townFont->m_avgG = 129;
    g_townFont->m_avgB = 95;
    if (m_unitPrice < 0)
        delta = -delta;

    int fontSize = m_editShipTovars->m_fontSize;
    char *faceName = m_editShipTovars->m_fontName;
    int width;
    int height;
    g_townFont->MeasureText(faceName, fontSize, 1, "012345", &width, &height);

    RECT sourceRect;
    g_api2d->GetSpriteRect(static_cast<dword>(m_pixelSurface), &sourceRect);

    RECT sizeRect = {0, 0, width, height};
    RECT rc = sizeRect;
    OffsetRect(&rc, m_pShipOnBoard - width, row * height);
    g_api2d->DrawSpriteBlend(0, static_cast<dword>(m_goodsSurface), static_cast<dword>(m_pixelSurface), &rc,
                             &sourceRect, 0);
    rc = sizeRect;
    OffsetRect(&rc, m_pShopStore - width, row * height);
    g_api2d->DrawSpriteBlend(0, static_cast<dword>(m_goodsSurface), static_cast<dword>(m_pixelSurface), &rc,
                             &sourceRect, 0);

    TWN_DrawText(g_townFont, faceName, fontSize + 2, m_goodsSurface, m_pShipOnBoard, row * height, 2, 1,
                 m_editShipTovars->m_color, "%d", TradeSelectedShip()->m_ship.m_goods[row] - delta);
    TWN_DrawText(g_townFont, faceName, fontSize + 2, m_goodsSurface, m_pShopStore, row * height, 2, 1,
                 m_editShipTovars->m_color, "%d", static_cast<int>(TradeRegionStock()->stock[row]) + delta);
    g_townFont->m_hasAvg = 0;
}

// 0x1000C270
int TWN_TRADE::CalcShipWeight()
{
    int total = 0;
    int sign = 1;
    if (m_tradeMode == 1)
        sign = -1;
    int count = m_goodsCount2;
    if (count > 0)
    {
        GAME_GOODS *goods = m_goods;
        for (int i = 0; i < count; ++i)
        {
            if (goods[i].m_type != 1)
                total = goods[i].m_weight * TradeSelectedShip()->m_ship.m_goods[i] + total;
            else
                total = static_cast<int>(
                    static_cast<float>(goods[i].m_weight) * TradeSelectedShip()->m_ship.m_goods[i] * 0.05f + total);
        }
    }
    if (m_goods[m_selectedRow].m_type != 1)
        total = m_quantity * m_goods[m_selectedRow].m_weight * sign + total;
    else
        total =
            static_cast<int>(static_cast<float>(m_quantity) * m_goods[m_selectedRow].m_weight * sign * 0.05f + total);
    return total;
}

// 0x1000C350
void TWN_TRADE::DrawGoodsRows()
{
    char *faceName = m_editShipTovars->m_fontName;
    int fontSize = m_editShipTovars->m_fontSize;
    RECT imageRect;
    g_api2d->GetSpriteRect(static_cast<dword>(m_goodsSurface), &imageRect);

    int lineHeight = m_editShipTovars->m_lineHeight;
    for (int row = m_scrollEdit->m_scrollPos; row < m_scrollEdit->m_scrollPos + m_editShipTovars->m_visibleLines; ++row)
    {
        if (row < m_goodsCount)
        {
            int y = m_editShipTovars->m_rect.top + lineHeight * (row - m_scrollEdit->m_scrollPos);
            imageRect.top = lineHeight * row;
            imageRect.bottom = imageRect.top + lineHeight;
            if (row == m_selectedRow)
            {
                RECT highlight;
                highlight.left = m_editShipTovars->m_rect.left;
                highlight.right = m_editShipTovars->m_rect.right;
                highlight.bottom = y + lineHeight;
                highlight.top = y;
                TWN_BlitRect(m_screenSurface, static_cast<int>(g_transparentOverlay), &highlight, 0);
                highlight.left = m_editShopTovars->m_rect.left;
                highlight.right = m_editShopTovars->m_rect.right;
                highlight.bottom = y + lineHeight;
                highlight.top = y;
                TWN_BlitRect(m_screenSurface, static_cast<int>(g_transparentOverlay), &highlight, 0);
            }
            TWN_BlitImageRect(m_screenSurface, m_goodsSurface, &imageRect, 0, y, 1);
            COLORREF color = !TradeSelectedShip()->m_ship.m_goods[row]
                                 ? reinterpret_cast<UI_TEXT_PANEL_STATE *>(m_editShipTovars)->shadowColor
                                 : m_editShipTovars->m_color;
            TWN_DrawText(g_townFont, faceName, fontSize, m_screenSurface, m_pShipTovarName, y, 0, 1, color,
                         m_goods[row].m_name);
            if (m_goods[row].m_state)
            {
                const char *label = (m_goods[row].m_state == 1) ? m_exportLabel : m_importLabel;
                TWN_DrawText(g_townFont, faceName, fontSize, m_screenSurface, m_pShopBalance, y, 2, 1,
                             m_editShipTovars->m_color, "%s", label);
            }
        }
    }
    if (m_goodsCount2 > 0)
    {
        TWN_BlitRectOffset(m_screenSurface, m_goods[m_selectedRow].m_image, &m_rectTovar, 0, 0, 0);
    }
    m_redraw = 1;
}

// 0x1000C5B0
void TWN_TRADE::DrawTradeInfo()
{
    TWN_BlitScaled(m_screenSurface, m_backgroundSurface, &m_rect0, 0, 0, 0);
    TWN_BlitScaled(m_screenSurface, m_backgroundSurface, &m_rect1, 0, 0, 0);
    TWN_BlitScaled(m_screenSurface, m_backgroundSurface, &m_rect2, 0, 0, 0);

    char Buffer[256];
    sprintf(Buffer, m_moneyFmt, *TradeGoldPtr());
    m_editHelp->SetText(Buffer);

    int weight = CalcShipWeight();
    TWN_DrawText(g_townFont, m_fmtWeight.fontName, m_fmtWeight.fontSize, m_screenSurface, m_fmtWeight.x, m_fmtWeight.y,
                 m_fmtWeight.flags, 1, m_fmtWeight.color, "%d", weight);
    TWN_DrawText(g_townFont, m_fmtCapacity.fontName, m_fmtCapacity.fontSize, m_screenSurface, m_fmtCapacity.x,
                 m_fmtCapacity.y, m_fmtCapacity.flags, 1, m_fmtCapacity.color, "%d",
                 g_worldData->m_ships[g_shipIndex].m_capacity);
    TWN_DrawText(g_townFont, m_fmtSum.fontName, m_fmtSum.fontSize, m_screenSurface, m_fmtSum.x, m_fmtSum.y,
                 m_fmtSum.flags, 1, m_fmtSum.color, m_fmtSum.text, abs(m_totalSum));
    TWN_DrawText(g_townFont, m_fmtQuant.fontName, m_fmtQuant.fontSize, m_screenSurface, m_fmtQuant.x, m_fmtQuant.y,
                 m_fmtQuant.flags, 1, m_fmtQuant.color, m_fmtQuant.text, m_quantity);
    TWN_DrawText(g_townFont, m_fmtCost.fontName, m_fmtCost.fontSize, m_screenSurface, m_fmtCost.x, m_fmtCost.y,
                 m_fmtCost.flags, 1, m_fmtCost.color, m_fmtCost.text, abs(m_unitPrice));

    if (m_tradeMode >= 0)
    {
        static_cast<CButton *>(m_slotLeft.widget)->Update();
        static_cast<CButton *>(m_slotRight.widget)->Update();
    }
}

// 0x1000C7F0
int TWN_TRADE::MouseMove(int delta)
{
    POINT pt;
    TWN_GetCursor(&pt);

    static_cast<CButton *>(m_slotDescUp.widget)->SetEnabledState(m_editDesc->m_topLine > 0);
    static_cast<CButton *>(m_slotDescDown.widget)
        ->SetEnabledState(m_editDesc->m_topLine + m_editDesc->m_visibleLines < m_editDesc->m_lineCount);

    int sellEnabled = 1;
    if (m_fleetShipIndex)
        sellEnabled = 0;
    if (m_fleetShipIndex && g_selectedShip && !TradeSelectedShip()->m_slot)
        sellEnabled = 1;
    if (m_selectedRow < 0 || !TradeSelectedShip()->m_ship.m_goods[m_selectedRow])
        sellEnabled = 0;
    static_cast<CButton *>(m_slotSell.widget)->SetEnabledState(sellEnabled);

    int buyEnabled = 1;
    if (m_selectedRow < 0 || !TradeRegionStock()->stock[m_selectedRow])
        buyEnabled = 0;
    static_cast<CButton *>(m_slotBuy.widget)->SetEnabledState(buyEnabled);

    int upEnabled = 1;
    if (m_selectedRow == m_scrollEdit->m_scrollMin)
        upEnabled = 0;
    static_cast<CButton *>(m_slotTovarUp.widget)->SetEnabledState(upEnabled);
    static_cast<CButton *>(m_slotTovarUp1.widget)->SetEnabledState(upEnabled);

    int downEnabled = 1;
    if (m_selectedRow == m_scrollEdit->m_scrollMax - 1)
        downEnabled = 0;
    static_cast<CButton *>(m_slotTovarDown.widget)->SetEnabledState(downEnabled);
    static_cast<CButton *>(m_slotTovarDown1.widget)->SetEnabledState(downEnabled);

    m_ui2d->ProcessEvent(&pt, 275, delta, 0);
    return 1;
}

// 0x1000C960
BOOL TWN_TRADE::OnNotify(void *message)
{
    if (!message)
        return 0;
    MESSAGE_HEAD msg = reinterpret_cast<MESSAGE *>(message)->head;
    if (msg.type == 23)
        m_fleetShipIndex = 0;
    return 1;
}

// 0x1000C9B0
int TWN_TRADE::Input(int event, int wParam, int lParam)
{
    POINT pt;
    TWN_GetCursor(&pt);

    switch (event)
    {
        case WM_KEYDOWN:
            switch (wParam)
            {
                case 'A':
                    if (m_tradeMode != -1)
                    {
                        static_cast<CButton *>(m_slotAll.widget)->m_result = 1;
                        static_cast<CButton *>(m_slotAll.widget)->Update();
                    }
                    break;
                case 'S':
                    if (m_tradeMode == -1 || m_tradeMode == 1)
                    {
                        static_cast<CButton *>(m_slotSell.widget)->m_result = 1;
                        static_cast<CButton *>(m_slotSell.widget)->Update();
                    }
                    break;
                case 'B':
                    if (m_tradeMode == -1 || m_tradeMode == 0)
                    {
                        static_cast<CButton *>(m_slotBuy.widget)->m_result = 1;
                        static_cast<CButton *>(m_slotBuy.widget)->Update();
                    }
                    break;
                case VK_ESCAPE:
                    if (m_tradeMode == -1)
                        TWN_SwitchScreen(15);
                    if (m_tradeMode == 1)
                    {
                        static_cast<CButton *>(m_slotBCancel.widget)->m_result = 1;
                        static_cast<CButton *>(m_slotBCancel.widget)->Update();
                    }
                    if (m_tradeMode == 0)
                    {
                        static_cast<CButton *>(m_slotSCancel.widget)->m_result = 1;
                        static_cast<CButton *>(m_slotSCancel.widget)->Update();
                    }
                    break;
                case VK_RETURN:
                    if (m_tradeMode == 1)
                    {
                        static_cast<CButton *>(m_slotSell.widget)->m_result = 1;
                        static_cast<CButton *>(m_slotSell.widget)->Update();
                    }
                    if (m_tradeMode == 0)
                    {
                        static_cast<CButton *>(m_slotBuy.widget)->m_result = 1;
                        static_cast<CButton *>(m_slotBuy.widget)->Update();
                    }
                    break;
                case VK_LEFT:
                    if (m_tradeMode != -1)
                        ChangeQuantity(-1);
                    break;
                case VK_RIGHT:
                    if (m_tradeMode != -1)
                        ChangeQuantity(1);
                    break;
                case VK_UP:
                {
                    if (m_tradeMode != -1)
                        break;
                    if (m_selectedRow <= m_scrollEdit->m_scrollMin)
                        break;
                    int scrollPos = m_scrollEdit->m_scrollPos;
                    --m_selectedRow;
                    if (m_selectedRow < scrollPos)
                        m_scrollEdit->SetScrollPos(scrollPos - 1);
                    SelectGoodsRow(m_selectedRow);
                    break;
                }
                case VK_DOWN:
                {
                    if (m_tradeMode != -1)
                        break;
                    if (m_selectedRow >= m_goodsCount - 1)
                        break;
                    int scrollPos = m_scrollEdit->m_scrollPos;
                    ++m_selectedRow;
                    if (m_selectedRow >= scrollPos + m_scrollEdit->m_pageSize)
                        m_scrollEdit->SetScrollPos(scrollPos + 1);
                    SelectGoodsRow(m_selectedRow);
                    break;
                }
                default:
                    break;
            }
            break;
        case WM_MOUSEWHEEL:
        {
            int wheel = static_cast<int>(static_cast<short>(static_cast<unsigned int>(wParam) >> 16) * 0.0083333338f);
            if (m_tradeMode == -1)
            {
                if (abs(wheel) > 0)
                {
                    int direction = (wheel > 0) ? 38 : 40;
                    int steps = abs(wheel);
                    do
                    {
                        Input(256, direction, 0);
                        --steps;
                    } while (steps);
                }
            }
            else
            {
                ChangeQuantity(10 * wheel);
            }
        }
        break;
        default:
            break;
    }

    m_ui2d->ProcessEvent(&pt, event, wParam, lParam);
    return 1;
}

// 0x1000CCB0
void TWN_TRADE::ResetTradeMode(int active)
{
    static_cast<CButton *>(m_slotLeft.widget)->SetEnabled(active);
    static_cast<CButton *>(m_slotRight.widget)->SetEnabled(active);

    m_totalSum = 0;
    m_quantity = 0;
    if (m_tradeMode == 1)
        m_unitPrice = m_goods[m_selectedRow].m_sellPrice;
    if (m_tradeMode == 0)
        m_unitPrice = -m_goods[m_selectedRow].m_buyPrice;

    strcpy(static_cast<CButton *>(m_slotSell.widget)->m_title, (m_tradeMode == 1) ? "money" : "click");
    strcpy(static_cast<CButton *>(m_slotBuy.widget)->m_title, (m_tradeMode == 0) ? "money" : "click");
    m_refresh = 1;
}

// 0x1000CDB0
void TWN_TRADE::ChangeQuantity(int delta)
{
    int scaled = (GetAsyncKeyState(VK_SHIFT) < 0) ? 10 * delta : delta;
    int step = (m_goods[m_selectedRow].m_type == 1) ? 20 * scaled : scaled;
    m_quantity += step;
    if (m_quantity < 0)
        m_quantity = 0;

    if (m_tradeMode == 1)
    {
        int available = TradeSelectedShip()->m_ship.m_goods[m_selectedRow];
        if (m_quantity > available)
            m_quantity = available;
    }
    if (m_tradeMode == 0)
    {
        int available = static_cast<int>(TradeRegionStock()->stock[m_selectedRow]);
        if (m_quantity > available)
            m_quantity = available;

        int weight = CalcShipWeight();
        while (m_quantity > 0)
        {
            if (weight <= g_worldData->m_ships[g_shipIndex].m_capacity)
                break;
            m_quantity -= (m_goods[m_selectedRow].m_type == 1) ? 20 : 1;
            weight = CalcShipWeight();
        }

        float qtyFactor = static_cast<float>(m_quantity);
        if (m_goods[m_selectedRow].m_type == 1)
            qtyFactor *= 0.05f;
        int total = static_cast<int>(m_unitPrice * qtyFactor);
        m_totalSum = total;

        int gold = *TradeGoldPtr();
        while (gold + total <= 0 && m_quantity > 0)
        {
            m_quantity -= (m_goods[m_selectedRow].m_type == 1) ? 20 : 1;
            qtyFactor = (m_goods[m_selectedRow].m_type == 1) ? static_cast<float>(m_quantity) * 0.05f
                                                             : static_cast<float>(m_quantity);
            m_totalSum = static_cast<int>(m_unitPrice * qtyFactor);
            total = m_totalSum;
        }
    }

    if (m_quantity < 0)
        m_quantity = 0;
    float finalFactor = static_cast<float>(m_quantity);
    if (m_goods[m_selectedRow].m_type == 1)
        finalFactor *= 0.05f;
    m_totalSum = static_cast<int>(m_unitPrice * finalFactor);
    DrawTradeInfo();
    m_refresh = 1;
}

// 0x1000D720
int TWN_TRADE::SelectGoodsRow(int row)
{
    if (m_tradeMode >= 0)
        return m_tradeMode;
    m_selectedRow = row;
    m_refresh = 1;
    m_editDesc->SetText(m_goods[row].m_description);
    char Buffer[256];
    sprintf(Buffer, m_tradeText[m_goods[row].m_type], m_goods[row].m_params[0], m_goods[row].m_params[1],
            m_goods[row].m_params[2], m_goods[row].m_params[3], m_goods[row].m_params[4]);
    m_editChars->SetText(Buffer);
    m_redraw = 1;
}
