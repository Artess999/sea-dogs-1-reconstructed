#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Boarding.h"

int PLAYER::GetStat(int index)
{
    if (index == 9)
        return m_block.m_level;
    if (index < 0 || index >= 9)
        return 1;
    int result = m_block.m_stats[index];
    for (int i = 0; i < 6; ++i)
    {
        if (m_slots[i])
            result += m_slots[i]->m_block.m_stats[index];
    }
    result -= m_block.m_level;
    if (result < 0)
        result = 0;
    return result;
}

int __stdcall BoardingStrHash(const char *s)
{
    int result = 0;
    int v2 = 0;
    char i = s[0];
    while (i)
    {
        result += i;
        result += result << v2;
        i = s[v2 + 1];
        ++v2;
    }
    return result;
}

int CBOARDING_KEY_TABLE::Find(int type, int key)
{
    for (int i = 0; i < 96; ++i)
    {
        if (m_keys[i].type == (dword)type && (m_keys[i].key1 == (dword)key || m_keys[i].key2 == (dword)key))
            return i;
    }
    return -1;
}

CBOARDING_ACTOR::CBOARDING_ACTOR(CBOARDING_HOOK *hook, PLAYER *player, CBOARDING_HUD *hud)
{
    m_70 = player;
    m_54 = (float)player->m_ship.m_crewCur;
    if (m_54 < 1.0f)
        m_54 = 1.0f;
    m_54 = 1.0f / m_54;
    m_08 = hud;
    m_48 = (float)player->GetStat(6) * 0.111111112f;
    m_4C = 1.0f - (float)player->GetStat(7) * 0.055555556f;
    if (m_4C < 0.349999994f)
        m_4C = 0.349999994f;
    m_14 = 0;
    m_18 = 0;
    m_0C = 0;
    m_5D = 0;
    m_5E = 0;
    m_04 = 0;
    m_60 = 0;
    m_64 = 0;
    m_68 = 0;
    m_6C = 0;
    m_10 = hook;
    m_1C = -1;
    m_38 = 1.0f;
    m_3C = 0.035f;
    m_40 = 1.0f;
    m_44 = 0.1f;
    m_5C = 1;
    m_50 = 1.0f;
}

CBOARDING_ACTOR::~CBOARDING_ACTOR()
{
    if (m_14)
        operator delete(m_14);
}

void CBOARDING_ACTOR::SetOpponent(CBOARDING_ACTOR *opponent)
{
    m_0C = opponent;
    float value = (m_48 - opponent->m_48) * 0.0299999993f + (m_48 * 9.0f + 1.0f) * 0.00319999992f + m_3C;
    m_3C = value;
    if (value < 0.00999999978f)
        m_3C = 0.00999999978f;
}

int CBOARDING_ACTOR::FindAction(int id)
{
    for (int i = 0; i < m_18; ++i)
    {
        if (m_14[i].id == (dword)id)
            return i;
    }
    return -1;
}

byte CBOARDING_ACTOR::StartAction(int id, float a3, float a4, dword flags)
{
    int index = FindAction(id);
    if (index != -1)
    {
        float duration = (float)m_14[index].end - m_14[index].start;
        if (duration < 0)
            duration = -duration;
        if (duration * m_14[index].power > m_38)
            return 0;
    }

    if (m_1C != -1)
        StopAction();
    m_1C = index;
    if (id == 0)
    {
        m_1C = -1;
        return 1;
    }

    if (a3 > 0.0f)
        m_2C = a3;
    else
        m_2C = 0.0f;

    BRD_ACTION_ENTRY *entry = &m_14[index];
    m_34 = flags & 0xFFFF;
    if (entry->start < entry->end)
    {
        m_24 = entry->start;
        m_28 = entry->end;
        m_30 = (entry->end - entry->start) * a4 + entry->start;
    }
    else
    {
        m_24 = entry->end;
        m_28 = entry->start;
        m_34 ^= 2;
        m_30 = (entry->end - entry->start) * (1.0f - a4) + entry->start;
    }

    if (m_34 & 1)
        m_28 = m_30;
    if (flags & 8)
        m_20 = m_30;
    else if (m_34 & 2)
        m_20 = m_28;
    else
        m_20 = m_24;

    OnEvent(1, id, 1);
    if (m_0C)
        m_0C->OnEvent(2, id, 1);
    m_58 = 1000000.0f;
    return 1;
}

void CBOARDING_ACTOR::SetActionPos(float t)
{
    m_58 = (m_28 - m_24) * t + m_24;
}

void CBOARDING_ACTOR::StopAction()
{
    dword id = 0;
    if (m_1C != -1)
        id = m_14[m_1C].id;
    m_1C = -1;
    if (m_0C)
        m_0C->OnEvent(4, (int)id, 0);
    OnEvent(3, (int)id, 0);
}

int CBOARDING_ACTOR::GetCurrentActionId()
{
    if (m_1C == -1)
        return 0;
    return (int)m_14[m_1C].id;
}

float CBOARDING_ACTOR::GetActionDuration()
{
    if (m_1C == -1)
        return 0.0f;
    float v = m_14[m_1C].end - m_14[m_1C].start;
    if (v < 0.0f)
        v = -v;
    return v;
}

float CBOARDING_ACTOR::GetActionPos()
{
    if (m_1C == -1)
        return 0.0f;
    float v = m_14[m_1C].start - m_20;
    if (v < 0.0f)
        v = -v;
    return v;
}

float CBOARDING_ACTOR::GetActionPos2()
{
    if (m_1C == -1)
        return 0.0f;
    float v = (m_14[m_1C].end - m_20) / m_14[m_1C].speed;
    if (v < 0.0f)
        v = -v;
    return v;
}

void CBOARDING_ACTOR::UpdateHud()
{
    if (m_38 >= m_64)
    {
        m_08->SetPower(m_38, 0);
        return;
    }
    if (m_38 >= m_60)
    {
        m_08->SetPower(m_38, 1);
        return;
    }
    if (m_38 >= m_6C)
    {
        m_08->SetPower(m_38, 2);
        return;
    }
    if (m_38 < m_68)
        m_08->SetPower(m_38, 4);
    else
        m_08->SetPower(m_38, 3);
}

void CBOARDING_ACTOR::PlayHook()
{
    m_10->v0(m_20);
}

void CBOARDING_ACTOR::Advance(float delta)
{
    m_08->SetAlpha(m_50);
    Update(delta);

    if (!m_5E && m_1C == -1)
    {
        if (rand() & 1)
            StartAction(61, 0.0f, 1.0f, 0);
        else if (rand() & 7)
            StartAction(62, 0.0f, 1.0f, 0);
        else
            StartAction(63, 0.0f, 1.0f, 0);
    }

    if (m_40 <= 0.0f)
        m_38 = m_38 - delta * 0.1f;
    else
        m_38 = m_3C * m_50 * delta + m_38;
    if (m_38 > 1.0f)
        m_38 = 1.0f;
    if (m_38 < 0.0f)
        m_38 = 0.0f;

    int index = m_1C;
    if (index == -1)
    {
        UpdateHud();
        return;
    }
    if (m_2C > 0.0f)
    {
        m_2C = m_2C - delta;
        return;
    }

    float dt = delta - m_2C;
    dword flags = m_34;
    m_2C = 0.0f;

    if ((flags & 2) == 0)
    {
        if ((flags & 1) == 0)
        {
            if (m_20 >= m_28)
            {
                StopAction();
                UpdateHud();
                return;
            }
            BRD_ACTION_ENTRY *e = &m_14[index];
            m_20 = dt * e->speed + m_20;
            m_38 = m_38 - e->power * e->speed * dt;
            if (m_38 < 0.0f)
                m_38 = 0.0f;
            if (m_20 > m_28)
                m_20 = m_28;
            if ((flags & 4) && !(flags & 0x20000) && m_20 >= m_30)
            {
                m_34 = flags | 0x20000;
                OnEvent(6, (int)e->id, 0);
            }
            if (m_20 >= m_58)
            {
                OnEvent(7, (int)m_14[index].id, 0);
                m_58 = 1000000.0f;
                UpdateHud();
                return;
            }
        }
        else
        {
            if (flags & 0x10000)
            {
                if (m_20 <= m_24)
                {
                    StopAction();
                    UpdateHud();
                    return;
                }
                BRD_ACTION_ENTRY *e = &m_14[index];
                m_20 = m_20 - dt * e->speed;
                m_38 = m_38 - e->power * e->speed * dt;
                if (m_38 < 0.0f)
                    m_38 = 0.0f;
                if (m_20 < m_24)
                {
                    m_20 = m_24;
                    UpdateHud();
                    return;
                }
            }
            else
            {
                BRD_ACTION_ENTRY *e = &m_14[index];
                m_20 = dt * e->speed + m_20;
                m_38 = m_38 - e->power * e->speed * dt;
                if (m_38 < 0.0f)
                    m_38 = 0.0f;
                if (m_20 >= m_28)
                {
                    m_34 = flags | 0x10000;
                    m_20 = m_28;
                    UpdateHud();
                    return;
                }
            }
        }
        UpdateHud();
        return;
    }

    if (flags & 1)
    {
        if (!(flags & 0x10000))
        {
            BRD_ACTION_ENTRY *e = &m_14[index];
            m_20 = m_20 - dt * e->speed;
            m_38 = m_38 - e->power * e->speed * dt;
            if (m_38 < 0.0f)
                m_38 = 0.0f;
            if (m_20 <= m_24)
            {
                m_34 = flags | 0x10000;
                m_20 = m_24;
                UpdateHud();
                return;
            }
            UpdateHud();
            return;
        }
        if (m_20 < m_28)
        {
            BRD_ACTION_ENTRY *e = &m_14[index];
            m_20 = dt * e->speed + m_20;
            m_38 = m_38 - e->power * e->speed * dt;
            if (m_38 < 0.0f)
                m_38 = 0.0f;
            if (m_20 > m_28)
                m_20 = m_28;
            UpdateHud();
            return;
        }
    }
    else if (m_20 > m_24)
    {
        BRD_ACTION_ENTRY *e = &m_14[index];
        m_20 = m_20 - dt * e->speed;
        m_38 = m_38 - e->power * e->speed * dt;
        if (m_38 < 0.0f)
            m_38 = 0.0f;
        if (m_20 < m_24)
            m_20 = m_24;
        if ((flags & 4) && !(flags & 0x20000) && m_20 <= m_30)
        {
            m_34 = flags | 0x20000;
            OnEvent(6, (int)e->id, 0);
        }
        if (m_20 <= m_58)
        {
            OnEvent(7, (int)m_14[index].id, 0);
            m_58 = 1000000.0f;
            UpdateHud();
            return;
        }
        UpdateHud();
        return;
    }
    StopAction();
    UpdateHud();
}

float CBOARDING_ACTOR::CalcDamage()
{
    CBOARDING_ACTOR *opponent = m_0C;
    float a = opponent->m_48 * 9.0f + 1.0f;
    float b = m_48 * 9.0f + 1.0f;
    if (a < 1.0f)
        a = 1.0f;
    if (b < 1.0f)
        b = 1.0f;
    int r = rand();
    float v = (((float)r * 6.10370189e-05f - 1.0f) + (float)opponent->m_70->m_ship.m_crewCur) * a * 0.1f / b;
    if (v < 0.5f)
        v = 0.5f;
    return m_54 * m_4C * v;
}

void CBOARDING_ACTOR::OnEvent(int type, int id, char flag)
{
    switch (type)
    {
        case 3:
            if (flag & 1)
                break;

            if (id == 0x66 || id == 0x67 || id == 0x82 || (id >= 0x6D && id <= 0x70))
            {
                g_boarding->OnInvoke((void *)m_04);
            }

            if (m_5E)
            {
                if (m_40 <= 0.0f)
                {
                    if (!m_5D)
                    {
                        m_5D = 1;
                        int deathId = 0x2A - ((rand() & 1) != 0);
                        StartAction(deathId, 0.0f, 1.0f, 0);
                        g_boarding->OnInvoke((void *)aDeath);
                        if (deathId == 0x29)
                            SetActionPos(0.800000012f);
                        else
                            SetActionPos(0.699999988f);
                    }
                    if (id >= 0x29 && id <= 0x2A && m_0C)
                    {
                        m_0C->m_5E = 1;
                        m_0C->StartAction(0x82, 0.0f, 0.400000006f, 6);
                    }
                }
            }
            else if (rand() & 1)
            {
                StartAction(0x3D, 0.0f, 1.0f, 0);
                return;
            }
            else if (rand() & 7)
            {
                StartAction(0x3E, 0.0f, 1.0f, 0);
                return;
            }
            else
            {
                StartAction(0x3F, 0.0f, 1.0f, 0);
                return;
            }
            break;

        case 6:
            switch (id)
            {
                case 0x82:
                    if (m_34 & 2)
                        g_boarding->OnActorSide(0, this);
                    else
                        g_boarding->OnActorSide(1, this);
                    return;
                case 0x66:
                case 0x67:
                    g_boarding->OnInvoke((void *)m_04);
                    // fall through
                case 0x65:
                case 0x68:
                {
                    CBOARDING_ACTOR *opponent = m_0C;
                    if (opponent)
                    {
                        float ratio = opponent->GetActionPos() / opponent->GetActionDuration();
                        if (opponent->GetCurrentActionId() == id + 8 && ratio > 0.1f && ratio < 0.5f)
                        {
                            g_boarding->OnInvoke((void *)aBlock);
                            opponent->OnHit(1);
                            return;
                        }
                        if (opponent->GetCurrentActionId() < 0x65)
                            opponent->StartAction(id + 4, 0.0f, 0.699999988f, 8);
                        opponent->OnHit(0);
                        g_boarding->OnInvoke((void *)aPain);
                    }
                    return;
                }
                default:
                    break;
            }
            break;

        case 7:
            if (id >= 0x6D && id <= 0x70)
                g_boarding->OnInvoke((void *)m_04);
            if (id >= 0x65 && id <= 0x6C)
                g_boarding->OnInvoke((void *)aFinch);
            if (id >= 0x29 && id <= 0x2A)
                g_boarding->OnInvoke((void *)aBfall);
            return;
    }
}

void CBOARDING_ACTOR::OnHit(char flag)
{
    if (g_boarding && flag == 0)
        g_boarding->OnActorEvent(this);

    CBOARDING_ACTOR *opponent = m_0C;
    float a = opponent->m_48 * 9.0f + 1.0f;
    float b = m_48 * 9.0f + 1.0f;
    if (a < 1.0f)
        a = 1.0f;
    if (b < 1.0f)
        b = 1.0f;
    int r = rand();
    float damage = (((float)r * 6.10370189e-05f - 1.0f) + (float)opponent->m_70->m_ship.m_crewCur) * a * 0.1f / b;
    if (damage < 0.5f)
        damage = 0.5f;
    if (flag)
        damage *= 0.1f;
    damage = m_54 * m_4C * damage;
    m_44 = damage;
    m_40 = m_40 - damage;
    if (m_40 <= 0.0f)
    {
        m_40 = 0.0f;
        m_5E = 1;
        m_5C = 1;
        if (opponent)
            opponent->m_5C = 1;
        g_boarding->OnActorHit(this);
    }
    m_08->SetHealth(m_40);
}

void CBOARDING_ACTOR::Update(float delta)
{
    (void)delta;
}

void CBOARDING_ACTOR::OnKeyDown(int key)
{
    (void)key;
}

void CBOARDING_ACTOR::OnKeyUp(int key)
{
    (void)key;
}

void CBOARDING_ACTOR::AdjustWeights(float *weights, int index, float factor)
{
    float inv = 0.2f / factor;
    for (int i = 0; i < 4; ++i)
    {
        if (i != index)
            weights[i] *= inv;
    }
    weights[index] *= factor;
}

void CBOARDING_ACTOR::ClampWeights(float *weights, float upper, float lower)
{
    for (int i = 0; i < 4; ++i)
    {
        if (weights[i] > upper)
            weights[i] = upper;
        if (weights[i] < lower)
            weights[i] = lower;
    }
}
