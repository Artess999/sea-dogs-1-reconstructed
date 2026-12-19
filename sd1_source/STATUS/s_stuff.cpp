#include <windows.h>
#include "ui_types.h"
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "s_stuff.h"

static STUFF_PLAYER_VIEW * PlayerView(STATUS_PLAYER * player)
{
    return (STUFF_PLAYER_VIEW *)player;
}

// ---------------------------------------------------------------------------
// CSStuff (0x13BF8 bytes), vtable 0x1001DEC0.
// ---------------------------------------------------------------------------
// 0x1000BC40
CSStuff::CSStuff()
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

// 0x1000BC80
CSStuff::~CSStuff()
{
    if (m_wrapper)
    {
        m_wrapper->ReleaseWidgets();
        operator delete(m_wrapper);
    }
}

// 0x1000BCB0 (slot 0)
dword CSStuff::Init()
{
    try
    {
        m_wrapper = new STATUS_UI_WRAPPER(g_api, 0);
        const char * background =
            lpFileName->GetString(aSstuff_28, aBackground_3);
        m_surface4 = LoadTextureName(background, ReturnedString);
        unk_18 = 0;
        unk_1C = 0;
        m_wrapper->SetCallback(0, 0);
        m_screenRect = g_screenRect;
        m_surface8 = (int)CreateSurface(&m_screenRect);
        int workSurface = (int)CreateSurface(&m_screenRect);
        BlitImageRect(workSurface, m_surface4, &g_screenRect, 0);
        g_api2d->v08(m_surface4);
        m_surface4 = workSurface;

        STATUS_CreateButton(aSstuff_29, aLbChest_3, m_surface4, 4, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[4], m_wrapper);
        STATUS_CreateButton(aSstuff_30, aLbStuff_3, m_surface4, 1, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[1], m_wrapper);
        STATUS_CreateButton(aSstuff_31, aLbGoods_3, m_surface4, 2, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[2], m_wrapper);
        STATUS_CreateButton(aSstuff_32, aLbShip_3, m_surface4, 3, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[3], m_wrapper);
        STATUS_CreateButton(aSstuff_33, aLbLogbook_3, m_surface4, 5, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[5], m_wrapper);
        STATUS_CreateButton(aSstuff_34, aLbExit_3, m_surface4, 0, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[0], m_wrapper);
        STATUS_CreateButton(aSstuff_35, aLbOfficerfire, -1, 7, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[7], m_wrapper);
        STATUS_CreateButton(aSstuff_36, aLbOfficerup, -1, 15, 0, 31,
                            (int)ButtonCallback, this,
                            &m_buttons[15], m_wrapper);
        STATUS_CreateButton(aSstuff_37, aLbOfficerdown, -1, 16, 0, 31,
                            (int)ButtonCallback, this,
                            &m_buttons[16], m_wrapper);
        STATUS_CreateButton(aSstuff_38, aLbSkillup, -1, 17, 0, 31,
                            (int)ButtonCallback, this,
                            &m_buttons[17], m_wrapper);
        STATUS_CreateButton(aSstuff_39, aLbSkilldown, -1, 18, 0, 31,
                            (int)ButtonCallback, this,
                            &m_buttons[18], m_wrapper);
        ((CButton *)m_buttons[1].m_control)->SetState(0);

        STATUS_CreateText(aSstuff_40, aTitle0_3, m_surface4, &m_titles[0]);

        RECT rc;
        STATUS_GetIniRect(aSstuff_41, aRamkaCaptain, -1, 0, 0,
                          m_surface4, &rc);
        BlitImage(m_surface4, g_field21934, &rc, 0, 0, 0);

        STATUS_CreateLabel(aSstuff_42, aSCrewnum, m_surface8,
                           &m_labelCrewNum, 0, 0, 1, 0);
        lpFileName->GetRectEx(aSstuff_43, aRectCrew, (int *)&rc,
                              g_scaleXBase, g_scaleYBase);
        int crewIcon = LoadCachedImage(aCrewIconTga, ReturnedString);
        BlitImageRect(m_surface4, crewIcon, &rc, 0);

        char buffer[256];
        for (int i = 1; i < 64; ++i)
        {
            sprintf(buffer, aTitleD_3, i);
            if (!STATUS_CreateText(aSstuff_44, buffer, m_surface4,
                                   &m_titles[i]))
                break;
        }

        m_editSkillDesc = STATUS_CreateEdit(
            aSstuff_45, aEditskilldesc, m_surface4, 0,
            (int)STATUS_EditTextCallback, this, m_wrapper);
        m_editOfficerDesc = STATUS_CreateEdit(
            aSstuff_46, aEditofficerdes, m_surface4, 0,
            (int)STATUS_EditTextCallback, this, m_wrapper);
        m_editCrewHireOnTavern = STATUS_CreateEdit(
            aSstuff_47, aEditcrewhireon, m_surface4, 3,
            (int)EditHelpCallback, this, m_wrapper);
        m_editSkillDesc->SetLineHeight(m_editSkillDesc->m_measuredHeight - 2);
        m_editOfficerDesc->SetLineHeight(
            m_editOfficerDesc->m_measuredHeight - 2);

        m_editCrewAvail = STATUS_CreateEdit(
            aSstuff_48, aEditcrewavail, m_surface4, 0,
            (int)CrewEditCallback, this, m_wrapper);
        m_editCrewHFire = STATUS_CreateEdit(
            aSstuff_49, aEditcrewhfire, m_surface4, 0,
            (int)CrewEditCallback, this, m_wrapper);
        m_editCrewPrice = STATUS_CreateEdit(
            aSstuff_50, aEditcrewprice, m_surface4, 0,
            (int)CrewEditCallback, this, m_wrapper);
        m_editHireFire = STATUS_CreateEdit(
            aSstuff_51, aEdithirefire, m_surface4, 0,
            (int)EditHelpCallback, this, m_wrapper);

        STATUS_CreateButton(aSstuff_52, aLbCrewhire, -1, 8, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[8], m_wrapper);
        STATUS_CreateButton(aSstuff_53, aLbCrewfire, -1, 9, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[9], m_wrapper);
        STATUS_CreateButton(aSstuff_54, aLbCrewok, -1, 10, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[10], m_wrapper);
        STATUS_CreateButton(aSstuff_55, aLbCrewcancel, -1, 11, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[11], m_wrapper);
        STATUS_CreateButton(aSstuff_56, aLbCrewleft, -1, 12, 0, 31,
                            (int)ButtonCallback, this,
                            &m_buttons[12], m_wrapper);
        STATUS_CreateButton(aSstuff_57, aLbCrewright, -1, 13, 0, 31,
                            (int)ButtonCallback, this,
                            &m_buttons[13], m_wrapper);

        lpFileName->GetValue(aSstuff_58, aTCrewavailable, m_textCrewAvailable);
        lpFileName->GetValue(aSstuff_59, aTCrewhire, m_textCrewHire);
        lpFileName->GetValue(aSstuff_60, aTCrewfire, m_textCrewFire);
        lpFileName->GetValue(aSstuff_61, aTCrewprice, m_textCrewPrice);

        lpFileName->GetRectEx(aSstuff_62, aOfficersRect,
                              (int *)&m_officerRect,
                              g_scaleXBase, g_scaleYBase);
        STATUS_CreateLabel(aSstuff_63, aSOfficername, m_surface4,
                           &m_labelOfficerName, 0, 0, 1, 0);
        STATUS_CreateLabel(aSstuff_64, aSOfficertype, m_surface4,
                           &m_labelOfficerType, 0, 0, 1, 0);
        STATUS_CreateLabel(aSstuff_65, aSOfficerrank, m_surface4,
                           &m_labelOfficerRank, 0, 0, 1, 0);
        STATUS_CreateLabel(aSstuff_66, aSOfficerranknu, m_surface4,
                           &m_labelOfficerRankNum, 0, 0, 1, 0);
        STATUS_CreateLabel(aSstuff_67, aSOfficersalary, m_surface4,
                           &m_labelOfficerSalary, 0, 0, 1, 0);
        STATUS_CreateLabel(aSstuff_68, aSOfficergold, m_surface4,
                           &m_labelOfficerGold, 0, 0, 1, 0);
        STATUS_CreateLabel(aSstuff_69, aSOfficergoldnu, m_surface4,
                           &m_labelOfficerGoldNum, 0, 0, 1, 0);
        STATUS_CreateLabel(aSstuff_70, aSOfficerskill, m_surface4,
                           &m_labelOfficerSkill, 0, 0, 1, 0);

        memset(m_officerText, 0, sizeof(m_officerText));
        for (int j = 0; j < 6; ++j)
        {
            sprintf(buffer, aGoodsOfficersS, g_data->m_officers[j].m_name);
            m_officerImages[j][1] = LoadCachedImage(
                buffer, g_field25F28);
            sprintf(buffer, aGoodsOfficersS_0, g_data->m_officers[j].m_name);
            m_officerImages[j][0] = LoadCachedImage(
                buffer, g_field25F2C);
            m_officerText[j][0] = 0;
            sprintf(buffer, aResourceTextsS_5,
                    (const char *)(g_localeInfo + 0x74),
                    g_data->m_officers[j].m_name);
            STATUS_LoadTextFromFile(buffer, m_officerText[j], 0x200);
            sprintf(buffer, aResourceTextsS_6,
                    (const char *)(g_localeInfo + 0x74),
                    g_data->m_officers[j].m_name);
            STATUS_LoadTextFromFile(buffer, m_officerName[j], 0x80);
        }

        m_officerFirst = 0;
        lpFileName->GetRect(aSstuff_71, aGerbRect, (int *)&rc);
        STATUS_LABEL_DESC gerbLabel;
        STATUS_CreateLabel(aSstuff_72, aSGerbname, m_surface4,
                           &gerbLabel, 0, 0, 1, 0);

        m_editOfficer = STATUS_CreateEdit(
            aSstuff_73, aEditofficer, m_surface4, 0,
            (int)OfficerEditCallback, this, m_wrapper);

        lpFileName->GetRectEx(aSstuff_74, aSkillsRect,
                              (int *)&m_skillsRect,
                              g_scaleXBase, g_scaleYBase);
        lpFileName->GetPair(aSstuff_75, aSkillDxdy, m_skillDxDy);
        lpFileName->GetPairScaled(aSstuff_76, aSkillStart, m_skillStartPos,
                                  g_scaleXBase);
        lpFileName->GetPairScaled(aSstuff_77, aSkillEstart, m_skillEStartPos,
                                  g_scaleXBase);
        lpFileName->GetPairScaled(aSstuff_78, aSkillBstart, m_skillBStartPos,
                                  g_scaleXBase);

        STATUS_CreateButton(aSstuff_79, aLbSkilladd, -1, 6, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[6], m_wrapper);
        STATUS_CreateButton(aSstuff_80, aLbSkilldel, -1, 14, 0, 15,
                            (int)ButtonCallback, this,
                            &m_buttons[14], m_wrapper);
        lpFileName->GetRectScaled(aSstuff_81, aWhiteRect,
                                  (int *)&m_whiteRect,
                                  g_scaleXBase, g_scaleYBase);
        lpFileName->GetPair(aSstuff_82, aPSkilladd, m_skillAddPos);
        lpFileName->GetPair(aSstuff_83, aPSkilldel, m_skillDelPos);
        m_buttons[14].m_control->SetEnabled(0);

        STATUS_CreateLabel(aSstuff_84, aSSkillname, m_surface4,
                           &m_labelSkillName, 0, 0, 1, 0);
        STATUS_CreateLabel(aSstuff_85, aSSkillpoints, m_surface4,
                           &m_labelSkillPoints, 0, 0, 1, 0);

        char * order = lpFileName->GetString(aSstuff_86, aSkillsOrder);
        m_skillOrderCount = 0;
        while (order && strlen(order))
        {
            order = STATUS_CutToken(order,
                                    m_skillOrder[m_skillOrderCount],
                                    g_comma_230d0);
            g_data->FindSkill(m_skillOrder[m_skillOrderCount]);
            ++m_skillOrderCount;
        }

        m_selectedSkill = 0;
        memset(m_skillText, 0, sizeof(m_skillText));
        for (int k = 0; k < 9; ++k)
        {
            sprintf(buffer, aGoodsSkillsS1T, g_data->m_skills[k].m_name);
            m_skillImages[k][0] = LoadCachedImage(
                buffer, g_field25F30);
            sprintf(buffer, aGoodsSkillsS2T, g_data->m_skills[k].m_name);
            m_skillImages[k][1] = LoadCachedImage(
                buffer, g_field25F34);
            m_skillText[k][0] = 0;
            sprintf(buffer, aResourceTextsS_7,
                    (const char *)(g_localeInfo + 0x74),
                    g_data->m_skills[k].m_name);
            STATUS_LoadTextFromFile(buffer, m_skillText[k], 0x200);
            sprintf(buffer, aResourceTextsS_8,
                    (const char *)(g_localeInfo + 0x74),
                    g_data->m_skills[k].m_name);
            STATUS_LoadTextFromFile(buffer, m_skillName[k], 0x200);
        }

        m_skillFirst = 0;
        char * reputation = lpFileName->GetString(aSstuff_87, aTReputation);
        m_reputationTextCount = 0;
        memset(m_reputationText, 0, sizeof(m_reputationText));
        while (reputation && strlen(reputation))
        {
            reputation = STATUS_CutToken(
                reputation, m_reputationText[m_reputationTextCount],
                g_comma_2316c);
            ++m_reputationTextCount;
        }

        m_crewAmount = 0;
        m_crewMode = 0;
        m_buttons[10].m_control->SetEnabled(0);
        m_buttons[11].m_control->SetEnabled(0);
        m_buttons[12].m_control->SetEnabled(0);
        m_buttons[13].m_control->SetEnabled(0);

        for (int n = 1; n < 8; ++n)
        {
            STATUS_PLAYER * child = g_player->m_children[n];
            if (child)
            {
                child->m_crewCur = child->m_crewMax;
                child->m_crewRatio = 1.0f;
            }
        }
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aCsstuffInit);
        throw;
    }
    catch (...)
    {
        g_log->v01(aCsstuffInit);
        throw;
    }
}

// 0x1000CAB0 (slot 1)
dword CSStuff::Start()
{
    try
    {
        if (!m_initialized)
        {
            Init();
            m_initialized = 1;
        }
        g_field25644 = &g_player->m_monthCount;
        g_field2563C = &g_player->m_crewCur;
        g_field24088 = &g_player->m_items[0];
        g_field25EFC = STATUS_FindShipIndex(g_player);
        m_lastOfficerDesc = -1;
        m_lastSkillDesc = -1;
        m_selectedOfficer = 0;
        ProcessOfficersOrder();

        BOOL enabled = (PlayerView(g_player)->m_mode == 3);
        m_buttons[8].m_control->SetEnabled(enabled);
        m_buttons[9].m_control->SetEnabled(enabled);
        BlitImageAuto(m_surface8, m_surface4, 0, 0, 0);
        m_crewAmount = 0;
        m_editCrewAvail->SetEnabled(enabled);
        m_editCrewHFire->SetEnabled(enabled);
        m_editCrewPrice->SetEnabled(enabled);
        m_editHireFire->SetEnabled(enabled);
        m_editCrewHireOnTavern->SetEnabled(enabled ? 0 : 1);

        char buffer[256];
        sprintf(buffer, aStaffcanhireon);
        lpFileName->ResolveIni(buffer);
        m_editCrewHireOnTavern->SetText(buffer);
        m_wrapper->SetModal(0);
        unk_3C = 1;
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aCsstuffStart);
        throw;
    }
    catch (...)
    {
        g_log->v01(aCsstuffStart);
        throw;
    }
}

// 0x1000CCD0
void CSStuff::DrawSkills()
{
    try
    {
        ((CButton *)m_buttons[18].m_control)->SetState(1);
        ((CButton *)m_buttons[17].m_control)->SetState(m_skillFirst > 0);
        m_buttons[6].m_control->SetEnabled(0);
        m_buttons[14].m_control->SetEnabled(0);

        RECT imageRect;
        g_api2d->v07(m_skillImages[0][0], &imageRect);
        int xOffset = m_skillsRect.right - imageRect.right;
        int yOffset = m_skillsRect.top;

        int row = m_skillFirst;
        int usedHeight = 0;
        m_skillDrawStart = row;
        while (row < m_skillOrderCount)
        {
            int selected = m_selectedSkill;
            int imageIndex = (row != selected) ? 1 : 0;
            BlitImageAuto(m_surface8, m_skillImages[row][imageIndex],
                          xOffset, yOffset, 1);

            STATUS_DrawText(ArgList, m_labelSkillName.m_fontName,
                            m_labelSkillName.m_fontSize, m_surface8,
                            m_labelSkillName.m_x + xOffset,
                            m_labelSkillName.m_y + yOffset,
                            (char)m_labelSkillName.m_flags, 0,
                            m_labelSkillName.m_color,
                            m_labelSkillName.m_text,
                            m_skillName[row]);

            g_player->AdvanceTime(0);

            long ownPoints = 0;
            long otherPoints = 0;
            GetSkills((unsigned)row, &ownPoints, &otherPoints);
            otherPoints -= g_player->m_level;
            if (otherPoints != 0)
            {
                const char * sign = (otherPoints > 0) ? g_plus_231e8
                                                       : g_minus_231ec;
                long absPoints = otherPoints;
                if (absPoints < 0)
                    absPoints = -absPoints;
                STATUS_DrawText(ArgList, m_labelSkillPoints.m_fontName,
                                m_labelSkillPoints.m_fontSize, m_surface8,
                                m_labelSkillPoints.m_x + xOffset,
                                m_labelSkillPoints.m_y + yOffset,
                                (char)m_labelSkillPoints.m_flags, 0,
                                m_labelSkillPoints.m_color, aDSD,
                                (int)ownPoints, sign, (int)absPoints);
            }
            else
            {
                STATUS_DrawText(ArgList, m_labelSkillPoints.m_fontName,
                                m_labelSkillPoints.m_fontSize, m_surface8,
                                m_labelSkillPoints.m_x + xOffset,
                                m_labelSkillPoints.m_y + yOffset,
                                (char)m_labelSkillPoints.m_flags, 0,
                                m_labelSkillPoints.m_color, aD_65,
                                (int)ownPoints);
            }

            if (row == m_selectedSkill)
            {
                m_buttons[6].m_control->OffsetRect(
                    m_skillAddPos[0] + xOffset, m_skillAddPos[1] + yOffset);
                m_buttons[14].m_control->OffsetRect(
                    m_skillDelPos[0] + xOffset, m_skillDelPos[1] + yOffset);
                m_buttons[6].m_control->Update();
                m_buttons[6].m_control->SetEnabled(1);
                if (m_lastSkillDesc != m_selectedSkill)
                {
                    m_lastSkillDesc = m_selectedSkill;
                    m_editSkillDesc->SetText(m_skillText[m_selectedSkill]);
                }
            }

            m_skillRowRects[row] = m_skillsRect;
            m_skillRowRects[row].top = yOffset;
            m_skillRowRects[row].bottom = yOffset + m_skillDxDy[1];

            int step = m_skillDxDy[1];
            int nextUsed = usedHeight + step;
            yOffset += step;
            int height = m_skillsRect.bottom - m_skillsRect.top;
            int span = step + nextUsed;
            usedHeight = nextUsed;
            if (span >= height)
            {
                m_skillDrawEnd = row + 1;
                if (row == m_skillOrderCount - 1)
                    ((CButton *)m_buttons[18].m_control)->SetState(0);
                break;
            }
            ++row;
        }
        unk_38 = 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aCsstuffDrawski);
        throw;
    }
    catch (...)
    {
        g_log->v01(aCsstuffDrawski);
        throw;
    }
}

// 0x1000D180
void CSStuff::DrawOfficers()
{
    lpFileName->GetRectScaled(aSstuff_97, aOfficerRect,
                              (int *)&m_editOfficer->m_rect,
                              g_scaleXBase, g_scaleYBase);
    int rowHeight = 0;
    sscanf(lpFileName->GetString(aSstuff_98, aDyOfficer), aD_66, &rowHeight);
    BlitRect(m_surface8, m_surface4, &m_officerRect, 0, 0, 0);
    int rowHeightScaled = (int)((double)rowHeight * g_scaleXBase);
    int left = m_officerRect.left;
    int currentY = m_officerRect.top;
    ((CButton *)m_buttons[16].m_control)->SetState(1);
    int totalHeight = 0;
    ((CButton *)m_buttons[15].m_control)->SetState(m_officerFirst > 0);
    m_officerDrawStart = m_officerFirst;
    int start = m_officerFirst;
    char buffer[256];
    if (start < 6)
    {
        int slot;
        STATUS_PLAYER * officer;
        int blockHeight;
        RECT rowRect;
        int skillLineHeight;
        int skillIndex;
        int * statPtr;
        char * skillName;
        do
        {
            slot = m_officerOrder[start];
            officer = g_player->m_slots[slot];
            blockHeight = 0;
            STATUS_GetIniRect(aSstuff_99, aRamkaOfficer, -1, 0,
                              (start - m_officerFirst) * rowHeight,
                              m_surface8, &rowRect);

            int imageIndex = (start == m_selectedOfficer) ? 0 : 1;
            BlitImageAuto(m_surface8, m_officerImages[slot][imageIndex],
                          left, currentY, 1);

            STATUS_DrawText(ArgList, m_labelOfficerType.m_fontName,
                            m_labelOfficerType.m_fontSize, m_surface8,
                            left + m_labelOfficerType.m_x,
                            currentY + m_labelOfficerType.m_y,
                            (char)m_labelOfficerType.m_flags, 0,
                            m_labelOfficerType.m_color,
                            m_labelOfficerType.m_text,
                            m_officerName[slot]);

            if (officer)
            {
                STATUS_DrawText(ArgList, m_labelOfficerName.m_fontName,
                                m_labelOfficerName.m_fontSize, m_surface8,
                                left + m_labelOfficerName.m_x,
                                currentY + m_labelOfficerName.m_y,
                                (char)m_labelOfficerName.m_flags, 0,
                                m_labelOfficerName.m_color,
                                m_labelOfficerName.m_text,
                                PlayerView(officer)->m_field178);
                STATUS_DrawText(ArgList, m_labelOfficerSalary.m_fontName,
                                m_labelOfficerSalary.m_fontSize, m_surface8,
                                left + m_labelOfficerSalary.m_x,
                                currentY + m_labelOfficerSalary.m_y,
                                (char)m_labelOfficerSalary.m_flags, 0,
                                m_labelOfficerSalary.m_color,
                                m_labelOfficerSalary.m_text);
                STATUS_DrawText(ArgList, m_labelOfficerRank.m_fontName,
                                m_labelOfficerRank.m_fontSize, m_surface8,
                                left + m_labelOfficerRank.m_x,
                                currentY + m_labelOfficerRank.m_y,
                                (char)m_labelOfficerRank.m_flags, 0,
                                m_labelOfficerRank.m_color,
                                m_labelOfficerRank.m_text);
                STATUS_DrawText(ArgList, m_labelOfficerGold.m_fontName,
                                m_labelOfficerGold.m_fontSize, m_surface8,
                                left + m_labelOfficerGold.m_x,
                                currentY + m_labelOfficerGold.m_y,
                                (char)m_labelOfficerGold.m_flags, 0,
                                m_labelOfficerGold.m_color,
                                m_labelOfficerGold.m_text);
                STATUS_DrawText(ArgList, m_labelOfficerGoldNum.m_fontName,
                                m_labelOfficerGoldNum.m_fontSize, m_surface8,
                                left + m_labelOfficerGoldNum.m_x,
                                currentY + m_labelOfficerGoldNum.m_y,
                                (char)m_labelOfficerGoldNum.m_flags, 0,
                                m_labelOfficerGoldNum.m_color, aD_67,
                                PlayerView(officer)->m_gold);
                STATUS_DrawText(ArgList, m_labelOfficerRankNum.m_fontName,
                                m_labelOfficerRankNum.m_fontSize, m_surface8,
                                left + m_labelOfficerRankNum.m_x,
                                currentY + m_labelOfficerRankNum.m_y,
                                (char)m_labelOfficerRankNum.m_flags, 0,
                                m_labelOfficerRankNum.m_color, aD_68,
                                PlayerView(officer)->m_rankNum);
            }

            m_officerRowRects[start] = m_officerRect;
            m_officerRowRects[start].top = currentY;
            m_officerRowRects[start].bottom = currentY + rowHeight;

            if (officer)
            {
                skillLineHeight = 0;
                ArgList->Measure(m_labelOfficerSkill.m_fontName,
                                 m_labelOfficerSkill.m_fontSize, 0, aAaa,
                                 0, &skillLineHeight);
                statPtr = &officer->m_stats[0];
                skillName = &m_skillName[0][0];
                skillIndex = 0;
                do
                {
                    int value = *statPtr;
                    if (value)
                    {
                        const char * sign = g_plus_23250;
                        if (value <= 0)
                            sign = (const char *)&g_field25F38;
                        sprintf(buffer, aSDS, sign, value, skillName);
                        STATUS_DrawText(
                            ArgList, m_labelOfficerSkill.m_fontName,
                            m_labelOfficerSkill.m_fontSize, m_surface8,
                            left, m_officerRowRects[start].bottom,
                            (char)m_labelOfficerSkill.m_flags, 0,
                            m_labelOfficerSkill.m_color, buffer);
                        m_officerRowRects[start].bottom += skillLineHeight;
                        blockHeight += skillLineHeight;
                        if (totalHeight + blockHeight + 2 * rowHeight >
                            m_officerRect.bottom - m_officerRect.top)
                            break;
                    }
                    skillName += 0x200;
                    ++skillIndex;
                    ++statPtr;
                }
                while (skillIndex < 9);
            }

            if (start == m_selectedOfficer &&
                m_lastOfficerDesc != m_selectedOfficer)
            {
                m_lastOfficerDesc = m_selectedOfficer;
                m_editOfficerDesc->SetText(m_officerText[slot]);
            }

            ::OffsetRect(&m_editOfficer->m_rect, 0, rowHeightScaled);

            int addHeight = blockHeight + rowHeight;
            currentY += addHeight;
            totalHeight += addHeight;
            if (totalHeight + rowHeight >=
                m_officerRect.bottom - m_officerRect.top)
            {
                m_officerDrawEnd = start + 1;
                if (start == 5)
                    ((CButton *)m_buttons[16].m_control)->SetState(0);
                break;
            }
            if (start == 5)
            {
                ((CButton *)m_buttons[16].m_control)->SetState(0);
                m_officerDrawEnd = 6;
            }
            ++start;
            if (start >= 6)
                break;
        }
        while (1);
    }

    m_editOfficer->SetText(g_field25F3C);
    int mode = PlayerView(g_player)->m_mode;
    BOOL enable = FALSE;
    if (mode == 3 || mode == 2 || mode == 4 || mode == 5 || mode == 6)
    {
        int selected = m_selectedOfficer;
        if (selected >= 0)
        {
            int selSlot = m_officerOrder[selected];
            if (g_player->m_slots[selSlot])
                enable = TRUE;
        }
    }
    ((CButton *)m_buttons[7].m_control)->SetState(enable);
    unk_38 = 1;
}

// 0x1000D7B0 (slot 4)
dword CSStuff::Realize()
{
    try
    {
        m_buttons[12].m_control->Update();
        m_buttons[13].m_control->Update();
        if (unk_3C)
        {
            BlitImageAuto(m_surface8, m_surface4, 0, 0, 0);
            DrawSkills();
            DrawCrew();
            m_wrapper->UpdateAll();

            STATUS_LABEL_DESC label;
            STATUS_CreateLabel(aSstuff_88, aSCaptain, m_surface8,
                               &label, 0, 0, 1, 0);
            STATUS_DrawText(ArgList, label.m_fontName, label.m_fontSize,
                            m_surface8, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color,
                            label.m_text, aJonhGorynuch);

            STATUS_CreateLabel(aSstuff_89, aSRank, m_surface8,
                               &label, 0, 0, 1, 0);
            int rank = 13 - *g_field25644;
            if (rank < 1)
                rank = 1;
            STATUS_DrawText(ArgList, label.m_fontName, label.m_fontSize,
                            m_surface8, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color,
                            label.m_text, rank);

            STATUS_CreateLabel(aSstuff_90, aSMoney, m_surface8,
                               &label, 0, 0, 1, 0);
            STATUS_DrawText(ArgList, label.m_fontName, label.m_fontSize,
                            m_surface8, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color,
                            label.m_text, *g_field24088);

            STATUS_CreateLabel(aSstuff_91, aSFreeskillpoin, m_surface8,
                               &label, 0, 0, 1, 0);
            STATUS_DrawText(ArgList, label.m_fontName, label.m_fontSize,
                            m_surface8, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color,
                            label.m_text,
                            PlayerView(g_player)->m_freeSkillPoints);

            STATUS_CreateLabel(aSstuff_92, aSExperience, m_surface8,
                               &label, 0, 0, 1, 0);
            STATUS_DrawText(ArgList, label.m_fontName, label.m_fontSize,
                            m_surface8, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color,
                            label.m_text, PlayerView(g_player)->m_1D0);

            STATUS_CreateLabel(aSstuff_93, aSNextrank, m_surface8,
                               &label, 0, 0, 1, 0);
            STATUS_DrawText(ArgList, label.m_fontName, label.m_fontSize,
                            m_surface8, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color,
                            label.m_text, PlayerView(g_player)->m_84);

            STATUS_CreateLabel(aSstuff_94, aSCrewnum_0, m_surface8,
                               &label, 0, 0, 1, 0);
            STATUS_DrawText(ArgList, label.m_fontName, label.m_fontSize,
                            m_surface8, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color,
                            label.m_text, *g_field2563C);

            STATUS_CreateLabel(aSstuff_95, aSCrewsalary, m_surface8,
                               &label, 0, 0, 1, 0);
            STATUS_DrawText(ArgList, label.m_fontName, label.m_fontSize,
                            m_surface8, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color,
                            label.m_text, 5 * *g_field2563C);

            int repScore = PlayerView(g_player)->m_reputationScore;
            int repIndex;
            if (repScore >= 0)
                repIndex = (repScore + 5) / 10;
            else
                repIndex = (repScore - 5) / 10;
            if (repIndex < -3)
                repIndex = -3;
            else if (repIndex > 3)
                repIndex = 3;

            STATUS_CreateLabel(aSstuff_96, aSReputation, m_surface8,
                               &label, 0, 0, 1, 0);
            STATUS_DrawText(ArgList, label.m_fontName, label.m_fontSize,
                            m_surface8, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color,
                            label.m_text, m_reputationText[repIndex + 3]);

            DrawOfficers();
            unk_3C = 0;
            unk_38 = 1;
        }
        if (unk_38)
        {
            m_buttons[4].m_control->Update();
            m_buttons[1].m_control->Update();
            m_buttons[2].m_control->Update();
            m_buttons[3].m_control->Update();
            m_buttons[5].m_control->Update();
            m_buttons[0].m_control->Update();
            DrawImageRect(m_surface8, unk_18, unk_1C, 0);
        }
        unk_38 = 0;
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aCsstuffRealize);
        throw;
    }
    catch (...)
    {
        g_log->v01(aCsstuffRealize);
        throw;
    }
}

// 0x1000DCA0 (slot 5)
dword CSStuff::Execute(dword delta)
{
    try
    {
        POINT pt;
        GetCursorPoint(&pt);
        BOOL enabled = PlayerView(g_player)->m_freeSkillPoints > 0;
        ((CButton *)m_buttons[6].m_control)->SetState(enabled);
        m_wrapper->ProcessMessage(&pt, 0x113, delta, 0);
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aCsstuffExecute);
        throw;
    }
    catch (...)
    {
        g_log->v01(aCsstuffExecute);
        throw;
    }
}

// 0x1000DD70
void CSStuff::FireCurrentOfficer()
{
    try
    {
        int index = m_selectedOfficer;
        if (index >= 0)
        {
            int slot = m_officerOrder[index];
            STATUS_PLAYER * officer = g_player->m_slots[slot];
            char buffer[256];
            sprintf(buffer, aS_9, PlayerView(officer)->m_field198);
            VAPI_EVENT_OF(g_dispatch)(g_dispatch, 0x323, 5, 0, aS_10,
                                      (dword)strlen(buffer) + 1, buffer);
            g_player->FireSlot(officer);
            ProcessOfficersOrder();
            unk_3C = 1;
        }
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aCsstuffFirecur);
        throw;
    }
    catch (...)
    {
        g_log->v01(aCsstuffFirecur);
        throw;
    }
}

// 0x1000DEA0 (slot 6)
dword CSStuff::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        POINT pt;
        GetCursorPoint(&pt);
        m_wrapper->ProcessMessage(&pt, iMsg, wParam, lParam);
        if (iMsg > 0x201)
        {
            if (iMsg == 0x20A)
            {
                int delta = (int)((double)(short)(wParam >> 16) *
                                  g_flt000833);
                int buttonId = -1;
                if (PtInRect(&m_officerRect, pt))
                    buttonId = (delta < 0) + 15;
                if (PtInRect(&m_skillsRect, pt))
                    buttonId = (delta < 0) + 17;
                if (buttonId >= 0)
                {
                    int count = delta < 0 ? -delta : delta;
                    for (int i = 0; i < count; ++i)
                    {
                        CButton * button =
                            (CButton *)m_buttons[buttonId].m_control;
                        button->m_24 = 1;
                        button->m_194 = 1;
                        button->Update();
                    }
                }
            }
        }
        else if (iMsg == 0x201)
        {
            int x = (int)(lParam & 0xFFFF);
            int y = (int)(lParam >> 16);
            for (int j = m_officerDrawStart; j < m_officerDrawEnd; ++j)
            {
                POINT hit;
                hit.x = x;
                hit.y = y;
                if (PtInRect(&m_officerRowRects[j], hit) &&
                    m_selectedOfficer != j)
                {
                    m_selectedOfficer = j;
                    DrawOfficers();
                    break;
                }
            }
            for (int k = m_skillDrawStart; k < m_skillDrawEnd; ++k)
            {
                POINT hit;
                hit.x = x;
                hit.y = y;
                if (PtInRect(&m_skillRowRects[k], hit) &&
                    m_selectedSkill != k)
                {
                    m_selectedSkill = k;
                    DrawSkills();
                    return 1;
                }
            }
        }
        else if (iMsg == 0x100)
        {
            switch (wParam)
            {
            case 27:
                m_buttons[11].m_control->m_24 = 1;
                m_buttons[11].m_control->Update();
                STATUS_SwitchScreen(10);
                break;
            case 46:
                FireCurrentOfficer();
                break;
            case 61:
            case 107:
                AddOneSkillPoint();
                break;
            default:
                break;
            }
        }
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aCsstuffProcess);
        throw;
    }
    catch (...)
    {
        g_log->v01(aCsstuffProcess);
        throw;
    }
}

// 0x1000E170
void CSStuff::DrawCrew()
{
    try
    {
        m_editCrewAvail->SetText(g_field25F40);
        m_editCrewHFire->SetText(g_field25F44);
        m_editCrewPrice->SetText(g_field25F48);
        m_editHireFire->SetText(g_field25F4C);
        if (m_crewMode != 0 && g_stuff_tavern)
        {
            char buffer[256];
            sprintf(buffer, m_textCrewAvailable,
                    g_stuff_tavern->m_crewAvailable);
            m_editCrewAvail->SetText(buffer);

            const char * modeText = (m_crewMode == 8) ? m_textCrewHire
                                                      : m_textCrewFire;
            sprintf(buffer, aS_11, modeText);
            m_editCrewHFire->SetText(buffer);

            m_editHireFire->SetIntText(m_crewAmount);

            int price;
            if (m_crewMode == 8)
            {
                int cost = CalculateVirtualMoney();
                price = *g_field24088 - cost;
            }
            else
                price = 0;
            sprintf(buffer, m_textCrewPrice, price);
            m_editCrewPrice->SetText(buffer);
        }
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aCsstuffDrawcre);
        throw;
    }
    catch (...)
    {
        g_log->v01(aCsstuffDrawcre);
        throw;
    }
}

// 0x1000E320
int CSStuff::CalculateVirtualMoney()
{
    m_crewValue = 0;
    GAME_SHIP * ship = &g_data->m_ships[g_field25EFC];
    if (m_crewMode == 8)
    {
        int currentCrew = *g_field2563C;
        if (m_crewAmount + currentCrew > ship->m_maxcrew)
            m_crewAmount = ship->m_maxcrew - currentCrew;
        if (m_crewAmount < 0)
            m_crewAmount = 0;
        if (m_crewAmount > 0)
            m_crewValue = 5 * m_crewAmount;
    }
    else if (m_crewMode == 9)
    {
        int currentCrew = *g_field2563C;
        if (currentCrew - m_crewAmount < 0)
        {
            int oldValue = m_crewValue;
            m_crewAmount = currentCrew;
            return *g_field24088 - oldValue;
        }
    }
    return *g_field24088 - m_crewValue;
}

// 0x1000E3E0
void __fastcall CSStuff::ButtonCallback(CButton * b, char * Temp)
{
    try
    {
        CSStuff * self = (CSStuff *)Temp;
        int shift = 1;
        int clicked = (b->m_24 == 1);
        int count = b->m_194;
        if (GetAsyncKeyState(VK_SHIFT) < 0)
            shift = 10;
        b->m_194 = 0;
        b->m_24 = 0;
        BlitImageAuto(self->m_surface8,
                      self->m_buttons[b->m_1C].m_surfaces[b->m_20],
                      b->m_rect.left, b->m_rect.top, 1);
        if (clicked || count)
        {
            switch (b->m_1C)
            {
            case 0:
            {
                CButton * cancel =
                    (CButton *)self->m_buttons[11].m_control;
                cancel->m_24 = 1;
                cancel->Update();
                STATUS_SwitchScreen(10);
                break;
            }
            case 2:
                STATUS_SwitchScreen(1);
                break;
            case 3:
                STATUS_SwitchScreen(2);
                break;
            case 4:
                STATUS_SwitchScreen(3);
                break;
            case 5:
                STATUS_SwitchScreen(4);
                break;
            case 6:
                self->AddOneSkillPoint();
                break;
            case 7:
                self->FireCurrentOfficer();
                break;
            case 8:
                self->m_buttons[9].m_control->SetEnabled(0);
                self->m_buttons[8].m_control->SetEnabled(0);
                self->m_buttons[12].m_control->SetEnabled(1);
                self->m_buttons[13].m_control->SetEnabled(1);
                self->m_buttons[10].m_control->SetEnabled(1);
                self->m_buttons[11].m_control->SetEnabled(1);
                self->m_crewMode = 8;
                self->unk_3C = 1;
                break;
            case 9:
                self->m_buttons[8].m_control->SetEnabled(0);
                self->m_buttons[9].m_control->SetEnabled(0);
                self->m_buttons[12].m_control->SetEnabled(1);
                self->m_buttons[13].m_control->SetEnabled(1);
                self->m_buttons[10].m_control->SetEnabled(1);
                self->m_buttons[11].m_control->SetEnabled(1);
                self->m_crewMode = 9;
                self->m_crewAmount = 0;
                self->unk_3C = 1;
                break;
            case 10:
                self->m_buttons[8].m_control->SetEnabled(1);
                self->m_buttons[9].m_control->SetEnabled(1);
                self->m_buttons[12].m_control->SetEnabled(0);
                self->m_buttons[13].m_control->SetEnabled(0);
                self->m_buttons[10].m_control->SetEnabled(0);
                self->m_buttons[11].m_control->SetEnabled(0);
                if (self->m_crewMode == 8)
                {
                    *g_field24088 = self->CalculateVirtualMoney();
                    *g_field2563C += self->m_crewAmount;
                    if (g_stuff_tavern)
                        g_stuff_tavern->m_crewAvailable -=
                            self->m_crewAmount;
                }
                else if (self->m_crewMode == 9)
                {
                    *g_field2563C -= self->m_crewAmount;
                    if (g_stuff_tavern)
                        g_stuff_tavern->m_crewAvailable +=
                            self->m_crewAmount;
                }
                self->unk_3C = 1;
                g_player->m_crewRatio =
                    (float)g_player->m_crewCur / (float)g_player->m_crewMax;
                self->m_crewMode = 0;
                self->m_crewAmount = 0;
                break;
            case 11:
                self->m_buttons[8].m_control->SetEnabled(1);
                self->m_buttons[9].m_control->SetEnabled(1);
                self->m_buttons[12].m_control->SetEnabled(0);
                self->m_buttons[13].m_control->SetEnabled(0);
                self->m_buttons[10].m_control->SetEnabled(0);
                self->m_buttons[11].m_control->SetEnabled(0);
                self->m_crewMode = 0;
                self->unk_3C = 1;
                break;
            case 12:
                self->m_crewAmount -= shift * count;
                if (self->m_crewAmount < 0)
                    self->m_crewAmount = 0;
                self->CalculateVirtualMoney();
                self->DrawCrew();
                break;
            case 13:
                self->m_crewAmount += shift * count;
                while (self->CalculateVirtualMoney() < 0)
                    --self->m_crewAmount;
                if (self->m_crewMode == 8 && g_stuff_tavern)
                {
                    int diff = g_stuff_tavern->m_crewAvailable -
                               self->m_crewAmount;
                    if (diff < 0)
                    {
                        self->m_crewAmount -= -diff;
                        self->CalculateVirtualMoney();
                    }
                }
                self->DrawCrew();
                break;
            case 14:
                self->DelOneSkillPoint();
                break;
            case 15:
                if (count)
                {
                    if (self->m_officerFirst > 0)
                    {
                        --self->m_officerFirst;
                        self->DrawOfficers();
                    }
                }
                break;
            case 16:
                if (count)
                {
                    if (self->m_officerFirst < 5)
                    {
                        ++self->m_officerFirst;
                        self->DrawOfficers();
                    }
                }
                break;
            case 17:
                if (count)
                {
                    if (self->m_skillFirst > 0)
                    {
                        --self->m_skillFirst;
                        self->DrawSkills();
                    }
                }
                break;
            case 18:
                if (count)
                {
                    if (self->m_skillFirst < 8)
                    {
                        ++self->m_skillFirst;
                        self->DrawSkills();
                    }
                }
                break;
            default:
                break;
            }
        }
        self->unk_38 = 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01(aCsstuffButtonc);
        throw;
    }
    catch (...)
    {
        g_log->v01(aCsstuffButtonc);
        throw;
    }
}

// 0x1000E8E0
void __fastcall CSStuff::EditHelpCallback(CEdit * e, char * Temp)
{
    try
    {
        CSStuff * self = (CSStuff *)Temp;
        char destination[1024];
        self->unk_38 = 1;
        BlitRect(self->m_surface8, self->m_surface4, &e->m_rect, 0, 0, 0);
        int top = e->m_rect.top;
        int lines = e->m_lineCount;
        if (lines > e->m_visibleLines)
            lines = e->m_visibleLines;
        int offset = (e->m_rect.bottom - top - lines * e->m_lineHeight) >> 1;
        int lineIndex = e->m_topLine;
        int lineEnd = e->m_topLine + e->m_visibleLines;
        while (lineIndex < lineEnd)
        {
            if (lineIndex < e->m_lineCount)
            {
                TEXT_LINE * line = &e->m_lines[lineIndex];
                strncpy(destination, line->start, line->count);
                destination[line->count] = 0;
                int y = top + offset +
                        e->m_lineHeight * (lineIndex - e->m_topLine);
                int x = (e->m_rect.left + e->m_rect.right) >> 1;
                STATUS_DrawText(ArgList, e->m_fontName, e->m_fontSize,
                                self->m_surface8, x, y, 1, 1, e->m_color,
                                aS_12, destination);
            }
            ++lineIndex;
        }
    }
    catch (int e2)
    {
        g_log->v01(&e2);
        g_log->v01(aCsstuffEdithel);
        throw;
    }
    catch (...)
    {
        g_log->v01(aCsstuffEdithel);
        throw;
    }
}

// 0x1000EA70
void __fastcall CSStuff::CrewEditCallback(CEdit * e, char * Temp)
{
    CSStuff * self = (CSStuff *)Temp;
    char destination[1024];
    self->unk_38 = 1;
    BlitRect(self->m_surface8, self->m_surface4, &e->m_rect, 0, 0, 0);
    int top = e->m_rect.top;
    int lineHeight = 0;
    ArgList->Measure(e->m_fontName, e->m_fontSize, 1, aAbcd_0, 0,
                     &lineHeight);
    int lines = e->m_lineCount;
    if (lines > e->m_visibleLines)
        lines = e->m_visibleLines;
    int offset = (e->m_rect.bottom - lineHeight * lines - top) >> 1;
    int lineIndex = e->m_topLine;
    int lineEnd = e->m_topLine + e->m_visibleLines;
    while (lineIndex < lineEnd)
    {
        if (lineIndex < e->m_lineCount)
        {
            TEXT_LINE * line = &e->m_lines[lineIndex];
            strncpy(destination, line->start, line->count);
            destination[line->count] = 0;
            int y = top + offset +
                    lineHeight * (lineIndex - e->m_topLine);
            STATUS_DrawText(ArgList, e->m_fontName, e->m_fontSize,
                            self->m_surface8, e->m_rect.left, y, 0, 1,
                            e->m_color, aS_15, destination);
        }
        ++lineIndex;
    }
}

// 0x1000EBA0
void __fastcall CSStuff::OfficerEditCallback(CEdit * e, char * Temp)
{
    CSStuff * self = (CSStuff *)Temp;
    char destination[1024];
    self->unk_38 = 1;
    int top = e->m_rect.top;
    int lineHeight = 0;
    ArgList->Measure(e->m_fontName, e->m_fontSize, 1, aAbcd_1, 0,
                     &lineHeight);
    int lines = e->m_lineCount;
    if (lines > e->m_visibleLines)
        lines = e->m_visibleLines;
    int offset = (e->m_rect.bottom - lineHeight * lines - top) >> 1;
    int lineIndex = e->m_topLine;
    int lineEnd = e->m_topLine + e->m_visibleLines;
    while (lineIndex < lineEnd)
    {
        if (lineIndex < e->m_lineCount)
        {
            TEXT_LINE * line = &e->m_lines[lineIndex];
            strncpy(destination, line->start, line->count);
            destination[line->count] = 0;
            int y = top + offset +
                    lineHeight * (lineIndex - e->m_topLine);
            int x = (e->m_rect.left + e->m_rect.right) >> 1;
            STATUS_DrawText(ArgList, e->m_fontName, e->m_fontSize,
                            self->m_surface8, x, y, 1, 1, e->m_color,
                            aS_16, destination);
        }
        ++lineIndex;
    }
}
