#include "RANSACK.h"
#include "ui_types.h"
#include "RANSACK_win.h"
#include "RANSACK_uifw.h"
#include "RANSACK_2d.h"
#include "RANSACK_widget.h"
#include "RANSACK_path.h"
#include "idf_reader.h"
#include "RANSACK_data.h"
#include "RANSACK_trans.h"

// Implemented in b_layout.cpp and the entity translation unit.
void __fastcall RansackLoadLayoutRect(const char *app, const char *key, int id, int dx, int dy, int image, RECT *out);
int __fastcall RansackSwitchScreen(int index);

static __inline PLAYER *TransferShipPlayer(void *object)
{
    return static_cast<PLAYER *>(object);
}

static __inline RANSACK_TRANSFER_ISLAND_OVERLAY *TransferIslandOverlay(void *object)
{
    return static_cast<RANSACK_TRANSFER_ISLAND_OVERLAY *>(object);
}

static __inline ENGINE_CONFIG *TransferLocaleOverlay(ENGINE_CONFIG *address)
{
    return address;
}

static __inline RANSACK_TRANSFER_INT_OVERLAY *TransferIntOverlay(int *address)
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
    UI_2D *d = m_ui2d;
    if (d)
    {
        d->~UI_2D();
        operator delete(d);
    }
}

// 0x10008160 (slot 0)
void RansackTransfer::Create()
{
    m_ui2d = new UI_2D(g_api, 0);
    m_backgroundSurface = RansackLoadImage(g_ransackPath->GetKey(g_strTransfer_3, g_strBackground_3), g_pathPrefix);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);
    m_screenRect = *reinterpret_cast<RECT *>(&g_screenLeft);
    m_screenSurface = RansackCreateSurface(&m_screenRect);
    int secondSurface = RansackCreateSurface(&m_screenRect);
    RansackBlitRect(secondSurface, m_backgroundSurface, reinterpret_cast<RECT *>(&g_screenLeft), 0);
    m_backgroundSurface = secondSurface;
    m_showFoundFlag = 1;
    RansackParseFormat(g_strTransfer_4, g_strTitle0_2, m_backgroundSurface, &m_titles[63]);

    char Buffer[256];
    for (int i = 1; i < 64; ++i)
    {
        sprintf(Buffer, g_strTitleD_2, i);
        if (!RansackParseFormat(g_strTransfer_5, Buffer, m_backgroundSurface, &m_titles[i - 1]))
            break;
    }

    RansackCreateButton(g_strTransfer_6, g_strLbWOnboard, m_backgroundSurface, 3, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[3], m_ui2d);
    UI_BUTTON_STATE *buttonState = reinterpret_cast<UI_BUTTON_STATE *>(m_slots[3].widget);
    memset(buttonState->surfaces, 0xFF, sizeof(buttonState->surfaces));
    RansackCreateButton(g_strTransfer_7, g_strLbWAllowed, m_backgroundSurface, 4, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[4], m_ui2d);
    buttonState = reinterpret_cast<UI_BUTTON_STATE *>(m_slots[4].widget);
    memset(buttonState->surfaces, 0xFF, sizeof(buttonState->surfaces));
    RansackCreateButton(g_strTransfer_8, g_strLbExit_2, m_backgroundSurface, 0, 0, 15, (int)RansackTransferButtonNotify,
                        (int)this, &m_slots[0], m_ui2d);
    RansackCreateButton(g_strTransfer_9, g_strLbLeft, m_backgroundSurface, 1, 0, 31, (int)RansackTransferButtonNotify,
                        (int)this, &m_slots[1], m_ui2d);
    RansackCreateButton(g_strTransfer_10, g_strLbRight, m_backgroundSurface, 2, 0, 31, (int)RansackTransferButtonNotify,
                        (int)this, &m_slots[2], m_ui2d);
    RansackCreateButton(g_strTransfer_11, g_strLbShips, m_backgroundSurface, 5, 0, 15, (int)RansackTransferButtonNotify,
                        (int)this, &m_slots[5], m_ui2d);
    RansackCreateButton(g_strTransfer_12, g_strLbLoadAll, m_backgroundSurface, 7, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[7], m_ui2d);
    RansackCreateButton(g_strTransfer_13, g_strLbTovarUp, m_backgroundSurface, 8, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[8], m_ui2d);
    RansackCreateButton(g_strTransfer_14, g_strLbTovarDown, m_backgroundSurface, 9, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[9], m_ui2d);
    RansackCreateButton(g_strTransfer_15, g_strLbTovarUp1, m_backgroundSurface, 10, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[10], m_ui2d);
    RansackCreateButton(g_strTransfer_16, g_strLbTovarDown1, m_backgroundSurface, 11, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this, &m_slots[11], m_ui2d);

    m_editDesc = (CEdit *)RansackCreateText(g_strTransfer_17, g_strEditDesc_2, m_backgroundSurface, 1,
                                            (int)RansackTransferEditNotify, (int)this, m_ui2d);
    m_editChars = (CEdit *)RansackCreateText(g_strTransfer_18, g_strEditChars, m_backgroundSurface, 2,
                                             (int)RansackTransferEditNotify, (int)this, m_ui2d);
    m_editOurMoney = (CEdit *)RansackCreateText(g_strTransfer_19, g_strEditOurMoney, m_backgroundSurface, 3,
                                                (int)RansackTransferEditNotify, (int)this, m_ui2d);
    m_editOurWeight = (CEdit *)RansackCreateText(g_strTransfer_20, g_strEditOurWeight, m_backgroundSurface, 3,
                                                 (int)RansackTransferEditNotify, (int)this, m_ui2d);
    m_editOurCapacity = (CEdit *)RansackCreateText(g_strTransfer_21, g_strEditOurCapacity, m_backgroundSurface, 3,
                                                   (int)RansackTransferEditNotify, (int)this, m_ui2d);
    m_editEnemyWeight = (CEdit *)RansackCreateText(g_strTransfer_22, g_strEditEnemyWeight, m_backgroundSurface, 3,
                                                   (int)RansackTransferEditNotify, (int)this, m_ui2d);
    m_editEnemyCapacity = (CEdit *)RansackCreateText(g_strTransfer_23, g_strEditEnemyCapacity, m_backgroundSurface, 3,
                                                     (int)RansackTransferEditNotify, (int)this, m_ui2d);

    RansackLoadLayoutRect(g_strTransfer_24, g_strRamka_2, -1, 0, 0, m_backgroundSurface, 0);
    RansackLoadLayoutRect(g_strTransfer_25, g_strRamkaTavern, -1, 0, 0, m_backgroundSurface, 0);
    RansackLoadLayoutRect(g_strTransfer_26, g_strRamkaShip, -1, 0, 0, m_backgroundSurface, 0);
    g_ransackPath->GetRectKey(g_strTransfer_27, g_strRectTovar, m_rectTovarCoords, g_uiScaleX, g_uiScaleY);

    m_editShipTovars = (CEdit *)RansackCreateText(g_strTransfer_28, g_strEditShipTovars, m_backgroundSurface, 2,
                                                  (int)RansackTransferListNotify, (int)this, m_ui2d);
    m_editShopTovars = (CEdit *)RansackCreateText(g_strTransfer_29, g_strEditShopTovars, m_backgroundSurface, 2,
                                                  (int)RansackTransferListNotify, (int)this, m_ui2d);

    sscanf(g_ransackPath->GetKey(g_strTransfer_30, g_strPShipTovarName), g_strFormatInt_62, &m_xShipTovarName);
    m_xShipTovarName = (int)(m_xShipTovarName * g_uiScaleX);
    sscanf(g_ransackPath->GetKey(g_strTransfer_31, g_strPShipTovarName1), g_strFormatInt_63, &m_xShipTovarName1);
    m_xShipTovarName1 = (int)(m_xShipTovarName1 * g_uiScaleX);
    sscanf(g_ransackPath->GetKey(g_strTransfer_32, g_strPShipPrice), g_strFormatInt_64, &m_xShipPrice);
    m_xShipPrice = (int)(m_xShipPrice * g_uiScaleX);
    sscanf(g_ransackPath->GetKey(g_strTransfer_33, g_strPShipOnBoard), g_strFormatInt_65, &m_xShipOnBoard);
    m_xShipOnBoard = (int)(m_xShipOnBoard * g_uiScaleX);
    sscanf(g_ransackPath->GetKey(g_strTransfer_34, g_strPShopStore), g_strFormatInt_66, &m_xShopStore);
    m_xShopStore = (int)(m_xShopStore * g_uiScaleX);
    sscanf(g_ransackPath->GetKey(g_strTransfer_35, g_strPShopBuyPrice), g_strFormatInt_67, &m_xShopBuyPrice);
    m_xShopBuyPrice = (int)(m_xShopBuyPrice * g_uiScaleX);
    sscanf(g_ransackPath->GetKey(g_strTransfer_36, g_strPShopBalance), g_strFormatInt_68, &m_xShopBalance);
    m_xShopBalance = (int)(m_xShopBalance * g_uiScaleX);

    strcpy(m_moneyFormat, g_strRansackMoneyFound);
    g_ransackPath->ResolveTemplate(m_moneyFormat);
    strcpy(m_itemFormat, g_strRansackItemFound);
    g_ransackPath->ResolveTemplate(m_itemFormat);
    strcpy(m_moreItemFormat, g_strRansackMoreItemFound);
    g_ransackPath->ResolveTemplate(m_moreItemFormat);

    IDF goodsIdf;
    IDF islandsIdf;
    if (goodsIdf.Open(g_strResourceWorldsGoodsIdf) && islandsIdf.Open(g_strResourceWorldsIslandsXIdf_2))
    {
        int bit = 0;
        int classMask = 0;
        if (strlen(TransferIslandOverlay(g_ownShip)->m_islandName))
        {
            int islandIndex = islandsIdf.FindRecord(g_strName_8, TransferIslandOverlay(g_ownShip)->m_islandName);
            if (islandIndex >= 0)
            {
                strcpy(Buffer, islandsIdf.FindField(islandIndex, g_strType_5));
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
        int itemIndex = 0;
        char imageName[256];
        for (; itemIndex < 32; ++itemIndex)
        {
            const char *itemName = goodsIdf.FindField(itemIndex, g_strName_9);
            if (!itemName)
                break;
            strcpy(m_items[itemIndex].m_name, itemName);
            const char *filename = goodsIdf.FindField(itemIndex, g_strFilename_9);
            sprintf(Buffer, g_strResourceTextsGoodsGoodsTxt, TransferLocaleOverlay(g_gameInfo)->language, filename);
            sprintf(imageName, g_strGoodsGoodsS64Tga, filename);
            int classValue;
            sscanf(goodsIdf.FindField(itemIndex, g_strClass_7), g_strFormatInt_69, &classValue);
            RansackReadFile(Buffer, m_items[itemIndex].m_description, 0x200);
            sprintf(Buffer, g_strResourceTextsGoodsGoodsNme, TransferLocaleOverlay(g_gameInfo)->language, filename);
            RansackReadFile(Buffer, m_items[itemIndex].m_name, 0x40);
            int parsedPrice;
            sscanf(goodsIdf.FindField(itemIndex, g_strPrice_2), g_strFormatInt_70, &parsedPrice);
            int roll = (rand() % 2) ? (rand() % 20) : 0;
            m_itemPrices[itemIndex * 2] = roll;
            m_items[itemIndex].m_classMask = classMask & classValue;
            m_items[itemIndex].m_image = RansackLoadImage(imageName, g_emptyGoodsPrefix);
            sscanf(goodsIdf.FindField(itemIndex, g_strType_6), g_strFormatInt_71, &m_items[itemIndex].m_type);
            sscanf(goodsIdf.FindField(itemIndex, g_strParams_2), g_strFormatInt5_3, &m_items[itemIndex].m_params[0],
                   &m_items[itemIndex].m_params[1], &m_items[itemIndex].m_params[2], &m_items[itemIndex].m_params[3],
                   &m_items[itemIndex].m_params[4]);
            sscanf(goodsIdf.FindField(itemIndex, g_strWeight_3), g_strFormatInt_72, &m_items[itemIndex].m_weight);
        }
        goodsIdf.Close();
        islandsIdf.Close();
        m_itemCount = itemIndex;
        m_weightItemCount = itemIndex;
        m_scrollBox = (CScrollBar *)RansackCreateTextBox(g_strTransfer_37, g_strScrollTovar,
                                                         reinterpret_cast<void *>(m_backgroundSurface), m_ui2d, 0,
                                                         &m_scrollLayout, (int)RansackNoopCallback, (int)this);
        m_scrollBox->SetScrollRange(0, 3, m_itemCount);
        m_scrollBox->SetPageSize(m_editShipTovars->m_visibleLines);
        m_selectedIndex = m_scrollBox->m_scrollMin;
        m_selectionLocked = -1;
        m_editShipName = (CEdit *)RansackCreateText(g_strTransfer_38, g_strEditShipName, m_backgroundSurface, 0,
                                                    (int)RansackTransferEditNotify, (int)this, m_ui2d);
        m_editShopName = (CEdit *)RansackCreateText(g_strTransfer_39, g_strEditShopName, m_backgroundSurface, 0,
                                                    (int)RansackTransferEditNotify, (int)this, m_ui2d);
        m_editShipDesc = (CEdit *)RansackCreateText(g_strTransfer_40, g_strEditShipSName, m_backgroundSurface, 0,
                                                    (int)RansackTransferShipDescNotify, (int)this, m_ui2d);
        m_editShopDesc = (CEdit *)RansackCreateText(g_strTransfer_41, g_strEditShopSName, m_backgroundSurface, 0,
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
        oneByOne.right = 1;
        oneByOne.top = 0;
        oneByOne.bottom = 1;
        m_pixelSurface = RansackCreateSurface(&oneByOne);
        unk_E89C = 0;
        unk_E898 = 0;
        unk_E894 = 0;
    }
}

// 0x100093E0
FONT *RansackTransfer::Render()
{
    int outWidth;
    int outHeight;
    RECT rc = {0, 0, 0, 0};
    char *fontName = m_editShipTovars->m_fontName;
    int fontSize = m_editShipTovars->m_fontSize;
    g_ransackFont->m_hasAvg = 1;
    g_ransackFont->m_avgR = 160;
    g_ransackFont->m_avgG = 129;
    g_ransackFont->m_avgB = 95;
    RansackMeasureText(g_ransackFont, fontName, fontSize, 1, g_strWICKED, &outWidth, &outHeight);
    rc.right = (LONG)(g_uiScaleX * 800.0f);
    rc.bottom = (LONG)(outHeight * (m_itemCount + 1));
    if (m_titleSurface >= 0)
        g_api2d->ReleaseSprite((dword)m_titleSurface);
    m_titleSurface = (int)g_api2d->CreateSprite(&rc);
    for (int i = 0; i < m_itemCount; ++i)
    {
        int rowY = outHeight * i;
        RansackDrawText(g_ransackFont, fontName, fontSize, m_titleSurface, m_xShipTovarName, rowY, 0, 1,
                        m_editShipTovars->m_color, m_items[i].m_name);
        RansackDrawText(g_ransackFont, fontName, fontSize, m_titleSurface, m_xShipTovarName1, rowY, 2, 1,
                        m_editShipTovars->m_color, m_items[i].m_name);
        RansackDrawText(g_ransackFont, fontName, fontSize + 2, m_titleSurface, m_xShipOnBoard, rowY, 2, 1,
                        m_editShipTovars->m_color, g_strFormatInt_73, TransferShipPlayer(g_ownShip)->m_ship.m_goods[i]);
        RansackDrawText(g_ransackFont, fontName, fontSize + 2, m_titleSurface, m_xShopStore, rowY, 2, 1,
                        m_editShipTovars->m_color, g_strFormatInt_74,
                        TransferShipPlayer(g_targetShip)->m_ship.m_goods[i]);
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
    int outWidth;
    int outHeight;
    RansackMeasureText(g_ransackFont, fontName, fontSize, 1, g_strDigits, &outWidth, &outHeight);
    RECT surfaceRect;
    g_api2d->GetSpriteRect((dword)m_pixelSurface, &surfaceRect);
    RECT sizeRect = {0, 0, outWidth, outHeight};
    RECT rc = sizeRect;
    OffsetRect(&rc, m_xShipOnBoard - outWidth, itemIndex * outHeight);
    g_api2d->DrawSpriteBlend(0, (dword)m_titleSurface, (dword)m_pixelSurface, &rc, &surfaceRect, 0);
    rc = sizeRect;
    OffsetRect(&rc, m_xShopStore - outWidth, itemIndex * outHeight);
    g_api2d->DrawSpriteBlend(0, (dword)m_titleSurface, (dword)m_pixelSurface, &rc, &surfaceRect, 0);
    int textSize = fontSize + 2;
    RansackDrawText(g_ransackFont, fontName, textSize, m_titleSurface, m_xShipOnBoard, itemIndex * outHeight, 2, 1,
                    m_editShipTovars->m_color, g_strFormatInt_75,
                    TransferShipPlayer(g_ownShip)->m_ship.m_goods[itemIndex]);
    return (int)RansackDrawText(g_ransackFont, fontName, textSize, m_titleSurface, m_xShopStore, itemIndex * outHeight,
                                2, 1, m_editShipTovars->m_color, g_strFormatInt_76,
                                TransferShipPlayer(g_targetShip)->m_ship.m_goods[itemIndex]);
}

// 0x100097D0
#pragma warning(push)
#pragma warning(disable : 4716)
int RansackTransfer::RenderList()
{
    RansackBlitScaled(m_screenSurface, m_backgroundSurface, &m_editShipTovars->m_rect, 0, 0, 0);
    RansackBlitScaled(m_screenSurface, m_backgroundSurface, &m_editShopTovars->m_rect, 0, 0, 0);
    RECT titleRect;
    g_api2d->GetSpriteRect((dword)m_titleSurface, &titleRect);
    char *fontName = m_editShipTovars->m_fontName;
    int fontSize = m_editShipTovars->m_fontSize;
    int outWidth;
    int outHeight;
    RansackMeasureText(g_ransackFont, fontName, fontSize, 1, g_strWICKED_2, &outWidth, &outHeight);
    int row = m_scrollBox->m_scrollPos;
    while (row < m_scrollBox->m_scrollPos + m_editShipTovars->m_visibleLines)
    {
        if (row < m_itemCount)
        {
            int rowY = m_editShipTovars->m_rect.top + (row - m_scrollBox->m_scrollPos) * outHeight;
            titleRect.top = row * outHeight;
            titleRect.bottom = (row + 1) * outHeight;
            if (row == m_selectedIndex)
            {
                RECT highlight;
                highlight.left = m_editShipTovars->m_rect.left;
                highlight.right = m_editShipTovars->m_rect.right;
                highlight.bottom = rowY + outHeight;
                highlight.top = rowY;
                RansackBlitRect(m_screenSurface, (int)g_shadowImage, &highlight, 0);
                highlight.left = m_editShopTovars->m_rect.left;
                highlight.right = m_editShopTovars->m_rect.right;
                highlight.bottom = rowY + outHeight;
                highlight.top = rowY;
                RansackBlitRect(m_screenSurface, (int)g_shadowImage, &highlight, 0);
            }
            COLORREF color = TransferShipPlayer(g_ownShip)->m_ship.m_goods[row]
                                 ? m_editShipTovars->m_color
                                 : reinterpret_cast<UI_TEXT_PANEL_STATE *>(m_editShipTovars)->shadowColor;
            RansackDrawText(g_ransackFont, fontName, fontSize, m_screenSurface, m_xShipTovarName, rowY, 0, 1, color,
                            m_items[row].m_name);
            color = TransferShipPlayer(g_targetShip)->m_ship.m_goods[row]
                        ? m_editShipTovars->m_color
                        : reinterpret_cast<UI_TEXT_PANEL_STATE *>(m_editShipTovars)->shadowColor;
            RansackDrawText(g_ransackFont, fontName, fontSize, m_screenSurface, m_xShipTovarName1, rowY, 2, 1, color,
                            m_items[row].m_name);
            RansackDrawText(g_ransackFont, fontName, fontSize + 2, m_screenSurface, m_xShipOnBoard, rowY, 2, 1,
                            m_editShipTovars->m_color, g_strFormatInt_77,
                            TransferShipPlayer(g_ownShip)->m_ship.m_goods[row]);
            RansackDrawText(g_ransackFont, fontName, fontSize + 2, m_screenSurface, m_xShopStore, rowY, 2, 1,
                            m_editShipTovars->m_color, g_strFormatInt_78,
                            TransferShipPlayer(g_targetShip)->m_ship.m_goods[row]);
        }
        ++row;
    }
    if (m_selectedIndex >= 0)
        RansackBlitRectOffset(m_screenSurface, m_items[m_selectedIndex].m_image, &m_rectTovar, 0, 0, 0);
    static_cast<CButton *>(m_slots[1].widget)->Update();
    static_cast<CButton *>(m_slots[2].widget)->Update();
    m_redraw = 1;
}

#pragma warning(pop)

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
    static_cast<CButton *>(m_slots[8].widget)->SetEnabledState(upEnabled);
    static_cast<CButton *>(m_slots[10].widget)->SetEnabledState(upEnabled);
    BOOL downEnabled = 1;
    if (m_selectedIndex == m_scrollBox->m_scrollMax - 1)
        downEnabled = 0;
    static_cast<CButton *>(m_slots[9].widget)->SetEnabledState(downEnabled);
    static_cast<CButton *>(m_slots[11].widget)->SetEnabledState(downEnabled);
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
    if (event == WM_KEYDOWN || event == WM_MOUSEWHEEL)
    {
        if (event == WM_MOUSEWHEEL)
        {
            int wheel = (short)(((unsigned)wParam) >> 16);
            int steps = (int)(wheel * 0.0083333338f);
            if (abs(steps) > 0)
            {
                int count = abs(steps);
                int key = steps > 0 ? 38 : 40;
                do
                {
                    Input(256, key, 0);
                    --count;
                } while (count);
            }
        }
        switch (wParam)
        {
            case VK_ESCAPE:
                RansackSwitchScreen(15);
                break;
            case VK_LEFT:
                AdjustItem(1, m_selectedIndex);
                break;
            case VK_RIGHT:
                AdjustItem(-1, m_selectedIndex);
                break;
            case VK_UP:
                if (m_selectedIndex > m_scrollBox->m_scrollMin)
                {
                    int oldScroll = m_scrollBox->m_scrollPos;
                    --m_selectedIndex;
                    if (m_selectedIndex < oldScroll)
                        m_scrollBox->SetScrollPos(oldScroll - 1);
                    SelectItem(m_selectedIndex);
                }
                break;
            case VK_DOWN:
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
void RansackTransfer::AdjustItem(int amount, int itemIndex)
{
    int moved = 0;
    amount = amount * (m_items[itemIndex].m_type == 1 ? 20 : 1);
    if (GetAsyncKeyState(VK_SHIFT) < 0)
        amount *= 10;
    int count = 0;
    double limit = fabs((double)amount);
    if (0.0 < limit)
    {
        PLAYER *shopShip = TransferShipPlayer(g_targetShip);
        PLAYER *ownShip = TransferShipPlayer(g_ownShip);
        do
        {
            if (amount > 0)
            {
                int available = shopShip->m_ship.m_goods[itemIndex];
                if (available > 0)
                {
                    ++moved;
                    int remaining = available - 1;
                    shopShip->m_ship.m_goods[itemIndex] = remaining;
                    ownShip->m_ship.m_goods[itemIndex] = ownShip->m_ship.m_goods[itemIndex] + 1;
                    int total = 0;
                    int itemCount = m_weightItemCount;
                    if (itemCount > 0)
                    {
                        for (int i = 0; i < itemCount; ++i)
                        {
                            if (m_items[i].m_type != 1)
                                total = m_items[i].m_weight * ownShip->m_ship.m_goods[i] + total;
                            else
                                total = (int)((float)m_items[i].m_weight * ownShip->m_ship.m_goods[i] * 0.05f + total);
                        }
                    }
                    if (total > g_worldData->m_ships[g_ownShipIndex].m_capacity)
                    {
                        shopShip->m_ship.m_goods[itemIndex] = shopShip->m_ship.m_goods[itemIndex] + 1;
                        ownShip->m_ship.m_goods[itemIndex] = ownShip->m_ship.m_goods[itemIndex] - 1;
                    }
                }
            }
            else if (amount < 0)
            {
                int available = ownShip->m_ship.m_goods[itemIndex];
                if (available > 0)
                {
                    --moved;
                    shopShip->m_ship.m_goods[itemIndex] = shopShip->m_ship.m_goods[itemIndex] + 1;
                    int remaining = available - 1;
                    ownShip->m_ship.m_goods[itemIndex] = remaining;
                    int total = 0;
                    int itemCount = m_weightItemCount;
                    if (itemCount > 0)
                    {
                        for (int i = 0; i < itemCount; ++i)
                        {
                            if (m_items[i].m_type != 1)
                                total = shopShip->m_ship.m_goods[i] * m_items[i].m_weight + total;
                            else
                                total = (int)((float)shopShip->m_ship.m_goods[i] * m_items[i].m_weight * 0.05f + total);
                        }
                    }
                    if (total > g_worldData->m_ships[g_targetShipIndex].m_capacity)
                    {
                        shopShip->m_ship.m_goods[itemIndex] = shopShip->m_ship.m_goods[itemIndex] - 1;
                        ownShip->m_ship.m_goods[itemIndex] = remaining + 1;
                    }
                }
            }
            ++count;
        } while ((double)count < limit);
    }
    UpdateRow(itemIndex, moved);
    RenderList();
    m_editOurMoney->SetIntText(TransferIntOverlay(g_goldPtr)->m_value);
    int total = 0;
    int itemCount = m_weightItemCount;
    if (itemCount > 0)
    {
        for (int i = 0; i < itemCount; ++i)
        {
            if (m_items[i].m_type != 1)
                total = m_items[i].m_weight * TransferShipPlayer(g_ownShip)->m_ship.m_goods[i] + total;
            else
                total = (int)((float)m_items[i].m_weight * TransferShipPlayer(g_ownShip)->m_ship.m_goods[i] * 0.05f
                              + total);
        }
    }
    m_editOurWeight->SetIntText(total);
    m_editOurCapacity->SetIntText(g_worldData->m_ships[g_ownShipIndex].m_capacity);
    total = 0;
    itemCount = m_weightItemCount;
    if (itemCount > 0)
    {
        for (int j = 0; j < itemCount; ++j)
        {
            if (m_items[j].m_type != 1)
                total = TransferShipPlayer(g_targetShip)->m_ship.m_goods[j] * m_items[j].m_weight + total;
            else
                total = (int)((float)TransferShipPlayer(g_targetShip)->m_ship.m_goods[j] * m_items[j].m_weight * 0.05f
                              + total);
        }
    }
    m_editEnemyWeight->SetIntText(total);
    m_editEnemyCapacity->SetIntText(g_worldData->m_ships[g_targetShipIndex].m_capacity);
}

// 0x1000A170
void __fastcall RansackTransferButtonNotify(CButton *button, RansackTransfer *transfer)
{
    BOOL clicked = button->m_result == 1;
    int dragStep = button->m_dragStep;
    button->m_dragStep = 0;
    button->m_result = 0;
    RansackBlitImage(transfer->m_screenSurface, reinterpret_cast<UI_BUTTON_STATE *>(button)->surfaces[button->m_state],
                     button->m_rect.left, button->m_rect.top, 1);
    int screen = 1;
    transfer->m_hover = -1;
    int state = button->m_state;
    int id = (state == 1) ? button->m_id : transfer->m_hover;
    if (state == 1 && (id == 0 || (id > 2 && id <= 4)))
        transfer->m_hover = id;
    if (clicked || dragStep != 0)
    {
        switch (button->m_id)
        {
            case 8:
            case 10:
                if (dragStep > 0)
                {
                    do
                    {
                        transfer->Input(256, 38, 0);
                    } while (--dragStep);
                    transfer->m_redraw = 1;
                    return;
                }
                break;
            case 9:
            case 11:
                if (dragStep > 0)
                {
                    do
                    {
                        transfer->Input(256, 40, 0);
                    } while (--dragStep);
                    transfer->m_redraw = 1;
                    return;
                }
                break;
            case 7:
                if (g_ownShipIndex < 0)
                    break;
                {
                    int capacity = g_worldData->m_ships[g_ownShipIndex].m_capacity;
                    int index = 3;
                    if (transfer->m_itemCount > 3)
                    {
                        do
                        {
                            PLAYER *ownShip = TransferShipPlayer(g_ownShip);
                            int total = 0;
                            int itemCount = transfer->m_weightItemCount;
                            for (int i = 0; i < itemCount; ++i)
                            {
                                if (transfer->m_items[i].m_type != 1)
                                    total = ownShip->m_ship.m_goods[i] * transfer->m_items[i].m_weight + total;
                                else
                                    total =
                                        (int)((float)transfer->m_items[i].m_weight * ownShip->m_ship.m_goods[i] * 0.05f
                                              + total);
                            }
                            if (total < capacity)
                            {
                                PLAYER *shopShip = TransferShipPlayer(g_targetShip);
                                int available = shopShip->m_ship.m_goods[index];
                                if (available > 0)
                                    transfer->AdjustItem(available, index);
                            }
                            ++index;
                        } while (index < transfer->m_itemCount);
                    }
                }
                break;
            case 1:
                transfer->AdjustItem(dragStep, transfer->m_selectedIndex);
                transfer->m_redraw = 1;
                return;
            case 2:
                transfer->AdjustItem(-dragStep, transfer->m_selectedIndex);
                transfer->m_redraw = 1;
                return;
            case 0:
                screen = 15;
            case 5:
                RansackSwitchScreen(screen);
                break;
            default:
                break;
        }
    }
    transfer->m_redraw = 1;
}

// 0x1000A3D0
int __fastcall RansackTransferEditNotify(CEdit *edit, RansackTransfer *transfer)
{
    CEdit *panel = edit;
    transfer->m_redraw = 1;
    RansackBlitScaled(transfer->m_screenSurface, transfer->m_backgroundSurface, &panel->m_rect, 0, 0, 0);
    int top = panel->m_rect.top;
    int lineHeight;
    RansackMeasureText(g_ransackFont, panel->m_fontName, panel->m_fontSize, 1, g_strABCD_3, 0, &lineHeight);
    int lines = panel->m_lineCount;
    int visible = panel->m_visibleLines;
    if (lines > visible)
        lines = visible;
    int yOffset = (int)((panel->m_rect.bottom - lineHeight * lines - panel->m_rect.top) * 0.5f);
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
                RansackDrawText(g_ransackFont, panel->m_fontName, panel->m_fontSize, transfer->m_screenSurface, x, y, 1,
                                1, panel->m_color, g_strFormatStr_13, destination);
            }
            ++lineIndex;
            result = panel->m_topLine + panel->m_visibleLines;
        } while (lineIndex < result);
    }
    return result;
}

// 0x1000A520
int __fastcall RansackTransferShipDescNotify(CEdit *panel, RansackTransfer *transfer)
{
    CEdit *edit = panel;
    transfer->m_redraw = 1;
    RansackBlitScaled(transfer->m_screenSurface, transfer->m_backgroundSurface, &edit->m_rect, 0, 0, 0);
    int top = edit->m_rect.top;
    int lineHeight;
    RansackMeasureText(g_ransackFont, edit->m_fontName, edit->m_fontSize, 1, g_strABCD_4, 0, &lineHeight);
    int lines = edit->m_lineCount;
    int visible = edit->m_visibleLines;
    if (lines > visible)
        lines = visible;
    int yOffset = (int)((edit->m_rect.bottom - lineHeight * lines - edit->m_rect.top) * 0.5f);
    int result = yOffset;
    int lineIndex = edit->m_topLine;
    if (lineIndex < edit->m_topLine + edit->m_visibleLines)
    {
        do
        {
            if (lineIndex < edit->m_lineCount)
            {
                TEXT_LINE *line = &edit->m_lines[lineIndex];
                char destination[256];
                strncpy(destination, line->start, line->count);
                destination[line->count] = 0;
                int y = top + yOffset + lineHeight * (lineIndex - edit->m_topLine);
                RansackDrawText(g_ransackFont, edit->m_fontName, edit->m_fontSize, transfer->m_screenSurface,
                                edit->m_rect.left, y, 0, 1, edit->m_color, g_strFormatStr_14, destination);
            }
            ++lineIndex;
            result = edit->m_topLine + edit->m_visibleLines;
        } while (lineIndex < result);
    }
    return result;
}

// 0x1000A660
int __fastcall RansackTransferShopDescNotify(CEdit *panel, RansackTransfer *transfer)
{
    transfer->m_redraw = 1;
    RansackBlitScaled(transfer->m_screenSurface, transfer->m_backgroundSurface, &panel->m_rect, 0, 0, 0);
    int top = panel->m_rect.top;
    int lineHeight;
    RansackMeasureText(g_ransackFont, panel->m_fontName, panel->m_fontSize, 1, g_strABCD_5, 0, &lineHeight);
    int lines = panel->m_lineCount > panel->m_visibleLines ? panel->m_visibleLines : panel->m_lineCount;
    int yOffset = (int)((panel->m_rect.bottom - lineHeight * lines - panel->m_rect.top) * 0.5f);
    int result = panel->m_topLine + panel->m_visibleLines;
    int lineIndex = panel->m_topLine;
    if (lineIndex < result)
    {
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                TEXT_LINE *line = &panel->m_lines[lineIndex];
                char destination[256];
                strncpy(destination, line->start, line->count);
                destination[line->count] = 0;
                result = (int)RansackDrawText(g_ransackFont, panel->m_fontName, panel->m_fontSize,
                                              transfer->m_screenSurface, panel->m_rect.right,
                                              top + yOffset + lineHeight * (lineIndex - panel->m_topLine), 2, 1,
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
int __fastcall RansackTransferListNotify(CEdit *panel, RansackTransfer *transfer)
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
    IDF idf;
    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    RansackBlitImage(m_screenSurface, m_backgroundSurface, 0, 0, 0);
    m_editShipName->SetText(g_emptyShipName);
    m_editShopName->SetText(g_emptyShopName);
    m_editShipName->SetText(TransferShipPlayer(g_ownShip)->m_ship.m_shipName);
    char Buffer[256];
    char Source[256];
    if (g_ownShipIndex >= 0)
    {
        sprintf(Buffer, g_strResourceTextsGoodsShipsNme_2, TransferLocaleOverlay(g_gameInfo)->language,
                g_worldData->m_ships[g_ownShipIndex].m_filename);
        RansackReadFile(Buffer, Source, 0x100);
        m_editShipDesc->SetText(Source);
    }
    m_editShopName->SetText(TransferShipPlayer(g_targetShip)->m_ship.m_shipName);
    if (g_targetShipIndex >= 0)
    {
        sprintf(Buffer, g_strResourceTextsGoodsShipsNme_3, TransferLocaleOverlay(g_gameInfo)->language,
                g_worldData->m_ships[g_targetShipIndex].m_filename);
        RansackReadFile(Buffer, Source, 0x100);
        m_editShopDesc->SetText(Source);
    }
    Render();
    m_editOurMoney->SetIntText(TransferIntOverlay(g_goldPtr)->m_value);
    int total = 0;
    int itemCount = m_weightItemCount;
    if (itemCount > 0)
    {
        for (int i = 0; i < itemCount; ++i)
        {
            if (m_items[i].m_type != 1)
                total = m_items[i].m_weight * TransferShipPlayer(g_ownShip)->m_ship.m_goods[i] + total;
            else
                total = (int)(TransferShipPlayer(g_ownShip)->m_ship.m_goods[i] * (float)m_items[i].m_weight * 0.05f
                              + total);
        }
    }
    m_editOurWeight->SetIntText(total);
    m_editOurCapacity->SetIntText(g_worldData->m_ships[g_ownShipIndex].m_capacity);
    total = 0;
    itemCount = m_weightItemCount;
    for (int j = 0; j < itemCount; ++j)
    {
        if (m_items[j].m_type != 1)
            total = TransferShipPlayer(g_targetShip)->m_ship.m_goods[j] * m_items[j].m_weight + total;
        else
            total =
                (int)((float)TransferShipPlayer(g_targetShip)->m_ship.m_goods[j] * m_items[j].m_weight * 0.05f + total);
    }
    m_editEnemyWeight->SetIntText(total);
    m_editEnemyCapacity->SetIntText(g_worldData->m_ships[g_targetShipIndex].m_capacity);
    g_targetShipIndex = RansackFindShipIndex(g_targetShip);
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
        RansackBlitImage(m_screenSurface, m_backgroundSurface, 0, 0, 0);
        RenderList();
        m_editOurMoney->SetIntText(TransferIntOverlay(g_goldPtr)->m_value);
        int total = 0;
        int itemCount = m_weightItemCount;
        for (int i = 0; i < itemCount; ++i)
        {
            if (m_items[i].m_type != 1)
                total = m_items[i].m_weight * TransferShipPlayer(g_ownShip)->m_ship.m_goods[i] + total;
            else
                total = (int)(TransferShipPlayer(g_ownShip)->m_ship.m_goods[i] * (float)m_items[i].m_weight * 0.05f
                              + total);
        }
        m_editOurWeight->SetIntText(total);
        m_editOurCapacity->SetIntText(g_worldData->m_ships[g_ownShipIndex].m_capacity);
        total = 0;
        int enemyCount = m_weightItemCount;
        for (int j = 0; j < enemyCount; ++j)
        {
            if (m_items[j].m_type != 1)
                total = m_items[j].m_weight * TransferShipPlayer(g_targetShip)->m_ship.m_goods[j] + total;
            else
                total = (int)(TransferShipPlayer(g_targetShip)->m_ship.m_goods[j] * (float)m_items[j].m_weight * 0.05f
                              + total);
        }
        m_editEnemyWeight->SetIntText(total);
        m_editEnemyCapacity->SetIntText(g_worldData->m_ships[g_targetShipIndex].m_capacity);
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
            sprintf(Buffer, m_moneyFormat, TransferShipPlayer(g_targetShip)->m_profile.m_items[0]);
            TransferShipPlayer(g_ownShip)->m_profile.m_items[0] +=
                TransferShipPlayer(g_targetShip)->m_profile.m_items[0];
            TransferShipPlayer(g_targetShip)->m_profile.m_items[0] = 0;
            int first = 1;
            for (int i = 1; i < 128; ++i)
            {
                if (TransferShipPlayer(g_targetShip)->m_profile.m_items[i] != 0
                    && TransferShipPlayer(g_ownShip)->m_profile.m_items[i] <= 0)
                {
                    strcat(Buffer, " ");
                    const char *fmt = first ? m_itemFormat : m_moreItemFormat;
                    sprintf(foundText, fmt, g_worldData->m_items[i].m_name);
                    strcat(Buffer, foundText);
                    first = 0;
                    TransferShipPlayer(g_ownShip)->m_profile.m_items[i] = 1;
                    TransferShipPlayer(g_targetShip)->m_profile.m_items[i] = 0;
                }
            }
            strcat(Buffer, ".");
            UI_DIALOG_WINDOW *window = static_cast<UI_DIALOG_WINDOW *>(g_dialogWindow);
            window->OpenDialog(m_screenSurface, Buffer, 0, 4, 0);
        }
        m_showFoundFlag = 0;
    }
    if (m_redraw)
        RansackBlit(m_screenSurface, m_offsetX, m_offsetY, 0);
    m_redraw = 0;
    return 1;
}
