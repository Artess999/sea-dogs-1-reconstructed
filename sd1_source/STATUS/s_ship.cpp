#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "s_ship.h"

// Empty texture/text buffers local to the ship panel (reference .bss).
char g_shipWeaponImagePrefix[4];  // 0x10025F18
char g_shipSpriteImagePrefix[4];  // 0x10025F1C
char g_shipNoLeakText[4];         // 0x10025F20
char g_shipNoMastBrokenText[4];   // 0x10025F24

// 0x10009D30
CSShip::CSShip()
{
    m_stopRequested = 1;
    m_initialized = 0;
    m_backgroundSurface = -1;
    m_canvasSurface = -1;
    m_redraw = 1;
    unk_40 = 0;
    m_canBringToFront = 0;
    m_modal = 0;
    unk_5C = 0;
    m_rebuild = 1;
    m_wrapper = 0;
}

// 0x10009D70
CSShip::~CSShip()
{
    try
    {
        STATUS_UI_WRAPPER *wrapper = m_wrapper;
        if (wrapper)
        {
            wrapper->ReleaseWidgets();
            ::operator delete(wrapper);
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSShipDestructor);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSShipDestructor);
        throw;
    }
}

// 0x10009E20
#pragma inline_depth(0)

void CSShip::Init()
{
    try
    {
        char buffer[256];
        STATUS_LABEL_DESC tempLabel;
        m_wrapper = new STATUS_UI_WRAPPER(g_api, 0);
        m_backgroundSurface = LoadTextureName(g_path->GetString(g_strSShip, g_strBackground_2), g_texturePath);
        m_offsetX = 0;
        m_offsetY = 0;
        m_wrapper->SetMousePosition(0, 0);
        m_screenRect = g_screenRect;
        m_canvasSurface = (int)CreateSurface(&m_screenRect);
        dword copySurface = CreateSurface(&m_screenRect);
        BlitImageRect((int)copySurface, m_backgroundSurface, &g_screenRect, 0);
        g_api2d->ReleaseSprite(m_backgroundSurface);
        m_backgroundSurface = (int)copySurface;

        STATUS_CreateButton(g_strSStuff_22, g_strLbChest_2, m_backgroundSurface, 4, 0, 0x0F, (int)ButtonCallback, this,
                            &m_buttons[4], m_wrapper);
        STATUS_CreateButton(g_strSStuff_23, g_strLbStuff_2, m_backgroundSurface, 1, 0, 0x0F, (int)ButtonCallback, this,
                            &m_buttons[1], m_wrapper);
        STATUS_CreateButton(g_strSStuff_24, g_strLbGoods_2, m_backgroundSurface, 2, 0, 0x0F, (int)ButtonCallback, this,
                            &m_buttons[2], m_wrapper);
        STATUS_CreateButton(g_strSStuff_25, g_strLbLogBook_2, m_backgroundSurface, 5, 0, 0x0F, (int)ButtonCallback,
                            this, &m_buttons[5], m_wrapper);
        STATUS_CreateButton(g_strSStuff_26, g_strLbShip_2, m_backgroundSurface, 3, 0, 0x0F, (int)ButtonCallback, this,
                            &m_buttons[3], m_wrapper);
        STATUS_CreateButton(g_strSStuff_27, g_strLbExit_2, m_backgroundSurface, 0, 0, 0x0F, (int)ButtonCallback, this,
                            &m_buttons[0], m_wrapper);
        ((CButton *)m_buttons[3].m_control)->SetState(0);
        STATUS_CreateButton(g_strSShip_0, g_strLbPrevShip, -1, 6, 0, 0x0F, (int)ButtonCallback, this, &m_buttons[6],
                            m_wrapper);
        STATUS_CreateButton(g_strSShip_1, g_strLbNextShip, -1, 7, 0, 0x0F, (int)ButtonCallback, this, &m_buttons[7],
                            m_wrapper);

        STATUS_CreateText(g_strSShip_2, g_strTitle0_2, m_backgroundSurface, &m_titles[0]);
        STATUS_DrawFrame(g_strSShip_3, g_strVignette0, m_backgroundSurface);
        STATUS_DrawFrame(g_strSShip_4, g_strVignette1_0, m_backgroundSurface);
        STATUS_DrawFrame(g_strSShip_5, g_strVignette2_0, m_backgroundSurface);
        STATUS_DrawFrame(g_strSShip_6, g_strVignette3, m_backgroundSurface);
        STATUS_DrawFrame(g_strCommon_4, g_strVignetteDesc_0, m_backgroundSurface);

        for (int iTitle = 1; iTitle < 0x40; ++iTitle)
        {
            sprintf(buffer, g_strTitleD_2, iTitle);
            if (!STATUS_CreateText(g_strSShip_7, buffer, m_backgroundSurface, &m_titles[iTitle]))
                break;
        }

        STATUS_GetIniRect(g_strSShip_8, g_strRamka_1, -1, 0, 0, m_backgroundSurface, 0);

        m_editChar = STATUS_CreateEdit(g_strSShip_9, g_strEditChar, m_backgroundSurface, 0, 0, this, m_wrapper);
        m_editChar->SetInputEnabled(0);
        m_editHullPercent = STATUS_CreateEdit(g_strSShip_10, g_strEditHullPercent, m_backgroundSurface, 0,
                                              (int)EditHelpCallback, this, m_wrapper);
        m_editRigPercent = STATUS_CreateEdit(g_strSShip_11, g_strEditRigPercent, m_backgroundSurface, 0,
                                             (int)EditHelpCallback, this, m_wrapper);
        m_editHullHP = STATUS_CreateEdit(g_strSShip_12, g_strEditHullHP, m_backgroundSurface, 0, (int)EditHelpCallback,
                                         this, m_wrapper);
        m_editRigHP = STATUS_CreateEdit(g_strSShip_13, g_strEditRigHP, m_backgroundSurface, 0, (int)EditHelpCallback,
                                        this, m_wrapper);
        m_editHullRepair = STATUS_CreateEdit(g_strSShip_14, g_strEditHullRepair, m_backgroundSurface, 0,
                                             (int)EditHelpCallback, this, m_wrapper);
        m_editRigRepair = STATUS_CreateEdit(g_strSShip_15, g_strEditRigRepair, m_backgroundSurface, 0,
                                            (int)EditHelpCallback, this, m_wrapper);
        m_editLeaking = STATUS_CreateEdit(g_strSShip_16, g_strEditLeaking, m_backgroundSurface, 0,
                                          (int)EditHelpCallback, this, m_wrapper);
        m_editMastBroken = STATUS_CreateEdit(g_strSShip_17, g_strEditMastBroken, m_backgroundSurface, 0,
                                             (int)EditHelpCallback, this, m_wrapper);

        for (int iShipLabel = 0; iShipLabel < 128; ++iShipLabel)
        {
            sprintf(buffer, g_strFormatShipKey, iShipLabel);
            if (!STATUS_CreateLabel(g_strSShip_18, buffer, m_backgroundSurface, &tempLabel, 0, 0, 1, 1))
                break;
        }

        g_path->GetRectWithText(g_strSShip_19, g_strKeyRect, (int *)&m_shipRect, 0);
        STATUS_ScaleRect(&m_shipRect);
        g_path->GetValue(g_strSShip_20, g_strKeyLeaking, m_textLeaking);
        g_path->GetValue(g_strSShip_21, g_strTextHP, m_textHP);

        STATUS_CreateLabel(g_strSShip_22, g_strKeyClass, m_backgroundSurface, &m_labelClass, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSShip_23, g_strKeySpeedrate, m_backgroundSurface, &m_labelSpeedrate, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSShip_24, g_strKeyTurnrate, m_backgroundSurface, &m_labelTurnrate, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSShip_25, g_strKeyMaxcrew, m_backgroundSurface, &m_labelMaxcrew, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSShip_26, g_strKeyMincrew, m_backgroundSurface, &m_labelMincrew, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSShip_27, g_strKeyCapacity, m_backgroundSurface, &m_labelCapacity, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSShip_28, g_strKeyWeight, m_backgroundSurface, &m_labelWeight, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSShip_29, g_strKeyHull, m_backgroundSurface, &m_labelHull, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSShip_30, g_strKeyRig, m_backgroundSurface, &m_labelRig, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSShip_31, g_strKeyShipTypeName, m_backgroundSurface, &m_labelShipTypeName, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSShip_32, g_strKeyGunports, m_backgroundSurface, &m_labelGunports, 0, 0, 0, 0);
        STATUS_CreateLabel(g_strSShip_33, g_strKeyBoard, m_backgroundSurface, &m_labelBoard, 0, 0, 0, 0);
        STATUS_CreateLabel(g_strSShip_34, g_strKeyStern, m_backgroundSurface, &m_labelStern, 0, 0, 0, 0);
        STATUS_CreateLabel(g_strSShip_35, g_strKeyCaliberSet, m_backgroundSurface, &m_labelCaliberSet, 0, 0, 0, 0);
        STATUS_CreateLabel(g_strSShip_36, g_strKeyCaliberAllowed, m_backgroundSurface, &m_labelCaliberAllowed, 0, 0, 0,
                           0);
        STATUS_CreateLabel(g_strSShip_37, g_strKeyShotweight, m_backgroundSurface, &m_labelShotweight, 0, 0, 0, 0);
        STATUS_CreateLabel(g_strSShip_38, g_strKeyFirerange, m_backgroundSurface, &m_labelFirerange, 0, 0, 0, 0);
        STATUS_CreateLabel(g_strSShip_39, g_strKeyReloadrate, m_backgroundSurface, &m_labelReloadrate, 0, 0, 0, 0);

        unk_181A0 = g_data->m_shipCount + 3;
        m_editShipTypeName = STATUS_CreateEdit(g_strSShip_40, g_strEditShipTypeName, m_backgroundSurface, 0,
                                               (int)EditHelpCallback, this, m_wrapper);
        m_editShipName = STATUS_CreateEdit(g_strSShip_41, g_strEditShipName, m_backgroundSurface, 0,
                                           (int)EditShipNameCallback, this, m_wrapper);
        m_editShipName->SetInputEnabled(1);
        m_editShipName->SetMaxLen(32);
        m_editCannon = STATUS_CreateEdit(g_strSShip_42, g_strEditCannon, m_backgroundSurface, 0, (int)EditHelpCallback,
                                         this, m_wrapper);
        m_editShipDesc = STATUS_CreateEdit(g_strSShip_43, g_strEditShipDesc, m_backgroundSurface, 0,
                                           (int)STATUS_EditTextCallback, this, m_wrapper);
        m_editShipDesc->SetLineHeight(m_editShipDesc->m_lineHeight - 2);
        g_path->GetValue(g_strSShip_44, g_strEditBuyButClass, m_buyButClass);
        g_path->GetValue(g_strSShip_45, g_strTextGold, m_textGold);
        unk_1819C = 0;
        unk_18194 = 0;

        for (int iShipName = 0; iShipName < g_data->m_shipCount; ++iShipName)
        {
            sprintf(buffer, g_strResourceTextsGoodsShipsNme, g_localeInfo->m_language,
                    g_data->m_ships[iShipName].m_filename);
            STATUS_LoadTextFromFile(buffer, m_shipTypeNames[iShipName].m_name, 0x40);
        }
        for (int iShipDesc = 0; iShipDesc < g_data->m_shipCount; ++iShipDesc)
        {
            sprintf(buffer, g_strResourceTextsGoodsShipsTxt, g_localeInfo->m_language,
                    g_data->m_ships[iShipDesc].m_filename);
            STATUS_LoadTextFromFile(buffer, m_shipDesc[iShipDesc], 0x200);
        }

        g_path->GetRectEx(g_strSShip_46, g_strShipspriteRect, (int *)&m_shipSpriteRect, g_scaleXBase, g_scaleYBase);
        g_path->GetRectEx(g_strSShip_47, g_strRectCannon, (int *)&m_cannonRect, g_scaleXBase, g_scaleYBase);

        memset(m_weapons, 0, sizeof(m_weapons));
        for (int iWeapon = 0; iWeapon < 3; ++iWeapon)
        {
            sprintf(m_weapons[iWeapon].m_text, g_strFormatShipyardWeaponKey, iWeapon);
            g_path->ResolveIni(m_weapons[iWeapon].m_text);
            g_path->ExpandText(m_weapons[iWeapon].m_text);
            m_weapons[iWeapon].m_price = g_data->m_cannons[iWeapon].m_price;
            m_weapons[iWeapon].m_param0 = g_data->m_cannons[iWeapon].m_params[0];
            m_weapons[iWeapon].m_param1 = g_data->m_cannons[iWeapon].m_params[1];
            m_weapons[iWeapon].m_reloadtime = g_data->m_cannons[iWeapon].m_reloadtime;
            sprintf(buffer, g_strGoodsGoodsS64Tga, g_data->m_cannons[iWeapon].m_filename);
            m_weapons[iWeapon].m_image = LoadCachedImage(buffer, g_shipWeaponImagePrefix);
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSShipInit);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSShipInit);
        throw;
    }
}

#pragma inline_depth()

// 0x1000A900
void CSShip::Start()
{
    try
    {
        if (!m_initialized)
        {
            Init();
            m_initialized = 1;
        }

        int shipIndex = STATUS_FindShipIndex(g_partyPlayer);
        g_partyShipIndex = shipIndex;
        if (shipIndex >= 0)
        {
            char buffer[256];
            sprintf(buffer, g_strGoodsShipsLgTga, g_data->m_ships[g_partyShipIndex].m_filename);
            int image = LoadCachedImage(buffer, g_shipSpriteImagePrefix);
            BlitImageRect(m_backgroundSurface, image, &m_shipSpriteRect, 0);
            m_editShipDesc->SetText(m_shipDesc[g_partyShipIndex]);
        }

        if (g_partyIndex == 0)
            m_buttons[6].m_control->SetEnabled(0);
        if (g_partyCount == 1)
            m_buttons[7].m_control->SetEnabled(0);

        STATUS_PLAYER_SHIP_VIEW *player = (STATUS_PLAYER_SHIP_VIEW *)g_partyPlayer;
        float weaponFraction = 0.0625f;
        float rigScale = 1.0666667f;
        player->m_hullRatio = (float)player->m_hullCur / (float)player->m_hullMax;
        m_hullPercent = (int)(player->m_hullRatio * g_percentScale + g_half);

        if (player->m_maxRig <= 0)
            player->m_maxRig = 16;
        float total = g_zeroFloat;
        for (int iWeapon = 0; iWeapon < player->m_maxRig; ++iWeapon)
        {
            float value = g_zeroFloat;
            for (int iBit = 0; iBit < 32; ++iBit)
            {
                if (((player->m_rigDamage[iWeapon] >> iBit) & 1) == 0)
                    value = value + g_oneFloat;
            }
            value = (value * g_riggingBitScale - weaponFraction) * rigScale;
            if (value < g_zeroFloat)
                value = g_zeroFloat;
            total = total + value;
        }
        m_rigPercent = (int)(total / (float)player->m_maxRig * g_percentScale + g_half);

        BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
        m_editShipName->SetText(((STATUS_PLAYER_SHIP_VIEW *)g_partyPlayer)->m_shipName);
        m_editShipName->SetInputEnabled(g_partyIndex == 0);
        m_wrapper->RemoveWidget(m_editShipName);
        m_editShipName->m_activeLine = 0;
        m_editShipName->m_cursor = (int)strlen(m_editShipName->m_text);
        m_wrapper->SetModal(0);
        m_wrapper->UpdateAll();
        m_rebuild = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSShipStart);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSShipStart);
        throw;
    }
}

// 0x1000ABB0
void CSShip::DrawInfo()
{
    try
    {
        if (g_partyShipIndex < 0)
            return;

        GAME_SHIP *ship = &g_data->m_ships[g_partyShipIndex];
        char buffer[256];

        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelClass.m_x,
                        m_labelClass.m_y, 0, 1, m_editChar->m_color, g_strFormatInt_51, ship->m_class);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelSpeedrate.m_x,
                        m_labelSpeedrate.m_y, 0, 1, m_editChar->m_color, g_strFormatFloat1, ship->m_speedrate);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelTurnrate.m_x,
                        m_labelTurnrate.m_y, 0, 1, m_editChar->m_color, g_strFormatFloat1_0, ship->m_turnrate);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelMaxcrew.m_x,
                        m_labelMaxcrew.m_y, 0, 1, m_editChar->m_color, g_strFormatInt_52, ship->m_maxcrew);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelMincrew.m_x,
                        m_labelMincrew.m_y, 0, 1, m_editChar->m_color, g_strFormatInt_53, ship->m_mincrew);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelCapacity.m_x,
                        m_labelCapacity.m_y, 0, 1, m_editChar->m_color, g_strFormatInt_54, ship->m_capacity);
        int cargoWeight = STATUS_CalcCargoWeight(g_partyPlayer);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelWeight.m_x,
                        m_labelWeight.m_y, 0, 1, m_editChar->m_color, g_strFormatInt_55, cargoWeight);

        m_editShipTypeName->SetText(m_shipTypeNames[g_partyShipIndex].m_name);

        m_buttons[6].m_control->Update();
        m_buttons[7].m_control->Update();

        sprintf(buffer, g_strFormatPercent_56, m_hullPercent);
        m_editHullPercent->SetText(buffer);
        sprintf(buffer, g_strFormatPercent_57, m_rigPercent);
        m_editRigPercent->SetText(buffer);

        sprintf(buffer, g_strFormatParenFraction, ((STATUS_PLAYER_SHIP_VIEW *)g_partyPlayer)->m_hullCur,
                ship->m_hitpoint, m_textHP);
        m_editHullHP->SetText(buffer);

        if (((STATUS_PLAYER_SHIP_VIEW *)g_partyPlayer)->m_curRig <= g_zeroFloat
            || ((STATUS_PLAYER_SHIP_VIEW *)g_partyPlayer)->m_maxRig <= 0)
        {
            sprintf(buffer, g_strFormatParenFraction_1, 650 * m_rigPercent / 100, 650, m_textHP);
        }
        else
        {
            int curRig = (int)(((STATUS_PLAYER_SHIP_VIEW *)g_partyPlayer)->m_maxRig
                               * ((STATUS_PLAYER_SHIP_VIEW *)g_partyPlayer)->m_rigRatio * g_percentScale);
            sprintf(buffer, g_strFormatParenFraction_0, curRig,
                    (int)(((STATUS_PLAYER_SHIP_VIEW *)g_partyPlayer)->m_maxRig * g_percentScale), m_textHP);
        }
        m_editRigHP->SetText(buffer);

        g_path->GetText(g_strSShip_48, g_strKeyHullRepair0, m_hullRepairText0);
        g_path->GetText(g_strSShip_49, g_strKeyHullRepair1, m_hullRepairText1);
        g_path->GetText(g_strSShip_50, g_strKeyRigRepair0, m_rigRepairText0);
        g_path->GetText(g_strSShip_51, g_strKeyRigRepair1, m_rigRepairText1);

        const char *leakText =
            (((STATUS_PLAYER_SHIP_VIEW *)g_partyPlayer)->m_hullRatio < g_half) ? m_textLeaking : g_shipNoLeakText;
        m_editLeaking->SetText(leakText);
        m_editMastBroken->SetText(g_shipNoMastBrokenText);

        int deckCannons = 0;
        int backCannons = 0;
        for (int iCannon = 0; iCannon < 3; ++iCannon)
        {
            deckCannons += g_data->m_ships[g_partyShipIndex].m_deckcannons[iCannon];
            backCannons += g_data->m_ships[g_partyShipIndex].m_cannonback[iCannon];
        }

        int selectedWeapon = ((STATUS_PLAYER_SHIP_VIEW *)g_partyPlayer)->m_weaponIndex;
        m_editCannon->SetText(m_weapons[selectedWeapon].m_text);
        BlitImage(m_canvasSurface, m_weapons[selectedWeapon].m_image, &m_cannonRect, 0, 0, 0);

        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelGunports.m_x,
                        m_labelGunports.m_y, m_labelGunports.m_flags, 0, m_labelGunports.m_color, g_strFormatInt_58,
                        backCannons + 2 * deckCannons);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelBoard.m_x,
                        m_labelBoard.m_y, m_labelBoard.m_flags, 0, m_labelBoard.m_color, g_strFormatIntPlusInt,
                        deckCannons, deckCannons);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelStern.m_x,
                        m_labelStern.m_y, m_labelStern.m_flags, 0, m_labelStern.m_color, g_strFormatInt_59,
                        backCannons);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface,
                        m_labelCaliberSet.m_x, m_labelCaliberSet.m_y, m_labelCaliberSet.m_flags, 0,
                        m_labelCaliberSet.m_color, g_strFormatInt_60, g_data->m_cannons[selectedWeapon].m_params[0]);

        int caliberAllowed = 12;
        if (ship->m_weaponType & 2)
            caliberAllowed = 16;
        if (ship->m_weaponType & 4)
            caliberAllowed = 24;
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface,
                        m_labelCaliberAllowed.m_x, m_labelCaliberAllowed.m_y, m_labelCaliberAllowed.m_flags, 0,
                        m_labelCaliberAllowed.m_color, g_strFormatInt_61, caliberAllowed);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface,
                        m_labelShotweight.m_x, m_labelShotweight.m_y, m_labelShotweight.m_flags, 0,
                        m_labelShotweight.m_color, g_strFormatInt_62, g_data->m_cannons[selectedWeapon].m_params[0]);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelFirerange.m_x,
                        m_labelFirerange.m_y, m_labelFirerange.m_flags, 0, m_labelFirerange.m_color, g_strFormatInt_63,
                        g_data->m_cannons[selectedWeapon].m_params[1]);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface,
                        m_labelReloadrate.m_x, m_labelReloadrate.m_y, m_labelReloadrate.m_flags, 0,
                        m_labelReloadrate.m_color, g_strFormatInt_64, m_weapons[selectedWeapon].m_reloadtime);
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSShipDrawInfo);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSShipDrawInfo);
        throw;
    }
}

// 0x1000B370
dword CSShip::Realize()
{
    try
    {
        if (m_rebuild)
        {
            BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
            DrawInfo();
            m_wrapper->UpdateAll();
            m_rebuild = 0;
            m_redraw = 1;
        }
        if (m_redraw)
            DrawImageRect(m_canvasSurface, m_offsetX, m_offsetY, 0);
        m_redraw = 0;
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSShipRealize);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSShipRealize);
        throw;
    }
}

// 0x1000B450
dword CSShip::Execute(dword DeltaTime)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        m_wrapper->ProcessMessage(&point, 0x113, DeltaTime, 0);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSShipExecute);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSShipExecute);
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
        if (iMsg == WM_KEYDOWN && wParam == VK_ESCAPE)
            STATUS_SwitchScreen(10);
        m_wrapper->ProcessMessage(&point, iMsg, wParam, lParam);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSShipProcessMessage);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSShipProcessMessage);
        throw;
    }
}

// 0x1000B5E0
void __fastcall CSShip::ButtonCallback(CButton *b, CSShip *Temp)
{
    try
    {
        int oldState = b->m_result;
        int clicked = (int)b->m_dragStep;
        b->m_dragStep = 0;
        b->m_result = 0;
        int id = b->m_id;
        int surface = Temp->m_buttons[id].m_surfaces[b->m_state];
        BlitImageAuto(Temp->m_canvasSurface, surface, b->m_rect.left, b->m_rect.top, 1);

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
                    g_partyPlayer = g_party[--g_partyIndex];
                    g_partyShipIndex = STATUS_FindShipIndex(g_partyPlayer);
                    if (g_partyIndex == 0)
                        b->SetEnabled(0);
                    STATUS_SwitchScreen(2);
                    Temp->m_buttons[7].m_control->SetEnabled(1);
                    break;
                case 7:
                    g_partyPlayer = g_party[++g_partyIndex];
                    g_partyShipIndex = STATUS_FindShipIndex(g_partyPlayer);
                    STATUS_SwitchScreen(2);
                    if (g_partyIndex >= g_partyCount - 1)
                        b->SetEnabled(0);
                    Temp->m_buttons[6].m_control->SetEnabled(1);
                    break;
                default:
                    break;
            }
        }
        Temp->m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSShipButtonCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSShipButtonCallback);
        throw;
    }
}

// 0x1000B7D0
void __fastcall CSShip::EditHelpCallback(CEdit *e, CSShip *Temp)
{
    try
    {
        Temp->m_redraw = 1;
        BlitRect(Temp->m_canvasSurface, Temp->m_backgroundSurface, &e->m_rect, 0, 0, 0);

        int lineHeight = e->m_lineHeight;
        int top = e->m_rect.top;
        int centeredY = (int)((double)(e->m_rect.bottom - top - lineHeight * e->m_lineCount) * g_half);
        int line = e->m_topLine;
        char destination[256];
        while (line < e->m_topLine + e->m_visibleLines)
        {
            if (line < e->m_lineCount)
            {
                int count = e->m_lines[line].count;
                strncpy(destination, e->m_lines[line].start, count);
                destination[count] = 0;
                int x = (int)((double)(e->m_rect.left + e->m_rect.right) * g_half);
                int y = top + centeredY + (line - e->m_topLine) * lineHeight;
                STATUS_DrawText(g_uiFont, e->m_fontName, e->m_fontSize, Temp->m_canvasSurface, x, y, 1, 1, e->m_color,
                                g_strFormatStr_8, destination);
            }
            ++line;
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSShipEditHelpCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSShipEditHelpCallback);
        throw;
    }
}

// 0x1000B970
void __fastcall CSShip::EditShipNameCallback(CEdit *e, CSShip *Temp)
{
    try
    {
        RECT rc;
        rc.left = e->m_rect.left - 7;
        rc.top = e->m_rect.top - 7;
        rc.right = e->m_rect.right + 7;
        rc.bottom = e->m_rect.bottom + 7;
        Temp->m_redraw = 1;
        BlitRect(Temp->m_canvasSurface, Temp->m_backgroundSurface, &rc, 0, 0, 0);

        if (g_partyIndex == 0)
        {
            STATUS_PLAYER_SHIP_VIEW *player = (STATUS_PLAYER_SHIP_VIEW *)g_player;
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
            int x = (int)((double)(e->m_rect.left + e->m_rect.right) * g_half);
            int y = centerY - e->m_lineHeight / 2;
            STATUS_DrawText(g_uiFont, e->m_fontName, e->m_fontSize, Temp->m_canvasSurface, x, y, 1, 1, e->m_color,
                            destination);
            ++line;
        }

        if (e->m_blinkState)
        {
            int activeLine = e->m_activeLine;
            strncpy(destination, e->m_lines[activeLine].start, e->m_lines[activeLine].count);

            int halfLine;
            g_uiFont->Measure(e->m_fontName, e->m_fontSize, 1, destination, &halfLine, 0);

            int cursorPos = e->m_cursor - (int)(e->m_lines[activeLine].start - e->m_lines[0].start);
            destination[cursorPos] = 0;

            int halfCursor;
            g_uiFont->Measure(e->m_fontName, e->m_fontSize, 1, destination, &halfCursor, 0);

            int x = (int)((double)(halfCursor - halfLine / 2) + (double)(e->m_rect.left + e->m_rect.right) * g_half
                          - (double)g_scaleXBase * g_cursorOffsetScale);
            int y = centerY - e->m_fontSize / 2;
            STATUS_DrawText(g_uiFont, e->m_fontName, e->m_fontSize, Temp->m_canvasSurface, x, y, 0, 1, e->m_color,
                            g_pipeSpace);
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSShipEditShipNameCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSShipEditShipNameCallback);
        throw;
    }
}
