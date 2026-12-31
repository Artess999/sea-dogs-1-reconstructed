#include "engine_config.h"
#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "s_ship.h"
#include "ui_2d.h"

enum
{
    STATUS_SHIP_LABEL_LIMIT = 128
};

char g_shipWeaponImagePrefix[4];
char g_shipSpriteImagePrefix[4];
char g_shipNoLeakText[4];
char g_shipNoMastBrokenText[4];

CSShip::CSShip()
{
    m_wrapper = 0;
}

CSShip::~CSShip()
{
    try
    {
        UI_2D *wrapper = m_wrapper;
        if (wrapper)
        {
            wrapper->ReleaseWidgets();
            ::operator delete(wrapper);
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSShipDestructor);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSShipDestructor);
        throw;
    }
}

#pragma inline_depth(0)

void CSShip::Init()
{
    try
    {
        char buffer[256];
        STATUS_LABEL_DESC tempLabel;
        m_wrapper = new UI_2D(g_api, 0);
        m_backgroundSurface = LoadTextureName(g_path->GetString("SShip", "background"), g_texturePath);
        m_offsetX = 0;
        m_offsetY = 0;
        m_wrapper->SetViewport(0, 0);
        m_screenRect = g_screenRect;
        m_canvasSurface = (int)CreateSurface(&m_screenRect);
        dword copySurface = CreateSurface(&m_screenRect);
        BlitImageRect((int)copySurface, m_backgroundSurface, &g_screenRect, 0);
        g_api2d->ReleaseSprite(m_backgroundSurface);
        m_backgroundSurface = (int)copySurface;

        STATUS_CreateButton("SStuff", "lb_Chest", m_backgroundSurface, 4, 0, 0x0F, (int)ButtonCallback, this,
                            &m_buttons[4], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Stuff", m_backgroundSurface, 1, 0, 0x0F, (int)ButtonCallback, this,
                            &m_buttons[1], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Goods", m_backgroundSurface, 2, 0, 0x0F, (int)ButtonCallback, this,
                            &m_buttons[2], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_LogBook", m_backgroundSurface, 5, 0, 0x0F, (int)ButtonCallback, this,
                            &m_buttons[5], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Ship", m_backgroundSurface, 3, 0, 0x0F, (int)ButtonCallback, this,
                            &m_buttons[3], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Exit", m_backgroundSurface, 0, 0, 0x0F, (int)ButtonCallback, this,
                            &m_buttons[0], m_wrapper);
        ((CButton *)m_buttons[3].m_control)->SetEnabledState(0);
        STATUS_CreateButton("SShip", "lb_PrevShip", -1, 6, 0, 0x0F, (int)ButtonCallback, this, &m_buttons[6],
                            m_wrapper);
        STATUS_CreateButton("SShip", "lb_NextShip", -1, 7, 0, 0x0F, (int)ButtonCallback, this, &m_buttons[7],
                            m_wrapper);

        STATUS_CreateText("SShip", "title0", m_backgroundSurface, &m_titles[0]);
        STATUS_DrawFrame("SShip", "vignette0", m_backgroundSurface);
        STATUS_DrawFrame("SShip", "vignette1", m_backgroundSurface);
        STATUS_DrawFrame("SShip", "vignette2", m_backgroundSurface);
        STATUS_DrawFrame("SShip", "vignette3", m_backgroundSurface);
        STATUS_DrawFrame("Common", "vignette_desc", m_backgroundSurface);

        for (int iTitle = 1; iTitle < (int)(sizeof(m_titles) / sizeof(m_titles[0])); ++iTitle)
        {
            sprintf(buffer, "title%d", iTitle);
            if (!STATUS_CreateText("SShip", buffer, m_backgroundSurface, &m_titles[iTitle]))
                break;
        }

        STATUS_GetIniRect("SShip", "ramka", -1, 0, 0, m_backgroundSurface, 0);

        m_editChar = STATUS_CreateEdit("SShip", "EditChar", m_backgroundSurface, 0, 0, this, m_wrapper);
        m_editChar->SetInputEnabled(0);
        m_editHullPercent = STATUS_CreateEdit("SShip", "EditHullPercent", m_backgroundSurface, 0, (int)EditHelpCallback,
                                              this, m_wrapper);
        m_editRigPercent = STATUS_CreateEdit("SShip", "EditRigPercent", m_backgroundSurface, 0, (int)EditHelpCallback,
                                             this, m_wrapper);
        m_editHullHP =
            STATUS_CreateEdit("SShip", "EditHullHP", m_backgroundSurface, 0, (int)EditHelpCallback, this, m_wrapper);
        m_editRigHP =
            STATUS_CreateEdit("SShip", "EditRigHP", m_backgroundSurface, 0, (int)EditHelpCallback, this, m_wrapper);
        m_editHullRepair = STATUS_CreateEdit("SShip", "EditHullRepair", m_backgroundSurface, 0, (int)EditHelpCallback,
                                             this, m_wrapper);
        m_editRigRepair =
            STATUS_CreateEdit("SShip", "EditRigRepair", m_backgroundSurface, 0, (int)EditHelpCallback, this, m_wrapper);
        m_editLeaking =
            STATUS_CreateEdit("SShip", "EditLeaking", m_backgroundSurface, 0, (int)EditHelpCallback, this, m_wrapper);
        m_editMastBroken = STATUS_CreateEdit("SShip", "EditMastBroken", m_backgroundSurface, 0, (int)EditHelpCallback,
                                             this, m_wrapper);

        for (int iShipLabel = 0; iShipLabel < STATUS_SHIP_LABEL_LIMIT; ++iShipLabel)
        {
            sprintf(buffer, "s_ship%d", iShipLabel);
            if (!STATUS_CreateLabel("SShip", buffer, m_backgroundSurface, &tempLabel, 0, 0, 1, 1))
                break;
        }

        g_path->GetRectWithText("SShip", "s_rect", &m_shipRect, 0);
        STATUS_ScaleRect(&m_shipRect);
        g_path->GetKey("SShip", "s_leaking", m_textLeaking);
        g_path->GetKey("SShip", "t_HP", m_textHP);

        STATUS_CreateLabel("SShip", "s_class", m_backgroundSurface, &m_labelClass, 0, 0, 1, 0);
        STATUS_CreateLabel("SShip", "s_speedrate", m_backgroundSurface, &m_labelSpeedrate, 0, 0, 1, 0);
        STATUS_CreateLabel("SShip", "s_turnrate", m_backgroundSurface, &m_labelTurnrate, 0, 0, 1, 0);
        STATUS_CreateLabel("SShip", "s_maxcrew", m_backgroundSurface, &m_labelMaxcrew, 0, 0, 1, 0);
        STATUS_CreateLabel("SShip", "s_mincrew", m_backgroundSurface, &m_labelMincrew, 0, 0, 1, 0);
        STATUS_CreateLabel("SShip", "s_capacity", m_backgroundSurface, &m_labelCapacity, 0, 0, 1, 0);
        STATUS_CreateLabel("SShip", "s_weight", m_backgroundSurface, &m_labelWeight, 0, 0, 1, 0);
        STATUS_CreateLabel("SShip", "s_Hull", m_backgroundSurface, &m_labelHull, 0, 0, 1, 0);
        STATUS_CreateLabel("SShip", "s_Rig", m_backgroundSurface, &m_labelRig, 0, 0, 1, 0);
        STATUS_CreateLabel("SShip", "s_ShipTypeName", m_backgroundSurface, &m_labelShipTypeName, 0, 0, 1, 0);
        STATUS_CreateLabel("SShip", "s_gunports", m_backgroundSurface, &m_labelGunports, 0, 0, 0, 0);
        STATUS_CreateLabel("SShip", "s_Board", m_backgroundSurface, &m_labelBoard, 0, 0, 0, 0);
        STATUS_CreateLabel("SShip", "s_Stern", m_backgroundSurface, &m_labelStern, 0, 0, 0, 0);
        STATUS_CreateLabel("SShip", "s_CaliberSet", m_backgroundSurface, &m_labelCaliberSet, 0, 0, 0, 0);
        STATUS_CreateLabel("SShip", "s_CaliberAllowed", m_backgroundSurface, &m_labelCaliberAllowed, 0, 0, 0, 0);
        STATUS_CreateLabel("SShip", "s_shotweight", m_backgroundSurface, &m_labelShotweight, 0, 0, 0, 0);
        STATUS_CreateLabel("SShip", "s_firerange", m_backgroundSurface, &m_labelFirerange, 0, 0, 0, 0);
        STATUS_CreateLabel("SShip", "s_reloadrate", m_backgroundSurface, &m_labelReloadrate, 0, 0, 0, 0);

        unk_181A0 = g_data->m_shipCount + 3;
        m_editShipTypeName = STATUS_CreateEdit("SShip", "EditShipTypeName", m_backgroundSurface, 0,
                                               (int)EditHelpCallback, this, m_wrapper);
        m_editShipName = STATUS_CreateEdit("SShip", "EditShipName", m_backgroundSurface, 0, (int)EditShipNameCallback,
                                           this, m_wrapper);
        m_editShipName->SetInputEnabled(1);
        m_editShipName->SetMaxLen(32);
        m_editCannon =
            STATUS_CreateEdit("SShip", "EditCannon", m_backgroundSurface, 0, (int)EditHelpCallback, this, m_wrapper);
        m_editShipDesc = STATUS_CreateEdit("SShip", "EditShipDesc", m_backgroundSurface, 0,
                                           (int)STATUS_EditTextCallback, this, m_wrapper);
        m_editShipDesc->SetLineHeight(m_editShipDesc->m_lineHeight - 2);
        g_path->GetKey("SShip", "e_BuyButClass", m_buyButClass);
        g_path->GetKey("SShip", "t_gold", m_textGold);
        unk_1819C = 0;
        unk_18194 = 0;

        for (int iShipName = 0; iShipName < g_data->m_shipCount; ++iShipName)
        {
            sprintf(buffer, "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme", g_localeInfo->language,
                    g_data->m_ships[iShipName].m_filename);
            LoadTextFromFile(buffer, m_shipTypeNames[iShipName].m_name, sizeof(m_shipTypeNames[iShipName].m_name));
        }
        for (int iShipDesc = 0; iShipDesc < g_data->m_shipCount; ++iShipDesc)
        {
            sprintf(buffer, "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.txt", g_localeInfo->language,
                    g_data->m_ships[iShipDesc].m_filename);
            LoadTextFromFile(buffer, m_shipDesc[iShipDesc], sizeof(m_shipDesc[iShipDesc]));
        }

        g_path->GetRectEx("SShip", "shipsprite_rect", &m_shipSpriteRect, g_scaleXBase, g_scaleYBase);
        g_path->GetRectEx("SShip", "r_cannon", &m_cannonRect, g_scaleXBase, g_scaleYBase);

        memset(m_weapons, 0, sizeof(m_weapons));
        for (int iWeapon = 0; iWeapon < (int)(sizeof(m_weapons) / sizeof(m_weapons[0])); ++iWeapon)
        {
            sprintf(m_weapons[iWeapon].m_text, "#ShipYardWeapon%d#", iWeapon);
            g_path->ResolveIni(m_weapons[iWeapon].m_text);
            g_path->GetText(m_weapons[iWeapon].m_text);
            m_weapons[iWeapon].m_price = g_data->m_cannons[iWeapon].m_price;
            m_weapons[iWeapon].m_param0 = g_data->m_cannons[iWeapon].m_params[0];
            m_weapons[iWeapon].m_param1 = g_data->m_cannons[iWeapon].m_params[1];
            m_weapons[iWeapon].m_reloadtime = g_data->m_cannons[iWeapon].m_reloadtime;
            sprintf(buffer, "GOODS\\GOODS\\%s64.tga", g_data->m_cannons[iWeapon].m_filename);
            m_weapons[iWeapon].m_image = LoadCachedImage(buffer, g_shipWeaponImagePrefix);
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSShipInit);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSShipInit);
        throw;
    }
}

#pragma inline_depth()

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
            sprintf(buffer, "GOODS\\SHIPS\\%s_lg.tga", g_data->m_ships[g_partyShipIndex].m_filename);
            int image = LoadCachedImage(buffer, g_shipSpriteImagePrefix);
            BlitImageRect(m_backgroundSurface, image, &m_shipSpriteRect, 0);
            m_editShipDesc->SetText(m_shipDesc[g_partyShipIndex]);
        }

        if (g_partyIndex == 0)
            m_buttons[6].m_control->SetEnabled(0);
        if (g_partyCount == 1)
            m_buttons[7].m_control->SetEnabled(0);

        PLAYER *player = g_partyPlayer;
        float weaponFraction = 0.0625f;
        float rigScale = 1.0666667f;
        player->m_ship.m_hullRatio = (float)player->m_ship.m_hullCur / (float)player->m_ship.m_hullMax;
        m_hullPercent = (int)(player->m_ship.m_hullRatio * g_percentScale + g_half);

        if (player->m_rig.m_maxRig <= 0)
            player->m_rig.m_maxRig = 16;
        float total = g_zeroFloat;
        for (int iWeapon = 0; iWeapon < player->m_rig.m_maxRig; ++iWeapon)
        {
            float value = g_zeroFloat;
            for (int iBit = 0; iBit < 32; ++iBit)
            {
                if (((player->m_rig.m_rigDamage[iWeapon] >> iBit) & 1) == 0)
                    value = value + g_oneFloat;
            }
            value = (value * g_riggingBitScale - weaponFraction) * rigScale;
            if (value < g_zeroFloat)
                value = g_zeroFloat;
            total = total + value;
        }
        m_rigPercent = (int)(total / (float)player->m_rig.m_maxRig * g_percentScale + g_half);

        BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
        m_editShipName->SetText(g_partyPlayer->m_ship.m_shipName);
        m_editShipName->SetInputEnabled(g_partyIndex == 0);
        m_wrapper->SelectWidget(m_editShipName);
        m_editShipName->m_activeLine = 0;
        m_editShipName->m_cursor = (int)strlen(m_editShipName->m_text);
        m_wrapper->SetModal(0);
        m_wrapper->Reset();
        m_rebuild = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSShipStart);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSShipStart);
        throw;
    }
}

void CSShip::DrawInfo()
{
    try
    {
        if (g_partyShipIndex < 0)
            return;

        GAME_SHIP *ship = &g_data->m_ships[g_partyShipIndex];
        char buffer[256];

        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelClass.m_x,
                        m_labelClass.m_y, 0, 1, m_editChar->m_color, "%d", ship->m_class);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelSpeedrate.m_x,
                        m_labelSpeedrate.m_y, 0, 1, m_editChar->m_color, "%.1f", ship->m_speedrate);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelTurnrate.m_x,
                        m_labelTurnrate.m_y, 0, 1, m_editChar->m_color, "%.1f", ship->m_turnrate);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelMaxcrew.m_x,
                        m_labelMaxcrew.m_y, 0, 1, m_editChar->m_color, "%d", ship->m_maxcrew);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelMincrew.m_x,
                        m_labelMincrew.m_y, 0, 1, m_editChar->m_color, "%d", ship->m_mincrew);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelCapacity.m_x,
                        m_labelCapacity.m_y, 0, 1, m_editChar->m_color, "%d", ship->m_capacity);
        int cargoWeight = STATUS_CalcCargoWeight(g_partyPlayer);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelWeight.m_x,
                        m_labelWeight.m_y, 0, 1, m_editChar->m_color, "%d", cargoWeight);

        m_editShipTypeName->SetText(m_shipTypeNames[g_partyShipIndex].m_name);

        m_buttons[6].m_control->Update();
        m_buttons[7].m_control->Update();

        sprintf(buffer, "%d%%", m_hullPercent);
        m_editHullPercent->SetText(buffer);
        sprintf(buffer, "%d%%", m_rigPercent);
        m_editRigPercent->SetText(buffer);

        sprintf(buffer, "(%d/%d %s)", g_partyPlayer->m_ship.m_hullCur, ship->m_hitpoint, m_textHP);
        m_editHullHP->SetText(buffer);

        if (g_partyPlayer->m_rig.m_curRig <= g_zeroFloat || g_partyPlayer->m_rig.m_maxRig <= 0)
        {
            sprintf(buffer, "(%d/%d %s)", 650 * m_rigPercent / 100, 650, m_textHP);
        }
        else
        {
            int curRig = (int)(g_partyPlayer->m_rig.m_maxRig * g_partyPlayer->m_rig.m_rigRatio * g_percentScale);
            sprintf(buffer, "(%d/%d %s)", curRig, (int)(g_partyPlayer->m_rig.m_maxRig * g_percentScale), m_textHP);
        }
        m_editRigHP->SetText(buffer);

        g_path->GetText("SShip", "s_HullRepair0", m_hullRepairText0);
        g_path->GetText("SShip", "s_HullRepair1", m_hullRepairText1);
        g_path->GetText("SShip", "s_RigRepair0", m_rigRepairText0);
        g_path->GetText("SShip", "s_RigRepair1", m_rigRepairText1);

        const char *leakText = (g_partyPlayer->m_ship.m_hullRatio < g_half) ? m_textLeaking : g_shipNoLeakText;
        m_editLeaking->SetText(leakText);
        m_editMastBroken->SetText(g_shipNoMastBrokenText);

        int deckCannons = 0;
        int backCannons = 0;
        for (int iCannon = 0; iCannon < (int)(sizeof(g_data->m_ships[g_partyShipIndex].m_deckcannons)
                                              / sizeof(g_data->m_ships[g_partyShipIndex].m_deckcannons[0]));
             ++iCannon)
        {
            deckCannons += g_data->m_ships[g_partyShipIndex].m_deckcannons[iCannon];
            backCannons += g_data->m_ships[g_partyShipIndex].m_cannonback[iCannon];
        }

        int selectedWeapon = g_partyPlayer->m_ship.m_weaponIndex;
        m_editCannon->SetText(m_weapons[selectedWeapon].m_text);
        BlitImage(m_canvasSurface, m_weapons[selectedWeapon].m_image, &m_cannonRect, 0, 0, 0);

        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelGunports.m_x,
                        m_labelGunports.m_y, m_labelGunports.m_flags, 0, m_labelGunports.m_color, "%d",
                        backCannons + 2 * deckCannons);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelBoard.m_x,
                        m_labelBoard.m_y, m_labelBoard.m_flags, 0, m_labelBoard.m_color, "%d + %d", deckCannons,
                        deckCannons);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelStern.m_x,
                        m_labelStern.m_y, m_labelStern.m_flags, 0, m_labelStern.m_color, "%d", backCannons);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface,
                        m_labelCaliberSet.m_x, m_labelCaliberSet.m_y, m_labelCaliberSet.m_flags, 0,
                        m_labelCaliberSet.m_color, "%d", g_data->m_cannons[selectedWeapon].m_params[0]);

        int caliberAllowed = 12;
        if (ship->m_weaponType & 2)
            caliberAllowed = 16;
        if (ship->m_weaponType & 4)
            caliberAllowed = 24;
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface,
                        m_labelCaliberAllowed.m_x, m_labelCaliberAllowed.m_y, m_labelCaliberAllowed.m_flags, 0,
                        m_labelCaliberAllowed.m_color, "%d", caliberAllowed);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface,
                        m_labelShotweight.m_x, m_labelShotweight.m_y, m_labelShotweight.m_flags, 0,
                        m_labelShotweight.m_color, "%d", g_data->m_cannons[selectedWeapon].m_params[0]);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface, m_labelFirerange.m_x,
                        m_labelFirerange.m_y, m_labelFirerange.m_flags, 0, m_labelFirerange.m_color, "%d",
                        g_data->m_cannons[selectedWeapon].m_params[1]);
        STATUS_DrawText(g_uiFont, m_editChar->m_fontName, m_editChar->m_fontSize, m_canvasSurface,
                        m_labelReloadrate.m_x, m_labelReloadrate.m_y, m_labelReloadrate.m_flags, 0,
                        m_labelReloadrate.m_color, "%d", m_weapons[selectedWeapon].m_reloadtime);
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSShipDrawInfo);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSShipDrawInfo);
        throw;
    }
}

BOOL CSShip::Realize()
{
    try
    {
        if (m_rebuild)
        {
            BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
            DrawInfo();
            m_wrapper->Reset();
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
        g_log->AppendTrace((void *)g_strLogCSShipRealize);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSShipRealize);
        throw;
    }
}

BOOL CSShip::Execute(DWORD DeltaTime)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        m_wrapper->ProcessEvent(&point, 0x113, DeltaTime, 0);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSShipExecute);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSShipExecute);
        throw;
    }
}

BOOL CSShip::ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        if (iMsg == WM_KEYDOWN && wParam == VK_ESCAPE)
            STATUS_SwitchScreen(10);
        m_wrapper->ProcessEvent(&point, iMsg, wParam, lParam);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSShipProcessMessage);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSShipProcessMessage);
        throw;
    }
}

void __fastcall CSShip::ButtonCallback(CButton *b, char *Temp)
{
    try
    {
        CSShip *self = (CSShip *)Temp;
        int clicked = (b->m_result == 1);
        int dragStep = b->m_dragStep;
        b->m_dragStep = 0;
        b->m_result = 0;
        BlitImageAuto(self->m_canvasSurface, self->m_buttons[b->m_id].m_surfaces[b->m_state], b->m_rect.left,
                      b->m_rect.top, 1);

        if (clicked || dragStep)
        {
            switch (b->m_id)
            {
                case 6:
                    g_partyPlayer = g_party[--g_partyIndex];
                    g_partyShipIndex = STATUS_FindShipIndex(g_partyPlayer);
                    if (g_partyIndex == 0)
                        b->SetEnabled(0);
                    STATUS_SwitchScreen(2);
                    self->m_buttons[7].m_control->SetEnabled(1);
                    break;
                case 7:
                    g_partyPlayer = g_party[++g_partyIndex];
                    g_partyShipIndex = STATUS_FindShipIndex(g_partyPlayer);
                    STATUS_SwitchScreen(2);
                    if (g_partyIndex >= g_partyCount - 1)
                        b->SetEnabled(0);
                    self->m_buttons[6].m_control->SetEnabled(1);
                    break;
                case 0:
                    STATUS_SwitchScreen(10);
                    break;
                case 4:
                    STATUS_SwitchScreen(3);
                    break;
                case 1:
                    STATUS_SwitchScreen(0);
                    break;
                case 2:
                    STATUS_SwitchScreen(1);
                    break;
                case 5:
                    STATUS_SwitchScreen(4);
                    break;
                default:
                    break;
            }
        }
        self->m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSShipButtonCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSShipButtonCallback);
        throw;
    }
}

void __fastcall CSShip::EditHelpCallback(CEdit *e, char *Temp)
{
    try
    {
        CSShip *self = (CSShip *)Temp;
        self->m_redraw = 1;
        BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &e->m_rect, 0, 0, 0);

        int top = e->m_rect.top;
        int yOffset = e->m_rect.bottom - e->m_rect.top;
        int product = e->m_lineHeight * e->m_lineCount;
        yOffset -= product;
        yOffset = (int)((double)yOffset * g_half);
        for (int line = e->m_topLine; line < e->m_topLine + e->m_visibleLines; ++line)
        {
            if (line < e->m_lineCount)
            {
                char destination[256];
                strncpy(destination, e->m_lines[line].start, e->m_lines[line].count);
                destination[e->m_lines[line].count] = 0;
                STATUS_DrawText(g_uiFont, e->m_fontName, e->m_fontSize, self->m_canvasSurface,
                                (int)((double)(e->m_rect.left + e->m_rect.right) * g_half),
                                (line - e->m_topLine) * e->m_lineHeight + yOffset + top, 1, 1, e->m_color, "%s",
                                destination);
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSShipEditHelpCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSShipEditHelpCallback);
        throw;
    }
}

void __fastcall CSShip::EditShipNameCallback(CEdit *e, char *Temp)
{
    try
    {
        CSShip *self = (CSShip *)Temp;
        RECT rect = e->m_rect;
        rect.left -= 7;
        rect.top -= 7;
        rect.right += 7;
        rect.bottom += 7;
        self->m_redraw = 1;
        BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &rect, 0, 0, 0);

        if (g_partyIndex == 0)
        {
            strncpy(g_player->m_ship.m_shipName, e->m_text, sizeof(g_player->m_ship.m_shipName) - 1);
        }

        int centerY = e->m_rect.top + (e->m_rect.bottom - e->m_rect.top) / 2;
        int line = e->m_topLine;
        char destination[256];
        while (line <= e->m_topLine)
        {
            strncpy(destination, e->m_lines[line].start, e->m_lines[line].count);
            destination[e->m_lines[line].count] = 0;
            STATUS_DrawText(g_uiFont, e->m_fontName, e->m_fontSize, self->m_canvasSurface,
                            (int)((double)(e->m_rect.left + e->m_rect.right) * g_half), centerY - e->m_lineHeight / 2,
                            1, 1, e->m_color, destination);
            ++line;
        }

        if (e->m_blinkState)
        {
            strncpy(destination, e->m_lines[e->m_activeLine].start, e->m_lines[e->m_activeLine].count);

            int halfLine;
            int halfCursor;
            g_uiFont->MeasureText(e->m_fontName, e->m_fontSize, 1, destination, &halfLine, 0);

            int cursorPos = e->m_cursor - (int)(e->m_lines[e->m_activeLine].start - e->m_lines[0].start);
            destination[cursorPos] = 0;

            g_uiFont->MeasureText(e->m_fontName, e->m_fontSize, 1, destination, &halfCursor, 0);

            STATUS_DrawText(g_uiFont, e->m_fontName, e->m_fontSize, self->m_canvasSurface,
                            (int)((double)(halfCursor - halfLine / 2)
                                  + (double)(e->m_rect.left + e->m_rect.right) * g_half
                                  - (double)g_cursorOffsetScale * g_scaleXBase),
                            centerY - e->m_fontSize / 2, 0, 1, e->m_color, "| ");
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSShipEditShipNameCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSShipEditShipNameCallback);
        throw;
    }
}
