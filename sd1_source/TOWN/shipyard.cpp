#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "shipyard.h"

// ---------------------------------------------------------------------------
// Game ship helpers.
// ---------------------------------------------------------------------------

static int * TwnShipyardGold()
{
    return reinterpret_cast<int *>(dword_1001F544);
}

// 0x100021C0
int TWN_GAME_SHIP::FleetRemove(TWN_GAME_SHIP * other)
{
    int index = 1;
    TWN_GAME_SHIP ** entry = &fleet[0];
    while (*entry != other)
    {
        ++index;
        ++entry;
        if (index >= 8)
            return 1;
    }

    if (index < 7)
    {
        TWN_GAME_SHIP ** dst = &fleet[index - 1];
        int count = 7 - index;
        do
        {
            *dst = dst[1];
            ++dst;
            --count;
        }
        while (count);
    }

    fleet[6] = 0;
    return 0;
}

// 0x10002220
int TWN_GAME_SHIP::UpdateCrew(int amount)
{
    TWN_GAME_SHIP * ship = this;
    int result = 0;
    for (;;)
    {
        int accumulated = ship->timeAccum + amount;
        ship->timeAccum = accumulated;

        int remaining = accumulated;
        int level = 1;
        int threshold = 3000;
        int nextThreshold = 3000;
        for (;;)
        {
            remaining -= threshold;
            nextThreshold = static_cast<int>(
                static_cast<double>(nextThreshold) * 1.92);
            threshold = nextThreshold;
            if (remaining <= 0)
                break;
            ++level;
        }

        int previousLevel = ship->monthCount;
        int diff = level - previousLevel;
        if (level > previousLevel)
        {
            ship->monthCount = level;
            int i = 0;
            int count = level + 1;
            ship->field_088 = 1;
            int stepThreshold = 3000;
            int accumulatedThreshold = 0;
            if (count > 0)
            {
                do
                {
                    if (i)
                    {
                        if (i == 1)
                        {
                            accumulatedThreshold = 3000;
                        }
                        else
                        {
                            stepThreshold = static_cast<int>(
                                static_cast<double>(stepThreshold) * 1.92);
                            accumulatedThreshold += stepThreshold;
                        }
                    }
                    else
                    {
                        accumulatedThreshold = 0;
                    }
                    ++i;
                }
                while (i < count);
            }
            ship->field_084 = accumulatedThreshold;

            int flags = ship->field_864;
            if (flags & 4)
            {
                ship->field_3E0 += 5 * diff;
            }
            else if (flags & 8)
            {
                ship->field_3E0 += 4 * diff;
            }
            else
            {
                ship->field_3E0 += 3 * diff;
            }
        }

        result = 6 - (ship->monthCount - 1) / 2 - ship->field_7C0;
        ship->field_860 = result;
        if (result < 0)
            ship->field_860 = 0;
        if (ship->field_1C4 == 1)
            return result;

        ship = ship->field_128;
        if (!ship)
            return result;
        amount /= 2;
    }
}

// 0x10002380
int TWN_GAME_SHIP::FleetAssign(TWN_GAME_SHIP * other)
{
    if (!other)
        return 3;

    int index = other->field_A3C;
    if (index < 0 || index >= 6)
        return -1;

    TWN_GAME_SHIP * old = field_A40[index];
    if (old)
    {
        for (int i = 0; i < 6; ++i)
        {
            if (field_A40[i] == old)
            {
                field_A40[i] = 0;
                break;
            }
        }
    }

    field_A40[index] = other;
    other->field_4A8 = 0;
    return 0;
}

// 0x10002400
int TWN_GAME_SHIP::TWN_ShipCalc(unsigned int index)
{
    if (index == 9)
        return field_860;
    if (index > 8)
        return 1;

    int result = field_83C[index];
    for (int i = 0; i < 6; ++i)
    {
        if (field_A40[i])
            result += field_A40[i]->field_83C[index];
    }
    result -= field_860;
    if (result < 0)
        return 0;
    return result;
}

// 0x10005270
double TWN_GetRigPercent()
{
    TWN_GAME_SHIP * ship =
        reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F540);
    if (ship->field_7F0 <= 0)
        ship->field_7F0 = 16;

    double total = 0.0;
    int count = ship->field_7F0;
    if (count > 0)
    {
        int * mask = ship->field_7FC;
        int rows = ship->field_7F0;
        do
        {
            double cleared = 0.0;
            for (int i = 0; i < 32; ++i)
            {
                if (((*mask >> i) & 1) == 0)
                    cleared += 1.0;
            }
            double value = (cleared * 0.03125 - 0.0625) * 1.0666667;
            if (value < 0.0)
                value = 0.0;
            ++mask;
            --rows;
            total += value;
        }
        while (rows);
    }
    return total / static_cast<double>(count) * 100.0;
}

// ---------------------------------------------------------------------------
// Shipyard window.
// ---------------------------------------------------------------------------

// 0x10003CA0
TWN_SHIPYARD::TWN_SHIPYARD()
{
    m_2d = 0;
}

// 0x10003CE0
TWN_SHIPYARD::~TWN_SHIPYARD()
{
    TWN_2D * d = m_2d;
    if (d)
    {
        d->~TWN_2D();
        operator delete(d);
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
    TWN_UI_FORMAT_EX parseBuffer;

    m_2d = new TWN_2D(dword_1001F508, 0);
    m_004 = static_cast<dword>(
        TWN_CreateImage(lpFileName->GetKey(aShipyard, aBackground_0),
                        ReturnedString));
    m_018 = 0;
    m_01C = 0;
    m_2d->SetViewport(0, 0);

    m_screenRect.left = static_cast<LONG>(dword_1001DC08);
    m_screenRect.top = static_cast<LONG>(dword_1001DC0C);
    m_screenRect.right = static_cast<LONG>(dword_1001DC10);
    m_screenRect.bottom = static_cast<LONG>(dword_1001DC14);

    m_008 = static_cast<dword>(TWN_CreateSurface(&m_screenRect));
    int secondSurface = TWN_CreateSurface(&m_screenRect);
    TWN_BlitRect(secondSurface, static_cast<int>(m_004),
                 reinterpret_cast<RECT *>(&dword_1001DC08), 0);
    dword_1001F510->v08(m_004);
    m_004 = static_cast<dword>(secondSurface);

    TWN_SyncLayoutRect(aShipyard_0, aVignette0, static_cast<int>(m_004));
    TWN_SyncLayoutRect(aShipyard_1, aVignette1, static_cast<int>(m_004));
    TWN_SyncLayoutRect(aCommon, aVignetteDesc, static_cast<int>(m_004));
    TWN_SyncLayoutRect(aCommon_0, aVignetteMain, static_cast<int>(m_004));

    m_editHelp = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_2, aEdithelp, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify),
                       reinterpret_cast<int>(this), m_2d));
    m_editTitle = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aCommon_1, aEdittitle, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify),
                       reinterpret_cast<int>(this), m_2d));

    lpFileName->ReadKey(aShipyard_3, KeyName, m_titleText);

    TWN_CreateButton(aShipyard_4, aLbExit, static_cast<int>(m_004),
                     0, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[0], m_2d);
    TWN_CreateButton(aShipyard_5, aLbSell, static_cast<int>(m_004),
                     1, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[1], m_2d);
    TWN_CreateButton(aShipyard_6, aLbRepair, static_cast<int>(m_004),
                     2, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[2], m_2d);
    TWN_CreateButton(aShipyard_7, aLbRepairall, static_cast<int>(m_004),
                     16, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[16], m_2d);
    TWN_CreateButton(aShipyard_8, aLbBuy, static_cast<int>(m_004),
                     3, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[3], m_2d);
    TWN_CreateButton(aShipyard_9, aLbUpgrade, static_cast<int>(m_004),
                     4, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[4], m_2d);
    TWN_CreateButton(aShipyard_10, aLbLefthull, static_cast<int>(m_004),
                     5, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[5], m_2d);
    TWN_CreateButton(aShipyard_11, aLbRighthull, static_cast<int>(m_004),
                     6, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[6], m_2d);
    TWN_CreateButton(aShipyard_12, aLbLeftrig, static_cast<int>(m_004),
                     7, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[7], m_2d);
    TWN_CreateButton(aShipyard_13, aLbRightrig, static_cast<int>(m_004),
                     8, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[8], m_2d);
    TWN_CreateButton(aShipyard_14, aLbShipup, static_cast<int>(m_004),
                     12, 0, 31,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[12], m_2d);
    TWN_CreateButton(aShipyard_15, aLbShipdown, static_cast<int>(m_004),
                     11, 0, 31,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[11], m_2d);
    TWN_CreateButton(aShipyard_16, aLbDescup, static_cast<int>(m_004),
                     14, 0, 31,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[14], m_2d);
    TWN_CreateButton(aShipyard_17, aLbDescdown, static_cast<int>(m_004),
                     15, 0, 31,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[15], m_2d);
    TWN_CreateButton(aShipyard_18, aLbPrevship, -1,
                     10, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[10], m_2d);
    TWN_CreateButton(aShipyard_19, aLbNextship, -1,
                     9, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[9], m_2d);
    TWN_CreateButton(aShipyard_20, aLbRefit, -1,
                     13, 0, 15,
                     reinterpret_cast<int>(TWN_ShipyardButtonNotify),
                     reinterpret_cast<int>(this), &m_buttonSlots[13], m_2d);

    m_buttonSlots[10].widget->SetActive(0);
    if (dword_1001EC7C == 1)
        m_buttonSlots[9].widget->SetActive(0);

    m_buttonSlots[5].widget->m_28 |= 0x10;
    m_buttonSlots[6].widget->m_28 |= 0x10;
    m_buttonSlots[7].widget->m_28 |= 0x10;
    m_buttonSlots[8].widget->m_28 |= 0x10;

    TWN_ParseFormat(aShipyard_21, aTitle0, static_cast<int>(m_004),
                    &m_titleDescs[0]);
    {
        for (int i = 1; i < 64; ++i)
        {
            sprintf(Buffer, aTitleD, i);
            if (!TWN_ParseFormat(aShipyard_22, Buffer, static_cast<int>(m_004),
                                 &m_titleDescs[i]))
                break;
        }
    }

    TWN_LoadLayoutRect(aShipyard_23, aRamka, -1, 0, 0,
                       static_cast<int>(m_004), 0);

    m_editChar = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_24, aEditchar, static_cast<int>(m_004), 0,
                       0, reinterpret_cast<int>(this), m_2d));
    m_editCannon = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_25, aEditcannon, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify),
                       reinterpret_cast<int>(this), m_2d));
    m_editDesc = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_26, aEditdesc, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_DrawTextBlock),
                       reinterpret_cast<int>(this), m_2d));
    m_editBuy = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_27, aEditbuy, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditBuyNotify),
                       reinterpret_cast<int>(this), m_2d));
    m_editShipType = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_28, aEditshiptype, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify),
                       reinterpret_cast<int>(this), m_2d));
    m_editShipName = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_29, aEditshipname, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify),
                       reinterpret_cast<int>(this), m_2d));

    {
        for (int i = 0; i < 128; ++i)
        {
            sprintf(Buffer, aSShipD, i);
            if (!TWN_ParseFormatEx(aShipyard_30, Buffer,
                                   static_cast<int>(m_004),
                                   &parseBuffer, 0, 0, 0, 1))
                break;
        }
    }

    lpFileName->GetRectKey(aShipyard_31, aRCannon,
                           reinterpret_cast<int *>(&m_rCannonRect),
                           flt_1001F194, flt_1001F1D8);
    lpFileName->GetIntList(aShipyard_32, aSRect,
                           reinterpret_cast<int *>(&m_shipRect), 0);
    TWN_ScaleRect(&m_shipRect);

    TWN_ParseFormatEx(aShipyard_33, aSClass, static_cast<int>(m_004),
                      &m_statDescs[0], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_34, aSClassorder, static_cast<int>(m_004),
                      &m_statDescs[21], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_35, aSHitpoints, static_cast<int>(m_004),
                      &m_statDescs[1], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_36, aSSpeedrate, static_cast<int>(m_004),
                      &m_statDescs[2], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_37, aSTurnrate, static_cast<int>(m_004),
                      &m_statDescs[3], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_38, aSMaxcrew, static_cast<int>(m_004),
                      &m_statDescs[4], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_39, aSMincrew, static_cast<int>(m_004),
                      &m_statDescs[5], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_40, aSCapacity, static_cast<int>(m_004),
                      &m_statDescs[6], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_41, aSGunports, static_cast<int>(m_004),
                      &m_statDescs[8], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_42, aSBoard, static_cast<int>(m_004),
                      &m_statDescs[22], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_43, aSStern, static_cast<int>(m_004),
                      &m_statDescs[23], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_44, aSCaliberset, static_cast<int>(m_004),
                      &m_statDescs[24], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_45, aSShotweight, static_cast<int>(m_004),
                      &m_statDescs[25], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_46, aSFirerange, static_cast<int>(m_004),
                      &m_statDescs[26], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_47, aSReloadrate, static_cast<int>(m_004),
                      &m_statDescs[27], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_48, aSLbsnum0, static_cast<int>(m_004),
                      &m_statDescs[28], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_49, aSLbsnum1, static_cast<int>(m_004),
                      &m_statDescs[29], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_50, aSLbs0, static_cast<int>(m_004),
                      &m_statDescs[30], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_51, aSLbs1, static_cast<int>(m_004),
                      &m_statDescs[31], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_52, aSGoldnum0, static_cast<int>(m_004),
                      &m_statDescs[32], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_53, aSGoldnum1, static_cast<int>(m_004),
                      &m_statDescs[33], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_54, aSGold0, static_cast<int>(m_004),
                      &m_statDescs[34], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_55, aSGold1, static_cast<int>(m_004),
                      &m_statDescs[35], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_56, aSShipcost, static_cast<int>(m_004),
                      &m_statDescs[19], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_57, aSShipdamages, static_cast<int>(m_004),
                      &m_statDescs[20], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_58, aSMoney, static_cast<int>(m_004),
                      &m_statDescs[18], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_59, aSHull, static_cast<int>(m_004),
                      &m_statDescs[12], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_60, aSRig, static_cast<int>(m_004),
                      &m_statDescs[13], 0, 0, 0, 0);
    TWN_ParseFormatEx(aShipyard_61, aSShiptypename, static_cast<int>(m_004),
                      &m_statDescs[14], 0, 0, 0, 0);

    m_editHullSum = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_62, aEdithullsum, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardSumNotify),
                       reinterpret_cast<int>(this), m_2d));
    m_editRigSum = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_63, aEditrigsum, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardSumNotify),
                       reinterpret_cast<int>(this), m_2d));
    m_editShip = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_64, aEditship, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardShipSelectNotify),
                       reinterpret_cast<int>(this), m_2d));
    m_editSumma = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_65, aEditsumma, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify),
                       reinterpret_cast<int>(this), m_2d));
    m_editSumma->SetActive(0);
    m_editSummaNew = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_66, aEditsummanew, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify),
                       reinterpret_cast<int>(this), m_2d));
    m_editSummaNew->SetActive(0);
    m_editDamages = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_67, aEditdamages, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify),
                       reinterpret_cast<int>(this), m_2d));
    m_editDamages->SetActive(0);
    m_editHull = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_68, aEdithull, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify),
                       reinterpret_cast<int>(this), m_2d));
    m_editRig = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aShipyard_69, aEditrig, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify),
                       reinterpret_cast<int>(this), m_2d));

    memset(m_weapons, 0, sizeof(m_weapons));
    {
        for (int i = 0; i < 3; ++i)
        {
            sprintf(Buffer, aRWeaponD, i);
            lpFileName->GetRectKey(aShipyard_70, Buffer,
                                   reinterpret_cast<int *>(&m_weaponRects[i]),
                                   flt_1001F194, flt_1001F1D8);
            sprintf(m_weapons[i].m_name, aShipyardweapon, i);
            lpFileName->ResolveTemplate(m_weapons[i].m_name);
            lpFileName->ResolveText(m_weapons[i].m_name);

            TOWN_WEAPON_RECORD & cannon = dword_1001DC78->m_cannons[i];
            strcpy(m_weapons[i].m_filename, cannon.filename);
            m_weapons[i].m_price = cannon.price;
            m_weapons[i].m_param0 = cannon.params[0];
            m_weapons[i].m_param1 = cannon.params[1];
            m_weapons[i].m_reload = cannon.reloadTime;

            sprintf(Buffer, aGoodsGoodsS64T, m_weapons[i].m_filename);
            m_weapons[i].m_image = TWN_LoadImage(Buffer, unk_1001DBC0);
        }
    }

    m_editHelp2 = reinterpret_cast<TWN_TEXTPANEL *>(
        TWN_CreateText(aCommon_2, aEdithelp_0, static_cast<int>(m_004), 0,
                       reinterpret_cast<int>(TWN_ShipyardEditNotify),
                       reinterpret_cast<int>(this), m_2d));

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

    lpFileName->ReadKey(aShipyard_71, aEBuybutclass, m_buyButClassText);
    lpFileName->ReadKey(aShipyard_72, aEBuybutsell, m_buyButSellText);
    lpFileName->ReadKey(aShipyard_73, aEBuybutmoney, m_buyButMoneyText);
    lpFileName->ReadKey(aShipyard_74, aTGold, m_goldFormat);
    lpFileName->ResolveKey(m_shipNames[0], aShipyardyoursh);
    strcpy(m_shipNames[1], byte_1001DBC4);

    m_actionMode = 0;
    m_selectedRow = 0;
    unk_14014 = -1;

    m_scroll = reinterpret_cast<TWN_EDITBOX *>(
        TWN_CreateTextBox(aShipyard_75, aScrollShip,
                          reinterpret_cast<void *>(m_004), m_2d, 0,
                          &m_editLayout,
                          reinterpret_cast<int>(TWN_NullSub1),
                          reinterpret_cast<int>(this)));
    m_scroll->SetPageSize(m_editShip->m_visibleLines);

    lpFileName->GetRectKey(aShipyard_76, aShipspriteRect,
                           reinterpret_cast<int *>(&m_shipSpriteRect),
                           flt_1001F194, flt_1001F1D8);
    lpFileName->GetKeyInto(aShipyard_77, aShipyardboatwe, m_boatWelcome);

    int count = 0;
    if (dword_1001DC78->m_shipCount > 0)
    {
        char * description = m_shipDescriptions[0];
        dword * image = m_shipImages;
        do
        {
            TOWN_GAME_INFO * info =
                reinterpret_cast<TOWN_GAME_INFO *>(dword_1001F35C);
            sprintf(Buffer, aResourceTextsS, info->m_name,
                    dword_1001DC78->m_ships[count].filename);
            TWN_ReadFile(Buffer, description, 0x200);
            sprintf(Buffer, aGoodsShipsSLgT,
                    dword_1001DC78->m_ships[count].filename);
            *image = static_cast<dword>(TWN_LoadImage(Buffer, unk_1001DBC8));
            ++count;
            description += 0x200;
            ++image;
        }
        while (count < dword_1001DC78->m_shipCount);
    }

    m_dragTimer = 0;
    m_fleetIndex = 0;
    m_dragTarget = -1;
    return reinterpret_cast<int>(dword_1001DC78);
}

// 0x10004CC0 (slot 1)
void TWN_SHIPYARD::Show()
{
    char buffer[256];
    char temp[256];

    if (!m_010)
    {
        Create();
        m_010 = 1;
    }

    dword_1001F540 = dword_1001DBE8[m_fleetIndex];
    dword_1001C168 = static_cast<dword>(TWN_FindShipIndex(dword_1001F540));

    if (m_fleetIndex == 0)
        m_buttonSlots[10].widget->SetActive(0);
    m_buttonSlots[9].widget->SetActive(
        static_cast<dword>(m_fleetIndex) < dword_1001EC7C - 1);

    int v2 = (*reinterpret_cast<int *>(dword_1001F548) - 1) / 2;
    m_minClass = 6 - v2;
    if (m_minClass < 1)
        m_minClass = 1;

    m_buttonSlots[1].widget->SetState(m_fleetIndex != 0 ? 3 : 0);
    if (m_fleetIndex != 0 &&
        reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F540)->field_A3C == 0)
        m_buttonSlots[1].widget->SetState(0);
    m_buttonSlots[3].widget->SetState(m_fleetIndex != 0 ? 3 : 0);

    TWN_IDF idf;
    m_editTitle->SetText(byte_1001DBCC);
    if (idf.Open(::FileName))
    {
        TWN_GAME_SHIP * ship =
            reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F53C);
        if (strlen(ship->islandName))
        {
            int record = idf.FindRecord(String1, ship->islandName);
            if (record >= 0)
            {
                const char * name = idf.GetField(record, aName_7);
                TOWN_GAME_INFO * info =
                    reinterpret_cast<TOWN_GAME_INFO *>(dword_1001F35C);
                sprintf(buffer, aResourceTextsS_0, info->m_name, name);
                TWN_ReadFile(buffer, temp, 0x100);
                sprintf(buffer, m_titleText, temp);
                m_editTitle->SetText(buffer);
            }
        }
        idf.Close();
    }

    memset(m_islandLines, 0, 0x1000);
    TWN_GAME_SHIP * player =
        reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F53C);
    sprintf(buffer, aResourceImages, player->islandName);
    FILE * file = fopen(buffer, aR);
    m_islandLineCount = 0;
    if (file)
    {
        while ((file->_flag & 0x10) == 0)
        {
            char * line = m_islandLines[m_islandLineCount];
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
    TWN_DATA * world = dword_1001DC78;
    for (int i = 0; i < world->m_shipCount; ++i)
    {
        int shipClass = world->m_ships[i].shipClass;
        if (shipClass >= m_minClass - 1 && shipClass <= 6)
        {
            const char * filename = world->m_ships[i].filename;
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

            TOWN_GAME_INFO * info =
                reinterpret_cast<TOWN_GAME_INFO *>(dword_1001F35C);
            sprintf(buffer, aResourceTextsS_1, info->m_name, filename);
            TWN_ReadFile(buffer, m_shipNames[m_itemCount], 0x40);
            int row = m_itemCount;
            strcpy(world->m_ships[i].type, m_shipNames[row]);
            m_shipListShipIndex[row] = i;
            ++m_itemCount;
        }
    }

    SelectItem(static_cast<int>(dword_1001C168) < 0 ? 3 : 0);

    TWN_GAME_SHIP * ship =
        reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F540);
    double hullRatio = static_cast<double>(ship->hullCur) /
                       static_cast<double>(ship->hullMax);
    ship->hullRatio = static_cast<float>(hullRatio);
    int hullPercent = static_cast<int>(hullRatio * 100.0 + 0.5);
    m_hullBase = hullPercent;
    int rigPercent = static_cast<int>(TWN_GetRigPercent());
    m_rigBase = rigPercent;
    m_hullTarget = m_hullBase;
    m_rigTarget = m_rigBase;
    ship->field_7F8 = static_cast<float>(
        static_cast<double>(m_rigTarget) * 0.0099999998);

    UpdateCost();
    sprintf(buffer, m_statDescs[19].text, m_cannonCost + m_shipValue);
    m_editSumma->SetText(buffer);
    sprintf(buffer, m_statDescs[20].text,
            m_hullRepairAllCost + m_rigRepairAllCost);
    m_editDamages->SetText(buffer);
    sprintf(buffer, m_buyButClassText, m_minClass);
    m_editHelp->SetText(buffer);

    TWN_BlitImage(static_cast<int>(m_008), static_cast<int>(m_004), 0, 0, 0);
    m_scroll->SetScrollRange(0, 0, m_itemCount);
    m_2d->SetModal(0);
    m_2d->Reset();
    m_03C = 1;
}

// 0x10005310
int TWN_SHIPYARD::UpdateCost()
{
    char buffer[256];
    TOWN_SHIP_RECORD * record =
        &dword_1001DC78->m_ships[static_cast<int>(dword_1001C168)];

    int buyPrice = record->buyPrice;
    int sellPrice = record->sellPrice;
    double spread = fabs(static_cast<double>(buyPrice - sellPrice)) *
                    0.5 *
                    static_cast<double>(static_cast<int>(dword_1001DC18) +
                                        static_cast<int>(dword_1001DC74)) *
                    0.0099999998;
    int lowPrice = static_cast<int>(static_cast<double>(sellPrice) + spread);
    int highPrice = static_cast<int>(static_cast<double>(buyPrice) - spread);
    if (lowPrice > highPrice)
        lowPrice = highPrice;

    int rigBase = m_rigBase;
    int hullBase = m_hullBase;
    double roundedPrice = static_cast<double>(100 * (lowPrice / 100));
    m_shipValue = static_cast<int>(
        (static_cast<double>(hullBase) * 0.0099999998 * 0.375 +
         static_cast<double>(rigBase) * 0.0099999998 * 0.125 + 0.5) *
        roundedPrice);

    int hullModifier = 0;
    int rigModifier = 0;
    if (dword_1001F51C & 0x10)
        hullModifier = 7 - record->shipClass;
    if (dword_1001F51C & 4)
        rigModifier = static_cast<int>(
            static_cast<double>(7 - record->shipClass) * 0.5);

    int hullCost = static_cast<int>(
        static_cast<double>(m_hullTarget - hullBase) * 0.0099999998 *
        roundedPrice * 0.25 -
        static_cast<double>(hullModifier * (m_hullTarget - hullBase)));
    m_hullRepairCost = hullCost;
    int rigCost = static_cast<int>(
        static_cast<double>(m_rigTarget - rigBase) * 0.0099999998 *
        roundedPrice * 0.125 -
        static_cast<double>(rigModifier * (m_rigTarget - rigBase)));
    m_rigRepairCost = rigCost;
    int hullAllCost = static_cast<int>(
        static_cast<double>(100 - hullBase) * 0.0099999998 *
        roundedPrice * 0.25 -
        static_cast<double>(hullModifier * (100 - hullBase)));
    m_hullRepairAllCost = hullAllCost;
    int rigAllCost = static_cast<int>(
        static_cast<double>(100 - rigBase) * 0.0099999998 *
        roundedPrice * 0.125 -
        static_cast<double>(rigModifier * (100 - rigBase)));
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
    sprintf(buffer, aD_6, m_hullTarget);
    m_editHull->SetText(buffer);
    sprintf(buffer, aD_7, m_rigTarget);
    return m_editRig->SetText(buffer);
}

// 0x10005600 (slot 4)
int TWN_SHIPYARD::Update()
{
    char buffer[256];
    if (m_03C)
    {
        TWN_GAME_SHIP * player =
            reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F53C);
        sprintf(buffer, m_statDescs[18].text, player->items[0]);
        m_editHelp2->SetText(buffer);
        TWN_BlitImage(static_cast<int>(m_008), static_cast<int>(m_004),
                      0, 0, 0);
        UpdateMode(m_selectedRow);
        UpdateCost();
        UpdateInfo();
        UpdateWeaponDisplay();
        m_2d->Reset();
        m_03C = 0;
        m_038 = 1;
    }
    if (m_038)
    {
        TWN_Blit(static_cast<int>(m_008), static_cast<int>(m_018),
                 static_cast<int>(m_01C), 0);
    }
    m_038 = 0;
    return 1;
}

// 0x100056C0
int TWN_SHIPYARD::UpdateMode(int a2)
{
    char buffer[256];
    if (a2)
    {
        if (a2 > 1)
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

    m_editHull->SetText(byte_1001DBD0);
    m_editHull->SetActive(0);
    m_editRig->SetText(byte_1001DBD4);
    m_editRig->SetActive(0);
    m_editBuy->SetText(byte_1001DBD8);
    m_editHullSum->SetText(byte_1001DBDC);
    m_editHullSum->SetActive(0);
    m_editRigSum->SetText(byte_1001DBE0);
    m_editRigSum->SetActive(0);
    m_editSumma->SetActive(0);
    m_editSummaNew->SetActive(0);
    m_editDamages->SetActive(0);

    TWN_GAME_SHIP * player =
        reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F53C);
    sprintf(buffer, m_statDescs[18].text, player->items[0]);
    m_editHelp2->SetText(buffer);

    int mode = m_actionMode;
    if (mode == 0)
    {
        m_rigTarget = m_rigBase;
        m_hullTarget = m_hullBase;

        m_buttonSlots[1].widget->SetActive(1);
        m_buttonSlots[1].widget->SetState(m_fleetIndex != 0 ? 3 : 0);
        if (m_fleetIndex != 0 &&
            reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F540)->field_A3C == 0)
            m_buttonSlots[1].widget->SetState(0);

        m_buttonSlots[2].widget->SetActive(1);
        m_buttonSlots[16].widget->SetActive(1);
        m_buttonSlots[5].widget->SetActive(1);
        m_buttonSlots[6].widget->SetActive(1);
        m_buttonSlots[7].widget->SetActive(1);
        m_buttonSlots[8].widget->SetActive(1);

        TWN_DrawText(ArgList, m_statDescs[12].fontName,
                     m_statDescs[12].fontSize, static_cast<int>(m_008),
                     m_statDescs[12].x, m_statDescs[12].y,
                     m_statDescs[12].flags, 0, m_statDescs[12].color,
                     aS_1, m_statDescs[12].text);
        TWN_DrawText(ArgList, m_statDescs[13].fontName,
                     m_statDescs[13].fontSize, static_cast<int>(m_008),
                     m_statDescs[13].x, m_statDescs[13].y,
                     m_statDescs[13].flags, 0, m_statDescs[13].color,
                     aS_2, m_statDescs[13].text);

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
        m_03C = 1;
        return 1;
    }

    if (mode == 1)
    {
        sprintf(buffer, m_statDescs[19].text, m_buyPrice);
        if (static_cast<int>(dword_1001C168) < 0)
        {
            TOWN_SHIP_RECORD * record =
                &dword_1001DC78->m_ships[m_selectedShip];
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
        m_03C = 1;
        return 1;
    }

    if (mode == 2)
    {
        m_editSummaNew->SetActive(1);
        sprintf(buffer, aSheatheCostDGo, m_buyPrice);
        m_editSummaNew->SetText(buffer);
        m_buttonSlots[4].widget->SetActive(1);
        m_03C = 1;
        return 1;
    }

    m_03C = 1;
    return 1;
}

// 0x10005C00
void TWN_SHIPYARD::SelectItem(int index)
{
    if (index < 0 || index >= m_itemCount)
        return;
    if (static_cast<int>(dword_1001C168) < 0 && index < 2)
        return;

    m_selectedRow = index;
    TWN_EDITBOX * scroll = m_scroll;
    if (index <= scroll->m_scrollPos)
        scroll->SetScrollPos(index);
    if (m_selectedRow >= scroll->m_scrollPos + scroll->m_pageSize - 1)
        scroll->SetScrollPos(m_selectedRow - scroll->m_pageSize + 1);

    if (index < 3)
    {
        m_selectedShip = static_cast<int>(dword_1001C168);
        m_weaponLevel =
            reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F540)->field_554;
    }
    else
    {
        m_weaponLevel = 0;
        m_selectedShip = m_shipListShipIndex[index];
    }

    m_buttonSlots[13].widget->SetActive(0);

    m_selectedWeaponChoice = 0;
    m_weaponChoiceCount = 0;
    TOWN_SHIP_RECORD * record =
        &dword_1001DC78->m_ships[m_selectedShip];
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
    TWN_DATA * world = dword_1001DC78;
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

    int altPrice0 = cannonsTotal *
                    world->m_cannons[m_weaponAlts[0].weapon].price;
    int diff0 = altPrice0 - currentPrice;
    m_cannonCost = 0;
    m_weaponAlts[0].cost = diff0;
    m_weaponAlts[1].cost = cannonsTotal *
        world->m_cannons[m_weaponAlts[1].weapon].price - currentPrice;
    if (static_cast<unsigned int>(weaponLevel - 1) <= 1)
        m_cannonCost = abs(diff0);

    int buyPrice = record->buyPrice;
    int sellPrice = record->sellPrice;
    m_buyPrice = buyPrice;
    int modifier = static_cast<int>(dword_1001DC18) +
                   static_cast<int>(dword_1001DC74);
    m_sellPrice = sellPrice;
    double spread = fabs(static_cast<double>(buyPrice - sellPrice)) *
                    0.5 * static_cast<double>(modifier) * 0.0099999998;
    int adjustedSell = static_cast<int>(
        static_cast<double>(sellPrice) + spread);
    m_sellPrice = adjustedSell;
    int adjustedBuy = static_cast<int>(
        static_cast<double>(buyPrice) - spread);
    m_buyPrice = adjustedBuy;
    if (adjustedSell > adjustedBuy)
        m_sellPrice = adjustedBuy;
    m_sellPrice = 100 * (m_sellPrice / 100);
    m_buyPrice = 100 * (adjustedBuy / 100);

    m_editDesc->SetText(m_shipDescriptions[m_selectedShip]);
    TWN_BlitRect(static_cast<int>(m_004), static_cast<int>(m_shipImages[m_selectedShip]),
                 &m_shipSpriteRect, 0);
}

// 0x10005F10
int TWN_SHIPYARD::UpdateWeaponDisplay()
{
    char buffer[256];
    int choice = m_selectedWeaponChoice;
    int weaponIndex = choice ? m_weaponAlts[choice - 1].weapon : m_weaponLevel;

    TWN_BlitRectOffset(static_cast<int>(m_008),
                       m_weapons[weaponIndex].m_image,
                       &m_rCannonRect, 0, 0, 0);
    m_editCannon->SetText(m_weapons[weaponIndex].m_name);

    int count = m_weaponChoiceCount;
    for (int i = 0; i < count; ++i)
    {
        int altWeapon = m_weaponAlts[i].weapon;
        int altCost = m_weaponAlts[i].cost;

        TWN_DrawText(ArgList, m_editChar->m_fontName,
                     m_editChar->m_fontSize, static_cast<int>(m_008),
                     m_statDescs[28 + i].x, m_statDescs[28 + i].y,
                     m_statDescs[28 + i].flags, 0,
                     m_statDescs[28 + i].color, aD_54,
                     dword_1001DC78->m_cannons[altWeapon].params[0]);
        TWN_DrawText(ArgList, m_editChar->m_fontName,
                     m_editChar->m_fontSize, static_cast<int>(m_008),
                     m_statDescs[30 + i].x, m_statDescs[30 + i].y,
                     m_statDescs[30 + i].flags, 0,
                     m_statDescs[30 + i].color, m_statDescs[30 + i].text);

        const char * sign = asc_1001C05C;
        if (altCost < 0)
            sign = unk_1001DBE4;
        sprintf(buffer, aSD, sign, altCost);
        TWN_DrawText(ArgList, m_editChar->m_fontName,
                     m_editChar->m_fontSize, static_cast<int>(m_008),
                     m_statDescs[32 + i].x, m_statDescs[32 + i].y,
                     m_statDescs[32 + i].flags, 0,
                     m_statDescs[32 + i].color, buffer);
        TWN_DrawText(ArgList, m_editChar->m_fontName,
                     m_editChar->m_fontSize, static_cast<int>(m_008),
                     m_statDescs[34 + i].x, m_statDescs[34 + i].y,
                     m_statDescs[34 + i].flags, 0,
                     m_statDescs[34 + i].color, m_statDescs[34 + i].text);
    }

    TWN_BlitRectOffset(static_cast<int>(m_008),
                       static_cast<int>(dword_1001DC70),
                       &m_weaponRects[m_selectedWeaponChoice], 0, 0, 0);
    return 0;
}

// 0x10006120
int TWN_SHIPYARD::UpdateInfo()
{
    int width = 0;
    int height = 0;
    char space[256];

    TWN_BlitScaled(static_cast<int>(m_008), static_cast<int>(m_004),
                   &m_editShip->m_rect, 0, 0, 0);
    ArgList->MeasureText(m_editShip->m_fontName, m_editShip->m_fontSize,
                         0, aWicked, &width, &height);

    TWN_EDITBOX * scroll = m_scroll;
    int firstRow = scroll->m_scrollPos;
    int lastRow = firstRow + scroll->m_pageSize;
    int row = firstRow;
    if (firstRow < lastRow)
    {
        int * listEntry = &m_shipListShipIndex[firstRow];
        const char * shipName = m_shipNames[firstRow];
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
                    TWN_BlitRect(static_cast<int>(m_008),
                                 static_cast<int>(dword_1001DC70),
                                 &highlight, 0);
                }

                int value = *listEntry;
                if (value > 100)
                {
                    int classValue = value - 100;
                    COLORREF color = 0x3C3C3C;
                    if (m_minClass <= classValue)
                        color = m_statDescs[21].color;
                    int x = static_cast<int>(
                        static_cast<double>(m_editShip->m_rect.left) +
                        static_cast<double>(flt_1001F194) * 32.0);
                    TWN_DrawText(ArgList, m_editShip->m_fontName,
                                 m_editShip->m_fontSize,
                                 static_cast<int>(m_008), x, y, 2, 0, color,
                                 m_statDescs[21].text, classValue);
                }
                else
                {
                    TWN_DrawText(ArgList, m_editShip->m_fontName,
                                 m_editShip->m_fontSize,
                                 static_cast<int>(m_008),
                                 m_editShip->m_rect.left, y, 0, 0,
                                 m_editShip->m_color, aS_14, shipName);
                }
            }
            ++row;
            ++listEntry;
            shipName += 0x44;
        }
        while (row < scroll->m_scrollPos + scroll->m_pageSize);
    }

    TWN_BlitScaled(static_cast<int>(m_008), static_cast<int>(m_004),
                   &m_editChar->m_rect, 0, 0, 0);

    TOWN_SHIP_RECORD * record =
        &dword_1001DC78->m_ships[m_selectedShip];

    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[0].x,
                 m_statDescs[0].y, 0, 0, m_statDescs[0].color,
                 aD_55, record->shipClass);
    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[1].x,
                 m_statDescs[1].y, 0, 0, m_statDescs[1].color,
                 aD_56, record->hitPoint);
    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[2].x,
                 m_statDescs[2].y, 0, 0, m_statDescs[2].color,
                 a1fS, static_cast<double>(record->speedRate),
                 m_statDescs[2].text);
    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[3].x,
                 m_statDescs[3].y, 0, 0, m_statDescs[3].color,
                 a1f, static_cast<double>(record->turnRate));
    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[4].x,
                 m_statDescs[4].y, 0, 0, m_statDescs[4].color,
                 aDS, record->maxCrew, m_statDescs[4].text);
    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[5].x,
                 m_statDescs[5].y, 0, 0, m_statDescs[5].color,
                 aDS_0, record->minCrew, m_statDescs[5].text);
    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[6].x,
                 m_statDescs[6].y, 0, 0, m_statDescs[6].color,
                 aDS_1, record->capacity, m_statDescs[6].text);

    int cannonBackSum = 0;
    int deckCannonSum = 0;
    for (int i = 0; i < 3; ++i)
    {
        cannonBackSum += record->cannonBack[i];
        deckCannonSum += record->deckCannons[i];
    }

    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[8].x,
                 m_statDescs[8].y, 0, 0, m_statDescs[8].color,
                 aD_57, cannonBackSum + 2 * deckCannonSum);
    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[22].x,
                 m_statDescs[22].y, 0, 0, m_statDescs[22].color,
                 aDD_4, deckCannonSum, deckCannonSum);
    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[23].x,
                 m_statDescs[23].y, 0, 0, m_statDescs[23].color,
                 aD_58, cannonBackSum);
    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[24].x,
                 m_statDescs[24].y, 0, 0, m_statDescs[24].color,
                 aD_59, dword_1001DC78->m_cannons[m_weaponLevel].params[0]);

    int chosenWeapon;
    if (m_selectedWeaponChoice)
        chosenWeapon = m_weaponAlts[m_selectedWeaponChoice - 1].weapon;
    else
        chosenWeapon = m_weaponLevel;

    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[25].x,
                 m_statDescs[25].y, 0, 0, m_statDescs[25].color,
                 aD_60, dword_1001DC78->m_cannons[chosenWeapon].params[0]);
    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[26].x,
                 m_statDescs[26].y, 0, 0, m_statDescs[26].color,
                 aD_61, dword_1001DC78->m_cannons[chosenWeapon].params[1]);
    TWN_DrawText(ArgList, m_editChar->m_fontName, m_editChar->m_fontSize,
                 static_cast<int>(m_008), m_statDescs[27].x,
                 m_statDescs[27].y, 0, 0, m_statDescs[27].color,
                 aD_62, m_weapons[chosenWeapon].m_reload);

    strcpy(space, asc_1001C0C4);
    if (static_cast<int>(dword_1001C168) >= 0)
        m_editShipType->SetText(
            dword_1001DC78->m_ships[m_selectedShip].type);
    TWN_GAME_SHIP * target =
        reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F540);
    m_editShipName->SetText(target->typeName);
    ArgList->MeasureText(m_statDescs[14].fontName,
                         m_statDescs[14].fontSize, 1, space, &width, 0);
    m_buttonSlots[10].widget->GetCallback();
    m_buttonSlots[9].widget->GetCallback();
    m_038 = 1;
    return 1;
}

// 0x10006830 (slot 5)
int TWN_SHIPYARD::MouseMove(int a2)
{
    POINT pt;
    TWN_GetCursor(&pt);

    int target = m_dragTarget;
    if (target >= 0)
    {
        int remaining = m_dragTimer - a2;
        m_dragTimer = remaining;
        if (remaining < 0)
        {
            SelectItem(target);
            m_dragTarget = -1;
        }
    }

    TWN_TEXTPANEL * desc = m_editDesc;
    m_buttonSlots[14].widget->SetEnabledState(desc->m_topLine > 0);
    m_buttonSlots[15].widget->SetEnabledState(
        desc->m_topLine + desc->m_visibleLines < desc->m_lineCount);
    m_2d->ProcessEvent(&pt, 275, a2, 0);
    return 1;
}

// 0x100068F0 (slot 7)
BOOL TWN_SHIPYARD::OnNotify(void * p)
{
    if (!p)
        return FALSE;
    MESSAGE_HEAD head = reinterpret_cast<MESSAGE *>(p)->head;
    if (head.type == 23)
        m_fleetIndex = 0;
    return TRUE;
}

// 0x10006940 (slot 6)
int TWN_SHIPYARD::Input(int a2, int a3, int a4)
{
    POINT pt;
    TWN_GetCursor(&pt);

    switch (a2)
    {
    case 256:
        switch (a3)
        {
        case 27:
            {
                TWN_BUTTON * button = m_buttonSlots[0].widget;
                button->m_dragStep = 1;
                button->GetCallback();
            }
            break;
        case 38:
            {
                int next = m_selectedRow - (m_selectedRow != 3 ? 1 : 3);
                if (next > 0 &&
                    static_cast<unsigned int>(m_shipListShipIndex[next]) > 100)
                    --next;
                SelectItem(next);
                m_03C = 1;
            }
            break;
        case 40:
            {
                int next = m_selectedRow +
                           (m_selectedRow != 0 ? 1 : 3);
                if (next < m_itemCount - 1 &&
                    static_cast<unsigned int>(m_shipListShipIndex[next]) > 100)
                    ++next;
                SelectItem(next);
                m_03C = 1;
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
                if (PtInRect(&m_weaponRects[i], pt) &&
                    m_selectedWeaponChoice != i)
                {
                    m_selectedWeaponChoice = i;
                    if ((i > 0 &&
                         *TwnShipyardGold() < m_weaponAlts[i - 1].cost) ||
                        m_selectedRow > 0)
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
                                if (reinterpret_cast<TWN_GAME_SHIP *>(
                                        dword_1001F540)->field_A3C == 0)
                                    canRefit = TRUE;
                            }
                            if (canRefit)
                                m_buttonSlots[13].widget->SetActive(1);
                        }
                        first = (i == 0);
                    }
                    if (first)
                        m_buttonSlots[13].widget->SetActive(0);
                    m_03C = 1;
                }
            }
        }
        break;
    case 522:
        {
            int wheel = static_cast<short>(
                static_cast<unsigned int>(a3) >> 16);
            int delta = static_cast<int>(
                static_cast<double>(wheel) * 0.0083333338);
            int steps = abs(delta);
            if (steps > 0)
            {
                int direction = (delta <= 0) ? 40 : 38;
                do
                {
                    Input(256, direction, 0);
                    --steps;
                }
                while (steps);
            }
        }
        break;
    default:
        break;
    }

    m_2d->ProcessEvent(&pt, a2, a3, a4);
    return 1;
}

// 0x10006BA0
int TWN_SHIPYARD::ApplyRepair()
{
    char buffer[256];
    TWN_GAME_SHIP * ship =
        reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F540);

    if (m_hullBase != m_hullTarget)
    {
        m_hullBase = m_hullTarget;
        int hullValue = static_cast<int>(
            static_cast<double>(m_hullTarget) *
            static_cast<double>(ship->hullMax) * 0.0099999998);
        ship->hullCur = hullValue;
        ship->hullRatio = static_cast<float>(
            static_cast<double>(hullValue) /
            static_cast<double>(ship->hullMax));
        if (m_hullTarget == 100)
            ship->hullCur = ship->hullMax;

        int limit = static_cast<int>(
            (1.0 - static_cast<double>(ship->hullRatio)) * 16.0);
        int count = 0;
        for (int i = 0; i < 16; ++i)
        {
            if (ship->field_780[i])
                ++count;
        }
        if (count > limit)
        {
            for (int j = 0; j < 16; ++j)
            {
                if (ship->field_780[j])
                {
                    --count;
                    ship->field_780[j] = 0;
                    if (count <= limit)
                        break;
                }
            }
        }
    }

    if (m_rigBase != m_rigTarget)
    {
        m_rigBase = m_rigTarget;
        ship->field_7F8 = static_cast<float>(
            static_cast<double>(m_rigTarget) * 0.0099999998);
        if (ship->field_7F0 <= 0)
            ship->field_7F0 = 16;

        int row = 0;
        if (ship->field_7F0 > 0)
        {
            int * mask = ship->field_7FC;
            for (;;)
            {
                for (int bit = 0; bit < 32; ++bit)
                {
                    if (((*mask >> bit) & 1) != 0)
                    {
                        *mask &= ~(1 << bit);
                        if (static_cast<double>(m_rigTarget) <=
                            TWN_GetRigPercent())
                            break;
                    }
                }
                if (static_cast<double>(m_rigTarget) <=
                    TWN_GetRigPercent())
                    break;
                ++mask;
                ++row;
                if (row >= ship->field_7F0)
                    break;
            }
        }
        ship->field_7F8 = static_cast<float>(
            static_cast<double>(m_rigTarget) * 0.0099999998);
    }

    *TwnShipyardGold() -= m_hullRepairCost + m_rigRepairCost;
    UpdateCost();
    sprintf(buffer, m_statDescs[19].text, m_cannonCost + m_shipValue);
    m_editSumma->SetText(buffer);
    sprintf(buffer, m_statDescs[20].text,
            m_hullRepairAllCost + m_rigRepairAllCost);
    m_editDamages->SetText(buffer);

    TWN_GAME_SHIP * player =
        reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F53C);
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
    dword_1001C168 = static_cast<dword>(index);
    int * gold = TwnShipyardGold();
    int remaining = *gold - value;
    *gold = remaining;
    if (remaining < 0)
        *gold = 0;

    UpdateMode(0);
    m_hullTarget = 100;
    m_hullBase = 100;
    m_rigTarget = 100;
    m_rigBase = 100;
    SelectItem(0);
    UpdateCost();

    TOWN_SHIP_RECORD * record =
        &dword_1001DC78->m_ships[static_cast<int>(dword_1001C168)];
    TWN_GAME_SHIP * ship =
        reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F540);

    ship->field_7C0 = record->shipClass;
    if (ship->field_7C0 == 7)
        ship->field_7C0 = 6;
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
    ship->field_554 = 0;
    ship->crewRatio = static_cast<float>(
        static_cast<double>(ship->crewCur) /
        static_cast<double>(ship->crewMax));
    ship->field_7F8 = 1.0f;
    memset(ship->field_7FC, 0, 0x40);
    memset(ship->field_780, 0, 0x40);

    ApplyRepair();
    int result = ship->UpdateCrew(0);
    m_03C = 1;
    return result;
}

// ---------------------------------------------------------------------------
// Callbacks.
// ---------------------------------------------------------------------------

// 0x10006FA0
int __fastcall TWN_ShipyardButtonNotify(TWN_BUTTON * button,
                                        TWN_SHIPYARD * self)
{
    char buffer[256];
    int dragStep = button->m_dragStep;
    BOOL clicked = (button->m_24 == 1);
    int step = 1;
    if (GetAsyncKeyState(16) < 0)
        step = 10;

    button->m_dragStep = 0;
    button->m_24 = 0;
    TWN_BlitImage(static_cast<int>(self->m_008),
                  static_cast<int>(
                      self->m_buttonSlots[button->m_1C].surfaces[button->m_20]),
                  button->m_rect.left, button->m_rect.top, 1);

    int result = 1;
    if (clicked || dragStep)
    {
        switch (button->m_1C)
        {
        case 0:
            {
                TWN_GAME_SHIP * player =
                    reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F53C);
                if (strlen(player->filename))
                {
                    TWN_SwitchScreen(15);
                }
                else
                {
                    TWN_WINDOW * window =
                        reinterpret_cast<TWN_WINDOW *>(dword_1001F538);
                    window->OpenDialog(
                        static_cast<int>(self->m_008),
                        self->m_boatWelcome, 0, 3,
                        reinterpret_cast<int>(TWN_ShipyardDialogCallback));
                }
                self->m_038 = 1;
                return result;
            }
        case 1:
            {
                int shipValue = self->m_shipValue;
                int upgradeCost = self->m_cannonCost;
                TWN_GAME_SHIP * target =
                    reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F540);
                target->filename[0] = 0;
                dword_1001C168 = (dword)-1;
                *TwnShipyardGold() += upgradeCost + shipValue;
                self->SelectItem(3);
                if (self->m_fleetIndex != 0)
                {
                    TWN_GAME_SHIP * player =
                        reinterpret_cast<TWN_GAME_SHIP *>(dword_1001F53C);
                    player->crewCur += target->crewCur;
                    if (player->crewCur > player->crewMax)
                        player->crewCur = player->crewMax;
                    target->field_4A8 = 2;
                    player->FleetRemove(target);

                    if (dword_1001F50C && player->field_A40[0])
                    {
                        sprintf(buffer, aS_8, target->title);
                        TownEventOf(dword_1001F50C)(
                            dword_1001F50C, 803, 5, 0, aS_19,
                            static_cast<int>(strlen(buffer)) + 1, buffer);
                    }
                    else
                    {
                        player->FleetAssign(target);
                    }

                    TWN_BUTTON * prev = self->m_buttonSlots[10].widget;
                    prev->m_24 = 1;
                    prev->GetCallback();

                    dword_1001EC7C = 1;
                    dword_1001DBE8[0] = dword_1001F53C;
                    int count = 1;
                    for (int i = 0; i < 7; ++i)
                    {
                        TWN_GAME_SHIP * other = player->fleet[i];
                        if (other && strlen(other->filename))
                        {
                            dword_1001DBE8[count] = other;
                            ++count;
                            dword_1001EC7C = static_cast<dword>(count);
                        }
                    }
                }
                self->m_03C = 1;
                self->m_038 = 1;
                return result;
            }
        case 16:
            self->m_hullTarget = 100;
            self->UpdateCost();
            while (*TwnShipyardGold() - self->m_rigRepairCost -
                       self->m_hullRepairCost < 0)
            {
                if (self->m_hullTarget <= self->m_hullBase)
                    break;
                --self->m_hullTarget;
                self->UpdateCost();
            }
            self->m_rigTarget = 100;
            self->UpdateCost();
            while (*TwnShipyardGold() - self->m_rigRepairCost -
                       self->m_hullRepairCost < 0)
            {
                if (self->m_rigTarget <= self->m_rigBase)
                    break;
                --self->m_rigTarget;
                self->UpdateCost();
            }
            /* fall through */
        case 2:
            self->ApplyRepair();
            self->m_038 = 1;
            return result;
        case 3:
            self->SelectShip(self->m_selectedShip);
            TWN_SwitchScreen(2);
            self->m_038 = 1;
            return result;
        case 5:
            if (dragStep)
                self->m_hullTarget -= step;
            if (self->m_hullTarget < self->m_hullBase)
                self->m_hullTarget = self->m_hullBase;
            self->UpdateCost();
            self->m_038 = 1;
            return result;
        case 6:
            if (dragStep)
                self->m_hullTarget += step;
            if (self->m_hullTarget > 100)
                self->m_hullTarget = 100;
            self->UpdateCost();
            while (*TwnShipyardGold() - self->m_rigRepairCost -
                       self->m_hullRepairCost < 0)
            {
                if (self->m_hullTarget <= self->m_hullBase)
                    break;
                --self->m_hullTarget;
                self->UpdateCost();
            }
            self->m_038 = 1;
            return result;
        case 7:
            if (dragStep)
                self->m_rigTarget -= step;
            if (self->m_rigTarget < self->m_rigBase)
                self->m_rigTarget = self->m_rigBase;
            self->UpdateCost();
            self->m_038 = 1;
            return result;
        case 8:
            if (dragStep)
                self->m_rigTarget += step;
            if (self->m_rigTarget > 100)
                self->m_rigTarget = 100;
            self->UpdateCost();
            while (*TwnShipyardGold() - self->m_rigRepairCost -
                       self->m_hullRepairCost < 0)
            {
                if (self->m_rigTarget <= self->m_rigBase)
                    break;
                --self->m_rigTarget;
                self->UpdateCost();
            }
            self->m_038 = 1;
            return result;
        case 9:
            {
                int index = self->m_fleetIndex + 1;
                self->m_fleetIndex = index;
                dword_1001F540 = dword_1001DBE8[index];
                dword_1001C168 = static_cast<dword>(
                    TWN_FindShipIndex(dword_1001F540));
                TWN_SwitchScreen(2);
                if (self->m_fleetIndex >=
                    static_cast<int>(dword_1001EC7C) - 1)
                    button->SetActive(0);
                self->m_buttonSlots[10].widget->SetActive(1);
                self->m_038 = 1;
                return result;
            }
        case 10:
            {
                int index = self->m_fleetIndex - 1;
                self->m_fleetIndex = index;
                dword_1001F540 = dword_1001DBE8[index];
                dword_1001C168 = static_cast<dword>(
                    TWN_FindShipIndex(dword_1001F540));
                if (self->m_fleetIndex == 0)
                    button->SetActive(0);
                TWN_SwitchScreen(2);
                self->m_buttonSlots[9].widget->SetActive(1);
                self->m_038 = 1;
                return result;
            }
        case 11:
            if (dragStep > 0)
            {
                do
                {
                    self->Input(256, 40, 0);
                    --dragStep;
                }
                while (dragStep);
            }
            self->m_038 = 1;
            return result;
        case 12:
            if (dragStep > 0)
            {
                do
                {
                    self->Input(256, 38, 0);
                    --dragStep;
                }
                while (dragStep);
            }
            self->m_038 = 1;
            return result;
        case 13:
            {
                int choice = self->m_selectedWeaponChoice;
                if (choice <= 0)
                    break;
                int cost = self->m_weaponAlts[choice - 1].cost;
                int weapon = self->m_weaponAlts[choice - 1].weapon;
                self->m_03C = 1;
                *TwnShipyardGold() -= cost;
                reinterpret_cast<TWN_GAME_SHIP *>(
                    dword_1001F540)->field_554 = weapon;
                int selectedRow = self->m_selectedRow;
                self->SelectItem(selectedRow);
                TWN_SwitchScreen(2);
                self->m_038 = 1;
                return result;
            }
        case 14:
            if (dragStep)
            {
                --self->m_editDesc->m_topLine;
                self->m_editDesc->GetCallback();
            }
            self->m_038 = 1;
            return result;
        case 15:
            if (dragStep)
            {
                ++self->m_editDesc->m_topLine;
                self->m_editDesc->GetCallback();
            }
            self->m_038 = 1;
            return result;
        default:
            break;
        }
    }

    self->m_038 = 1;
    return result;
}

// 0x10007710
int __fastcall TWN_ShipyardEditNotify(TWN_TEXTPANEL * edit,
                                      TWN_SHIPYARD * self)
{
    char text[256];
    int lineHeight = 0;

    self->m_038 = 1;
    TWN_BlitScaled(static_cast<int>(self->m_008), static_cast<int>(self->m_004),
                   &edit->m_rect, 0, 0, 0);
    ArgList->MeasureText(edit->m_fontName, edit->m_fontSize, 0, aAbcd_1,
                         0, &lineHeight);

    int lineCount = edit->m_lineCount;
    if (lineCount > edit->m_visibleLines)
        lineCount = edit->m_visibleLines;
    int yOffset = static_cast<int>(
        static_cast<double>(edit->m_rect.bottom - edit->m_rect.top -
                            lineCount * lineHeight) * 0.5);
    int top = edit->m_topLine;
    int end = top + edit->m_visibleLines;
    TWN_LINE * line = &edit->m_lines[top];
    for (int i = top; i < end; ++i)
    {
        if (i < edit->m_lineCount)
        {
            strncpy(text, line->start, line->count);
            text[line->count] = 0;
            int x = static_cast<int>(
                static_cast<double>(edit->m_rect.left +
                                    edit->m_rect.right) * 0.5);
            int y = edit->m_rect.top + yOffset +
                    lineHeight * (i - edit->m_topLine);
            TWN_DrawText(ArgList, edit->m_fontName, edit->m_fontSize,
                         static_cast<int>(self->m_008), x, y, 1, 0,
                         edit->m_color, aS_3, text);
        }
        ++line;
    }
    return 0;
}

// 0x10007860
int __fastcall TWN_ShipyardEditBuyNotify(TWN_TEXTPANEL * edit,
                                         TWN_SHIPYARD * self)
{
    char text[256];
    int lineHeight = 0;

    self->m_038 = 1;
    ArgList->MeasureText(edit->m_fontName, edit->m_fontSize, 0, aAbcd_2,
                         0, &lineHeight);

    int yOffset = static_cast<int>(
        static_cast<double>(edit->m_rect.bottom -
                            edit->m_lineCount * lineHeight -
                            edit->m_rect.top) * 0.5);
    int top = edit->m_topLine;
    int end = top + edit->m_visibleLines;
    TWN_LINE * line = &edit->m_lines[top];
    for (int i = top; i < end; ++i)
    {
        if (i < edit->m_lineCount)
        {
            strncpy(text, line->start, line->count);
            text[line->count] = 0;
            int x = static_cast<int>(
                static_cast<double>(edit->m_rect.left +
                                    edit->m_rect.right) * 0.5);
            int y = edit->m_rect.top + yOffset +
                    lineHeight * (i - edit->m_topLine);
            TWN_DrawText(ArgList, edit->m_fontName, edit->m_fontSize,
                         static_cast<int>(self->m_008), x, y, 1, 0,
                         edit->m_color, aS_4, text);
        }
        ++line;
    }
    return 0;
}

// 0x100079A0
void __fastcall TWN_ShipyardShipSelectNotify(TWN_TEXTPANEL * edit,
                                             TWN_SHIPYARD * self)
{
    if (edit->m_24 != 100)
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
    self->m_03C = 1;
}

// 0x10007A00
int __fastcall TWN_ShipyardSumNotify(TWN_TEXTPANEL * edit,
                                     TWN_SHIPYARD * self)
{
    char text[256];
    int lineHeight = 0;

    self->m_038 = 1;
    TWN_BlitScaled(static_cast<int>(self->m_008), static_cast<int>(self->m_004),
                   &edit->m_rect, 0, 0, 0);
    ArgList->MeasureText(edit->m_fontName, edit->m_fontSize, 1, aAbcd_3,
                         0, &lineHeight);

    int top = edit->m_topLine;
    int end = top + edit->m_visibleLines;
    TWN_LINE * line = &edit->m_lines[top];
    for (int i = top; i < end; ++i)
    {
        if (i < edit->m_lineCount)
        {
            strncpy(text, line->start, line->count);
            text[line->count] = 0;
            int y = edit->m_rect.top + lineHeight * (i - edit->m_topLine);
            TWN_DrawText(ArgList, edit->m_fontName, edit->m_fontSize,
                         static_cast<int>(self->m_008),
                         edit->m_rect.left, y, 0, 1,
                         edit->m_color, aS_5, text);
        }
        ++line;
    }
    return 0;
}

// 0x10007B00
int __fastcall TWN_ShipyardDialogCallback(int arg, int button)
{
    if (button == 1)
    {
        if (!arg)
        {
            int shipIndex = dword_1001DC78->FindShip(aTartana);
            if (shipIndex >= 0)
            {
                dword_1001F540 = dword_1001F53C;
                TWN_SHIPYARD * self =
                    reinterpret_cast<TWN_SHIPYARD *>(dword_1001F534);
                self->m_buyPrice =
                    dword_1001DC78->m_ships[shipIndex].buyPrice;
                self->SelectShip(shipIndex);
                TWN_SwitchScreen(15);
            }
            reinterpret_cast<TWN_SHIPYARD *>(dword_1001F534)->m_03C = 1;
            return reinterpret_cast<int>(dword_1001F534);
        }
        reinterpret_cast<TWN_SHIPYARD *>(dword_1001F534)->m_03C = 1;
        return reinterpret_cast<int>(dword_1001F534);
    }
    reinterpret_cast<TWN_SHIPYARD *>(dword_1001F534)->m_03C = 1;
    return button - 1;
}
