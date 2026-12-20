#include "RANSACK.h"
#include "ui_types.h"
#include "RANSACK_win.h"
#include "RANSACK_uifw.h"
#include "RANSACK_2d.h"
#include "RANSACK_widget.h"
#include "RANSACK_path.h"
#include "RANSACK_idf.h"
#include "RANSACK_data.h"
#include "RANSACK_trans.h"

// Implemented in b_layout.cpp and the entity translation unit.
void __fastcall RansackLoadLayoutRect(const char *app, const char *key, int id, int dx, int dy, int image, RECT *out);
int __fastcall RansackSwitchScreen(int index);

static __inline RANSACK_TRANSFER_SHIP_OVERLAY *TransferShipOverlay(void *object)
{
    return static_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(object);
}

static __inline RANSACK_TRANSFER_LOCALE_OVERLAY *TransferLocaleOverlay(dword address)
{
    return reinterpret_cast<RANSACK_TRANSFER_LOCALE_OVERLAY *>(address);
}

static __inline RANSACK_TRANSFER_INT_OVERLAY *TransferIntOverlay(dword address)
{
    return reinterpret_cast<RANSACK_TRANSFER_INT_OVERLAY *>(address);
}

// 0x100080C0
RansackTransfer::RansackTransfer()
{
    m_ui2d = 0;
    m_prevHover = 0;
    m_hover = -1;
    m_titleSurface = -1;
}

// 0x10008110 (slot 2)
int RansackTransfer::Activate()
{
    m_active = 1;
    return 1;
}

// 0x10008120
RansackTransfer::~RansackTransfer()
{
    if (m_titleSurface >= 0)
        g_api2d->ReleaseSprite((dword)m_titleSurface);
    Ransack2D *d = m_ui2d;
    if (d)
    {
        d->~Ransack2D();
        operator delete(d);
    }
}

// 0x10008160 (slot 0)
int RansackTransfer::Create()
{
    Ransack2D *r2d = new Ransack2D(g_api, 0);
    m_ui2d = r2d;
    const char *key = g_ransackPath->GetKey(g_strTransfer_3, g_strBackground_3);
    m_backgroundSurface = (dword)RansackLoadImage(key, g_pathPrefix);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);
    m_screenRect.left = (LONG)g_screenLeft;
    m_screenRect.top = (LONG)g_screenTop;
    m_screenRect.right = (LONG)g_screenRight;
    m_screenRect.bottom = (LONG)g_screenBottom;
    m_screenSurface = (dword)RansackCreateSurface(&m_screenRect);
    int secondSurface = RansackCreateSurface(&m_screenRect);
    RECT screenRect;
    screenRect.left = (LONG)g_screenLeft;
    screenRect.top = (LONG)g_screenTop;
    screenRect.right = (LONG)g_screenRight;
    screenRect.bottom = (LONG)g_screenBottom;
    RansackBlitRect(secondSurface, (int)m_backgroundSurface, &screenRect, 0);
    m_backgroundSurface = (dword)secondSurface;
    m_showFoundFlag = 1;
    RansackParseFormat(g_strTransfer_4, g_strTitle0_2, (int)m_backgroundSurface, &m_titles[63]);

    char Buffer[256];
    for (int i = 1; i < 64; ++i)
    {
        sprintf(Buffer, g_strTitleD_2, i);
        if (!RansackParseFormat(g_strTransfer_5, Buffer, (int)m_backgroundSurface, &m_titles[i - 1]))
            break;
    }

    RansackCreateButton(g_strTransfer_6, g_strLbWOnboard, (int)m_backgroundSurface, 3, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[3], m_ui2d);
    UI_BUTTON_STATE *buttonState = reinterpret_cast<UI_BUTTON_STATE *>(m_slots[3].widget);
    buttonState->surfaces[0] = (dword)-1;
    buttonState->surfaces[1] = (dword)-1;
    buttonState->surfaces[2] = (dword)-1;
    buttonState->surfaces[3] = (dword)-1;
    RansackCreateButton(g_strTransfer_7, g_strLbWAllowed, (int)m_backgroundSurface, 4, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[4], m_ui2d);
    buttonState = reinterpret_cast<UI_BUTTON_STATE *>(m_slots[4].widget);
    buttonState->surfaces[0] = (dword)-1;
    buttonState->surfaces[1] = (dword)-1;
    buttonState->surfaces[2] = (dword)-1;
    buttonState->surfaces[3] = (dword)-1;
    RansackCreateButton(g_strTransfer_8, g_strLbExit_2, (int)m_backgroundSurface, 0, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[0], m_ui2d);
    RansackCreateButton(g_strTransfer_9, g_strLbLeft, (int)m_backgroundSurface, 1, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[1], m_ui2d);
    RansackCreateButton(g_strTransfer_10, g_strLbRight, (int)m_backgroundSurface, 2, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[2], m_ui2d);
    RansackCreateButton(g_strTransfer_11, g_strLbShips, (int)m_backgroundSurface, 5, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[5], m_ui2d);
    RansackCreateButton(g_strTransfer_12, g_strLbLoadAll, (int)m_backgroundSurface, 7, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[7], m_ui2d);
    RansackCreateButton(g_strTransfer_13, g_strLbTovarUp, (int)m_backgroundSurface, 8, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[8], m_ui2d);
    RansackCreateButton(g_strTransfer_14, g_strLbTovarDown, (int)m_backgroundSurface, 9, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[9], m_ui2d);
    RansackCreateButton(g_strTransfer_15, g_strLbTovarUp1, (int)m_backgroundSurface, 10, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[10], m_ui2d);
    RansackCreateButton(g_strTransfer_16, g_strLbTovarDown1, (int)m_backgroundSurface, 11, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[11], m_ui2d);

    m_editDesc = (RansackTextPanel *)RansackCreateText(g_strTransfer_17, g_strEditDesc_2, (int)m_backgroundSurface, 1,
                                                       (int)RansackTransferEditNotify, (int)this, m_ui2d);
    m_editChars = (RansackTextPanel *)RansackCreateText(g_strTransfer_18, g_strEditChars, (int)m_backgroundSurface, 2,
                                                        (int)RansackTransferEditNotify, (int)this, m_ui2d);
    m_editOurMoney =
        (RansackTextPanel *)RansackCreateText(g_strTransfer_19, g_strEditOurMoney, (int)m_backgroundSurface, 3,
                                              (int)RansackTransferEditNotify, (int)this, m_ui2d);
    m_editOurWeight =
        (RansackTextPanel *)RansackCreateText(g_strTransfer_20, g_strEditOurWeight, (int)m_backgroundSurface, 3,
                                              (int)RansackTransferEditNotify, (int)this, m_ui2d);
    m_editOurCapacity =
        (RansackTextPanel *)RansackCreateText(g_strTransfer_21, g_strEditOurCapacity, (int)m_backgroundSurface, 3,
                                              (int)RansackTransferEditNotify, (int)this, m_ui2d);
    m_editEnemyWeight =
        (RansackTextPanel *)RansackCreateText(g_strTransfer_22, g_strEditEnemyWeight, (int)m_backgroundSurface, 3,
                                              (int)RansackTransferEditNotify, (int)this, m_ui2d);
    m_editEnemyCapacity =
        (RansackTextPanel *)RansackCreateText(g_strTransfer_23, g_strEditEnemyCapacity, (int)m_backgroundSurface, 3,
                                              (int)RansackTransferEditNotify, (int)this, m_ui2d);

    RansackLoadLayoutRect(g_strTransfer_24, g_strRamka_2, -1, 0, 0, (int)m_backgroundSurface, 0);
    RansackLoadLayoutRect(g_strTransfer_25, g_strRamkaTavern, -1, 0, 0, (int)m_backgroundSurface, 0);
    RansackLoadLayoutRect(g_strTransfer_26, g_strRamkaShip, -1, 0, 0, (int)m_backgroundSurface, 0);
    g_ransackPath->GetRectKey(g_strTransfer_27, g_strRectTovar, m_rectTovarCoords, g_uiScaleX, g_uiScaleY);

    m_editShipTovars =
        (RansackTextPanel *)RansackCreateText(g_strTransfer_28, g_strEditShipTovars, (int)m_backgroundSurface, 2,
                                              (int)RansackTransferListNotify, (int)this, m_ui2d);
    m_editShopTovars =
        (RansackTextPanel *)RansackCreateText(g_strTransfer_29, g_strEditShopTovars, (int)m_backgroundSurface, 2,
                                              (int)RansackTransferListNotify, (int)this, m_ui2d);

    sscanf(g_ransackPath->GetKey(g_strTransfer_30, g_strPShipTovarName), g_strFormatInt_62, &m_xShipTovarName);
    m_xShipTovarName = (int)((double)m_xShipTovarName * g_uiScaleX);
    sscanf(g_ransackPath->GetKey(g_strTransfer_31, g_strPShipTovarName1), g_strFormatInt_63, &m_xShipTovarName1);
    m_xShipTovarName1 = (int)((double)m_xShipTovarName1 * g_uiScaleX);
    sscanf(g_ransackPath->GetKey(g_strTransfer_32, g_strPShipPrice), g_strFormatInt_64, &m_xShipPrice);
    m_xShipPrice = (int)((double)m_xShipPrice * g_uiScaleX);
    sscanf(g_ransackPath->GetKey(g_strTransfer_33, g_strPShipOnBoard), g_strFormatInt_65, &m_xShipOnBoard);
    m_xShipOnBoard = (int)((double)m_xShipOnBoard * g_uiScaleX);
    sscanf(g_ransackPath->GetKey(g_strTransfer_34, g_strPShopStore), g_strFormatInt_66, &m_xShopStore);
    m_xShopStore = (int)((double)m_xShopStore * g_uiScaleX);
    sscanf(g_ransackPath->GetKey(g_strTransfer_35, g_strPShopBuyPrice), g_strFormatInt_67, &m_xShopBuyPrice);
    m_xShopBuyPrice = (int)((double)m_xShopBuyPrice * g_uiScaleX);
    sscanf(g_ransackPath->GetKey(g_strTransfer_36, g_strPShopBalance), g_strFormatInt_68, &m_xShopBalance);
    m_xShopBalance = (int)((double)m_xShopBalance * g_uiScaleX);

    strcpy(m_moneyFormat, g_strRansackMoneyFound);
    g_ransackPath->ResolveTemplate(m_moneyFormat);
    strcpy(m_itemFormat, g_strRansackItemFound);
    g_ransackPath->ResolveTemplate(m_itemFormat);
    strcpy(m_moreItemFormat, g_strRansackMoreItemFound);
    g_ransackPath->ResolveTemplate(m_moreItemFormat);

    RansackIdf goodsIdf;
    RansackIdf islandsIdf;
    if (goodsIdf.Open(g_strResourceWorldsGoodsIdf) && islandsIdf.Open(g_strResourceWorldsIslandsXIdf_2))
    {
        RANSACK_TRANSFER_LOCALE_OVERLAY *locale = TransferLocaleOverlay(g_gameInfo);
        RANSACK_TRANSFER_SHIP_OVERLAY *ownShip = TransferShipOverlay(g_ownShip);
        int classMask = 0;
        if (strlen(ownShip->m_islandName))
        {
            int islandIndex = islandsIdf.FindRecord(g_strName_8, ownShip->m_islandName);
            if (islandIndex >= 0)
            {
                strcpy(Buffer, islandsIdf.GetField(islandIndex, g_strType_5));
                int bit = 0;
                while (strlen(Buffer))
                {
                    if (Buffer[strlen(Buffer) - 1] != '0')
                        classMask += 1 << bit;
                    ++bit;
                    Buffer[strlen(Buffer) - 1] = 0;
                }
            }
        }

        m_itemCount = 0;
        int loaded = 0;
        char imageName[256];
        for (int index = 0; index < 32; ++index)
        {
            const char *itemName = goodsIdf.GetField(index, g_strName_9);
            if (!itemName)
                break;
            RANSACK_TRANSFER_ITEM *item = &m_items[index];
            strcpy(item->m_name, itemName);
            const char *filename = goodsIdf.GetField(index, g_strFilename_9);
            sprintf(Buffer, g_strResourceTextsGoodsGoodsTxt, locale->m_language, filename);
            sprintf(imageName, g_strGoodsGoodsS64Tga, filename);
            int classValue = 0;
            sscanf(goodsIdf.GetField(index, g_strClass_7), g_strFormatInt_69, &classValue);
            RansackReadFile(Buffer, item->m_description, 0x200);
            sprintf(Buffer, g_strResourceTextsGoodsGoodsNme, locale->m_language, filename);
            RansackReadFile(Buffer, item->m_name, 0x40);
            int parsedPrice = 0;
            sscanf(goodsIdf.GetField(index, g_strPrice_2), g_strFormatInt_70, &parsedPrice);
            int roll = (rand() % 2) ? (rand() % 20) : 0;
            m_itemPrices[index * 2] = roll;
            item->m_classMask = classMask & classValue;
            item->m_image = RansackLoadImage(imageName, g_emptyGoodsPrefix);
            sscanf(goodsIdf.GetField(index, g_strType_6), g_strFormatInt_71, &item->m_type);
            sscanf(goodsIdf.GetField(index, g_strParams_2), g_strFormatInt5_3, &item->m_params[0], &item->m_params[1],
                   &item->m_params[2], &item->m_params[3], &item->m_params[4]);
            sscanf(goodsIdf.GetField(index, g_strWeight_3), g_strFormatInt_72, &item->m_weight);
            ++loaded;
        }
        goodsIdf.Close();
        islandsIdf.Close();
        m_itemCount = loaded;
        m_weightItemCount = loaded;
        m_scrollBox = (RansackEditBox *)RansackCreateTextBox(g_strTransfer_37, g_strScrollTovar,
                                                             reinterpret_cast<void *>(m_backgroundSurface), m_ui2d, 0,
                                                             &m_scrollLayout, (int)RansackNoopCallback, (int)this);
        m_scrollBox->SetScrollRange(0, 3, m_itemCount);
        m_scrollBox->SetPageSize(m_editShipTovars->m_visibleLines);
        m_selectedIndex = m_scrollBox->m_scrollMin;
        m_selectionLocked = -1;
        m_editShipName =
            (RansackTextPanel *)RansackCreateText(g_strTransfer_38, g_strEditShipName, (int)m_backgroundSurface, 0,
                                                  (int)RansackTransferEditNotify, (int)this, m_ui2d);
        m_editShopName =
            (RansackTextPanel *)RansackCreateText(g_strTransfer_39, g_strEditShopName, (int)m_backgroundSurface, 0,
                                                  (int)RansackTransferEditNotify, (int)this, m_ui2d);
        m_editShipDesc =
            (RansackTextPanel *)RansackCreateText(g_strTransfer_40, g_strEditShipSName, (int)m_backgroundSurface, 0,
                                                  (int)RansackTransferShipDescNotify, (int)this, m_ui2d);
        m_editShopDesc =
            (RansackTextPanel *)RansackCreateText(g_strTransfer_41, g_strEditShopSName, (int)m_backgroundSurface, 0,
                                                  (int)RansackTransferShopDescNotify, (int)this, m_ui2d);
        g_ransackPath->GetRectKey(g_strTransfer_42, g_strRect0, m_rect0Coords, g_uiScaleX, g_uiScaleY);
        g_ransackPath->GetRectKey(g_strTransfer_43, g_strRect1, m_rect1Coords, g_uiScaleX, g_uiScaleY);
        for (int i = 0; i < 10; ++i)
        {
            sprintf(Buffer, g_strFormatTD, i);
            g_ransackPath->GetKeyInto(g_strTransfer_44, Buffer, m_typeFormats[i]);
        }
        RECT oneByOne;
        oneByOne.left = 0;
        oneByOne.top = 0;
        oneByOne.right = 1;
        oneByOne.bottom = 1;
        m_pixelSurface = RansackCreateSurface(&oneByOne);
        unk_E89C = 0;
        unk_E898 = 0;
        unk_E894 = 0;
    }
    return 0;
}

// 0x100093E0
RansackFont *RansackTransfer::Render()
{
    char *fontName = m_editShipTovars->m_fontName;
    int outWidth = 0;
    int outHeight = 0;
    RECT rc = {0, 0, 0, 0};
    g_ransackFont->m_hasAvg = 1;
    g_ransackFont->m_avgR = 160;
    g_ransackFont->m_avgG = 129;
    g_ransackFont->m_avgB = 95;
    RansackMeasureText(g_ransackFont, fontName, m_editShipTovars->m_fontSize, 1, g_strWICKED, &outWidth, &outHeight);
    rc.right = (LONG)(g_uiScaleX * 800.0f);
    rc.bottom = (LONG)(outHeight * (m_itemCount + 1));
    if (m_titleSurface >= 0)
        g_api2d->ReleaseSprite((dword)m_titleSurface);
    m_titleSurface = (int)g_api2d->CreateSprite(&rc);
    if (m_itemCount > 0)
    {
        for (int i = 0; i < m_itemCount; ++i)
        {
            int rowY = outHeight * i;
            RansackDrawText(g_ransackFont, fontName, m_editShipTovars->m_fontSize, m_titleSurface, m_xShipTovarName,
                            rowY, 0, 1, m_editShipTovars->m_color, m_items[i].m_name);
            RansackDrawText(g_ransackFont, fontName, m_editShipTovars->m_fontSize, m_titleSurface, m_xShipTovarName1,
                            rowY, 2, 1, m_editShipTovars->m_color, m_items[i].m_name);
            RansackDrawText(g_ransackFont, fontName, m_editShipTovars->m_fontSize, m_titleSurface, m_xShipOnBoard, rowY,
                            2, 1, m_editShipTovars->m_color, g_strFormatInt_73,
                            TransferShipOverlay(g_ownShip)->m_goods[i]);
            RansackDrawText(g_ransackFont, fontName, m_editShipTovars->m_fontSize + 2, m_titleSurface, m_xShopStore,
                            rowY, 2, 1, m_editShipTovars->m_color, g_strFormatInt_74,
                            TransferShipOverlay(g_targetShip)->m_goods[i]);
        }
    }
    m_editDesc->SetText(m_items[m_selectedIndex].m_description);
    g_ransackFont->m_hasAvg = 1;
    return g_ransackFont;
}

// 0x10009610
int RansackTransfer::UpdateRow(int itemIndex, int)
{
    int fontSize = m_editShipTovars->m_fontSize;
    char *fontName = m_editShipTovars->m_fontName;
    int outWidth = 0;
    int outHeight = 0;
    RansackMeasureText(g_ransackFont, fontName, fontSize, 1, g_strDigits, &outWidth, &outHeight);
    RECT surfaceRect;
    g_api2d->GetSpriteRect((dword)m_pixelSurface, &surfaceRect);
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = (LONG)outWidth;
    rc.bottom = (LONG)outHeight;
    OffsetRect(&rc, m_xShipOnBoard - outWidth, itemIndex * outHeight);
    g_api2d->DrawSpriteBlend(0, (dword)m_titleSurface, (dword)m_pixelSurface, &rc, &surfaceRect, 0);
    rc.left = 0;
    rc.top = 0;
    rc.right = (LONG)outWidth;
    rc.bottom = (LONG)outHeight;
    OffsetRect(&rc, m_xShopStore - outWidth, itemIndex * outHeight);
    g_api2d->DrawSpriteBlend(0, (dword)m_titleSurface, (dword)m_pixelSurface, &rc, &surfaceRect, 0);
    int textSize = fontSize + 2;
    RansackDrawText(g_ransackFont, fontName, textSize, m_titleSurface, m_xShipOnBoard, itemIndex * outHeight, 2, 1,
                    m_editShipTovars->m_color, g_strFormatInt_75, TransferShipOverlay(g_ownShip)->m_goods[itemIndex]);
    return (int)RansackDrawText(g_ransackFont, fontName, textSize, m_titleSurface, m_xShopStore, itemIndex * outHeight,
                                2, 1, m_editShipTovars->m_color, g_strFormatInt_76,
                                TransferShipOverlay(g_targetShip)->m_goods[itemIndex]);
}

// 0x100097D0
int RansackTransfer::RenderList()
{
    RansackBlitScaled((int)m_screenSurface, (int)m_backgroundSurface, &m_editShipTovars->m_rect, 0, 0, 0);
    RansackBlitScaled((int)m_screenSurface, (int)m_backgroundSurface, &m_editShopTovars->m_rect, 0, 0, 0);
    RECT titleRect;
    g_api2d->GetSpriteRect((dword)m_titleSurface, &titleRect);
    RansackTextPanel *panel = m_editShipTovars;
    int fontSize = panel->m_fontSize;
    char *fontName = panel->m_fontName;
    int outWidth = 0;
    int outHeight = 0;
    RansackMeasureText(g_ransackFont, fontName, fontSize, 1, g_strWICKED_2, &outWidth, &outHeight);
    UI_TEXT_PANEL_STATE *panelState = reinterpret_cast<UI_TEXT_PANEL_STATE *>(panel);
    int row = m_scrollBox->m_scrollPos;
    while (row < m_scrollBox->m_scrollPos + panel->m_visibleLines)
    {
        if (row < m_itemCount)
        {
            int rowY = panel->m_rect.top + (row - m_scrollBox->m_scrollPos) * outHeight;
            if (row == m_selectedIndex)
            {
                RECT highlight;
                highlight.left = m_editShipTovars->m_rect.left;
                highlight.top = (LONG)rowY;
                highlight.right = m_editShipTovars->m_rect.right;
                highlight.bottom = (LONG)(rowY + outHeight);
                RansackBlitRect((int)m_screenSurface, (int)g_shadowImage, &highlight, 0);
                highlight.left = m_editShopTovars->m_rect.left;
                highlight.top = (LONG)rowY;
                highlight.right = m_editShopTovars->m_rect.right;
                highlight.bottom = (LONG)(rowY + outHeight);
                RansackBlitRect((int)m_screenSurface, (int)g_shadowImage, &highlight, 0);
            }
            UI_TEXT_PANEL_STATE *shipPanel = reinterpret_cast<UI_TEXT_PANEL_STATE *>(m_editShipTovars);
            COLORREF color = TransferShipOverlay(g_ownShip)->m_goods[row] ? shipPanel->color : shipPanel->shadowColor;
            RansackDrawText(g_ransackFont, fontName, fontSize, (int)m_screenSurface, m_xShipTovarName, rowY, 0, 1,
                            color, m_items[row].m_name);
            color = TransferShipOverlay(g_targetShip)->m_goods[row] ? shipPanel->color : shipPanel->shadowColor;
            RansackDrawText(g_ransackFont, fontName, fontSize, (int)m_screenSurface, m_xShipTovarName1, rowY, 2, 1,
                            color, m_items[row].m_name);
            RansackDrawText(g_ransackFont, fontName, fontSize + 2, (int)m_screenSurface, m_xShipOnBoard, rowY, 2, 1,
                            panelState->color, g_strFormatInt_77, TransferShipOverlay(g_ownShip)->m_goods[row]);
            RansackDrawText(g_ransackFont, fontName, fontSize + 2, (int)m_screenSurface, m_xShopStore, rowY, 2, 1,
                            panelState->color, g_strFormatInt_78, TransferShipOverlay(g_targetShip)->m_goods[row]);
        }
        ++row;
    }
    if (m_selectedIndex >= 0)
        RansackBlitRectOffset((int)m_screenSurface, m_items[m_selectedIndex].m_image, &m_rectTovar, 0, 0, 0);
    m_slots[1].widget->GetCallback();
    m_slots[2].widget->GetCallback();
    m_redraw = 1;
    return 0;
}

// 0x10009B00 (slot 5)
int RansackTransfer::MouseMove(int delta)
{
    POINT pt;
    RansackGetCursor(&pt);
    if (m_prevHover != m_hover)
        m_prevHover = m_hover;
    BOOL upEnabled = 1;
    if (m_selectedIndex == m_scrollBox->m_scrollMin)
        upEnabled = 0;
    m_slots[8].widget->SetEnabledState(upEnabled);
    m_slots[10].widget->SetEnabledState(upEnabled);
    BOOL downEnabled = 1;
    if (m_selectedIndex == m_scrollBox->m_scrollMax - 1)
        downEnabled = 0;
    m_slots[9].widget->SetEnabledState(downEnabled);
    m_slots[11].widget->SetEnabledState(downEnabled);
    m_ui2d->ProcessEvent(&pt, 275, delta, 0);
    return 1;
}

// 0x10009BC0 (slot 7)
BOOL RansackTransfer::OnNotify(void *message)
{
    if (!message)
        return 0;
    MESSAGE_HEAD head = *static_cast<const MESSAGE_HEAD *>(message);
    if (head.type == 23)
    {
        g_api->SetupCursor(1, 0);
        Render();
        m_refresh = 1;
    }
    return 1;
}

// 0x10009C20 (slot 6)
int RansackTransfer::Input(int event, int wParam, int lParam)
{
    POINT pt;
    RansackGetCursor(&pt);
    if (event == 256 || event == 522)
    {
        if (event == 522)
        {
            int wheel = (short)(wParam >> 16);
            int steps = (int)((double)wheel * 0.0083333338f);
            int count = abs(steps);
            if (count > 0)
            {
                int key = steps <= 0 ? 40 : 38;
                do
                {
                    Input(256, key, 0);
                    --count;
                } while (count);
            }
        }
        switch (wParam)
        {
            case 27:
                RansackSwitchScreen(15);
                break;
            case 37:
                AdjustItem(1, m_selectedIndex);
                break;
            case 38:
                if (m_selectedIndex > m_scrollBox->m_scrollMin)
                {
                    int oldScroll = m_scrollBox->m_scrollPos;
                    --m_selectedIndex;
                    if (m_selectedIndex < oldScroll)
                        m_scrollBox->SetScrollPos(oldScroll - 1);
                    SelectItem(m_selectedIndex);
                }
                break;
            case 39:
                AdjustItem(-1, m_selectedIndex);
                break;
            case 40:
                if (m_selectedIndex < m_itemCount - 1)
                {
                    int oldScroll = m_scrollBox->m_scrollPos;
                    int pageSize = m_scrollBox->m_pageSize;
                    ++m_selectedIndex;
                    if (m_selectedIndex >= oldScroll + pageSize)
                        m_scrollBox->SetScrollPos(oldScroll + 1);
                    SelectItem(m_selectedIndex);
                }
                break;
            default:
                break;
        }
    }
    m_ui2d->ProcessEvent(&pt, event, wParam, lParam);
    return 1;
}

// 0x10009DC0
int RansackTransfer::AdjustItem(int amount, int itemIndex)
{
    int moved = 0;
    int delta = amount * (m_items[itemIndex].m_type == 1 ? 20 : 1);
    if (GetAsyncKeyState(16) < 0)
        delta *= 10;
    int count = 0;
    double limit = fabs((double)delta);
    if (limit > 0.0)
    {
        RANSACK_TRANSFER_SHIP_OVERLAY *ownShip = TransferShipOverlay(g_ownShip);
        RANSACK_TRANSFER_SHIP_OVERLAY *shopShip = TransferShipOverlay(g_targetShip);
        do
        {
            if (delta > 0)
            {
                int available = TransferShipOverlay(g_targetShip)->m_goods[itemIndex];
                if (available > 0)
                {
                    int remaining = available - 1;
                    TransferShipOverlay(g_targetShip)->m_goods[itemIndex] = remaining;
                    TransferShipOverlay(g_ownShip)->m_goods[itemIndex] =
                        TransferShipOverlay(g_ownShip)->m_goods[itemIndex] + 1;
                    ++moved;
                    int total = 0;
                    int itemCount = m_weightItemCount;
                    for (int i = 0; i < itemCount; ++i)
                    {
                        if (m_items[i].m_type != 1)
                            total = m_items[i].m_weight * TransferShipOverlay(g_ownShip)->m_goods[i] + total;
                        else
                            total =
                                (int)(TransferShipOverlay(g_ownShip)->m_goods[i] * (float)m_items[i].m_weight * 0.05f
                                      + total);
                    }
                    if (total > g_worldData->m_ships[(int)g_ownShipIndex].capacity)
                    {
                        TransferShipOverlay(g_targetShip)->m_goods[itemIndex] =
                            TransferShipOverlay(g_targetShip)->m_goods[itemIndex] + 1;
                        TransferShipOverlay(g_ownShip)->m_goods[itemIndex] =
                            TransferShipOverlay(g_ownShip)->m_goods[itemIndex] - 1;
                    }
                }
            }
            else if (delta < 0)
            {
                int available = TransferShipOverlay(g_ownShip)->m_goods[itemIndex];
                if (available > 0)
                {
                    int remaining = available - 1;
                    TransferShipOverlay(g_ownShip)->m_goods[itemIndex] = remaining;
                    TransferShipOverlay(g_targetShip)->m_goods[itemIndex] =
                        TransferShipOverlay(g_targetShip)->m_goods[itemIndex] + 1;
                    --moved;
                    int total = 0;
                    int itemCount = m_weightItemCount;
                    for (int i = 0; i < itemCount; ++i)
                    {
                        if (m_items[i].m_type != 1)
                            total = m_items[i].m_weight * TransferShipOverlay(g_targetShip)->m_goods[i] + total;
                        else
                            total =
                                (int)(TransferShipOverlay(g_targetShip)->m_goods[i] * (float)m_items[i].m_weight * 0.05f
                                      + total);
                    }
                    if (total > g_worldData->m_ships[(int)g_targetShipIndex].capacity)
                    {
                        TransferShipOverlay(g_targetShip)->m_goods[itemIndex] =
                            TransferShipOverlay(g_targetShip)->m_goods[itemIndex] - 1;
                        TransferShipOverlay(g_ownShip)->m_goods[itemIndex] = remaining + 1;
                    }
                }
            }
            ++count;
        } while ((double)count < limit);
    }
    UpdateRow(itemIndex, moved);
    RenderList();
    m_editOurMoney->SetText(TransferIntOverlay(g_goldPtr)->m_value);
    RANSACK_TRANSFER_SHIP_OVERLAY *ownShip = TransferShipOverlay(g_ownShip);
    RANSACK_TRANSFER_SHIP_OVERLAY *shopShip = TransferShipOverlay(g_targetShip);
    int total = 0;
    int itemCount = m_weightItemCount;
    for (int i = 0; i < itemCount; ++i)
    {
        if (m_items[i].m_type != 1)
            total = m_items[i].m_weight * TransferShipOverlay(g_ownShip)->m_goods[i] + total;
        else
            total = (int)(TransferShipOverlay(g_ownShip)->m_goods[i] * (float)m_items[i].m_weight * 0.05f + total);
    }
    m_editOurWeight->SetText(total);
    m_editOurCapacity->SetText(g_worldData->m_ships[(int)g_ownShipIndex].capacity);
    total = 0;
    itemCount = m_weightItemCount;
    for (int j = 0; j < itemCount; ++j)
    {
        if (m_items[j].m_type != 1)
            total = m_items[j].m_weight * TransferShipOverlay(g_targetShip)->m_goods[j] + total;
        else
            total = (int)(TransferShipOverlay(g_targetShip)->m_goods[j] * (float)m_items[j].m_weight * 0.05f + total);
    }
    m_editEnemyWeight->SetText(total);
    return m_editEnemyCapacity->SetText(g_worldData->m_ships[(int)g_targetShipIndex].capacity);
}

// 0x1000A170
int __fastcall RansackTransferButtonNotify(RansackButton *button, RansackTransfer *transfer)
{
    BOOL clicked = button->m_result == 1;
    int dragStep = button->m_dragStep;
    button->m_dragStep = 0;
    button->m_result = 0;
    RansackBlitImage((int)transfer->m_screenSurface,
                     (int)reinterpret_cast<UI_BUTTON_STATE *>(button)->surfaces[button->m_state], button->m_rect.left,
                     button->m_rect.top, 1);
    int result = button->m_state;
    transfer->m_hover = -1;
    if (result == 1)
    {
        int id = button->m_id;
        if (id == 0 || (id > 2 && id <= 4))
            transfer->m_hover = id;
    }
    if (clicked || dragStep != 0)
    {
        switch (button->m_id)
        {
            case 0:
                result = RansackSwitchScreen(15);
                break;
            case 1:
                result = transfer->AdjustItem(dragStep, transfer->m_selectedIndex);
                transfer->m_redraw = 1;
                return result;
            case 2:
                result = transfer->AdjustItem(-dragStep, transfer->m_selectedIndex);
                transfer->m_redraw = 1;
                return result;
            case 5:
                result = RansackSwitchScreen(15);
                break;
            case 7:
                result = (int)g_ownShipIndex;
                if ((int)g_ownShipIndex < 0)
                    break;
                {
                    int capacity = g_worldData->m_ships[(int)g_ownShipIndex].capacity;
                    int index = 3;
                    result = index;
                    if (transfer->m_itemCount > 3)
                    {
                        do
                        {
                            RANSACK_TRANSFER_SHIP_OVERLAY *ownShip = TransferShipOverlay(g_ownShip);
                            int total = 0;
                            int itemCount = transfer->m_weightItemCount;
                            for (int i = 0; i < itemCount; ++i)
                            {
                                if (transfer->m_items[i].m_type == 1)
                                    total = (int)((float)transfer->m_items[i].m_weight * ownShip->m_goods[i] * 0.05f
                                                  + total);
                                else
                                    total = ownShip->m_goods[i] * transfer->m_items[i].m_weight + total;
                            }
                            if (total < capacity)
                            {
                                RANSACK_TRANSFER_SHIP_OVERLAY *shopShip = TransferShipOverlay(g_targetShip);
                                int available = shopShip->m_goods[index];
                                if (available > 0)
                                    transfer->AdjustItem(available, index);
                            }
                            result = index + 1;
                            ++index;
                        } while (index < transfer->m_itemCount);
                    }
                }
                break;
            case 8:
            case 10:
                if (dragStep > 0)
                {
                    do
                    {
                        result = transfer->Input(256, 38, 0);
                    } while (--dragStep);
                    transfer->m_redraw = 1;
                    return result;
                }
                break;
            case 9:
            case 11:
                if (dragStep > 0)
                {
                    do
                    {
                        result = transfer->Input(256, 40, 0);
                    } while (--dragStep);
                    transfer->m_redraw = 1;
                    return result;
                }
                break;
            default:
                break;
        }
    }
    transfer->m_redraw = 1;
    return result;
}

// 0x1000A3D0
int __fastcall RansackTransferEditNotify(RansackTextPanel *panel, RansackTransfer *transfer)
{
    transfer->m_redraw = 1;
    RansackBlitScaled((int)transfer->m_screenSurface, (int)transfer->m_backgroundSurface, &panel->m_rect, 0, 0, 0);
    int top = panel->m_rect.top;
    int lineHeight = 0;
    RansackMeasureText(g_ransackFont, panel->m_fontName, panel->m_fontSize, 1, g_strABCD_3, 0, &lineHeight);
    int lines = panel->m_lineCount;
    int visible = panel->m_visibleLines;
    if (lines > visible)
        lines = visible;
    int yOffset = (int)((panel->m_rect.bottom - lineHeight * lines - top) * 0.5f);
    int result = yOffset;
    int lineIndex = panel->m_topLine;
    if (lineIndex < panel->m_topLine + panel->m_visibleLines)
    {
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                TEXT_LINE *line = &panel->m_lines[lineIndex];
                char destination[256];
                strncpy(destination, line->start, line->count);
                destination[line->count] = 0;
                int x = (int)((panel->m_rect.left + panel->m_rect.right) * 0.5f);
                int y = top + yOffset + lineHeight * (lineIndex - panel->m_topLine);
                RansackDrawText(g_ransackFont, panel->m_fontName, panel->m_fontSize, (int)transfer->m_screenSurface, x,
                                y, 1, 1, panel->m_color, g_strFormatStr_13, destination);
            }
            ++lineIndex;
            result = panel->m_topLine + panel->m_visibleLines;
        } while (lineIndex < result);
    }
    return result;
}

// 0x1000A520
int __fastcall RansackTransferShipDescNotify(RansackTextPanel *panel, RansackTransfer *transfer)
{
    transfer->m_redraw = 1;
    RansackBlitScaled((int)transfer->m_screenSurface, (int)transfer->m_backgroundSurface, &panel->m_rect, 0, 0, 0);
    int top = panel->m_rect.top;
    int lineHeight = 0;
    RansackMeasureText(g_ransackFont, panel->m_fontName, panel->m_fontSize, 1, g_strABCD_4, 0, &lineHeight);
    int lines = panel->m_lineCount;
    int visible = panel->m_visibleLines;
    if (lines > visible)
        lines = visible;
    int yOffset = (int)((panel->m_rect.bottom - lineHeight * lines - top) * 0.5f);
    int result = yOffset;
    int lineIndex = panel->m_topLine;
    if (lineIndex < panel->m_topLine + panel->m_visibleLines)
    {
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                TEXT_LINE *line = &panel->m_lines[lineIndex];
                char destination[256];
                strncpy(destination, line->start, line->count);
                destination[line->count] = 0;
                int y = top + yOffset + lineHeight * (lineIndex - panel->m_topLine);
                RansackDrawText(g_ransackFont, panel->m_fontName, panel->m_fontSize, (int)transfer->m_screenSurface,
                                panel->m_rect.left, y, 0, 1, panel->m_color, g_strFormatStr_14, destination);
            }
            ++lineIndex;
            result = panel->m_topLine + panel->m_visibleLines;
        } while (lineIndex < result);
    }
    return result;
}

// 0x1000A660
int __fastcall RansackTransferShopDescNotify(RansackTextPanel *panel, RansackTransfer *transfer)
{
    transfer->m_redraw = 1;
    RansackBlitScaled((int)transfer->m_screenSurface, (int)transfer->m_backgroundSurface, &panel->m_rect, 0, 0, 0);
    int top = panel->m_rect.top;
    int lineHeight = 0;
    RansackMeasureText(g_ransackFont, panel->m_fontName, panel->m_fontSize, 1, g_strABCD_5, 0, &lineHeight);
    int lines = panel->m_lineCount;
    int visible = panel->m_visibleLines;
    if (lines > visible)
        lines = visible;
    int yOffset = (int)((panel->m_rect.bottom - lineHeight * lines - top) * 0.5f);
    int result = panel->m_topLine + visible;
    int lineIndex = panel->m_topLine;
    if (lineIndex < panel->m_topLine + panel->m_visibleLines)
    {
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                TEXT_LINE *line = &panel->m_lines[lineIndex];
                char destination[256];
                strncpy(destination, line->start, line->count);
                destination[line->count] = 0;
                int y = top + yOffset + lineHeight * (lineIndex - panel->m_topLine);
                result = (int)RansackDrawText(g_ransackFont, panel->m_fontName, panel->m_fontSize,
                                              (int)transfer->m_screenSurface, panel->m_rect.right, y, 2, 1,
                                              panel->m_color, g_strFormatStr_15, destination);
            }
            ++lineIndex;
        } while (lineIndex < panel->m_topLine + panel->m_visibleLines);
    }
    return result;
}

// 0x1000A7A0
void __fastcall RansackNoopCallback(void *)
{
}

// 0x1000A870
int __fastcall RansackTransferListNotify(RansackTextPanel *panel, RansackTransfer *transfer)
{
    int result = panel->m_result;
    if (result == 100)
    {
        result = panel->m_clickLine + transfer->m_scrollBox->m_scrollPos;
        if (result < transfer->m_itemCount && result >= 0 && panel->m_clickLine < transfer->m_scrollBox->m_pageSize
            && transfer->m_selectedIndex != result)
            result = transfer->SelectItem(result);
    }
    return result;
}

// 0x10008DF0 (slot 1)
void RansackTransfer::Show()
{
    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    RansackBlitImage((int)m_screenSurface, (int)m_backgroundSurface, 0, 0, 0);
    m_editShipName->SetText(g_emptyShipName);
    m_editShopName->SetText(g_emptyShopName);
    m_editShipName->SetText(TransferShipOverlay(g_ownShip)->m_displayName);
    char Buffer[256];
    char Source[256];
    if ((int)g_ownShipIndex >= 0)
    {
        sprintf(Buffer, g_strResourceTextsGoodsShipsNme_2, TransferLocaleOverlay(g_gameInfo)->m_language,
                g_worldData->m_ships[(int)g_ownShipIndex].filename);
        RansackReadFile(Buffer, Source, 0x100);
        m_editShipDesc->SetText(Source);
    }
    m_editShopName->SetText(TransferShipOverlay(g_targetShip)->m_displayName);
    if ((int)g_targetShipIndex >= 0)
    {
        sprintf(Buffer, g_strResourceTextsGoodsShipsNme_3, TransferLocaleOverlay(g_gameInfo)->m_language,
                g_worldData->m_ships[(int)g_targetShipIndex].filename);
        RansackReadFile(Buffer, Source, 0x100);
        m_editShopDesc->SetText(Source);
    }
    Render();
    m_editOurMoney->SetText(TransferIntOverlay(g_goldPtr)->m_value);
    RANSACK_TRANSFER_SHIP_OVERLAY *ownShip = TransferShipOverlay(g_ownShip);
    int total = 0;
    int itemCount = m_weightItemCount;
    for (int i = 0; i < itemCount; ++i)
    {
        if (m_items[i].m_type != 1)
            total = m_items[i].m_weight * TransferShipOverlay(g_ownShip)->m_goods[i] + total;
        else
            total = (int)(TransferShipOverlay(g_ownShip)->m_goods[i] * (float)m_items[i].m_weight * 0.05f + total);
    }
    m_editOurWeight->SetText(total);
    m_editOurCapacity->SetText(g_worldData->m_ships[(int)g_ownShipIndex].capacity);
    RANSACK_TRANSFER_SHIP_OVERLAY *shopShip = TransferShipOverlay(g_targetShip);
    total = 0;
    itemCount = m_weightItemCount;
    for (int j = 0; j < itemCount; ++j)
    {
        if (m_items[j].m_type != 1)
            total = m_items[j].m_weight * TransferShipOverlay(g_targetShip)->m_goods[j] + total;
        else
            total = (int)(TransferShipOverlay(g_targetShip)->m_goods[j] * (float)m_items[j].m_weight * 0.05f + total);
    }
    m_editEnemyWeight->SetText(total);
    m_editEnemyCapacity->SetText(g_worldData->m_ships[(int)g_targetShipIndex].capacity);
    g_targetShipIndex = (dword)RansackFindShipIndex(g_targetShip);
    SelectItem(m_selectedIndex);
    RenderList();
    m_ui2d->SetModal(0);
    m_ui2d->Reset();
    m_redraw = 1;
}

// 0x100090E0 (slot 4)
int RansackTransfer::Update()
{
    if (m_refresh)
    {
        RansackBlitImage((int)m_screenSurface, (int)m_backgroundSurface, 0, 0, 0);
        RenderList();
        m_editOurMoney->SetText(TransferIntOverlay(g_goldPtr)->m_value);
        int total = 0;
        int itemCount = m_weightItemCount;
        for (int i = 0; i < itemCount; ++i)
        {
            if (m_items[i].m_type == 1)
                total = (int)((float)m_items[i].m_weight * TransferShipOverlay(g_ownShip)->m_goods[i] * 0.05f + total);
            else
                total = TransferShipOverlay(g_ownShip)->m_goods[i] * m_items[i].m_weight + total;
        }
        m_editOurWeight->SetText(total);
        m_editOurCapacity->SetText(g_worldData->m_ships[(int)g_ownShipIndex].capacity);
        total = 0;
        itemCount = m_weightItemCount;
        for (int j = 0; j < itemCount; ++j)
        {
            if (m_items[j].m_type == 1)
                total =
                    (int)((float)m_items[j].m_weight * TransferShipOverlay(g_targetShip)->m_goods[j] * 0.05f + total);
            else
                total = TransferShipOverlay(g_targetShip)->m_goods[j] * m_items[j].m_weight + total;
        }
        m_editEnemyWeight->SetText(total);
        m_editEnemyCapacity->SetText(g_worldData->m_ships[(int)g_targetShipIndex].capacity);
        m_ui2d->Reset();
        m_redraw = 1;
        m_refresh = 0;
    }
    if (m_showFoundFlag)
    {
        if (g_targetShip)
        {
            char Buffer[512];
            char foundText[256];
            sprintf(Buffer, m_moneyFormat, TransferShipOverlay(g_targetShip)->m_money);
            int ownMoney = TransferShipOverlay(g_ownShip)->m_money;
            int shopMoney = TransferShipOverlay(g_targetShip)->m_money;
            TransferShipOverlay(g_targetShip)->m_money = 0;
            TransferShipOverlay(g_ownShip)->m_money = shopMoney + ownMoney;
            int first = 1;
            for (int i = 0; i < 127; ++i)
            {
                if (TransferShipOverlay(g_targetShip)->m_itemFlags[i] != 0
                    && TransferShipOverlay(g_ownShip)->m_itemFlags[i] <= 0)
                {
                    memcpy(&Buffer[strlen(Buffer)], &g_itemSeparator, sizeof(word));
                    const char *fmt = first ? m_itemFormat : m_moreItemFormat;
                    sprintf(foundText, fmt, g_worldData->m_items[i + 1].name);
                    strcat(Buffer, foundText);
                    first = 0;
                    TransferShipOverlay(g_ownShip)->m_itemFlags[i] = 1;
                    TransferShipOverlay(g_targetShip)->m_itemFlags[i] = 0;
                }
            }
            memcpy(&Buffer[strlen(Buffer)], &g_itemTerminator, sizeof(word));
            RansackWindow *window = static_cast<RansackWindow *>(g_dialogWindow);
            window->OpenDialog((int)m_screenSurface, Buffer, 0, 4, 0);
        }
        m_showFoundFlag = 0;
    }
    if (m_redraw)
        RansackBlit((int)m_screenSurface, (int)m_offsetX, (int)m_offsetY, 0);
    m_redraw = 0;
    return 1;
}
