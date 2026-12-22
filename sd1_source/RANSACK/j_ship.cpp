#include "RANSACK.h"
#include "ui_types.h"
#include "game_data.h"
#include "RANSACK_win.h"
#include "RANSACK_uifw.h"
#include "RANSACK_2d.h"
#include "RANSACK_widget.h"
#include "RANSACK_path.h"
#include "idf_reader.h"
#include "RANSACK_data.h"
#include "RANSACK_ship.h"

// Layout helpers living in b_layout.cpp (reference 0x10002980, 0x10002A80).
// They are not declared in a shared header yet.
extern int __fastcall RansackSyncLayoutRect(const char *app, const char *key, int surface);
extern void __fastcall RansackLoadLayoutRect(const char *app, const char *key, int id, int dx, int dy, int image,
                                             RECT *out);

// Reference 0x10002B70: request a window switch (defined in i_entity.cpp).
int __fastcall RansackSwitchScreen(int index);

// ---------------------------------------------------------------------------
// RansackShipExchange construction / destruction.
// ---------------------------------------------------------------------------

// 0x100064C0
RansackShipExchange::RansackShipExchange()
{
    m_ui2d = 0;
}

// 0x10006500
RansackShipExchange::~RansackShipExchange()
{
    Ransack2D *d = m_ui2d;
    if (d)
    {
        d->~Ransack2D();
        operator delete(d);
    }
}

// 0x10006FD0 (slot 2)
int RansackShipExchange::Activate()
{
    return 1;
}

// ---------------------------------------------------------------------------
// 0x10006530 (slot 0)
// ---------------------------------------------------------------------------
int RansackShipExchange::Create()
{
    char buffer[256];
    char format[0x174];

    m_ui2d = new Ransack2D(g_api, 0);
    m_host = reinterpret_cast<VAPI *>(VAPI_SEND_MESSAGE_OF(g_dispatch)(g_dispatch, 3018, 5, 0, 0));

    m_backgroundSurface = RansackLoadImage(g_ransackPath->GetKey(g_strShipExchange, g_strBackground_2), g_pathPrefix);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);

    m_screenRect.left = (LONG)g_screenLeft;
    m_screenRect.top = (LONG)g_screenTop;
    m_screenRect.right = (LONG)g_screenRight;
    m_screenRect.bottom = (LONG)g_screenBottom;
    m_screenSurface = (dword)RansackCreateSurface(&m_screenRect);
    int secondSurface = RansackCreateSurface(&m_screenRect);
    RansackBlitRect(secondSurface, (int)m_backgroundSurface, (RECT *)&g_screenLeft, 0);
    m_backgroundSurface = (dword)secondSurface;

    m_editHelp = (RansackTextPanel *)RansackCreateText(g_strCommon_6, g_strEditHelp, (int)m_backgroundSurface, 0,
                                                       (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);

    RansackCreateButton(g_strTransfer, g_strLbExit, (int)m_backgroundSurface, 0, 0, 15,
                        (int)RansackShipExchangeButtonNotify, (int)this, reinterpret_cast<char *>(&m_buttonSlots[0]),
                        m_ui2d);
    RansackCreateButton(g_strTransfer_2, g_strLbGoods, (int)m_backgroundSurface, 2, 0, 15,
                        (int)RansackShipExchangeButtonNotify, (int)this, reinterpret_cast<char *>(&m_buttonSlots[2]),
                        m_ui2d);
    RansackCreateButton(g_strShipExchange_2, g_strLbChangeShip, (int)m_backgroundSurface, 3, 0, 15,
                        (int)RansackShipExchangeButtonNotify, (int)this, reinterpret_cast<char *>(&m_buttonSlots[3]),
                        m_ui2d);

    RansackParseFormat(g_strShipExchange_3, g_strTitle0, (int)m_backgroundSurface,
                       reinterpret_cast<char *>(&m_titleDescs[0]));
    RansackSyncLayoutRect(g_strCommon_7, g_strVignetteMain, (int)m_backgroundSurface);
    RansackSyncLayoutRect(g_strShipExchange_4, g_strVignette0, (int)m_backgroundSurface);
    RansackSyncLayoutRect(g_strShipExchange_5, g_strVignette1, (int)m_backgroundSurface);
    RansackSyncLayoutRect(g_strCommon_8, g_strVignetteDesc, (int)m_backgroundSurface);

    for (int i = 1; i < 64; ++i)
    {
        sprintf(buffer, g_strTitleD, i);
        if (!RansackParseFormat(g_strShipExchange_6, buffer, (int)m_backgroundSurface,
                                reinterpret_cast<char *>(&m_titleDescs[i])))
            break;
    }

    RansackCreateButton(g_strShipExchange_7, g_strLbCurrentShip, (int)m_backgroundSurface, 4, 0, 15,
                        (int)RansackShipExchangeButtonNotify, (int)this, reinterpret_cast<char *>(&m_buttonSlots[4]),
                        m_ui2d);
    RansackCreateButton(g_strShipExchange_8, g_strLbTargetShip, (int)m_backgroundSurface, 5, 0, 15,
                        (int)RansackShipExchangeButtonNotify, (int)this, reinterpret_cast<char *>(&m_buttonSlots[5]),
                        m_ui2d);
    RansackCreateButton(g_strShipExchange_9, g_strLbTakePrize, (int)m_backgroundSurface, 6, 0, 15,
                        (int)RansackShipExchangeButtonNotify, (int)this, reinterpret_cast<char *>(&m_buttonSlots[6]),
                        m_ui2d);
    RansackCreateButton(g_strShipExchange_10, g_strLbDescUp, (int)m_backgroundSurface, 7, 0, 31,
                        (int)RansackShipExchangeButtonNotify, (int)this, reinterpret_cast<char *>(&m_buttonSlots[7]),
                        m_ui2d);
    RansackCreateButton(g_strShipExchange_11, g_strLbDescDown, (int)m_backgroundSurface, 8, 0, 31,
                        (int)RansackShipExchangeButtonNotify, (int)this, reinterpret_cast<char *>(&m_buttonSlots[8]),
                        m_ui2d);

    m_editCenterSType =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_12, g_strEditCenterSType, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editCenterSName =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_13, g_strEditCenterSName, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);

    RansackLoadLayoutRect(g_strShipExchange_14, g_strRamka, -1, 0, 0, (int)m_backgroundSurface, 0);

    m_editChar = (RansackTextPanel *)RansackCreateText(g_strShipExchange_15, g_strEditChar, (int)m_backgroundSurface, 0,
                                                       0, (int)this, m_ui2d);
    m_editDesc = (RansackTextPanel *)RansackCreateText(g_strShipExchange_16, g_strEditDesc, (int)m_backgroundSurface, 0,
                                                       (int)RansackDrawTextBlock, (int)this, m_ui2d);
    m_editDesc->SetInputEnabled(0);

    for (int shipSlot = 0; shipSlot < 32; ++shipSlot)
    {
        sprintf(buffer, g_strSShipD, shipSlot);
        RansackParseFormatEx(g_strShipExchange_17, buffer, (int)m_backgroundSurface, format, 0, 0, 1, 1);
    }

    g_ransackPath->GetIntList(g_strShipExchange_18, g_strSRect, (int *)&m_shipRect, 0);
    RansackScaleRect(&m_shipRect);

    RansackParseFormatEx(g_strShipExchange_19, g_strSType, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[20]), 0, 0, 1, 0);
    RansackParseFormatEx(g_strShipExchange_20, g_strSClass, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[0]), 0, 0, 1, 0);
    RansackParseFormatEx(g_strShipExchange_21, g_strSHitpoints, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[1]), 0, 0, 1, 0);
    RansackParseFormatEx(g_strShipExchange_22, g_strSSpeedrate, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[2]), 0, 0, 1, 0);
    RansackParseFormatEx(g_strShipExchange_23, g_strSTurnrate, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[3]), 0, 0, 1, 0);
    RansackParseFormatEx(g_strShipExchange_24, g_strSMaxcrew, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[4]), 0, 0, 1, 0);
    RansackParseFormatEx(g_strShipExchange_25, g_strSMincrew, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[5]), 0, 0, 1, 0);
    RansackParseFormatEx(g_strShipExchange_26, g_strSCapacity, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[6]), 0, 0, 1, 0);
    RansackParseFormatEx(g_strShipExchange_27, g_strSGunports, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[19]), 0, 0, 1, 0);
    RansackParseFormatEx(g_strShipExchange_28, g_strSWeight, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[15]), 0, 0, 1, 0);
    RansackParseFormatEx(g_strShipExchange_29, g_strSHull, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[12]), 0, 0, 1, 0);
    RansackParseFormatEx(g_strShipExchange_30, g_strSRig, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[13]), 0, 0, 1, 0);
    RansackParseFormatEx(g_strShipExchange_31, g_strSShipTypeName, (int)m_backgroundSurface,
                         reinterpret_cast<char *>(&m_statTexts[14]), 0, 0, 1, 0);

    m_shipCountPlus3 = g_worldData->m_shipCount + 3;
    g_ransackPath->ReadKey(g_strShipExchange_32, g_strTGold, m_goldText);

    RansackWorld *world = g_worldData;
    const char *language = ((const ENGINE_CONFIG *)g_gameInfo)->language;
    for (int ship = 0; ship < world->m_shipCount; ++ship)
    {
        sprintf(buffer, g_strResourceTextsGoodsShipsNme, language, world->m_ships[ship].filename);
        RansackReadFile(buffer, m_shipNames[ship], 0x40);
    }
    for (int shipDesc = 0; shipDesc < world->m_shipCount; ++shipDesc)
    {
        sprintf(buffer, g_strResourceTextsGoodsShipsTxt, language, world->m_ships[shipDesc].filename);
        RansackReadFile(buffer, m_shipDescriptions[shipDesc], 0x200);
    }

    m_editHullPercent[0] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_33, g_strEditHullPercent, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editRigPercent[0] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_34, g_strEditRigPercent, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editHullHP[0] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_35, g_strEditHullHP, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editRigHP[0] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_36, g_strEditRigHP, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editHullRepair[0] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_37, g_strEditHullRepair, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editRigRepair[0] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_38, g_strEditRigRepair, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editHullUpgrade[0] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_39, g_strEditHullUpgrade, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editHullPercent[1] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_40, g_strEditHullPercent1, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editRigPercent[1] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_41, g_strEditRigPercent1, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editHullHP[1] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_42, g_strEditHullHP1, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editRigHP[1] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_43, g_strEditRigHP1, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editHullRepair[1] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_44, g_strEditHullRepair1, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editRigRepair[1] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_45, g_strEditRigRepair1, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);
    m_editHullUpgrade[1] =
        (RansackTextPanel *)RansackCreateText(g_strShipExchange_46, g_strEditHullUpgrade1, (int)m_backgroundSurface, 0,
                                              (int)RansackShipExchangeEditNotify, (int)this, m_ui2d);

    strcpy(m_changeButtonText, g_strRansackChangeButClass);
    g_ransackPath->ResolveTemplate(m_changeButtonText);
    strcpy(m_actionFormat, g_strRanShipBuyButClass);
    g_ransackPath->ResolveTemplate(m_actionFormat);
    g_ransackPath->ResolveKey(m_getShipButtonText, g_strRanSackGetShipButSkills);
    strcpy(m_prizeButtonText, g_strRanShipPrizeButCrew);
    g_ransackPath->ResolveTemplate(m_prizeButtonText);

    g_ransackPath->GetRectKey(g_strShipExchange_47, g_strShipspriteRect, (int *)&m_shipSpriteRect, g_uiScaleX,
                              g_uiScaleY);
    g_clearTargetHullOnExit = 1;
    return (int)m_shipSpriteRect.bottom;
}

// ---------------------------------------------------------------------------
// 0x10006EF0: refresh the selected ship's image and text panels.
// ---------------------------------------------------------------------------
void RansackShipExchange::UpdateShipDisplay(void *shipPtr)
{
    if (!shipPtr)
        return;
    RANSACK_GAME_SHIP *ship = static_cast<RANSACK_GAME_SHIP *>(shipPtr);
    char buffer[256];

    sprintf(buffer, g_strGoodsShipsSLgTga, ship->m_ship.m_model);
    int image = RansackCreateImage(buffer, g_emptyShipImagePrefix);
    RansackBlitRect((int)m_screenSurface, image, &m_shipSpriteRect, 0);
    g_api2d->ReleaseSprite((dword)image);

    m_editCenterSName->SetText(ship->m_ship.m_shipName);

    int index = g_worldData->FindShip(ship->m_ship.m_model);
    char *name = (index >= 0) ? m_shipNames[index] : g_emptyShipTypeName;
    m_editCenterSType->SetText(name);

    int shipIndex = RansackFindShipIndex(ship);
    m_editDesc->SetText(m_shipDescriptions[shipIndex]);
}

// ---------------------------------------------------------------------------
// 0x10006FE0 (slot 1)
// ---------------------------------------------------------------------------
void RansackShipExchange::Show()
{
    if (!m_created)
    {
        Create();
        m_created = 1;
    }

    UpdateShipDisplay(g_ownShip);

    m_prevPos = m_curPos;

    RansackBlitImage((int)m_screenSurface, (int)m_backgroundSurface, 0, 0, 0);
    m_ui2d->SetModal(0);
    m_ui2d->Reset();

    m_takePrizeFlag = 0;
    RANSACK_GAME_SHIP *current = static_cast<RANSACK_GAME_SHIP *>(g_ownShip);
    BOOL enablePrize = 1;
    if (!current->m_slots[0])
        enablePrize = 0;
    if (current->m_ship.m_minCrew + static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_ship.m_minCrew
        > current->m_ship.m_crewCur + static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_ship.m_crewCur)
    {
        m_takePrizeFlag = 1;
    }

    int lines = 6 - ((int)g_playerRankNum - 1) / 2;
    if (lines < 1)
        lines = 1;
    char buffer[256];
    sprintf(buffer, m_actionFormat, lines);
    m_editHelp->SetText(buffer);

    m_buttonSlots[6].m_widget->SetEnabledState(enablePrize);
    m_refresh = 1;
}

// ---------------------------------------------------------------------------
// 0x10007100: fill the two ships' stat fields and editing labels.
// ---------------------------------------------------------------------------
int RansackShipExchange::UpdateShipInfo(void *shipPtr, int side)
{
    int shipIndex = RansackFindShipIndex(shipPtr);
    if (shipIndex < 0)
        return shipIndex;

    GAME_SHIP_RECORD *record = &g_worldData->m_ships[shipIndex];
    int xOffset = (int)(g_uiScaleX * 520.0f * side);
    char buffer[256];
    char source[256];

    RansackDrawText(g_ransackFont, m_editChar->m_fontName, m_editChar->m_fontSize - 2, (int)m_screenSurface,
                    xOffset + m_statTexts[20].m_x, m_statTexts[20].m_y, (int)m_statTexts[20].m_flags, 1,
                    m_statTexts[20].m_color, g_strFormatStr_10, m_shipNames[shipIndex]);

    RansackDrawText(g_ransackFont, m_editChar->m_fontName, m_editChar->m_fontSize, (int)m_screenSurface,
                    xOffset + m_statTexts[0].m_x, m_statTexts[0].m_y, (int)m_statTexts[0].m_flags, 1,
                    m_statTexts[0].m_color, g_strFormatInt_56, record->shipClass);

    RansackDrawText(g_ransackFont, m_editChar->m_fontName, m_editChar->m_fontSize, (int)m_screenSurface,
                    xOffset + m_statTexts[1].m_x, m_statTexts[1].m_y, (int)m_statTexts[1].m_flags, 1,
                    m_statTexts[1].m_color, g_strFormatInt_57,
                    static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_ship.m_hullMax);

    RansackDrawText(g_ransackFont, m_editChar->m_fontName, m_editChar->m_fontSize, (int)m_screenSurface,
                    xOffset + m_statTexts[2].m_x, m_statTexts[2].m_y, (int)m_statTexts[2].m_flags, 1,
                    m_statTexts[2].m_color, g_strFormatFloat1, record->speedRate);

    RansackDrawText(g_ransackFont, m_editChar->m_fontName, m_editChar->m_fontSize, (int)m_screenSurface,
                    xOffset + m_statTexts[3].m_x, m_statTexts[3].m_y, (int)m_statTexts[3].m_flags, 1,
                    m_statTexts[3].m_color, g_strFormatFloat1_2, record->turnRate);

    RansackDrawText(g_ransackFont, m_editChar->m_fontName, m_editChar->m_fontSize, (int)m_screenSurface,
                    xOffset + m_statTexts[4].m_x, m_statTexts[4].m_y, (int)m_statTexts[4].m_flags, 1,
                    m_statTexts[4].m_color, g_strFormatInt_58, record->maxCrew);

    RansackDrawText(g_ransackFont, m_editChar->m_fontName, m_editChar->m_fontSize, (int)m_screenSurface,
                    xOffset + m_statTexts[5].m_x, m_statTexts[5].m_y, (int)m_statTexts[5].m_flags, 1,
                    m_statTexts[5].m_color, g_strFormatInt_59, record->minCrew);

    RansackDrawText(g_ransackFont, m_editChar->m_fontName, m_editChar->m_fontSize, (int)m_screenSurface,
                    xOffset + m_statTexts[6].m_x, m_statTexts[6].m_y, (int)m_statTexts[6].m_flags, 1,
                    m_statTexts[6].m_color, g_strFormatInt_60, record->capacity);

    RansackDrawText(g_ransackFont, m_editChar->m_fontName, m_editChar->m_fontSize, (int)m_screenSurface,
                    xOffset + m_statTexts[19].m_x, m_statTexts[19].m_y, (int)m_statTexts[19].m_flags, 1,
                    m_statTexts[19].m_color, g_strFormatInt_61, record->cannonsTotal);

    RansackDrawText(g_ransackFont, m_statTexts[14].m_fontName, m_statTexts[14].m_fontSize, (int)m_screenSurface,
                    xOffset + m_statTexts[14].m_x, m_statTexts[14].m_y, (int)m_statTexts[14].m_flags, 1,
                    m_statTexts[14].m_color, g_strFormatStr_11,
                    static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_ship.m_shipName);

    strcpy(source, g_strRanShipHp);
    g_ransackPath->ResolveTemplate(source);

    static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_rig.m_rigRatio =
        (float)(static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_rig.m_curRig
                / (double)static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_rig.m_maxRig);

    sprintf(buffer, g_strFormatFloat0Pct, static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_ship.m_hullRatio * 100.0);
    m_editHullPercent[side]->SetText(buffer);
    sprintf(buffer, g_strFormatFloat0Pct_2, static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_rig.m_rigRatio * 100.0);
    m_editRigPercent[side]->SetText(buffer);

    sprintf(buffer, g_strFormatParenIntIntStr,
            (int)((double)static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_ship.m_hullMax
                  * static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_ship.m_hullRatio),
            static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_ship.m_hullMax, source);
    m_editHullHP[side]->SetText(buffer);

    sprintf(buffer, g_strFormatParenIntIntStr_2,
            (int)((double)static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_rig.m_maxRig
                  * static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_rig.m_rigRatio * 100.0),
            (int)((double)static_cast<RANSACK_GAME_SHIP *>(shipPtr)->m_rig.m_maxRig * 100.0), source);
    m_editRigHP[side]->SetText(buffer);

    g_ransackPath->GetKeyInto(g_strShipExchange_48, g_strSHullRepair0, m_hullRepair0Text);
    g_ransackPath->GetKeyInto(g_strShipExchange_49, g_strSHullRepair1, m_hullRepair1Text);
    g_ransackPath->GetKeyInto(g_strShipExchange_50, g_strSRigRepair0, m_rigRepair0Text);
    return (int)g_ransackPath->GetKeyInto(g_strShipExchange_51, g_strSRigRepair1, m_rigRepair1Text);
}

// ---------------------------------------------------------------------------
// 0x10007640 (slot 4)
// ---------------------------------------------------------------------------
int RansackShipExchange::Update()
{
    if (m_refresh)
    {
        RansackBlitImage((int)m_screenSurface, (int)m_backgroundSurface, 0, 0, 0);
        m_ui2d->Reset();
        UpdateShipInfo(g_ownShip, 0);
        UpdateShipInfo(g_targetShip, 1);
        UpdateShipDisplay(g_ownShip);
        m_refresh = 0;
        m_redraw = 1;
    }
    if (m_redraw)
        RansackBlit((int)m_screenSurface, (int)m_offsetX, (int)m_offsetY, 0);
    m_redraw = 0;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x100076D0 (slot 5)
// ---------------------------------------------------------------------------
int RansackShipExchange::MouseMove(int delta)
{
    POINT pt;
    RansackGetCursor(&pt);

    m_buttonSlots[7].m_widget->SetEnabledState(m_editDesc->m_topLine > 0);
    m_buttonSlots[8].m_widget->SetEnabledState(m_editDesc->m_topLine + m_editDesc->m_visibleLines
                                               < m_editDesc->m_lineCount);

    m_ui2d->ProcessEvent(&pt, 275, delta, 0);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x100077A0 (slot 6)
// ---------------------------------------------------------------------------
int RansackShipExchange::Input(int event, int wParam, int lParam)
{
    POINT pt;
    RansackGetCursor(&pt);

    if (event == 256 && wParam == 27)
    {
        m_buttonSlots[0].m_widget->m_dragStep = 1;
        m_buttonSlots[0].m_widget->Update();
    }
    m_ui2d->ProcessEvent(&pt, event, wParam, lParam);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x10007760 (slot 7)
// ---------------------------------------------------------------------------
BOOL RansackShipExchange::OnNotify(void *message)
{
    if (!message)
        return FALSE;
    RANSACK_NOTIFY_EVENT event = *static_cast<const RANSACK_NOTIFY_EVENT *>(message);
    if (event.m_command == 23)
        m_refresh = 1;
    return TRUE;
}

// ---------------------------------------------------------------------------
// 0x10007800: exchange the player's ship and the target ship.
// ---------------------------------------------------------------------------
int RansackShipExchange::SwapShips()
{
    int currentCount = static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_ship.m_crewCur;
    int targetCount = static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_ship.m_crewCur;
    int remainingCurrent = currentCount;
    if (currentCount > static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_ship.m_crewMax)
    {
        remainingCurrent = static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_ship.m_crewMax;
        targetCount += currentCount - remainingCurrent;
    }

    PLAYER_SHIP_BLOCK_7C4 temp7C4 = static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_unk_7C4;
    static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_unk_7C4 = static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_unk_7C4;
    static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_unk_7C4 = temp7C4;

    PLAYER_SHIP temp4D4 = static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_ship;
    static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_ship = static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_ship;
    static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_ship = temp4D4;

    int oldTargetId = static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_profile.m_nodeHandle;
    static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_profile.m_nodeHandle =
        static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_profile.m_nodeHandle;
    static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_profile.m_nodeHandle = oldTargetId;

    RANSACK_GAME_SHIP *targetObject = reinterpret_cast<RANSACK_GAME_SHIP *>(m_host->GetEntity(oldTargetId));
    m_host->GetEntity(static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_profile.m_nodeHandle);

    PLAYER_RIG_DATA temp7EC = static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_rig;
    static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_rig = static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_rig;
    static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_rig = temp7EC;

    int count = 0;
    int *ids = reinterpret_cast<int *>(
        m_host->BuildChainList(static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_profile.m_nodeHandle, &count));
    if (ids && count > 0)
    {
        for (int i = 0; i < count; ++i)
        {
            GAME_ENTITY_VIEW *component = reinterpret_cast<GAME_ENTITY_VIEW *>(m_host->GetEntity(ids[i]));
            if (component)
                component->m_owner = static_cast<RANSACK_GAME_SHIP *>(g_ownShip);
        }
    }

    m_host->Send_Message(0x7EB, m_host->FindEntityByName(g_strNavigator, 0), 0, g_strL, targetObject->m_navHandle);
    m_host->Send_Message(0x7EC, targetObject->m_navHandle, 0, g_strS,
                         (dword)(strlen(static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_ship.m_ammoName) + 1),
                         static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_ship.m_ammoName);

    m_host->Send_Message(0x7EA, m_host->FindEntityByName(g_strCameraFollow, 0), 0, g_strLl_2, 0,
                         static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_profile.m_nodeHandle);

    RANSACK_GAME_SHIP *currentObject = reinterpret_cast<RANSACK_GAME_SHIP *>(
        m_host->GetEntity(static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_profile.m_nodeHandle));
    if (currentObject)
    {
        m_host->Send_Message(0x7EA, m_host->FindEntityByName(g_strCameraFollow_2, 0), 0, g_strLl_3, 1,
                             currentObject->m_cameraHandle);
    }

    static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_ship.m_crewCur = remainingCurrent;
    static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_ship.m_crewCur = targetCount;

    g_ownShipIndex = (dword)RansackFindShipIndex(static_cast<RANSACK_GAME_SHIP *>(g_ownShip));
    g_targetShipIndex = (dword)RansackFindShipIndex(static_cast<RANSACK_GAME_SHIP *>(g_targetShip));

    if (static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_profile.m_nodeHandle >= 0)
    {
        m_host->Send_Message(0x669, static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_profile.m_nodeHandle, 0, 0);
    }
    if (static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_profile.m_nodeHandle >= 0)
    {
        m_host->Send_Message(0x669, static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_profile.m_nodeHandle, 0, 0);
    }

    m_host->Send_Message(0x0E, m_host->FindEntityByName(g_strSquadControl, 0), 0, 0);

    int result = 6 - ((int)g_playerRankNum - 1) / 2;
    if (result < 1)
        result = 1;
    result -= static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_ship.m_shipClass;
    static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_block.m_level = result;
    if (result < 0)
        static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_block.m_level = 0;

    m_refresh = 1;
    return result;
}

// ---------------------------------------------------------------------------
// 0x10007F60: text panel layout/redraw callback.
// ---------------------------------------------------------------------------
int __fastcall RansackShipExchangeEditNotify(RansackTextPanel *edit, RansackShipExchange *self)
{
    self->m_redraw = 1;
    RansackBlitScaled((int)self->m_screenSurface, (int)self->m_backgroundSurface, &edit->m_rect, 0, 0, 0);

    int top = (int)edit->m_rect.top;
    int lineHeight = 0;
    RansackMeasureText(g_ransackFont, edit->m_fontName, edit->m_fontSize, 1, g_strABCD_2, 0, &lineHeight);

    int visibleCount = edit->m_lineCount;
    if (visibleCount > edit->m_visibleLines)
        visibleCount = edit->m_visibleLines;

    int yOffset = (int)((edit->m_rect.bottom - edit->m_rect.top - visibleCount * lineHeight) * 0.5f);
    int result = yOffset;
    char text[256];
    for (int lineIndex = edit->m_topLine; lineIndex < edit->m_topLine + edit->m_visibleLines; ++lineIndex)
    {
        if (lineIndex < edit->m_lineCount)
        {
            TEXT_LINE *line = &edit->m_lines[lineIndex];
            strncpy(text, line->start, line->count);
            text[line->count] = 0;
            int x = (int)((edit->m_rect.left + edit->m_rect.right) * 0.5f);
            int y = top + yOffset + lineHeight * (lineIndex - edit->m_topLine);
            RansackDrawText(g_ransackFont, edit->m_fontName, edit->m_fontSize, (int)self->m_screenSurface, x, y, 1, 1,
                            edit->m_color, g_strFormatStr_12, text);
        }
        result = edit->m_topLine + edit->m_visibleLines;
    }
    return result;
}

// ---------------------------------------------------------------------------
// 0x10007BC0: button widget callback.
// ---------------------------------------------------------------------------
void __fastcall RansackShipExchangeButtonNotify(RansackButton *button, RansackShipExchange *self)
{
    int dragStep = button->m_dragStep;
    BOOL clicked = (button->m_result == 1);
    button->m_dragStep = 0;
    button->m_result = 0;

    RansackBlitImage((int)self->m_screenSurface, self->m_buttonSlots[button->m_id].m_surfaces[button->m_state],
                     button->m_rect.left, button->m_rect.top, 1);

    if (clicked || dragStep)
    {
        switch (button->m_id)
        {
            default:
                break;

            case 7:
                if (dragStep)
                {
                    self->m_editDesc->m_topLine--;
                    self->m_editDesc->Update();
                    self->m_redraw = 1;
                    return;
                }
                break;

            case 8:
                if (dragStep)
                {
                    self->m_editDesc->m_topLine++;
                    self->m_editDesc->Update();
                    self->m_redraw = 1;
                    return;
                }
                break;

            case 4:
                self->UpdateShipDisplay(g_ownShip);
                self->m_redraw = 1;
                return;

            case 5:
                self->UpdateShipDisplay(g_targetShip);
                self->m_redraw = 1;
                return;

            case 3:
            {
                int limit = 6 - ((int)g_playerRankNum - 1) / 2;
                if (limit < 1)
                    limit = 1;
                if (static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_ship.m_shipClass < limit)
                {
                    static_cast<RansackWindow *>(g_dialogWindow)
                        ->OpenDialog((int)self->m_screenSurface, self->m_getShipButtonText, 0, 3,
                                     (int)RansackShipExchangeSwapCallback);
                }
                else
                {
                    self->SwapShips();
                }
                self->m_redraw = 1;
                return;
            }

            case 0:
                if ((int)g_ownShipIndex == -1)
                    self->m_editHelp->SetText(self->m_buttonSlots[0].m_text1);
                else
                    RansackSwitchScreen(15);
                self->m_redraw = 1;
                return;

            case 2:
                RansackSwitchScreen(0);
                self->m_redraw = 1;
                return;

            case 6:
            {
                if (self->m_takePrizeFlag != 0)
                {
                    static_cast<RansackWindow *>(g_dialogWindow)
                        ->OpenDialog((int)self->m_screenSurface, self->m_prizeButtonText, 0, 4, 0);
                    self->m_redraw = 1;
                    return;
                }

                if (self->m_host)
                {
                    int targetId = static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_profile.m_nodeHandle;
                    int count = 0;
                    int *ids = reinterpret_cast<int *>(self->m_host->BuildChainList(targetId, &count));
                    if (ids && count > 0)
                    {
                        for (int i = 0; i < count; ++i)
                        {
                            GAME_ENTITY_VIEW *component =
                                reinterpret_cast<GAME_ENTITY_VIEW *>(self->m_host->GetEntity(ids[i]));
                            if (component)
                                component->m_owner = static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_slots[0];
                        }
                    }

                    RANSACK_GAME_SHIP *prize =
                        static_cast<RANSACK_GAME_SHIP *>(static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_slots[0]);
                    g_clearTargetHullOnExit = 0;
                    prize->m_state = 3;
                    prize->m_ship = static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_ship;
                    prize->m_rig = static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_rig;
                    prize->m_unk_7C4 = static_cast<RANSACK_GAME_SHIP *>(g_targetShip)->m_unk_7C4;

                    self->m_buttonSlots[6].m_widget->SetEnabledState(0);

                    g_targetShip = prize;
                    prize->m_profile.m_nodeHandle = targetId;
                    prize->m_slot = 0;
                    RANSACK_FLEET_OVERLAY *fleet = reinterpret_cast<RANSACK_FLEET_OVERLAY *>(g_ownShip);
                    fleet->RemoveSlot(prize);
                    fleet->AddShip(g_targetShip);

                    if (prize->m_ship.m_crewCur < prize->m_ship.m_minCrew)
                    {
                        int adjusted = prize->m_ship.m_crewCur - prize->m_ship.m_minCrew
                                       + static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_ship.m_crewCur;
                        prize->m_ship.m_crewCur = prize->m_ship.m_minCrew;
                        static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_ship.m_crewCur = adjusted;
                    }

                    prize->m_profile.m_nation = static_cast<RANSACK_GAME_SHIP *>(g_ownShip)->m_profile.m_nation;
                    self->m_host->Send_Message(0x669, prize->m_profile.m_nodeHandle, 0, 0);
                    self->m_host->Send_Message(0x0E, self->m_host->FindEntityByName(g_strSquadControl_2, 0), 0, 0);
                }
                self->m_redraw = 1;
                return;
            }
        }
    }

    self->m_redraw = 1;
}

// ---------------------------------------------------------------------------
// 0x100080B0: message-box confirm callback for TakePrize/ChangeShip.
// ---------------------------------------------------------------------------
void __fastcall RansackShipExchangeSwapCallback(dword, dword button)
{
    switch (button)
    {
        case 1:
            static_cast<RansackShipExchange *>(g_shipExchangeWindow)->SwapShips();
            break;
    }
}
