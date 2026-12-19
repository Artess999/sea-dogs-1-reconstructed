#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "TOWN.h"
#include "trade.h"

// Sound API view: reference slot 1 plays a UI sound by name.
class TWN_TRADE_SOUND_API
{
public:
    virtual void slot0() = 0;
    virtual void Play(const char * name, dword a, dword b) = 0;
};

static TWN_TRADE_SHIP_VIEW * TradeShip53C()
{
    return reinterpret_cast<TWN_TRADE_SHIP_VIEW *>(dword_1001F53C);
}

static TWN_TRADE_SHIP_VIEW * TradeShip540()
{
    return reinterpret_cast<TWN_TRADE_SHIP_VIEW *>(dword_1001F540);
}

static TWN_TRADE_REGION_VIEW * TradeRegion528()
{
    return reinterpret_cast<TWN_TRADE_REGION_VIEW *>(dword_1001F528);
}

static int * TradeGoldPtr()
{
    return reinterpret_cast<int *>(dword_1001F544);
}

static const char * TradeGameLanguage()
{
    return reinterpret_cast<TOWN_GAME_INFO *>(dword_1001F35C)->m_name;
}

static void PlayTradeSound(const char * name)
{
    reinterpret_cast<TWN_TRADE_SOUND_API *>(dword_1001F514)->Play(name, 0, 0);
}

static void TriggerTradeButton(TWN_BUTTON * button)
{
    button->m_24 = 1;
    button->GetCallback();
}

static void ClearTradeButtonSurfaces(TWN_BUTTON * button)
{
    TWN_BUTTON_STATE * state =
        reinterpret_cast<TWN_BUTTON_STATE *>(button);
    for (int i = 0; i < 4; ++i)
        state->surfaces[i] = static_cast<dword>(-1);
}

// 0x1000A720
TWN_TRADE::TWN_TRADE() : TWN_WINDOW_BASE()
{
    m_2d = 0;
    m_goodsSurface = -1;
}

// 0x1000A770
int TWN_TRADE::Activate()
{
    m_014 = 1;
    return 1;
}

// 0x1000A780
TWN_TRADE::~TWN_TRADE()
{
    TWN_2D * d = m_2d;
    if (d)
    {
        d->~TWN_2D();
        operator delete(d);
    }
    if (m_goodsSurface >= 0)
        dword_1001F510->v08(static_cast<dword>(m_goodsSurface));
}

// 0x1000A7C0
int TWN_TRADE::Create()
{
    char Buffer[256];

    m_2d = new TWN_2D(dword_1001F508, 0);
    m_004 = static_cast<dword>(TWN_CreateImage(
        lpFileName->GetKey(aTrade, aBackground_1), ReturnedString));

    m_screenRect.left = static_cast<LONG>(dword_1001DC08);
    m_screenRect.top = static_cast<LONG>(dword_1001DC0C);
    m_screenRect.right = static_cast<LONG>(dword_1001DC10);
    m_screenRect.bottom = static_cast<LONG>(dword_1001DC14);
    m_018 = 0;
    m_01C = 0;
    m_2d->SetViewport(0, 0);

    m_008 = static_cast<dword>(TWN_CreateSurface(&m_screenRect));
    int newSurface = TWN_CreateSurface(&m_screenRect);
    TWN_BlitRect(newSurface, static_cast<int>(m_004),
                 reinterpret_cast<RECT *>(&dword_1001DC08), 0);
    dword_1001F510->v08(m_004);
    m_004 = static_cast<dword>(newSurface);

    TWN_SyncLayoutRect(aCommon_3, aVignetteDesc_0, static_cast<int>(m_004));
    TWN_SyncLayoutRect(aCommon_4, aVignetteMain_0, static_cast<int>(m_004));
    TWN_SyncLayoutRect(aTrade_0, aVignette2, static_cast<int>(m_004));
    TWN_SyncLayoutRect(aTrade_1, aVignette3, static_cast<int>(m_004));

    int callback = reinterpret_cast<int>(TwnTradeButtonNotify);
    int owner = reinterpret_cast<int>(this);

    TWN_CreateButton(aTrade_2, aLbWonboard, static_cast<int>(m_004), 7, 0, 15,
                     callback, owner, &m_slotWOnboard, m_2d);
    ClearTradeButtonSurfaces(m_slotWOnboard.widget);
    TWN_CreateButton(aTrade_3, aLbWallowed, static_cast<int>(m_004), 8, 0, 15,
                     callback, owner, &m_slotWAllowed, m_2d);
    ClearTradeButtonSurfaces(m_slotWAllowed.widget);
    TWN_CreateButton(aTrade_4, aLbExit_0, static_cast<int>(m_004), 0, 0, 15,
                     callback, owner, &m_slotExit, m_2d);
    TWN_CreateButton(aTrade_5, aLbSell_0, static_cast<int>(m_004), 1, 0, 15,
                     callback, owner, &m_slotSell, m_2d);
    TWN_CreateButton(aTrade_6, aLbAll, static_cast<int>(m_004), 15, 0, 15,
                     callback, owner, &m_slotAll, m_2d);
    TWN_CreateButton(aTrade_7, aLbBuy_0, static_cast<int>(m_004), 2, 0, 15,
                     callback, owner, &m_slotBuy, m_2d);
    TWN_CreateButton(aTrade_8, aLbScancel, static_cast<int>(m_004), 3, 0, 15,
                     callback, owner, &m_slotSCancel, m_2d);
    TWN_CreateButton(aTrade_9, aLbBcancel, static_cast<int>(m_004), 4, 0, 15,
                     callback, owner, &m_slotBCancel, m_2d);
    TWN_CreateButton(aTrade_10, aLbLeft, static_cast<int>(m_004), 5, 0, 31,
                     callback, owner, &m_slotLeft, m_2d);
    TWN_CreateButton(aTrade_11, aLbRight, static_cast<int>(m_004), 6, 0, 31,
                     callback, owner, &m_slotRight, m_2d);
    TWN_CreateButton(aTrade_12, aLbTovarup, static_cast<int>(m_004), 11, 0, 31,
                     callback, owner, &m_slotTovarUp, m_2d);
    TWN_CreateButton(aTrade_13, aLbTovardown, static_cast<int>(m_004), 12, 0, 31,
                     callback, owner, &m_slotTovarDown, m_2d);
    TWN_CreateButton(aTrade_14, aLbTovarup1, static_cast<int>(m_004), 13, 0, 31,
                     callback, owner, &m_slotTovarUp1, m_2d);
    TWN_CreateButton(aTrade_15, aLbTovardown1, static_cast<int>(m_004), 14, 0, 31,
                     callback, owner, &m_slotTovarDown1, m_2d);
    TWN_CreateButton(aTrade_16, aLbPrevship_0, -1, 9, 0, 15,
                     callback, owner, &m_slotPrevShip, m_2d);
    TWN_CreateButton(aTrade_17, aLbNextship_0, -1, 10, 0, 15,
                     callback, owner, &m_slotNextShip, m_2d);
    TWN_CreateButton(aTrade_18, aLbDescup_0, static_cast<int>(m_004), 16, 0, 31,
                     callback, owner, &m_slotDescUp, m_2d);
    TWN_CreateButton(aTrade_19, aLbDescdown_0, static_cast<int>(m_004), 17, 0, 31,
                     callback, owner, &m_slotDescDown, m_2d);

    m_slotPrevShip.widget->SetActive(0);
    if (dword_1001EC7C == 1)
        m_slotNextShip.widget->SetActive(0);
    m_slotSCancel.widget->SetActive(0);
    m_slotBCancel.widget->SetActive(0);
    m_slotAll.widget->SetActive(0);
    m_slotLeft.widget->SetActive(0);
    m_slotRight.widget->SetActive(0);

    for (int i = 1; i < 64; ++i)
    {
        sprintf(Buffer, aTitleD_0, i);
        if (!TWN_ParseFormat(aTrade_20, Buffer, static_cast<int>(m_004),
                             &m_titleSlots[i - 1]))
            break;
    }

    int textCallback = reinterpret_cast<int>(TwnTradeTextDraw);
    m_editTitle = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        aCommon_5, aEdittitle_0, static_cast<int>(m_004), 0, textCallback, owner, m_2d));
    lpFileName->ReadKey(aTrade_21, aTitletxt_0, m_titleTxt);
    m_editHelp = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        aCommon_6, aEdithelp_1, static_cast<int>(m_004), 0, textCallback, owner, m_2d));
    m_editDesc = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        aTrade_22, aEditdesc_0, static_cast<int>(m_004), 1, textCallback, owner, m_2d));
    m_editDesc->SetLineHeight(m_editDesc->m_lineHeight - 2);
    m_editChars = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        aTrade_23, aEditchars, static_cast<int>(m_004), 2, textCallback, owner, m_2d));
    m_editChars->SetText(byte_1001F56C);

    TWN_LoadLayoutRect(aTrade_24, aRamka_0, -1, 0, 0, static_cast<int>(m_004), 0);
    lpFileName->GetRectKey(aTrade_25, aRectTovar,
                           reinterpret_cast<int *>(&m_rectTovar),
                           flt_1001F194, flt_1001F1D8);
    TWN_LoadLayoutRect(aTrade_26, aRamkaTavern, -1, 0, 0, static_cast<int>(m_004), 0);
    TWN_LoadLayoutRect(aTrade_27, aRamkaShip, -1, 0, 0, static_cast<int>(m_004), 0);

    int editCallback = reinterpret_cast<int>(TwnTradeEditNotify);
    m_editShipTovars = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        aTrade_28, aEditshiptovars, static_cast<int>(m_004), 2, editCallback, owner, m_2d));
    m_editShopTovars = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        aTrade_29, aEditshoptovars, static_cast<int>(m_004), 2, editCallback, owner, m_2d));

    sscanf(lpFileName->GetKey(aTrade_30, aPShiptovarname), aD_12,
           &m_pShipTovarName);
    m_pShipTovarName = static_cast<int>(
        static_cast<double>(m_pShipTovarName) * flt_1001F194);
    sscanf(lpFileName->GetKey(aTrade_31, aPShipprice), aD_13,
           &m_pShipPrice);
    m_pShipPrice = static_cast<int>(
        static_cast<double>(m_pShipPrice) * flt_1001F194);
    sscanf(lpFileName->GetKey(aTrade_32, aPShiponboard), aD_14,
           &m_pShipOnBoard);
    m_pShipOnBoard = static_cast<int>(
        static_cast<double>(m_pShipOnBoard) * flt_1001F194);
    sscanf(lpFileName->GetKey(aTrade_33, aPShopstore), aD_15,
           &m_pShopStore);
    m_pShopStore = static_cast<int>(
        static_cast<double>(m_pShopStore) * flt_1001F194);
    sscanf(lpFileName->GetKey(aTrade_34, aPShopbuyprice), aD_16,
           &m_pShopBuyPrice);
    m_pShopBuyPrice = static_cast<int>(
        static_cast<double>(m_pShopBuyPrice) * flt_1001F194);
    sscanf(lpFileName->GetKey(aTrade_35, aPShopbalance), aD_17,
           &m_pShopBalance);
    m_pShopBalance = static_cast<int>(
        static_cast<double>(m_pShopBalance) * flt_1001F194);

    strcpy(m_moneyFmt, aTTrademoney);
    lpFileName->ResolveTemplate(m_moneyFmt);

    m_fleetShipIndex = 0;
    m_scrollEdit = reinterpret_cast<TWN_EDITBOX *>(TWN_CreateTextBox(
        aTrade_36, aScrollTovar, reinterpret_cast<void *>(m_004), m_2d,
        0, &m_editBoxLayout, reinterpret_cast<int>(TWN_NullSub1), owner));
    m_scrollEdit->SetScrollRange(0, 3, m_goodsCount);
    m_scrollEdit->SetPageSize(m_editShipTovars->m_visibleLines);
    m_goodsSurface = -1;
    m_tradeMode = -1;
    m_selectedRow = m_scrollEdit->m_scrollMin;

    TWN_ParseFormatEx(aTrade_37, aSWeight, static_cast<int>(m_004), &m_fmtWeight,
                      0, 0, 1, 0);
    TWN_ParseFormatEx(aTrade_38, aSCapacity_0, static_cast<int>(m_004), &m_fmtCapacity,
                      0, 0, 1, 0);
    TWN_ParseFormatEx(aTrade_39, aSMoney_0, static_cast<int>(m_004), &m_fmtMoney,
                      0, 0, 1, 0);
    TWN_ParseFormatEx(aTrade_40, aSQuant, static_cast<int>(m_004), &m_fmtQuant,
                      0, 0, 1, 0);
    TWN_ParseFormatEx(aTrade_41, aSSum, static_cast<int>(m_004), &m_fmtSum,
                      0, 0, 1, 0);
    TWN_ParseFormatEx(aTrade_42, aSCost, static_cast<int>(m_004), &m_fmtCost,
                      0, 0, 1, 0);
    TWN_ParseFormatEx(aTrade_43, aSQuantity, static_cast<int>(m_004), &m_fmtQuantity,
                      0, 0, 1, 0);

    m_editShipName = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        aTrade_44, aEditshipname_0, static_cast<int>(m_004), 1234, textCallback,
        owner, m_2d));
    m_editShopName = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(
        aTrade_45, aEditshopname, static_cast<int>(m_004), 0, textCallback,
        owner, m_2d));

    lpFileName->GetRectKey(aTrade_46, aRect0,
                           reinterpret_cast<int *>(&m_rect0),
                           flt_1001F194, flt_1001F1D8);
    lpFileName->GetRectKey(aTrade_47, aRect1,
                           reinterpret_cast<int *>(&m_rect1),
                           flt_1001F194, flt_1001F1D8);
    lpFileName->GetRectKey(aTrade_48, aRect2,
                           reinterpret_cast<int *>(&m_rect2),
                           flt_1001F194, flt_1001F1D8);

    for (int t = 0; t < 10; ++t)
    {
        sprintf(Buffer, aTD, t);
        lpFileName->GetKeyInto(aTrade_49, Buffer, m_tradeText[t]);
    }

    RECT pixelRect;
    pixelRect.left = 0;
    pixelRect.top = 0;
    pixelRect.right = 1;
    pixelRect.bottom = 1;
    m_pixelSurface = TWN_CreateSurface(&pixelRect);

    strcpy(m_exportLabel, aTradeexporting);
    m_totalSum = 0;
    m_quantity = 0;
    m_unitPrice = 0;
    lpFileName->ResolveTemplate(m_exportLabel);
    strcpy(m_importLabel, aTradeimporting);
    const char * result = lpFileName->ResolveTemplate(m_importLabel);
    return reinterpret_cast<int>(result);
}

// 0x1000B2E0
void TWN_TRADE::GenerateGoods(int a2, int a3, int a4, int a5)
{
    TWN_IDF goodsIdf;
    TWN_IDF auxIdf;
    char Buffer[512];
    char String1[512];
    char ImageName[512];
    char plusList[64][64];
    char minusList[64][64];
    char bangList[64][64];

    int islandIndex = dword_1001DC78->FindNation(TradeShip53C()->islandName);
    dword_1001F51C = 0;
    int plusCount = 0;
    int minusCount = 0;
    int bangCount = 0;

    sprintf(Buffer, aResourceImages_0, TradeShip53C()->islandName);
    FILE * fp = fopen(Buffer, aR_1);
    if (fp)
    {
        while (!feof(fp))
        {
            fgets(Buffer, 64, fp);
            while (strlen(Buffer) &&
                   static_cast<signed char>(Buffer[strlen(Buffer) - 1]) < 32)
            {
                Buffer[strlen(Buffer) - 1] = 0;
            }
            if (strlen(Buffer))
            {
                switch (Buffer[0])
                {
                case '+':
                    strcpy(plusList[plusCount], Buffer + 1);
                    ++plusCount;
                    break;
                case '-':
                    strcpy(minusList[minusCount], Buffer + 1);
                    ++minusCount;
                    break;
                case '!':
                    strcpy(bangList[bangCount], Buffer + 1);
                    ++bangCount;
                    break;
                default:
                    break;
                }
            }
        }
    }

    if (goodsIdf.Open(aResourceWorlds_7))
    {
        m_goodsCount = 0;
        int goodIndex = 0;
        while (goodIndex < 32)
        {
            const char * name = goodsIdf.GetField(goodIndex, aName_8);
            if (!name)
                break;
            strcpy(String1, name);
            const char * filename = goodsIdf.GetField(goodIndex, aFilename_6);
            sprintf(Buffer, aResourceTextsS_3, TradeGameLanguage(), filename);
            sprintf(ImageName, aGoodsGoodsS64T_0, filename);

            int goodClass = 0;
            sscanf(goodsIdf.GetField(goodIndex, aClass_3), aD_63, &goodClass);
            sscanf(goodsIdf.GetField(goodIndex, aType_3), aD_64,
                   &m_goods[goodIndex].type);
            sscanf(goodsIdf.GetField(goodIndex, aParams_0), aDDDDD_1,
                   &m_goods[goodIndex].params[0],
                   &m_goods[goodIndex].params[1],
                   &m_goods[goodIndex].params[2],
                   &m_goods[goodIndex].params[3],
                   &m_goods[goodIndex].params[4]);
            sscanf(goodsIdf.GetField(goodIndex, aWeight_0), aD_65,
                   &m_goods[goodIndex].weight);

            int foundPlus = 0;
            int foundMinus = 0;
            int foundBang = 0;
            if (plusCount > 0)
            {
                for (int j = 0; j < plusCount; ++j)
                {
                    if (!_strcmpi(String1, plusList[j]))
                    {
                        foundPlus = 1;
                        break;
                    }
                }
            }
            if (minusCount > 0)
            {
                for (int j = 0; j < minusCount; ++j)
                {
                    if (!_strcmpi(String1, minusList[j]))
                    {
                        foundMinus = 1;
                        break;
                    }
                }
            }
            if (bangCount > 0)
            {
                for (int j = 0; j < bangCount; ++j)
                {
                    if (!_strcmpi(String1, bangList[j]))
                    {
                        foundBang = 1;
                        break;
                    }
                }
            }

            TWN_ReadFile(Buffer, m_goods[goodIndex].description, 0x200);
            sprintf(Buffer, aResourceTextsS_4, TradeGameLanguage(), filename);
            TWN_ReadFile(Buffer, m_goods[goodIndex].name, 0x40);

            int price = 0;
            sscanf(goodsIdf.GetField(goodIndex, aPrice_0), aD_66, &price);
            if (islandIndex >= 0)
            {
                price = static_cast<int>(
                    static_cast<double>(
                        dword_1001DC78->m_islands[islandIndex].type[2]) *
                    0.01f * static_cast<double>(price));
            }

            int baseQuantity = 0;
            float priceFactor = 0.0f;
            if (foundPlus)
            {
                float basePrice = static_cast<float>(price);
                int r = rand();
                baseQuantity = r % 250 + 300;
                priceFactor = static_cast<float>(basePrice /
                    (static_cast<double>(rand() % 17) * 0.028571429f + 1.3f));
            }
            if (foundMinus)
            {
                baseQuantity = rand() % 50 + 80;
                priceFactor = static_cast<float>(
                    (static_cast<double>(rand() % 35) * 0.028571429f + 2.0f) *
                    static_cast<double>(price));
            }
            if (!foundPlus && !foundMinus)
            {
                baseQuantity = rand() % 50 + 100;
                if (foundBang)
                    baseQuantity = 0;
                priceFactor = static_cast<float>(
                    (static_cast<double>(rand() % 28 - 14) * 0.028571429f +
                     1.0f) * static_cast<double>(price));
            }

            int type = m_goods[goodIndex].type;
            int day = a5;
            int month = a4;
            int quantity = baseQuantity;
            if (type == 1)
                quantity = 30 * baseQuantity;
            if (type == 3)
                quantity = 5 * baseQuantity;
            int baseStock = quantity / m_goods[goodIndex].weight;

            TWN_TRADE_REGION_VIEW * region = TradeRegion528();
            m_goods[goodIndex].buyPrice = region->stockA[goodIndex];
            m_goods[goodIndex].sellPrice = region->stockB[goodIndex];

            if (a2 > 0)
            {
                for (int dayIndex = a2; dayIndex; --dayIndex)
                {
                    if (day == 1 || day == 15 || !region->stockA[goodIndex])
                    {
                        int rounded = static_cast<int>(priceFactor);
                        m_goods[goodIndex].buyPrice = rounded;
                        float roundedFloat = static_cast<float>(rounded);
                        int sell = static_cast<int>(
                            roundedFloat /
                            (static_cast<double>(rand() % 10) * 0.04f + 1.4f));
                        m_goods[goodIndex].sellPrice = sell;
                        signed char buyByte =
                            static_cast<signed char>(rounded);
                        signed char sellByte =
                            static_cast<signed char>(sell);
                        region->stockB[goodIndex] = sellByte;
                        region->stockA[goodIndex] = buyByte;
                    }
                    ++day;
                    if (day > 31)
                    {
                        day = 1;
                        if (++month > 12)
                            month = 1;
                    }
                    if ((goodClass & static_cast<int>(dword_1001F51C)) != 0)
                    {
                        if (day != 10 && day != 26)
                            continue;
                    }
                    else
                    {
                        if (day != 1 && day != 16)
                            continue;
                    }
                    region->stock[goodIndex] =
                        static_cast<unsigned short>(
                            region->stock[goodIndex] +
                            static_cast<unsigned short>(baseStock));
                }
            }

            if (static_cast<int>(region->stock[goodIndex]) > baseStock)
            {
                region->stock[goodIndex] =
                    static_cast<unsigned short>(
                        baseStock - rand() % (baseStock / 3 + 1));
            }

            double priceDelta =
                static_cast<double>(static_cast<int>(dword_1001DC18 +
                                                     dword_1001DC74));
            int buy = m_goods[goodIndex].buyPrice;
            int newBuy = static_cast<int>(
                static_cast<double>(buy) -
                static_cast<double>(price - buy) * priceDelta * 0.01f);
            m_goods[goodIndex].buyPrice = newBuy;
            int sellOld = m_goods[goodIndex].sellPrice;
            int newSell = static_cast<int>(
                static_cast<double>(newBuy - sellOld) * priceDelta * 0.01f +
                static_cast<double>(sellOld));
            m_goods[goodIndex].sellPrice = newSell;

            if (m_goods[goodIndex].buyPrice < 1)
                m_goods[goodIndex].buyPrice = 1;
            if (m_goods[goodIndex].sellPrice <= 1)
                m_goods[goodIndex].sellPrice = 1;
            int buyLimit = m_goods[goodIndex].buyPrice;
            if (m_goods[goodIndex].sellPrice > buyLimit)
                m_goods[goodIndex].sellPrice = buyLimit;
            if (m_goods[goodIndex].sellPrice == m_goods[goodIndex].buyPrice)
                m_goods[goodIndex].sellPrice -= rand() % 2;
            if (m_goods[goodIndex].sellPrice <= 1)
                m_goods[goodIndex].sellPrice = 1;

            m_goods[goodIndex].state = 0;
            if (foundPlus)
                m_goods[goodIndex].state = 1;
            if (foundMinus)
                m_goods[goodIndex].state = 2;
            m_goods[goodIndex].image = TWN_LoadImage(ImageName, unk_1001F570);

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

    if (!m_010)
    {
        Create();
        m_010 = 1;
    }
    BuildGoodsOverlay();
    TWN_BlitImage(static_cast<int>(m_008), static_cast<int>(m_004), 0, 0, 0);
    dword_1001F540 = dword_1001DBE8[m_fleetShipIndex];
    dword_1001C168 = static_cast<dword>(TWN_FindShipIndex(dword_1001F540));
    if (!m_fleetShipIndex)
        m_slotPrevShip.widget->SetActive(0);
    m_slotNextShip.widget->SetActive(
        m_fleetShipIndex < static_cast<int>(dword_1001EC7C) - 1);
    m_editTitle->SetText(byte_1001F574);
    m_editShipName->SetText(byte_1001F578);
    m_editShopName->SetText(byte_1001F57C);

    if (idf.Open(aResourceWorlds_8))
    {
        if (strlen(TradeShip53C()->islandName))
        {
            int index = idf.FindRecord(aName_9, TradeShip53C()->islandName);
            if (index >= 0)
            {
                strcpy(Source, idf.GetField(index, aType_4));
                const char * name = idf.GetField(index, aName_10);
                sprintf(Buffer, aResourceTextsS_5, TradeGameLanguage(), name);
                TWN_ReadFile(Buffer, nameText, 0x100);
                sprintf(Source, m_titleTxt, nameText);
                m_editTitle->SetText(Source);
            }
        }
        idf.Close();
    }

    sprintf(Source, aS_17, TradeShip540()->name);
    m_editShipName->SetText(Source);
    SelectGoodsRow(m_selectedRow);
    m_2d->SetModal(0);
    m_2d->Reset();
    m_03C = 1;
}

// 0x1000BDB0
int TWN_TRADE::Update()
{
    if (m_03C)
    {
        TWN_BlitImage(static_cast<int>(m_008), static_cast<int>(m_004), 0, 0, 0);
        DrawGoodsRows();
        DrawTradeInfo();
        m_2d->Reset();
        m_03C = 0;
        m_038 = 1;
    }
    if (m_038)
    {
        TWN_Blit(static_cast<int>(m_008), static_cast<int>(m_018), static_cast<int>(m_01C), 0);
    }
    m_038 = 0;
    return 1;
}

// 0x1000BE20
void * TWN_TRADE::BuildGoodsOverlay()
{
    RECT rect;
    int width;
    int height;
    int fontSize = m_editShipTovars->m_fontSize;
    char * faceName = m_editShipTovars->m_fontName;

    ArgList->m_hasAvg = 1;
    ArgList->m_avgR = 160;
    ArgList->m_avgG = 129;
    ArgList->m_avgB = 95;

    ArgList->MeasureText(faceName, fontSize, 1, aWicked_0,
                         &width, &height);
    rect.left = 0;
    rect.top = 0;
    rect.right = static_cast<int>(
        static_cast<double>(flt_1001F194) * 800.0f);
    rect.bottom = height * (m_goodsCount + 1);

    if (m_goodsSurface >= 0)
        dword_1001F510->v08(static_cast<dword>(m_goodsSurface));
    m_goodsSurface = static_cast<int>(dword_1001F510->v02(&rect));

    TWN_TRADE_SHIP_VIEW * ship = TradeShip540();
    TWN_TRADE_REGION_VIEW * region = TradeRegion528();
    for (int i = 0; i < m_goodsCount; ++i)
    {
        int y = height * i;
        COLORREF color = m_editShipTovars->m_color;
        TWN_DrawText(ArgList, faceName, fontSize + 2, m_goodsSurface,
                     m_pShipPrice, y, 2, 1, color, aD_67,
                     m_goods[i].sellPrice);
        TWN_DrawText(ArgList, faceName, fontSize + 2, m_goodsSurface,
                     m_pShipOnBoard, y, 2, 1, color, aD_68,
                     ship->cargo[i]);
        TWN_DrawText(ArgList, faceName, fontSize + 2, m_goodsSurface,
                     m_pShopStore, y, 2, 1, color, aD_69,
                     static_cast<int>(region->stock[i]));
        TWN_DrawText(ArgList, faceName, fontSize + 2, m_goodsSurface,
                     m_pShopBuyPrice, y, 2, 1, color, aD_70,
                     m_goods[i].buyPrice);
    }

    m_editDesc->SetText(m_goods[m_selectedRow].description);
    ArgList->m_hasAvg = 0;
    return ArgList;
}

// 0x1000C070
int TWN_TRADE::DrawRowAdjust(int row, int delta)
{
    if (m_unitPrice < 0)
        delta = -delta;

    ArgList->m_hasAvg = 1;
    ArgList->m_avgR = 160;
    ArgList->m_avgG = 129;
    ArgList->m_avgB = 95;

    int fontSize = m_editShipTovars->m_fontSize;
    char * faceName = m_editShipTovars->m_fontName;
    int width;
    int height;
    ArgList->MeasureText(faceName, fontSize, 1, a012345, &width, &height);

    RECT sourceRect;
    dword_1001F510->v07(static_cast<dword>(m_pixelSurface), &sourceRect);

    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = width;
    rc.bottom = height;
    OffsetRect(&rc, m_pShipOnBoard - width, height * row);
    dword_1001F510->v05(0, static_cast<dword>(m_goodsSurface), static_cast<dword>(m_pixelSurface),
                        &rc, &sourceRect, 0);
    rc.left = 0;
    rc.top = 0;
    rc.right = width;
    rc.bottom = height;
    OffsetRect(&rc, m_pShopStore - width, height * row);
    dword_1001F510->v05(0, static_cast<dword>(m_goodsSurface), static_cast<dword>(m_pixelSurface),
                        &rc, &sourceRect, 0);

    fontSize += 2;
    TWN_DrawText(ArgList, faceName, fontSize, m_goodsSurface,
                 m_pShipOnBoard, height * row, 2, 1,
                 m_editShipTovars->m_color, aD_18,
                 TradeShip540()->cargo[row] - delta);
    int result = static_cast<int>(TWN_DrawText(
        ArgList, faceName, fontSize, m_goodsSurface,
        m_pShopStore, height * row, 2, 1,
        m_editShipTovars->m_color, aD_19,
        static_cast<int>(TradeRegion528()->stock[row]) + delta));
    ArgList->m_hasAvg = 0;
    return result;
}

// 0x1000C270
int TWN_TRADE::CalcShipWeight()
{
    int sign = (m_tradeMode == 1) ? -1 : 1;
    int total = 0;
    int count = m_goodsCount2;
    if (count > 0)
    {
        TWN_TRADE_SHIP_VIEW * ship = TradeShip540();
        for (int i = 0; i < count; ++i)
        {
            if (m_goods[i].type == 1)
            {
                total = static_cast<int>(
                    static_cast<double>(m_goods[i].weight) *
                    static_cast<double>(ship->cargo[i]) * 0.05f +
                    static_cast<double>(total));
            }
            else
            {
                total = ship->cargo[i] * m_goods[i].weight + total;
            }
        }
    }
    TWN_TRADE_GOOD * good = &m_goods[m_selectedRow];
    if (good->type == 1)
    {
        return static_cast<int>(
            static_cast<double>(m_quantity) *
            static_cast<double>(good->weight) *
            static_cast<double>(sign) * 0.05f +
            static_cast<double>(total));
    }
    return m_quantity * good->weight * sign + total;
}

// 0x1000C350
int TWN_TRADE::DrawGoodsRows()
{
    TWN_TEXTPANEL * shipPanel = m_editShipTovars;
    int fontSize = shipPanel->m_fontSize;
    char * faceName = shipPanel->m_fontName;
    int lineHeight = shipPanel->m_lineHeight;
    RECT imageRect;
    dword_1001F510->v07(static_cast<dword>(m_goodsSurface), &imageRect);

    int scrollPos = m_scrollEdit->m_scrollPos;
    int endRow = scrollPos + shipPanel->m_visibleLines;
    TWN_TRADE_SHIP_VIEW * ship = TradeShip540();
    for (int row = scrollPos; row < endRow; ++row)
    {
        if (row < m_goodsCount)
        {
            TWN_TRADE_GOOD * good = &m_goods[row];
            int y = shipPanel->m_rect.top +
                    lineHeight * (row - scrollPos);
            if (row == m_selectedRow)
            {
                RECT highlight;
                highlight.left = shipPanel->m_rect.left;
                highlight.top = y;
                highlight.right = shipPanel->m_rect.right;
                highlight.bottom = y + lineHeight;
                TWN_BlitRect(static_cast<int>(m_008), static_cast<int>(dword_1001DC1C),
                             &highlight, 0);
                highlight.left = m_editShopTovars->m_rect.left;
                highlight.top = y;
                highlight.right = m_editShopTovars->m_rect.right;
                highlight.bottom = y + lineHeight;
                TWN_BlitRect(static_cast<int>(m_008), static_cast<int>(dword_1001DC1C),
                             &highlight, 0);
            }
            imageRect.top = lineHeight * row;
            imageRect.bottom = imageRect.top + lineHeight;
            TWN_BlitImageRect(static_cast<int>(m_008), m_goodsSurface, &imageRect,
                              0, y, 1);
            COLORREF color;
            if (ship->cargo[row])
                color = shipPanel->m_color;
            else
                color = reinterpret_cast<TWN_TEXT_PANEL_STATE *>(
                    shipPanel)->shadowColor;
            TWN_DrawText(ArgList, faceName, fontSize, static_cast<int>(m_008),
                         m_pShipTovarName, y, 0, 1, color, good->name);
            if (good->state)
            {
                const char * label = (good->state == 1)
                    ? m_exportLabel : m_importLabel;
                TWN_DrawText(ArgList, faceName, fontSize, static_cast<int>(m_008),
                             m_pShopBalance, y, 2, 1,
                             shipPanel->m_color, aS_18, label);
            }
        }
    }
    if (m_goodsCount2 > 0)
    {
        TWN_BlitRectOffset(static_cast<int>(m_008), m_goods[m_selectedRow].image,
                           &m_rectTovar, 0, 0, 0);
    }
    m_038 = 1;
    return 0;
}

// 0x1000C5B0
int TWN_TRADE::DrawTradeInfo()
{
    TWN_BlitScaled(static_cast<int>(m_008), static_cast<int>(m_004), &m_rect0, 0, 0, 0);
    TWN_BlitScaled(static_cast<int>(m_008), static_cast<int>(m_004), &m_rect1, 0, 0, 0);
    TWN_BlitScaled(static_cast<int>(m_008), static_cast<int>(m_004), &m_rect2, 0, 0, 0);

    char Buffer[256];
    sprintf(Buffer, m_moneyFmt, *TradeGoldPtr());
    m_editHelp->SetText(Buffer);

    int weight = CalcShipWeight();
    TWN_DrawText(ArgList, m_fmtWeight.fontName, m_fmtWeight.fontSize,
                 static_cast<int>(m_008), m_fmtWeight.x, m_fmtWeight.y,
                 m_fmtWeight.flags, 1, m_fmtWeight.color, aD_81, weight);
    TWN_DrawText(ArgList, m_fmtCapacity.fontName, m_fmtCapacity.fontSize,
                 static_cast<int>(m_008), m_fmtCapacity.x, m_fmtCapacity.y,
                 m_fmtCapacity.flags, 1, m_fmtCapacity.color, aD_82,
                 dword_1001DC78->m_ships[dword_1001C168].capacity);
    TWN_DrawText(ArgList, m_fmtSum.fontName, m_fmtSum.fontSize,
                 static_cast<int>(m_008), m_fmtSum.x, m_fmtSum.y,
                 m_fmtSum.flags, 1, m_fmtSum.color, m_fmtSum.text,
                 abs(m_totalSum));
    TWN_DrawText(ArgList, m_fmtQuant.fontName, m_fmtQuant.fontSize,
                 static_cast<int>(m_008), m_fmtQuant.x, m_fmtQuant.y,
                 m_fmtQuant.flags, 1, m_fmtQuant.color, m_fmtQuant.text,
                 m_quantity);
    TWN_DrawText(ArgList, m_fmtCost.fontName, m_fmtCost.fontSize,
                 static_cast<int>(m_008), m_fmtCost.x, m_fmtCost.y,
                 m_fmtCost.flags, 1, m_fmtCost.color, m_fmtCost.text,
                 abs(m_unitPrice));

    int result = m_tradeMode;
    if (result >= 0)
    {
        m_slotLeft.widget->GetCallback();
        m_slotRight.widget->GetCallback();
    }
    return result;
}

// 0x1000C7F0
int TWN_TRADE::MouseMove(int a2)
{
    POINT pt;
    TWN_GetCursor(&pt);

    m_slotDescUp.widget->SetEnabledState(m_editDesc->m_topLine > 0);
    m_slotDescDown.widget->SetEnabledState(
        m_editDesc->m_topLine + m_editDesc->m_visibleLines <
        m_editDesc->m_lineCount);

    int sellEnabled = 1;
    if (m_fleetShipIndex)
    {
        sellEnabled = 0;
        if (dword_1001F540 && !TradeShip540()->field_A3C)
            sellEnabled = 1;
    }
    if (m_selectedRow < 0 ||
        !TradeShip540()->cargo[m_selectedRow])
    {
        sellEnabled = 0;
    }
    m_slotSell.widget->SetEnabledState(sellEnabled);

    int buyEnabled = 1;
    if (m_selectedRow < 0 || !TradeRegion528()->stock[m_selectedRow])
        buyEnabled = 0;
    m_slotBuy.widget->SetEnabledState(buyEnabled);

    int upEnabled = (m_selectedRow != m_scrollEdit->m_scrollMin);
    m_slotTovarUp.widget->SetEnabledState(upEnabled);
    m_slotTovarUp1.widget->SetEnabledState(upEnabled);

    int downEnabled = (m_selectedRow != m_scrollEdit->m_scrollMax - 1);
    m_slotTovarDown.widget->SetEnabledState(downEnabled);
    m_slotTovarDown1.widget->SetEnabledState(downEnabled);

    m_2d->ProcessEvent(&pt, 275, a2, 0);
    return 1;
}

// 0x1000C960
BOOL TWN_TRADE::OnNotify(void * p)
{
    if (!p)
        return 0;
    MESSAGE_HEAD msg = reinterpret_cast<MESSAGE *>(p)->head;
    if (msg.type == 23)
        m_fleetShipIndex = 0;
    return 1;
}

// 0x1000C9B0
int TWN_TRADE::Input(int a2, int a3, int a4)
{
    POINT pt;
    TWN_GetCursor(&pt);

    if (a2 == 256)
    {
        switch (a3)
        {
        case 13:
            if (m_tradeMode == 1)
                TriggerTradeButton(m_slotSell.widget);
            if (m_tradeMode == 0)
                TriggerTradeButton(m_slotBuy.widget);
            break;
        case 27:
            if (m_tradeMode == -1)
                TWN_SwitchScreen(15);
            if (m_tradeMode == 1)
                TriggerTradeButton(m_slotBCancel.widget);
            if (m_tradeMode == 0)
                TriggerTradeButton(m_slotSCancel.widget);
            break;
        case 37:
            if (m_tradeMode != -1)
                ChangeQuantity(-1);
            break;
        case 38:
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
        case 39:
            if (m_tradeMode != -1)
                ChangeQuantity(1);
            break;
        case 40:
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
        case 65:
            if (m_tradeMode != -1)
                TriggerTradeButton(m_slotAll.widget);
            break;
        case 66:
            if (m_tradeMode == -1 || m_tradeMode == 0)
                TriggerTradeButton(m_slotBuy.widget);
            break;
        case 83:
            if (m_tradeMode == -1 || m_tradeMode == 1)
                TriggerTradeButton(m_slotSell.widget);
            break;
        default:
            break;
        }
    }
    else if (a2 == 522)
    {
        int wheel = static_cast<int>(
            static_cast<double>(static_cast<short>(a3 >> 16)) *
            0.0083333338f);
        if (m_tradeMode == -1)
        {
            int steps = abs(wheel);
            if (steps > 0)
            {
                int key = (wheel <= 0) ? 40 : 38;
                for (int i = 0; i < steps; ++i)
                    Input(256, key, 0);
            }
        }
        else
        {
            ChangeQuantity(10 * wheel);
        }
    }

    m_2d->ProcessEvent(&pt, a2, a3, a4);
    return 1;
}

// 0x1000CCB0
int TWN_TRADE::ResetTradeMode(int active)
{
    m_slotLeft.widget->SetActive(active);
    m_slotRight.widget->SetActive(active);

    int mode = m_tradeMode;
    m_totalSum = 0;
    m_quantity = 0;
    if (mode == 1)
        m_unitPrice = m_goods[m_selectedRow].sellPrice;
    if (mode == 0)
        m_unitPrice = -m_goods[m_selectedRow].buyPrice;

    const char * sellTitle = (mode == 1) ? aMoney : aClick_0;
    strcpy(m_slotSell.widget->m_title, sellTitle);
    const char * buyTitle = (mode == 0) ? aMoney_0 : aClick_1;
    int length = static_cast<int>(strlen(buyTitle)) + 1;
    strcpy(m_slotBuy.widget->m_title, buyTitle);
    m_03C = 1;
    return length;
}

// 0x1000CDB0
int TWN_TRADE::ChangeQuantity(int delta)
{
    int scaled = (GetAsyncKeyState(16) >= 0) ? delta : 10 * delta;
    int row = m_selectedRow;
    TWN_TRADE_GOOD * good = &m_goods[row];
    int step = (good->type == 1) ? 20 * scaled : scaled;
    m_quantity += step;
    if (m_quantity < 0)
        m_quantity = 0;

    if (m_tradeMode == 1)
    {
        int available = TradeShip540()->cargo[row];
        if (m_quantity > available)
            m_quantity = available;
    }
    if (m_tradeMode == 0)
    {
        int available = static_cast<int>(TradeRegion528()->stock[row]);
        if (m_quantity > available)
            m_quantity = available;

        int weight = CalcShipWeight();
        while (m_quantity > 0)
        {
            if (weight <= dword_1001DC78->m_ships[dword_1001C168].capacity)
                break;
            int dec = (good->type == 1) ? 20 : 1;
            m_quantity -= dec;
            weight = CalcShipWeight();
        }

        double qtyFactor = static_cast<double>(m_quantity);
        if (good->type == 1)
            qtyFactor *= 0.05f;
        m_totalSum = static_cast<int>(
            static_cast<double>(m_unitPrice) * qtyFactor);

        int gold = *TradeGoldPtr();
        if (gold + m_totalSum <= 0)
        {
            do
            {
                if (m_quantity <= 0)
                    break;
                int dec = (good->type == 1) ? 20 : 1;
                m_quantity -= dec;
                double factor = static_cast<double>(m_quantity);
                if (good->type == 1)
                    factor *= 0.05f;
                m_totalSum = static_cast<int>(
                    static_cast<double>(m_unitPrice) * factor);
            }
            while (gold + m_totalSum <= 0);
        }
    }

    if (m_quantity < 0)
        m_quantity = 0;
    double finalFactor = static_cast<double>(m_quantity);
    if (good->type == 1)
        finalFactor *= 0.05f;
    m_totalSum = static_cast<int>(
        static_cast<double>(m_unitPrice) * finalFactor);
    int result = DrawTradeInfo();
    m_03C = 1;
    return result;
}

// 0x1000CFC0
int __fastcall TwnTradeButtonNotify(TWN_BUTTON * button, TWN_TRADE * trade)
{
    char Buffer[256];
    int clicked = (button->m_24 == 1);
    int dragStep = button->m_dragStep;
    button->m_dragStep = 0;
    button->m_24 = 0;

    int state = button->m_20;
    TWN_BUTTON_STATE * buttonState =
        reinterpret_cast<TWN_BUTTON_STATE *>(button);
    TWN_BlitImage(static_cast<int>(trade->m_008), static_cast<int>(buttonState->surfaces[state]),
                  button->m_rect.left, button->m_rect.top, 1);

    if (state == 1)
    {
        if (button->m_1C == 1)
        {
            const char * fmt = (trade->m_tradeMode == 1)
                ? trade->m_slotSell.head.button.caption2
                : trade->m_slotSell.run;
            sprintf(Buffer, fmt, trade->m_goods[trade->m_selectedRow].name);
        }
        else if (button->m_1C == 2)
        {
            const char * fmt = (trade->m_tradeMode == 0)
                ? trade->m_slotBuy.head.button.caption2
                : trade->m_slotBuy.run;
            sprintf(Buffer, fmt, trade->m_goods[trade->m_selectedRow].name);
        }
    }

    int result = 0;
    if (!clicked && dragStep == 0)
    {
        trade->m_038 = 1;
        return result;
    }

    switch (button->m_1C)
    {
    case 0:
        result = TWN_SwitchScreen(15);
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
            unsigned short wordQuantity =
                static_cast<unsigned short>(quantity);
            trade->m_quantity = 0;
            TradeRegion528()->stock[row] =
                static_cast<unsigned short>(
                    TradeRegion528()->stock[row] + wordQuantity);
            PlayTradeSound(aSell);
            result = trade->ResetTradeMode(0);
        }
        else
        {
            trade->m_slotBuy.widget->SetActive(0);
            trade->m_slotBCancel.widget->SetActive(1);
            trade->m_slotAll.widget->SetActive(1);
            trade->m_tradeMode = 1;
            result = trade->ResetTradeMode(1);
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
            unsigned short wordQuantity =
                static_cast<unsigned short>(quantity);
            trade->m_quantity = 0;
            TradeRegion528()->stock[row] =
                static_cast<unsigned short>(
                    TradeRegion528()->stock[row] - wordQuantity);
            PlayTradeSound(aBuy);
            result = trade->ResetTradeMode(0);
        }
        else
        {
            trade->m_slotSell.widget->SetActive(0);
            trade->m_slotAll.widget->SetActive(1);
            trade->m_slotSCancel.widget->SetActive(1);
            trade->m_tradeMode = 0;
            result = trade->ResetTradeMode(1);
        }
        break;
    case 3:
        trade->m_slotAll.widget->SetActive(0);
        trade->m_slotSCancel.widget->SetActive(0);
        trade->m_slotSell.widget->SetActive(1);
        trade->m_tradeMode = -1;
        result = trade->ResetTradeMode(0);
        result = trade->DrawRowAdjust(trade->m_selectedRow, 0);
        break;
    case 4:
        trade->m_slotAll.widget->SetActive(0);
        trade->m_slotBCancel.widget->SetActive(0);
        trade->m_slotBuy.widget->SetActive(1);
        trade->m_tradeMode = -1;
        result = trade->ResetTradeMode(0);
        result = trade->DrawRowAdjust(trade->m_selectedRow, 0);
        break;
    case 5:
        result = trade->ChangeQuantity(-dragStep);
        break;
    case 6:
        result = trade->ChangeQuantity(dragStep);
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
    case 11:
    case 13:
        if (trade->m_tradeMode == -1 && dragStep > 0)
        {
            for (int i = 0; i < dragStep; ++i)
                trade->Input(256, 38, 0);
            result = 0;
        }
        break;
    case 12:
    case 14:
        if (trade->m_tradeMode == -1 && dragStep > 0)
        {
            for (int i = 0; i < dragStep; ++i)
                trade->Input(256, 40, 0);
            result = 0;
        }
        break;
    case 15:
        result = trade->ChangeQuantity(5000);
        break;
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
    default:
        break;
    }
    trade->m_038 = 1;
    return result;
}

// 0x1000D5C0
int __fastcall TwnTradeTextDraw(TWN_TEXTPANEL * panel, TWN_TRADE * trade)
{
    trade->m_038 = 1;
    TWN_BlitScaled(static_cast<int>(trade->m_008), static_cast<int>(trade->m_004),
                   &panel->m_rect, 0, 0, 0);
    if (panel->m_17C == 1234)
    {
        trade->m_slotPrevShip.widget->GetCallback();
        trade->m_slotNextShip.widget->GetCallback();
    }

    int lineCount = panel->m_lineCount;
    int visibleLines = panel->m_visibleLines;
    int minLines = lineCount;
    if (minLines > visibleLines)
        minLines = visibleLines;
    int center = static_cast<int>(
        static_cast<double>(panel->m_rect.bottom -
                            minLines * panel->m_lineHeight -
                            panel->m_rect.top) * 0.5f);
    int topLine = panel->m_topLine;
    if (topLine < topLine + visibleLines)
    {
        int lineIndex = topLine;
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                TWN_LINE * line = &panel->m_lines[lineIndex];
                char Destination[256];
                strncpy(Destination, line->start, line->count);
                Destination[line->count] = 0;
                int x = static_cast<int>(
                    static_cast<double>(panel->m_rect.left +
                                        panel->m_rect.right) * 0.5f);
                int y = panel->m_rect.top + center +
                        panel->m_lineHeight *
                        (lineIndex - panel->m_topLine);
                TWN_DrawText(ArgList, panel->m_fontName,
                             panel->m_fontSize, static_cast<int>(trade->m_008),
                             x, y, 1, 1, panel->m_color, aS_7,
                             Destination);
            }
            ++lineIndex;
        }
        while (lineIndex < panel->m_topLine + visibleLines);
    }
    return 0;
}

// 0x1000D720
int TWN_TRADE::SelectGoodsRow(int row)
{
    if (m_tradeMode >= 0)
        return m_tradeMode;
    m_selectedRow = row;
    m_03C = 1;
    TWN_TRADE_GOOD * good = &m_goods[row];
    m_editDesc->SetText(good->description);
    char Buffer[256];
    sprintf(Buffer, m_tradeText[good->type],
            good->params[0], good->params[1], good->params[2],
            good->params[3], good->params[4]);
    m_editChars->SetText(Buffer);
    m_038 = 1;
    return 0;
}

// 0x1000D7D0
int __fastcall TwnTradeEditNotify(TWN_TEXTPANEL * panel, TWN_TRADE * trade)
{
    int result = panel->m_24;
    if (result == 100)
    {
        int row = trade->m_scrollEdit->m_scrollPos + panel->m_clickLine;
        result = row;
        if (row < trade->m_goodsCount && row >= 0 &&
            panel->m_clickLine < trade->m_scrollEdit->m_pageSize &&
            trade->m_selectedRow != row)
        {
            return trade->SelectGoodsRow(row);
        }
    }
    return result;
}
