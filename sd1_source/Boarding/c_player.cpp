#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boarding.h"

CBOARDING_PLAYER::CBOARDING_PLAYER(CBOARDING_HOOK *hook, PLAYER *player, CBOARDING_HUD *hud)
    : CBOARDING_ACTOR(hook, player, hud)
{
    m_7B = 0;
    m_7A = 0;
    m_79 = 0;
    m_78 = 0;
    m_77 = 0;
    m_76 = 0;
    m_75 = 0;
    m_74 = 0;
    m_04 = g_boarding->IsFort() ? aStonestepl : aWoodstepl;
}

CBOARDING_PLAYER::~CBOARDING_PLAYER()
{
}

void CBOARDING_PLAYER::Update(float delta)
{
    (void)delta;
    if (m_5C)
        return;
    if (GetCurrentActionId() >= 0x65)
        return;

    if (m_79)
    {
        m_79 = 0;
        if (m_0C)
        {
            int index = m_0C->GetCurrentActionId() - 0x65;
            int oppId = m_0C->GetCurrentActionId();
            if (oppId < 0x65 || oppId > 0x6C)
                index = rand();
            index &= 1;
            StartAction(index + 0x6D, 0.0f, 1.0f, 0);
            SetActionPos(0.400000006f);
            return;
        }
    }

    if (m_7A)
    {
        m_7A = 0;
        if (m_0C)
        {
            int index = m_0C->GetCurrentActionId() - 0x65;
            int oppId = m_0C->GetCurrentActionId();
            if (oppId < 0x65 || oppId > 0x6C)
                index = rand();
            index = (index & 1) | 2;
            StartAction(index + 0x6D, 0.0f, 1.0f, 0);
            SetActionPos(0.400000006f);
            return;
        }
    }

    if (m_74)
    {
        if (CheckAction(0x65))
        {
            m_77 = 0;
            m_76 = 0;
            m_75 = 0;
            m_74 = 0;
        }
        SetActionPos(0.449999988f);
    }

    if (m_75)
    {
        if (CheckAction(0x66))
        {
            m_77 = 0;
            m_76 = 0;
            m_75 = 0;
            m_74 = 0;
        }
        SetActionPos(0.449999988f);
    }

    if (m_76)
    {
        if (CheckAction(0x67))
        {
            m_77 = 0;
            m_76 = 0;
            m_75 = 0;
            m_74 = 0;
        }
        SetActionPos(0.449999988f);
    }

    if (m_77)
    {
        if (CheckAction(0x68))
        {
            m_77 = 0;
            m_76 = 0;
            m_75 = 0;
            m_74 = 0;
        }
        SetActionPos(0.449999988f);
    }
}

byte CBOARDING_PLAYER::CheckAction(int id)
{
    if (m_78)
    {
        StartAction(id, 0.0f, 0.200000003f, 1);
        return 1;
    }
    else
    {
        if (m_0C && (m_0C->GetCurrentActionId() < 0x65 || m_0C->GetCurrentActionId() > 0x6C))
        {
            StartAction(id, 0.0f, 0.5f, 4);
            return 1;
        }
        else
        {
            return 0;
        }
    }
}

void CBOARDING_PLAYER::OnKeyDown(int key)
{
    bool can = false;
    if (g_blockKey == 0)
    {
        can = true;
        if (GetCurrentActionId() >= 0x65)
        {
            float pos = GetActionPos();
            float duration = GetActionDuration();
            if (pos / duration < 0.800000012f)
                can = false;
        }
    }

    switch (key)
    {
        case 32:
            if (can)
            {
                m_76 = 0;
                m_75 = 0;
                m_74 = 0;
                m_77 = 1;
                m_78 = m_7B;
                g_blockKey = 1;
            }
            break;
        case 30:
            if (can)
            {
                m_77 = 0;
                m_75 = 0;
                m_74 = 0;
                m_76 = 1;
                m_78 = m_7B;
                g_blockKey = 1;
            }
            break;
        case 31:
            if (can)
            {
                m_77 = 0;
                m_76 = 0;
                m_74 = 0;
                m_75 = 1;
                m_78 = m_7B;
                g_blockKey = 1;
            }
            break;
        case 33:
            if (can)
            {
                m_77 = 0;
                m_76 = 0;
                m_75 = 0;
                m_74 = 1;
                m_78 = m_7B;
                g_blockKey = 1;
            }
            break;
        case 34:
            m_7B = 1;
            break;
        case 28:
            m_79 = 1;
            if (g_attackKey == 0 && GetCurrentActionId() < 0x65)
            {
                if (m_0C)
                {
                    int index = m_0C->GetCurrentActionId() - 0x65;
                    int oppId = m_0C->GetCurrentActionId();
                    if (oppId < 0x65 || oppId > 0x6C)
                        index = rand();
                    StartAction((index & 1) + 0x6D, 0.0f, 1.0f, 0);
                    SetActionPos(0.400000006f);
                }
                g_attackKey = 1;
            }
            break;
        case 29:
            m_7A = 1;
            if (g_attackKey == 0 && GetCurrentActionId() < 0x65)
            {
                if (m_0C)
                {
                    int index = m_0C->GetCurrentActionId() - 0x65;
                    int oppId = m_0C->GetCurrentActionId();
                    if (oppId < 0x65 || oppId > 0x6C)
                        index = rand();
                    StartAction((index & 1 | 2) + 0x6D, 0.0f, 1.0f, 0);
                    SetActionPos(0.400000006f);
                }
                g_attackKey = 1;
            }
            break;
        default:
            break;
    }
}

void CBOARDING_PLAYER::OnKeyUp(int key)
{
    switch (key)
    {
        case 30:
        case 31:
        case 32:
        case 33:
            g_blockKey = 0;
            m_77 = 0;
            m_76 = 0;
            m_75 = 0;
            m_74 = 0;
            break;
        case 34:
            m_7B = 0;
            break;
        case 28:
            g_attackKey = 0;
            m_79 = 0;
            break;
        case 29:
            g_attackKey = 0;
            m_7A = 0;
            break;
        default:
            break;
    }
}
