#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "s_ship.h"

// Empty texture/text buffers local to the ship panel (reference .bss).
char g_shipScreen_empty18[4];                   // 0x10025F18
char g_shipScreen_empty1C[4];                   // 0x10025F1C
char g_shipScreen_empty20[4];                   // 0x10025F20
char g_shipScreen_empty24[4];                   // 0x10025F24

// 0x10009D30
CSShip::CSShip()
{
    m_flag14 = 1;
    m_initialized = 0;
    m_surface4 = -1;
    m_surface8 = -1;
    unk_38 = 1;
    unk_40 = 0;
    unk_54 = 0;
    unk_58 = 0;
    unk_5C = 0;
    unk_3C = 1;
    m_wrapper = 0;
}

// 0x10009D70
CSShip::~CSShip()
{
    try
    {
        if (m_wrapper)
        {
            m_wrapper->ReleaseWidgets();
            ::operator delete(m_wrapper);
        }
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01(aCsshipCsship);
        throw;
    }
    catch (...)
    {
        g_log->v01(aCsshipCsship);
        throw;
    }
}

// 0x10009E20
dword CSShip::Init()
{
    try
    {
        char buffer[256];
        STATUS_LABEL_DESC tempLabel;
        int result = 0;

        m_wrapper = new STATUS_UI_WRAPPER(g_api, 0);
        m_surface4 = LoadTextureName(lpFileName->GetString(aSship, aBackground_2),
                                     ReturnedString);
        unk_18 = 0;
        unk_1C = 0;
        m_wrapper->SetCallback(0, 0);
        m_screenRect = g_screenRect;
        m_surface8 = (int)CreateSurface(&m_screenRect);
        dword copySurface = CreateSurface(&m_screenRect);
        BlitImageRect((int)copySurface, m_surface4, &g_screenRect, 0);
        g_api2d->v08(m_surface4);
        m_surface4 = (int)copySurface;

        STATUS_CreateButton(aSstuff_22, aLbChest_2, m_surface4, 4, 0, 0x0F,
                            (int)ButtonCallback, this, &m_buttons[4],
                            m_wrapper);
        STATUS_CreateButton(aSstuff_23, aLbStuff_2, m_surface4, 1, 0, 0x0F,
                            (int)ButtonCallback, this, &m_buttons[1],
                            m_wrapper);
        STATUS_CreateButton(aSstuff_24, aLbGoods_2, m_surface4, 2, 0, 0x0F,
                            (int)ButtonCallback, this, &m_buttons[2],
                            m_wrapper);
        STATUS_CreateButton(aSstuff_25, aLbLogbook_2, m_surface4, 5, 0, 0x0F,
                            (int)ButtonCallback, this, &m_buttons[5],
                            m_wrapper);
        STATUS_CreateButton(aSstuff_26, aLbShip_2, m_surface4, 3, 0, 0x0F,
                            (int)ButtonCallback, this, &m_buttons[3],
                            m_wrapper);
        STATUS_CreateButton(aSstuff_27, aLbExit_2, m_surface4, 0, 0, 0x0F,
                            (int)ButtonCallback, this, &m_buttons[0],
                            m_wrapper);
        ((CButton *)m_buttons[3].m_control)->SetState(0);
        STATUS_CreateButton(aSship_0, aLbPrevship, -1, 6, 0, 0x0F,
                            (int)ButtonCallback, this, &m_buttons[6],
                            m_wrapper);
        STATUS_CreateButton(aSship_1, aLbNextship, -1, 7, 0, 0x0F,
                            (int)ButtonCallback, this, &m_buttons[7],
                            m_wrapper);

        STATUS_CreateText(aSship_2, aTitle0_2, m_surface4, &m_titles[0]);
        STATUS_DrawFrame(aSship_3, aVignette0, m_surface4);
        STATUS_DrawFrame(aSship_4, aVignette1_0, m_surface4);
        STATUS_DrawFrame(aSship_5, aVignette2_0, m_surface4);
        STATUS_DrawFrame(aSship_6, aVignette3, m_surface4);
        STATUS_DrawFrame(aCommon_4, aVignetteDesc_0, m_surface4);

        for (int iTitle = 1; iTitle < 0x40; ++iTitle)
        {
            sprintf(buffer, aTitleD_2, iTitle);
            if (!STATUS_CreateText(aSship_7, buffer, m_surface4,
                                   &m_titles[iTitle]))
                break;
        }

        STATUS_GetIniRect(aSship_8, aRamka_1, -1, 0, 0, m_surface4, 0);

        m_editChar = STATUS_CreateEdit(aSship_9, aEditchar, m_surface4, 0, 0,
                                       this, m_wrapper);
        m_editChar->SetScrollOffset(0);
        m_editHullPercent = STATUS_CreateEdit(aSship_10, aEdithullpercen,
                                              m_surface4, 0,
                                              (int)EditHelpCallback, this,
                                              m_wrapper);
        m_editRigPercent = STATUS_CreateEdit(aSship_11, aEditrigpercent,
                                             m_surface4, 0,
                                             (int)EditHelpCallback, this,
                                             m_wrapper);
        m_editHullHP = STATUS_CreateEdit(aSship_12, aEdithullhp, m_surface4, 0,
                                         (int)EditHelpCallback, this,
                                         m_wrapper);
        m_editRigHP = STATUS_CreateEdit(aSship_13, aEditrighp, m_surface4, 0,
                                        (int)EditHelpCallback, this,
                                        m_wrapper);
        m_editHullRepair = STATUS_CreateEdit(aSship_14, aEdithullrepair,
                                             m_surface4, 0,
                                             (int)EditHelpCallback, this,
                                             m_wrapper);
        m_editRigRepair = STATUS_CreateEdit(aSship_15, aEditrigrepair,
                                            m_surface4, 0,
                                            (int)EditHelpCallback, this,
                                            m_wrapper);
        m_editLeaking = STATUS_CreateEdit(aSship_16, aEditleaking, m_surface4,
                                          0, (int)EditHelpCallback, this,
                                          m_wrapper);
        m_editMastBroken = STATUS_CreateEdit(aSship_17, aEditmastbroken,
                                             m_surface4, 0,
                                             (int)EditHelpCallback, this,
                                             m_wrapper);

        for (int iShipLabel = 0; iShipLabel < 128; ++iShipLabel)
        {
            sprintf(buffer, aSShipD, iShipLabel);
            if (!STATUS_CreateLabel(aSship_18, buffer, m_surface4, &tempLabel,
                                    0, 0, 1, 1))
                break;
        }

        lpFileName->GetRectWithText(aSship_19, aSRect, (int *)&m_shipRect, 0);
        STATUS_ScaleRect(&m_shipRect);
        lpFileName->GetValue(aSship_20, aSLeaking, m_textLeaking);
        lpFileName->GetValue(aSship_21, aTHp, m_textHP);

        STATUS_CreateLabel(aSship_22, aSClass, m_surface4, &m_labelClass,
                           0, 0, 1, 0);
        STATUS_CreateLabel(aSship_23, aSSpeedrate, m_surface4,
                           &m_labelSpeedrate, 0, 0, 1, 0);
        STATUS_CreateLabel(aSship_24, aSTurnrate, m_surface4,
                           &m_labelTurnrate, 0, 0, 1, 0);
        STATUS_CreateLabel(aSship_25, aSMaxcrew, m_surface4, &m_labelMaxcrew,
                           0, 0, 1, 0);
        STATUS_CreateLabel(aSship_26, aSMincrew, m_surface4, &m_labelMincrew,
                           0, 0, 1, 0);
        STATUS_CreateLabel(aSship_27, aSCapacity, m_surface4, &m_labelCapacity,
                           0, 0, 1, 0);
        STATUS_CreateLabel(aSship_28, aSWeight, m_surface4, &m_labelWeight,
                           0, 0, 1, 0);
        STATUS_CreateLabel(aSship_29, aSHull, m_surface4, &m_labelHull,
                           0, 0, 1, 0);
        STATUS_CreateLabel(aSship_30, aSRig, m_surface4, &m_labelRig,
                           0, 0, 1, 0);
        STATUS_CreateLabel(aSship_31, aSShiptypename, m_surface4,
                           &m_labelShipTypeName, 0, 0, 1, 0);
        STATUS_CreateLabel(aSship_32, aSGunports, m_surface4,
                           &m_labelGunports, 0, 0, 0, 0);
        STATUS_CreateLabel(aSship_33, aSBoard, m_surface4, &m_labelBoard,
                           0, 0, 0, 0);
        STATUS_CreateLabel(aSship_34, aSStern, m_surface4, &m_labelStern,
                           0, 0, 0, 0);
        STATUS_CreateLabel(aSship_35, aSCaliberset, m_surface4,
                           &m_labelCaliberSet, 0, 0, 0, 0);
        STATUS_CreateLabel(aSship_36, aSCaliberallowe, m_surface4,
                           &m_labelCaliberAllowed, 0, 0, 0, 0);
        STATUS_CreateLabel(aSship_37, aSShotweight, m_surface4,
                           &m_labelShotweight, 0, 0, 0, 0);
        STATUS_CreateLabel(aSship_38, aSFirerange, m_surface4,
                           &m_labelFirerange, 0, 0, 0, 0);
        STATUS_CreateLabel(aSship_39, aSReloadrate, m_surface4,
                           &m_labelReloadrate, 0, 0, 0, 0);

        unk_181A0 = g_data->m_shipCount + 3;
        m_editShipTypeName = STATUS_CreateEdit(aSship_40, aEditshiptypena,
                                               m_surface4, 0,
                                               (int)EditHelpCallback, this,
                                               m_wrapper);
        m_editShipName = STATUS_CreateEdit(aSship_41, aEditshipname,
                                           m_surface4, 0,
                                           (int)EditShipNameCallback, this,
                                           m_wrapper);
        m_editShipName->SetScrollOffset(1);
        m_editShipName->SetMaxLen(32);
        m_editCannon = STATUS_CreateEdit(aSship_42, aEditcannon, m_surface4, 0,
                                         (int)EditHelpCallback, this,
                                         m_wrapper);
        m_editShipDesc = STATUS_CreateEdit(aSship_43, aEditshipdesc,
                                           m_surface4, 0,
                                           (int)STATUS_EditTextCallback, this,
                                           m_wrapper);
        m_editShipDesc->SetLineHeight(m_editShipDesc->m_lineHeight - 2);
        lpFileName->GetValue(aSship_44, aEBuybutclass, m_buyButClass);
        lpFileName->GetValue(aSship_45, aTGold, m_textGold);
        unk_1819C = 0;
        unk_18194 = 0;

        for (int iShipName = 0; iShipName < g_data->m_shipCount; ++iShipName)
        {
            sprintf(buffer, aResourceTextsS_3,
                    g_localeInfo->m_name,
                    g_data->m_ships[iShipName].m_filename);
            STATUS_LoadTextFromFile(buffer, m_shipTypeNames[iShipName].m_name,
                                    0x40);
        }
        for (int iShipDesc = 0; iShipDesc < g_data->m_shipCount; ++iShipDesc)
        {
            sprintf(buffer, aResourceTextsS_4,
                    g_localeInfo->m_name,
                    g_data->m_ships[iShipDesc].m_filename);
            STATUS_LoadTextFromFile(buffer, m_shipDesc[iShipDesc], 0x200);
        }

        lpFileName->GetRectEx(aSship_46, aShipspriteRect,
                              (int *)&m_shipSpriteRect, g_scaleXBase,
                              g_scaleYBase);
        lpFileName->GetRectEx(aSship_47, aRCannon, (int *)&m_cannonRect,
                              g_scaleXBase, g_scaleYBase);

        memset(m_weapons, 0, sizeof(m_weapons));
        for (int iWeapon = 0; iWeapon < 3; ++iWeapon)
        {
            sprintf(m_weapons[iWeapon].m_text, aShipyardweapon, iWeapon);
            lpFileName->ResolveIni(m_weapons[iWeapon].m_text);
            lpFileName->ExpandText(m_weapons[iWeapon].m_text);
            m_weapons[iWeapon].m_price = g_data->m_cannons[iWeapon].m_price;
            m_weapons[iWeapon].m_param0 =
                g_data->m_cannons[iWeapon].m_params[0];
            m_weapons[iWeapon].m_param1 =
                g_data->m_cannons[iWeapon].m_params[1];
            m_weapons[iWeapon].m_reloadtime =
                g_data->m_cannons[iWeapon].m_reloadtime;
            sprintf(buffer, aGoodsGoodsS64T,
                    g_data->m_cannons[iWeapon].m_filename);
            result = LoadCachedImage(buffer, g_shipScreen_empty18);
            m_weapons[iWeapon].m_image = result;
        }
        return result;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01(aVoidCsshipInit);
        throw;
    }
    catch (...)
    {
        g_log->v01(aVoidCsshipInit);
        throw;
    }
}

// 0x1000A900
dword CSShip::Start()
{
    try
    {
        if (!m_initialized)
        {
            Init();
            m_initialized = 1;
        }

        int shipIndex = STATUS_FindShipIndex(g_field25EF8);
        g_field25EFC = shipIndex;
        if (shipIndex >= 0)
        {
            char buffer[256];
            GAME_SHIP * ship = &g_data->m_ships[shipIndex];
            sprintf(buffer, aGoodsShipsSLgT, ship->m_filename);
            int image = LoadCachedImage(buffer, g_shipScreen_empty1C);
            BlitImageRect(m_surface4, image, &m_shipSpriteRect, 0);
            m_editShipDesc->SetText(m_shipDesc[shipIndex]);
        }

        if (g_field24520 == 0)
            m_buttons[6].m_control->SetEnabled(0);
        if (g_field25528 == 1)
            m_buttons[7].m_control->SetEnabled(0);

        STATUS_PLAYER_SHIP_VIEW * player =
            (STATUS_PLAYER_SHIP_VIEW *)g_field25EF8;
        float fWeaponFraction = 0.0625f;
        float fScale = 1.0666667f;
        float hullRatio = (float)player->m_hullCur / (float)player->m_hullMax;
        player->m_hullRatio = hullRatio;
        m_hullPercent = (int)(hullRatio * g_flt100 + g_flt05);

        if (player->m_weaponCount <= 0)
            player->m_weaponCount = 16;
        float total = g_flt0;
        for (int iWeapon = 0; iWeapon < player->m_weaponCount; ++iWeapon)
        {
            float value = g_flt0;
            for (int iBit = 0; iBit < 32; ++iBit)
            {
                if (((player->m_weaponMasks[iWeapon] >> iBit) & 1) == 0)
                    value = value + g_flt10;
            }
            value = (value * g_flt003125 - fWeaponFraction) * fScale;
            if (value < g_flt0)
                value = g_flt0;
            total = total + value;
        }
        m_rigPercent =
            (int)(total / (float)player->m_weaponCount * g_flt100 + g_flt05);

        BlitImageAuto(m_surface8, m_surface4, 0, 0, 0);
        m_editShipName->SetText(player->m_shipName);
        m_editShipName->SetScrollOffset(g_field24520 == 0);
        m_wrapper->RemoveWidget(m_editShipName);
        m_editShipName->m_activeLine = 0;
        m_editShipName->m_cursor = (int)strlen(m_editShipName->m_text);
        m_wrapper->SetModal(0);
        dword result = m_wrapper->UpdateAll();
        unk_3C = 1;
        return result;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01(aVoidCsshipStar);
        throw;
    }
    catch (...)
    {
        g_log->v01(aVoidCsshipStar);
        throw;
    }
}

// 0x1000ABB0
void CSShip::DrawInfo()
{
    try
    {
        if (g_field25EFC < 0)
            return;

        GAME_SHIP * ship = &g_data->m_ships[g_field25EFC];
        char buffer[256];

        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelClass.m_x, m_labelClass.m_y, 0, 1,
                        m_editChar->m_color, aD_51, ship->m_class);
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelSpeedrate.m_x, m_labelSpeedrate.m_y, 0, 1,
                        m_editChar->m_color, a1f, ship->m_speedrate);
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelTurnrate.m_x, m_labelTurnrate.m_y, 0, 1,
                        m_editChar->m_color, a1f_0, ship->m_turnrate);
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelMaxcrew.m_x, m_labelMaxcrew.m_y, 0, 1,
                        m_editChar->m_color, aD_52, ship->m_maxcrew);
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelMincrew.m_x, m_labelMincrew.m_y, 0, 1,
                        m_editChar->m_color, aD_53, ship->m_mincrew);
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelCapacity.m_x, m_labelCapacity.m_y, 0, 1,
                        m_editChar->m_color, aD_54, ship->m_capacity);
        int cargoWeight = STATUS_CalcCargoWeight(g_field25EF8);
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelWeight.m_x, m_labelWeight.m_y, 0, 1,
                        m_editChar->m_color, aD_55, cargoWeight);

        m_editShipTypeName->SetText(
            m_shipTypeNames[g_field25EFC].m_name);

        m_buttons[6].m_control->Update();
        m_buttons[7].m_control->Update();

        sprintf(buffer, aD_56, m_hullPercent);
        m_editHullPercent->SetText(buffer);
        sprintf(buffer, aD_57, m_rigPercent);
        m_editRigPercent->SetText(buffer);

        STATUS_PLAYER_SHIP_VIEW * player =
            (STATUS_PLAYER_SHIP_VIEW *)g_field25EF8;
        sprintf(buffer, aDDS, player->m_hullCur, ship->m_hitpoint, m_textHP);
        m_editHullHP->SetText(buffer);

        if (player->m_field_7F4 <= g_flt0 || player->m_weaponCount <= 0)
        {
            sprintf(buffer, aDDS_1, 650 * m_rigPercent / 100, 650, m_textHP);
        }
        else
        {
            int maxRig = (int)((double)player->m_weaponCount *
                               player->m_field_7F8 * g_flt100);
            int curRig = (int)((double)player->m_weaponCount * g_flt100);
            sprintf(buffer, aDDS_0, maxRig, curRig, m_textHP);
        }
        m_editRigHP->SetText(buffer);

        lpFileName->GetText(aSship_48, aSHullrepair0, m_hullRepairText0);
        lpFileName->GetText(aSship_49, aSHullrepair1, m_hullRepairText1);
        lpFileName->GetText(aSship_50, aSRigrepair0, m_rigRepairText0);
        lpFileName->GetText(aSship_51, aSRigrepair1, m_rigRepairText1);

        const char * leakText = (player->m_hullRatio < g_flt05)
                                    ? m_textLeaking
                                    : g_shipScreen_empty20;
        m_editLeaking->SetText(leakText);
        m_editMastBroken->SetText(g_shipScreen_empty24);

        int deckCannons = 0;
        int backCannons = 0;
        for (int iCannon = 0; iCannon < 3; ++iCannon)
        {
            deckCannons += ship->m_deckcannons[iCannon];
            backCannons += ship->m_cannonback[iCannon];
        }

        int selectedWeapon = player->m_weaponIndex;
        m_editCannon->SetText(m_weapons[selectedWeapon].m_text);
        BlitImage(m_surface8, m_weapons[selectedWeapon].m_image,
                  &m_cannonRect, 0, 0, 0);

        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelGunports.m_x, m_labelGunports.m_y,
                        (char)m_labelGunports.m_flags, 0,
                        m_labelGunports.m_color, aD_58,
                        backCannons + 2 * deckCannons);
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelBoard.m_x, m_labelBoard.m_y,
                        (char)m_labelBoard.m_flags, 0, m_labelBoard.m_color,
                        aDD_4, deckCannons, deckCannons);
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelStern.m_x, m_labelStern.m_y,
                        (char)m_labelStern.m_flags, 0, m_labelStern.m_color,
                        aD_59, backCannons);
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelCaliberSet.m_x, m_labelCaliberSet.m_y,
                        (char)m_labelCaliberSet.m_flags, 0,
                        m_labelCaliberSet.m_color, aD_60,
                        g_data->m_cannons[selectedWeapon].m_params[0]);

        int caliberAllowed = 12;
        if (ship->m_weaponType & 2)
            caliberAllowed = 16;
        if (ship->m_weaponType & 4)
            caliberAllowed = 24;
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelCaliberAllowed.m_x, m_labelCaliberAllowed.m_y,
                        (char)m_labelCaliberAllowed.m_flags, 0,
                        m_labelCaliberAllowed.m_color, aD_61, caliberAllowed);
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelShotweight.m_x, m_labelShotweight.m_y,
                        (char)m_labelShotweight.m_flags, 0,
                        m_labelShotweight.m_color, aD_62,
                        g_data->m_cannons[selectedWeapon].m_params[0]);
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelFirerange.m_x, m_labelFirerange.m_y,
                        (char)m_labelFirerange.m_flags, 0,
                        m_labelFirerange.m_color, aD_63,
                        g_data->m_cannons[selectedWeapon].m_params[1]);
        STATUS_DrawText(ArgList, m_editChar->m_fontName,
                        m_editChar->m_fontSize, m_surface8,
                        m_labelReloadrate.m_x, m_labelReloadrate.m_y,
                        (char)m_labelReloadrate.m_flags, 0,
                        m_labelReloadrate.m_color, aD_64,
                        m_weapons[selectedWeapon].m_reloadtime);
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01(aVoidCsshipDraw);
        throw;
    }
    catch (...)
    {
        g_log->v01(aVoidCsshipDraw);
        throw;
    }
}

// 0x1000B370
dword CSShip::Realize()
{
    try
    {
        if (unk_3C)
        {
            BlitImageAuto(m_surface8, m_surface4, 0, 0, 0);
            DrawInfo();
            m_wrapper->UpdateAll();
            unk_3C = 0;
            unk_38 = 1;
        }
        if (unk_38)
            DrawImageRect(m_surface8, unk_18, unk_1C, 0);
        unk_38 = 0;
        return 1;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01(aBoolCsshipReal);
        throw;
    }
    catch (...)
    {
        g_log->v01(aBoolCsshipReal);
        throw;
    }
}

// 0x1000B450
dword CSShip::Execute(dword delta)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        m_wrapper->ProcessMessage(&point, 0x113, delta, 0);
        return 1;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01(aBoolCsshipExec);
        throw;
    }
    catch (...)
    {
        g_log->v01(aBoolCsshipExec);
        throw;
    }
}

// 0x1000B510
dword CSShip::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        if (iMsg == 0x100 && wParam == 0x1B)
            STATUS_SwitchScreen(10);
        m_wrapper->ProcessMessage(&point, iMsg, wParam, lParam);
        return 1;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01(aBoolCsshipProc);
        throw;
    }
    catch (...)
    {
        g_log->v01(aBoolCsshipProc);
        throw;
    }
}

// 0x1000B5E0
void __fastcall CSShip::ButtonCallback(CButton * b, CSShip * self)
{
    try
    {
        int oldState = b->m_24;
        int clicked = (int)b->m_194;
        b->m_194 = 0;
        b->m_24 = 0;
        int id = b->m_1C;
        int surface = self->m_buttons[id].m_surfaces[b->m_20];
        BlitImageAuto(self->m_surface8, surface, b->m_rect.left,
                      b->m_rect.top, 1);

        if (oldState == 1 || clicked)
        {
            switch (id)
            {
            case 0:
                STATUS_SwitchScreen(10);
                break;
            case 1:
                STATUS_SwitchScreen(0);
                break;
            case 2:
                STATUS_SwitchScreen(1);
                break;
            case 4:
                STATUS_SwitchScreen(3);
                break;
            case 5:
                STATUS_SwitchScreen(4);
                break;
            case 6:
                g_field25EF8 =
                    g_party[--g_field24520];
                g_field25EFC =
                    STATUS_FindShipIndex(g_field25EF8);
                if (g_field24520 == 0)
                    b->SetEnabled(0);
                STATUS_SwitchScreen(2);
                self->m_buttons[7].m_control->SetEnabled(1);
                break;
            case 7:
                g_field25EF8 =
                    g_party[++g_field24520];
                g_field25EFC =
                    STATUS_FindShipIndex(g_field25EF8);
                STATUS_SwitchScreen(2);
                if (g_field24520 >= g_field25528 - 1)
                    b->SetEnabled(0);
                self->m_buttons[6].m_control->SetEnabled(1);
                break;
            default:
                break;
            }
        }
        self->unk_38 = 1;
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01(aVoidCsshipButt);
        throw;
    }
    catch (...)
    {
        g_log->v01(aVoidCsshipButt);
        throw;
    }
}

// 0x1000B7D0
void __fastcall CSShip::EditHelpCallback(CEdit * e, CSShip * self)
{
    try
    {
        self->unk_38 = 1;
        BlitRect(self->m_surface8, self->m_surface4, &e->m_rect, 0, 0, 0);

        int lineHeight = e->m_lineHeight;
        int top = e->m_rect.top;
        int centeredY = (int)((double)(e->m_rect.bottom - top -
                                      lineHeight * e->m_lineCount) *
                              g_flt05);
        int line = e->m_topLine;
        char destination[256];
        while (line < e->m_topLine + e->m_visibleLines)
        {
            if (line < e->m_lineCount)
            {
                int count = e->m_lines[line].count;
                strncpy(destination, e->m_lines[line].start, count);
                destination[count] = 0;
                int x = (int)((double)(e->m_rect.left + e->m_rect.right) *
                              g_flt05);
                int y = top + centeredY +
                        (line - e->m_topLine) * lineHeight;
                STATUS_DrawText(ArgList, e->m_fontName, e->m_fontSize,
                                self->m_surface8, x, y, 1, 1, e->m_color,
                                aS_8, destination);
            }
            ++line;
        }
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01(aVoidCsshipEdit);
        throw;
    }
    catch (...)
    {
        g_log->v01(aVoidCsshipEdit);
        throw;
    }
}

// 0x1000B970
void __fastcall CSShip::EditShipNameCallback(CEdit * e, CSShip * self)
{
    try
    {
        RECT rc;
        rc.left = e->m_rect.left - 7;
        rc.top = e->m_rect.top - 7;
        rc.right = e->m_rect.right + 7;
        rc.bottom = e->m_rect.bottom + 7;
        self->unk_38 = 1;
        BlitRect(self->m_surface8, self->m_surface4, &rc, 0, 0, 0);

        if (g_field24520 == 0)
        {
            STATUS_PLAYER_SHIP_VIEW * player =
                (STATUS_PLAYER_SHIP_VIEW *)g_player;
            strncpy(player->m_shipName, e->m_text, 0x1F);
        }

        int centerY = e->m_rect.top + (e->m_rect.bottom - e->m_rect.top) / 2;
        int line = e->m_topLine;
        char destination[256];
        while (line <= e->m_topLine)
        {
            int count = e->m_lines[line].count;
            strncpy(destination, e->m_lines[line].start, count);
            destination[count] = 0;
            int x = (int)((double)(e->m_rect.left + e->m_rect.right) *
                          g_flt05);
            int y = centerY - e->m_lineHeight / 2;
            STATUS_DrawText(ArgList, e->m_fontName, e->m_fontSize,
                            self->m_surface8, x, y, 1, 1, e->m_color,
                            destination);
            ++line;
        }

        if (e->m_blinkState)
        {
            int activeLine = e->m_activeLine;
            strncpy(destination, e->m_lines[activeLine].start,
                    e->m_lines[activeLine].count);

            int halfLine;
            ArgList->Measure(e->m_fontName, e->m_fontSize, 1, destination,
                             &halfLine, 0);

            int cursorPos = e->m_cursor -
                            (int)(e->m_lines[activeLine].start -
                                  e->m_lines[0].start);
            destination[cursorPos] = 0;

            int halfCursor;
            ArgList->Measure(e->m_fontName, e->m_fontSize, 1, destination,
                             &halfCursor, 0);

            int x = (int)((double)(halfCursor - halfLine / 2) +
                          (double)(e->m_rect.left + e->m_rect.right) *
                              g_flt05 -
                          (double)g_scaleXBase * g_flt30);
            int y = centerY - e->m_fontSize / 2;
            STATUS_DrawText(ArgList, e->m_fontName, e->m_fontSize,
                            self->m_surface8, x, y, 0, 1, e->m_color,
                            g_pipeSpace);
        }
    }
    catch (int ex)
    {
        g_log->v01(&ex);
        g_log->v01(aVoidCsshipEdit_0);
        throw;
    }
    catch (...)
    {
        g_log->v01(aVoidCsshipEdit_0);
        throw;
    }
}
