#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boarding.h"

CBOARDING_PLAYER::CBOARDING_PLAYER(CBOARDING_HOOK *hook, PLAYER *player, CBOARDING_HUD *hud)
    : CActorController(hook, player, hud)
{
    m_hit4Request = 0;
    m_hit3Request = 0;
    m_hit1Request = 0;
    m_hit2Request = 0;
    m_blockHighRequest = 0;
    m_blockLowRequest = 0;
    m_modifierHeld = 0;
    const char *stepSound;
    if (g_boarding->IsFort())
        stepSound = g_strStoneStepLeft;
    else
    {
        stepSound = g_strWoodStepLeft;
        m_stepSound = g_strWoodStepLeft;
    }
    m_stepSound = stepSound;
}

CBOARDING_PLAYER::~CBOARDING_PLAYER()
{
}

void CBOARDING_PLAYER::Update(float delta)
{
    if (m_stopped)
        return;
    if (GetCurrentActionId() >= BRD_ACTION_HIT_2)
        return;

    if (m_blockLowRequest)
    {
        m_blockLowRequest = 0;
        if (m_opponent)
        {
            int blockIndex = m_opponent->GetCurrentActionId() - BRD_ACTION_HIT_2;
            if (m_opponent->GetCurrentActionId() < BRD_ACTION_HIT_2
                || m_opponent->GetCurrentActionId() > BRD_ACTION_TURN_RIGHT_ATTACK_4)
                blockIndex = rand();
            blockIndex &= 1;
            StartAction(blockIndex + BRD_ACTION_BLOCK_2, 0.0f, 1.0f, 0);
            SetActionPos(0.400000006f);
            return;
        }
    }

    if (m_blockHighRequest)
    {
        m_blockHighRequest = 0;
        if (m_opponent)
        {
            int blockIndex = m_opponent->GetCurrentActionId() - BRD_ACTION_HIT_2;
            if (m_opponent->GetCurrentActionId() < BRD_ACTION_HIT_2
                || m_opponent->GetCurrentActionId() > BRD_ACTION_TURN_RIGHT_ATTACK_4)
                blockIndex = rand();
            blockIndex = (blockIndex & 1) | 2;
            StartAction(blockIndex + BRD_ACTION_BLOCK_2, 0.0f, 1.0f, 0);
            SetActionPos(0.400000006f);
            return;
        }
    }

    if (m_hit2Request)
    {
        if (CheckAction(BRD_ACTION_HIT_2))
        {
            m_hit4Request = 0;
            m_hit3Request = 0;
            m_hit1Request = 0;
            m_hit2Request = 0;
        }
        SetActionPos(0.449999988f);
    }

    if (m_hit1Request)
    {
        if (CheckAction(BRD_ACTION_HIT_1))
        {
            m_hit4Request = 0;
            m_hit3Request = 0;
            m_hit1Request = 0;
            m_hit2Request = 0;
        }
        SetActionPos(0.449999988f);
    }

    if (m_hit3Request)
    {
        if (CheckAction(BRD_ACTION_HIT_3))
        {
            m_hit4Request = 0;
            m_hit3Request = 0;
            m_hit1Request = 0;
            m_hit2Request = 0;
        }
        SetActionPos(0.449999988f);
    }

    if (m_hit4Request)
    {
        if (CheckAction(BRD_ACTION_HIT_4))
        {
            m_hit4Request = 0;
            m_hit3Request = 0;
            m_hit1Request = 0;
            m_hit2Request = 0;
        }
        SetActionPos(0.449999988f);
    }
}

byte CBOARDING_PLAYER::CheckAction(int id)
{
    if (!m_attackModifier)
    {
        if (m_opponent
            && (m_opponent->GetCurrentActionId() < BRD_ACTION_HIT_2
                || m_opponent->GetCurrentActionId() > BRD_ACTION_TURN_RIGHT_ATTACK_4))
        {
            StartAction(id, 0.0f, 0.5f, 4);
            return 1;
        }
        else
        {
            return 0;
        }
    }
    StartAction(id, 0.0f, 0.200000003f, 1);
    return 1;
}

void CBOARDING_PLAYER::OnKeyDown(int key)
{
    bool canStart = false;
    if (g_blockKey == 0)
    {
        if (GetCurrentActionId() < BRD_ACTION_HIT_2)
            canStart = true;
        else
        {
            float pos = GetActionPos();
            float duration = GetActionDuration();
            if (pos / duration < 0.800000012f)
                canStart = false;
            else
                canStart = true;
        }
    }

    switch (key)
    {
        case 32:
            if (canStart)
            {
                m_hit3Request = 0;
                m_hit1Request = 0;
                m_hit2Request = 0;
                m_hit4Request = 1;
                m_attackModifier = m_modifierHeld;
                g_blockKey = 1;
            }
            break;
        case 30:
            if (canStart)
            {
                m_hit4Request = 0;
                m_hit1Request = 0;
                m_hit2Request = 0;
                m_hit3Request = 1;
                m_attackModifier = m_modifierHeld;
                g_blockKey = 1;
            }
            break;
        case 31:
            if (canStart)
            {
                m_hit4Request = 0;
                m_hit3Request = 0;
                m_hit2Request = 0;
                m_hit1Request = 1;
                m_attackModifier = m_modifierHeld;
                g_blockKey = 1;
            }
            break;
        case 33:
            if (canStart)
            {
                m_hit4Request = 0;
                m_hit3Request = 0;
                m_hit1Request = 0;
                m_hit2Request = 1;
                m_attackModifier = m_modifierHeld;
                g_blockKey = 1;
            }
            break;
        case 34:
            m_modifierHeld = 1;
            break;
        case 28:
            m_blockLowRequest = 1;
            if (g_attackKey == 0 && GetCurrentActionId() < BRD_ACTION_HIT_2)
            {
                if (m_opponent)
                {
                    int blockIndex = m_opponent->GetCurrentActionId() - BRD_ACTION_HIT_2;
                    if (m_opponent->GetCurrentActionId() < BRD_ACTION_HIT_2
                        || m_opponent->GetCurrentActionId() > BRD_ACTION_TURN_RIGHT_ATTACK_4)
                        blockIndex = rand();
                    StartAction((blockIndex & 1) + BRD_ACTION_BLOCK_2, 0.0f, 1.0f, 0);
                    SetActionPos(0.400000006f);
                }
                g_attackKey = 1;
            }
            break;
        case 29:
            m_blockHighRequest = 1;
            if (g_attackKey == 0 && GetCurrentActionId() < BRD_ACTION_HIT_2)
            {
                if (m_opponent)
                {
                    int blockIndex = m_opponent->GetCurrentActionId() - BRD_ACTION_HIT_2;
                    if (m_opponent->GetCurrentActionId() < BRD_ACTION_HIT_2
                        || m_opponent->GetCurrentActionId() > BRD_ACTION_TURN_RIGHT_ATTACK_4)
                        blockIndex = rand();
                    StartAction((blockIndex & 1 | 2) + BRD_ACTION_BLOCK_2, 0.0f, 1.0f, 0);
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
            m_hit4Request = 0;
            m_hit3Request = 0;
            m_hit1Request = 0;
            m_hit2Request = 0;
            break;
        case 34:
            m_modifierHeld = 0;
            break;
        case 28:
            g_attackKey = 0;
            m_blockLowRequest = 0;
            break;
        case 29:
            g_attackKey = 0;
            m_blockHighRequest = 0;
            break;
        default:
            break;
    }
}
