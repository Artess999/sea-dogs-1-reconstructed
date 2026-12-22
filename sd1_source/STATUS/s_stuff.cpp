#include <windows.h>
#include "ui_types.h"
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "s_stuff.h"

static STUFF_PLAYER_VIEW *PlayerView(STATUS_PLAYER *player)
{
    return (STUFF_PLAYER_VIEW *)player;
}

// ---------------------------------------------------------------------------
// CSStuff (0x13BF8 bytes), vtable 0x1001DEC0.
// ---------------------------------------------------------------------------
// 0x1000BC40
CSStuff::CSStuff()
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

// 0x1000BC80
CSStuff::~CSStuff()
{
    STATUS_UI_WRAPPER *wrapper = m_wrapper;
    if (wrapper)
    {
        wrapper->ReleaseWidgets();
        operator delete(wrapper);
    }
}

// 0x1000BCB0 (slot 0)
void CSStuff::Init()
{
    int buttonFlags = 15;
    try
    {
        m_wrapper = new STATUS_UI_WRAPPER(g_api, 0);
        const char *background = g_path->GetString(g_strSStuff_28, g_strBackground_3);
        m_backgroundSurface = LoadTextureName(background, g_texturePath);
        m_offsetX = 0;
        m_offsetY = 0;
        m_wrapper->SetMousePosition(0, 0);
        m_screenRect = g_screenRect;
        m_canvasSurface = (int)CreateSurface(&m_screenRect);
        int workSurface = (int)CreateSurface(&m_screenRect);
        BlitImageRect(workSurface, m_backgroundSurface, &g_screenRect, 0);
        g_api2d->ReleaseSprite(m_backgroundSurface);
        m_backgroundSurface = workSurface;

        STATUS_CreateButton(g_strSStuff_29, g_strLbChest_3, m_backgroundSurface, 4, 0, buttonFlags, (int)ButtonCallback,
                            this, &m_buttons[4], m_wrapper);
        STATUS_CreateButton(g_strSStuff_30, g_strLbStuff_3, m_backgroundSurface, 1, 0, buttonFlags, (int)ButtonCallback,
                            this, &m_buttons[1], m_wrapper);
        STATUS_CreateButton(g_strSStuff_31, g_strLbGoods_3, m_backgroundSurface, 2, 0, buttonFlags, (int)ButtonCallback,
                            this, &m_buttons[2], m_wrapper);
        STATUS_CreateButton(g_strSStuff_32, g_strLbShip_3, m_backgroundSurface, 3, 0, buttonFlags, (int)ButtonCallback,
                            this, &m_buttons[3], m_wrapper);
        STATUS_CreateButton(g_strSStuff_33, g_strLbLogBook_3, m_backgroundSurface, 5, 0, buttonFlags,
                            (int)ButtonCallback, this, &m_buttons[5], m_wrapper);
        STATUS_CreateButton(g_strSStuff_34, g_strLbExit_3, m_backgroundSurface, 0, 0, buttonFlags, (int)ButtonCallback,
                            this, &m_buttons[0], m_wrapper);
        STATUS_CreateButton(g_strSStuff_35, g_strLbOfficerFire, -1, 7, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[7], m_wrapper);
        STATUS_CreateButton(g_strSStuff_36, g_strLbOfficerUp, -1, 15, 0, buttonFlags | 0x10, (int)ButtonCallback, this,
                            &m_buttons[15], m_wrapper);
        STATUS_CreateButton(g_strSStuff_37, g_strLbOfficerDown, -1, 16, 0, buttonFlags | 0x10, (int)ButtonCallback,
                            this, &m_buttons[16], m_wrapper);
        STATUS_CreateButton(g_strSStuff_38, g_strLbSkillUp, -1, 17, 0, buttonFlags | 0x10, (int)ButtonCallback, this,
                            &m_buttons[17], m_wrapper);
        STATUS_CreateButton(g_strSStuff_39, g_strLbSkillDown, -1, 18, 0, buttonFlags | 0x10, (int)ButtonCallback, this,
                            &m_buttons[18], m_wrapper);
        ((CButton *)m_buttons[1].m_control)->SetState(0);

        STATUS_CreateText(g_strSStuff_40, g_strTitle0_3, m_backgroundSurface, &m_titles[0]);

        RECT rc;
        STATUS_GetIniRect(g_strSStuff_41, g_strRamkaCaptain, -1, 0, 0, m_backgroundSurface, &rc);
        BlitImage(m_backgroundSurface, g_faceImage, &rc, 0, 0, 0);

        STATUS_CreateLabel(g_strSStuff_42, g_strKeyCrewNum, m_canvasSurface, &m_labelCrewNum, 0, 0, 1, 0);
        g_path->GetRectEx(g_strSStuff_43, g_strRectCrew, (int *)&rc, g_scaleXBase, g_scaleYBase);
        int crewIcon = LoadCachedImage(g_strCrewIconTga, g_texturePath);
        BlitImageRect(m_backgroundSurface, crewIcon, &rc, 0);

        char buffer[256];
        for (int titleIndex = 1; titleIndex < 64; ++titleIndex)
        {
            sprintf(buffer, g_strTitleD_3, titleIndex);
            if (!STATUS_CreateText(g_strSStuff_44, buffer, m_backgroundSurface, &m_titles[titleIndex]))
                break;
        }

        m_editSkillDesc = STATUS_CreateEdit(g_strSStuff_45, g_strEditSkillDesc, m_backgroundSurface, 0,
                                            (int)STATUS_EditTextCallback, this, m_wrapper);
        m_editOfficerDesc = STATUS_CreateEdit(g_strSStuff_46, g_strEditOfficerDesc, m_backgroundSurface, 0,
                                              (int)STATUS_EditTextCallback, this, m_wrapper);
        m_editCrewHireOnTavern = STATUS_CreateEdit(g_strSStuff_47, g_strEditCrewHireOnTavern, m_backgroundSurface, 3,
                                                   (int)EditHelpCallback, this, m_wrapper);
        m_editSkillDesc->SetLineHeight(m_editSkillDesc->m_measuredHeight - 2);
        m_editOfficerDesc->SetLineHeight(m_editOfficerDesc->m_measuredHeight - 2);

        m_editCrewAvail = STATUS_CreateEdit(g_strSStuff_48, g_strEditCrewAvail, m_backgroundSurface, 0,
                                            (int)CrewEditCallback, this, m_wrapper);
        m_editCrewHFire = STATUS_CreateEdit(g_strSStuff_49, g_strEditCrewHFire, m_backgroundSurface, 0,
                                            (int)CrewEditCallback, this, m_wrapper);
        m_editCrewPrice = STATUS_CreateEdit(g_strSStuff_50, g_strEditCrewPrice, m_backgroundSurface, 0,
                                            (int)CrewEditCallback, this, m_wrapper);
        m_editHireFire = STATUS_CreateEdit(g_strSStuff_51, g_strEditHireFire, m_backgroundSurface, 0,
                                           (int)EditHelpCallback, this, m_wrapper);

        STATUS_CreateButton(g_strSStuff_52, g_strLbCrewHire, -1, 8, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[8], m_wrapper);
        STATUS_CreateButton(g_strSStuff_53, g_strLbCrewFire, -1, 9, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[9], m_wrapper);
        STATUS_CreateButton(g_strSStuff_54, g_strLbCrewOk, -1, 10, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[10], m_wrapper);
        STATUS_CreateButton(g_strSStuff_55, g_strLbCrewCancel, -1, 11, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[11], m_wrapper);
        STATUS_CreateButton(g_strSStuff_56, g_strLbCrewLeft, -1, 12, 0, buttonFlags | 0x10, (int)ButtonCallback, this,
                            &m_buttons[12], m_wrapper);
        STATUS_CreateButton(g_strSStuff_57, g_strLbCrewRight, -1, 13, 0, buttonFlags | 0x10, (int)ButtonCallback, this,
                            &m_buttons[13], m_wrapper);

        g_path->GetValue(g_strSStuff_58, g_strTextCrewAvailable, m_textCrewAvailable);
        g_path->GetValue(g_strSStuff_59, g_strTextCrewHire, m_textCrewHire);
        g_path->GetValue(g_strSStuff_60, g_strTextCrewFire, m_textCrewFire);
        g_path->GetValue(g_strSStuff_61, g_strTextCrewPrice, m_textCrewPrice);

        g_path->GetRectEx(g_strSStuff_62, g_strOfficersRect, (int *)&m_officerRect, g_scaleXBase, g_scaleYBase);
        STATUS_CreateLabel(g_strSStuff_63, g_strKeyOfficerName, m_backgroundSurface, &m_labelOfficerName, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSStuff_64, g_strKeyOfficerType, m_backgroundSurface, &m_labelOfficerType, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSStuff_65, g_strKeyOfficerRank, m_backgroundSurface, &m_labelOfficerRank, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSStuff_66, g_strKeyOfficerRankNum, m_backgroundSurface, &m_labelOfficerRankNum, 0, 0, 1,
                           0);
        STATUS_CreateLabel(g_strSStuff_67, g_strKeyOfficerSalary, m_backgroundSurface, &m_labelOfficerSalary, 0, 0, 1,
                           0);
        STATUS_CreateLabel(g_strSStuff_68, g_strKeyOfficerGold, m_backgroundSurface, &m_labelOfficerGold, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSStuff_69, g_strKeyOfficerGoldNum, m_backgroundSurface, &m_labelOfficerGoldNum, 0, 0, 1,
                           0);
        STATUS_CreateLabel(g_strSStuff_70, g_strKeyOfficerSkill, m_backgroundSurface, &m_labelOfficerSkill, 0, 0, 1, 0);

        memset(m_officerText, 0, sizeof(m_officerText));
        for (int officerIndex = 0; officerIndex < 6; ++officerIndex)
        {
            unsigned int index = (unsigned int)officerIndex;
            sprintf(buffer, g_strGoodsOfficersS1Tga, g_data->m_officers[index].m_filename);
            m_officerImages[officerIndex][1] = LoadCachedImage(buffer, g_officerNormalPrefix);
            sprintf(buffer, g_strGoodsOfficersS2Tga, g_data->m_officers[index].m_filename);
            m_officerImages[officerIndex][0] = LoadCachedImage(buffer, g_officerSelectedPrefix);
            m_officerText[officerIndex][0] = 0;
            sprintf(buffer, g_strResourceTextsGoodsOfficersTxt, g_localeInfo->m_language,
                    g_data->m_officers[index].m_filename);
            STATUS_LoadTextFromFile(buffer, m_officerText[officerIndex], 0x200);
            sprintf(buffer, g_strResourceTextsGoodsOfficersNme, g_localeInfo->m_language,
                    g_data->m_officers[index].m_filename);
            STATUS_LoadTextFromFile(buffer, m_officerName[officerIndex], 0x80);
        }

        m_officerFirst = 0;
        g_path->GetRect(g_strSStuff_71, g_strGerbRect, (int *)&rc);
        STATUS_LABEL_DESC gerbLabel;
        STATUS_CreateLabel(g_strSStuff_72, g_strKeyGerbName, m_backgroundSurface, &gerbLabel, 0, 0, 1, 0);

        m_editOfficer = STATUS_CreateEdit(g_strSStuff_73, g_strEditOfficer, m_backgroundSurface, 0,
                                          (int)OfficerEditCallback, this, m_wrapper);

        g_path->GetRectEx(g_strSStuff_74, g_strSkillsRect, (int *)&m_skillsRect, g_scaleXBase, g_scaleYBase);
        g_path->GetPair(g_strSStuff_75, g_strSkillDxdy, m_skillDxDy);
        g_path->GetPairScaled(g_strSStuff_76, g_strSkillStart, m_skillStartPos, g_scaleXBase, g_scaleYBase);
        g_path->GetPairScaled(g_strSStuff_77, g_strSkillEstart, m_skillEStartPos, g_scaleXBase, g_scaleYBase);
        g_path->GetPairScaled(g_strSStuff_78, g_strSkillBstart, m_skillBStartPos, g_scaleXBase, g_scaleYBase);

        STATUS_CreateButton(g_strSStuff_79, g_strLbSkillAdd, -1, 6, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[6], m_wrapper);
        STATUS_CreateButton(g_strSStuff_80, g_strLbSkillDel, -1, 14, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[14], m_wrapper);
        g_path->GetRectScaled(g_strSStuff_81, g_strWhiteRect, (int *)&m_whiteRect, g_scaleXBase, g_scaleYBase);
        g_path->GetPair(g_strSStuff_82, g_strPositionSkillAdd, m_skillAddPos);
        g_path->GetPair(g_strSStuff_83, g_strPositionSkillDel, m_skillDelPos);
        m_buttons[14].m_control->SetEnabled(0);

        STATUS_CreateLabel(g_strSStuff_84, g_strKeySkillName, m_backgroundSurface, &m_labelSkillName, 0, 0, 1, 0);
        STATUS_CreateLabel(g_strSStuff_85, g_strKeySkillPoints, m_backgroundSurface, &m_labelSkillPoints, 0, 0, 1, 0);

        char *order = g_path->GetString(g_strSStuff_86, g_strSkillsOrder);
        m_skillOrderCount = 0;
        while (order && strlen(order))
        {
            order = STATUS_CutToken(order, m_skillOrder[m_skillOrderCount], g_skillOrderDelim);
            g_data->FindSkill(m_skillOrder[m_skillOrderCount]);
            ++m_skillOrderCount;
        }

        m_selectedSkill = 0;
        memset(m_skillText, 0, sizeof(m_skillText));
        for (int skillIndex = 0; skillIndex < 9; ++skillIndex)
        {
            sprintf(buffer, g_strGoodsSkillsS1Tga, g_data->m_skills[skillIndex].m_name);
            m_skillImages[skillIndex][0] = LoadCachedImage(buffer, g_skillSelectedPrefix);
            sprintf(buffer, g_strGoodsSkillsS2Tga, g_data->m_skills[skillIndex].m_name);
            m_skillImages[skillIndex][1] = LoadCachedImage(buffer, g_skillNormalPrefix);
            m_skillText[skillIndex][0] = 0;
            sprintf(buffer, g_strResourceTextsGoodsSkillsTxt, g_localeInfo->m_language,
                    g_data->m_skills[skillIndex].m_name);
            STATUS_LoadTextFromFile(buffer, m_skillText[skillIndex], 0x200);
            sprintf(buffer, g_strResourceTextsGoodsSkillsNme, g_localeInfo->m_language,
                    g_data->m_skills[skillIndex].m_name);
            STATUS_LoadTextFromFile(buffer, m_skillName[skillIndex], 0x200);
        }

        m_skillFirst = 0;
        char *reputation = g_path->GetString(g_strSStuff_87, g_strTextReputation);
        m_reputationTextCount = 0;
        memset(m_reputationText, 0, sizeof(m_reputationText));
        while (reputation && strlen(reputation))
        {
            reputation = STATUS_CutToken(reputation, m_reputationText[m_reputationTextCount], g_reputationDelim);
            ++m_reputationTextCount;
        }

        m_crewAmount = 0;
        m_crewMode = 0;
        m_buttons[10].m_control->SetEnabled(0);
        m_buttons[11].m_control->SetEnabled(0);
        m_buttons[12].m_control->SetEnabled(0);
        m_buttons[13].m_control->SetEnabled(0);

        for (int childIndex = 1; childIndex < 8; ++childIndex)
        {
            if (g_player->m_children[childIndex])
            {
                g_player->m_children[childIndex]->m_crewCur = g_player->m_children[childIndex]->m_crewMax;
                g_player->m_children[childIndex]->m_crewRatio = 1.0f;
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSStuffInit);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSStuffInit);
        throw;
    }
}

// 0x1000CAB0 (slot 1)
void CSStuff::Start()
{
    try
    {
        if (!m_initialized)
        {
            Init();
            m_initialized = 1;
        }
        g_playerRankNumPtr = &g_player->m_rankNum;
        g_playerCrewPtr = &g_player->m_crewCur;
        g_playerGoldPtr = &g_player->m_items[0];
        g_partyShipIndex = STATUS_FindShipIndex(g_player);
        m_lastOfficerDesc = -1;
        m_lastSkillDesc = -1;
        m_selectedOfficer = 0;
        ProcessOfficersOrder();

        BOOL enabled = (PlayerView(g_player)->m_locationType == 3);
        m_buttons[8].m_control->SetEnabled(enabled);
        m_buttons[9].m_control->SetEnabled(enabled);
        BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
        m_crewAmount = 0;
        m_editCrewAvail->SetEnabled(enabled);
        m_editCrewHFire->SetEnabled(enabled);
        m_editCrewPrice->SetEnabled(enabled);
        m_editHireFire->SetEnabled(enabled);
        m_editCrewHireOnTavern->SetEnabled(enabled ? 0 : 1);

        char buffer[256];
        sprintf(buffer, g_strKeyStaffCanHireOnTavern);
        g_path->ResolveIni(buffer);
        m_editCrewHireOnTavern->SetText(buffer);
        m_wrapper->SetModal(0);
        m_rebuild = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSStuffStart);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSStuffStart);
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
        g_api2d->GetSpriteRect(m_skillImages[0][0], &imageRect);
        int xOffset = m_skillsRect.right - imageRect.right;
        int yOffset = m_skillsRect.top;

        int row = m_skillFirst;
        int usedHeight = 0;
        m_skillDrawStart = row;
        while (row < m_skillOrderCount)
        {
            int selected = m_selectedSkill;
            int imageIndex = (row != selected) ? 1 : 0;
            BlitImageAuto(m_canvasSurface, m_skillImages[row][imageIndex], xOffset, yOffset, 1);

            STATUS_DrawText(g_uiFont, m_labelSkillName.m_fontName, m_labelSkillName.m_fontSize, m_canvasSurface,
                            m_labelSkillName.m_x + xOffset, m_labelSkillName.m_y + yOffset,
                            (char)m_labelSkillName.m_flags, 0, m_labelSkillName.m_color, m_labelSkillName.m_text,
                            m_skillName[row]);

            g_player->UpdateExperience(0);

            long ownPoints = 0;
            long otherPoints = 0;
            GetSkills(row, &ownPoints, &otherPoints);
            otherPoints -= g_player->m_level;
            if (otherPoints != 0)
            {
                const char *sign = (otherPoints > 0) ? g_skillPointsPlus : g_skillPointsMinus;
                long absPoints = otherPoints;
                if (absPoints < 0)
                    absPoints = -absPoints;
                STATUS_DrawText(g_uiFont, m_labelSkillPoints.m_fontName, m_labelSkillPoints.m_fontSize, m_canvasSurface,
                                m_labelSkillPoints.m_x + xOffset, m_labelSkillPoints.m_y + yOffset,
                                (char)m_labelSkillPoints.m_flags, 0, m_labelSkillPoints.m_color, g_strFormatIntStrInt,
                                (int)ownPoints, sign, (int)absPoints);
            }
            else
            {
                STATUS_DrawText(g_uiFont, m_labelSkillPoints.m_fontName, m_labelSkillPoints.m_fontSize, m_canvasSurface,
                                m_labelSkillPoints.m_x + xOffset, m_labelSkillPoints.m_y + yOffset,
                                (char)m_labelSkillPoints.m_flags, 0, m_labelSkillPoints.m_color, g_strFormatInt_65,
                                (int)ownPoints);
            }

            if (row == m_selectedSkill)
            {
                m_buttons[6].m_control->OffsetRect(m_skillAddPos[0] + xOffset, m_skillAddPos[1] + yOffset);
                m_buttons[14].m_control->OffsetRect(m_skillDelPos[0] + xOffset, m_skillDelPos[1] + yOffset);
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
        m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSStuffDrawSkills);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSStuffDrawSkills);
        throw;
    }
}

// 0x1000D180
void CSStuff::DrawOfficers()
{
    g_path->GetRectScaled(g_strSStuff_97, g_strOfficerRect, (int *)&m_editOfficer->m_rect, g_scaleXBase, g_scaleYBase);
    int rowHeight = 0;
    sscanf(g_path->GetString(g_strSStuff_98, g_strDyOfficer), g_strFormatInt_66, &rowHeight);
    BlitRect(m_canvasSurface, m_backgroundSurface, &m_officerRect, 0, 0, 0);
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
        STATUS_PLAYER *officer;
        int blockHeight;
        RECT rowRect;
        int skillLineHeight;
        int skillIndex;
        int *statPtr;
        char *skillName;
        do
        {
            slot = m_officerOrder[start];
            officer = g_player->m_slots[slot];
            blockHeight = 0;
            STATUS_GetIniRect(g_strSStuff_99, g_strRamkaOfficer, -1, 0, (start - m_officerFirst) * rowHeight,
                              m_canvasSurface, &rowRect);

            int imageIndex = (start == m_selectedOfficer) ? 0 : 1;
            BlitImageAuto(m_canvasSurface, m_officerImages[slot][imageIndex], left, currentY, 1);

            STATUS_DrawText(g_uiFont, m_labelOfficerType.m_fontName, m_labelOfficerType.m_fontSize, m_canvasSurface,
                            left + m_labelOfficerType.m_x, currentY + m_labelOfficerType.m_y,
                            (char)m_labelOfficerType.m_flags, 0, m_labelOfficerType.m_color, m_labelOfficerType.m_text,
                            m_officerName[slot]);

            if (officer)
            {
                STATUS_DrawText(g_uiFont, m_labelOfficerName.m_fontName, m_labelOfficerName.m_fontSize, m_canvasSurface,
                                left + m_labelOfficerName.m_x, currentY + m_labelOfficerName.m_y,
                                (char)m_labelOfficerName.m_flags, 0, m_labelOfficerName.m_color,
                                m_labelOfficerName.m_text, PlayerView(officer)->m_officerName);
                STATUS_DrawText(g_uiFont, m_labelOfficerSalary.m_fontName, m_labelOfficerSalary.m_fontSize,
                                m_canvasSurface, left + m_labelOfficerSalary.m_x, currentY + m_labelOfficerSalary.m_y,
                                (char)m_labelOfficerSalary.m_flags, 0, m_labelOfficerSalary.m_color,
                                m_labelOfficerSalary.m_text);
                STATUS_DrawText(g_uiFont, m_labelOfficerRank.m_fontName, m_labelOfficerRank.m_fontSize, m_canvasSurface,
                                left + m_labelOfficerRank.m_x, currentY + m_labelOfficerRank.m_y,
                                (char)m_labelOfficerRank.m_flags, 0, m_labelOfficerRank.m_color,
                                m_labelOfficerRank.m_text);
                STATUS_DrawText(g_uiFont, m_labelOfficerGold.m_fontName, m_labelOfficerGold.m_fontSize, m_canvasSurface,
                                left + m_labelOfficerGold.m_x, currentY + m_labelOfficerGold.m_y,
                                (char)m_labelOfficerGold.m_flags, 0, m_labelOfficerGold.m_color,
                                m_labelOfficerGold.m_text);
                STATUS_DrawText(g_uiFont, m_labelOfficerGoldNum.m_fontName, m_labelOfficerGoldNum.m_fontSize,
                                m_canvasSurface, left + m_labelOfficerGoldNum.m_x, currentY + m_labelOfficerGoldNum.m_y,
                                (char)m_labelOfficerGoldNum.m_flags, 0, m_labelOfficerGoldNum.m_color,
                                g_strFormatInt_67, PlayerView(officer)->m_gold);
                STATUS_DrawText(g_uiFont, m_labelOfficerRankNum.m_fontName, m_labelOfficerRankNum.m_fontSize,
                                m_canvasSurface, left + m_labelOfficerRankNum.m_x, currentY + m_labelOfficerRankNum.m_y,
                                (char)m_labelOfficerRankNum.m_flags, 0, m_labelOfficerRankNum.m_color,
                                g_strFormatInt_68, PlayerView(officer)->m_rankNum);
            }

            m_officerRowRects[start] = m_officerRect;
            m_officerRowRects[start].top = currentY;
            m_officerRowRects[start].bottom = currentY + rowHeight;

            if (officer)
            {
                skillLineHeight = 0;
                g_uiFont->Measure(m_labelOfficerSkill.m_fontName, m_labelOfficerSkill.m_fontSize, 0, g_strSampleAaa, 0,
                                  &skillLineHeight);
                statPtr = &officer->m_stats[0];
                skillName = &m_skillName[0][0];
                skillIndex = 0;
                do
                {
                    int value = *statPtr;
                    if (value)
                    {
                        const char *sign = g_officerSkillPlus;
                        if (value <= 0)
                            sign = (const char *)&g_officerSkillEmptySign;
                        sprintf(buffer, g_strFormatStrIntStrLine, sign, value, skillName);
                        STATUS_DrawText(g_uiFont, m_labelOfficerSkill.m_fontName, m_labelOfficerSkill.m_fontSize,
                                        m_canvasSurface, left, m_officerRowRects[start].bottom,
                                        (char)m_labelOfficerSkill.m_flags, 0, m_labelOfficerSkill.m_color, buffer);
                        m_officerRowRects[start].bottom += skillLineHeight;
                        blockHeight += skillLineHeight;
                        if (totalHeight + blockHeight + 2 * rowHeight > m_officerRect.bottom - m_officerRect.top)
                            break;
                    }
                    skillName += 0x200;
                    ++skillIndex;
                    ++statPtr;
                } while (skillIndex < 9);
            }

            if (start == m_selectedOfficer && m_lastOfficerDesc != m_selectedOfficer)
            {
                m_lastOfficerDesc = m_selectedOfficer;
                m_editOfficerDesc->SetText(m_officerText[slot]);
            }

            ::OffsetRect(&m_editOfficer->m_rect, 0, rowHeightScaled);

            int addHeight = blockHeight + rowHeight;
            currentY += addHeight;
            totalHeight += addHeight;
            if (totalHeight + rowHeight >= m_officerRect.bottom - m_officerRect.top)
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
        } while (1);
    }

    m_editOfficer->SetText(g_officerEmptyText);
    int mode = PlayerView(g_player)->m_locationType;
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
    m_redraw = 1;
}

// 0x1000D7B0 (slot 4)
dword CSStuff::Realize()
{
    try
    {
        m_buttons[12].m_control->Update();
        m_buttons[13].m_control->Update();
        if (m_rebuild)
        {
            BlitImageAuto(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
            DrawSkills();
            DrawCrew();
            m_wrapper->UpdateAll();

            STATUS_LABEL_DESC label;
            STATUS_CreateLabel(g_strSStuff_88, g_strKeyCaptain, m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color, label.m_text, g_playerTitle);

            STATUS_CreateLabel(g_strSStuff_89, g_strKeyRank, m_canvasSurface, &label, 0, 0, 1, 0);
            int rank = 13 - *g_playerRankNumPtr;
            if (rank < 1)
                rank = 1;
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color, label.m_text, rank);

            STATUS_CreateLabel(g_strSStuff_90, g_strKeyMoney, m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color, label.m_text, *g_playerGoldPtr);

            STATUS_CreateLabel(g_strSStuff_91, g_strKeyFreeSkillPoints, m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color, label.m_text,
                            PlayerView(g_player)->m_freeSkillPoints);

            STATUS_CreateLabel(g_strSStuff_92, g_strKeyExperience, m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color, label.m_text, PlayerView(g_player)->m_experience);

            STATUS_CreateLabel(g_strSStuff_93, g_strKeyNextRank, m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color, label.m_text, PlayerView(g_player)->m_nextRank);

            STATUS_CreateLabel(g_strSStuff_94, g_strKeyCrewNum_0, m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color, label.m_text, *g_playerCrewPtr);

            STATUS_CreateLabel(g_strSStuff_95, g_strKeyCrewSalary, m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color, label.m_text, 5 * *g_playerCrewPtr);

            int repScore = PlayerView(g_player)->m_reputationScore;
            int repIndex;
            if (repScore < 0)
                repIndex = (repScore - 5) / 10;
            else
                repIndex = (repScore + 5) / 10;
            if (repIndex < -3)
                repIndex = -3;
            else if (repIndex > 3)
                repIndex = 3;

            repIndex += 3;
            STATUS_CreateLabel(g_strSStuff_96, g_strKeyReputation, m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            (char)label.m_flags, 1, label.m_color, label.m_text, m_reputationText[repIndex]);

            DrawOfficers();
            m_rebuild = 0;
            m_redraw = 1;
        }
        if (m_redraw)
        {
            m_buttons[4].m_control->Update();
            m_buttons[1].m_control->Update();
            m_buttons[2].m_control->Update();
            m_buttons[3].m_control->Update();
            m_buttons[5].m_control->Update();
            m_buttons[0].m_control->Update();
            DrawImageRect(m_canvasSurface, m_offsetX, m_offsetY, 0);
        }
        m_redraw = 0;
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSStuffRealize);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSStuffRealize);
        throw;
    }
}

// 0x1000DCA0 (slot 5)
dword CSStuff::Execute(dword DeltaTime)
{
    try
    {
        POINT pt;
        GetCursorPoint(&pt);
        BOOL enabled = PlayerView(g_player)->m_freeSkillPoints > 0;
        ((CButton *)m_buttons[6].m_control)->SetState(enabled);
        m_wrapper->ProcessMessage(&pt, 0x113, DeltaTime, 0);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSStuffExecute);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSStuffExecute);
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
            STATUS_PLAYER *officer = g_player->m_slots[slot];
            char buffer[256];
            sprintf(buffer, g_strFormatStr_9, PlayerView(officer)->m_fireMessage);
            VAPI_SEND_MESSAGE_OF(g_dispatch)(g_dispatch, 0x323, 5, 0, g_strCharS, (dword)strlen(buffer) + 1, buffer);
            g_player->FireSlot(officer);
            ProcessOfficersOrder();
            m_rebuild = 1;
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSStuffFireCurrentOfficer);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSStuffFireCurrentOfficer);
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
                int delta = (int)(ShortToDouble(wParam >> 16) * g_wheelDeltaScale);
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
                        CButton *button = (CButton *)m_buttons[buttonId].m_control;
                        button->m_result = 1;
                        button->m_dragStep = 1;
                        button->Update();
                    }
                }
            }
        }
        else if (iMsg == 0x201)
        {
            int x = (int)(lParam & 0xFFFF);
            int y = (int)(lParam >> 16);
            for (int officerIndex = m_officerDrawStart; officerIndex < m_officerDrawEnd; ++officerIndex)
            {
                POINT hit;
                hit.x = x;
                hit.y = y;
                if (PtInRect(&m_officerRowRects[officerIndex], hit) && m_selectedOfficer != officerIndex)
                {
                    m_selectedOfficer = officerIndex;
                    DrawOfficers();
                    break;
                }
            }
            for (int skillIndex = m_skillDrawStart; skillIndex < m_skillDrawEnd; ++skillIndex)
            {
                POINT hit;
                hit.x = x;
                hit.y = y;
                if (PtInRect(&m_skillRowRects[skillIndex], hit) && m_selectedSkill != skillIndex)
                {
                    m_selectedSkill = skillIndex;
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
                    m_buttons[11].m_control->m_result = 1;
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
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSStuffProcessMessage);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSStuffProcessMessage);
        throw;
    }
}

// 0x1000E170
void CSStuff::DrawCrew()
{
    try
    {
        m_editCrewAvail->SetText(g_crewAvailableEmptyText);
        m_editCrewHFire->SetText(g_crewModeEmptyText);
        m_editCrewPrice->SetText(g_crewPriceEmptyText);
        m_editHireFire->SetText(g_crewAmountEmptyText);
        if (m_crewMode != 0 && g_tavernInfo)
        {
            char buffer[256];
            sprintf(buffer, m_textCrewAvailable, g_tavernInfo->m_crewAvailable);
            m_editCrewAvail->SetText(buffer);

            const char *modeText = (m_crewMode == 8) ? m_textCrewHire : m_textCrewFire;
            sprintf(buffer, g_strFormatStr_11, modeText);
            m_editCrewHFire->SetText(buffer);

            m_editHireFire->SetIntText(m_crewAmount);

            int price;
            if (m_crewMode == 8)
            {
                int cost = CalculateVirtualMoney();
                price = *g_playerGoldPtr - cost;
            }
            else
                price = 0;
            sprintf(buffer, m_textCrewPrice, price);
            m_editCrewPrice->SetText(buffer);
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSStuffDrawCrew);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSStuffDrawCrew);
        throw;
    }
}

// 0x1000E320
int CSStuff::CalculateVirtualMoney()
{
    m_crewValue = 0;
    GAME_SHIP *ship = &g_data->m_ships[g_partyShipIndex];
    if (m_crewMode == 8)
    {
        int currentCrew = *g_playerCrewPtr;
        if (m_crewAmount + currentCrew > ship->m_maxcrew)
            m_crewAmount = ship->m_maxcrew - currentCrew;
        if (m_crewAmount < 0)
            m_crewAmount = 0;
        if (m_crewAmount > 0)
            m_crewValue = 5 * m_crewAmount;
    }
    else if (m_crewMode == 9)
    {
        int currentCrew = *g_playerCrewPtr;
        if (currentCrew - m_crewAmount < 0)
        {
            int oldValue = m_crewValue;
            m_crewAmount = currentCrew;
            return *g_playerGoldPtr - oldValue;
        }
    }
    return *g_playerGoldPtr - m_crewValue;
}

// 0x1000E3E0
void __fastcall CSStuff::ButtonCallback(CButton *b, char *Temp)
{
    try
    {
        CSStuff *self = (CSStuff *)Temp;
        int shift = 1;
        int clicked = (b->m_result == 1);
        int count = b->m_dragStep;
        if (GetAsyncKeyState(VK_SHIFT) < 0)
            shift = 10;
        b->m_dragStep = 0;
        b->m_result = 0;
        BlitImageAuto(self->m_canvasSurface, self->m_buttons[b->m_id].m_surfaces[b->m_state], b->m_rect.left,
                      b->m_rect.top, 1);
        if (clicked || count)
        {
            switch (b->m_id)
            {
                case 0:
                {
                    CButton *cancel = (CButton *)self->m_buttons[11].m_control;
                    cancel->m_result = 1;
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
                    self->m_rebuild = 1;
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
                    self->m_rebuild = 1;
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
                        *g_playerGoldPtr = self->CalculateVirtualMoney();
                        *g_playerCrewPtr += self->m_crewAmount;
                        if (g_tavernInfo)
                            g_tavernInfo->m_crewAvailable -= self->m_crewAmount;
                    }
                    else if (self->m_crewMode == 9)
                    {
                        *g_playerCrewPtr -= self->m_crewAmount;
                        if (g_tavernInfo)
                            g_tavernInfo->m_crewAvailable += self->m_crewAmount;
                    }
                    self->m_rebuild = 1;
                    g_player->m_crewRatio = (float)g_player->m_crewCur / (float)g_player->m_crewMax;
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
                    self->m_rebuild = 1;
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
                    if (self->m_crewMode == 8 && g_tavernInfo)
                    {
                        int diff = g_tavernInfo->m_crewAvailable - self->m_crewAmount;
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
        self->m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSStuffButtonCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSStuffButtonCallback);
        throw;
    }
}

// 0x1000E8E0
void __fastcall CSStuff::EditHelpCallback(CEdit *e, char *Temp)
{
    try
    {
        CSStuff *self = (CSStuff *)Temp;
        char destination[1024];
        self->m_redraw = 1;
        BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &e->m_rect, 0, 0, 0);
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
                TEXT_LINE *line = &e->m_lines[lineIndex];
                strncpy(destination, line->start, line->count);
                destination[line->count] = 0;
                int y = top + offset + e->m_lineHeight * (lineIndex - e->m_topLine);
                int x = (e->m_rect.left + e->m_rect.right) >> 1;
                STATUS_DrawText(g_uiFont, e->m_fontName, e->m_fontSize, self->m_canvasSurface, x, y, 1, 1, e->m_color,
                                g_strFormatStr_12, destination);
            }
            ++lineIndex;
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCSStuffEditHelpCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCSStuffEditHelpCallback);
        throw;
    }
}

// 0x1000EA70
void __fastcall CSStuff::CrewEditCallback(CEdit *edit, char *userData)
{
    CSStuff *self = (CSStuff *)userData;
    char destination[1024];
    self->m_redraw = 1;
    BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &edit->m_rect, 0, 0, 0);
    int top = edit->m_rect.top;
    int lineHeight = 0;
    g_uiFont->Measure(edit->m_fontName, edit->m_fontSize, 1, g_strSampleAbcd_0, 0, &lineHeight);
    int lines = edit->m_lineCount;
    if (lines > edit->m_visibleLines)
        lines = edit->m_visibleLines;
    int offset = (edit->m_rect.bottom - lineHeight * lines - top) >> 1;
    int lineIndex = edit->m_topLine;
    int lineEnd = edit->m_topLine + edit->m_visibleLines;
    while (lineIndex < lineEnd)
    {
        if (lineIndex < edit->m_lineCount)
        {
            TEXT_LINE *line = &edit->m_lines[lineIndex];
            strncpy(destination, line->start, line->count);
            destination[line->count] = 0;
            int y = top + offset + lineHeight * (lineIndex - edit->m_topLine);
            STATUS_DrawText(g_uiFont, edit->m_fontName, edit->m_fontSize, self->m_canvasSurface, edit->m_rect.left, y,
                            0, 1, edit->m_color, g_strFormatStr_15, destination);
        }
        ++lineIndex;
    }
}

// 0x1000EBA0
void __fastcall CSStuff::OfficerEditCallback(CEdit *edit, char *userData)
{
    CSStuff *self = (CSStuff *)userData;
    char destination[1024];
    self->m_redraw = 1;
    int top = edit->m_rect.top;
    int lineHeight = 0;
    g_uiFont->Measure(edit->m_fontName, edit->m_fontSize, 1, g_strSampleAbcd_1, 0, &lineHeight);
    int lines = edit->m_lineCount;
    if (lines > edit->m_visibleLines)
        lines = edit->m_visibleLines;
    int offset = (edit->m_rect.bottom - lineHeight * lines - top) >> 1;
    int lineIndex = edit->m_topLine;
    int lineEnd = edit->m_topLine + edit->m_visibleLines;
    while (lineIndex < lineEnd)
    {
        if (lineIndex < edit->m_lineCount)
        {
            TEXT_LINE *line = &edit->m_lines[lineIndex];
            strncpy(destination, line->start, line->count);
            destination[line->count] = 0;
            int y = top + offset + lineHeight * (lineIndex - edit->m_topLine);
            int x = (edit->m_rect.left + edit->m_rect.right) >> 1;
            STATUS_DrawText(g_uiFont, edit->m_fontName, edit->m_fontSize, self->m_canvasSurface, x, y, 1, 1,
                            edit->m_color, g_strFormatStr_16, destination);
        }
        ++lineIndex;
    }
}
