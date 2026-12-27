#include <windows.h>
#include "ui_types.h"
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "shipyard.h"

// ---------------------------------------------------------------------------
// Game ship helpers.
// ---------------------------------------------------------------------------

static int *TwnShipyardGold()
{
    return reinterpret_cast<int *>(g_goldPtr);
}

// 0x10005270
float TWN_SHIPYARD::GetRigPercent()
{
    if (reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_maxRig <= 0)
        reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_maxRig = 16;

    float total = 0.0f;
    int count = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_maxRig;
    if (count > 0)
    {
        int *mask = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_rigDamage;
        int rows = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_maxRig;
        do
        {
            float cleared = 0.0f;
            for (int i = 0; i < 32; ++i)
            {
                if (((*mask >> i) & 1) == 0)
                    cleared += 1.0f;
            }
            float value = (cleared * 0.03125f - 0.0625f) * 1.0666667f;
            if (value < 0.0f)
                value = 0.0f;
            ++mask;
            --rows;
            total += value;
        } while (rows);
    }
    return total / static_cast<float>(count) * 100.0f;
}

// ---------------------------------------------------------------------------
// Shipyard window.
// ---------------------------------------------------------------------------

// 0x10003CA0
TWN_SHIPYARD::TWN_SHIPYARD()
{
    m_ui2d = 0;
}

// 0x10003CE0
TWN_SHIPYARD::~TWN_SHIPYARD()
{
    TWN_2D *ui2d = m_ui2d;
    if (ui2d)
    {
        ui2d->~TWN_2D();
        operator delete(ui2d);
    }
}

// 0x10004CB0 (slot 2)
int TWN_SHIPYARD::Activate()
{
    return 1;
}

// 0x10003D10 (slot 0)
void TWN_SHIPYARD::Create()
{
    char Buffer[256];
    UI_FORMAT parseBuffer;

    m_ui2d = new TWN_2D(g_api, 0);
    m_backgroundSurface =
        static_cast<dword>(TWN_CreateImage(g_townPath->GetKey(g_strShipYard, g_strBackground_2), g_pathPrefix));
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);

    m_screenRect = *reinterpret_cast<RECT *>(&g_screenLeft);

    m_screenSurface = static_cast<dword>(TWN_CreateSurface(&m_screenRect));
    int secondSurface = TWN_CreateSurface(&m_screenRect);
    TWN_BlitRect(secondSurface, static_cast<int>(m_backgroundSurface), reinterpret_cast<RECT *>(&g_screenLeft), 0);
    g_api2d->ReleaseSprite(m_backgroundSurface);
    m_backgroundSurface = static_cast<dword>(secondSurface);

    TWN_SyncLayoutRect(g_strShipYard_2, g_strVignette0, static_cast<int>(m_backgroundSurface));
    TWN_SyncLayoutRect(g_strShipYard_3, g_strVignette1, static_cast<int>(m_backgroundSurface));
    TWN_SyncLayoutRect(g_strCommon, g_strVignetteDesc, static_cast<int>(m_backgroundSurface));
    TWN_SyncLayoutRect(g_strCommon_2, g_strVignetteMain, static_cast<int>(m_backgroundSurface));

    m_editHelp = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_4, g_strEditHelp, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify), reinterpret_cast<int>(this), m_ui2d));
    m_editTitle = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strCommon_3, g_strEditTitle, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify), reinterpret_cast<int>(this), m_ui2d));

    g_townPath->ReadKey(g_strShipYard_5, g_strTitleTextKey, m_titleText);

    TWN_CreateButton(g_strShipYard_6, g_strLbExit, static_cast<int>(m_backgroundSurface), 0, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[0],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_7, g_strLbSell, static_cast<int>(m_backgroundSurface), 1, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[1],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_8, g_strLbRepair, static_cast<int>(m_backgroundSurface), 2, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[2],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_9, g_strLbRepairAll, static_cast<int>(m_backgroundSurface), 16, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[16],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_10, g_strLbBuy, static_cast<int>(m_backgroundSurface), 3, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[3],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_11, g_strLbUpgrade, static_cast<int>(m_backgroundSurface), 4, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[4],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_12, g_strLbLeftHull, static_cast<int>(m_backgroundSurface), 5, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[5],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_13, g_strLbRightHull, static_cast<int>(m_backgroundSurface), 6, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[6],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_14, g_strLbLeftRig, static_cast<int>(m_backgroundSurface), 7, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[7],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_15, g_strLbRightRig, static_cast<int>(m_backgroundSurface), 8, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[8],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_16, g_strLbShipUp, static_cast<int>(m_backgroundSurface), 12, 0, 31,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[12],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_17, g_strLbShipDown, static_cast<int>(m_backgroundSurface), 11, 0, 31,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[11],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_18, g_strLbDescUp, static_cast<int>(m_backgroundSurface), 14, 0, 31,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[14],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_19, g_strLbDescDown, static_cast<int>(m_backgroundSurface), 15, 0, 31,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify), reinterpret_cast<int>(this), &m_buttonSlots[15],
                     m_ui2d);
    TWN_CreateButton(g_strShipYard_20, g_strLbPrevShip, -1, 10, 0, 15, reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[10], m_ui2d);
    TWN_CreateButton(g_strShipYard_21, g_strLbNextShip, -1, 9, 0, 15, reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[9], m_ui2d);
    TWN_CreateButton(g_strShipYard_22, g_strLbRefit, -1, 13, 0, 15, reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[13], m_ui2d);

    static_cast<TWN_BUTTON *>(m_buttonSlots[10].widget)->SetActive(0);
    if (g_fleetCount == 1)
        static_cast<TWN_BUTTON *>(m_buttonSlots[9].widget)->SetActive(0);

    static_cast<TWN_BUTTON *>(m_buttonSlots[5].widget)->m_flags |= 0x10;
    static_cast<TWN_BUTTON *>(m_buttonSlots[7].widget)->m_flags |= 0x10;
    static_cast<TWN_BUTTON *>(m_buttonSlots[6].widget)->m_flags |= 0x10;
    static_cast<TWN_BUTTON *>(m_buttonSlots[8].widget)->m_flags |= 0x10;

    TWN_ParseFormat(g_strShipYard_23, g_strTitle0, static_cast<int>(m_backgroundSurface), &m_titleDescs[0]);
    {
        for (int i = 1; i < 64; ++i)
        {
            sprintf(Buffer, g_strTitleD, i);
            if (!TWN_ParseFormat(g_strShipYard_24, Buffer, static_cast<int>(m_backgroundSurface), &m_titleDescs[i]))
                break;
        }
    }

    TWN_LoadLayoutRect(g_strShipYard_25, g_strRamka, -1, 0, 0, static_cast<int>(m_backgroundSurface), 0);

    m_editChar = reinterpret_cast<TWN_TEXTPANEL *>(TWN_CreateText(g_strShipYard_26, g_strEditChar,
                                                                  static_cast<int>(m_backgroundSurface), 0, 0,
                                                                  reinterpret_cast<int>(this), m_ui2d));
    m_editCannon = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_27, g_strEditCannon, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify), reinterpret_cast<int>(this), m_ui2d));
    m_editDesc = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_28, g_strEditDesc, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_DrawTextBlock), reinterpret_cast<int>(this), m_ui2d));
    m_editBuy = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_29, g_strEditBuy, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditBuyNotify), reinterpret_cast<int>(this), m_ui2d));
    m_editShipType = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_30, g_strEditShipType, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify), reinterpret_cast<int>(this), m_ui2d));
    m_editShipName = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_31, g_strEditShipName, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify), reinterpret_cast<int>(this), m_ui2d));

    {
        for (int i = 0; i < 128; ++i)
        {
            sprintf(Buffer, g_strSShipD, i);
            if (!TWN_ParseFormatEx(g_strShipYard_32, Buffer, static_cast<int>(m_backgroundSurface), &parseBuffer, 0, 0,
                                   0, 1))
                break;
        }
    }

    g_townPath->GetRectKey(g_strShipYard_33, g_strRCannon, reinterpret_cast<int *>(&m_rCannonRect), g_uiScaleX,
                           g_uiScaleY);
    g_townPath->GetIntList(g_strShipYard_34, g_strSRect, reinterpret_cast<int *>(&m_shipRect), 0);
    TWN_ScaleRect(&m_shipRect);

    TWN_ParseFormatEx(g_strShipYard_35, g_strSClass, static_cast<int>(m_backgroundSurface), &m_statDescs[0], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_36, g_strSClassorder, static_cast<int>(m_backgroundSurface), &m_statDescs[21], 0, 0,
                      0, 0);
    TWN_ParseFormatEx(g_strShipYard_37, g_strSHitpoints, static_cast<int>(m_backgroundSurface), &m_statDescs[1], 0, 0,
                      0, 0);
    TWN_ParseFormatEx(g_strShipYard_38, g_strSSpeedrate, static_cast<int>(m_backgroundSurface), &m_statDescs[2], 0, 0,
                      0, 0);
    TWN_ParseFormatEx(g_strShipYard_39, g_strSTurnrate, static_cast<int>(m_backgroundSurface), &m_statDescs[3], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_40, g_strSMaxcrew, static_cast<int>(m_backgroundSurface), &m_statDescs[4], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_41, g_strSMincrew, static_cast<int>(m_backgroundSurface), &m_statDescs[5], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_42, g_strSCapacity, static_cast<int>(m_backgroundSurface), &m_statDescs[6], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_43, g_strSGunports, static_cast<int>(m_backgroundSurface), &m_statDescs[8], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_44, g_strSBoard, static_cast<int>(m_backgroundSurface), &m_statDescs[22], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_45, g_strSStern, static_cast<int>(m_backgroundSurface), &m_statDescs[23], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_46, g_strSCaliberSet, static_cast<int>(m_backgroundSurface), &m_statDescs[24], 0, 0,
                      0, 0);
    TWN_ParseFormatEx(g_strShipYard_47, g_strSShotweight, static_cast<int>(m_backgroundSurface), &m_statDescs[25], 0, 0,
                      0, 0);
    TWN_ParseFormatEx(g_strShipYard_48, g_strSFirerange, static_cast<int>(m_backgroundSurface), &m_statDescs[26], 0, 0,
                      0, 0);
    TWN_ParseFormatEx(g_strShipYard_49, g_strSReloadrate, static_cast<int>(m_backgroundSurface), &m_statDescs[27], 0, 0,
                      0, 0);
    TWN_ParseFormatEx(g_strShipYard_50, g_strSLbsnum0, static_cast<int>(m_backgroundSurface), &m_statDescs[28], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_51, g_strSLbsnum1, static_cast<int>(m_backgroundSurface), &m_statDescs[29], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_52, g_strSLbs0, static_cast<int>(m_backgroundSurface), &m_statDescs[30], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_53, g_strSLbs1, static_cast<int>(m_backgroundSurface), &m_statDescs[31], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_54, g_strSGoldnum0, static_cast<int>(m_backgroundSurface), &m_statDescs[32], 0, 0,
                      0, 0);
    TWN_ParseFormatEx(g_strShipYard_55, g_strSGoldnum1, static_cast<int>(m_backgroundSurface), &m_statDescs[33], 0, 0,
                      0, 0);
    TWN_ParseFormatEx(g_strShipYard_56, g_strSGold0, static_cast<int>(m_backgroundSurface), &m_statDescs[34], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_57, g_strSGold1, static_cast<int>(m_backgroundSurface), &m_statDescs[35], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_58, g_strSShipcost, static_cast<int>(m_backgroundSurface), &m_statDescs[19], 0, 0,
                      0, 0);
    TWN_ParseFormatEx(g_strShipYard_59, g_strSShipdamages, static_cast<int>(m_backgroundSurface), &m_statDescs[20], 0,
                      0, 0, 0);
    TWN_ParseFormatEx(g_strShipYard_60, g_strSMoney, static_cast<int>(m_backgroundSurface), &m_statDescs[18], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_61, g_strSHull, static_cast<int>(m_backgroundSurface), &m_statDescs[12], 0, 0, 0,
                      0);
    TWN_ParseFormatEx(g_strShipYard_62, g_strSRig, static_cast<int>(m_backgroundSurface), &m_statDescs[13], 0, 0, 0, 0);
    TWN_ParseFormatEx(g_strShipYard_63, g_strSShipTypeName, static_cast<int>(m_backgroundSurface), &m_statDescs[14], 0,
                      0, 0, 0);

    m_editHullSum = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_64, g_strEditHullSum, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardSumNotify), reinterpret_cast<int>(this), m_ui2d));
    m_editRigSum = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_65, g_strEditRigSum, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardSumNotify), reinterpret_cast<int>(this), m_ui2d));
    m_editShip = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_66, g_strEditShip, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardShipSelectNotify), reinterpret_cast<int>(this), m_ui2d));
    m_editSumma = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_67, g_strEditSumma, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify), reinterpret_cast<int>(this), m_ui2d));
    m_editSumma->SetActive(0);
    m_editSummaNew = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_68, g_strEditSummaNew, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify), reinterpret_cast<int>(this), m_ui2d));
    m_editSummaNew->SetActive(0);
    m_editDamages = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_69, g_strEditDamages, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify), reinterpret_cast<int>(this), m_ui2d));
    m_editDamages->SetActive(0);
    m_editHull = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_70, g_strEditHull, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify), reinterpret_cast<int>(this), m_ui2d));
    m_editRig = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strShipYard_71, g_strEditRig, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify), reinterpret_cast<int>(this), m_ui2d));

    memset(m_weapons, 0, sizeof(m_weapons));
    {
        for (int i = 0; i < 3; ++i)
        {
            sprintf(Buffer, g_strRWeaponD, i);
            g_townPath->GetRectKey(g_strShipYard_72, Buffer, reinterpret_cast<int *>(&m_weaponRects[i]), g_uiScaleX,
                                   g_uiScaleY);
            sprintf(m_weapons[i].m_name, g_strShipYardWeaponD, i);
            g_townPath->ResolveTemplate(m_weapons[i].m_name);
            g_townPath->ResolveText(m_weapons[i].m_name);

            strcpy(m_weapons[i].m_filename, g_worldData->m_cannons[i].m_filename);
            m_weapons[i].m_price = g_worldData->m_cannons[i].m_price;
            m_weapons[i].m_param0 = g_worldData->m_cannons[i].m_params[0];
            m_weapons[i].m_param1 = g_worldData->m_cannons[i].m_params[1];
            m_weapons[i].m_reload = g_worldData->m_cannons[i].m_reloadtime;

            sprintf(Buffer, g_strGoodsGoodsS64Tga, m_weapons[i].m_filename);
            m_weapons[i].m_image = TWN_LoadImage(Buffer, g_emptyWeaponPrefix);
        }
    }

    m_editHelp2 = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strCommon_4, g_strEditHelp_2, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify), reinterpret_cast<int>(this), m_ui2d));

    static_cast<TWN_BUTTON *>(m_buttonSlots[1].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[2].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[16].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[3].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[4].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[5].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[6].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[7].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[8].widget)->SetActive(0);
    m_editHull->SetActive(0);
    m_editRig->SetActive(0);
    m_editHullSum->SetActive(0);
    m_editRigSum->SetActive(0);
    m_editRigSum->Update();

    g_townPath->ReadKey(g_strShipYard_73, g_strEBuyButClass, m_buyButClassText);
    g_townPath->ReadKey(g_strShipYard_74, g_strEBuyButSell, m_buyButSellText);
    g_townPath->ReadKey(g_strShipYard_75, g_strEBuyButMoney, m_buyButMoneyText);
    g_townPath->ReadKey(g_strShipYard_76, g_strTGold, m_goldFormat);
    g_townPath->ResolveKey(m_shipNames[0], g_strShipYardYourShip);
    strcpy(m_shipNames[1], g_emptyShipName);

    m_actionMode = 0;
    m_selectedRow = 0;
    unk_14014 = -1;

    m_scroll = reinterpret_cast<TWN_EDITBOX *>(
        TWN_CreateTextBox(g_strShipYard_77, g_strScrollShip, reinterpret_cast<void *>(m_backgroundSurface), m_ui2d, 0,
                          &m_editLayout, reinterpret_cast<int>(TWN_NoopCallback), reinterpret_cast<int>(this)));
    m_scroll->SetPageSize(m_editShip->m_visibleLines);

    g_townPath->GetRectKey(g_strShipYard_78, g_strShipspriteRect, reinterpret_cast<int *>(&m_shipSpriteRect),
                           g_uiScaleX, g_uiScaleY);
    g_townPath->GetKeyInto(g_strShipYard_79, g_strShipYardBoatWelcome, m_boatWelcome);

    int count = 0;
    if (g_worldData->m_shipCount > 0)
    {
        do
        {
            ENGINE_CONFIG *info = reinterpret_cast<ENGINE_CONFIG *>(g_gameInfo);
            sprintf(Buffer, g_strResourceTextsGoodsShipsTxt, info->language, g_worldData->m_ships[count].m_filename);
            TWN_ReadFile(Buffer, m_shipDescriptions[count], 0x200);
            sprintf(Buffer, g_strGoodsShipsSLgTga, g_worldData->m_ships[count].m_filename);
            m_shipImages[count] = static_cast<dword>(TWN_LoadImage(Buffer, g_emptyShipImagePrefix));
            ++count;
        } while (count < g_worldData->m_shipCount);
    }

    m_dragTimer = 0;
    m_fleetIndex = 0;
    m_dragTarget = -1;
}

// 0x10004CC0 (slot 1)
void TWN_SHIPYARD::Show()
{
    char buffer[256];
    char islandPath[256];
    char temp[256];
    int i;
    int k;
    int lastClass;
    const char *filename;

    if (!m_created)
    {
        Create();
        m_created = 1;
    }

    g_selectedShip = g_fleetShips[m_fleetIndex];
    g_shipIndex = static_cast<dword>(TWN_FindShipIndex(g_selectedShip));

    if (m_fleetIndex == 0)
        static_cast<TWN_BUTTON *>(m_buttonSlots[10].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[9].widget)->SetActive(m_fleetIndex < static_cast<int>(g_fleetCount) - 1);

    int levelReduction = (*g_shipRankNumPtr - 1) / 2;
    m_minClass = 6 - levelReduction;
    if (m_minClass < 1)
        m_minClass = 1;

    static_cast<TWN_BUTTON *>(m_buttonSlots[1].widget)->SetState(m_fleetIndex != 0 ? 3 : 0);
    if (m_fleetIndex != 0 && reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_slot == 0)
        static_cast<TWN_BUTTON *>(m_buttonSlots[1].widget)->SetState(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[3].widget)->SetState(m_fleetIndex != 0 ? 3 : 0);

    TWN_IDF idf;
    m_editTitle->SetText(g_emptyIslandTitle);
    if (idf.Open(::g_strIslandsIdfPath))
    {
        if (strlen(reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip)->islandName))
        {
            int record = idf.FindRecord(g_strNameField, reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip)->islandName);
            if (record >= 0)
            {
                sprintf(islandPath, g_strResourceTextsGoodsIslandsNme,
                        reinterpret_cast<ENGINE_CONFIG *>(g_gameInfo)->language, idf.GetField(record, g_strName_8));
                TWN_ReadFile(islandPath, temp, 0x100);
                sprintf(buffer, m_titleText, temp);
                m_editTitle->SetText(buffer);
            }
        }
        idf.Close();
    }

    memset(m_islandLines, 0, 0x1000);
    sprintf(buffer, g_strResourceImagesGoodsIslandsSht, reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip)->islandName);
    FILE *file = fopen(buffer, g_strReadMode);
    m_islandLineCount = 0;
    if (file)
    {
        while (1)
        {
            if (feof(file))
                break;
            char *line = m_islandLines[m_islandLineCount];
            fgets(line, 64, file);
            while (strlen(line))
            {
                if (line[strlen(line) - 1] >= 32)
                    break;
                line[strlen(line) - 1] = 0;
            }
            ++m_islandLineCount;
        }
    }

    lastClass = -1;
    m_shipListShipIndex[0] = -1;
    m_shipListShipIndex[1] = -1;
    m_itemCount = 2;
    i = 0;
    for (; i < g_worldData->m_shipCount; ++i)
    {
        if (g_worldData->m_ships[i].m_class >= m_minClass - 1 && g_worldData->m_ships[i].m_class <= 6)
        {
            filename = g_worldData->m_ships[i].m_filename;
            if (!filename)
                continue;
            bool found = false;
            for (k = 0; k < m_islandLineCount; ++k)
            {
                if (!_strcmpi(filename, m_islandLines[k]))
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                continue;

            if (lastClass != g_worldData->m_ships[i].m_class)
            {
                lastClass = g_worldData->m_ships[i].m_class;
                m_shipListShipIndex[m_itemCount] = g_worldData->m_ships[i].m_class + 100;
                ++m_itemCount;
            }

            sprintf(buffer, g_strResourceTextsGoodsShipsNme, reinterpret_cast<ENGINE_CONFIG *>(g_gameInfo)->language,
                    g_worldData->m_ships[i].m_filename);
            TWN_ReadFile(buffer, m_shipNames[m_itemCount], 0x40);
            strcpy(g_worldData->m_ships[i].m_type, m_shipNames[m_itemCount]);
            m_shipListShipIndex[m_itemCount] = i;
            ++m_itemCount;
        }
    }

    SelectItem(static_cast<int>(g_shipIndex) >= 0 ? 0 : 3);

    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullRatio =
        static_cast<float>(reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullCur)
        / static_cast<float>(reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullMax);
    int hullPercent = static_cast<int>(reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullRatio * 100.0f + 0.5f);
    m_hullBase = hullPercent;
    int rigPercent = static_cast<int>(GetRigPercent());
    m_rigBase = rigPercent;
    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_rigRatio = static_cast<float>(rigPercent) * 0.0099999998f;
    m_hullTarget = m_hullBase;
    m_rigTarget = m_rigBase;

    UpdateCost();
    sprintf(buffer, m_statDescs[19].text, m_cannonCost + m_shipValue);
    m_editSumma->SetText(buffer);
    sprintf(buffer, m_statDescs[20].text, m_hullRepairAllCost + m_rigRepairAllCost);
    m_editDamages->SetText(buffer);
    sprintf(buffer, m_buyButClassText, m_minClass);
    m_editHelp->SetText(buffer);

    TWN_BlitImage(static_cast<int>(m_screenSurface), static_cast<int>(m_backgroundSurface), 0, 0, 0);
    m_scroll->SetScrollRange(0, 0, m_itemCount);
    m_ui2d->SetModal(0);
    m_ui2d->Reset();
    m_refresh = 1;
}

// 0x10005310
void TWN_SHIPYARD::UpdateCost()
{
    char buffer[256];
    GAME_SHIP *record = &g_worldData->m_ships[static_cast<int>(g_shipIndex)];

    int sellPrice = record->m_sellprice;
    int buyPrice = record->m_buyprice;
    int modifier = static_cast<int>(g_priceModifier) + static_cast<int>(g_tradeSkillBonus);
    float spread = fabs(buyPrice - sellPrice) * 0.5;
    spread *= modifier;
    spread *= 0.01f;
    int lowPrice = static_cast<int>(sellPrice + spread);
    int highPrice = static_cast<int>(buyPrice - spread);
    if (lowPrice > highPrice)
        lowPrice = highPrice;

    // Reuse the sell-price local for the rounded price to match the reference
    // stack slot layout.
    sellPrice = 100 * (lowPrice / 100);
    int rigBase = m_rigBase;
    int hullBase = m_hullBase;

    m_shipValue = static_cast<int>((((float)(hullBase * 0.01f)) * 0.375f + ((float)(rigBase * 0.01f)) * 0.125f + 0.5f)
                                   * sellPrice);

    int hullModifier = 0;
    int rigModifier = 0;
    if (g_regionFlags & 0x10)
        hullModifier = 7 - record->m_class;
    if (g_regionFlags & 4)
    {
        int classModifier = 7 - record->m_class;
        rigModifier = static_cast<int>(static_cast<float>(classModifier) * 0.5f);
    }

    int hullCost;
    {
        int damage = m_hullTarget - hullBase;
        float fraction = static_cast<float>(damage) * 0.01f;
        hullCost = static_cast<int>(fraction * sellPrice * 0.25f - damage * hullModifier);
    }
    m_hullRepairCost = hullCost;

    int rigCost;
    {
        int damage = m_rigTarget - rigBase;
        float fraction = static_cast<float>(damage) * 0.01f;
        rigCost = static_cast<int>(fraction * sellPrice * 0.125f - damage * rigModifier);
    }
    m_rigRepairCost = rigCost;

    int hullAllCost;
    {
        int damage = 100 - hullBase;
        float fraction = static_cast<float>(damage) * 0.01f;
        hullAllCost = static_cast<int>(fraction * sellPrice * 0.25f - damage * hullModifier);
    }
    m_hullRepairAllCost = hullAllCost;

    int rigAllCost;
    {
        int damage = 100 - rigBase;
        float fraction = static_cast<float>(damage) * 0.01f;
        rigAllCost = static_cast<int>(fraction * sellPrice * 0.125f - damage * rigModifier);
    }
    m_rigRepairAllCost = rigAllCost;

    if (hullCost < 0)
        m_hullRepairCost = 0;
    if (rigCost < 0)
        m_rigRepairCost = 0;
    if (hullAllCost < 0)
        m_hullRepairAllCost = 0;
    if (rigAllCost < 0)
        m_rigRepairAllCost = 0;

    sprintf(buffer, m_goldFormat, m_hullRepairCost);
    m_editHullSum->SetText(buffer);
    sprintf(buffer, m_goldFormat, m_rigRepairCost);
    m_editRigSum->SetText(buffer);
    sprintf(buffer, g_strFormatIntPercent, m_hullTarget);
    m_editHull->SetText(buffer);
    sprintf(buffer, g_strFormatIntPercent2, m_rigTarget);
    m_editRig->SetText(buffer);
}

// 0x10005600 (slot 4)
int TWN_SHIPYARD::Update()
{
    char buffer[256];
    if (m_refresh)
    {
        TWN_GAME_SHIP *player = reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip);
        sprintf(buffer, m_statDescs[18].text, player->items[0]);
        m_editHelp2->SetText(buffer);
        TWN_BlitImage(static_cast<int>(m_screenSurface), static_cast<int>(m_backgroundSurface), 0, 0, 0);
        UpdateMode(m_selectedRow);
        UpdateCost();
        UpdateInfo();
        UpdateWeaponDisplay();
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

// 0x100056C0
void TWN_SHIPYARD::UpdateMode(int selectedRow)
{
    char buffer[256];
    if (selectedRow == 0)
        m_actionMode = 0;
    else if (selectedRow > 1)
        m_actionMode = 1;

    static_cast<TWN_BUTTON *>(m_buttonSlots[1].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[2].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[16].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[3].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[4].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[5].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[6].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[7].widget)->SetActive(0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[8].widget)->SetActive(0);

    m_editHull->SetText(g_emptyHullText);
    m_editHull->SetActive(0);
    m_editRig->SetText(g_emptyRigText);
    m_editRig->SetActive(0);
    m_editBuy->SetText(g_emptyBuyText);
    m_editHullSum->SetText(g_emptyHullSumText);
    m_editHullSum->SetActive(0);
    m_editRigSum->SetText(g_emptyRigSumText);
    m_editRigSum->SetActive(0);
    m_editSumma->SetActive(0);
    m_editSummaNew->SetActive(0);
    m_editDamages->SetActive(0);

    TWN_GAME_SHIP *player = reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip);
    sprintf(buffer, m_statDescs[18].text, player->items[0]);
    m_editHelp2->SetText(buffer);

    switch (m_actionMode)
    {
        case 0:
            m_hullTarget = m_hullBase;
            m_rigTarget = m_rigBase;

            static_cast<TWN_BUTTON *>(m_buttonSlots[1].widget)->SetActive(1);
            static_cast<TWN_BUTTON *>(m_buttonSlots[1].widget)->SetState(m_fleetIndex != 0 ? 3 : 0);
            if (m_fleetIndex != 0 && reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_slot == 0)
                static_cast<TWN_BUTTON *>(m_buttonSlots[1].widget)->SetState(0);

            static_cast<TWN_BUTTON *>(m_buttonSlots[2].widget)->SetActive(1);
            static_cast<TWN_BUTTON *>(m_buttonSlots[16].widget)->SetActive(1);
            static_cast<TWN_BUTTON *>(m_buttonSlots[5].widget)->SetActive(1);
            static_cast<TWN_BUTTON *>(m_buttonSlots[6].widget)->SetActive(1);
            static_cast<TWN_BUTTON *>(m_buttonSlots[7].widget)->SetActive(1);
            static_cast<TWN_BUTTON *>(m_buttonSlots[8].widget)->SetActive(1);

            TWN_DrawText(g_townFont, m_statDescs[12].fontName, m_statDescs[12].fontSize,
                         static_cast<int>(m_screenSurface), m_statDescs[12].x, m_statDescs[12].y, m_statDescs[12].flags,
                         0, m_statDescs[12].color, g_strFormatStr_7, m_statDescs[12].text);
            TWN_DrawText(g_townFont, m_statDescs[13].fontName, m_statDescs[13].fontSize,
                         static_cast<int>(m_screenSurface), m_statDescs[13].x, m_statDescs[13].y, m_statDescs[13].flags,
                         0, m_statDescs[13].color, g_strFormatStr_8, m_statDescs[13].text);

            m_editHull->SetActive(1);
            m_editRig->SetActive(1);
            m_editHullSum->SetActive(1);
            m_editRigSum->SetActive(1);
            UpdateCost();
            m_editSumma->SetActive(1);
            m_editDamages->SetActive(1);
            UpdateCost();
            sprintf(buffer, m_statDescs[19].text, m_cannonCost + m_shipValue);
            m_editSumma->SetText(buffer);
            m_refresh = 1;
            return;

        case 1:
            sprintf(buffer, m_statDescs[19].text, m_buyPrice);
            if (static_cast<int>(g_shipIndex) >= 0)
            {
                static_cast<TWN_BUTTON *>(m_buttonSlots[3].widget)->SetActive(0);
                m_editBuy->SetText(m_buyButSellText);
                m_editSummaNew->SetActive(1);
                m_editSummaNew->SetText(buffer);
            }
            else
            {
                GAME_SHIP *record = &g_worldData->m_ships[m_selectedShip];
                if (m_minClass > record->m_class)
                {
                    static_cast<TWN_BUTTON *>(m_buttonSlots[3].widget)->SetActive(0);
                    m_editSummaNew->SetActive(1);
                    m_editSummaNew->SetText(buffer);
                    sprintf(buffer, m_buyButClassText, m_minClass);
                    m_editBuy->SetText(buffer);
                }
                else if (*TwnShipyardGold() < m_buyPrice)
                {
                    static_cast<TWN_BUTTON *>(m_buttonSlots[3].widget)->SetActive(0);
                    m_editBuy->SetText(m_buyButMoneyText);
                    m_editSummaNew->SetActive(1);
                    m_editSummaNew->SetText(buffer);
                }
                else
                {
                    m_editSummaNew->SetActive(1);
                    m_editSummaNew->SetText(buffer);
                    static_cast<TWN_BUTTON *>(m_buttonSlots[3].widget)->SetActive(1);
                }
            }
            m_refresh = 1;
            return;

        case 2:
            m_editSummaNew->SetActive(1);
            sprintf(buffer, g_strSheatheCostDGold, m_buyPrice);
            m_editSummaNew->SetText(buffer);
            static_cast<TWN_BUTTON *>(m_buttonSlots[4].widget)->SetActive(1);
            m_refresh = 1;
            return;
    }

    m_refresh = 1;
}

// 0x10005C00
void TWN_SHIPYARD::SelectItem(int index)
{
    if (index < 0 || index >= m_itemCount)
        return;
    if (static_cast<int>(g_shipIndex) < 0 && index < 2)
        return;

    m_selectedRow = index;
    if (index <= m_scroll->m_scrollPos)
        m_scroll->SetScrollPos(index);
    if (m_selectedRow >= m_scroll->m_scrollPos + m_scroll->m_pageSize - 1)
        m_scroll->SetScrollPos(m_selectedRow - m_scroll->m_pageSize + 1);

    if (index >= 3)
    {
        m_selectedShip = m_shipListShipIndex[index];
        m_weaponLevel = 0;
    }
    else
    {
        m_selectedShip = static_cast<int>(g_shipIndex);
        m_weaponLevel = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_weaponIndex;
    }

    static_cast<TWN_BUTTON *>(m_buttonSlots[13].widget)->SetActive(0);

    m_selectedWeaponChoice = 0;
    m_weaponChoiceCount = 0;
    int weaponType = g_worldData->m_ships[m_selectedShip].m_weaponType;
    if (weaponType & 1)
        m_weaponChoiceCount = 1;
    if (weaponType & 2)
        ++m_weaponChoiceCount;
    if (weaponType & 4)
        ++m_weaponChoiceCount;
    if (m_weaponChoiceCount)
        --m_weaponChoiceCount;

    int weaponLevel = m_weaponLevel;
    int cannonsTotal = g_worldData->m_ships[m_selectedShip].m_cannonstotal;
    int currentPrice = cannonsTotal * g_worldData->m_cannons[weaponLevel].m_price;

    switch (weaponLevel)
    {
        case 0:
            m_weaponAlts[0].weapon = 1;
            m_weaponAlts[1].weapon = 2;
            break;
        case 1:
            m_weaponAlts[0].weapon = 0;
            m_weaponAlts[1].weapon = 2;
            break;
        case 2:
            m_weaponAlts[0].weapon = 0;
            m_weaponAlts[1].weapon = 1;
            break;
    }

    int diff0 = cannonsTotal * g_worldData->m_cannons[m_weaponAlts[0].weapon].m_price - currentPrice;
    m_cannonCost = 0;
    m_weaponAlts[0].cost = diff0;
    m_weaponAlts[1].cost = cannonsTotal * g_worldData->m_cannons[m_weaponAlts[1].weapon].m_price - currentPrice;
    switch (weaponLevel)
    {
        case 1:
            m_cannonCost = abs(diff0);
            break;
        case 2:
            m_cannonCost = abs(diff0);
            break;
    }

    int sellPrice = g_worldData->m_ships[m_selectedShip].m_sellprice;
    int buyPrice = g_worldData->m_ships[m_selectedShip].m_buyprice;
    m_buyPrice = buyPrice;
    m_sellPrice = sellPrice;
    int modifier = static_cast<int>(g_priceModifier) + static_cast<int>(g_tradeSkillBonus);
    float spread = fabs(buyPrice - sellPrice) * 0.5;
    spread *= modifier;
    spread *= 0.01f;
    m_sellPrice = static_cast<int>(sellPrice + spread);
    m_buyPrice = static_cast<int>(buyPrice - spread);
    if (m_sellPrice > m_buyPrice)
        m_sellPrice = m_buyPrice;
    m_sellPrice = 100 * (m_sellPrice / 100);
    m_buyPrice = 100 * (m_buyPrice / 100);

    m_editDesc->SetText(m_shipDescriptions[m_selectedShip]);
    TWN_BlitRect(static_cast<int>(m_backgroundSurface), static_cast<int>(m_shipImages[m_selectedShip]),
                 &m_shipSpriteRect, 0);
}

// 0x10005F10
void TWN_SHIPYARD::UpdateWeaponDisplay()
{
    char buffer[256];
    int weaponIndex = (m_selectedWeaponChoice == 0) ? m_weaponLevel : m_weaponAlts[m_selectedWeaponChoice - 1].weapon;

    TWN_BlitRectOffset(static_cast<int>(m_screenSurface), m_weapons[weaponIndex].m_image, &m_rCannonRect, 0, 0, 0);
    m_editCannon->SetText(m_weapons[weaponIndex].m_name);

    for (int i = 0; i < m_weaponChoiceCount; ++i)
    {
        TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                     m_statDescs[28 + i].x, m_statDescs[28 + i].y, m_statDescs[28 + i].flags, 0,
                     m_statDescs[28 + i].color, g_strFormatInt_39,
                     g_worldData->m_cannons[m_weaponAlts[i].weapon].m_params[0]);
        TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                     m_statDescs[30 + i].x, m_statDescs[30 + i].y, m_statDescs[30 + i].flags, 0,
                     m_statDescs[30 + i].color, m_statDescs[30 + i].text);

        const char *sign = g_plusSign;
        if (m_weaponAlts[i].cost < 0)
            sign = g_minusSign;
        sprintf(buffer, g_strFormatStrInt, sign, m_weaponAlts[i].cost);
        TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                     m_statDescs[32 + i].x, m_statDescs[32 + i].y, m_statDescs[32 + i].flags, 0,
                     m_statDescs[32 + i].color, buffer);
        TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                     m_statDescs[34 + i].x, m_statDescs[34 + i].y, m_statDescs[34 + i].flags, 0,
                     m_statDescs[34 + i].color, m_statDescs[34 + i].text);
    }

    TWN_BlitRectOffset(static_cast<int>(m_screenSurface), static_cast<int>(g_whiteOverlayImage),
                       &m_weaponRects[m_selectedWeaponChoice], 0, 0, 0);
}

// 0x10006120
void TWN_SHIPYARD::UpdateInfo()
{
    int height;
    int width;
    int left;
    int y;
    char space[256];

    TWN_BlitScaled(static_cast<int>(m_screenSurface), static_cast<int>(m_backgroundSurface), &m_editShip->m_rect, 0, 0,
                   0);
    g_townFont->MeasureText(m_editShip->m_fontName, m_editShip->m_fontSize, 0, g_strWicked, &width, &height);

    int row = m_scroll->m_scrollPos;
    if (row < m_scroll->m_scrollPos + m_scroll->m_pageSize)
    {
        const char *shipName = m_shipNames[row];
        int *listEntry = &m_shipListShipIndex[row];
        do
        {
            if (row < m_itemCount)
            {
                y = m_editShip->m_rect.top + (row - m_scroll->m_scrollPos) * height;
                left = m_editShip->m_rect.left;
                if (row == m_selectedRow)
                {
                    RECT highlight;
                    highlight.left = left;
                    highlight.bottom = y + height;
                    highlight.right = m_editShip->m_rect.right;
                    highlight.top = y;
                    TWN_BlitRect(static_cast<int>(m_screenSurface), static_cast<int>(g_whiteOverlayImage), &highlight,
                                 0);
                }

                if (*listEntry > 100)
                {
                    int classValue = *listEntry - 100;
                    COLORREF color;
                    if (m_minClass > classValue)
                        color = 0x3C3C3C;
                    else
                        color = m_statDescs[21].color;
                    TWN_DrawText(g_townFont, m_editShip->m_fontName, m_editShip->m_fontSize,
                                 static_cast<int>(m_screenSurface), static_cast<int>(g_uiScaleX * 32.0f + left), y, 2,
                                 0, color, m_statDescs[21].text, classValue);
                }
                else
                {
                    TWN_DrawText(g_townFont, m_editShip->m_fontName, m_editShip->m_fontSize,
                                 static_cast<int>(m_screenSurface), left, y, 0, 0, m_editShip->m_color,
                                 g_strFormatStr_9, shipName);
                }
            }
            ++row;
            ++listEntry;
            shipName += 0x44;
        } while (row < m_scroll->m_scrollPos + m_scroll->m_pageSize);
    }

    TWN_BlitScaled(static_cast<int>(m_screenSurface), static_cast<int>(m_backgroundSurface), &m_editChar->m_rect, 0, 0,
                   0);

    GAME_SHIP *record = &g_worldData->m_ships[m_selectedShip];

    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[0].x, m_statDescs[0].y, 0, 0, m_statDescs[0].color, g_strFormatInt_40, record->m_class);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[1].x, m_statDescs[1].y, 0, 0, m_statDescs[1].color, g_strFormatInt_41, record->m_hitpoint);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[2].x, m_statDescs[2].y, 0, 0, m_statDescs[2].color, g_strFormatFloat1Str,
                 static_cast<double>(record->m_speedrate), m_statDescs[2].text);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[3].x, m_statDescs[3].y, 0, 0, m_statDescs[3].color, g_strFormatFloat1,
                 static_cast<double>(record->m_turnrate));
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[4].x, m_statDescs[4].y, 0, 0, m_statDescs[4].color, g_strFormatIntStr, record->m_maxcrew,
                 m_statDescs[4].text);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[5].x, m_statDescs[5].y, 0, 0, m_statDescs[5].color, g_strFormatIntStr2, record->m_mincrew,
                 m_statDescs[5].text);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[6].x, m_statDescs[6].y, 0, 0, m_statDescs[6].color, g_strFormatIntStr3, record->m_capacity,
                 m_statDescs[6].text);

    int cannonBackSum = 0;
    int deckCannonSum = 0;
    for (int i = 0; i < 3; ++i)
    {
        deckCannonSum += g_worldData->m_ships[m_selectedShip].m_deckcannons[i];
        cannonBackSum += g_worldData->m_ships[m_selectedShip].m_cannonback[i];
    }

    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[8].x, m_statDescs[8].y, 0, 0, m_statDescs[8].color, g_strFormatInt_42,
                 cannonBackSum + 2 * deckCannonSum);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[22].x, m_statDescs[22].y, 0, 0, m_statDescs[22].color, g_strFormatIntPlusInt,
                 deckCannonSum, deckCannonSum);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[23].x, m_statDescs[23].y, 0, 0, m_statDescs[23].color, g_strFormatInt_43, cannonBackSum);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[24].x, m_statDescs[24].y, 0, 0, m_statDescs[24].color, g_strFormatInt_44,
                 g_worldData->m_cannons[m_weaponLevel].m_params[0]);

    int chosenWeapon = (m_selectedWeaponChoice == 0) ? m_weaponLevel : m_weaponAlts[m_selectedWeaponChoice - 1].weapon;

    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[25].x, m_statDescs[25].y, 0, 0, m_statDescs[25].color, g_strFormatInt_45,
                 g_worldData->m_cannons[chosenWeapon].m_params[0]);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[26].x, m_statDescs[26].y, 0, 0, m_statDescs[26].color, g_strFormatInt_46,
                 g_worldData->m_cannons[chosenWeapon].m_params[1]);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[27].x, m_statDescs[27].y, 0, 0, m_statDescs[27].color, g_strFormatInt_47,
                 m_weapons[chosenWeapon].m_reload);

    strcpy(space, g_spaceChar);
    if (static_cast<int>(g_shipIndex) >= 0)
        m_editShipType->SetText(g_worldData->m_ships[m_selectedShip].m_type);
    TWN_GAME_SHIP *target = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip);
    m_editShipName->SetText(target->m_shipName);
    g_townFont->MeasureText(m_statDescs[14].fontName, m_statDescs[14].fontSize, 1, space, &width, 0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[10].widget)->Update();
    static_cast<TWN_BUTTON *>(m_buttonSlots[9].widget)->Update();
    m_redraw = 1;
}

// 0x10006830 (slot 5)
int TWN_SHIPYARD::MouseMove(int delta)
{
    POINT pt;
    TWN_GetCursor(&pt);

    int target = m_dragTarget;
    if (target >= 0)
    {
        m_dragTimer -= delta;
        if (m_dragTimer < 0)
        {
            SelectItem(target);
            m_dragTarget = -1;
        }
    }

    static_cast<TWN_BUTTON *>(m_buttonSlots[14].widget)->SetEnabledState(m_editDesc->m_topLine > 0);
    static_cast<TWN_BUTTON *>(m_buttonSlots[15].widget)
        ->SetEnabledState(m_editDesc->m_topLine + m_editDesc->m_visibleLines < m_editDesc->m_lineCount);
    m_ui2d->ProcessEvent(&pt, 275, delta, 0);
    return 1;
}

// 0x100068F0 (slot 7)
BOOL TWN_SHIPYARD::OnNotify(void *message)
{
    if (!message)
        return FALSE;
    MESSAGE_HEAD head = reinterpret_cast<MESSAGE *>(message)->head;
    if (head.type == 23)
        m_fleetIndex = 0;
    return TRUE;
}

// 0x10006940 (slot 6)
int TWN_SHIPYARD::Input(int event, int wParam, int lParam)
{
    POINT pt;
    TWN_GetCursor(&pt);

    int result = 1;
    switch (event)
    {
        case WM_KEYDOWN:
            switch (wParam)
            {
                case VK_ESCAPE:
                {
                    static_cast<TWN_BUTTON *>(m_buttonSlots[0].widget)->m_dragStep = result;
                    static_cast<TWN_BUTTON *>(m_buttonSlots[0].widget)->Update();
                }
                break;
                case VK_UP:
                {
                    int next = m_selectedRow - (m_selectedRow != 3 ? 1 : 3);
                    if (next > 0 && (m_shipListShipIndex[next] > 100 || m_shipListShipIndex[next] < 0))
                        --next;
                    SelectItem(next);
                    m_refresh = result;
                }
                break;
                case VK_DOWN:
                {
                    int next = m_selectedRow + (m_selectedRow != 0 ? 1 : 3);
                    if (next < m_itemCount - 1 && (m_shipListShipIndex[next] > 100 || m_shipListShipIndex[next] < 0))
                        ++next;
                    SelectItem(next);
                    m_refresh = result;
                }
                break;
                default:
                    break;
            }
            break;
        case WM_LBUTTONDOWN:
        {
            for (int i = 0; i < m_weaponChoiceCount + 1; ++i)
            {
                if (PtInRect(&m_weaponRects[i], pt) && m_selectedWeaponChoice != i)
                {
                    m_selectedWeaponChoice = i;
                    if ((i > 0 && *TwnShipyardGold() < m_weaponAlts[i - 1].cost) || m_selectedRow > 0)
                        static_cast<TWN_BUTTON *>(m_buttonSlots[13].widget)->SetActive(0);

                    if (i > 0)
                    {
                        int cost = m_weaponAlts[i - 1].cost;
                        if (*TwnShipyardGold() >= cost && m_selectedRow == 0)
                        {
                            if (m_fleetIndex == 0 || cost >= 0)
                            {
                                static_cast<TWN_BUTTON *>(m_buttonSlots[13].widget)->SetActive(result);
                            }
                            else
                            {
                                static_cast<TWN_BUTTON *>(m_buttonSlots[13].widget)->SetActive(0);
                                if (reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_slot == 0)
                                    static_cast<TWN_BUTTON *>(m_buttonSlots[13].widget)->SetActive(result);
                            }
                        }
                    }
                    if (i == 0)
                        static_cast<TWN_BUTTON *>(m_buttonSlots[13].widget)->SetActive(0);
                    m_refresh = result;
                }
            }
        }
        break;
        case WM_MOUSEWHEEL:
        {
            int wheel = static_cast<short>(static_cast<unsigned int>(wParam) >> 16);
            int delta = static_cast<int>(wheel * 0.0083333338f);
            if (abs(delta) > 0)
            {
                int direction = (delta > 0) ? 38 : 40;
                int steps = abs(delta);
                do
                {
                    Input(256, direction, 0);
                    --steps;
                } while (steps);
            }
        }
        break;
        default:
            break;
    }

    m_ui2d->ProcessEvent(&pt, event, wParam, lParam);
    return result;
}

// 0x10006BA0
void TWN_SHIPYARD::ApplyRepair()
{
    char buffer[256];
    int count = 0;

    if (m_hullBase != m_hullTarget)
    {
        m_hullBase = m_hullTarget;
        int hullValue = static_cast<int>(static_cast<float>(m_hullTarget)
                                         * reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullMax * 0.01f);
        reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullCur = hullValue;
        reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullRatio =
            static_cast<float>(hullValue) / reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullMax;
        if (m_hullTarget == 100)
            reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullCur =
                reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullMax;

        int limit = static_cast<int>((1.0f - reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullRatio) * 16.0f);
        for (int i = 0; i < 16; ++i)
        {
            if (reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_hullDamage[i])
                ++count;
        }
        if (count > limit)
        {
            for (int j = 0; j < 16; ++j)
            {
                if (reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_hullDamage[j])
                {
                    --count;
                    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_hullDamage[j] = 0;
                    if (count <= limit)
                        break;
                }
            }
        }
    }

    if (m_rigBase != m_rigTarget)
    {
        m_rigBase = m_rigTarget;
        reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_rigRatio = static_cast<float>(m_rigBase) * 0.01f;
        if (reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_maxRig <= 0)
            reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_maxRig = 16;

        for (int row = 0; row < reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_maxRig; ++row)
        {
            for (int bit = 0; bit < 32; ++bit)
            {
                if ((reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_rigDamage[row] >> bit) & 1)
                {
                    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_rigDamage[row] &= ~(1 << bit);
                    if (GetRigPercent() >= m_rigBase)
                        break;
                }
            }
            if (GetRigPercent() >= m_rigBase)
                break;
        }
        reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_rigRatio = static_cast<float>(m_rigBase) * 0.01f;
    }

    *TwnShipyardGold() -= m_hullRepairCost + m_rigRepairCost;
    UpdateCost();
    sprintf(buffer, m_statDescs[19].text, m_cannonCost + m_shipValue);
    m_editSumma->SetText(buffer);
    sprintf(buffer, m_statDescs[20].text, m_hullRepairAllCost + m_rigRepairAllCost);
    m_editDamages->SetText(buffer);

    TWN_GAME_SHIP *player = reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip);
    sprintf(buffer, m_statDescs[18].text, player->items[0]);
    m_editHelp2->SetText(buffer);
}

// 0x10006E10
int TWN_SHIPYARD::SelectShip(int index)
{
    if (index < 0)
        return index;

    int value = m_buyPrice;
    g_shipIndex = static_cast<dword>(index);
    int *gold = TwnShipyardGold();
    *gold -= value;
    if (*gold < 0)
        *gold = 0;

    UpdateMode(0);
    m_hullBase = 100;
    m_hullTarget = 100;
    m_rigBase = 100;
    m_rigTarget = 100;
    SelectItem(0);
    UpdateCost();

    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_shipClass =
        g_worldData->m_ships[static_cast<int>(g_shipIndex)].m_class;
    if (reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_shipClass == 7)
        reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_shipClass = 6;
    strcpy(reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->filename,
           g_worldData->m_ships[static_cast<int>(g_shipIndex)].m_filename);
    if (reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->crewCur
        < g_worldData->m_ships[static_cast<int>(g_shipIndex)].m_mincrew)
        reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->crewCur =
            g_worldData->m_ships[static_cast<int>(g_shipIndex)].m_mincrew;
    if (reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->crewCur
        > g_worldData->m_ships[static_cast<int>(g_shipIndex)].m_maxcrew)
        reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->crewCur =
            g_worldData->m_ships[static_cast<int>(g_shipIndex)].m_maxcrew;

    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullCur =
        g_worldData->m_ships[static_cast<int>(g_shipIndex)].m_hitpoint;
    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullMax =
        g_worldData->m_ships[static_cast<int>(g_shipIndex)].m_hitpoint;
    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->hullRatio = 1.0f;
    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->crewMax =
        g_worldData->m_ships[static_cast<int>(g_shipIndex)].m_maxcrew;
    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_weaponIndex = 0;
    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_minCrew =
        g_worldData->m_ships[static_cast<int>(g_shipIndex)].m_mincrew;
    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->crewRatio =
        static_cast<float>(reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->crewCur)
        / reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->crewMax;
    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_rigRatio = 1.0f;
    memset(reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_rigDamage, 0, 0x40);
    memset(reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_hullDamage, 0, 0x40);

    ApplyRepair();
    int result = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->UpdateExperience(0);
    m_refresh = 1;
    return result;
}

// ---------------------------------------------------------------------------
// Callbacks.
// ---------------------------------------------------------------------------

// 0x10006FA0
void __fastcall TWN_ShipyardButtonNotify(TWN_BUTTON *button, TWN_SHIPYARD *self)
{
    char buffer[256];
    BOOL clicked = (button->m_result == 1);
    int dragStep = button->m_dragStep;
    int step = 1;
    TWN_SHIPYARD *shipyard = self;
    if (GetAsyncKeyState(VK_SHIFT) < 0)
        step = 10;

    button->m_dragStep = 0;
    button->m_result = 0;
    TWN_BlitImage(static_cast<int>(shipyard->m_screenSurface),
                  static_cast<int>(shipyard->m_buttonSlots[button->m_id].surfaces[button->m_state]),
                  button->m_rect.left, button->m_rect.top, 1);

    if (clicked || dragStep)
    {
        switch (button->m_id)
        {
            case 12:
                if (dragStep > 0)
                {
                    do
                    {
                        shipyard->Input(256, 38, 0);
                        --dragStep;
                    } while (dragStep);
                }
                break;
            case 11:
                if (dragStep > 0)
                {
                    do
                    {
                        shipyard->Input(256, 40, 0);
                        --dragStep;
                    } while (dragStep);
                }
                break;
            case 10:
            {
                int index = --shipyard->m_fleetIndex;
                g_selectedShip = g_fleetShips[index];
                g_shipIndex = static_cast<dword>(TWN_FindShipIndex(g_selectedShip));
                if (shipyard->m_fleetIndex == 0)
                    button->SetActive(0);
                TWN_SwitchScreen(2);
                static_cast<TWN_BUTTON *>(shipyard->m_buttonSlots[9].widget)->SetActive(1);
                break;
            }
            case 9:
            {
                int index = ++shipyard->m_fleetIndex;
                g_selectedShip = g_fleetShips[index];
                g_shipIndex = static_cast<dword>(TWN_FindShipIndex(g_selectedShip));
                TWN_SwitchScreen(2);
                if (shipyard->m_fleetIndex >= static_cast<int>(g_fleetCount) - 1)
                    button->SetActive(0);
                static_cast<TWN_BUTTON *>(shipyard->m_buttonSlots[10].widget)->SetActive(1);
                break;
            }
            case 16:
                shipyard->m_hullTarget = 100;
                shipyard->UpdateCost();
                while (*TwnShipyardGold() - shipyard->m_rigRepairCost - shipyard->m_hullRepairCost < 0)
                {
                    if (shipyard->m_hullTarget <= shipyard->m_hullBase)
                        break;
                    --shipyard->m_hullTarget;
                    shipyard->UpdateCost();
                }
                shipyard->m_rigTarget = 100;
                shipyard->UpdateCost();
                while (*TwnShipyardGold() - shipyard->m_rigRepairCost - shipyard->m_hullRepairCost < 0)
                {
                    if (shipyard->m_rigTarget <= shipyard->m_rigBase)
                        break;
                    --shipyard->m_rigTarget;
                    shipyard->UpdateCost();
                }
                /* fall through */
            case 2:
                shipyard->ApplyRepair();
                break;
            case 1:
            {
                int shipValue = shipyard->m_shipValue;
                int upgradeCost = shipyard->m_cannonCost;
                reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->filename[0] = 0;
                g_shipIndex = 0xFFFFFFFF;
                *TwnShipyardGold() += upgradeCost + shipValue;
                shipyard->SelectItem(3);
                if (shipyard->m_fleetIndex != 0)
                {
                    reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip)->crewCur +=
                        reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->crewCur;
                    if (reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip)->crewCur
                        > reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip)->crewMax)
                    {
                        reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip)->crewCur =
                            reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip)->crewMax;
                    }
                    reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_locationType = 2;
                    reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip)
                        ->FleetRemove(reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip));

                    if (g_dispatch && reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip)->m_slots[0])
                    {
                        sprintf(buffer, g_strFormatStr_10, reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->title);
                        VAPI_SEND_MESSAGE_OF(g_dispatch)(g_dispatch, 803, 5, 0, g_strS,
                                                         static_cast<int>(strlen(buffer)) + 1, buffer);
                    }
                    else
                    {
                        reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip)
                            ->FleetAssign(reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip));
                    }

                    static_cast<TWN_BUTTON *>(shipyard->m_buttonSlots[10].widget)->m_result = 1;
                    static_cast<TWN_BUTTON *>(shipyard->m_buttonSlots[10].widget)->Update();

                    g_fleetCount = 1;
                    g_fleetShips[0] = g_playerShip;
                    for (int i = 0; i < 7; ++i)
                    {
                        TWN_GAME_SHIP *other = reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip)->fleet[i];
                        if (other && strlen(other->filename))
                        {
                            g_fleetShips[g_fleetCount] = other;
                            ++g_fleetCount;
                        }
                    }
                }
                shipyard->m_refresh = 1;
                break;
            }
            case 3:
                shipyard->SelectShip(shipyard->m_selectedShip);
                TWN_SwitchScreen(2);
                break;
            case 0:
            {
                TWN_GAME_SHIP *player = reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip);
                if (!strlen(player->filename))
                {
                    TWN_WINDOW *window = reinterpret_cast<TWN_WINDOW *>(g_dialogWindow);
                    window->OpenDialog(static_cast<int>(shipyard->m_screenSurface), shipyard->m_boatWelcome, 0, 3,
                                       reinterpret_cast<int>(TWN_ShipyardDialogCallback));
                }
                else
                {
                    TWN_SwitchScreen(15);
                }
                break;
            }
            case 5:
                if (dragStep)
                    shipyard->m_hullTarget -= step;
                if (shipyard->m_hullTarget < shipyard->m_hullBase)
                    shipyard->m_hullTarget = shipyard->m_hullBase;
                shipyard->UpdateCost();
                break;
            case 6:
                if (dragStep)
                    shipyard->m_hullTarget += step;
                if (shipyard->m_hullTarget > 100)
                    shipyard->m_hullTarget = 100;
                shipyard->UpdateCost();
                while (*TwnShipyardGold() - shipyard->m_rigRepairCost - shipyard->m_hullRepairCost < 0)
                {
                    if (shipyard->m_hullTarget <= shipyard->m_hullBase)
                        break;
                    --shipyard->m_hullTarget;
                    shipyard->UpdateCost();
                }
                break;
            case 14:
                if (dragStep)
                {
                    --shipyard->m_editDesc->m_topLine;
                    shipyard->m_editDesc->Update();
                }
                break;
            case 15:
                if (dragStep)
                {
                    ++shipyard->m_editDesc->m_topLine;
                    shipyard->m_editDesc->Update();
                }
                break;
            case 13:
            {
                int choice = shipyard->m_selectedWeaponChoice;
                if (choice <= 0)
                    break;
                *TwnShipyardGold() -= shipyard->m_weaponAlts[choice - 1].cost;
                reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_weaponIndex =
                    shipyard->m_weaponAlts[choice - 1].weapon;
                shipyard->m_refresh = 1;
                shipyard->SelectItem(shipyard->m_selectedRow);
                TWN_SwitchScreen(2);
                break;
            }
            case 7:
                if (dragStep)
                    shipyard->m_rigTarget -= step;
                if (shipyard->m_rigTarget < shipyard->m_rigBase)
                    shipyard->m_rigTarget = shipyard->m_rigBase;
                shipyard->UpdateCost();
                break;
            case 8:
                if (dragStep)
                    shipyard->m_rigTarget += step;
                if (shipyard->m_rigTarget > 100)
                    shipyard->m_rigTarget = 100;
                shipyard->UpdateCost();
                while (*TwnShipyardGold() - shipyard->m_rigRepairCost - shipyard->m_hullRepairCost < 0)
                {
                    if (shipyard->m_rigTarget <= shipyard->m_rigBase)
                        break;
                    --shipyard->m_rigTarget;
                    shipyard->UpdateCost();
                }
                break;
            default:
                break;
        }
    }

    shipyard->m_redraw = 1;
}

// 0x10007710
void __fastcall TWN_ShipyardEditNotify(TWN_TEXTPANEL *edit, TWN_SHIPYARD *self)
{
    char text[256];
    int lineHeight;

    self->m_redraw = 1;
    TWN_BlitScaled(static_cast<int>(self->m_screenSurface), static_cast<int>(self->m_backgroundSurface), &edit->m_rect,
                   0, 0, 0);
    int rectTop = edit->m_rect.top;
    g_townFont->MeasureText(edit->m_fontName, edit->m_fontSize, 0, g_strAbcd, 0, &lineHeight);

    int lineCount = edit->m_lineCount > edit->m_visibleLines ? edit->m_visibleLines : edit->m_lineCount;
    int yOffset = static_cast<int>((edit->m_rect.bottom - lineCount * lineHeight - edit->m_rect.top) * 0.5f);
    for (int i = edit->m_topLine; i < edit->m_visibleLines + edit->m_topLine; ++i)
    {
        if (i < edit->m_lineCount)
        {
            TEXT_LINE *line = &edit->m_lines[i];
            strncpy(text, line->start, line->count);
            text[line->count] = 0;
            int x = static_cast<int>((edit->m_rect.left + edit->m_rect.right) * 0.5f);
            int y = rectTop + yOffset + lineHeight * (i - edit->m_topLine);
            TWN_DrawText(g_townFont, edit->m_fontName, edit->m_fontSize, static_cast<int>(self->m_screenSurface), x, y,
                         1, 0, edit->m_color, g_strFormatStr_11, text);
        }
    }
}

// 0x10007860
void __fastcall TWN_ShipyardEditBuyNotify(TWN_TEXTPANEL *edit, TWN_SHIPYARD *self)
{
    char text[256];
    int lineHeight;

    self->m_redraw = 1;
    int rectTop = edit->m_rect.top;
    g_townFont->MeasureText(edit->m_fontName, edit->m_fontSize, 0, g_strAbcd_2, 0, &lineHeight);

    int yOffset = static_cast<int>((edit->m_rect.bottom - edit->m_lineCount * lineHeight - edit->m_rect.top) * 0.5f);
    for (int i = edit->m_topLine; i < edit->m_visibleLines + edit->m_topLine; ++i)
    {
        if (i < edit->m_lineCount)
        {
            TEXT_LINE *line = &edit->m_lines[i];
            strncpy(text, line->start, line->count);
            text[line->count] = 0;
            int x = static_cast<int>((edit->m_rect.left + edit->m_rect.right) * 0.5f);
            int y = rectTop + yOffset + lineHeight * (i - edit->m_topLine);
            TWN_DrawText(g_townFont, edit->m_fontName, edit->m_fontSize, static_cast<int>(self->m_screenSurface), x, y,
                         1, 0, edit->m_color, g_strFormatStr_12, text);
        }
    }
}

// 0x100079A0
void __fastcall TWN_ShipyardShipSelectNotify(TWN_TEXTPANEL *edit, TWN_SHIPYARD *self)
{
    if (edit->m_result != 100)
        return;

    int index = edit->m_clickLine + self->m_scroll->m_scrollPos;
    if (index >= self->m_itemCount || index < 0)
        return;
    if (self->m_selectedRow == index)
        return;

    int entry = self->m_shipListShipIndex[index];
    if (!((entry >= 0 && entry <= 100) || index == 0))
        return;

    self->SelectItem(index);
    self->m_refresh = 1;
}

// 0x10007A00
void __fastcall TWN_ShipyardSumNotify(TWN_TEXTPANEL *edit, TWN_SHIPYARD *self)
{
    char text[256];
    int lineHeight;

    self->m_redraw = 1;
    TWN_BlitScaled(static_cast<int>(self->m_screenSurface), static_cast<int>(self->m_backgroundSurface), &edit->m_rect,
                   0, 0, 0);
    int rectTop = edit->m_rect.top;
    g_townFont->MeasureText(edit->m_fontName, edit->m_fontSize, 1, g_strAbcd_3, 0, &lineHeight);

    for (int i = edit->m_topLine; i < edit->m_visibleLines + edit->m_topLine; ++i)
    {
        if (i < edit->m_lineCount)
        {
            TEXT_LINE *line = &edit->m_lines[i];
            strncpy(text, line->start, line->count);
            text[line->count] = 0;
            int y = rectTop + lineHeight * (i - edit->m_topLine);
            TWN_DrawText(g_townFont, edit->m_fontName, edit->m_fontSize, static_cast<int>(self->m_screenSurface),
                         edit->m_rect.left, y, 0, 1, edit->m_color, g_strFormatStr_13, text);
        }
    }
}

// 0x10007B00
int __fastcall TWN_ShipyardDialogCallback(int callbackData, int button)
{
    int result;
    if (--button == 0)
    {
        if (!callbackData)
        {
            result = g_worldData->FindShip(g_strTartana);
            if (result >= 0)
            {
                g_selectedShip = g_playerShip;
                reinterpret_cast<TWN_SHIPYARD *>(g_shipyardWindow)->m_buyPrice =
                    g_worldData->m_ships[result].m_buyprice;
                reinterpret_cast<TWN_SHIPYARD *>(g_shipyardWindow)->SelectShip(result);
                TWN_SwitchScreen(15);
                result = reinterpret_cast<int>(g_shipyardWindow);
            }
        }
        else
        {
            result = reinterpret_cast<int>(g_shipyardWindow);
        }
    }
    else
    {
        result = button;
    }
    reinterpret_cast<TWN_SHIPYARD *>(g_shipyardWindow)->m_refresh = 1;
    return result;
}
