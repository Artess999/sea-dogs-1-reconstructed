#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Boarding.h"

int PLAYER::GetStat(int statIndex)
{
    if (statIndex == 9)
        return m_block.m_level;
    if (statIndex < 0 || statIndex >= 9)
        return 1;
    int statValue = m_block.m_stats[statIndex];
    for (int i = 0; i < (int)(sizeof(m_slotBlock.m_slots) / sizeof(m_slotBlock.m_slots[0])); ++i)
    {
        if (m_slotBlock.m_slots[i])
            statValue += m_slotBlock.m_slots[i]->m_block.m_stats[statIndex];
    }
    statValue -= m_block.m_level;
    if (statValue < 0)
        statValue = 0;
    return statValue;
}

int __stdcall BoardingStrHash(const char *text)
{
    int hash = 0;
    for (int index = 0; text[index]; ++index)
    {
        hash += text[index];
        hash += hash << index;
    }
    return hash;
}

dword KEY_TABLE::Find(dword type, dword code)
{
    for (int i = 0; i < (int)(sizeof(m_entries) / sizeof(m_entries[0])); ++i)
    {
        if (m_entries[i].m_type == type && (m_entries[i].code1 == code || m_entries[i].code2 == code))
            return i;
    }
    return -1;
}

CActorController::CActorController(CBOARDING_HOOK *hook, PLAYER *player, CBOARDING_HUD *hud)
{
    m_player = player;
    m_invCrew = (float)player->m_ship.m_crewCur;
    if (m_invCrew < 1.0f)
        m_invCrew = 1.0f;
    m_invCrew = 1.0f / m_invCrew;
    m_hud = hud;
    m_attackSkill = (float)player->GetStat(6) * 0.111111112f;
    m_damageTakenScale = 1.0f - (float)player->GetStat(7) * 0.055555556f;
    if (m_damageTakenScale < 0.349999994f)
        m_damageTakenScale = 0.349999994f;
    m_actions = 0;
    m_actionCount = 0;
    m_opponent = 0;
    m_deathStarted = 0;
    m_dying = 0;
    m_stepSound = 0;
    m_minAttackPower = 0;
    m_maxAttackPower = 0;
    m_minBlockPower = 0;
    m_maxBlockPower = 0;
    m_hook = hook;
    m_currentAction = -1;
    m_power = 1.0f;
    m_powerRegen = 0.035f;
    m_health = 1.0f;
    m_lastDamage = 0.1f;
    m_stopped = 1;
    m_energyLevel = 1.0f;
}

CActorController::~CActorController()
{
    if (m_actions)
        operator delete(m_actions);
}

void CActorController::SetOpponent(CActorController *opponent)
{
    m_opponent = opponent;
    float value = (m_attackSkill - opponent->m_attackSkill) * 0.0299999993f
                  + (m_attackSkill * 9.0f + 1.0f) * 0.00319999992f + m_powerRegen;
    m_powerRegen = value;
    if (value < 0.00999999978f)
        m_powerRegen = 0.00999999978f;
}

int CActorController::FindAction(int id)
{
    for (int i = 0; i < m_actionCount; ++i)
    {
        if (m_actions[i].id == (dword)id)
            return i;
    }
    return -1;
}

#pragma optimize("aw", off)

byte CActorController::StartAction(int id, float delay, float hitFraction, dword flags)
{
    int index = FindAction(id);
    if (index != -1)
    {
        if ((float)fabs(m_actions[index].end_action - m_actions[index].start_action) * m_actions[index].power > m_power)
            return 0;
    }

    if (m_currentAction != -1)
        StopAction();
    m_currentAction = index;
    if (id == 0)
    {
        m_currentAction = -1;
        return 1;
    }

    if (delay > 0.0f)
        m_startDelay = delay;
    else
        m_startDelay = 0.0f;

    m_actionFlags = flags & 0xFFFF;
    BRD_ACTION_ENTRY *entry = &m_actions[index];
    if (entry->start_action < entry->end_action)
    {
        m_actionStart = entry->start_action;
        m_actionEnd = entry->end_action;
        m_hitPos = (entry->end_action - entry->start_action) * hitFraction + entry->start_action;
    }
    else
    {
        m_actionStart = entry->end_action;
        m_actionEnd = entry->start_action;
        m_hitPos = (entry->end_action - entry->start_action) * (1.0f - hitFraction) + entry->start_action;
        m_actionFlags ^= 2;
    }

    if (m_actionFlags & 1)
        m_actionEnd = m_hitPos;
    m_actionPos = (flags & 8) ? m_hitPos : ((m_actionFlags & 2) ? m_actionEnd : m_actionStart);

    OnEvent(BRD_EVENT_ACTION_START_SELF, id, 1);
    if (m_opponent)
        m_opponent->OnEvent(BRD_EVENT_ACTION_START_OPPONENT, id, 1);
    m_eventPos = 1000000.0f;
    return 1;
}

#pragma optimize("", on)

void CActorController::SetActionPos(float progress)
{
    m_eventPos = (m_actionEnd - m_actionStart) * progress + m_actionStart;
}

void CActorController::StopAction()
{
    dword id = 0;
    if (m_currentAction != -1)
        id = m_actions[m_currentAction].id;
    m_currentAction = -1;
    if (m_opponent)
        m_opponent->OnEvent(BRD_EVENT_ACTION_STOP_OPPONENT, (int)id, 0);
    OnEvent(BRD_EVENT_ACTION_STOP_SELF, (int)id, 0);
}

int CActorController::GetCurrentActionId()
{
    if (m_currentAction == -1)
        return 0;
    return (int)m_actions[m_currentAction].id;
}

float CActorController::GetActionDuration()
{
    if (m_currentAction == -1)
        return 0.0f;
    return (float)fabs(m_actions[m_currentAction].end_action - m_actions[m_currentAction].start_action);
}

float CActorController::GetActionPos()
{
    if (m_currentAction == -1)
        return 0.0f;
    return (float)fabs(m_actions[m_currentAction].start_action - m_actionPos);
}

float CActorController::GetActionTimeToEnd()
{
    if (m_currentAction == -1)
        return 0.0f;
    return (float)fabs((m_actions[m_currentAction].end_action - m_actionPos) / m_actions[m_currentAction].speed);
}

void CActorController::UpdateHud()
{
    if (m_power >= m_maxAttackPower)
    {
        m_hud->SetPower(m_power, 0);
        return;
    }
    if (m_power >= m_minAttackPower)
    {
        m_hud->SetPower(m_power, 1);
        return;
    }
    if (m_power >= m_maxBlockPower)
    {
        m_hud->SetPower(m_power, 2);
        return;
    }
    if (m_power >= m_minBlockPower)
    {
        m_hud->SetPower(m_power, 3);
        return;
    }
    m_hud->SetPower(m_power, 4);
}

void CActorController::PlayHook()
{
    m_hook->SetAnimationPosition(m_actionPos);
}

static inline void MoveActionPos(float &pos, const BRD_ACTION_ENTRY *entry, float stepTime)
{
    pos = stepTime * entry->speed + pos;
}

static inline void ReverseActionPos(float &pos, const BRD_ACTION_ENTRY *entry, float stepTime)
{
    pos = pos - stepTime * entry->speed;
}

static inline void SpendActionPower(float &power, const BRD_ACTION_ENTRY *entry, float stepTime)
{
    power = power - (entry->power * entry->speed) * stepTime;
    if (power < 0.0f)
        power = 0.0f;
}

void CActorController::Advance(float delta)
{
    m_hud->SetAlpha(m_energyLevel);
    Update(delta);

    if (!m_dying && m_currentAction == -1)
    {
        if (rand() & 1)
            StartAction(BRD_ACTION_PAUSE_1, 0.0f, 1.0f, 0);
        else if (rand() & 7)
            StartAction(BRD_ACTION_PAUSE_2, 0.0f, 1.0f, 0);
        else
            StartAction(BRD_ACTION_PAUSE_3, 0.0f, 1.0f, 0);
    }

    if (m_health > 0.0f)
        m_power = m_powerRegen * m_energyLevel * delta + m_power;
    else
        m_power = m_power - delta * 0.1f;
    if (m_power > 1.0f)
        m_power = 1.0f;
    if (m_power < 0.0f)
        m_power = 0.0f;

    int index = m_currentAction;
    if (index == -1)
    {
        UpdateHud();
        return;
    }
    if (m_startDelay > 0.0f)
    {
        m_startDelay = m_startDelay - delta;
        return;
    }

    float stepTime = delta - m_startDelay;
    dword flags = m_actionFlags;
    m_startDelay = 0.0f;

    if ((flags & 2) == 0)
    {
        if ((flags & 1) == 0)
        {
            if (m_actionPos >= m_actionEnd)
            {
                StopAction();
                UpdateHud();
                return;
            }
            BRD_ACTION_ENTRY *entry = &m_actions[index];
            MoveActionPos(m_actionPos, entry, stepTime);
            SpendActionPower(m_power, entry, stepTime);
            if (m_actionPos > m_actionEnd)
                m_actionPos = m_actionEnd;
            if ((flags & 4) && !(flags & 0x20000) && m_actionPos >= m_hitPos)
            {
                m_actionFlags = flags | 0x20000;
                OnEvent(BRD_EVENT_HIT, (int)entry->id, 0);
            }
            if (m_actionPos >= m_eventPos)
            {
                OnEvent(BRD_EVENT_ACTION_MARKER, (int)m_actions[m_currentAction].id, 0);
                m_eventPos = 1000000.0f;
                UpdateHud();
                return;
            }
        }
        else
        {
            if (!(flags & 0x10000))
            {
                BRD_ACTION_ENTRY *entry = &m_actions[index];
                MoveActionPos(m_actionPos, entry, stepTime);
                SpendActionPower(m_power, entry, stepTime);
                if (m_actionPos >= m_actionEnd)
                {
                    m_actionPos = m_actionEnd;
                    m_actionFlags = flags | 0x10000;
                    UpdateHud();
                    return;
                }
            }
            else
            {
                if (m_actionPos <= m_actionStart)
                {
                    StopAction();
                    UpdateHud();
                    return;
                }
                BRD_ACTION_ENTRY *entry = &m_actions[index];
                ReverseActionPos(m_actionPos, entry, stepTime);
                SpendActionPower(m_power, entry, stepTime);
                if (m_actionPos < m_actionStart)
                {
                    m_actionPos = m_actionStart;
                    UpdateHud();
                    return;
                }
            }
        }
    }
    else if ((flags & 1) == 0)
    {
        if (m_actionPos <= m_actionStart)
        {
            StopAction();
            UpdateHud();
            return;
        }
        BRD_ACTION_ENTRY *entry = &m_actions[index];
        ReverseActionPos(m_actionPos, entry, stepTime);
        SpendActionPower(m_power, entry, stepTime);
        if (m_actionPos < m_actionStart)
            m_actionPos = m_actionStart;
        if ((flags & 4) && !(flags & 0x20000) && m_actionPos <= m_hitPos)
        {
            m_actionFlags = flags | 0x20000;
            OnEvent(BRD_EVENT_HIT, (int)entry->id, 0);
        }
        if (m_actionPos <= m_eventPos)
        {
            OnEvent(BRD_EVENT_ACTION_MARKER, (int)m_actions[m_currentAction].id, 0);
            m_eventPos = -1000000.0f;
            UpdateHud();
            return;
        }
    }
    else
    {
        if (!(flags & 0x10000))
        {
            BRD_ACTION_ENTRY *entry = &m_actions[index];
            ReverseActionPos(m_actionPos, entry, stepTime);
            SpendActionPower(m_power, entry, stepTime);
            if (m_actionPos <= m_actionStart)
            {
                m_actionPos = m_actionStart;
                m_actionFlags = flags | 0x10000;
                UpdateHud();
                return;
            }
        }
        else
        {
            if (m_actionPos >= m_actionEnd)
            {
                StopAction();
                UpdateHud();
                return;
            }
            BRD_ACTION_ENTRY *entry = &m_actions[index];
            MoveActionPos(m_actionPos, entry, stepTime);
            SpendActionPower(m_power, entry, stepTime);
            if (m_actionPos > m_actionEnd)
                m_actionPos = m_actionEnd;
        }
    }
    UpdateHud();
}

float CActorController::CalcDamage()
{
    float opponentAttack = m_opponent->m_attackSkill * 9.0f + 1.0f;
    float ownAttack = m_attackSkill * 9.0f + 1.0f;
    if (opponentAttack < 1.0f)
        opponentAttack = 1.0f;
    if (ownAttack < 1.0f)
        ownAttack = 1.0f;
    int randomValue = rand();
    float damage = (((float)randomValue * 6.10370189e-05f - 1.0f) + (float)m_opponent->m_player->m_ship.m_crewCur)
                   * opponentAttack * 0.1f / ownAttack;
    if (damage < 0.5f)
        damage = 0.5f;
    return m_invCrew * m_damageTakenScale * damage;
}

void CActorController::OnEvent(int type, int id, char eventFlags)
{
    float ratio;

    switch (type)
    {
        case BRD_EVENT_ACTION_STOP_SELF:
            if (eventFlags & 1)
                return;

            if (id == BRD_ACTION_HIT_1 || id == BRD_ACTION_HIT_3 || id == BRD_ACTION_TO_ATTACK_POS
                || (id >= BRD_ACTION_BLOCK_2 && id <= BRD_ACTION_BLOCK_4))
            {
                g_boarding->OnInvoke((void *)m_stepSound);
            }

            if (!m_dying)
            {
                if (rand() & 1)
                {
                    StartAction(BRD_ACTION_PAUSE_1, 0.0f, 1.0f, 0);
                    return;
                }
                else if (rand() & 7)
                {
                    StartAction(BRD_ACTION_PAUSE_2, 0.0f, 1.0f, 0);
                    return;
                }
                else
                {
                    StartAction(BRD_ACTION_PAUSE_3, 0.0f, 1.0f, 0);
                    return;
                }
            }
            if (m_health <= 0.0f)
            {
                if (!m_deathStarted)
                {
                    m_deathStarted = 1;
                    int deathId = (rand() & 1) ? BRD_ACTION_DEATH_1 : BRD_ACTION_DEATH_2;
                    StartAction(deathId, 0.0f, 1.0f, 0);
                    g_boarding->OnInvoke((void *)"death");
                    ratio = deathId == BRD_ACTION_DEATH_1 ? 0.800000012f : 0.699999988f;
                    SetActionPos(ratio);
                }
                if (id >= BRD_ACTION_DEATH_1 && id <= BRD_ACTION_DEATH_2 && m_opponent)
                {
                    m_opponent->m_dying = 1;
                    m_opponent->StartAction(BRD_ACTION_TO_ATTACK_POS, 0.0f, 0.400000006f, 6);
                }
            }
            return;

        case BRD_EVENT_HIT:
            switch (id)
            {
                case BRD_ACTION_TO_ATTACK_POS:
                    if (m_actionFlags & 2)
                        g_boarding->OnActorSide(0, this);
                    else
                        g_boarding->OnActorSide(1, this);
                    return;
                case BRD_ACTION_HIT_1:
                case BRD_ACTION_HIT_3:
                    g_boarding->OnInvoke((void *)m_stepSound);
                case BRD_ACTION_HIT_2:
                case BRD_ACTION_HIT_4:
                {
                    if (m_opponent)
                    {
                        CActorController *opponent = m_opponent;
                        ratio = opponent->GetActionPos() / opponent->GetActionDuration();
                        if (m_opponent->GetCurrentActionId() == id + 8 && ratio > 0.1f && ratio < 0.5f)
                        {
                            g_boarding->OnInvoke((void *)"block");
                            m_opponent->OnHit(1);
                            return;
                        }
                        if (m_opponent->GetCurrentActionId() < BRD_ACTION_HIT_2)
                            m_opponent->StartAction(id + 4, 0.0f, 0.699999988f, 8);
                        m_opponent->OnHit(0);
                        g_boarding->OnInvoke((void *)"pain");
                    }
                    if (eventFlags)
                        return;
                    return;
                }
                default:
                    break;
            }
            break;

        case BRD_EVENT_ACTION_MARKER:
            if (id >= BRD_ACTION_BLOCK_2 && id <= BRD_ACTION_BLOCK_4)
                g_boarding->OnInvoke((void *)m_stepSound);
            if (id >= BRD_ACTION_HIT_2 && id <= BRD_ACTION_TURN_RIGHT_ATTACK_4)
                g_boarding->OnInvoke((void *)"finch");
            if (id >= BRD_ACTION_DEATH_1 && id <= BRD_ACTION_DEATH_2)
                g_boarding->OnInvoke((void *)"bfall");
            return;
    }
}

void CActorController::OnHit(char wasBlocked)
{
    if (g_boarding && wasBlocked == 0)
        g_boarding->OnActorEvent(this);

    CActorController *self = this;
    float opponentAttack = self->m_opponent->m_attackSkill * 9.0f + 1.0f;
    float ownAttack = m_attackSkill * 9.0f + 1.0f;
    if (opponentAttack < 1.0f)
        opponentAttack = 1.0f;
    if (ownAttack < 1.0f)
        ownAttack = 1.0f;
    CActorController *opponent = m_opponent;
    int randomValue = rand();
    float damage = (((float)randomValue * 6.10370189e-05f - 1.0f) + (float)opponent->m_player->m_ship.m_crewCur)
                   * opponentAttack * 0.1f / ownAttack;
    if (damage < 0.5f)
        damage = 0.5f;
    if (wasBlocked)
        damage *= 0.1f;
    damage = m_invCrew * m_damageTakenScale * damage;
    m_lastDamage = damage;
    m_health = m_health - damage;
    if (m_health <= 0.0f)
    {
        m_health = 0.0f;
        m_dying = 1;
        m_stopped = 1;
        if (opponent)
            opponent->m_stopped = 1;
        g_boarding->OnActorHit(this);
    }
    m_hud->SetHealth(m_health);
}

void CActorController::Update(float delta)
{
}

void CActorController::OnKeyDown(int key)
{
}

void CActorController::OnKeyUp(int key)
{
}

void CActorController::AdjustWeights(float *weights, int index, float factor)
{
    float scale = 0.2f / factor;
    for (int i = 0; i < 4; ++i)
    {
        if (i != index)
            weights[i] *= scale;
    }
    weights[index] *= factor;
}

void CActorController::ClampWeights(float *weights, float upper, float lower)
{
    for (int i = 0; i < 4; ++i)
    {
        if (weights[i] > upper)
            weights[i] = upper;
        if (weights[i] < lower)
            weights[i] = lower;
    }
}
