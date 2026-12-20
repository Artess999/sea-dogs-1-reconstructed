#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

int SQUAD_CONTROL::ActivateSelection()
{
    BOOL v2 = 0;
    int v3 = 0;
    if (m_shipCount > 0)
    {
        do
        {
            if (m_entries[v3].m_state)
            {
                m_entries[v3].m_data.SetSelected(0);
                m_entries[v3].m_icon.SetState(0);
                if (v2)
                {
                    m_66820 = (dword)m_entries[v3].m_ship;
                    m_selectedIndex = v3;
                    m_entries[v3].m_data.SetSelected(1);
                    m_entries[v3].m_icon.SetState(1);
                    m_shipInfo.SetSystem((SQC_SYSTEM *)m_66820);
                    for (int j = 0; j < 4; ++j)
                        m_actionIcons[j].SetActive(0);
                    int action = m_entries[m_selectedIndex].m_data.m_334;
                    m_actionIcons[action].SetActive(1);
                    for (int k = 0; k < m_shipCount; ++k)
                    {
                        if (!m_entries[k].m_state)
                        {
                            m_entries[k].m_data.SetSelected(0);
                            m_entries[k].m_icon.SetState(0);
                            if (m_entries[m_selectedIndex].m_data.m_338 == (dword)m_entries[k].m_ship)
                            {
                                m_entries[k].m_data.SetSelected(1);
                                m_entries[k].m_icon.SetState(1);
                            }
                        }
                    }
                    return m_shipCount;
                }
                v2 = (m_66820 == (dword)m_entries[v3].m_ship);
            }
            ++v3;
        } while (v3 < m_shipCount);
    }

    int selected = 0;
    if (m_shipCount > 0)
    {
        while (selected < m_shipCount && !m_entries[selected].m_state)
            ++selected;
        if (selected < m_shipCount)
        {
            m_66820 = (dword)m_entries[selected].m_ship;
            m_selectedIndex = selected;
            m_entries[selected].m_data.SetSelected(1);
            m_entries[selected].m_icon.SetState(1);
            m_shipInfo.SetSystem((SQC_SYSTEM *)m_66820);
            for (int j = 0; j < 4; ++j)
                m_actionIcons[j].SetActive(0);
            int action = m_entries[m_selectedIndex].m_data.m_334;
            m_actionIcons[action].SetActive(1);
            for (int k = 0; k < m_shipCount; ++k)
            {
                if (!m_entries[k].m_state)
                {
                    m_entries[k].m_data.SetSelected(0);
                    m_entries[k].m_icon.SetState(0);
                    if (m_entries[m_selectedIndex].m_data.m_338 == (dword)m_entries[k].m_ship)
                    {
                        m_entries[k].m_data.SetSelected(1);
                        m_entries[k].m_icon.SetState(1);
                    }
                }
            }
            return m_shipCount;
        }
    }

    m_66820 = (dword)m_playerShip;
    m_shipInfo.SetSystem((SQC_SYSTEM *)m_66820);
    for (int j = 0; j < 4; ++j)
        m_actionIcons[j].SetActive(0);
    int action = m_entries[m_selectedIndex].m_data.m_334;
    m_actionIcons[action].SetActive(1);
    for (int k = 0; k < m_shipCount; ++k)
    {
        if (!m_entries[k].m_state)
        {
            m_entries[k].m_data.SetSelected(0);
            m_entries[k].m_icon.SetState(0);
            if (m_entries[m_selectedIndex].m_data.m_338 == (dword)m_entries[k].m_ship)
            {
                m_entries[k].m_data.SetSelected(1);
                m_entries[k].m_icon.SetState(1);
            }
        }
    }
    return m_shipCount;
}

int SQUAD_CONTROL::CycleActionNext()
{
    for (int i = 0; i < 4; ++i)
        m_actionIcons[i].SetActive(0);
    m_entries[m_selectedIndex].m_data.m_334++;
    if (m_entries[m_selectedIndex].m_data.m_334 >= 4)
        m_entries[m_selectedIndex].m_data.m_334 = 0;
    m_actionIcons[m_entries[m_selectedIndex].m_data.m_334].SetActive(1);
    return (int)m_command.SetText(g_sqzMsgText[m_entries[m_selectedIndex].m_data.m_334]);
}

int SQUAD_CONTROL::CycleActionPrev()
{
    for (int i = 0; i < 4; ++i)
        m_actionIcons[i].SetActive(0);
    m_entries[m_selectedIndex].m_data.m_334--;
    if (m_entries[m_selectedIndex].m_data.m_334 < 0)
        m_entries[m_selectedIndex].m_data.m_334 = 3;
    m_actionIcons[m_entries[m_selectedIndex].m_data.m_334].SetActive(1);
    return (int)m_command.SetText(g_sqzMsgText[m_entries[m_selectedIndex].m_data.m_334]);
}

int SQUAD_CONTROL::CycleCommandNext()
{
    for (int i = 0; i < 5; ++i)
        m_commandIcons[i].SetActive(0);
    SQC_SHIP_OBJECT *ship = m_playerShip;
    int v9 = 0;
    int v7;
    do
    {
        int v5 = (int)ship->m_94;
        int v6 = m_66828 + 1;
        v7 = 1;
        m_66828 = v6;
        if (v6 >= 5)
            m_66828 = 0;
        switch (m_66828)
        {
            case 0:
                if (!(v5 & 1))
                    v7 = 0;
                break;
            case 1:
                if (!(v5 & 2) || !(v5 & 0x40))
                    v7 = 0;
                break;
            case 2:
                if (!(v5 & 4))
                    v7 = 0;
                break;
            case 3:
                if (!CountInactive())
                    v7 = 0;
                break;
            case 4:
                if (!(v5 & 0x10) || !(v5 & 0x40))
                    v7 = 0;
                break;
            default:
                break;
        }
        int result = ++v9;
        if (v9 > 5)
        {
            m_65898 = 1;
            return result;
        }
    } while (!v7);
    if (m_66828 >= 5)
        m_66828 = 0;
    m_commandIcons[m_66828].SetActive(1);
    return (int)m_command.SetText(g_sqzInfoText[m_66828]);
}

int SQUAD_CONTROL::CycleCommandPrev()
{
    for (int i = 0; i < 5; ++i)
        m_commandIcons[i].SetActive(0);
    for (;;)
    {
        int flags = (int)m_playerShip->m_94;
        int prev = m_66828 - 1;
        m_66828 = prev;
        if (prev < 0)
            m_66828 = 4;
        int ok = 1;
        switch (m_66828)
        {
            case 0:
                if (!(flags & 1))
                    ok = 0;
                break;
            case 1:
                if (!(flags & 2) || !(flags & 0x40))
                    ok = 0;
                break;
            case 2:
                if (!(flags & 4))
                    ok = 0;
                break;
            case 3:
                if (!CountInactive())
                    ok = 0;
                break;
            case 4:
                if (!(flags & 0x10) || !(flags & 0x40))
                    ok = 0;
                break;
            default:
                break;
        }
        if (ok)
            break;
    }
    if (m_66828 >= 5)
        m_66828 = 0;
    m_commandIcons[m_66828].SetActive(1);
    return (int)m_command.SetText(g_sqzInfoText[m_66828]);
}

int SQUAD_CONTROL::UpdateCommandState()
{
    int flags = (int)m_playerShip->m_94;
    int result = m_66828;
    switch (result)
    {
        case 0:
            if (!(flags & 1))
                result = CycleCommandNext();
            break;
        case 1:
            if (!(flags & 2))
                result = CycleCommandNext();
            break;
        case 2:
            if (!(flags & 4))
                result = CycleCommandNext();
            break;
        case 3:
            result = CountInactive();
            if (!result)
                result = CycleCommandNext();
            break;
        case 4:
            if (!(flags & 0x10))
                result = CycleCommandNext();
            break;
        default:
            break;
    }
    return result;
}

int SQUAD_CONTROL::SelectNextShip()
{
    BOOL v2 = 0;
    int i = 0;
    if (m_shipCount > 0)
    {
        do
        {
            if (!m_entries[i].m_state)
            {
                m_entries[i].m_data.SetSelected(0);
                m_entries[i].m_icon.SetState(0);
                if (v2)
                {
                    m_entries[m_selectedIndex].m_data.m_338 = (dword)m_entries[i].m_ship;
                    m_entries[i].m_data.SetSelected(1);
                    m_entries[i].m_icon.SetState(1);
                    return (int)((VAPI_EVENT_OF(m_api))(m_api, 0x0E, m_6683C, 0, aLb_1, m_entries[i].m_ship->m_id, 1));
                }
                if (m_entries[m_selectedIndex].m_data.m_338 == (dword)m_entries[i].m_ship)
                    v2 = 1;
            }
            ++i;
        } while (i < m_shipCount);
    }
    int result = 0;
    if (m_shipCount > 0)
    {
        for (;;)
        {
            if (!m_entries[result].m_state)
                break;
            ++result;
            if (result >= m_shipCount)
                return result;
        }
        m_entries[m_selectedIndex].m_data.m_338 = (dword)m_entries[result].m_ship;
        m_entries[result].m_data.SetSelected(1);
        m_entries[result].m_icon.SetState(1);
        return (int)((VAPI_EVENT_OF(m_api))(m_api, 0x0E, m_6683C, 0, aLb_2, m_entries[result].m_ship->m_id, 1));
    }
    return result;
}

int SQUAD_CONTROL::SelectOtherPrev()
{
    try
    {
        BOOL v10 = 0;
        for (int i = m_shipCount - 1; i >= 0; --i)
        {
            if (!m_entries[i].m_state)
            {
                m_entries[i].m_data.SetSelected(0);
                m_entries[i].m_icon.SetState(0);
                int sel = m_selectedIndex;
                if (v10)
                {
                    m_entries[sel].m_data.m_338 = (dword)m_entries[i].m_ship;
                    m_entries[i].m_data.SetSelected(1);
                    m_entries[i].m_icon.SetState(1);
                    return (int)((VAPI_EVENT_OF(m_api))(m_api, 0x0E, m_6683C, 0, aLb_3, m_entries[i].m_ship->m_id, 1));
                }
                v10 = (m_entries[sel].m_data.m_338 == (dword)m_entries[i].m_ship);
            }
        }
        for (int i2 = m_shipCount - 1; i2 >= 0; --i2)
        {
            if (!m_entries[i2].m_state)
            {
                m_entries[m_selectedIndex].m_data.m_338 = (dword)m_entries[i2].m_ship;
                m_entries[i2].m_data.SetSelected(1);
                m_entries[i2].m_icon.SetState(1);
                return (int)((VAPI_EVENT_OF(m_api))(m_api, 0x0E, m_6683C, 0, aLb_4, m_entries[i2].m_ship->m_id, 1));
            }
        }
        return 0;
    }
    catch (int e)
    {
        ((LOG *)g_logObject)->v01(&e);
        ((LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::SelectOtherPrev()");
        throw;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::SelectOtherPrev()");
        throw;
    }
}
