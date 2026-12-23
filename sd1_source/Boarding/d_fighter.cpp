#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boarding.h"

CBOARDING_FIGHTER::CBOARDING_FIGHTER(CBOARDING_HOOK *hook, PLAYER *player, CBOARDING_HUD *hud)
    : CBOARDING_ACTOR(hook, player, hud)
{
    float attackFactor = (float)player->GetStat(6) * 0.111111112f;
    float blockAttackFactor = (float)player->GetStat(6) * 0.111111112f;
    player->GetStat(7);
    float skill3Factor = (float)player->GetStat(3) * 0.111111112f;

    for (int i = 0; i < 4; ++i)
        m_attackWeights[i] = (float)rand() * 0.000015259255f + 0.5f;

    float attackFactorFifth = attackFactor * 0.2f;
    float cooldownRaw =
        (float)rand() * ((attackFactorFifth + 0.1f) * 0.000030518509f) + attackFactor * 0.300000012f + 0.150000006f;
    m_attackCooldownFactor = cooldownRaw;
    if (cooldownRaw > 1.0f)
        m_attackCooldownFactor = 1.0f;
    m_attackCooldownFactor = 1.0f - m_attackCooldownFactor;

    float attackFactorTenth = attackFactor * 0.1f;
    float attackWeightMaxRaw =
        (float)rand() * ((attackFactorTenth + 0.0500000007f) * 0.000030518509f) + attackFactorFifth + 0.0299999993f;
    m_attackWeightMax = attackWeightMaxRaw;
    if (attackWeightMaxRaw > 0.5f)
        m_attackWeightMax = 0.5f;
    m_attackWeightMin = ((float)rand() * 0.000012207404f + 0.5f) * m_attackWeightMax;

    float specialChanceRaw =
        (float)rand() * (((skill3Factor + 1.0f) * 0.0500000007f + attackFactorTenth) * 0.000030518509f)
        + 0.00999999978f;
    m_specialChance = specialChanceRaw;
    if (specialChanceRaw > 0.300000012f)
        m_specialChance = 0.300000012f;

    for (int j = 0; j < 4; ++j)
        m_blockWeights[j] = (float)rand() * 0.000015259255f + 0.5f;

    float blockWeightRange = (attackFactor + 1.0f) * 0.0299999993f;
    float blockWeightMaxRaw = (float)rand() * (blockWeightRange * 0.000030518509f) + blockAttackFactor * 0.0500000007f
                              + attackFactor * 0.119999997f + 0.730000019f;
    m_blockWeightMax = blockWeightMaxRaw;
    if (blockWeightMaxRaw > 1.0f)
        m_blockWeightMax = 1.0f;
    float blockWeightMinRaw = ((float)rand() * 0.00000915555302f + 0.600000024f) * m_blockWeightMax + attackFactorTenth;
    m_blockWeightMin = blockWeightMinRaw;
    float blockWeightMinLimit = m_blockWeightMax - 0.0500000007f;
    if (blockWeightMinRaw > blockWeightMinLimit)
        m_blockWeightMin = blockWeightMinLimit;

    for (int k = 0; k < 4; ++k)
        m_parryWeights[k] = (float)rand() * 0.000015259255f + 0.5f;

    float parryWeightMaxRaw = skill3Factor * 0.0299999993f + attackFactorTenth + 0.0599999987f;
    m_parryWeightMax = parryWeightMaxRaw;
    if (parryWeightMaxRaw > 0.999000013f)
        m_parryWeightMax = 0.999000013f;
    int randomValue = rand();
    m_parryWeightMin = ((float)randomValue * 0.00000610370216f + 0.699999988f) * m_parryWeightMax;

    ClampWeights(m_attackWeights, m_attackWeightMax, m_attackWeightMin);
    ClampWeights(m_blockWeights, m_blockWeightMax, m_blockWeightMin);
    ClampWeights(m_parryWeights, m_parryWeightMax, m_parryWeightMin);

    char *stepSound;
    if (g_boarding->IsFort())
        stepSound = g_strStoneStepRight;
    else
    {
        stepSound = g_strWoodStepRight;
        m_stepSound = g_strWoodStepRight;
    }
    m_stepSound = stepSound;
    m_canAct = 1;
    m_attackPowerThreshold = 0.600000024f;
    m_specialPowerThreshold = 0.699999988f;
    m_attackCooldown = 0.0f;
}

CBOARDING_FIGHTER::~CBOARDING_FIGHTER()
{
}

void CBOARDING_FIGHTER::SetOpponent(CBOARDING_ACTOR *opponent)
{
    CBOARDING_ACTOR::SetOpponent(opponent);
    float parryWeightMaxRaw = (m_attackSkill - opponent->m_attackSkill + 1.0f) * 0.300000012f;
    m_parryWeightMax = parryWeightMaxRaw;
    if (m_parryWeightMax > 0.999000013f)
        m_parryWeightMax = 0.999000013f;
    if (m_parryWeightMax < 0.0f)
        m_parryWeightMax = 0.0f;
    m_parryWeightMin = ((float)rand() * 6.10370216e-06f + 0.699999988f) * m_parryWeightMax;
    ClampWeights(m_parryWeights, m_parryWeightMax, m_parryWeightMin);
}

void CBOARDING_FIGHTER::OnEvent(int type, int id, char flag)
{
    CBOARDING_ACTOR::OnEvent(type, id, flag);

    switch (type)
    {
        case 2:
            switch (id)
            {
                case BRD_ACTION_HIT_2:
                    AttackHit(0);
                    break;
                case BRD_ACTION_HIT_1:
                    AttackHit(1);
                    break;
                case BRD_ACTION_HIT_3:
                    AttackHit(2);
                    break;
                case BRD_ACTION_HIT_4:
                    AttackHit(3);
                    break;
                case BRD_ACTION_BLOCK_2:
                    AdjustWeights(m_attackWeights, 0, 0.949999988f);
                    ClampWeights(m_attackWeights, m_attackWeightMax, m_attackWeightMin);
                    break;
                case BRD_ACTION_BLOCK_1:
                    AdjustWeights(m_attackWeights, 1, 0.949999988f);
                    ClampWeights(m_attackWeights, m_attackWeightMax, m_attackWeightMin);
                    break;
                case BRD_ACTION_BLOCK_3:
                    AdjustWeights(m_attackWeights, 2, 0.949999988f);
                    ClampWeights(m_attackWeights, m_attackWeightMax, m_attackWeightMin);
                    break;
                case BRD_ACTION_BLOCK_4:
                    AdjustWeights(m_attackWeights, 3, 0.949999988f);
                    ClampWeights(m_attackWeights, m_attackWeightMax, m_attackWeightMin);
                    break;
                default:
                    break;
            }
            break;
        default:
            break;
    }
}

void CBOARDING_FIGHTER::Update(float delta)
{
    if (m_power < m_attackPowerThreshold)
    {
        if (!m_canAct)
            return;
        if (m_power < 0.2f)
        {
            float thresholdRaw = ((float)rand() * 0.600000024f + 0.5f) * 0.600000024f;
            m_attackPowerThreshold = thresholdRaw;
            if (thresholdRaw > 0.600000024f)
                m_attackPowerThreshold = 0.600000024f;
            if (m_attackPowerThreshold <= 0.2f)
                m_attackPowerThreshold = 0.210000008f;
            m_canAct = 0;
        }
    }
    else
    {
        m_canAct = 1;
    }

    if (m_canAct)
    {
        CBOARDING_ACTOR *opponent = m_opponent;
        if (opponent)
        {
            if ((opponent->GetCurrentActionId() < BRD_ACTION_HIT_2
                 || m_opponent->GetCurrentActionId() > BRD_ACTION_TURN_RIGHT_ATTACK_4)
                && GetCurrentActionId() < BRD_ACTION_HIT_2 && !m_stopped)
            {
                if (m_attackCooldown <= 0.0f)
                {
                    if (m_followUpAttack)
                    {
                        int bestIndex = 0;
                        int weightIndex = 1;
                        float *weightPtr = &m_attackWeights[1];
                        float *best = &m_attackWeights[0];
                        do
                        {
                            if (*best < *weightPtr)
                            {
                                bestIndex = weightIndex;
                                best = weightPtr;
                            }
                            ++weightIndex;
                            ++weightPtr;
                        } while (weightIndex < 4);
                        ChooseAttack(bestIndex);
                        m_followUpAttack = 0;
                    }
                    else
                    {
                        int attackIndex = 0;
                        float *weightPtr = m_attackWeights;
                        do
                        {
                            float weight = *weightPtr;
                            if ((float)rand() * 0.000030518509f <= weight)
                            {
                                if (m_followUpAttack || (float)rand() * 0.000030518509f > m_specialChance)
                                    ChooseAttack(attackIndex);
                                else
                                    ChooseSpecial(attackIndex);
                            }
                            ++attackIndex;
                            ++weightPtr;
                        } while (attackIndex < 4);
                        m_followUpAttack = 0;
                    }
                }
                else
                {
                    m_attackCooldown = m_attackCooldown - delta;
                }
            }
        }
    }
}

void CBOARDING_FIGHTER::ChooseSpecial(int index)
{
    if (m_power < m_specialPowerThreshold)
        return;
    float specialThresholdRaw = ((float)rand() * 0.5f + 0.699999988f) * 0.699999988f;
    m_specialPowerThreshold = specialThresholdRaw;
    if (specialThresholdRaw > 0.699999988f)
        m_specialPowerThreshold = 0.699999988f;
    if (m_specialPowerThreshold <= 0.699999988f)
        m_specialPowerThreshold = 0.71f;
    AdjustWeights(m_attackWeights, index, 0.5f);
    ClampWeights(m_attackWeights, m_attackWeightMax, m_attackWeightMin);
    StartAction(index + BRD_ACTION_HIT_2, 0.0f, 0.200000003f, 1);
    m_followUpAttack = ((rand() & 3) != 0);
}

void CBOARDING_FIGHTER::ChooseAttack(int index)
{
    if (m_power < 0.2f)
        return;
    StartAction(index + BRD_ACTION_HIT_2, 0.0f, 0.5f, 4);
    m_followUpAttack = 0;
    SetActionPos(0.449999988f);
    m_attackCooldown = ((float)rand() * 0.000015259255f + 0.899999976f) * m_attackCooldownFactor * 0.2f;
}

void CBOARDING_FIGHTER::AttackHit(int index)
{
    if (m_stopped)
        return;
    if (!m_opponent)
        return;
    if (GetCurrentActionId() >= BRD_ACTION_HIT_2 && GetActionTimeToEnd() > 0.0500000007f)
        return;

    if (m_opponent->m_actionFlags & 1)
    {
        float parryChance = m_parryWeights[index];
        int randomValue = rand();
        byte blocked = (float)randomValue * 3.05185094e-05f <= parryChance;
        AdjustWeights(m_parryWeights, index, 1.10000002f);
        ClampWeights(m_parryWeights, m_parryWeightMax, m_parryWeightMin);
        if (blocked)
            return;
    }

    float blockChance = m_blockWeights[index];
    int randomValue2 = rand();
    if ((float)randomValue2 * 3.05185094e-05f <= blockChance)
    {
        StartAction(index + BRD_ACTION_BLOCK_2, 0.333333343f, 1.0f, 0);
        SetActionPos(0.400000006f);
    }
    AdjustWeights(m_blockWeights, index, 1.02999997f);
    ClampWeights(m_blockWeights, m_blockWeightMax, m_blockWeightMin);
}

void CBOARDING_FIGHTER::OnHit(char flag)
{
    CBOARDING_ACTOR::OnHit(flag);
    if (flag == 0)
    {
        m_attackPowerThreshold = m_attackPowerThreshold * 0.930000007f;
        m_specialPowerThreshold = m_specialPowerThreshold * 0.930000007f;
    }
    else
    {
        m_attackPowerThreshold = m_attackPowerThreshold * 0.99000001f;
        m_specialPowerThreshold = m_specialPowerThreshold * 0.99000001f;
    }
}
