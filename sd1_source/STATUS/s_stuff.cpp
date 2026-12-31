#include "engine_config.h"
#include <windows.h>
#include "ui_types.h"
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "s_stuff.h"
#include "ui_2d.h"

CSStuff::CSStuff()
{
    m_wrapper = 0;
}

CSStuff::~CSStuff()
{
    UI_2D *wrapper = m_wrapper;
    if (wrapper)
    {
        wrapper->ReleaseWidgets();
        operator delete(wrapper);
    }
}

void CSStuff::Init()
{
    int buttonFlags = 15;
    try
    {
        m_wrapper = new UI_2D(g_api, 0);
        const char *background = g_path->GetString("SStuff", "background");
        m_backgroundSurface = LoadTextureName(background, g_texturePath);
        m_offsetX = 0;
        m_offsetY = 0;
        m_wrapper->SetViewport(0, 0);
        m_screenRect = g_screenRect;
        m_canvasSurface = (int)CreateSurface(&m_screenRect);
        int workSurface = (int)CreateSurface(&m_screenRect);
        BlitImageRect(workSurface, m_backgroundSurface, &g_screenRect, 0);
        g_api2d->ReleaseSprite(m_backgroundSurface);
        m_backgroundSurface = workSurface;

        STATUS_CreateButton("SStuff", "lb_Chest", m_backgroundSurface, 4, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[4], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Stuff", m_backgroundSurface, 1, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[1], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Goods", m_backgroundSurface, 2, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[2], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Ship", m_backgroundSurface, 3, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[3], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_LogBook", m_backgroundSurface, 5, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[5], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_Exit", m_backgroundSurface, 0, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[0], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_OfficerFire", -1, 7, 0, buttonFlags, (int)ButtonCallback, this, &m_buttons[7],
                            m_wrapper);
        STATUS_CreateButton("SStuff", "lb_OfficerUp", -1, 15, 0, buttonFlags | 0x10, (int)ButtonCallback, this,
                            &m_buttons[15], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_OfficerDown", -1, 16, 0, buttonFlags | 0x10, (int)ButtonCallback, this,
                            &m_buttons[16], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_SkillUp", -1, 17, 0, buttonFlags | 0x10, (int)ButtonCallback, this,
                            &m_buttons[17], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_SkillDown", -1, 18, 0, buttonFlags | 0x10, (int)ButtonCallback, this,
                            &m_buttons[18], m_wrapper);
        ((CButton *)m_buttons[1].m_control)->SetEnabledState(0);

        STATUS_CreateText("SStuff", "title0", m_backgroundSurface, &m_titles[0]);

        RECT rect;
        STATUS_GetIniRect("SStuff", "ramka_captain", -1, 0, 0, m_backgroundSurface, &rect);
        BlitImage(m_backgroundSurface, g_faceImage, &rect, 0, 0, 0);

        STATUS_CreateLabel("SStuff", "s_CrewNum", m_canvasSurface, &m_labelCrewNum, 0, 0, 1, 0);
        g_path->GetRectEx("SStuff", "rect_crew", &rect, g_scaleXBase, g_scaleYBase);
        int crewIcon = LoadCachedImage("crew_icon.tga", g_texturePath);
        BlitImageRect(m_backgroundSurface, crewIcon, &rect, 0);

        char buffer[256];
        for (int titleIndex = 1; titleIndex < (int)(sizeof(m_titles) / sizeof(m_titles[0])); ++titleIndex)
        {
            sprintf(buffer, "title%d", titleIndex);
            if (!STATUS_CreateText("SStuff", buffer, m_backgroundSurface, &m_titles[titleIndex]))
                break;
        }

        m_editSkillDesc = STATUS_CreateEdit("SStuff", "EditSkillDesc", m_backgroundSurface, 0,
                                            (int)STATUS_EditTextCallback, this, m_wrapper);
        m_editOfficerDesc = STATUS_CreateEdit("SStuff", "EditOfficerDesc", m_backgroundSurface, 0,
                                              (int)STATUS_EditTextCallback, this, m_wrapper);
        m_editCrewHireOnTavern = STATUS_CreateEdit("SStuff", "EditCrewHireOnTavern", m_backgroundSurface, 3,
                                                   (int)EditHelpCallback, this, m_wrapper);
        m_editSkillDesc->SetLineHeight(m_editSkillDesc->m_measuredHeight - 2);
        m_editOfficerDesc->SetLineHeight(m_editOfficerDesc->m_measuredHeight - 2);

        m_editCrewAvail = STATUS_CreateEdit("SStuff", "EditCrewAvail", m_backgroundSurface, 0, (int)CrewEditCallback,
                                            this, m_wrapper);
        m_editCrewHFire = STATUS_CreateEdit("SStuff", "EditCrewHFire", m_backgroundSurface, 0, (int)CrewEditCallback,
                                            this, m_wrapper);
        m_editCrewPrice = STATUS_CreateEdit("SStuff", "EditCrewPrice", m_backgroundSurface, 0, (int)CrewEditCallback,
                                            this, m_wrapper);
        m_editHireFire =
            STATUS_CreateEdit("SStuff", "EditHireFire", m_backgroundSurface, 0, (int)EditHelpCallback, this, m_wrapper);

        STATUS_CreateButton("SStuff", "lb_CrewHire", -1, 8, 0, buttonFlags, (int)ButtonCallback, this, &m_buttons[8],
                            m_wrapper);
        STATUS_CreateButton("SStuff", "lb_CrewFire", -1, 9, 0, buttonFlags, (int)ButtonCallback, this, &m_buttons[9],
                            m_wrapper);
        STATUS_CreateButton("SStuff", "lb_CrewOk", -1, 10, 0, buttonFlags, (int)ButtonCallback, this, &m_buttons[10],
                            m_wrapper);
        STATUS_CreateButton("SStuff", "lb_CrewCancel", -1, 11, 0, buttonFlags, (int)ButtonCallback, this,
                            &m_buttons[11], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_CrewLeft", -1, 12, 0, buttonFlags | 0x10, (int)ButtonCallback, this,
                            &m_buttons[12], m_wrapper);
        STATUS_CreateButton("SStuff", "lb_CrewRight", -1, 13, 0, buttonFlags | 0x10, (int)ButtonCallback, this,
                            &m_buttons[13], m_wrapper);

        g_path->GetKey("SStuff", "t_CrewAvailable", m_textCrewAvailable);
        g_path->GetKey("SStuff", "t_CrewHire", m_textCrewHire);
        g_path->GetKey("SStuff", "t_CrewFire", m_textCrewFire);
        g_path->GetKey("SStuff", "t_CrewPrice", m_textCrewPrice);

        g_path->GetRectEx("SStuff", "Officers_rect", &m_officerRect, g_scaleXBase, g_scaleYBase);
        STATUS_CreateLabel("SStuff", "s_OfficerName", m_backgroundSurface, &m_labelOfficerName, 0, 0, 1, 0);
        STATUS_CreateLabel("SStuff", "s_OfficerType", m_backgroundSurface, &m_labelOfficerType, 0, 0, 1, 0);
        STATUS_CreateLabel("SStuff", "s_OfficerRank", m_backgroundSurface, &m_labelOfficerRank, 0, 0, 1, 0);
        STATUS_CreateLabel("SStuff", "s_OfficerRankNum", m_backgroundSurface, &m_labelOfficerRankNum, 0, 0, 1, 0);
        STATUS_CreateLabel("SStuff", "s_OfficerSalary", m_backgroundSurface, &m_labelOfficerSalary, 0, 0, 1, 0);
        STATUS_CreateLabel("SStuff", "s_OfficerGold", m_backgroundSurface, &m_labelOfficerGold, 0, 0, 1, 0);
        STATUS_CreateLabel("SStuff", "s_OfficerGoldNum", m_backgroundSurface, &m_labelOfficerGoldNum, 0, 0, 1, 0);
        STATUS_CreateLabel("SStuff", "s_OfficerSkill", m_backgroundSurface, &m_labelOfficerSkill, 0, 0, 1, 0);

        memset(m_officerText, 0, sizeof(m_officerText));
        for (int officerIndex = 0; officerIndex < (int)(sizeof(m_officerText) / sizeof(m_officerText[0]));
             ++officerIndex)
        {
            unsigned int index = (unsigned int)officerIndex;
            sprintf(buffer, "GOODS\\OFFICERS\\%s1.tga", g_data->m_officers[index].m_filename);
            m_officerImages[officerIndex][1] = LoadCachedImage(buffer, g_officerNormalPrefix);
            sprintf(buffer, "GOODS\\OFFICERS\\%s2.tga", g_data->m_officers[index].m_filename);
            m_officerImages[officerIndex][0] = LoadCachedImage(buffer, g_officerSelectedPrefix);
            m_officerText[officerIndex][0] = 0;
            sprintf(buffer, "RESOURCE\\TEXTS\\%s\\GOODS\\OFFICERS\\%s.txt", g_localeInfo->language,
                    g_data->m_officers[index].m_filename);
            LoadTextFromFile(buffer, m_officerText[officerIndex], sizeof(m_officerText[officerIndex]));
            sprintf(buffer, "RESOURCE\\TEXTS\\%s\\GOODS\\OFFICERS\\%s.nme", g_localeInfo->language,
                    g_data->m_officers[index].m_filename);
            LoadTextFromFile(buffer, m_officerName[officerIndex], sizeof(m_officerName[officerIndex]));
        }

        m_officerFirst = 0;
        g_path->GetRect("SStuff", "gerb_rect", &rect);
        STATUS_LABEL_DESC gerbLabel;
        STATUS_CreateLabel("SStuff", "s_GerbName", m_backgroundSurface, &gerbLabel, 0, 0, 1, 0);

        m_editOfficer = STATUS_CreateEdit("SStuff", "EditOfficer", m_backgroundSurface, 0, (int)OfficerEditCallback,
                                          this, m_wrapper);

        g_path->GetRectEx("SStuff", "skills_rect", &m_skillsRect, g_scaleXBase, g_scaleYBase);
        g_path->GetPair("SStuff", "skill_dxdy", m_skillDxDy);
        g_path->GetPairScaled("SStuff", "skill_start", m_skillStartPos, g_scaleXBase, g_scaleYBase);
        g_path->GetPairScaled("SStuff", "skill_estart", m_skillEStartPos, g_scaleXBase, g_scaleYBase);
        g_path->GetPairScaled("SStuff", "skill_bstart", m_skillBStartPos, g_scaleXBase, g_scaleYBase);

        STATUS_CreateButton("SStuff", "lb_SkillAdd", -1, 6, 0, buttonFlags, (int)ButtonCallback, this, &m_buttons[6],
                            m_wrapper);
        STATUS_CreateButton("SStuff", "lb_SkillDel", -1, 14, 0, buttonFlags, (int)ButtonCallback, this, &m_buttons[14],
                            m_wrapper);
        g_path->GetRectKey("SStuff", "white_rect", RectToIntPtr(&m_whiteRect), g_scaleXBase, g_scaleYBase);
        g_path->GetPair("SStuff", "p_SkillAdd", m_skillAddPos);
        g_path->GetPair("SStuff", "p_SkillDel", m_skillDelPos);
        m_buttons[14].m_control->SetEnabled(0);

        STATUS_CreateLabel("SStuff", "s_SkillName", m_backgroundSurface, &m_labelSkillName, 0, 0, 1, 0);
        STATUS_CreateLabel("SStuff", "s_SkillPoints", m_backgroundSurface, &m_labelSkillPoints, 0, 0, 1, 0);

        char *order = g_path->GetString("SStuff", "skills_order");
        m_skillOrderCount = 0;
        while (order && strlen(order))
        {
            order = STATUS_CutToken(order, m_skillOrder[m_skillOrderCount], ",");
            g_data->FindSkill(m_skillOrder[m_skillOrderCount]);
            ++m_skillOrderCount;
        }

        m_selectedSkill = 0;
        memset(m_skillText, 0, sizeof(m_skillText));
        for (int skillIndex = 0; skillIndex < (int)(sizeof(m_skillText) / sizeof(m_skillText[0])); ++skillIndex)
        {
            sprintf(buffer, "GOODS\\SKILLS\\%s1.tga", g_data->m_skills[skillIndex].m_name);
            m_skillImages[skillIndex][0] = LoadCachedImage(buffer, g_skillSelectedPrefix);
            sprintf(buffer, "GOODS\\SKILLS\\%s2.tga", g_data->m_skills[skillIndex].m_name);
            m_skillImages[skillIndex][1] = LoadCachedImage(buffer, g_skillNormalPrefix);
            m_skillText[skillIndex][0] = 0;
            sprintf(buffer, "RESOURCE\\TEXTS\\%s\\GOODS\\SKILLS\\%s.txt", g_localeInfo->language,
                    g_data->m_skills[skillIndex].m_name);
            LoadTextFromFile(buffer, m_skillText[skillIndex], sizeof(m_skillText[skillIndex]));
            sprintf(buffer, "RESOURCE\\TEXTS\\%s\\GOODS\\SKILLS\\%s.nme", g_localeInfo->language,
                    g_data->m_skills[skillIndex].m_name);
            LoadTextFromFile(buffer, m_skillName[skillIndex], sizeof(m_skillName[skillIndex]));
        }

        m_skillFirst = 0;
        char *reputation = g_path->GetString("SStuff", "t_Reputation");
        m_reputationTextCount = 0;
        memset(m_reputationText, 0, sizeof(m_reputationText));
        while (reputation && strlen(reputation))
        {
            reputation = STATUS_CutToken(reputation, m_reputationText[m_reputationTextCount], ",");
            ++m_reputationTextCount;
        }

        m_crewAmount = 0;
        m_crewMode = STATUS_CREW_MODE_NONE;
        m_buttons[10].m_control->SetEnabled(0);
        m_buttons[11].m_control->SetEnabled(0);
        m_buttons[12].m_control->SetEnabled(0);
        m_buttons[13].m_control->SetEnabled(0);

        for (int childIndex = 1; childIndex < (int)(sizeof(g_player->m_children) / sizeof(g_player->m_children[0]));
             ++childIndex)
        {
            if (g_player->m_children[childIndex])
            {
                g_player->m_children[childIndex]->m_ship.m_crewCur = g_player->m_children[childIndex]->m_ship.m_crewMax;
                g_player->m_children[childIndex]->m_ship.m_crewRatio = 1.0f;
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSStuffInit);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSStuffInit);
        throw;
    }
}

void CSStuff::Start()
{
    try
    {
        if (!m_initialized)
        {
            Init();
            m_initialized = 1;
        }
        g_playerRankNumPtr = &g_player->m_profile.m_rankNum;
        g_playerCrewPtr = &g_player->m_ship.m_crewCur;
        g_playerGoldPtr = &g_player->m_profile.m_items[0];
        g_partyShipIndex = STATUS_FindShipIndex(g_player);
        m_lastOfficerDesc = -1;
        m_lastSkillDesc = -1;
        m_selectedOfficer = 0;
        ProcessOfficersOrder();

        BOOL enabled = (g_player->m_profile.m_location.m_type == PLAYER_LOCATION_TYPE_TAVERN);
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
        sprintf(buffer, "#StaffCanHireOnTavern#");
        g_path->ResolveIni(buffer);
        m_editCrewHireOnTavern->SetText(buffer);
        m_wrapper->SetModal(0);
        m_rebuild = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSStuffStart);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSStuffStart);
        throw;
    }
}

void CSStuff::DrawSkills()
{
    try
    {
        RECT imageRect;
        int xOffset;
        int yOffset;
        int usedHeight;
        int row;
        int step;
        long ownPoints;
        long otherPoints;
        const char *sign;
        int absPoints;
        ((CButton *)m_buttons[18].m_control)->SetEnabledState(1);
        ((CButton *)m_buttons[17].m_control)->SetEnabledState(m_skillFirst > 0);
        m_buttons[6].m_control->SetEnabled(0);
        m_buttons[14].m_control->SetEnabled(0);

        g_api2d->GetSpriteRect(m_skillImages[0][0], &imageRect);
        xOffset = m_skillsRect.right - imageRect.right;
        yOffset = m_skillsRect.top;

        usedHeight = 0;
        m_skillDrawStart = m_skillFirst;
        row = m_skillFirst;
        while (row < m_skillOrderCount)
        {
            BlitImageAuto(m_canvasSurface, m_skillImages[row][(row != m_selectedSkill) ? 1 : 0], xOffset, yOffset, 1);

            STATUS_DrawText(g_uiFont, m_labelSkillName.m_fontName, m_labelSkillName.m_fontSize, m_canvasSurface,
                            m_labelSkillName.m_x + xOffset, m_labelSkillName.m_y + yOffset, m_labelSkillName.m_flags, 0,
                            m_labelSkillName.m_color, m_labelSkillName.m_text, m_skillName[row]);

            g_player->UpdateExperience(0);

            otherPoints = 0;
            GetSkills(row, &ownPoints, &otherPoints);
            otherPoints -= g_player->m_block.m_level;
            if (otherPoints != 0)
            {
                sign = (otherPoints > 0) ? "+" : "-";
                absPoints = abs((int)otherPoints);
                STATUS_DrawText(g_uiFont, m_labelSkillPoints.m_fontName, m_labelSkillPoints.m_fontSize, m_canvasSurface,
                                m_labelSkillPoints.m_x + xOffset, m_labelSkillPoints.m_y + yOffset,
                                m_labelSkillPoints.m_flags, 0, m_labelSkillPoints.m_color, "%d%s%d", (int)ownPoints,
                                sign, absPoints);
            }
            else
            {
                STATUS_DrawText(g_uiFont, m_labelSkillPoints.m_fontName, m_labelSkillPoints.m_fontSize, m_canvasSurface,
                                m_labelSkillPoints.m_x + xOffset, m_labelSkillPoints.m_y + yOffset,
                                m_labelSkillPoints.m_flags, 0, m_labelSkillPoints.m_color, "%d", (int)ownPoints);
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
                    m_editSkillDesc->SetText(m_skillText[row]);
                }
            }

            m_skillRowRects[row] = m_skillsRect;
            m_skillRowRects[row].top = yOffset;
            m_skillRowRects[row].bottom = m_skillDxDy[1] + yOffset;

            step = m_skillDxDy[1];
            yOffset += step;
            usedHeight += step;
            if (step + usedHeight >= m_skillsRect.bottom - m_skillsRect.top)
            {
                m_skillDrawEnd = row + 1;
                if (row == m_skillOrderCount - 1)
                    ((CButton *)m_buttons[18].m_control)->SetEnabledState(0);
                break;
            }
            ++row;
        }
        m_redraw = 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSStuffDrawSkills);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSStuffDrawSkills);
        throw;
    }
}

void CSStuff::DrawOfficers()
{
    g_path->GetRectKey("SStuff", "Officer_rect", RectToIntPtr(&m_editOfficer->m_rect), g_scaleXBase, g_scaleYBase);
    int rowHeight;
    sscanf(g_path->GetString("SStuff", "dy_officer"), "%d", &rowHeight);
    BlitRect(m_canvasSurface, m_backgroundSurface, &m_officerRect, 0, 0, 0);
    int rowHeightScaled = (int)(rowHeight * g_scaleXBase);
    int left = m_officerRect.left;
    int currentY = m_officerRect.top;
    int totalHeight = 0;
    ((CButton *)m_buttons[16].m_control)->SetEnabledState(1);
    ((CButton *)m_buttons[15].m_control)->SetEnabledState(m_officerFirst > 0);
    m_officerDrawStart = m_officerFirst;
    int start = m_officerFirst;
    char buffer[256];
    while (start < (int)(sizeof(m_officerOrder) / sizeof(m_officerOrder[0])))
    {
        int slot;
        PLAYER *officer;
        int blockHeight;
        RECT rowRect;
        int skillLineHeight;
        int skillIndex;
        int *statPtr;
        char (*skillName)[sizeof(m_skillName[0])];
        slot = m_officerOrder[start];
        officer = g_player->m_slotBlock.m_slots[slot];
        blockHeight = 0;
        STATUS_GetIniRect("SStuff", "ramka_officer", -1, 0, (start - m_officerFirst) * rowHeight, m_canvasSurface,
                          &rowRect);

        int imageIndex = (m_selectedOfficer != start);
        BlitImageAuto(m_canvasSurface, m_officerImages[slot][imageIndex], left, currentY, 1);

        STATUS_DrawText(g_uiFont, m_labelOfficerType.m_fontName, m_labelOfficerType.m_fontSize, m_canvasSurface,
                        left + m_labelOfficerType.m_x, currentY + m_labelOfficerType.m_y, m_labelOfficerType.m_flags, 0,
                        m_labelOfficerType.m_color, m_labelOfficerType.m_text, m_officerName[slot]);

        if (officer)
        {
            STATUS_DrawText(g_uiFont, m_labelOfficerName.m_fontName, m_labelOfficerName.m_fontSize, m_canvasSurface,
                            left + m_labelOfficerName.m_x, currentY + m_labelOfficerName.m_y,
                            m_labelOfficerName.m_flags, 0, m_labelOfficerName.m_color, m_labelOfficerName.m_text,
                            officer->m_profile.m_title);
            STATUS_DrawText(g_uiFont, m_labelOfficerSalary.m_fontName, m_labelOfficerSalary.m_fontSize, m_canvasSurface,
                            left + m_labelOfficerSalary.m_x, currentY + m_labelOfficerSalary.m_y,
                            m_labelOfficerSalary.m_flags, 0, m_labelOfficerSalary.m_color, m_labelOfficerSalary.m_text);
            STATUS_DrawText(g_uiFont, m_labelOfficerRank.m_fontName, m_labelOfficerRank.m_fontSize, m_canvasSurface,
                            left + m_labelOfficerRank.m_x, currentY + m_labelOfficerRank.m_y,
                            m_labelOfficerRank.m_flags, 0, m_labelOfficerRank.m_color, m_labelOfficerRank.m_text);
            STATUS_DrawText(g_uiFont, m_labelOfficerGold.m_fontName, m_labelOfficerGold.m_fontSize, m_canvasSurface,
                            left + m_labelOfficerGold.m_x, currentY + m_labelOfficerGold.m_y,
                            m_labelOfficerGold.m_flags, 0, m_labelOfficerGold.m_color, m_labelOfficerGold.m_text);
            STATUS_DrawText(g_uiFont, m_labelOfficerGoldNum.m_fontName, m_labelOfficerGoldNum.m_fontSize,
                            m_canvasSurface, left + m_labelOfficerGoldNum.m_x, currentY + m_labelOfficerGoldNum.m_y,
                            m_labelOfficerGoldNum.m_flags, 0, m_labelOfficerGoldNum.m_color, "%d",
                            officer->m_profile.m_items[0]);
            STATUS_DrawText(g_uiFont, m_labelOfficerRankNum.m_fontName, m_labelOfficerRankNum.m_fontSize,
                            m_canvasSurface, left + m_labelOfficerRankNum.m_x, currentY + m_labelOfficerRankNum.m_y,
                            m_labelOfficerRankNum.m_flags, 0, m_labelOfficerRankNum.m_color, "%d",
                            officer->m_profile.m_rankNum);
        }

        m_officerRowRects[start] = m_officerRect;
        m_officerRowRects[start].top = currentY;
        m_officerRowRects[start].bottom = currentY + rowHeight;

        if (officer)
        {
            skillLineHeight = 0;
            g_uiFont->MeasureText(m_labelOfficerSkill.m_fontName, m_labelOfficerSkill.m_fontSize, 0, "AAA", 0,
                                  &skillLineHeight);
            statPtr = &officer->m_block.m_stats[0];
            skillName = &m_skillName[0];
            skillIndex = 0;
            do
            {
                int value = *statPtr;
                if (value)
                {
                    const char *sign = "+";
                    if (value <= 0)
                        sign = (const char *)&g_officerSkillEmptySign;
                    sprintf(buffer, "%s%d %s\n", sign, value, *skillName);
                    STATUS_DrawText(g_uiFont, m_labelOfficerSkill.m_fontName, m_labelOfficerSkill.m_fontSize,
                                    m_canvasSurface, left, m_officerRowRects[start].bottom, m_labelOfficerSkill.m_flags,
                                    0, m_labelOfficerSkill.m_color, buffer);
                    m_officerRowRects[start].bottom += skillLineHeight;
                    blockHeight += skillLineHeight;
                    if (totalHeight + blockHeight + 2 * rowHeight > m_officerRect.bottom - m_officerRect.top)
                        break;
                }
                ++skillIndex;
                ++statPtr;
                ++skillName;
            } while (skillIndex < 9);
        }

        if (start == m_selectedOfficer && m_lastOfficerDesc != m_selectedOfficer)
        {
            m_lastOfficerDesc = m_selectedOfficer;
            m_editOfficerDesc->SetText(m_officerText[slot]);
        }

        ::OffsetRect(&m_editOfficer->m_rect, 0, rowHeightScaled);

        currentY += blockHeight + rowHeight;
        totalHeight += blockHeight + rowHeight;
        if (totalHeight + rowHeight >= m_officerRect.bottom - m_officerRect.top)
        {
            m_officerDrawEnd = start + 1;
            if (start == 5)
                ((CButton *)m_buttons[16].m_control)->SetEnabledState(0);
            break;
        }
        if (start == 5)
        {
            ((CButton *)m_buttons[16].m_control)->SetEnabledState(0);
            m_officerDrawEnd = 6;
        }
        ++start;
    }

    m_editOfficer->SetText(g_officerEmptyText);
    int mode = g_player->m_profile.m_location.m_type;
    ((CButton *)m_buttons[7].m_control)
        ->SetEnabledState((mode == PLAYER_LOCATION_TYPE_TAVERN || mode == PLAYER_LOCATION_TYPE_STREET
                           || mode == PLAYER_LOCATION_TYPE_STORE || mode == PLAYER_LOCATION_TYPE_SHIPYARD
                           || mode == PLAYER_LOCATION_TYPE_TOWNHALL)
                          && m_selectedOfficer >= 0
                          && g_player->m_slotBlock.m_slots[m_officerOrder[m_selectedOfficer]] != 0);
    m_redraw = 1;
}

BOOL CSStuff::Realize()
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
            m_wrapper->Reset();

            STATUS_LABEL_DESC label;
            STATUS_CreateLabel("SStuff", "s_Captain", m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            label.m_flags, 1, label.m_color, label.m_text, g_playerTitle);

            STATUS_CreateLabel("SStuff", "s_Rank", m_canvasSurface, &label, 0, 0, 1, 0);
            int rank = 13 - *g_playerRankNumPtr;
            if (rank < 1)
                rank = 1;
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            label.m_flags, 1, label.m_color, label.m_text, rank);

            STATUS_CreateLabel("SStuff", "s_Money", m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            label.m_flags, 1, label.m_color, label.m_text, *g_playerGoldPtr);

            STATUS_CreateLabel("SStuff", "s_FreeSkillPoints", m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            label.m_flags, 1, label.m_color, label.m_text, g_player->m_profile.m_freeSkillPoints);

            STATUS_CreateLabel("SStuff", "s_Experience", m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            label.m_flags, 1, label.m_color, label.m_text, g_player->m_profile.m_experience);

            STATUS_CreateLabel("SStuff", "s_NextRank", m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            label.m_flags, 1, label.m_color, label.m_text, g_player->m_nextRank);

            STATUS_CreateLabel("SStuff", "s_CrewNum", m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            label.m_flags, 1, label.m_color, label.m_text, *g_playerCrewPtr);

            STATUS_CreateLabel("SStuff", "s_CrewSalary", m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            label.m_flags, 1, label.m_color, label.m_text, 5 * *g_playerCrewPtr);

            int repScore = g_player->m_profile.m_reputation;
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
            STATUS_CreateLabel("SStuff", "s_Reputation", m_canvasSurface, &label, 0, 0, 1, 0);
            STATUS_DrawText(g_uiFont, label.m_fontName, label.m_fontSize, m_canvasSurface, label.m_x, label.m_y,
                            label.m_flags, 1, label.m_color, label.m_text, m_reputationText[repIndex]);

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
        g_log->AppendTrace((void *)g_strLogCSStuffRealize);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSStuffRealize);
        throw;
    }
}

BOOL CSStuff::Execute(DWORD DeltaTime)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        BOOL enabled = g_player->m_profile.m_freeSkillPoints > 0;
        ((CButton *)m_buttons[6].m_control)->SetEnabledState(enabled);
        m_wrapper->ProcessEvent(&point, 0x113, DeltaTime, 0);
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSStuffExecute);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSStuffExecute);
        throw;
    }
}

void CSStuff::FireCurrentOfficer()
{
    try
    {
        if (m_selectedOfficer >= 0)
        {
            char buffer[256];
            sprintf(buffer, "%s", g_player->m_slotBlock.m_slots[m_officerOrder[m_selectedOfficer]]->m_profile.m_name);
            VAPI_SEND_MESSAGE_OF(g_dispatch)(g_dispatch, MSG_CORE_LOAD_ACTION, 5, 0, "s", (dword)strlen(buffer) + 1,
                                             buffer);
            g_player->FireSlot(g_player->m_slotBlock.m_slots[m_officerOrder[m_selectedOfficer]]);
            ProcessOfficersOrder();
            m_rebuild = 1;
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSStuffFireCurrentOfficer);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSStuffFireCurrentOfficer);
        throw;
    }
}

BOOL CSStuff::ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam)
{
    try
    {
        POINT point;
        GetCursorPoint(&point);
        m_wrapper->ProcessEvent(&point, iMsg, wParam, lParam);
        if (iMsg <= WM_LBUTTONDOWN)
        {
            if (iMsg != WM_LBUTTONDOWN)
            {
                if (iMsg == WM_KEYDOWN)
                {
                    switch (wParam)
                    {
                        case VK_DELETE:
                            FireCurrentOfficer();
                            break;
                        case '=':
                        case VK_ADD:
                            AddOneSkillPoint();
                            break;
                        case VK_ESCAPE:
                            m_buttons[11].m_control->m_result = 1;
                            m_buttons[11].m_control->Update();
                            STATUS_SwitchScreen(10);
                            break;
                        default:
                            break;
                    }
                }
            }
            else
            {
                POINT hit;
                hit.x = (int)(lParam & 0xFFFF);
                hit.y = (int)(lParam >> 16);
                for (int officerIndex = m_officerDrawStart; officerIndex < m_officerDrawEnd; ++officerIndex)
                {
                    if (PtInRect(&m_officerRowRects[officerIndex], hit) && m_selectedOfficer != officerIndex)
                    {
                        m_selectedOfficer = officerIndex;
                        DrawOfficers();
                        break;
                    }
                }
                for (int skillIndex = m_skillDrawStart; skillIndex < m_skillDrawEnd; ++skillIndex)
                {
                    if (PtInRect(&m_skillRowRects[skillIndex], hit) && m_selectedSkill != skillIndex)
                    {
                        m_selectedSkill = skillIndex;
                        DrawSkills();
                        break;
                    }
                }
            }
        }
        else if (iMsg == WM_MOUSEWHEEL)
        {
            short delta = (short)(wParam >> 16);
            int steps = (int)(delta * g_wheelDeltaScale);
            int buttonId = -1;
            if (PtInRect(&m_officerRect, point))
                buttonId = (steps < 0) + 15;
            if (PtInRect(&m_skillsRect, point))
                buttonId = (steps < 0) + 17;
            if (buttonId >= 0)
            {
                for (int wheelStep = 0; wheelStep < abs(steps); ++wheelStep)
                {
                    ((CButton *)m_buttons[buttonId].m_control)->m_result = 1;
                    ((CButton *)m_buttons[buttonId].m_control)->m_dragStep = 1;
                    ((CButton *)m_buttons[buttonId].m_control)->Update();
                }
            }
        }
        return 1;
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSStuffProcessMessage);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSStuffProcessMessage);
        throw;
    }
}

void CSStuff::DrawCrew()
{
    try
    {
        m_editCrewAvail->SetText(g_crewAvailableEmptyText);
        m_editCrewHFire->SetText(g_crewModeEmptyText);
        m_editCrewPrice->SetText(g_crewPriceEmptyText);
        m_editHireFire->SetText(g_crewAmountEmptyText);
        if (m_crewMode != STATUS_CREW_MODE_NONE && g_tavernInfo)
        {
            char buffer[256];
            sprintf(buffer, m_textCrewAvailable, g_tavernInfo->m_crewAvailable);
            m_editCrewAvail->SetText(buffer);

            const char *modeText = (m_crewMode == STATUS_CREW_MODE_HIRE) ? m_textCrewHire : m_textCrewFire;
            sprintf(buffer, "%s", modeText);
            m_editCrewHFire->SetText(buffer);

            m_editHireFire->SetIntText(m_crewAmount);

            int price;
            if (m_crewMode == STATUS_CREW_MODE_HIRE)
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
        g_log->AppendTrace((void *)g_strLogCSStuffDrawCrew);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSStuffDrawCrew);
        throw;
    }
}

int CSStuff::CalculateVirtualMoney()
{
    m_crewValue = 0;
    GAME_SHIP *ship = &g_data->m_ships[g_partyShipIndex];
    switch (m_crewMode)
    {
        case STATUS_CREW_MODE_HIRE:
        {
            int currentCrew = *g_playerCrewPtr;
            if (currentCrew + m_crewAmount > ship->m_maxcrew)
                m_crewAmount = ship->m_maxcrew - currentCrew;
            if (m_crewAmount < 0)
                m_crewAmount = 0;
            if (m_crewAmount > 0)
                m_crewValue = 5 * m_crewAmount;
            break;
        }
        case STATUS_CREW_MODE_FIRE:
        {
            if (*g_playerCrewPtr - m_crewAmount < 0)
                m_crewAmount = *g_playerCrewPtr;
            break;
        }
    }
    return *g_playerGoldPtr - m_crewValue;
}

void __fastcall CSStuff::ButtonCallback(CButton *b, char *Temp)
{
    try
    {
        CSStuff *self = (CSStuff *)Temp;
        int clicked = (b->m_result == 1);
        int dragStep = b->m_dragStep;
        int shift = 1;
        if (GetAsyncKeyState(VK_SHIFT) < 0)
            shift = 10;
        b->m_dragStep = 0;
        b->m_result = 0;
        BlitImageAuto(self->m_canvasSurface, self->m_buttons[b->m_id].m_surfaces[b->m_state], b->m_rect.left,
                      b->m_rect.top, 1);
        if (clicked || dragStep)
        {
            switch (b->m_id)
            {
                case 0:
                {
                    ((CButton *)self->m_buttons[11].m_control)->m_result = 1;
                    ((CButton *)self->m_buttons[11].m_control)->Update();
                    STATUS_SwitchScreen(10);
                    break;
                }
                case 4:
                    STATUS_SwitchScreen(3);
                    break;
                case 2:
                    STATUS_SwitchScreen(1);
                    break;
                case 3:
                    STATUS_SwitchScreen(2);
                    break;
                case 5:
                    STATUS_SwitchScreen(4);
                    break;
                case 6:
                    self->AddOneSkillPoint();
                    break;
                case 14:
                    self->DelOneSkillPoint();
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
                    self->m_crewMode = STATUS_CREW_MODE_HIRE;
                    self->m_rebuild = 1;
                    break;
                case 9:
                    self->m_buttons[8].m_control->SetEnabled(0);
                    self->m_buttons[9].m_control->SetEnabled(0);
                    self->m_buttons[12].m_control->SetEnabled(1);
                    self->m_buttons[13].m_control->SetEnabled(1);
                    self->m_buttons[10].m_control->SetEnabled(1);
                    self->m_buttons[11].m_control->SetEnabled(1);
                    self->m_crewMode = STATUS_CREW_MODE_FIRE;
                    self->m_crewAmount = 0;
                    self->m_rebuild = 1;
                    break;
                case 11:
                    self->m_buttons[8].m_control->SetEnabled(1);
                    self->m_buttons[9].m_control->SetEnabled(1);
                    self->m_buttons[12].m_control->SetEnabled(0);
                    self->m_buttons[13].m_control->SetEnabled(0);
                    self->m_buttons[10].m_control->SetEnabled(0);
                    self->m_buttons[11].m_control->SetEnabled(0);
                    self->m_crewMode = STATUS_CREW_MODE_NONE;
                    self->m_rebuild = 1;
                    break;
                case 10:
                    self->m_buttons[8].m_control->SetEnabled(1);
                    self->m_buttons[9].m_control->SetEnabled(1);
                    self->m_buttons[12].m_control->SetEnabled(0);
                    self->m_buttons[13].m_control->SetEnabled(0);
                    self->m_buttons[10].m_control->SetEnabled(0);
                    self->m_buttons[11].m_control->SetEnabled(0);
                    switch (self->m_crewMode)
                    {
                        case STATUS_CREW_MODE_HIRE:
                            *g_playerGoldPtr = self->CalculateVirtualMoney();
                            *g_playerCrewPtr += self->m_crewAmount;
                            if (g_tavernInfo)
                                g_tavernInfo->m_crewAvailable -= self->m_crewAmount;
                            break;
                        case STATUS_CREW_MODE_FIRE:
                            *g_playerCrewPtr -= self->m_crewAmount;
                            if (g_tavernInfo)
                                g_tavernInfo->m_crewAvailable += self->m_crewAmount;
                            break;
                    }
                    self->m_rebuild = 1;
                    g_player->m_ship.m_crewRatio =
                        (float)g_player->m_ship.m_crewCur / (float)g_player->m_ship.m_crewMax;
                    self->m_crewMode = STATUS_CREW_MODE_NONE;
                    self->m_crewAmount = 0;
                    break;
                case 12:
                    self->m_crewAmount -= shift * dragStep;
                    if (self->m_crewAmount < 0)
                        self->m_crewAmount = 0;
                    self->CalculateVirtualMoney();
                    self->DrawCrew();
                    break;
                case 13:
                {
                    self->m_crewAmount += shift * dragStep;
                    int virtualMoney = self->CalculateVirtualMoney();
                    while (virtualMoney < 0)
                    {
                        --self->m_crewAmount;
                        virtualMoney = self->CalculateVirtualMoney();
                    }
                }
                    if (self->m_crewMode == STATUS_CREW_MODE_HIRE && g_tavernInfo)
                    {
                        int diff = g_tavernInfo->m_crewAvailable - self->m_crewAmount;
                        if (diff < 0)
                        {
                            self->m_crewAmount -= abs(diff);
                            self->CalculateVirtualMoney();
                        }
                    }
                    self->DrawCrew();
                    break;
                case 15:
                    if (dragStep)
                    {
                        if (self->m_officerFirst > 0)
                        {
                            --self->m_officerFirst;
                            self->DrawOfficers();
                        }
                    }
                    break;
                case 16:
                    if (dragStep)
                    {
                        if (self->m_officerFirst < 5)
                        {
                            ++self->m_officerFirst;
                            self->DrawOfficers();
                        }
                    }
                    break;
                case 17:
                    if (dragStep)
                    {
                        if (self->m_skillFirst > 0)
                        {
                            --self->m_skillFirst;
                            self->DrawSkills();
                        }
                    }
                    break;
                case 18:
                    if (dragStep)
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
        g_log->AppendTrace((void *)g_strLogCSStuffButtonCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSStuffButtonCallback);
        throw;
    }
}

void __fastcall CSStuff::EditHelpCallback(CEdit *e, char *Temp)
{
    try
    {
        CSStuff *self = (CSStuff *)Temp;
        self->m_redraw = 1;
        BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &e->m_rect, 0, 0, 0);

        int top = e->m_rect.top;
        int lines = e->m_lineCount > e->m_visibleLines ? e->m_visibleLines : e->m_lineCount;
        int product = lines * e->m_lineHeight;
        int offset = (e->m_rect.bottom - e->m_rect.top - product) >> 1;
        for (int line = e->m_topLine; line < e->m_topLine + e->m_visibleLines; ++line)
        {
            if (line < e->m_lineCount)
            {
                char destination[1024];
                strncpy(destination, e->m_lines[line].start, e->m_lines[line].count);
                destination[e->m_lines[line].count] = 0;
                STATUS_DrawText(g_uiFont, e->m_fontName, e->m_fontSize, self->m_canvasSurface,
                                (e->m_rect.left + e->m_rect.right) >> 1,
                                (line - e->m_topLine) * e->m_lineHeight + offset + top, 1, 1, e->m_color, "%s",
                                destination);
            }
        }
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace((void *)g_strLogCSStuffEditHelpCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCSStuffEditHelpCallback);
        throw;
    }
}

void __fastcall CSStuff::CrewEditCallback(CEdit *edit, char *userData)
{
    CSStuff *self = (CSStuff *)userData;
    char destination[1024];
    self->m_redraw = 1;
    BlitRect(self->m_canvasSurface, self->m_backgroundSurface, &edit->m_rect, 0, 0, 0);
    int top = edit->m_rect.top;
    int lineHeight;
    g_uiFont->MeasureText(edit->m_fontName, edit->m_fontSize, 1, "ABCD", 0, &lineHeight);
    int lines = edit->m_lineCount > edit->m_visibleLines ? edit->m_visibleLines : edit->m_lineCount;
    int offset = (edit->m_rect.bottom - lineHeight * lines - edit->m_rect.top) >> 1;
    int lineIndex = edit->m_topLine;
    while (lineIndex < edit->m_topLine + edit->m_visibleLines)
    {
        if (lineIndex < edit->m_lineCount)
        {
            TEXT_LINE *line = &edit->m_lines[lineIndex];
            strncpy(destination, line->start, line->count);
            destination[line->count] = 0;
            int y = top + offset + lineHeight * (lineIndex - edit->m_topLine);
            STATUS_DrawText(g_uiFont, edit->m_fontName, edit->m_fontSize, self->m_canvasSurface, edit->m_rect.left, y,
                            0, 1, edit->m_color, "%s", destination);
        }
        ++lineIndex;
    }
}

void __fastcall CSStuff::OfficerEditCallback(CEdit *edit, char *userData)
{
    CSStuff *self = (CSStuff *)userData;
    char destination[1024];
    self->m_redraw = 1;
    int top = edit->m_rect.top;
    int lineHeight;
    g_uiFont->MeasureText(edit->m_fontName, edit->m_fontSize, 1, "ABCD", 0, &lineHeight);
    int lines = edit->m_lineCount > edit->m_visibleLines ? edit->m_visibleLines : edit->m_lineCount;
    int offset = (edit->m_rect.bottom - lineHeight * lines - edit->m_rect.top) >> 1;
    int lineIndex = edit->m_topLine;
    while (lineIndex < edit->m_topLine + edit->m_visibleLines)
    {
        if (lineIndex < edit->m_lineCount)
        {
            TEXT_LINE *line = &edit->m_lines[lineIndex];
            strncpy(destination, line->start, line->count);
            destination[line->count] = 0;
            int y = top + offset + lineHeight * (lineIndex - edit->m_topLine);
            int x = (edit->m_rect.left + edit->m_rect.right) >> 1;
            STATUS_DrawText(g_uiFont, edit->m_fontName, edit->m_fontSize, self->m_canvasSurface, x, y, 1, 1,
                            edit->m_color, "%s", destination);
        }
        ++lineIndex;
    }
}
