#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boarding.h"

CBOARDING_FIGHTER::CBOARDING_FIGHTER(CBOARDING_HOOK * hook, PLAYER * player,
                                     CBOARDING_HUD * hud)
    : CBOARDING_ACTOR(hook, player, hud)
{
    float v25 = (float)player->GetStat(6) * 0.111111112f;
    float v22 = (float)player->GetStat(6) * 0.111111112f;
    player->GetStat(7);
    float v21 = (float)player->GetStat(3) * 0.111111112f;

    for (int i = 0; i < 4; ++i)
        m_w1[i] = (float)rand() * 0.000015259255f + 0.5f;

    float v23 = v25 * 0.2f;
    float v7 = (float)rand() * ((v23 + 0.1f) * 0.000030518509f) +
               v25 * 0.300000012f + 0.150000006f;
    m_84 = v7;
    if (v7 > 1.0f)
        m_84 = 1.0f;
    m_84 = 1.0f - m_84;

    float v24 = v25 * 0.1f;
    float v8 = (float)rand() * ((v24 + 0.0500000007f) * 0.000030518509f) +
               v23 + 0.0299999993f;
    m_88 = v8;
    if (v8 > 0.5f)
        m_88 = 0.5f;
    m_8C = ((float)rand() * 0.000012207404f + 0.5f) * m_88;

    float v9 = (float)rand() *
               (((v21 + 1.0f) * 0.0500000007f + v24) * 0.000030518509f) +
               0.00999999978f;
    m_90 = v9;
    if (v9 > 0.300000012f)
        m_90 = 0.300000012f;

    for (int j = 0; j < 4; ++j)
        m_w2[j] = (float)rand() * 0.000015259255f + 0.5f;

    float v12 = (float)rand() *
                ((v25 + 1.0f) * 0.0299999993f * 0.000030518509f) +
                v22 * 0.0500000007f + v25 * 0.119999997f + 0.730000019f;
    m_A8 = v12;
    if (v12 > 1.0f)
        m_A8 = 1.0f;
    float v13 = ((float)rand() * 0.00000915555302f + 0.600000024f) * m_A8 +
                v24;
    m_AC = v13;
    float v26 = m_A8 - 0.0500000007f;
    if (v13 > v26)
        m_AC = v26;

    for (int k = 0; k < 4; ++k)
        m_w3[k] = (float)rand() * 0.000015259255f + 0.5f;

    float v16 = v21 * 0.0299999993f + v24 + 0.0599999987f;
    m_C0 = v16;
    if (v16 > 0.999000013f)
        m_C0 = 0.999000013f;
    int v27 = rand();
    m_C4 = ((float)v27 * 0.00000610370216f + 0.699999988f) * m_C0;

    ClampWeights(m_w1, m_88, m_8C);
    ClampWeights(m_w2, m_A8, m_AC);
    ClampWeights(m_w3, m_C0, m_C4);

    m_04 = g_boarding->IsFort() ? aStonestepr : aWoodstepr;
    m_95 = 1;
    m_C8 = 0.600000024f;
    m_CC = 0.699999988f;
    m_D0 = 0.0f;
}

CBOARDING_FIGHTER::~CBOARDING_FIGHTER()
{
}

void CBOARDING_FIGHTER::SetOpponent(CBOARDING_ACTOR * opponent)
{
    CBOARDING_ACTOR::SetOpponent(opponent);
    float v = (m_48 - opponent->m_48 + 1.0f) * 0.300000012f;
    m_C0 = v;
    if (m_C0 > 0.999000013f)
        m_C0 = 0.999000013f;
    if (m_C0 < 0.0f)
        m_C0 = 0.0f;
    m_C4 = ((float)rand() * 6.10370216e-06f + 0.699999988f) * m_C0;
    ClampWeights(m_w3, m_C0, m_C4);
}

void CBOARDING_FIGHTER::OnEvent(int type, int id, char flag)
{
    CBOARDING_ACTOR::OnEvent(type, id, flag);
    if (type != 2)
        return;

    switch (id)
    {
    case 0x65:
        AttackHit(0);
        break;
    case 0x66:
        AttackHit(1);
        break;
    case 0x67:
        AttackHit(2);
        break;
    case 0x68:
        AttackHit(3);
        break;
    case 0x6D:
        AdjustWeights(m_w1, 0, 0.949999988f);
        ClampWeights(m_w1, m_88, m_8C);
        break;
    case 0x6E:
        AdjustWeights(m_w1, 1, 0.949999988f);
        ClampWeights(m_w1, m_88, m_8C);
        break;
    case 0x6F:
        AdjustWeights(m_w1, 2, 0.949999988f);
        ClampWeights(m_w1, m_88, m_8C);
        break;
    case 0x70:
        AdjustWeights(m_w1, 3, 0.949999988f);
        ClampWeights(m_w1, m_88, m_8C);
        break;
    default:
        break;
    }
}

void CBOARDING_FIGHTER::Update(float delta)
{
    if (m_38 < m_C8)
    {
        if (!m_95)
            return;
        if (m_38 < 0.2f)
        {
            float v3 = ((float)rand() * 0.600000024f + 0.5f) * 0.600000024f;
            m_C8 = v3;
            if (v3 > 0.600000024f)
                m_C8 = 0.600000024f;
            if (m_C8 <= 0.2f)
                m_C8 = 0.210000008f;
            m_95 = 0;
        }
    }
    else
    {
        m_95 = 1;
    }

    if (m_95)
    {
        CBOARDING_ACTOR * v4 = m_0C;
        if (v4)
        {
            if ((v4->GetCurrentActionId() < 0x65 ||
                 m_0C->GetCurrentActionId() > 0x6C) &&
                GetCurrentActionId() < 0x65 && !m_5C)
            {
                if (m_D0 <= 0.0f)
                {
                    if (m_94)
                    {
                        int v7 = 0;
                        int v8 = 1;
                        float * v10 = &m_w1[1];
                        float * best = &m_w1[0];
                        do
                        {
                            if (*best < *v10)
                            {
                                v7 = v8;
                                best = v10;
                            }
                            ++v8;
                            ++v10;
                        } while (v8 < 4);
                        ChooseAttack(v7);
                        m_94 = 0;
                    }
                    else
                    {
                        int v5 = 0;
                        float * v6 = m_w1;
                        do
                        {
                            float v11 = *v6;
                            if ((float)rand() * 0.000030518509f <= v11)
                            {
                                if (m_94 ||
                                    (float)rand() * 0.000030518509f > m_90)
                                    ChooseAttack(v5);
                                else
                                    ChooseSpecial(v5);
                            }
                            ++v5;
                            ++v6;
                        } while (v5 < 4);
                        m_94 = 0;
                    }
                }
                else
                {
                    m_D0 = m_D0 - delta;
                }
            }
        }
    }
}

void CBOARDING_FIGHTER::ChooseSpecial(int index)
{
    if (m_38 < m_CC)
        return;
    float v = ((float)rand() * 0.5f + 0.699999988f) * 0.699999988f;
    m_CC = v;
    if (v > 0.699999988f)
        m_CC = 0.699999988f;
    if (m_CC <= 0.699999988f)
        m_CC = 0.710000038f;
    AdjustWeights(m_w1, index, 0.5f);
    ClampWeights(m_w1, m_88, m_8C);
    StartAction(index + 0x65, 0.0f, 0.200000003f, 1);
    m_94 = ((rand() & 3) != 0);
}

void CBOARDING_FIGHTER::ChooseAttack(int index)
{
    if (m_38 < 0.2f)
        return;
    StartAction(index + 0x65, 0.0f, 0.5f, 4);
    m_94 = 0;
    SetActionPos(0.449999988f);
    m_D0 = ((float)rand() * 0.000015259255f + 0.899999976f) * m_84 * 0.2f;
}

void CBOARDING_FIGHTER::AttackHit(int index)
{
    if (m_5C)
        return;
    CBOARDING_ACTOR * opponent = m_0C;
    if (!opponent)
        return;
    if (GetCurrentActionId() >= 0x65 && GetActionPos2() > 0.0500000007f)
        return;

    if (opponent->m_34 & 1)
    {
        float prob = m_w3[index];
        int r = rand();
        byte blocked = (float)r * 3.05185094e-05f <= prob;
        AdjustWeights(m_w3, index, 1.10000002f);
        ClampWeights(m_w3, m_C0, m_C4);
        if (blocked)
            return;
    }

    float prob2 = m_w2[index];
    int r2 = rand();
    if ((float)r2 * 3.05185094e-05f <= prob2)
    {
        StartAction(index + 0x6D, 0.333333343f, 1.0f, 0);
        SetActionPos(0.400000006f);
    }
    AdjustWeights(m_w2, index, 1.02999997f);
    ClampWeights(m_w2, m_A8, m_AC);
}

void CBOARDING_FIGHTER::OnHit(char flag)
{
    CBOARDING_ACTOR::OnHit(flag);
    if (flag == 0)
    {
        m_C8 = m_C8 * 0.930000007f;
        m_CC = m_CC * 0.930000007f;
    }
    else
    {
        m_C8 = m_C8 * 0.99000001f;
        m_CC = m_CC * 0.99000001f;
    }
}
