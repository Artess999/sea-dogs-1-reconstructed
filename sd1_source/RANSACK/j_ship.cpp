#include "RANSACK.h"
#include "RANSACK_win.h"
#include "RANSACK_uifw.h"
#include "RANSACK_2d.h"
#include "RANSACK_widget.h"
#include "RANSACK_path.h"
#include "RANSACK_idf.h"
#include "RANSACK_data.h"
#include "RANSACK_ship.h"

// Layout helpers living in b_layout.cpp (reference 0x10002980, 0x10002A80).
// They are not declared in a shared header yet.
extern int __fastcall RansackSyncLayoutRect(const char * app, const char * key,
                                            int surface);
extern int __fastcall RansackLoadLayoutRect(const char * app, const char * key,
                                            int id, int dx, int dy, int image,
                                            RECT * out);

// Reference 0x10002B70: request a window switch (defined in i_entity.cpp).
int __fastcall RansackSwitchScreen(int index);

// ---------------------------------------------------------------------------
// RansackShipExchange construction / destruction.
// ---------------------------------------------------------------------------

// 0x100064C0
RansackShipExchange::RansackShipExchange()
{
    m_014 = 1;
    m_010 = 0;
    m_004 = (dword)-1;
    m_008 = (dword)-1;
    m_038 = 1;
    m_040 = 0;
    m_054 = 0;
    m_058 = 0;
    m_05C = 0;
    m_03C = 1;
    m_2d = 0;
}

// 0x10006500
RansackShipExchange::~RansackShipExchange()
{
    Ransack2D * d = m_2d;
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

    m_2d = new Ransack2D(dword_1001C038, 0);
    m_host = reinterpret_cast<RANSACK_SHIP_HOST *>(
        RansackEventOf(dword_1001C03C)(dword_1001C03C, 3018, 5, 0, 0));

    m_004 = RansackLoadImage(lpFileName->GetKey(aShipexchange, aBackground_0),
                             ReturnedString);
    m_018 = 0;
    m_01C = 0;
    m_2d->SetViewport(0, 0);

    m_screenRect.left = (LONG)dword_1001A828;
    m_screenRect.top = (LONG)dword_1001A82C;
    m_screenRect.right = (LONG)dword_1001A830;
    m_screenRect.bottom = (LONG)dword_1001A834;
    m_008 = (dword)RansackCreateSurface(&m_screenRect);
    int secondSurface = RansackCreateSurface(&m_screenRect);
    RansackBlitRect(secondSurface, (int)m_004,
                    (RECT *)&dword_1001A828, 0);
    m_004 = (dword)secondSurface;

    m_editHelp = (RansackTextPanel *)RansackCreateText(
        aCommon, aEdithelp, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);

    RansackCreateButton(aTransfer, aLbExit, (int)m_004, 0, 0, 15,
                        (int)RansackShipExchangeButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_buttonSlots[0]), m_2d);
    RansackCreateButton(aTransfer_0, aLbGoods, (int)m_004, 2, 0, 15,
                        (int)RansackShipExchangeButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_buttonSlots[2]), m_2d);
    RansackCreateButton(aShipexchange_0, aLbChangeship, (int)m_004, 3, 0, 15,
                        (int)RansackShipExchangeButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_buttonSlots[3]), m_2d);

    RansackParseFormat(aShipexchange_1, aTitle0, (int)m_004,
                       reinterpret_cast<char *>(&m_titleDescs[0]));
    RansackSyncLayoutRect(aCommon_0, aVignetteMain, (int)m_004);
    RansackSyncLayoutRect(aShipexchange_2, aVignette0, (int)m_004);
    RansackSyncLayoutRect(aShipexchange_3, aVignette1, (int)m_004);
    RansackSyncLayoutRect(aCommon_1, aVignetteDesc, (int)m_004);

    for (int i = 1; i < 64; ++i)
    {
        sprintf(buffer, aTitleD, i);
        if (!RansackParseFormat(aShipexchange_4, buffer, (int)m_004,
                                reinterpret_cast<char *>(&m_titleDescs[i])))
            break;
    }

    RansackCreateButton(aShipexchange_5, aLbCurrentship, (int)m_004, 4, 0, 15,
                        (int)RansackShipExchangeButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_buttonSlots[4]), m_2d);
    RansackCreateButton(aShipexchange_6, aLbTargetship, (int)m_004, 5, 0, 15,
                        (int)RansackShipExchangeButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_buttonSlots[5]), m_2d);
    RansackCreateButton(aShipexchange_7, aLbTakeprize, (int)m_004, 6, 0, 15,
                        (int)RansackShipExchangeButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_buttonSlots[6]), m_2d);
    RansackCreateButton(aShipexchange_8, aLbDescup, (int)m_004, 7, 0, 31,
                        (int)RansackShipExchangeButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_buttonSlots[7]), m_2d);
    RansackCreateButton(aShipexchange_9, aLbDescdown, (int)m_004, 8, 0, 31,
                        (int)RansackShipExchangeButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_buttonSlots[8]), m_2d);

    m_editCenterSType = (RansackTextPanel *)RansackCreateText(
        aShipexchange_10, aEditcenterstyp, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editCenterSName = (RansackTextPanel *)RansackCreateText(
        aShipexchange_11, aEditcentersnam, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);

    RansackLoadLayoutRect(aShipexchange_12, aRamka, -1, 0, 0, (int)m_004, 0);

    m_editChar = (RansackTextPanel *)RansackCreateText(
        aShipexchange_13, aEditchar, (int)m_004, 0, 0, (int)this, m_2d);
    m_editDesc = (RansackTextPanel *)RansackCreateText(
        aShipexchange_14, aEditdesc, (int)m_004, 0,
        (int)RansackDrawTextBlock, (int)this, m_2d);
    m_editDesc->SetInputEnabled(0);

    for (int s = 0; s < 32; ++s)
    {
        sprintf(buffer, aSShipD, s);
        RansackParseFormatEx(aShipexchange_15, buffer, (int)m_004, format,
                             0, 0, 1, 1);
    }

    lpFileName->GetIntList(aShipexchange_16, aSRect, (int *)&m_shipRect, 0);
    RansackScaleRect(&m_shipRect);

    RansackParseFormatEx(aShipexchange_17, aSType, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[20]), 0, 0, 1, 0);
    RansackParseFormatEx(aShipexchange_18, aSClass, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[0]), 0, 0, 1, 0);
    RansackParseFormatEx(aShipexchange_19, aSHitpoints, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[1]), 0, 0, 1, 0);
    RansackParseFormatEx(aShipexchange_20, aSSpeedrate, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[2]), 0, 0, 1, 0);
    RansackParseFormatEx(aShipexchange_21, aSTurnrate, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[3]), 0, 0, 1, 0);
    RansackParseFormatEx(aShipexchange_22, aSMaxcrew, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[4]), 0, 0, 1, 0);
    RansackParseFormatEx(aShipexchange_23, aSMincrew, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[5]), 0, 0, 1, 0);
    RansackParseFormatEx(aShipexchange_24, aSCapacity, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[6]), 0, 0, 1, 0);
    RansackParseFormatEx(aShipexchange_25, aSGunports, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[19]), 0, 0, 1, 0);
    RansackParseFormatEx(aShipexchange_26, aSWeight, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[15]), 0, 0, 1, 0);
    RansackParseFormatEx(aShipexchange_27, aSHull, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[12]), 0, 0, 1, 0);
    RansackParseFormatEx(aShipexchange_28, aSRig, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[13]), 0, 0, 1, 0);
    RansackParseFormatEx(aShipexchange_29, aSShiptypename, (int)m_004,
                         reinterpret_cast<char *>(&m_statTexts[14]), 0, 0, 1, 0);

    m_shipCountPlus3 = dword_1001A894->m_shipCount + 3;
    lpFileName->ReadKey(aShipexchange_30, aTGold, m_goldText);

    RansackWorld * world = dword_1001A894;
    const char * language =
        ((const RANSACK_GAME_INFO *)dword_1001BE74)->m_name;
    for (int ship = 0; ship < world->m_shipCount; ++ship)
    {
        sprintf(buffer, aResourceTextsS, language,
                world->m_ships[ship].filename);
        RansackReadFile(buffer, m_shipNames[ship], 0x40);
    }
    for (int shipDesc = 0; shipDesc < world->m_shipCount; ++shipDesc)
    {
        sprintf(buffer, aResourceTextsS_0, language,
                world->m_ships[shipDesc].filename);
        RansackReadFile(buffer, m_shipDescriptions[shipDesc], 0x200);
    }

    m_editHullPercent[0] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_31, aEdithullpercen, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editRigPercent[0] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_32, aEditrigpercent, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editHullHP[0] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_33, aEdithullhp, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editRigHP[0] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_34, aEditrighp, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editHullRepair[0] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_35, aEdithullrepair, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editRigRepair[0] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_36, aEditrigrepair, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editHullUpgrade[0] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_37, aEdithullupgrad, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editHullPercent[1] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_38, aEdithullpercen_0, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editRigPercent[1] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_39, aEditrigpercent_0, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editHullHP[1] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_40, aEdithullhp1, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editRigHP[1] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_41, aEditrighp1, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editHullRepair[1] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_42, aEdithullrepair_0, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editRigRepair[1] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_43, aEditrigrepair1, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);
    m_editHullUpgrade[1] = (RansackTextPanel *)RansackCreateText(
        aShipexchange_44, aEdithullupgrad_0, (int)m_004, 0,
        (int)RansackShipExchangeEditNotify, (int)this, m_2d);

    strcpy(m_changeButtonText, aRansackchangeb);
    lpFileName->ResolveTemplate(m_changeButtonText);
    strcpy(m_actionFormat, aRanshipBuybutc);
    lpFileName->ResolveTemplate(m_actionFormat);
    lpFileName->ResolveKey(m_getShipButtonText, aRansackGetship);
    strcpy(m_prizeButtonText, aRanshipPrizebu);
    lpFileName->ResolveTemplate(m_prizeButtonText);

    lpFileName->GetRectKey(aShipexchange_45, aShipspriteRect,
                           (int *)&m_shipSpriteRect,
                           flt_1001BCAC, flt_1001BCF0);
    dword_10018CCC = 1;
    return (int)m_shipSpriteRect.bottom;
}

// ---------------------------------------------------------------------------
// 0x10006EF0: refresh the selected ship's image and text panels.
// ---------------------------------------------------------------------------
void RansackShipExchange::UpdateShipDisplay(void * shipPtr)
{
    if (!shipPtr)
        return;
    RANSACK_GAME_SHIP * ship = static_cast<RANSACK_GAME_SHIP *>(shipPtr);
    char buffer[256];

    sprintf(buffer, aGoodsShipsSLgT, ship->m_stats.m_filename);
    int image = RansackCreateImage(buffer, unk_1001C08C);
    RansackBlitRect((int)m_008, image, &m_shipSpriteRect, 0);
    dword_1001C040->v08((dword)image);

    m_editCenterSName->SetText(ship->m_stats.m_typeName);

    int index = dword_1001A894->FindShip(ship->m_stats.m_filename);
    char * name = (index < 0) ? unk_1001C090 : m_shipNames[index];
    m_editCenterSType->SetText(name);

    int shipIndex = RansackFindShipIndex(ship);
    m_editDesc->SetText(m_shipDescriptions[shipIndex]);
}

// ---------------------------------------------------------------------------
// 0x10006FE0 (slot 1)
// ---------------------------------------------------------------------------
int RansackShipExchange::Show()
{
    if (!m_010)
    {
        Create();
        m_010 = 1;
    }

    UpdateShipDisplay(dword_1001C064);

    m_prevPos = m_curPos;

    RansackBlitImage((int)m_008, (int)m_004, 0, 0, 0);
    m_2d->SetModal(0);
    m_2d->Reset();

    m_takePrizeFlag = 0;
    RANSACK_GAME_SHIP * current =
        static_cast<RANSACK_GAME_SHIP *>(dword_1001C064);
    RANSACK_GAME_SHIP * target =
        static_cast<RANSACK_GAME_SHIP *>(dword_1001C068);

    BOOL enablePrize = (current->m_prizeShip != 0);
    if (current->m_stats.m_528 + target->m_stats.m_52C >
        current->m_stats.m_52C + target->m_stats.m_528)
    {
        m_takePrizeFlag = 1;
    }

    int lines = 6 - ((int)dword_10018240 - 1) / 2;
    if (lines < 1)
        lines = 1;
    char buffer[256];
    sprintf(buffer, m_actionFormat, lines);
    m_editHelp->SetText(buffer);

    int result = m_buttonSlots[6].m_widget->SetEnabledState(enablePrize);
    m_03C = 1;
    return result;
}

// ---------------------------------------------------------------------------
// 0x10007100: fill the two ships' stat fields and editing labels.
// ---------------------------------------------------------------------------
int RansackShipExchange::UpdateShipInfo(void * shipPtr, int side)
{
    int shipIndex = RansackFindShipIndex(shipPtr);
    if (shipIndex < 0)
        return shipIndex;

    RANSACK_GAME_SHIP * ship = static_cast<RANSACK_GAME_SHIP *>(shipPtr);
    RANSACK_SHIP_RECORD * record = &dword_1001A894->m_ships[shipIndex];
    int xOffset = (int)(flt_1001BCAC * 520.0 * (double)side);
    char buffer[256];
    char source[256];

    RansackDrawText(ArgList, m_editChar->m_fontName,
                    m_editChar->m_fontSize - 2, (int)m_008,
                    xOffset + m_statTexts[20].m_x, m_statTexts[20].m_y,
                    (int)m_statTexts[20].m_flags, 1,
                    m_statTexts[20].m_color, aS_14,
                    m_shipNames[shipIndex]);

    RansackDrawText(ArgList, m_editChar->m_fontName,
                    m_editChar->m_fontSize, (int)m_008,
                    xOffset + m_statTexts[0].m_x, m_statTexts[0].m_y,
                    (int)m_statTexts[0].m_flags, 1,
                    m_statTexts[0].m_color, aD_60, record->shipClass);

    RansackDrawText(ArgList, m_editChar->m_fontName,
                    m_editChar->m_fontSize, (int)m_008,
                    xOffset + m_statTexts[1].m_x, m_statTexts[1].m_y,
                    (int)m_statTexts[1].m_flags, 1,
                    m_statTexts[1].m_color, aD_61,
                    ship->m_stats.m_hitPoints);

    RansackDrawText(ArgList, m_editChar->m_fontName,
                    m_editChar->m_fontSize, (int)m_008,
                    xOffset + m_statTexts[2].m_x, m_statTexts[2].m_y,
                    (int)m_statTexts[2].m_flags, 1,
                    m_statTexts[2].m_color, a1f, record->speedRate);

    RansackDrawText(ArgList, m_editChar->m_fontName,
                    m_editChar->m_fontSize, (int)m_008,
                    xOffset + m_statTexts[3].m_x, m_statTexts[3].m_y,
                    (int)m_statTexts[3].m_flags, 1,
                    m_statTexts[3].m_color, a1f_0, record->turnRate);

    RansackDrawText(ArgList, m_editChar->m_fontName,
                    m_editChar->m_fontSize, (int)m_008,
                    xOffset + m_statTexts[4].m_x, m_statTexts[4].m_y,
                    (int)m_statTexts[4].m_flags, 1,
                    m_statTexts[4].m_color, aD_62, record->maxCrew);

    RansackDrawText(ArgList, m_editChar->m_fontName,
                    m_editChar->m_fontSize, (int)m_008,
                    xOffset + m_statTexts[5].m_x, m_statTexts[5].m_y,
                    (int)m_statTexts[5].m_flags, 1,
                    m_statTexts[5].m_color, aD_63, record->minCrew);

    RansackDrawText(ArgList, m_editChar->m_fontName,
                    m_editChar->m_fontSize, (int)m_008,
                    xOffset + m_statTexts[6].m_x, m_statTexts[6].m_y,
                    (int)m_statTexts[6].m_flags, 1,
                    m_statTexts[6].m_color, aD_64, record->capacity);

    RansackDrawText(ArgList, m_editChar->m_fontName,
                    m_editChar->m_fontSize, (int)m_008,
                    xOffset + m_statTexts[19].m_x, m_statTexts[19].m_y,
                    (int)m_statTexts[19].m_flags, 1,
                    m_statTexts[19].m_color, aD_65, record->cannonsTotal);

    RansackDrawText(ArgList, m_statTexts[14].m_fontName,
                    m_statTexts[14].m_fontSize, (int)m_008,
                    xOffset + m_statTexts[14].m_x, m_statTexts[14].m_y,
                    (int)m_statTexts[14].m_flags, 1,
                    m_statTexts[14].m_color, aS_15,
                    ship->m_stats.m_typeName);

    strcpy(source, aRanshiphp);
    lpFileName->ResolveTemplate(source);

    ship->m_block7EC.m_rigRatio = (float)(ship->m_block7EC.m_curRig /
        (double)ship->m_block7EC.m_maxRig);

    sprintf(buffer, a0f, ship->m_stats.m_hullRatio * 100.0);
    m_editHullPercent[side]->SetText(buffer);
    sprintf(buffer, a0f_0, ship->m_block7EC.m_rigRatio * 100.0);
    m_editRigPercent[side]->SetText(buffer);

    sprintf(buffer, aDDS,
            (int)((double)ship->m_stats.m_hitPoints *
                  ship->m_stats.m_hullRatio),
            ship->m_stats.m_hitPoints, source);
    m_editHullHP[side]->SetText(buffer);

    sprintf(buffer, aDDS_0,
            (int)((double)ship->m_block7EC.m_maxRig *
                  ship->m_block7EC.m_rigRatio * 100.0),
            (int)((double)ship->m_block7EC.m_maxRig * 100.0),
            source);
    m_editRigHP[side]->SetText(buffer);

    lpFileName->GetKeyInto(aShipexchange_46, aSHullrepair0,
                           m_hullRepair0Text);
    lpFileName->GetKeyInto(aShipexchange_47, aSHullrepair1,
                           m_hullRepair1Text);
    lpFileName->GetKeyInto(aShipexchange_48, aSRigrepair0,
                           m_rigRepair0Text);
    return (int)lpFileName->GetKeyInto(aShipexchange_49, aSRigrepair1,
                                       m_rigRepair1Text);
}

// ---------------------------------------------------------------------------
// 0x10007640 (slot 4)
// ---------------------------------------------------------------------------
int RansackShipExchange::Update()
{
    if (m_03C)
    {
        RansackBlitImage((int)m_008, (int)m_004, 0, 0, 0);
        m_2d->Reset();
        UpdateShipInfo(dword_1001C064, 0);
        UpdateShipInfo(dword_1001C068, 1);
        UpdateShipDisplay(dword_1001C064);
        m_03C = 0;
        m_038 = 1;
    }
    if (m_038)
        RansackBlit((int)m_008, (int)m_018, (int)m_01C, 0);
    m_038 = 0;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x100076D0 (slot 5)
// ---------------------------------------------------------------------------
int RansackShipExchange::MouseMove(int a2)
{
    POINT pt;
    RansackGetCursor(&pt);

    m_buttonSlots[7].m_widget->SetEnabledState(
        m_editDesc->m_topLine > 0);
    m_buttonSlots[8].m_widget->SetEnabledState(
        m_editDesc->m_topLine + m_editDesc->m_visibleLines <
        m_editDesc->m_lineCount);

    m_2d->ProcessEvent(&pt, 275, a2, 0);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x100077A0 (slot 6)
// ---------------------------------------------------------------------------
int RansackShipExchange::Input(int a2, int a3, int a4)
{
    POINT pt;
    RansackGetCursor(&pt);

    if (a2 == 256 && a3 == 27)
    {
        RansackButton * button = m_buttonSlots[0].m_widget;
        button->m_dragStep = 1;
        button->GetCallback();
    }
    m_2d->ProcessEvent(&pt, a2, a3, a4);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x10007760 (slot 7)
// ---------------------------------------------------------------------------
BOOL RansackShipExchange::OnNotify(void * p)
{
    if (!p)
        return FALSE;
    RANSACK_NOTIFY_EVENT event =
        *static_cast<const RANSACK_NOTIFY_EVENT *>(p);
    if (event.m_command == 23)
        m_03C = 1;
    return TRUE;
}

// ---------------------------------------------------------------------------
// 0x10007800: exchange the player's ship and the target ship.
// ---------------------------------------------------------------------------
int RansackShipExchange::SwapShips()
{
    RANSACK_GAME_SHIP * current =
        static_cast<RANSACK_GAME_SHIP *>(dword_1001C064);
    RANSACK_GAME_SHIP * target =
        static_cast<RANSACK_GAME_SHIP *>(dword_1001C068);

    int currentCount = current->m_stats.m_52C;
    int targetCount = target->m_stats.m_52C;
    int remainingCurrent;
    if (currentCount > target->m_stats.m_524)
    {
        remainingCurrent = target->m_stats.m_524;
        targetCount += currentCount - target->m_stats.m_524;
    }
    else
    {
        remainingCurrent = currentCount;
    }

    RANSACK_SHIP_BLOCK_7C4 temp7C4 = current->m_block7C4;
    current->m_block7C4 = target->m_block7C4;
    target->m_block7C4 = temp7C4;

    RANSACK_SHIP_BLOCK_4D4 temp4D4 = current->m_stats;
    current->m_stats = target->m_stats;
    target->m_stats = temp4D4;

    int oldTargetId = target->m_shipId;
    target->m_shipId = current->m_shipId;
    current->m_shipId = oldTargetId;

    RANSACK_SHIP_HOST * host = m_host;
    RANSACK_GAME_SHIP * targetObject =
        static_cast<RANSACK_GAME_SHIP *>(host->GetObject(oldTargetId));
    host->GetObject(target->m_shipId);

    RANSACK_SHIP_BLOCK_7EC temp7EC = current->m_block7EC;
    current->m_block7EC = target->m_block7EC;
    target->m_block7EC = temp7EC;

    int count = 0;
    int * ids = host->GetCompartments(current->m_shipId, &count);
    if (ids && count > 0)
    {
        for (int i = 0; i < count; ++i)
        {
            RANSACK_SHIP_COMPONENT * component =
                static_cast<RANSACK_SHIP_COMPONENT *>(
                    host->GetObject(ids[i]));
            if (component)
                component->m_owner = current;
        }
    }

    host->Event(0x7EB, host->Invoke(aNavigator, 0), 0, asc_10019440,
                targetObject->m_navHandle);
    host->Event(0x7EC, targetObject->m_navHandle, 0, aS_1,
                (dword)(strlen(current->m_stats.m_name) + 1),
                current->m_stats.m_name);

    host->Event(0x7EA, host->Invoke(aCameraFollow, 0), 0, aLl, 0,
                current->m_shipId);

    RANSACK_GAME_SHIP * currentObject =
        static_cast<RANSACK_GAME_SHIP *>(
            host->GetObject(current->m_shipId));
    if (currentObject)
    {
        host->Event(0x7EA, host->Invoke(aCameraFollow_0, 0), 0, aLl_0, 1,
                    currentObject->m_cameraHandle);
    }

    current->m_stats.m_52C = remainingCurrent;
    target->m_stats.m_52C = targetCount;

    dword_10018218 =
        (dword)RansackFindShipIndex(
            static_cast<RANSACK_GAME_SHIP *>(dword_1001C064));
    dword_1001821C =
        (dword)RansackFindShipIndex(
            static_cast<RANSACK_GAME_SHIP *>(dword_1001C068));

    if (current->m_shipId >= 0)
        host->Event(0x669, current->m_shipId, 0, 0);
    if (target->m_shipId >= 0)
        host->Event(0x669, target->m_shipId, 0, 0);

    host->Event(0x0E, host->Invoke(aSquadControl_0, 0), 0, 0);

    int result = 6 - ((int)dword_10018240 - 1) / 2;
    if (result < 1)
        result = 1;
    result -= current->m_stats.m_7C0;
    current->m_860 = result;
    if (result < 0)
        current->m_860 = 0;

    m_03C = 1;
    return result;
}

// ---------------------------------------------------------------------------
// 0x10007F60: text panel layout/redraw callback.
// ---------------------------------------------------------------------------
int __fastcall RansackShipExchangeEditNotify(RansackTextPanel * edit,
                                             RansackShipExchange * self)
{
    self->m_038 = 1;
    RansackBlitScaled((int)self->m_008, (int)self->m_004,
                      &edit->m_rect, 0, 0, 0);

    int top = (int)edit->m_rect.top;
    int lineHeight = 0;
    RansackMeasureText(ArgList, edit->m_fontName, edit->m_fontSize, 1,
                       aAbcd_1, 0, &lineHeight);

    int visibleCount = edit->m_lineCount;
    if (visibleCount > edit->m_visibleLines)
        visibleCount = edit->m_visibleLines;

    int yOffset = (int)((edit->m_rect.bottom - edit->m_rect.top -
                         visibleCount * lineHeight) * 0.5f);
    int result = yOffset;
    char text[256];
    for (int lineIndex = edit->m_topLine;
         lineIndex < edit->m_topLine + edit->m_visibleLines;
         ++lineIndex)
    {
        if (lineIndex < edit->m_lineCount)
        {
            RANSACK_LINE * line = &edit->m_lines[lineIndex];
            strncpy(text, line->start, line->count);
            text[line->count] = 0;
            int x = (int)((edit->m_rect.left + edit->m_rect.right) * 0.5f);
            int y = top + yOffset +
                    lineHeight * (lineIndex - edit->m_topLine);
            RansackDrawText(ArgList, edit->m_fontName, edit->m_fontSize,
                            (int)self->m_008, x, y, 1, 1,
                            edit->m_color, aS_2, text);
        }
        result = edit->m_topLine + edit->m_visibleLines;
    }
    return result;
}

// ---------------------------------------------------------------------------
// 0x10007BC0: button widget callback.
// ---------------------------------------------------------------------------
int __fastcall RansackShipExchangeButtonNotify(RansackButton * button,
                                               RansackShipExchange * self)
{
    BOOL clicked = (button->m_24 == 1);
    int dragStep = button->m_dragStep;
    button->m_dragStep = 0;
    button->m_24 = 0;

    RansackBlitImage((int)self->m_008,
                     self->m_buttonSlots[button->m_1C].m_surfaces[button->m_20],
                     button->m_rect.left, button->m_rect.top, 1);

    if (clicked || dragStep)
    {
        switch (button->m_1C)
        {
        case 0:
            if ((int)dword_10018218 == -1)
                self->m_editHelp->SetText(self->m_buttonSlots[0].m_text1);
            else
                RansackSwitchScreen(15);
            self->m_038 = 1;
            return 0;

        case 2:
            RansackSwitchScreen(0);
            self->m_038 = 1;
            return 0;

        case 3:
        {
            int limit = 6 - ((int)dword_10018240 - 1) / 2;
            if (limit < 1)
                limit = 1;
            if (static_cast<RANSACK_GAME_SHIP *>(
                    dword_1001C068)->m_stats.m_7C0 < limit)
            {
                static_cast<RansackWindow *>(dword_1001C060)->OpenDialog(
                    (int)self->m_008, self->m_getShipButtonText, 0, 3,
                    (int)RansackShipExchangeSwapCallback);
            }
            else
            {
                self->SwapShips();
            }
            self->m_038 = 1;
            return 0;
        }

        case 4:
            self->UpdateShipDisplay(dword_1001C064);
            self->m_038 = 1;
            return 0;

        case 5:
            self->UpdateShipDisplay(dword_1001C068);
            self->m_038 = 1;
            return 0;

        case 6:
        {
            if (self->m_takePrizeFlag != 0)
            {
                static_cast<RansackWindow *>(dword_1001C060)->OpenDialog(
                    (int)self->m_008, self->m_prizeButtonText, 0, 4, 0);
                self->m_038 = 1;
                return 0;
            }

            RANSACK_SHIP_HOST * host = self->m_host;
            if (host)
            {
                int targetId = static_cast<RANSACK_GAME_SHIP *>(
                    dword_1001C068)->m_shipId;
                int count = 0;
                int * ids = host->GetCompartments(targetId, &count);
                if (ids && count > 0)
                {
                    for (int i = 0; i < count; ++i)
                    {
                        RANSACK_SHIP_COMPONENT * component =
                            static_cast<RANSACK_SHIP_COMPONENT *>(
                                host->GetObject(ids[i]));
                        if (component)
                            component->m_owner =
                                static_cast<RANSACK_GAME_SHIP *>(
                                    dword_1001C064)->m_prizeShip;
                    }
                }

                RANSACK_GAME_SHIP * prize =
                    static_cast<RANSACK_GAME_SHIP *>(
                        static_cast<RANSACK_GAME_SHIP *>(
                            dword_1001C064)->m_prizeShip);
                dword_10018CCC = 0;
                prize->m_actionType = 3;
                prize->m_stats =
                    static_cast<RANSACK_GAME_SHIP *>(dword_1001C068)->m_stats;
                prize->m_block7EC =
                    static_cast<RANSACK_GAME_SHIP *>(dword_1001C068)->m_block7EC;
                prize->m_block7C4 =
                    static_cast<RANSACK_GAME_SHIP *>(dword_1001C068)->m_block7C4;

                static_cast<RansackButton *>(
                    self->m_buttonSlots[6].m_widget)->SetEnabledState(0);

                dword_1001C068 = prize;
                prize->m_shipId = targetId;
                prize->m_A3C = 0;
                RANSACK_FLEET_OVERLAY * fleet =
                    reinterpret_cast<RANSACK_FLEET_OVERLAY *>(dword_1001C064);
                fleet->RemoveSlot(prize);
                fleet->AddShip(dword_1001C068);

                if (prize->m_stats.m_52C < prize->m_stats.m_528)
                {
                    int adjusted = prize->m_stats.m_52C -
                                   prize->m_stats.m_528 +
                                   static_cast<RANSACK_GAME_SHIP *>(
                                       dword_1001C064)->m_stats.m_52C;
                    prize->m_stats.m_52C = prize->m_stats.m_528;
                    static_cast<RANSACK_GAME_SHIP *>(
                        dword_1001C064)->m_stats.m_52C = adjusted;
                }

                prize->m_1C8 =
                    static_cast<RANSACK_GAME_SHIP *>(dword_1001C064)->m_1C8;
                host->Event(0x669, prize->m_shipId, 0, 0);
                host->Event(0x0E, host->Invoke(aSquadControl, 0), 0, 0);
            }
            self->m_038 = 1;
            return 0;
        }

        case 7:
            if (dragStep)
            {
                self->m_editDesc->m_topLine--;
                self->m_editDesc->GetCallback();
                self->m_038 = 1;
                return 0;
            }
            break;

        case 8:
            if (dragStep)
            {
                self->m_editDesc->m_topLine++;
                self->m_editDesc->GetCallback();
                self->m_038 = 1;
                return 0;
            }
            break;

        default:
            break;
        }
    }

    self->m_038 = 1;
    return 0;
}

// ---------------------------------------------------------------------------
// 0x100080B0: message-box confirm callback for TakePrize/ChangeShip.
// ---------------------------------------------------------------------------
void __fastcall RansackShipExchangeSwapCallback(dword, dword button)
{
    if (button == 1)
        static_cast<RansackShipExchange *>(dword_1001C05C)->SwapShips();
}
