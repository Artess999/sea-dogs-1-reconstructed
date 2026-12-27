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
TWN_TRADE::TWN_TRADE() : TWN_WINDOW_BASE()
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
    TWN_2D *ui2d = m_ui2d;
    if (ui2d)
    {
        ui2d->~TWN_2D();
        operator delete(ui2d);
    }
    if (m_goodsSurface >= 0)
        g_api2d->ReleaseSprite(static_cast<dword>(m_goodsSurface));
}

// 0x1000A7C0
void TWN_TRADE::Create()
{
    char Buffer[256];

    m_ui2d = new TWN_2D(g_api, 0);
    m_backgroundSurface =
        static_cast<dword>(TWN_CreateImage(g_townPath->GetKey(g_strTrade_2, g_strBackground_3), g_pathPrefix));

    m_screenRect = *reinterpret_cast<RECT *>(&g_screenLeft);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);

    m_screenSurface = static_cast<dword>(TWN_CreateSurface(&m_screenRect));
    int newSurface = TWN_CreateSurface(&m_screenRect);
    TWN_BlitRect(newSurface, static_cast<int>(m_backgroundSurface), reinterpret_cast<RECT *>(&g_screenLeft), 0);
    g_api2d->ReleaseSprite(m_backgroundSurface);
    m_backgroundSurface = static_cast<dword>(newSurface);

    TWN_SyncLayoutRect(g_strCommon_10, g_strVignetteDesc_2, static_cast<int>(m_backgroundSurface));
    TWN_SyncLayoutRect(g_strCommon_11, g_strVignetteMain_2, static_cast<int>(m_backgroundSurface));
    TWN_SyncLayoutRect(g_strTrade_3, g_strVignette2, static_cast<int>(m_backgroundSurface));
    TWN_SyncLayoutRect(g_strTrade_4, g_strVignette3, static_cast<int>(m_backgroundSurface));

    int callback = reinterpret_cast<int>(TwnTradeButtonNotify);
    int owner = reinterpret_cast<int>(this);

    TWN_CreateButton(g_strTrade_5, g_strLbWOnboard, static_cast<int>(m_backgroundSurface), 7, 0, 15, callback, owner,
                     &m_slotWOnboard, m_ui2d);
    ClearTradeButtonSurfaces(static_cast<TWN_BUTTON *>(m_slotWOnboard.widget));
    TWN_CreateButton(g_strTrade_6, g_strLbWAllowed, static_cast<int>(m_backgroundSurface), 8, 0, 15, callback, owner,
                     &m_slotWAllowed, m_ui2d);
    ClearTradeButtonSurfaces(static_cast<TWN_BUTTON *>(m_slotWAllowed.widget));
    TWN_CreateButton(g_strTrade_7, g_strLbExit_2, static_cast<int>(m_backgroundSurface), 0, 0, 15, callback, owner,
                     &m_slotExit, m_ui2d);
    TWN_CreateButton(g_strTrade_8, g_strLbSell_2, static_cast<int>(m_backgroundSurface), 1, 0, 15, callback, owner,
                     &m_slotSell, m_ui2d);
    TWN_CreateButton(g_strTrade_9, g_strLbAll, static_cast<int>(m_backgroundSurface), 15, 0, 15, callback, owner,
                     &m_slotAll, m_ui2d);
    TWN_CreateButton(g_strTrade_10, g_strLbBuy_2, static_cast<int>(m_backgroundSurface), 2, 0, 15, callback, owner,
                     &m_slotBuy, m_ui2d);
    TWN_CreateButton(g_strTrade_11, g_strLbSCancel, static_cast<int>(m_backgroundSurface), 3, 0, 15, callback, owner,
                     &m_slotSCancel, m_ui2d);
    TWN_CreateButton(g_strTrade_12, g_strLbBCancel, static_cast<int>(m_backgroundSurface), 4, 0, 15, callback, owner,
                     &m_slotBCancel, m_ui2d);
    TWN_CreateButton(g_strTrade_13, g_strLbLeft, static_cast<int>(m_backgroundSurface), 5, 0, 31, callback, owner,
                     &m_slotLeft, m_ui2d);
    TWN_CreateButton(g_strTrade_14, g_strLbRight, static_cast<int>(m_backgroundSurface), 6, 0, 31, callback, owner,
                     &m_slotRight, m_ui2d);
    TWN_CreateButton(g_strTrade_15, g_strLbTovarUp, static_cast<int>(m_backgroundSurface), 11, 0, 31, callback, owner,
                     &m_slotTovarUp, m_ui2d);
    TWN_CreateButton(g_strTrade_16, g_strLbTovarDown, static_cast<int>(m_backgroundSurface), 12, 0, 31, callback, owner,
                     &m_slotTovarDown, m_ui2d);
    TWN_CreateButton(g_strTrade_17, g_strLbTovarUp1, static_cast<int>(m_backgroundSurface), 13, 0, 31, callback, owner,
                     &m_slotTovarUp1, m_ui2d);
    TWN_CreateButton(g_strTrade_18, g_strLbTovarDown1, static_cast<int>(m_backgroundSurface), 14, 0, 31, callback,
                     owner, &m_slotTovarDown1, m_ui2d);
    TWN_CreateButton(g_strTrade_19, g_strLbPrevShip_2, -1, 9, 0, 15, callback, owner, &m_slotPrevShip, m_ui2d);
    TWN_CreateButton(g_strTrade_20, g_strLbNextShip_2, -1, 10, 0, 15, callback, owner, &m_slotNextShip, m_ui2d);
    TWN_CreateButton(g_strTrade_21, g_strLbDescUp_2, static_cast<int>(m_backgroundSurface), 16, 0, 31, callback, owner,
                     &m_slotDescUp, m_ui2d);
    TWN_CreateButton(g_strTrade_22, g_strLbDescDown_2, static_cast<int>(m_backgroundSurface), 17, 0, 31, callback,
                     owner, &m_slotDescDown, m_ui2d);

    static_cast<TWN_BUTTON *>(m_slotPrevShip.widget)->SetActive(0);
    if (g_fleetCount == 1)
        static_cast<TWN_BUTTON *>(m_slotNextShip.widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_slotSCancel.widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_slotBCancel.widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_slotAll.widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_slotLeft.widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_slotRight.widget)->SetActive(0);

    for (int i = 1; i < 64; ++i)
    {
        sprintf(Buffer, g_strTitleD_2, i);
        if (!TWN_ParseFormat(g_strTrade_23, Buffer, static_cast<int>(m_backgroundSurface), &m_titleSlots[i - 1]))
            break;
    }

    int textCallback = reinterpret_cast<int>(TwnTradeTextDraw);
    m_editTitle = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        g_strCommon_12, g_strEditTitle_2, static_cast<int>(m_backgroundSurface), 0, textCallback, owner, m_ui2d));
    g_townPath->ReadKey(g_strTrade_24, g_strTitleTxt, m_titleTxt);
    m_editHelp = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        g_strCommon_13, g_strEditHelp_3, static_cast<int>(m_backgroundSurface), 0, textCallback, owner, m_ui2d));
    m_editDesc = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        g_strTrade_25, g_strEditDesc_2, static_cast<int>(m_backgroundSurface), 1, textCallback, owner, m_ui2d));
    m_editDesc->SetLineHeight(m_editDesc->m_lineHeight - 2);
    m_editChars = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        g_strTrade_26, g_strEditChars, static_cast<int>(m_backgroundSurface), 2, textCallback, owner, m_ui2d));
    m_editChars->SetText(g_emptyCharsText);

    TWN_LoadLayoutRect(g_strTrade_27, g_strRamka_2, -1, 0, 0, static_cast<int>(m_backgroundSurface), 0);
    g_townPath->GetRectKey(g_strTrade_28, g_strRectTovar, reinterpret_cast<int *>(&m_rectTovar), g_uiScaleX,
                           g_uiScaleY);
    TWN_LoadLayoutRect(g_strTrade_29, g_strRamkaTavern, -1, 0, 0, static_cast<int>(m_backgroundSurface), 0);
    TWN_LoadLayoutRect(g_strTrade_30, g_strRamkaShip, -1, 0, 0, static_cast<int>(m_backgroundSurface), 0);

    int editCallback = reinterpret_cast<int>(TwnTradeEditNotify);
    m_editShipTovars = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        g_strTrade_31, g_strEditShipTovars, static_cast<int>(m_backgroundSurface), 2, editCallback, owner, m_ui2d));
    m_editShopTovars = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        g_strTrade_32, g_strEditShopTovars, static_cast<int>(m_backgroundSurface), 2, editCallback, owner, m_ui2d));

    sscanf(g_townPath->GetKey(g_strTrade_33, g_strPShipTovarName), g_strFormatInt_65, &m_pShipTovarName);
    m_pShipTovarName = static_cast<int>(m_pShipTovarName * g_uiScaleX);
    sscanf(g_townPath->GetKey(g_strTrade_34, g_strPShipPrice), g_strFormatInt_66, &m_pShipPrice);
    m_pShipPrice = static_cast<int>(m_pShipPrice * g_uiScaleX);
    sscanf(g_townPath->GetKey(g_strTrade_35, g_strPShipOnBoard), g_strFormatInt_67, &m_pShipOnBoard);
    m_pShipOnBoard = static_cast<int>(m_pShipOnBoard * g_uiScaleX);
    sscanf(g_townPath->GetKey(g_strTrade_36, g_strPShopStore), g_strFormatInt_68, &m_pShopStore);
    m_pShopStore = static_cast<int>(m_pShopStore * g_uiScaleX);
    sscanf(g_townPath->GetKey(g_strTrade_37, g_strPShopBuyPrice), g_strFormatInt_69, &m_pShopBuyPrice);
    m_pShopBuyPrice = static_cast<int>(m_pShopBuyPrice * g_uiScaleX);
    sscanf(g_townPath->GetKey(g_strTrade_38, g_strPShopBalance), g_strFormatInt_70, &m_pShopBalance);
    m_pShopBalance = static_cast<int>(m_pShopBalance * g_uiScaleX);

    strcpy(m_moneyFmt, g_strTTradeMoney);
    g_townPath->ResolveTemplate(m_moneyFmt);

    m_fleetShipIndex = 0;
    m_scrollEdit = reinterpret_cast<TWN_EDITBOX *>(
        TWN_CreateTextBox(g_strTrade_39, g_strScrollTovar, reinterpret_cast<void *>(m_backgroundSurface), m_ui2d, 0,
                          &m_editBoxLayout, reinterpret_cast<int>(TWN_NoopCallback), owner));
    m_scrollEdit->SetScrollRange(0, 3, m_goodsCount);
    m_scrollEdit->SetPageSize(m_editShipTovars->m_visibleLines);
    m_goodsSurface = -1;
    m_tradeMode = -1;
    m_selectedRow = m_scrollEdit->m_scrollMin;

    TWN_ParseFormatEx(g_strTrade_40, g_strSWeight, static_cast<int>(m_backgroundSurface), &m_fmtWeight, 0, 0, 1, 0);
    TWN_ParseFormatEx(g_strTrade_41, g_strSCapacity_2, static_cast<int>(m_backgroundSurface), &m_fmtCapacity, 0, 0, 1,
                      0);
    TWN_ParseFormatEx(g_strTrade_42, g_strSMoney_2, static_cast<int>(m_backgroundSurface), &m_fmtMoney, 0, 0, 1, 0);
    TWN_ParseFormatEx(g_strTrade_43, g_strSQuant, static_cast<int>(m_backgroundSurface), &m_fmtQuant, 0, 0, 1, 0);
    TWN_ParseFormatEx(g_strTrade_44, g_strSSum, static_cast<int>(m_backgroundSurface), &m_fmtSum, 0, 0, 1, 0);
    TWN_ParseFormatEx(g_strTrade_45, g_strSCost, static_cast<int>(m_backgroundSurface), &m_fmtCost, 0, 0, 1, 0);
    TWN_ParseFormatEx(g_strTrade_46, g_strSQuantity, static_cast<int>(m_backgroundSurface), &m_fmtQuantity, 0, 0, 1, 0);

    m_editShipName = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        g_strTrade_47, g_strEditShipName_2, static_cast<int>(m_backgroundSurface), 1234, textCallback, owner, m_ui2d));
    m_editShopName = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        g_strTrade_48, g_strEditShopName, static_cast<int>(m_backgroundSurface), 0, textCallback, owner, m_ui2d));

    g_townPath->GetRectKey(g_strTrade_49, g_strRect0, reinterpret_cast<int *>(&m_rect0), g_uiScaleX, g_uiScaleY);
    g_townPath->GetRectKey(g_strTrade_50, g_strRect1, reinterpret_cast<int *>(&m_rect1), g_uiScaleX, g_uiScaleY);
    g_townPath->GetRectKey(g_strTrade_51, g_strRect2, reinterpret_cast<int *>(&m_rect2), g_uiScaleX, g_uiScaleY);

    for (int t = 0; t < 10; ++t)
    {
        sprintf(Buffer, g_strFormatTInt, t);
        g_townPath->GetKeyInto(g_strTrade_52, Buffer, m_tradeText[t]);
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
    strcpy(m_exportLabel, g_strTradeExporting);
    g_townPath->ResolveTemplate(m_exportLabel);
    strcpy(m_importLabel, g_strTradeImporting);
    g_townPath->ResolveTemplate(m_importLabel);
}

// 0x1000B2E0
void TWN_TRADE::GenerateGoods(int elapsedDays, int lastYear, int lastMonth, int lastDay)
{
    TWN_IDF goodsIdf;
    TWN_IDF islandsIdf;
    char Buffer[512];
    char goodName[512];
    char ImageName[512];
    char bangList[64][64];
    char minusList[64][64];
    char plusList[64][64];

    int islandIndex = g_worldData->FindIsland(TradePlayerShip()->islandName);
    g_regionFlags = 0;
    int minusCount = 0;
    int plusCount = 0;
    int bangCount = 0;

    sprintf(Buffer, g_strResourceImagesGoodsIslandsGst, TradePlayerShip()->islandName);
    FILE *fp = fopen(Buffer, g_strReadMode3);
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

    if (goodsIdf.Open(g_strResourceWorldsGoodsIdf))
    {
        m_goodsCount = 0;
        int goodIndex = 0;
        while (goodIndex < 32)
        {
            const char *name = goodsIdf.GetField(goodIndex, g_strName_9);
            if (!name)
                break;
            strcpy(goodName, name);
            const char *filename = goodsIdf.GetField(goodIndex, g_strFilename_9);
            sprintf(Buffer, g_strResourceTextsGoodsGoodsTxt, TradeGameLanguage(), filename);
            sprintf(ImageName, g_strGoodsGoodsS64Tga2, filename);

            int goodClass;
            sscanf(goodsIdf.GetField(goodIndex, g_strClass_7), g_strFormatInt_71, &goodClass);
            sscanf(goodsIdf.GetField(goodIndex, g_strType_5), g_strFormatInt_72, &m_goods[goodIndex].type);
            sscanf(goodsIdf.GetField(goodIndex, g_strParams_2), g_strFormatInt5_3, &m_goods[goodIndex].params[0],
                   &m_goods[goodIndex].params[1], &m_goods[goodIndex].params[2], &m_goods[goodIndex].params[3],
                   &m_goods[goodIndex].params[4]);
            sscanf(goodsIdf.GetField(goodIndex, g_strWeight_3), g_strFormatInt_73, &m_goods[goodIndex].weight);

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

            TWN_ReadFile(Buffer, m_goods[goodIndex].description, 0x200);
            sprintf(Buffer, g_strResourceTextsGoodsGoodsNme, TradeGameLanguage(), filename);
            TWN_ReadFile(Buffer, m_goods[goodIndex].name, 0x40);

            int price;
            sscanf(goodsIdf.GetField(goodIndex, g_strPrice_2), g_strFormatInt_74, &price);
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
            if (m_goods[goodIndex].type == 1)
                quantity = 30 * baseQuantity;
            if (m_goods[goodIndex].type == 3)
                quantity = 5 * baseQuantity;
            int baseStock = quantity / m_goods[goodIndex].weight;

            TWN_TRADE_REGION_VIEW *region = TradeRegionStock();
            m_goods[goodIndex].buyPrice = region->stockA[goodIndex];
            m_goods[goodIndex].sellPrice = region->stockB[goodIndex];

            if (elapsedDays > 0)
            {
                for (int i = elapsedDays; i; --i)
                {
                    if (day == 1 || day == 15 || !TradeRegionStock()->stockA[goodIndex])
                    {
                        m_goods[goodIndex].buyPrice = static_cast<int>(priceFactor);
                        m_goods[goodIndex].sellPrice =
                            static_cast<int>(static_cast<float>(m_goods[goodIndex].buyPrice)
                                             / (static_cast<float>(rand() % 10) * 0.04f + 1.4f));
                        signed char buyByte = static_cast<signed char>(m_goods[goodIndex].buyPrice);
                        signed char sellByte = static_cast<signed char>(m_goods[goodIndex].sellPrice);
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

            int buy = m_goods[goodIndex].buyPrice;
            float priceDelta = static_cast<float>(static_cast<int>(g_priceModifier + g_tradeSkillBonus));
            m_goods[goodIndex].buyPrice =
                static_cast<int>(static_cast<float>(buy) - static_cast<float>(price - buy) * priceDelta * 0.01f);
            m_goods[goodIndex].sellPrice = static_cast<int>(
                static_cast<float>(m_goods[goodIndex].buyPrice - m_goods[goodIndex].sellPrice) * priceDelta * 0.01f
                + static_cast<float>(m_goods[goodIndex].sellPrice));

            if (m_goods[goodIndex].buyPrice < 1)
                m_goods[goodIndex].buyPrice = 1;
            if (m_goods[goodIndex].sellPrice <= 1)
                m_goods[goodIndex].sellPrice = 1;
            if (m_goods[goodIndex].sellPrice > m_goods[goodIndex].buyPrice)
                m_goods[goodIndex].sellPrice = m_goods[goodIndex].buyPrice;
            if (m_goods[goodIndex].buyPrice == m_goods[goodIndex].sellPrice)
                m_goods[goodIndex].sellPrice -= rand() % 2;
            if (m_goods[goodIndex].sellPrice <= 1)
                m_goods[goodIndex].sellPrice = 1;

            m_goods[goodIndex].state = 0;
            if (foundPlus)
                m_goods[goodIndex].state = 1;
            if (foundMinus)
                m_goods[goodIndex].state = 2;
            m_goods[goodIndex].image = TWN_LoadImage(ImageName, g_emptyGoodsPrefix);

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
    TWN_IDF idf;
    char Source[256];
    char Buffer[256];
    char nameText[256];

    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    BuildGoodsOverlay();
    TWN_BlitImage(static_cast<int>(m_screenSurface), static_cast<int>(m_backgroundSurface), 0, 0, 0);
    g_selectedShip = g_fleetShips[m_fleetShipIndex];
    g_shipIndex = static_cast<dword>(TWN_FindShipIndex(g_selectedShip));
    if (!m_fleetShipIndex)
        static_cast<TWN_BUTTON *>(m_slotPrevShip.widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_slotNextShip.widget)->SetActive(m_fleetShipIndex < static_cast<int>(g_fleetCount) - 1);
    m_editTitle->SetText(g_emptyTitleText);
    m_editShipName->SetText(g_emptyShipNameText);
    m_editShopName->SetText(g_emptyShopNameText);

    if (idf.Open(g_strResourceWorldsIslandsIdf2))
    {
        if (strlen(TradePlayerShip()->islandName))
        {
            int index = idf.FindRecord(g_strName_10, TradePlayerShip()->islandName);
            if (index >= 0)
            {
                strcpy(Source, idf.GetField(index, g_strType_6));
                const char *name = idf.GetField(index, g_strName_11);
                sprintf(Buffer, g_strResourceTextsGoodsIslandsNme2, TradeGameLanguage(), name);
                TWN_ReadFile(Buffer, nameText, 0x100);
                sprintf(Source, m_titleTxt, nameText);
                m_editTitle->SetText(Source);
            }
        }
        idf.Close();
    }

    sprintf(Source, g_strFormatStr_17, TradeSelectedShip()->name);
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
        TWN_BlitImage(static_cast<int>(m_screenSurface), static_cast<int>(m_backgroundSurface), 0, 0, 0);
        DrawGoodsRows();
        DrawTradeInfo();
        m_ui2d->Reset();
        m_refresh = 0;
        m_redraw = 1;
    }
    if (m_redraw)
    {
        TWN_Blit(static_cast<int>(m_screenSurface), static_cast<int>(m_offsetX), static_cast<int>(m_offsetY), 0);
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

    g_townFont->MeasureText(faceName, fontSize, 1, g_strWicked_2, &width, &height);
    rect.right = static_cast<int>(g_uiScaleX * 800.0f);
    rect.bottom = height * (m_goodsCount + 1);

    if (m_goodsSurface >= 0)
        g_api2d->ReleaseSprite(static_cast<dword>(m_goodsSurface));
    m_goodsSurface = static_cast<int>(g_api2d->CreateSprite(&rect));

    for (int i = 0; i < m_goodsCount; ++i)
    {
        int y = height * i;
        TWN_DrawText(g_townFont, faceName, fontSize + 2, m_goodsSurface, m_pShipPrice, y, 2, 1,
                     m_editShipTovars->m_color, g_strFormatInt_75, m_goods[i].sellPrice);
        TWN_DrawText(g_townFont, faceName, fontSize + 2, m_goodsSurface, m_pShipOnBoard, y, 2, 1,
                     m_editShipTovars->m_color, g_strFormatInt_76, TradeSelectedShip()->cargo[i]);
        TWN_DrawText(g_townFont, faceName, fontSize + 2, m_goodsSurface, m_pShopStore, y, 2, 1,
                     m_editShipTovars->m_color, g_strFormatInt_77, static_cast<int>(TradeRegionStock()->stock[i]));
        TWN_DrawText(g_townFont, faceName, fontSize + 2, m_goodsSurface, m_pShopBuyPrice, y, 2, 1,
                     m_editShipTovars->m_color, g_strFormatInt_78, m_goods[i].buyPrice);
    }

    m_editDesc->SetText(m_goods[m_selectedRow].description);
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
    g_townFont->MeasureText(faceName, fontSize, 1, g_strDigits, &width, &height);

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
                 m_editShipTovars->m_color, g_strFormatInt_79, TradeSelectedShip()->cargo[row] - delta);
    TWN_DrawText(g_townFont, faceName, fontSize + 2, m_goodsSurface, m_pShopStore, row * height, 2, 1,
                 m_editShipTovars->m_color, g_strFormatInt_80,
                 static_cast<int>(TradeRegionStock()->stock[row]) + delta);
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
        TWN_TRADE_GOOD *goods = m_goods;
        for (int i = 0; i < count; ++i)
        {
            if (goods[i].type != 1)
                total = goods[i].weight * TradeSelectedShip()->cargo[i] + total;
            else
                total = static_cast<int>(static_cast<float>(goods[i].weight) * TradeSelectedShip()->cargo[i] * 0.05f
                                         + total);
        }
    }
    if (m_goods[m_selectedRow].type != 1)
        total = m_quantity * m_goods[m_selectedRow].weight * sign + total;
    else
        total = static_cast<int>(static_cast<float>(m_quantity) * m_goods[m_selectedRow].weight * sign * 0.05f + total);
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
                TWN_BlitRect(static_cast<int>(m_screenSurface), static_cast<int>(g_transparentOverlay), &highlight, 0);
                highlight.left = m_editShopTovars->m_rect.left;
                highlight.right = m_editShopTovars->m_rect.right;
                highlight.bottom = y + lineHeight;
                highlight.top = y;
                TWN_BlitRect(static_cast<int>(m_screenSurface), static_cast<int>(g_transparentOverlay), &highlight, 0);
            }
            TWN_BlitImageRect(static_cast<int>(m_screenSurface), m_goodsSurface, &imageRect, 0, y, 1);
            COLORREF color = !TradeSelectedShip()->cargo[row]
                                 ? reinterpret_cast<UI_TEXT_PANEL_STATE *>(m_editShipTovars)->shadowColor
                                 : m_editShipTovars->m_color;
            TWN_DrawText(g_townFont, faceName, fontSize, static_cast<int>(m_screenSurface), m_pShipTovarName, y, 0, 1,
                         color, m_goods[row].name);
            if (m_goods[row].state)
            {
                const char *label = (m_goods[row].state == 1) ? m_exportLabel : m_importLabel;
                TWN_DrawText(g_townFont, faceName, fontSize, static_cast<int>(m_screenSurface), m_pShopBalance, y, 2, 1,
                             m_editShipTovars->m_color, g_strFormatStr_18, label);
            }
        }
    }
    if (m_goodsCount2 > 0)
    {
        TWN_BlitRectOffset(static_cast<int>(m_screenSurface), m_goods[m_selectedRow].image, &m_rectTovar, 0, 0, 0);
    }
    m_redraw = 1;
}

// 0x1000C5B0
void TWN_TRADE::DrawTradeInfo()
{
    TWN_BlitScaled(static_cast<int>(m_screenSurface), static_cast<int>(m_backgroundSurface), &m_rect0, 0, 0, 0);
    TWN_BlitScaled(static_cast<int>(m_screenSurface), static_cast<int>(m_backgroundSurface), &m_rect1, 0, 0, 0);
    TWN_BlitScaled(static_cast<int>(m_screenSurface), static_cast<int>(m_backgroundSurface), &m_rect2, 0, 0, 0);

    char Buffer[256];
    sprintf(Buffer, m_moneyFmt, *TradeGoldPtr());
    m_editHelp->SetText(Buffer);

    int weight = CalcShipWeight();
    TWN_DrawText(g_townFont, m_fmtWeight.fontName, m_fmtWeight.fontSize, static_cast<int>(m_screenSurface),
                 m_fmtWeight.x, m_fmtWeight.y, m_fmtWeight.flags, 1, m_fmtWeight.color, g_strFormatInt_81, weight);
    TWN_DrawText(g_townFont, m_fmtCapacity.fontName, m_fmtCapacity.fontSize, static_cast<int>(m_screenSurface),
                 m_fmtCapacity.x, m_fmtCapacity.y, m_fmtCapacity.flags, 1, m_fmtCapacity.color, g_strFormatInt_82,
                 g_worldData->m_ships[g_shipIndex].m_capacity);
    TWN_DrawText(g_townFont, m_fmtSum.fontName, m_fmtSum.fontSize, static_cast<int>(m_screenSurface), m_fmtSum.x,
                 m_fmtSum.y, m_fmtSum.flags, 1, m_fmtSum.color, m_fmtSum.text, abs(m_totalSum));
    TWN_DrawText(g_townFont, m_fmtQuant.fontName, m_fmtQuant.fontSize, static_cast<int>(m_screenSurface), m_fmtQuant.x,
                 m_fmtQuant.y, m_fmtQuant.flags, 1, m_fmtQuant.color, m_fmtQuant.text, m_quantity);
    TWN_DrawText(g_townFont, m_fmtCost.fontName, m_fmtCost.fontSize, static_cast<int>(m_screenSurface), m_fmtCost.x,
                 m_fmtCost.y, m_fmtCost.flags, 1, m_fmtCost.color, m_fmtCost.text, abs(m_unitPrice));

    if (m_tradeMode >= 0)
    {
        static_cast<TWN_BUTTON *>(m_slotLeft.widget)->Update();
        static_cast<TWN_BUTTON *>(m_slotRight.widget)->Update();
    }
}

// 0x1000C7F0
int TWN_TRADE::MouseMove(int delta)
{
    POINT pt;
    TWN_GetCursor(&pt);

    static_cast<TWN_BUTTON *>(m_slotDescUp.widget)->SetEnabledState(m_editDesc->m_topLine > 0);
    static_cast<TWN_BUTTON *>(m_slotDescDown.widget)
        ->SetEnabledState(m_editDesc->m_topLine + m_editDesc->m_visibleLines < m_editDesc->m_lineCount);

    int sellEnabled = 1;
    if (m_fleetShipIndex)
        sellEnabled = 0;
    if (m_fleetShipIndex && g_selectedShip && !TradeSelectedShip()->m_slot)
        sellEnabled = 1;
    if (m_selectedRow < 0 || !TradeSelectedShip()->cargo[m_selectedRow])
        sellEnabled = 0;
    static_cast<TWN_BUTTON *>(m_slotSell.widget)->SetEnabledState(sellEnabled);

    int buyEnabled = 1;
    if (m_selectedRow < 0 || !TradeRegionStock()->stock[m_selectedRow])
        buyEnabled = 0;
    static_cast<TWN_BUTTON *>(m_slotBuy.widget)->SetEnabledState(buyEnabled);

    int upEnabled = 1;
    if (m_selectedRow == m_scrollEdit->m_scrollMin)
        upEnabled = 0;
    static_cast<TWN_BUTTON *>(m_slotTovarUp.widget)->SetEnabledState(upEnabled);
    static_cast<TWN_BUTTON *>(m_slotTovarUp1.widget)->SetEnabledState(upEnabled);

    int downEnabled = 1;
    if (m_selectedRow == m_scrollEdit->m_scrollMax - 1)
        downEnabled = 0;
    static_cast<TWN_BUTTON *>(m_slotTovarDown.widget)->SetEnabledState(downEnabled);
    static_cast<TWN_BUTTON *>(m_slotTovarDown1.widget)->SetEnabledState(downEnabled);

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
                        static_cast<TWN_BUTTON *>(m_slotAll.widget)->m_result = 1;
                        static_cast<TWN_BUTTON *>(m_slotAll.widget)->Update();
                    }
                    break;
                case 'S':
                    if (m_tradeMode == -1 || m_tradeMode == 1)
                    {
                        static_cast<TWN_BUTTON *>(m_slotSell.widget)->m_result = 1;
                        static_cast<TWN_BUTTON *>(m_slotSell.widget)->Update();
                    }
                    break;
                case 'B':
                    if (m_tradeMode == -1 || m_tradeMode == 0)
                    {
                        static_cast<TWN_BUTTON *>(m_slotBuy.widget)->m_result = 1;
                        static_cast<TWN_BUTTON *>(m_slotBuy.widget)->Update();
                    }
                    break;
                case VK_ESCAPE:
                    if (m_tradeMode == -1)
                        TWN_SwitchScreen(15);
                    if (m_tradeMode == 1)
                    {
                        static_cast<TWN_BUTTON *>(m_slotBCancel.widget)->m_result = 1;
                        static_cast<TWN_BUTTON *>(m_slotBCancel.widget)->Update();
                    }
                    if (m_tradeMode == 0)
                    {
                        static_cast<TWN_BUTTON *>(m_slotSCancel.widget)->m_result = 1;
                        static_cast<TWN_BUTTON *>(m_slotSCancel.widget)->Update();
                    }
                    break;
                case VK_RETURN:
                    if (m_tradeMode == 1)
                    {
                        static_cast<TWN_BUTTON *>(m_slotSell.widget)->m_result = 1;
                        static_cast<TWN_BUTTON *>(m_slotSell.widget)->Update();
                    }
                    if (m_tradeMode == 0)
                    {
                        static_cast<TWN_BUTTON *>(m_slotBuy.widget)->m_result = 1;
                        static_cast<TWN_BUTTON *>(m_slotBuy.widget)->Update();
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
    static_cast<TWN_BUTTON *>(m_slotLeft.widget)->SetActive(active);
    static_cast<TWN_BUTTON *>(m_slotRight.widget)->SetActive(active);

    m_totalSum = 0;
    m_quantity = 0;
    if (m_tradeMode == 1)
        m_unitPrice = m_goods[m_selectedRow].sellPrice;
    if (m_tradeMode == 0)
        m_unitPrice = -m_goods[m_selectedRow].buyPrice;

    strcpy(static_cast<TWN_BUTTON *>(m_slotSell.widget)->m_title, (m_tradeMode == 1) ? g_strMoney : g_strClick);
    strcpy(static_cast<TWN_BUTTON *>(m_slotBuy.widget)->m_title, (m_tradeMode == 0) ? g_strMoney_2 : g_strClick_2);
    m_refresh = 1;
}

// 0x1000CDB0
void TWN_TRADE::ChangeQuantity(int delta)
{
    int scaled = (GetAsyncKeyState(VK_SHIFT) < 0) ? 10 * delta : delta;
    int step = (m_goods[m_selectedRow].type == 1) ? 20 * scaled : scaled;
    m_quantity += step;
    if (m_quantity < 0)
        m_quantity = 0;

    if (m_tradeMode == 1)
    {
        int available = TradeSelectedShip()->cargo[m_selectedRow];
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
            m_quantity -= (m_goods[m_selectedRow].type == 1) ? 20 : 1;
            weight = CalcShipWeight();
        }

        float qtyFactor = static_cast<float>(m_quantity);
        if (m_goods[m_selectedRow].type == 1)
            qtyFactor *= 0.05f;
        int total = static_cast<int>(m_unitPrice * qtyFactor);
        m_totalSum = total;

        int gold = *TradeGoldPtr();
        while (gold + total <= 0 && m_quantity > 0)
        {
            m_quantity -= (m_goods[m_selectedRow].type == 1) ? 20 : 1;
            qtyFactor = (m_goods[m_selectedRow].type == 1) ? static_cast<float>(m_quantity) * 0.05f
                                                           : static_cast<float>(m_quantity);
            m_totalSum = static_cast<int>(m_unitPrice * qtyFactor);
            total = m_totalSum;
        }
    }

    if (m_quantity < 0)
        m_quantity = 0;
    float finalFactor = static_cast<float>(m_quantity);
    if (m_goods[m_selectedRow].type == 1)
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
    m_editDesc->SetText(m_goods[row].description);
    char Buffer[256];
    sprintf(Buffer, m_tradeText[m_goods[row].type], m_goods[row].params[0], m_goods[row].params[1],
            m_goods[row].params[2], m_goods[row].params[3], m_goods[row].params[4]);
    m_editChars->SetText(Buffer);
    m_redraw = 1;
}
