#include "RANSACK.h"
#include "RANSACK_win.h"
#include "RANSACK_uifw.h"
#include "RANSACK_2d.h"
#include "RANSACK_widget.h"
#include "RANSACK_path.h"
#include "RANSACK_idf.h"
#include "RANSACK_data.h"
#include "RANSACK_trans.h"

// Implemented in b_layout.cpp and the entity translation unit.
void __fastcall RansackLoadLayoutRect(const char * app, const char * key, int id,
                                     int dx, int dy, int image, RECT * out);
int __fastcall RansackSwitchScreen(int index);

// 0x100080C0
RansackTransfer::RansackTransfer()
{
    m_2d = 0;
    m_prevHover = 0;
    m_hover = -1;
    m_titleSurface = -1;
}

// 0x10008110 (slot 2)
int RansackTransfer::Activate()
{
    m_014 = 1;
    return 1;
}

// 0x10008120
RansackTransfer::~RansackTransfer()
{
    if (m_titleSurface >= 0)
        dword_1001C040->v08((dword)m_titleSurface);
    Ransack2D * d = m_2d;
    if (d)
    {
        d->~Ransack2D();
        operator delete(d);
    }
}

// 0x10008160 (slot 0)
int RansackTransfer::Create()
{
    Ransack2D * r2d = new Ransack2D(dword_1001C038, 0);
    m_2d = r2d;
    const char * key = lpFileName->GetKey(aTransfer_1, aBackground_1);
    m_004 = (dword)RansackLoadImage(key, ReturnedString);
    m_018 = 0;
    m_01C = 0;
    m_2d->SetViewport(0, 0);
    m_screenRect.left = (LONG)dword_1001A828;
    m_screenRect.top = (LONG)dword_1001A82C;
    m_screenRect.right = (LONG)dword_1001A830;
    m_screenRect.bottom = (LONG)dword_1001A834;
    m_008 = (dword)RansackCreateSurface(&m_screenRect);
    int secondSurface = RansackCreateSurface(&m_screenRect);
    RECT screenRect;
    screenRect.left = (LONG)dword_1001A828;
    screenRect.top = (LONG)dword_1001A82C;
    screenRect.right = (LONG)dword_1001A830;
    screenRect.bottom = (LONG)dword_1001A834;
    RansackBlitRect(secondSurface, (int)m_004, &screenRect, 0);
    m_004 = (dword)secondSurface;
    m_showFoundFlag = 1;
    RansackParseFormat(aTransfer_2, aTitle0_0, (int)m_004, &m_titles[63]);

    char Buffer[256];
    for (int i = 1; i < 64; ++i)
    {
        sprintf(Buffer, aTitleD_0, i);
        if (!RansackParseFormat(aTransfer_3, Buffer, (int)m_004,
                                &m_titles[i - 1]))
            break;
    }

    RansackCreateButton(aTransfer_4, aLbWonboard, (int)m_004, 3, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this,
                        &m_slots[3], m_2d);
    RANSACK_BUTTON_STATE * buttonState =
        reinterpret_cast<RANSACK_BUTTON_STATE *>(m_slots[3].widget);
    buttonState->surfaces[0] = (dword)-1;
    buttonState->surfaces[1] = (dword)-1;
    buttonState->surfaces[2] = (dword)-1;
    buttonState->surfaces[3] = (dword)-1;
    RansackCreateButton(aTransfer_5, aLbWallowed, (int)m_004, 4, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this,
                        &m_slots[4], m_2d);
    buttonState =
        reinterpret_cast<RANSACK_BUTTON_STATE *>(m_slots[4].widget);
    buttonState->surfaces[0] = (dword)-1;
    buttonState->surfaces[1] = (dword)-1;
    buttonState->surfaces[2] = (dword)-1;
    buttonState->surfaces[3] = (dword)-1;
    RansackCreateButton(aTransfer_6, aLbExit_0, (int)m_004, 0, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this,
                        &m_slots[0], m_2d);
    RansackCreateButton(aTransfer_7, aLbLeft, (int)m_004, 1, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this,
                        &m_slots[1], m_2d);
    RansackCreateButton(aTransfer_8, aLbRight, (int)m_004, 2, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this,
                        &m_slots[2], m_2d);
    RansackCreateButton(aTransfer_9, aLbShips, (int)m_004, 5, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this,
                        &m_slots[5], m_2d);
    RansackCreateButton(aTransfer_10, aLbLoadall, (int)m_004, 7, 0, 15,
                        (int)RansackTransferButtonNotify, (int)this,
                        &m_slots[7], m_2d);
    RansackCreateButton(aTransfer_11, aLbTovarup, (int)m_004, 8, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this,
                        &m_slots[8], m_2d);
    RansackCreateButton(aTransfer_12, aLbTovardown, (int)m_004, 9, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this,
                        &m_slots[9], m_2d);
    RansackCreateButton(aTransfer_13, aLbTovarup1, (int)m_004, 10, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this,
                        &m_slots[10], m_2d);
    RansackCreateButton(aTransfer_14, aLbTovardown1, (int)m_004, 11, 0, 31,
                        (int)RansackTransferButtonNotify, (int)this,
                        &m_slots[11], m_2d);

    m_editDesc = (RansackTextPanel *)RansackCreateText(
        aTransfer_15, aEditdesc_0, (int)m_004, 1,
        (int)RansackTransferEditNotify, (int)this, m_2d);
    m_editChars = (RansackTextPanel *)RansackCreateText(
        aTransfer_16, aEditchars, (int)m_004, 2,
        (int)RansackTransferEditNotify, (int)this, m_2d);
    m_editOurMoney = (RansackTextPanel *)RansackCreateText(
        aTransfer_17, aEditourmoney, (int)m_004, 3,
        (int)RansackTransferEditNotify, (int)this, m_2d);
    m_editOurWeight = (RansackTextPanel *)RansackCreateText(
        aTransfer_18, aEditourweight, (int)m_004, 3,
        (int)RansackTransferEditNotify, (int)this, m_2d);
    m_editOurCapacity = (RansackTextPanel *)RansackCreateText(
        aTransfer_19, aEditourcapacit, (int)m_004, 3,
        (int)RansackTransferEditNotify, (int)this, m_2d);
    m_editEnemyWeight = (RansackTextPanel *)RansackCreateText(
        aTransfer_20, aEditenemyweigh, (int)m_004, 3,
        (int)RansackTransferEditNotify, (int)this, m_2d);
    m_editEnemyCapacity = (RansackTextPanel *)RansackCreateText(
        aTransfer_21, aEditenemycapac, (int)m_004, 3,
        (int)RansackTransferEditNotify, (int)this, m_2d);

    RansackLoadLayoutRect(aTransfer_22, aRamka_0, -1, 0, 0, (int)m_004, 0);
    RansackLoadLayoutRect(aTransfer_23, aRamkaTavern, -1, 0, 0, (int)m_004, 0);
    RansackLoadLayoutRect(aTransfer_24, aRamkaShip, -1, 0, 0, (int)m_004, 0);
    lpFileName->GetRectKey(aTransfer_25, aRectTovar, m_rectTovarCoords,
                           flt_1001BCAC, flt_1001BCF0);

    m_editShipTovars = (RansackTextPanel *)RansackCreateText(
        aTransfer_26, aEditshiptovars, (int)m_004, 2,
        (int)RansackTransferListNotify, (int)this, m_2d);
    m_editShopTovars = (RansackTextPanel *)RansackCreateText(
        aTransfer_27, aEditshoptovars, (int)m_004, 2,
        (int)RansackTransferListNotify, (int)this, m_2d);

    sscanf(lpFileName->GetKey(aTransfer_28, aPShiptovarname), aD_10,
           &m_xShipTovarName);
    m_xShipTovarName = (int)((double)m_xShipTovarName * flt_1001BCAC);
    sscanf(lpFileName->GetKey(aTransfer_29, aPShiptovarname_0), aD_11,
           &m_xShipTovarName1);
    m_xShipTovarName1 = (int)((double)m_xShipTovarName1 * flt_1001BCAC);
    sscanf(lpFileName->GetKey(aTransfer_30, aPShipprice), aD_12,
           &m_xShipPrice);
    m_xShipPrice = (int)((double)m_xShipPrice * flt_1001BCAC);
    sscanf(lpFileName->GetKey(aTransfer_31, aPShiponboard), aD_13,
           &m_xShipOnBoard);
    m_xShipOnBoard = (int)((double)m_xShipOnBoard * flt_1001BCAC);
    sscanf(lpFileName->GetKey(aTransfer_32, aPShopstore), aD_14,
           &m_xShopStore);
    m_xShopStore = (int)((double)m_xShopStore * flt_1001BCAC);
    sscanf(lpFileName->GetKey(aTransfer_33, aPShopbuyprice), aD_15,
           &m_xShopBuyPrice);
    m_xShopBuyPrice = (int)((double)m_xShopBuyPrice * flt_1001BCAC);
    sscanf(lpFileName->GetKey(aTransfer_34, aPShopbalance), aD_16,
           &m_xShopBalance);
    m_xShopBalance = (int)((double)m_xShopBalance * flt_1001BCAC);

    strcpy(m_moneyFormat, aRansackmoneyfo);
    lpFileName->ResolveTemplate(m_moneyFormat);
    strcpy(m_itemFormat, aRansackitemfou);
    lpFileName->ResolveTemplate(m_itemFormat);
    strcpy(m_moreItemFormat, aRansackmoreite);
    lpFileName->ResolveTemplate(m_moreItemFormat);

    RansackIdf goodsIdf;
    RansackIdf islandsIdf;
    if (goodsIdf.Open(FileName) && islandsIdf.Open(aResourceWorlds_0))
    {
        RANSACK_TRANSFER_LOCALE_OVERLAY * locale =
            reinterpret_cast<RANSACK_TRANSFER_LOCALE_OVERLAY *>(dword_1001BE74);
        RANSACK_TRANSFER_SHIP_OVERLAY * ownShip =
            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064);
        int classMask = 0;
        if (strlen(ownShip->m_islandName))
        {
            int islandIndex =
                islandsIdf.FindRecord(aName, ownShip->m_islandName);
            if (islandIndex >= 0)
            {
                strcpy(Buffer, islandsIdf.GetField(islandIndex, aType_1));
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
            const char * itemName = goodsIdf.GetField(index, aName_0);
            if (!itemName)
                break;
            RANSACK_TRANSFER_ITEM * item = &m_items[index];
            strcpy(item->m_name, itemName);
            const char * filename = goodsIdf.GetField(index, aFilename);
            sprintf(Buffer, aResourceTextsS_1, locale->m_language, filename);
            sprintf(imageName, aGoodsGoodsS64T, filename);
            int classValue = 0;
            sscanf(goodsIdf.GetField(index, aClass), aD_17, &classValue);
            RansackReadFile(Buffer, item->m_description, 0x200);
            sprintf(Buffer, aResourceTextsS_2, locale->m_language, filename);
            RansackReadFile(Buffer, item->m_name, 0x40);
            int parsedPrice = 0;
            sscanf(goodsIdf.GetField(index, aPrice), aD_18, &parsedPrice);
            int roll = (rand() % 2) ? (rand() % 20) : 0;
            m_itemPrices[index * 2] = roll;
            item->m_classMask = classMask & classValue;
            item->m_image = RansackLoadImage(imageName, unk_1001C094);
            sscanf(goodsIdf.GetField(index, aType_2), aD_19, &item->m_type);
            sscanf(goodsIdf.GetField(index, aParams), aDDDDD_0,
                   &item->m_params[0], &item->m_params[1],
                   &item->m_params[2], &item->m_params[3],
                   &item->m_params[4]);
            sscanf(goodsIdf.GetField(index, aWeight), aD_20, &item->m_weight);
            ++loaded;
        }
        goodsIdf.Close();
        islandsIdf.Close();
        m_itemCount = loaded;
        m_weightItemCount = loaded;
        m_scrollBox = (RansackEditBox *)RansackCreateTextBox(
            aTransfer_35, aScrollTovar, reinterpret_cast<void *>(m_004), m_2d,
            0, &m_scrollLayout, (int)RansackNullSub1, (int)this);
        m_scrollBox->SetScrollRange(0, 3, m_itemCount);
        m_scrollBox->SetPageSize(m_editShipTovars->m_visibleLines);
        m_selectedIndex = m_scrollBox->m_scrollMin;
        m_selectionLocked = -1;
        m_editShipName = (RansackTextPanel *)RansackCreateText(
            aTransfer_36, aEditshipname, (int)m_004, 0,
            (int)RansackTransferEditNotify, (int)this, m_2d);
        m_editShopName = (RansackTextPanel *)RansackCreateText(
            aTransfer_37, aEditshopname, (int)m_004, 0,
            (int)RansackTransferEditNotify, (int)this, m_2d);
        m_editShipDesc = (RansackTextPanel *)RansackCreateText(
            aTransfer_38, aEditshipsname, (int)m_004, 0,
            (int)RansackTransferShipDescNotify, (int)this, m_2d);
        m_editShopDesc = (RansackTextPanel *)RansackCreateText(
            aTransfer_39, aEditshopsname, (int)m_004, 0,
            (int)RansackTransferShopDescNotify, (int)this, m_2d);
        lpFileName->GetRectKey(aTransfer_40, aRect0, m_rect0Coords,
                               flt_1001BCAC, flt_1001BCF0);
        lpFileName->GetRectKey(aTransfer_41, aRect1, m_rect1Coords,
                               flt_1001BCAC, flt_1001BCF0);
        for (int i = 0; i < 10; ++i)
        {
            sprintf(Buffer, aTD, i);
            lpFileName->GetKeyInto(aTransfer_42, Buffer, m_typeFormats[i]);
        }
        RECT oneByOne;
        oneByOne.left = 0;
        oneByOne.top = 0;
        oneByOne.right = 1;
        oneByOne.bottom = 1;
        m_surface9680 = RansackCreateSurface(&oneByOne);
        m_unkE89C = 0;
        m_unkE898 = 0;
        m_unkE894 = 0;
    }
    return 0;
}

// 0x100093E0
RansackFont * RansackTransfer::Render()
{
    char * fontName = m_editShipTovars->m_fontName;
    int outWidth = 0;
    int outHeight = 0;
    RECT rc = {0, 0, 0, 0};
    ArgList->m_hasAvg = 1;
    ArgList->m_avgR = 160;
    ArgList->m_avgG = 129;
    ArgList->m_avgB = 95;
    RansackMeasureText(ArgList, fontName, m_editShipTovars->m_fontSize, 1, aWicked_0,
                       &outWidth, &outHeight);
    rc.right = (LONG)(flt_1001BCAC * 800.0f);
    rc.bottom = (LONG)(outHeight * (m_itemCount + 1));
    if (m_titleSurface >= 0)
        dword_1001C040->v08((dword)m_titleSurface);
    m_titleSurface = (int)dword_1001C040->v02(&rc);
    if (m_itemCount > 0)
    {
        for (int i = 0; i < m_itemCount; ++i)
        {
            int rowY = outHeight * i;
            RansackDrawText(ArgList, fontName, m_editShipTovars->m_fontSize, m_titleSurface,
                            m_xShipTovarName, rowY, 0, 1,
                            m_editShipTovars->m_color, m_items[i].m_name);
            RansackDrawText(ArgList, fontName, m_editShipTovars->m_fontSize, m_titleSurface,
                            m_xShipTovarName1, rowY, 2, 1,
                            m_editShipTovars->m_color, m_items[i].m_name);
            RansackDrawText(ArgList, fontName, m_editShipTovars->m_fontSize, m_titleSurface,
                            m_xShipOnBoard, rowY, 2, 1,
                            m_editShipTovars->m_color, aD_66,
                            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                                dword_1001C064)->m_goods[i]);
            RansackDrawText(ArgList, fontName, m_editShipTovars->m_fontSize + 2, m_titleSurface,
                            m_xShopStore, rowY, 2, 1,
                            m_editShipTovars->m_color, aD_67,
                            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                                dword_1001C068)->m_goods[i]);
        }
    }
    m_editDesc->SetText(m_items[m_selectedIndex].m_description);
    ArgList->m_hasAvg = 1;
    return ArgList;
}

// 0x10009610
int RansackTransfer::UpdateRow(int itemIndex, int)
{
    int fontSize = m_editShipTovars->m_fontSize;
    char * fontName = m_editShipTovars->m_fontName;
    int outWidth = 0;
    int outHeight = 0;
    RansackMeasureText(ArgList, fontName, fontSize, 1, a012345,
                       &outWidth, &outHeight);
    RECT surfaceRect;
    dword_1001C040->v07((dword)m_surface9680, &surfaceRect);
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = (LONG)outWidth;
    rc.bottom = (LONG)outHeight;
    OffsetRect(&rc, m_xShipOnBoard - outWidth, itemIndex * outHeight);
    dword_1001C040->v05(0, (dword)m_titleSurface, (dword)m_surface9680,
                        &rc, &surfaceRect, 0);
    rc.left = 0;
    rc.top = 0;
    rc.right = (LONG)outWidth;
    rc.bottom = (LONG)outHeight;
    OffsetRect(&rc, m_xShopStore - outWidth, itemIndex * outHeight);
    dword_1001C040->v05(0, (dword)m_titleSurface, (dword)m_surface9680,
                        &rc, &surfaceRect, 0);
    int textSize = fontSize + 2;
    RansackDrawText(ArgList, fontName, textSize, m_titleSurface,
                    m_xShipOnBoard, itemIndex * outHeight, 2, 1,
                    m_editShipTovars->m_color, aD_21,
                    reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                        dword_1001C064)->m_goods[itemIndex]);
    return (int)RansackDrawText(
        ArgList, fontName, textSize, m_titleSurface, m_xShopStore,
        itemIndex * outHeight, 2, 1, m_editShipTovars->m_color, aD_22,
        reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
            dword_1001C068)->m_goods[itemIndex]);
}

// 0x100097D0
int RansackTransfer::RenderList()
{
    RansackBlitScaled((int)m_008, (int)m_004, &m_editShipTovars->m_rect,
                      0, 0, 0);
    RansackBlitScaled((int)m_008, (int)m_004, &m_editShopTovars->m_rect,
                      0, 0, 0);
    RECT titleRect;
    dword_1001C040->v07((dword)m_titleSurface, &titleRect);
    RansackTextPanel * panel = m_editShipTovars;
    int fontSize = panel->m_fontSize;
    char * fontName = panel->m_fontName;
    int outWidth = 0;
    int outHeight = 0;
    RansackMeasureText(ArgList, fontName, fontSize, 1, aWicked,
                       &outWidth, &outHeight);
    RANSACK_TEXT_PANEL_STATE * panelState =
        reinterpret_cast<RANSACK_TEXT_PANEL_STATE *>(panel);
    int row = m_scrollBox->m_scrollPos;
    while (row < m_scrollBox->m_scrollPos + panel->m_visibleLines)
    {
        if (row < m_itemCount)
        {
            int rowY =
                panel->m_rect.top + (row - m_scrollBox->m_scrollPos) * outHeight;
            if (row == m_selectedIndex)
            {
                RECT highlight;
                highlight.left = m_editShipTovars->m_rect.left;
                highlight.top = (LONG)rowY;
                highlight.right = m_editShipTovars->m_rect.right;
                highlight.bottom = (LONG)(rowY + outHeight);
                RansackBlitRect((int)m_008, (int)dword_1001A838,
                                &highlight, 0);
                highlight.left = m_editShopTovars->m_rect.left;
                highlight.top = (LONG)rowY;
                highlight.right = m_editShopTovars->m_rect.right;
                highlight.bottom = (LONG)(rowY + outHeight);
                RansackBlitRect((int)m_008, (int)dword_1001A838,
                                &highlight, 0);
            }
            RANSACK_TEXT_PANEL_STATE * shipPanel =
                reinterpret_cast<RANSACK_TEXT_PANEL_STATE *>(m_editShipTovars);
            COLORREF color =
                reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                    dword_1001C064)->m_goods[row] ?
                shipPanel->color : shipPanel->shadowColor;
            RansackDrawText(ArgList, fontName, fontSize, (int)m_008,
                            m_xShipTovarName, rowY, 0, 1, color,
                            m_items[row].m_name);
            color = reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                        dword_1001C068)->m_goods[row] ?
                    shipPanel->color : shipPanel->shadowColor;
            RansackDrawText(ArgList, fontName, fontSize, (int)m_008,
                            m_xShipTovarName1, rowY, 2, 1, color,
                            m_items[row].m_name);
            RansackDrawText(ArgList, fontName, fontSize + 2, (int)m_008,
                            m_xShipOnBoard, rowY, 2, 1, panelState->color,
                            aD_23,
                            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                                dword_1001C064)->m_goods[row]);
            RansackDrawText(ArgList, fontName, fontSize + 2, (int)m_008,
                            m_xShopStore, rowY, 2, 1, panelState->color,
                            aD_24,
                            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                                dword_1001C068)->m_goods[row]);
        }
        ++row;
    }
    if (m_selectedIndex >= 0)
        RansackBlitRectOffset((int)m_008, m_items[m_selectedIndex].m_image,
                              &m_rectTovar, 0, 0, 0);
    m_slots[1].widget->GetCallback();
    m_slots[2].widget->GetCallback();
    m_038 = 1;
    return 0;
}

// 0x10009B00 (slot 5)
int RansackTransfer::MouseMove(int a2)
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
    m_2d->ProcessEvent(&pt, 275, a2, 0);
    return 1;
}

// 0x10009BC0 (slot 7)
BOOL RansackTransfer::OnNotify(void * p)
{
    if (!p)
        return 0;
    MESSAGE_HEAD head = *reinterpret_cast<MESSAGE_HEAD *>(p);
    if (head.type == 23)
    {
        dword_1001C038->v77(1, 0);
        Render();
        m_03C = 1;
    }
    return 1;
}

// 0x10009C20 (slot 6)
int RansackTransfer::Input(int message, int wparam, int lparam)
{
    POINT pt;
    RansackGetCursor(&pt);
    if (message == 256 || message == 522)
    {
        if (message == 522)
        {
            int wheel = (short)(wparam >> 16);
            int steps = (int)((double)wheel * 0.0083333338f);
            int count = abs(steps);
            if (count > 0)
            {
                int key = steps <= 0 ? 40 : 38;
                do
                {
                    Input(256, key, 0);
                    --count;
                }
                while (count);
            }
        }
        switch (wparam)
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
    m_2d->ProcessEvent(&pt, message, wparam, lparam);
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
        RANSACK_TRANSFER_SHIP_OVERLAY * ownShip =
            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064);
        RANSACK_TRANSFER_SHIP_OVERLAY * shopShip =
            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068);
        do
        {
            if (delta > 0)
            {
                int available = reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[itemIndex];
                if (available > 0)
                {
                    int remaining = available - 1;
                    reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[itemIndex] = remaining;
                    reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[itemIndex] =
                        reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[itemIndex] + 1;
                    ++moved;
                    int total = 0;
                    int itemCount = m_weightItemCount;
                    for (int i = 0; i < itemCount; ++i)
                    {
                        if (m_items[i].m_type != 1)
                            total = m_items[i].m_weight * reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[i] + total;
                        else
                            total = (int)(reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[i] * (float)m_items[i].m_weight * 0.05f + total);
                    }
                    if (total >
                        dword_1001A894->m_ships[(int)dword_10018218].capacity)
                    {
                        reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[itemIndex] =
                            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[itemIndex] + 1;
                        reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[itemIndex] =
                            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[itemIndex] - 1;
                    }
                }
            }
            else if (delta < 0)
            {
                int available = reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[itemIndex];
                if (available > 0)
                {
                    int remaining = available - 1;
                    reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[itemIndex] = remaining;
                    reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[itemIndex] =
                        reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[itemIndex] + 1;
                    --moved;
                    int total = 0;
                    int itemCount = m_weightItemCount;
                    for (int i = 0; i < itemCount; ++i)
                    {
                        if (m_items[i].m_type != 1)
                            total = m_items[i].m_weight * reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[i] + total;
                        else
                            total = (int)(reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[i] * (float)m_items[i].m_weight * 0.05f + total);
                    }
                    if (total >
                        dword_1001A894->m_ships[(int)dword_1001821C].capacity)
                    {
                        reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[itemIndex] =
                            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[itemIndex] - 1;
                        reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[itemIndex] = remaining + 1;
                    }
                }
            }
            ++count;
        }
        while ((double)count < limit);
    }
    UpdateRow(itemIndex, moved);
    RenderList();
    m_editOurMoney->SetText(
        reinterpret_cast<RANSACK_TRANSFER_INT_OVERLAY *>(
            dword_1001C06C)->m_value);
    RANSACK_TRANSFER_SHIP_OVERLAY * ownShip =
        reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064);
    RANSACK_TRANSFER_SHIP_OVERLAY * shopShip =
        reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068);
    int total = 0;
    int itemCount = m_weightItemCount;
    for (int i = 0; i < itemCount; ++i)
    {
        if (m_items[i].m_type != 1)
            total = m_items[i].m_weight * reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[i] + total;
        else
            total = (int)(reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[i] * (float)m_items[i].m_weight * 0.05f + total);
    }
    m_editOurWeight->SetText(total);
    m_editOurCapacity->SetText(
        dword_1001A894->m_ships[(int)dword_10018218].capacity);
    total = 0;
    itemCount = m_weightItemCount;
    for (int j = 0; j < itemCount; ++j)
    {
        if (m_items[j].m_type != 1)
            total = m_items[j].m_weight * reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[j] + total;
        else
            total = (int)(reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[j] * (float)m_items[j].m_weight * 0.05f + total);
    }
    m_editEnemyWeight->SetText(total);
    return m_editEnemyCapacity->SetText(
        dword_1001A894->m_ships[(int)dword_1001821C].capacity);
}

// 0x1000A170
int __fastcall RansackTransferButtonNotify(RansackButton * button,
                                           RansackTransfer * transfer)
{
    BOOL clicked = button->m_24 == 1;
    int dragStep = button->m_dragStep;
    button->m_dragStep = 0;
    button->m_24 = 0;
    RansackBlitImage(
        (int)transfer->m_008,
        (int)reinterpret_cast<RANSACK_BUTTON_STATE *>(button)->surfaces[button->m_20],
        button->m_rect.left, button->m_rect.top, 1);
    int result = button->m_20;
    transfer->m_hover = -1;
    if (result == 1)
    {
        int id = button->m_1C;
        if (id == 0 || (id > 2 && id <= 4))
            transfer->m_hover = id;
    }
    if (clicked || dragStep != 0)
    {
        switch (button->m_1C)
        {
        case 0:
            result = RansackSwitchScreen(15);
            break;
        case 1:
            result = transfer->AdjustItem(dragStep, transfer->m_selectedIndex);
            transfer->m_038 = 1;
            return result;
        case 2:
            result =
                transfer->AdjustItem(-dragStep, transfer->m_selectedIndex);
            transfer->m_038 = 1;
            return result;
        case 5:
            result = RansackSwitchScreen(15);
            break;
        case 7:
            result = (int)dword_10018218;
            if ((int)dword_10018218 < 0)
                break;
            {
                int capacity =
                    dword_1001A894->m_ships[(int)dword_10018218].capacity;
                int index = 3;
                result = index;
                if (transfer->m_itemCount > 3)
                {
                    do
                    {
                        RANSACK_TRANSFER_SHIP_OVERLAY * ownShip =
                            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                                dword_1001C064);
                        int total = 0;
                        int itemCount = transfer->m_weightItemCount;
                        for (int i = 0; i < itemCount; ++i)
                        {
                            if (transfer->m_items[i].m_type == 1)
                                total = (int)(
                                    (float)transfer->m_items[i].m_weight *
                                    ownShip->m_goods[i] * 0.05f + total);
                            else
                                total =
                                    ownShip->m_goods[i] *
                                        transfer->m_items[i].m_weight +
                                    total;
                        }
                        if (total < capacity)
                        {
                            RANSACK_TRANSFER_SHIP_OVERLAY * shopShip =
                                reinterpret_cast<
                                    RANSACK_TRANSFER_SHIP_OVERLAY *>(
                                    dword_1001C068);
                            int available = shopShip->m_goods[index];
                            if (available > 0)
                                transfer->AdjustItem(available, index);
                        }
                        result = index + 1;
                        ++index;
                    }
                    while (index < transfer->m_itemCount);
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
                }
                while (--dragStep);
                transfer->m_038 = 1;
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
                }
                while (--dragStep);
                transfer->m_038 = 1;
                return result;
            }
            break;
        default:
            break;
        }
    }
    transfer->m_038 = 1;
    return result;
}

// 0x1000A3D0
int __fastcall RansackTransferEditNotify(RansackTextPanel * panel,
                                         RansackTransfer * transfer)
{
    transfer->m_038 = 1;
    RansackBlitScaled((int)transfer->m_008, (int)transfer->m_004,
                      &panel->m_rect, 0, 0, 0);
    int top = panel->m_rect.top;
    int lineHeight = 0;
    RansackMeasureText(ArgList, panel->m_fontName, panel->m_fontSize, 1,
                       aAbcd_2, 0, &lineHeight);
    int lines = panel->m_lineCount;
    int visible = panel->m_visibleLines;
    if (lines > visible)
        lines = visible;
    int yOffset = (int)((panel->m_rect.bottom - lineHeight * lines - top) *
                        0.5f);
    int result = yOffset;
    int lineIndex = panel->m_topLine;
    if (lineIndex < panel->m_topLine + panel->m_visibleLines)
    {
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                RANSACK_LINE * line = &panel->m_lines[lineIndex];
                char destination[256];
                strncpy(destination, line->start, line->count);
                destination[line->count] = 0;
                int x = (int)((panel->m_rect.left + panel->m_rect.right) *
                              0.5f);
                int y = top + yOffset +
                        lineHeight * (lineIndex - panel->m_topLine);
                RansackDrawText(ArgList, panel->m_fontName,
                                panel->m_fontSize, (int)transfer->m_008,
                                x, y, 1, 1, panel->m_color, aS_4,
                                destination);
            }
            ++lineIndex;
            result = panel->m_topLine + panel->m_visibleLines;
        }
        while (lineIndex < result);
    }
    return result;
}

// 0x1000A520
int __fastcall RansackTransferShipDescNotify(RansackTextPanel * panel,
                                             RansackTransfer * transfer)
{
    transfer->m_038 = 1;
    RansackBlitScaled((int)transfer->m_008, (int)transfer->m_004,
                      &panel->m_rect, 0, 0, 0);
    int top = panel->m_rect.top;
    int lineHeight = 0;
    RansackMeasureText(ArgList, panel->m_fontName, panel->m_fontSize, 1,
                       aAbcd_3, 0, &lineHeight);
    int lines = panel->m_lineCount;
    int visible = panel->m_visibleLines;
    if (lines > visible)
        lines = visible;
    int yOffset = (int)((panel->m_rect.bottom - lineHeight * lines - top) *
                        0.5f);
    int result = yOffset;
    int lineIndex = panel->m_topLine;
    if (lineIndex < panel->m_topLine + panel->m_visibleLines)
    {
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                RANSACK_LINE * line = &panel->m_lines[lineIndex];
                char destination[256];
                strncpy(destination, line->start, line->count);
                destination[line->count] = 0;
                int y = top + yOffset +
                        lineHeight * (lineIndex - panel->m_topLine);
                RansackDrawText(ArgList, panel->m_fontName,
                                panel->m_fontSize, (int)transfer->m_008,
                                panel->m_rect.left, y, 0, 1,
                                panel->m_color, aS_5, destination);
            }
            ++lineIndex;
            result = panel->m_topLine + panel->m_visibleLines;
        }
        while (lineIndex < result);
    }
    return result;
}

// 0x1000A660
int __fastcall RansackTransferShopDescNotify(RansackTextPanel * panel,
                                             RansackTransfer * transfer)
{
    transfer->m_038 = 1;
    RansackBlitScaled((int)transfer->m_008, (int)transfer->m_004,
                      &panel->m_rect, 0, 0, 0);
    int top = panel->m_rect.top;
    int lineHeight = 0;
    RansackMeasureText(ArgList, panel->m_fontName, panel->m_fontSize, 1,
                       aAbcd_4, 0, &lineHeight);
    int lines = panel->m_lineCount;
    int visible = panel->m_visibleLines;
    if (lines > visible)
        lines = visible;
    int yOffset = (int)((panel->m_rect.bottom - lineHeight * lines - top) *
                        0.5f);
    int result = panel->m_topLine + visible;
    int lineIndex = panel->m_topLine;
    if (lineIndex < panel->m_topLine + panel->m_visibleLines)
    {
        do
        {
            if (lineIndex < panel->m_lineCount)
            {
                RANSACK_LINE * line = &panel->m_lines[lineIndex];
                char destination[256];
                strncpy(destination, line->start, line->count);
                destination[line->count] = 0;
                int y = top + yOffset +
                        lineHeight * (lineIndex - panel->m_topLine);
                result = (int)RansackDrawText(
                    ArgList, panel->m_fontName, panel->m_fontSize,
                    (int)transfer->m_008, panel->m_rect.right, y, 2, 1,
                    panel->m_color, aS_6, destination);
            }
            ++lineIndex;
        }
        while (lineIndex < panel->m_topLine + panel->m_visibleLines);
    }
    return result;
}

// 0x1000A7A0
void __fastcall RansackNullSub1(void *)
{
}

// 0x1000A870
int __fastcall RansackTransferListNotify(RansackTextPanel * panel,
                                         RansackTransfer * transfer)
{
    int result = panel->m_24;
    if (result == 100)
    {
        result = panel->m_clickLine + transfer->m_scrollBox->m_scrollPos;
        if (result < transfer->m_itemCount && result >= 0 &&
            panel->m_clickLine < transfer->m_scrollBox->m_pageSize &&
            transfer->m_selectedIndex != result)
            result = transfer->SelectItem(result);
    }
    return result;
}

// 0x10008DF0 (slot 1)
void RansackTransfer::Show()
{
    RansackIdf idf;
    if (!m_010)
    {
        Create();
        m_010 = 1;
    }
    RansackBlitImage((int)m_008, (int)m_004, 0, 0, 0);
    m_editShipName->SetText(byte_1001C098);
    m_editShopName->SetText(byte_1001C09C);
    m_editShipName->SetText(
        reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
            dword_1001C064)->m_displayName);
    char Buffer[256];
    char Source[256];
    if ((int)dword_10018218 >= 0)
    {
        sprintf(Buffer, aResourceTextsS_4,
                reinterpret_cast<RANSACK_TRANSFER_LOCALE_OVERLAY *>(
                    dword_1001BE74)->m_language,
                dword_1001A894->m_ships[(int)dword_10018218].filename);
        RansackReadFile(Buffer, Source, 0x100);
        m_editShipDesc->SetText(Source);
    }
    m_editShopName->SetText(
        reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
            dword_1001C068)->m_displayName);
    if ((int)dword_1001821C >= 0)
    {
        sprintf(Buffer, aResourceTextsS_5,
                reinterpret_cast<RANSACK_TRANSFER_LOCALE_OVERLAY *>(
                    dword_1001BE74)->m_language,
                dword_1001A894->m_ships[(int)dword_1001821C].filename);
        RansackReadFile(Buffer, Source, 0x100);
        m_editShopDesc->SetText(Source);
    }
    Render();
    m_editOurMoney->SetText(
        reinterpret_cast<RANSACK_TRANSFER_INT_OVERLAY *>(
            dword_1001C06C)->m_value);
    RANSACK_TRANSFER_SHIP_OVERLAY * ownShip = reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064);
    int total = 0;
    int itemCount = m_weightItemCount;
    for (int i = 0; i < itemCount; ++i)
    {
        if (m_items[i].m_type != 1)
            total = m_items[i].m_weight * reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[i] + total;
        else
            total = (int)(reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[i] * (float)m_items[i].m_weight * 0.05f + total);
    }
    m_editOurWeight->SetText(total);
    m_editOurCapacity->SetText(
        dword_1001A894->m_ships[(int)dword_10018218].capacity);
    RANSACK_TRANSFER_SHIP_OVERLAY * shopShip = reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068);
    total = 0;
    itemCount = m_weightItemCount;
    for (int j = 0; j < itemCount; ++j)
    {
        if (m_items[j].m_type != 1)
            total = m_items[j].m_weight * reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[j] + total;
        else
            total = (int)(reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[j] * (float)m_items[j].m_weight * 0.05f + total);
    }
    m_editEnemyWeight->SetText(total);
    m_editEnemyCapacity->SetText(
        dword_1001A894->m_ships[(int)dword_1001821C].capacity);
    dword_1001821C = (dword)RansackFindShipIndex(dword_1001C068);
    SelectItem(m_selectedIndex);
    RenderList();
    m_2d->SetModal(0);
    m_2d->Reset();
    m_038 = 1;
}

// 0x100090E0 (slot 4)
int RansackTransfer::Update()
{
    if (m_03C)
    {
        RansackBlitImage((int)m_008, (int)m_004, 0, 0, 0);
        RenderList();
        m_editOurMoney->SetText(
            reinterpret_cast<RANSACK_TRANSFER_INT_OVERLAY *>(
                dword_1001C06C)->m_value);
    int total = 0;
        int itemCount = m_weightItemCount;
        for (int i = 0; i < itemCount; ++i)
        {
            if (m_items[i].m_type == 1)
                total = (int)((float)m_items[i].m_weight * reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[i] * 0.05f + total);
            else
                total = reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C064)->m_goods[i] * m_items[i].m_weight + total;
        }
        m_editOurWeight->SetText(total);
        m_editOurCapacity->SetText(
            dword_1001A894->m_ships[(int)dword_10018218].capacity);
    total = 0;
        itemCount = m_weightItemCount;
        for (int j = 0; j < itemCount; ++j)
        {
            if (m_items[j].m_type == 1)
                total = (int)((float)m_items[j].m_weight * reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[j] * 0.05f + total);
            else
                total = reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(dword_1001C068)->m_goods[j] * m_items[j].m_weight + total;
        }
        m_editEnemyWeight->SetText(total);
        m_editEnemyCapacity->SetText(
            dword_1001A894->m_ships[(int)dword_1001821C].capacity);
        m_2d->Reset();
        m_038 = 1;
        m_03C = 0;
    }
    if (m_showFoundFlag)
    {
        if (dword_1001C068)
        {
            char Buffer[512];
            char foundText[256];
            sprintf(Buffer, m_moneyFormat,
                    reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                        dword_1001C068)->m_money);
            int ownMoney = reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                dword_1001C064)->m_money;
            int shopMoney = reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                dword_1001C068)->m_money;
            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                dword_1001C068)->m_money = 0;
            reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                dword_1001C064)->m_money = shopMoney + ownMoney;
            int first = 1;
            for (int i = 0; i < 127; ++i)
            {
                if (reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                        dword_1001C068)->m_itemFlags[i] != 0 &&
                    reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                        dword_1001C064)->m_itemFlags[i] <= 0)
                {
                    memcpy(&Buffer[strlen(Buffer)], &word_10019A8C,
                           sizeof(word));
                    const char * fmt =
                        first ? m_itemFormat : m_moreItemFormat;
                    sprintf(foundText, fmt,
                            dword_1001A894->m_items[i + 1].name);
                    strcat(Buffer, foundText);
                    first = 0;
                    reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                        dword_1001C064)->m_itemFlags[i] = 1;
                    reinterpret_cast<RANSACK_TRANSFER_SHIP_OVERLAY *>(
                        dword_1001C068)->m_itemFlags[i] = 0;
                }
            }
            memcpy(&Buffer[strlen(Buffer)], &word_10019A90, sizeof(word));
            RansackWindow * window =
                static_cast<RansackWindow *>(dword_1001C060);
            window->OpenDialog((int)m_008, Buffer, 0, 4, 0);
        }
        m_showFoundFlag = 0;
    }
    if (m_038)
        RansackBlit((int)m_008, (int)m_018, (int)m_01C, 0);
    m_038 = 0;
    return 1;
}
