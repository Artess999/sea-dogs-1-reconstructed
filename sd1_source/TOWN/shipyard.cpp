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

// 0x100021C0
int TWN_GAME_SHIP::FleetRemove(TWN_GAME_SHIP *other)
{
    int index = 1;
    TWN_GAME_SHIP **entry = &fleet[0];
    while (*entry != other)
    {
        ++index;
        ++entry;
        if (index >= 8)
            return 1;
    }

    if (index < 7)
    {
        TWN_GAME_SHIP **dst = &fleet[index - 1];
        int count = 7 - index;
        do
        {
            *dst = dst[1];
            ++dst;
            --count;
        } while (count);
    }

    fleet[6] = 0;
    return 0;
}

// 0x10002220
int TWN_GAME_SHIP::UpdateExperience(int amount)
{
    TWN_GAME_SHIP *ship = this;
    int result = 0;
    for (;;)
    {
        int accumulatedXp = ship->m_experience + amount;
        ship->m_experience = accumulatedXp;

        int remainingXp = accumulatedXp;
        int rankNum = 1;
        int threshold = 3000;
        int nextThreshold = 3000;
        for (;;)
        {
            remainingXp -= threshold;
            nextThreshold = static_cast<int>(nextThreshold * 1.92f);
            threshold = nextThreshold;
            if (remainingXp <= 0)
                break;
            ++rankNum;
        }

        int previousRankNum = ship->m_rankNum;
        int rankGain = rankNum - previousRankNum;
        if (rankNum > previousRankNum)
        {
            ship->m_rankNum = rankNum;
            int i = 0;
            int count = rankNum + 1;
            ship->m_timeUpdated = 1;
            int stepThreshold = 3000;
            int nextRankXp = 0;
            if (count > 0)
            {
                do
                {
                    if (i)
                    {
                        if (i == 1)
                        {
                            nextRankXp = 3000;
                        }
                        else
                        {
                            stepThreshold = static_cast<int>(stepThreshold * 1.92f);
                            nextRankXp += stepThreshold;
                        }
                    }
                    else
                    {
                        nextRankXp = 0;
                    }
                    ++i;
                } while (i < count);
            }
            ship->m_nextRank = nextRankXp;

            int flags = ship->m_blockFlags;
            if (flags & 4)
            {
                ship->m_freeSkillPoints += 5 * rankGain;
            }
            else if (flags & 8)
            {
                ship->m_freeSkillPoints += 4 * rankGain;
            }
            else
            {
                ship->m_freeSkillPoints += 3 * rankGain;
            }
        }

        result = 6 - (ship->m_rankNum - 1) / 2 - ship->m_shipClass;
        ship->m_level = result;
        if (result < 0)
            ship->m_level = 0;
        if (ship->m_isPlayer == 1)
            return result;

        ship = ship->m_parent;
        if (!ship)
            return result;
        amount /= 2;
    }
}

// 0x10002380
int TWN_GAME_SHIP::FleetAssign(TWN_GAME_SHIP *other)
{
    if (!other)
        return 3;

    int index = other->m_slot;
    if (index < 0 || index >= 6)
        return -1;

    TWN_GAME_SHIP *old = m_slots[index];
    if (old)
    {
        for (int i = 0; i < 6; ++i)
        {
            if (m_slots[i] == old)
            {
                m_slots[i] = 0;
                break;
            }
        }
    }

    m_slots[index] = other;
    other->m_locationType = 0;
    return 0;
}

// 0x10002400
int TWN_GAME_SHIP::TWN_ShipCalc(unsigned int index)
{
    if (index == 9)
        return m_level;
    if (index > 8)
        return 1;

    int result = m_stats[index];
    for (int i = 0; i < 6; ++i)
    {
        if (m_slots[i])
            result += m_slots[i]->m_stats[index];
    }
    result -= m_level;
    if (result < 0)
        return 0;
    return result;
}

// 0x10005270
float TWN_GetRigPercent()
{
    TWN_GAME_SHIP *ship = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip);
    if (ship->m_maxRig <= 0)
        ship->m_maxRig = 16;

    float total = 0.0f;
    int count = ship->m_maxRig;
    if (count > 0)
    {
        int *mask = ship->m_rigDamage;
        int rows = ship->m_maxRig;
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
int TWN_SHIPYARD::Create()
{
    char Buffer[256];
    UI_FORMAT parseBuffer;

    m_ui2d = new TWN_2D(g_api, 0);
    m_backgroundSurface =
        static_cast<dword>(TWN_CreateImage(g_townPath->GetKey(g_strShipYard, g_strBackground_2), g_pathPrefix));
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);

    m_screenRect.left = static_cast<LONG>(g_screenLeft);
    m_screenRect.top = static_cast<LONG>(g_screenTop);
    m_screenRect.right = static_cast<LONG>(g_screenRight);
    m_screenRect.bottom = static_cast<LONG>(g_screenBottom);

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

    m_buttonSlots[10].widget->SetActive(0);
    if (g_fleetCount == 1)
        m_buttonSlots[9].widget->SetActive(0);

    m_buttonSlots[5].widget->m_flags |= 0x10;
    m_buttonSlots[6].widget->m_flags |= 0x10;
    m_buttonSlots[7].widget->m_flags |= 0x10;
    m_buttonSlots[8].widget->m_flags |= 0x10;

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

            GAME_CANNON_RECORD &cannon = g_worldData->m_cannons[i];
            strcpy(m_weapons[i].m_filename, cannon.filename);
            m_weapons[i].m_price = cannon.price;
            m_weapons[i].m_param0 = cannon.params[0];
            m_weapons[i].m_param1 = cannon.params[1];
            m_weapons[i].m_reload = cannon.reloadTime;

            sprintf(Buffer, g_strGoodsGoodsS64Tga, m_weapons[i].m_filename);
            m_weapons[i].m_image = TWN_LoadImage(Buffer, g_emptyWeaponPrefix);
        }
    }

    m_editHelp2 = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(g_strCommon_4, g_strEditHelp_2, static_cast<int>(m_backgroundSurface), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify), reinterpret_cast<int>(this), m_ui2d));

    m_buttonSlots[1].widget->SetActive(0);
    m_buttonSlots[2].widget->SetActive(0);
    m_buttonSlots[16].widget->SetActive(0);
    m_buttonSlots[3].widget->SetActive(0);
    m_buttonSlots[4].widget->SetActive(0);
    m_buttonSlots[5].widget->SetActive(0);
    m_buttonSlots[6].widget->SetActive(0);
    m_buttonSlots[7].widget->SetActive(0);
    m_buttonSlots[8].widget->SetActive(0);
    m_editHull->SetActive(0);
    m_editRig->SetActive(0);
    m_editHullSum->SetActive(0);
    m_editRigSum->SetActive(0);
    m_editRigSum->GetCallback();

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
        char *description = m_shipDescriptions[0];
        dword *image = m_shipImages;
        do
        {
            TOWN_GAME_INFO *info = reinterpret_cast<TOWN_GAME_INFO *>(g_gameInfo);
            sprintf(Buffer, g_strResourceTextsGoodsShipsTxt, info->m_name, g_worldData->m_ships[count].filename);
            TWN_ReadFile(Buffer, description, 0x200);
            sprintf(Buffer, g_strGoodsShipsSLgTga, g_worldData->m_ships[count].filename);
            *image = static_cast<dword>(TWN_LoadImage(Buffer, g_emptyShipImagePrefix));
            ++count;
            description += 0x200;
            ++image;
        } while (count < g_worldData->m_shipCount);
    }

    m_dragTimer = 0;
    m_fleetIndex = 0;
    m_dragTarget = -1;
    return reinterpret_cast<int>(g_worldData);
}

// 0x10004CC0 (slot 1)
void TWN_SHIPYARD::Show()
{
    char buffer[256];
    char temp[256];

    if (!m_created)
    {
        Create();
        m_created = 1;
    }

    g_selectedShip = g_fleetShips[m_fleetIndex];
    g_shipIndex = static_cast<dword>(TWN_FindShipIndex(g_selectedShip));

    if (m_fleetIndex == 0)
        m_buttonSlots[10].widget->SetActive(0);
    m_buttonSlots[9].widget->SetActive(static_cast<dword>(m_fleetIndex) < g_fleetCount - 1);

    int levelReduction = (*g_monthCountPtr - 1) / 2;
    m_minClass = 6 - levelReduction;
    if (m_minClass < 1)
        m_minClass = 1;

    m_buttonSlots[1].widget->SetState(m_fleetIndex != 0 ? 3 : 0);
    if (m_fleetIndex != 0 && reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_slot == 0)
        m_buttonSlots[1].widget->SetState(0);
    m_buttonSlots[3].widget->SetState(m_fleetIndex != 0 ? 3 : 0);

    TWN_IDF idf;
    m_editTitle->SetText(g_emptyIslandTitle);
    if (idf.Open(::g_strIslandsIdfPath))
    {
        TWN_GAME_SHIP *ship = reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip);
        if (strlen(ship->islandName))
        {
            int record = idf.FindRecord(g_strNameField, ship->islandName);
            if (record >= 0)
            {
                const char *name = idf.GetField(record, g_strName_8);
                TOWN_GAME_INFO *info = reinterpret_cast<TOWN_GAME_INFO *>(g_gameInfo);
                sprintf(buffer, g_strResourceTextsGoodsIslandsNme, info->m_name, name);
                TWN_ReadFile(buffer, temp, 0x100);
                sprintf(buffer, m_titleText, temp);
                m_editTitle->SetText(buffer);
            }
        }
        idf.Close();
    }

    memset(m_islandLines, 0, 0x1000);
    TWN_GAME_SHIP *player = reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip);
    sprintf(buffer, g_strResourceImagesGoodsIslandsSht, player->islandName);
    FILE *file = fopen(buffer, g_strReadMode);
    m_islandLineCount = 0;
    if (file)
    {
        while ((file->_flag & 0x10) == 0)
        {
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

    int lastClass = -1;
    m_shipListShipIndex[0] = -1;
    m_shipListShipIndex[1] = -1;
    m_itemCount = 2;
    TWN_DATA *world = g_worldData;
    for (int i = 0; i < world->m_shipCount; ++i)
    {
        int shipClass = world->m_ships[i].shipClass;
        if (shipClass >= m_minClass - 1 && shipClass <= 6)
        {
            const char *filename = world->m_ships[i].filename;
            bool found = false;
            for (int k = 0; k < m_islandLineCount; ++k)
            {
                if (!_strcmpi(filename, m_islandLines[k]))
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                continue;

            if (lastClass != shipClass)
            {
                lastClass = shipClass;
                m_shipListShipIndex[m_itemCount] = shipClass + 100;
                ++m_itemCount;
            }

            TOWN_GAME_INFO *info = reinterpret_cast<TOWN_GAME_INFO *>(g_gameInfo);
            sprintf(buffer, g_strResourceTextsGoodsShipsNme, info->m_name, filename);
            TWN_ReadFile(buffer, m_shipNames[m_itemCount], 0x40);
            int row = m_itemCount;
            strcpy(world->m_ships[i].type, m_shipNames[row]);
            m_shipListShipIndex[row] = i;
            ++m_itemCount;
        }
    }

    SelectItem(static_cast<int>(g_shipIndex) < 0 ? 3 : 0);

    TWN_GAME_SHIP *ship = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip);
    double hullRatio = static_cast<double>(ship->hullCur) / static_cast<double>(ship->hullMax);
    ship->hullRatio = static_cast<float>(hullRatio);
    int hullPercent = static_cast<int>(hullRatio * 100.0 + 0.5);
    m_hullBase = hullPercent;
    int rigPercent = static_cast<int>(TWN_GetRigPercent());
    m_rigBase = rigPercent;
    m_hullTarget = m_hullBase;
    m_rigTarget = m_rigBase;
    ship->m_rigRatio = static_cast<float>(static_cast<double>(m_rigTarget) * 0.0099999998);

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
int TWN_SHIPYARD::UpdateCost()
{
    char buffer[256];
    GAME_SHIP_RECORD *record = &g_worldData->m_ships[static_cast<int>(g_shipIndex)];

    int buyPrice = record->buyPrice;
    int sellPrice = record->sellPrice;
    double spread = fabs(static_cast<double>(buyPrice - sellPrice)) * 0.5
                    * (static_cast<int>(g_priceModifier) + static_cast<int>(g_tradeSkillBonus)) * 0.01f;
    int lowPrice = static_cast<int>(sellPrice + spread);
    int highPrice = static_cast<int>(buyPrice - spread);
    if (lowPrice > highPrice)
        lowPrice = highPrice;

    int rigBase = m_rigBase;
    int hullBase = m_hullBase;
    int roundedPrice = 100 * (lowPrice / 100);
    m_shipValue = static_cast<int>((hullBase * 0.01f * 0.375f + rigBase * 0.01f * 0.125f + 0.5f) * roundedPrice);

    int hullModifier = 0;
    int rigModifier = 0;
    if (g_regionFlags & 0x10)
        hullModifier = 7 - record->shipClass;
    if (g_regionFlags & 4)
        rigModifier = static_cast<int>((7 - record->shipClass) * 0.5f);

    int hullCost = static_cast<int>(static_cast<float>(m_hullTarget - hullBase) * 0.01f * roundedPrice * 0.25f
                                    - (m_hullTarget - hullBase) * hullModifier);
    m_hullRepairCost = hullCost;
    int rigCost = static_cast<int>(static_cast<float>(m_rigTarget - rigBase) * 0.01f * roundedPrice * 0.125f
                                   - (m_rigTarget - rigBase) * rigModifier);
    m_rigRepairCost = rigCost;
    int hullAllCost = static_cast<int>(static_cast<float>(100 - hullBase) * 0.01f * roundedPrice * 0.25f
                                       - (100 - hullBase) * hullModifier);
    m_hullRepairAllCost = hullAllCost;
    int rigAllCost = static_cast<int>(static_cast<float>(100 - rigBase) * 0.01f * roundedPrice * 0.125f
                                      - (100 - rigBase) * rigModifier);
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
    return m_editRig->SetText(buffer);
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
int TWN_SHIPYARD::UpdateMode(int selectedRow)
{
    char buffer[256];
    if (selectedRow)
    {
        if (selectedRow > 1)
            m_actionMode = 1;
    }
    else
    {
        m_actionMode = 0;
    }

    m_buttonSlots[1].widget->SetActive(0);
    m_buttonSlots[2].widget->SetActive(0);
    m_buttonSlots[16].widget->SetActive(0);
    m_buttonSlots[3].widget->SetActive(0);
    m_buttonSlots[4].widget->SetActive(0);
    m_buttonSlots[5].widget->SetActive(0);
    m_buttonSlots[6].widget->SetActive(0);
    m_buttonSlots[7].widget->SetActive(0);
    m_buttonSlots[8].widget->SetActive(0);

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

    int mode = m_actionMode;
    if (mode == 0)
    {
        m_rigTarget = m_rigBase;
        m_hullTarget = m_hullBase;

        m_buttonSlots[1].widget->SetActive(1);
        m_buttonSlots[1].widget->SetState(m_fleetIndex != 0 ? 3 : 0);
        if (m_fleetIndex != 0 && reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_slot == 0)
            m_buttonSlots[1].widget->SetState(0);

        m_buttonSlots[2].widget->SetActive(1);
        m_buttonSlots[16].widget->SetActive(1);
        m_buttonSlots[5].widget->SetActive(1);
        m_buttonSlots[6].widget->SetActive(1);
        m_buttonSlots[7].widget->SetActive(1);
        m_buttonSlots[8].widget->SetActive(1);

        TWN_DrawText(g_townFont, m_statDescs[12].fontName, m_statDescs[12].fontSize, static_cast<int>(m_screenSurface),
                     m_statDescs[12].x, m_statDescs[12].y, m_statDescs[12].flags, 0, m_statDescs[12].color,
                     g_strFormatStr_7, m_statDescs[12].text);
        TWN_DrawText(g_townFont, m_statDescs[13].fontName, m_statDescs[13].fontSize, static_cast<int>(m_screenSurface),
                     m_statDescs[13].x, m_statDescs[13].y, m_statDescs[13].flags, 0, m_statDescs[13].color,
                     g_strFormatStr_8, m_statDescs[13].text);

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
        return 1;
    }

    if (mode == 1)
    {
        sprintf(buffer, m_statDescs[19].text, m_buyPrice);
        if (static_cast<int>(g_shipIndex) < 0)
        {
            GAME_SHIP_RECORD *record = &g_worldData->m_ships[m_selectedShip];
            if (m_minClass <= record->shipClass)
            {
                if (*TwnShipyardGold() >= m_buyPrice)
                {
                    m_editSummaNew->SetActive(1);
                    m_editSummaNew->SetText(buffer);
                    m_buttonSlots[3].widget->SetActive(1);
                }
                else
                {
                    m_buttonSlots[3].widget->SetActive(0);
                    m_editBuy->SetText(m_buyButMoneyText);
                    m_editSummaNew->SetActive(1);
                    m_editSummaNew->SetText(buffer);
                }
            }
            else
            {
                m_buttonSlots[3].widget->SetActive(0);
                m_editSummaNew->SetActive(1);
                m_editSummaNew->SetText(buffer);
                sprintf(buffer, m_buyButClassText, m_minClass);
                m_editBuy->SetText(buffer);
            }
        }
        else
        {
            m_buttonSlots[3].widget->SetActive(0);
            m_editBuy->SetText(m_buyButSellText);
            m_editSummaNew->SetActive(1);
            m_editSummaNew->SetText(buffer);
        }
        m_refresh = 1;
        return 1;
    }

    if (mode == 2)
    {
        m_editSummaNew->SetActive(1);
        sprintf(buffer, g_strSheatheCostDGold, m_buyPrice);
        m_editSummaNew->SetText(buffer);
        m_buttonSlots[4].widget->SetActive(1);
        m_refresh = 1;
        return 1;
    }

    m_refresh = 1;
    return 1;
}

// 0x10005C00
void TWN_SHIPYARD::SelectItem(int index)
{
    if (index < 0 || index >= m_itemCount)
        return;
    if (static_cast<int>(g_shipIndex) < 0 && index < 2)
        return;

    m_selectedRow = index;
    TWN_EDITBOX *scroll = m_scroll;
    if (index <= scroll->m_scrollPos)
        scroll->SetScrollPos(index);
    if (m_selectedRow >= scroll->m_scrollPos + scroll->m_pageSize - 1)
        scroll->SetScrollPos(m_selectedRow - scroll->m_pageSize + 1);

    if (index < 3)
    {
        m_selectedShip = static_cast<int>(g_shipIndex);
        m_weaponLevel = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_weaponIndex;
    }
    else
    {
        m_weaponLevel = 0;
        m_selectedShip = m_shipListShipIndex[index];
    }

    m_buttonSlots[13].widget->SetActive(0);

    m_selectedWeaponChoice = 0;
    m_weaponChoiceCount = 0;
    GAME_SHIP_RECORD *record = &g_worldData->m_ships[m_selectedShip];
    int weaponType = record->weaponType;
    if (weaponType & 1)
        m_weaponChoiceCount = 1;
    if (weaponType & 2)
        ++m_weaponChoiceCount;
    if (weaponType & 4)
        ++m_weaponChoiceCount;
    if (m_weaponChoiceCount)
        --m_weaponChoiceCount;

    int weaponLevel = m_weaponLevel;
    int cannonsTotal = record->cannonsTotal;
    TWN_DATA *world = g_worldData;
    int currentPrice = cannonsTotal * world->m_cannons[weaponLevel].price;

    if (weaponLevel)
    {
        if (weaponLevel != 1)
        {
            if (weaponLevel == 2)
            {
                m_weaponAlts[0].weapon = 0;
                m_weaponAlts[1].weapon = 1;
            }
        }
        else
        {
            m_weaponAlts[0].weapon = 0;
            m_weaponAlts[1].weapon = 2;
        }
    }
    else
    {
        m_weaponAlts[0].weapon = 1;
        m_weaponAlts[1].weapon = 2;
    }

    int altPrice0 = cannonsTotal * world->m_cannons[m_weaponAlts[0].weapon].price;
    int diff0 = altPrice0 - currentPrice;
    m_cannonCost = 0;
    m_weaponAlts[0].cost = diff0;
    m_weaponAlts[1].cost = cannonsTotal * world->m_cannons[m_weaponAlts[1].weapon].price - currentPrice;
    if (static_cast<unsigned int>(weaponLevel - 1) <= 1)
        m_cannonCost = abs(diff0);

    int buyPrice = record->buyPrice;
    int sellPrice = record->sellPrice;
    m_buyPrice = buyPrice;
    int modifier = static_cast<int>(g_priceModifier) + static_cast<int>(g_tradeSkillBonus);
    m_sellPrice = sellPrice;
    double spread =
        fabs(static_cast<double>(buyPrice - sellPrice)) * 0.5 * static_cast<double>(modifier) * 0.0099999998;
    int adjustedSell = static_cast<int>(static_cast<double>(sellPrice) + spread);
    m_sellPrice = adjustedSell;
    int adjustedBuy = static_cast<int>(static_cast<double>(buyPrice) - spread);
    m_buyPrice = adjustedBuy;
    if (adjustedSell > adjustedBuy)
        m_sellPrice = adjustedBuy;
    m_sellPrice = 100 * (m_sellPrice / 100);
    m_buyPrice = 100 * (adjustedBuy / 100);

    m_editDesc->SetText(m_shipDescriptions[m_selectedShip]);
    TWN_BlitRect(static_cast<int>(m_backgroundSurface), static_cast<int>(m_shipImages[m_selectedShip]),
                 &m_shipSpriteRect, 0);
}

// 0x10005F10
int TWN_SHIPYARD::UpdateWeaponDisplay()
{
    char buffer[256];
    int choice = m_selectedWeaponChoice;
    int weaponIndex = choice ? m_weaponAlts[choice - 1].weapon : m_weaponLevel;

    TWN_BlitRectOffset(static_cast<int>(m_screenSurface), m_weapons[weaponIndex].m_image, &m_rCannonRect, 0, 0, 0);
    m_editCannon->SetText(m_weapons[weaponIndex].m_name);

    int count = m_weaponChoiceCount;
    for (int i = 0; i < count; ++i)
    {
        int altWeapon = m_weaponAlts[i].weapon;
        int altCost = m_weaponAlts[i].cost;

        TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                     m_statDescs[28 + i].x, m_statDescs[28 + i].y, m_statDescs[28 + i].flags, 0,
                     m_statDescs[28 + i].color, g_strFormatInt_39, g_worldData->m_cannons[altWeapon].params[0]);
        TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                     m_statDescs[30 + i].x, m_statDescs[30 + i].y, m_statDescs[30 + i].flags, 0,
                     m_statDescs[30 + i].color, m_statDescs[30 + i].text);

        const char *sign = g_plusSign;
        if (altCost < 0)
            sign = g_minusSign;
        sprintf(buffer, g_strFormatStrInt, sign, altCost);
        TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                     m_statDescs[32 + i].x, m_statDescs[32 + i].y, m_statDescs[32 + i].flags, 0,
                     m_statDescs[32 + i].color, buffer);
        TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                     m_statDescs[34 + i].x, m_statDescs[34 + i].y, m_statDescs[34 + i].flags, 0,
                     m_statDescs[34 + i].color, m_statDescs[34 + i].text);
    }

    TWN_BlitRectOffset(static_cast<int>(m_screenSurface), static_cast<int>(g_whiteOverlayImage),
                       &m_weaponRects[m_selectedWeaponChoice], 0, 0, 0);
    return 0;
}

// 0x10006120
int TWN_SHIPYARD::UpdateInfo()
{
    int width = 0;
    int height = 0;
    char space[256];

    TWN_BlitScaled(static_cast<int>(m_screenSurface), static_cast<int>(m_backgroundSurface), &m_editShip->m_rect, 0, 0,
                   0);
    g_townFont->MeasureText(m_editShip->m_fontName, m_editShip->m_fontSize, 0, g_strWicked, &width, &height);

    TWN_EDITBOX *scroll = m_scroll;
    int firstRow = scroll->m_scrollPos;
    int lastRow = firstRow + scroll->m_pageSize;
    int row = firstRow;
    if (firstRow < lastRow)
    {
        int *listEntry = &m_shipListShipIndex[firstRow];
        const char *shipName = m_shipNames[firstRow];
        do
        {
            if (row < m_itemCount)
            {
                int y = (row - firstRow) * height + m_editShip->m_rect.top;
                if (row == m_selectedRow)
                {
                    RECT highlight;
                    highlight.left = m_editShip->m_rect.left;
                    highlight.top = y;
                    highlight.right = m_editShip->m_rect.right;
                    highlight.bottom = y + height;
                    TWN_BlitRect(static_cast<int>(m_screenSurface), static_cast<int>(g_whiteOverlayImage), &highlight,
                                 0);
                }

                int value = *listEntry;
                if (value > 100)
                {
                    int classValue = value - 100;
                    COLORREF color = 0x3C3C3C;
                    if (m_minClass <= classValue)
                        color = m_statDescs[21].color;
                    int x = static_cast<int>(static_cast<double>(m_editShip->m_rect.left)
                                             + static_cast<double>(g_uiScaleX) * 32.0);
                    TWN_DrawText(g_townFont, m_editShip->m_fontName, m_editShip->m_fontSize,
                                 static_cast<int>(m_screenSurface), x, y, 2, 0, color, m_statDescs[21].text,
                                 classValue);
                }
                else
                {
                    TWN_DrawText(g_townFont, m_editShip->m_fontName, m_editShip->m_fontSize,
                                 static_cast<int>(m_screenSurface), m_editShip->m_rect.left, y, 0, 0,
                                 m_editShip->m_color, g_strFormatStr_9, shipName);
                }
            }
            ++row;
            ++listEntry;
            shipName += 0x44;
        } while (row < scroll->m_scrollPos + scroll->m_pageSize);
    }

    TWN_BlitScaled(static_cast<int>(m_screenSurface), static_cast<int>(m_backgroundSurface), &m_editChar->m_rect, 0, 0,
                   0);

    GAME_SHIP_RECORD *record = &g_worldData->m_ships[m_selectedShip];

    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[0].x, m_statDescs[0].y, 0, 0, m_statDescs[0].color, g_strFormatInt_40, record->shipClass);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[1].x, m_statDescs[1].y, 0, 0, m_statDescs[1].color, g_strFormatInt_41, record->hitPoint);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[2].x, m_statDescs[2].y, 0, 0, m_statDescs[2].color, g_strFormatFloat1Str,
                 static_cast<double>(record->speedRate), m_statDescs[2].text);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[3].x, m_statDescs[3].y, 0, 0, m_statDescs[3].color, g_strFormatFloat1,
                 static_cast<double>(record->turnRate));
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[4].x, m_statDescs[4].y, 0, 0, m_statDescs[4].color, g_strFormatIntStr, record->maxCrew,
                 m_statDescs[4].text);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[5].x, m_statDescs[5].y, 0, 0, m_statDescs[5].color, g_strFormatIntStr2, record->minCrew,
                 m_statDescs[5].text);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[6].x, m_statDescs[6].y, 0, 0, m_statDescs[6].color, g_strFormatIntStr3, record->capacity,
                 m_statDescs[6].text);

    int cannonBackSum = 0;
    int deckCannonSum = 0;
    for (int i = 0; i < 3; ++i)
    {
        cannonBackSum += record->cannonBack[i];
        deckCannonSum += record->deckCannons[i];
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
                 g_worldData->m_cannons[m_weaponLevel].params[0]);

    int chosenWeapon;
    if (m_selectedWeaponChoice)
        chosenWeapon = m_weaponAlts[m_selectedWeaponChoice - 1].weapon;
    else
        chosenWeapon = m_weaponLevel;

    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[25].x, m_statDescs[25].y, 0, 0, m_statDescs[25].color, g_strFormatInt_45,
                 g_worldData->m_cannons[chosenWeapon].params[0]);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[26].x, m_statDescs[26].y, 0, 0, m_statDescs[26].color, g_strFormatInt_46,
                 g_worldData->m_cannons[chosenWeapon].params[1]);
    TWN_DrawText(g_townFont, m_editChar->m_fontName, m_editChar->m_fontSize, static_cast<int>(m_screenSurface),
                 m_statDescs[27].x, m_statDescs[27].y, 0, 0, m_statDescs[27].color, g_strFormatInt_47,
                 m_weapons[chosenWeapon].m_reload);

    strcpy(space, g_spaceChar);
    if (static_cast<int>(g_shipIndex) >= 0)
        m_editShipType->SetText(g_worldData->m_ships[m_selectedShip].type);
    TWN_GAME_SHIP *target = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip);
    m_editShipName->SetText(target->typeName);
    g_townFont->MeasureText(m_statDescs[14].fontName, m_statDescs[14].fontSize, 1, space, &width, 0);
    m_buttonSlots[10].widget->GetCallback();
    m_buttonSlots[9].widget->GetCallback();
    m_redraw = 1;
    return 1;
}

// 0x10006830 (slot 5)
int TWN_SHIPYARD::MouseMove(int delta)
{
    POINT pt;
    TWN_GetCursor(&pt);

    int target = m_dragTarget;
    if (target >= 0)
    {
        int remaining = m_dragTimer - delta;
        m_dragTimer = remaining;
        if (remaining < 0)
        {
            SelectItem(target);
            m_dragTarget = -1;
        }
    }

    TWN_TEXTPANEL *desc = m_editDesc;
    m_buttonSlots[14].widget->SetEnabledState(desc->m_topLine > 0);
    m_buttonSlots[15].widget->SetEnabledState(desc->m_topLine + desc->m_visibleLines < desc->m_lineCount);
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

    switch (event)
    {
        case 256:
            switch (wParam)
            {
                case 27:
                {
                    TWN_BUTTON *button = m_buttonSlots[0].widget;
                    button->m_dragStep = 1;
                    button->GetCallback();
                }
                break;
                case 38:
                {
                    int next = m_selectedRow - (m_selectedRow != 3 ? 1 : 3);
                    if (next > 0 && static_cast<unsigned int>(m_shipListShipIndex[next]) > 100)
                        --next;
                    SelectItem(next);
                    m_refresh = 1;
                }
                break;
                case 40:
                {
                    int next = m_selectedRow + (m_selectedRow != 0 ? 1 : 3);
                    if (next < m_itemCount - 1 && static_cast<unsigned int>(m_shipListShipIndex[next]) > 100)
                        ++next;
                    SelectItem(next);
                    m_refresh = 1;
                }
                break;
                default:
                    break;
            }
            break;
        case 513:
        {
            for (int i = 0; i < m_weaponChoiceCount + 1; ++i)
            {
                if (PtInRect(&m_weaponRects[i], pt) && m_selectedWeaponChoice != i)
                {
                    m_selectedWeaponChoice = i;
                    if ((i > 0 && *TwnShipyardGold() < m_weaponAlts[i - 1].cost) || m_selectedRow > 0)
                        m_buttonSlots[13].widget->SetActive(0);

                    BOOL first = (i == 0);
                    if (i > 0)
                    {
                        int cost = m_weaponAlts[i - 1].cost;
                        if (*TwnShipyardGold() >= cost && m_selectedRow == 0)
                        {
                            BOOL canRefit = FALSE;
                            if (m_fleetIndex == 0 || cost >= 0)
                            {
                                canRefit = TRUE;
                            }
                            else
                            {
                                m_buttonSlots[13].widget->SetActive(0);
                                if (reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_slot == 0)
                                    canRefit = TRUE;
                            }
                            if (canRefit)
                                m_buttonSlots[13].widget->SetActive(1);
                        }
                        first = (i == 0);
                    }
                    if (first)
                        m_buttonSlots[13].widget->SetActive(0);
                    m_refresh = 1;
                }
            }
        }
        break;
        case 522:
        {
            int wheel = static_cast<short>(static_cast<unsigned int>(wParam) >> 16);
            int delta = static_cast<int>(static_cast<double>(wheel) * 0.0083333338);
            int steps = abs(delta);
            if (steps > 0)
            {
                int direction = (delta <= 0) ? 40 : 38;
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
    return 1;
}

// 0x10006BA0
int TWN_SHIPYARD::ApplyRepair()
{
    char buffer[256];
    TWN_GAME_SHIP *ship = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip);

    if (m_hullBase != m_hullTarget)
    {
        m_hullBase = m_hullTarget;
        int hullValue = static_cast<int>(static_cast<float>(m_hullTarget) * ship->hullMax * 0.01f);
        ship->hullCur = hullValue;
        ship->hullRatio = static_cast<float>(hullValue) / ship->hullMax;
        if (m_hullTarget == 100)
            ship->hullCur = ship->hullMax;

        int limit = static_cast<int>((1.0f - ship->hullRatio) * 16.0f);
        int count = 0;
        for (int i = 0; i < 16; ++i)
        {
            if (ship->m_hullDamage[i])
                ++count;
        }
        if (count > limit)
        {
            for (int j = 0; j < 16; ++j)
            {
                if (ship->m_hullDamage[j])
                {
                    --count;
                    ship->m_hullDamage[j] = 0;
                    if (count <= limit)
                        break;
                }
            }
        }
    }

    if (m_rigBase != m_rigTarget)
    {
        m_rigBase = m_rigTarget;
        ship->m_rigRatio = static_cast<float>(m_rigTarget) * 0.01f;
        if (ship->m_maxRig <= 0)
            ship->m_maxRig = 16;

        for (int row = 0; row < ship->m_maxRig; ++row)
        {
            for (int bit = 0; bit < 32; ++bit)
            {
                if ((ship->m_rigDamage[row] >> bit) & 1)
                {
                    ship->m_rigDamage[row] &= ~(1 << bit);
                    if (static_cast<float>(m_rigTarget) <= TWN_GetRigPercent())
                        break;
                }
            }
            if (static_cast<float>(m_rigTarget) <= TWN_GetRigPercent())
                break;
        }
        ship->m_rigRatio = static_cast<float>(m_rigTarget) * 0.01f;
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
    return 0;
}

// 0x10006E10
int TWN_SHIPYARD::SelectShip(int index)
{
    if (index < 0)
        return index;

    int value = m_buyPrice;
    g_shipIndex = static_cast<dword>(index);
    int *gold = TwnShipyardGold();
    int remaining = *gold - value;
    *gold = remaining;
    if (remaining < 0)
        *gold = 0;

    UpdateMode(0);
    m_hullBase = 100;
    m_hullTarget = 100;
    m_rigBase = 100;
    m_rigTarget = 100;
    SelectItem(0);
    UpdateCost();

    GAME_SHIP_RECORD *record = &g_worldData->m_ships[static_cast<int>(g_shipIndex)];
    TWN_GAME_SHIP *ship = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip);

    ship->m_shipClass = record->shipClass;
    if (ship->m_shipClass == 7)
        ship->m_shipClass = 6;
    strcpy(ship->filename, record->filename);
    if (ship->crewCur < record->minCrew)
        ship->crewCur = record->minCrew;
    if (ship->crewCur > record->maxCrew)
        ship->crewCur = record->maxCrew;

    ship->hullCur = record->hitPoint;
    ship->hullMax = record->hitPoint;
    ship->hullRatio = 1.0f;
    ship->crewMax = record->maxCrew;
    ship->unk_528 = record->minCrew;
    ship->m_weaponIndex = 0;
    ship->crewRatio = static_cast<float>(ship->crewCur) / ship->crewMax;
    ship->m_rigRatio = 1.0f;
    memset(ship->m_rigDamage, 0, 0x40);
    memset(ship->m_hullDamage, 0, 0x40);

    ApplyRepair();
    int result = ship->UpdateExperience(0);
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
    if (GetAsyncKeyState(16) < 0)
        step = 10;

    button->m_dragStep = 0;
    button->m_result = 0;
    TWN_BlitImage(static_cast<int>(self->m_screenSurface),
                  static_cast<int>(self->m_buttonSlots[button->m_id].surfaces[button->m_state]), button->m_rect.left,
                  button->m_rect.top, 1);

    if (clicked || dragStep)
    {
        switch (button->m_id)
        {
            case 12:
                if (dragStep > 0)
                {
                    do
                    {
                        self->Input(256, 38, 0);
                        --dragStep;
                    } while (dragStep);
                }
                self->m_redraw = 1;
                return;
            case 11:
                if (dragStep > 0)
                {
                    do
                    {
                        self->Input(256, 40, 0);
                        --dragStep;
                    } while (dragStep);
                }
                self->m_redraw = 1;
                return;
            case 10:
            {
                int index = self->m_fleetIndex - 1;
                self->m_fleetIndex = index;
                g_selectedShip = g_fleetShips[index];
                g_shipIndex = static_cast<dword>(TWN_FindShipIndex(g_selectedShip));
                if (self->m_fleetIndex == 0)
                    button->SetActive(0);
                TWN_SwitchScreen(2);
                self->m_buttonSlots[9].widget->SetActive(1);
                self->m_redraw = 1;
                return;
            }
            case 9:
            {
                int index = self->m_fleetIndex + 1;
                self->m_fleetIndex = index;
                g_selectedShip = g_fleetShips[index];
                g_shipIndex = static_cast<dword>(TWN_FindShipIndex(g_selectedShip));
                TWN_SwitchScreen(2);
                if (self->m_fleetIndex >= static_cast<int>(g_fleetCount) - 1)
                    button->SetActive(0);
                self->m_buttonSlots[10].widget->SetActive(1);
                self->m_redraw = 1;
                return;
            }
            case 16:
                self->m_hullTarget = 100;
                self->UpdateCost();
                while (*TwnShipyardGold() - self->m_rigRepairCost - self->m_hullRepairCost < 0)
                {
                    if (self->m_hullTarget <= self->m_hullBase)
                        break;
                    --self->m_hullTarget;
                    self->UpdateCost();
                }
                self->m_rigTarget = 100;
                self->UpdateCost();
                while (*TwnShipyardGold() - self->m_rigRepairCost - self->m_hullRepairCost < 0)
                {
                    if (self->m_rigTarget <= self->m_rigBase)
                        break;
                    --self->m_rigTarget;
                    self->UpdateCost();
                }
                /* fall through */
            case 2:
                self->ApplyRepair();
                self->m_redraw = 1;
                return;
            case 1:
            {
                int shipValue = self->m_shipValue;
                int upgradeCost = self->m_cannonCost;
                TWN_GAME_SHIP *target = reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip);
                target->filename[0] = 0;
                g_shipIndex = (dword)-1;
                *TwnShipyardGold() += upgradeCost + shipValue;
                self->SelectItem(3);
                if (self->m_fleetIndex != 0)
                {
                    TWN_GAME_SHIP *player = reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip);
                    player->crewCur += target->crewCur;
                    if (player->crewCur > player->crewMax)
                        player->crewCur = player->crewMax;
                    target->m_locationType = 2;
                    player->FleetRemove(target);

                    if (g_dispatch && player->m_slots[0])
                    {
                        sprintf(buffer, g_strFormatStr_10, target->title);
                        VAPI_SEND_MESSAGE_OF(g_dispatch)(g_dispatch, 803, 5, 0, g_strS,
                                                         static_cast<int>(strlen(buffer)) + 1, buffer);
                    }
                    else
                    {
                        player->FleetAssign(target);
                    }

                    TWN_BUTTON *prev = self->m_buttonSlots[10].widget;
                    prev->m_result = 1;
                    prev->GetCallback();

                    g_fleetCount = 1;
                    g_fleetShips[0] = g_playerShip;
                    int count = 1;
                    for (int i = 0; i < 7; ++i)
                    {
                        TWN_GAME_SHIP *other = player->fleet[i];
                        if (other && strlen(other->filename))
                        {
                            g_fleetShips[count] = other;
                            ++count;
                            g_fleetCount = static_cast<dword>(count);
                        }
                    }
                }
                self->m_refresh = 1;
                self->m_redraw = 1;
                return;
            }
            case 3:
                self->SelectShip(self->m_selectedShip);
                TWN_SwitchScreen(2);
                self->m_redraw = 1;
                return;
            case 0:
            {
                TWN_GAME_SHIP *player = reinterpret_cast<TWN_GAME_SHIP *>(g_playerShip);
                if (strlen(player->filename))
                {
                    TWN_SwitchScreen(15);
                }
                else
                {
                    TWN_WINDOW *window = reinterpret_cast<TWN_WINDOW *>(g_dialogWindow);
                    window->OpenDialog(static_cast<int>(self->m_screenSurface), self->m_boatWelcome, 0, 3,
                                       reinterpret_cast<int>(TWN_ShipyardDialogCallback));
                }
                self->m_redraw = 1;
                return;
            }
            case 5:
                if (dragStep)
                    self->m_hullTarget -= step;
                if (self->m_hullTarget < self->m_hullBase)
                    self->m_hullTarget = self->m_hullBase;
                self->UpdateCost();
                self->m_redraw = 1;
                return;
            case 6:
                if (dragStep)
                    self->m_hullTarget += step;
                if (self->m_hullTarget > 100)
                    self->m_hullTarget = 100;
                self->UpdateCost();
                while (*TwnShipyardGold() - self->m_rigRepairCost - self->m_hullRepairCost < 0)
                {
                    if (self->m_hullTarget <= self->m_hullBase)
                        break;
                    --self->m_hullTarget;
                    self->UpdateCost();
                }
                self->m_redraw = 1;
                return;
            case 14:
                if (dragStep)
                {
                    --self->m_editDesc->m_topLine;
                    self->m_editDesc->GetCallback();
                }
                self->m_redraw = 1;
                return;
            case 15:
                if (dragStep)
                {
                    ++self->m_editDesc->m_topLine;
                    self->m_editDesc->GetCallback();
                }
                self->m_redraw = 1;
                return;
            case 13:
            {
                int choice = self->m_selectedWeaponChoice;
                if (choice <= 0)
                    break;
                int cost = self->m_weaponAlts[choice - 1].cost;
                int weapon = self->m_weaponAlts[choice - 1].weapon;
                self->m_refresh = 1;
                *TwnShipyardGold() -= cost;
                reinterpret_cast<TWN_GAME_SHIP *>(g_selectedShip)->m_weaponIndex = weapon;
                int selectedRow = self->m_selectedRow;
                self->SelectItem(selectedRow);
                TWN_SwitchScreen(2);
                self->m_redraw = 1;
                return;
            }
            case 7:
                if (dragStep)
                    self->m_rigTarget -= step;
                if (self->m_rigTarget < self->m_rigBase)
                    self->m_rigTarget = self->m_rigBase;
                self->UpdateCost();
                self->m_redraw = 1;
                return;
            case 8:
                if (dragStep)
                    self->m_rigTarget += step;
                if (self->m_rigTarget > 100)
                    self->m_rigTarget = 100;
                self->UpdateCost();
                while (*TwnShipyardGold() - self->m_rigRepairCost - self->m_hullRepairCost < 0)
                {
                    if (self->m_rigTarget <= self->m_rigBase)
                        break;
                    --self->m_rigTarget;
                    self->UpdateCost();
                }
                self->m_redraw = 1;
                return;
            default:
                break;
        }
    }

    self->m_redraw = 1;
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

    int lineCount = edit->m_lineCount;
    if (lineCount > edit->m_visibleLines)
        lineCount = edit->m_visibleLines;
    int yOffset = static_cast<int>((edit->m_rect.bottom - rectTop - lineCount * lineHeight) * 0.5f);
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

    int yOffset = static_cast<int>((edit->m_rect.bottom - edit->m_lineCount * lineHeight - rectTop) * 0.5f);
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
    if (button == 1)
    {
        if (!callbackData)
        {
            int shipIndex = g_worldData->FindShip(g_strTartana);
            if (shipIndex >= 0)
            {
                g_selectedShip = g_playerShip;
                TWN_SHIPYARD *self = reinterpret_cast<TWN_SHIPYARD *>(g_shipyardWindow);
                self->m_buyPrice = g_worldData->m_ships[shipIndex].buyPrice;
                self->SelectShip(shipIndex);
                TWN_SwitchScreen(15);
            }
            reinterpret_cast<TWN_SHIPYARD *>(g_shipyardWindow)->m_refresh = 1;
            return reinterpret_cast<int>(g_shipyardWindow);
        }
        reinterpret_cast<TWN_SHIPYARD *>(g_shipyardWindow)->m_refresh = 1;
        return reinterpret_cast<int>(g_shipyardWindow);
    }
    reinterpret_cast<TWN_SHIPYARD *>(g_shipyardWindow)->m_refresh = 1;
    return button - 1;
}
