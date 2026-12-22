#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

int SQUAD_CONTROL::ActivateSelection()
{
    BOOL currentFound = 0;
    int index = 0;
    if (m_shipCount > 0)
    {
        do
        {
            if (m_entries[index].m_active)
            {
                m_entries[index].m_data.SetSelected(0);
                m_entries[index].m_icon.SetState(0);
                if (currentFound)
                {
                    m_currentShip = (dword)m_entries[index].m_ship;
                    m_selectedIndex = index;
                    m_entries[index].m_data.SetSelected(1);
                    m_entries[index].m_icon.SetState(1);
                    m_shipInfo.SetSystem((SQC_SYSTEM *)m_currentShip);
                    for (int j = 0; j < 4; ++j)
                        m_actionIcons[j].SetActive(0);
                    int action = m_entries[m_selectedIndex].m_data.m_actionIndex;
                    m_actionIcons[action].SetActive(1);
                    for (int k = 0; k < m_shipCount; ++k)
                    {
                        if (!m_entries[k].m_active)
                        {
                            m_entries[k].m_data.SetSelected(0);
                            m_entries[k].m_icon.SetState(0);
                            if (m_entries[m_selectedIndex].m_data.m_target == (dword)m_entries[k].m_ship)
                            {
                                m_entries[k].m_data.SetSelected(1);
                                m_entries[k].m_icon.SetState(1);
                            }
                        }
                    }
                    return m_shipCount;
                }
                currentFound = (m_currentShip == (dword)m_entries[index].m_ship);
            }
            ++index;
        } while (index < m_shipCount);
    }

    int selected = 0;
    if (m_shipCount > 0)
    {
        while (selected < m_shipCount && !m_entries[selected].m_active)
            ++selected;
        if (selected < m_shipCount)
        {
            m_currentShip = (dword)m_entries[selected].m_ship;
            m_selectedIndex = selected;
            m_entries[selected].m_data.SetSelected(1);
            m_entries[selected].m_icon.SetState(1);
            m_shipInfo.SetSystem((SQC_SYSTEM *)m_currentShip);
            for (int j = 0; j < 4; ++j)
                m_actionIcons[j].SetActive(0);
            int action = m_entries[m_selectedIndex].m_data.m_actionIndex;
            m_actionIcons[action].SetActive(1);
            for (int k = 0; k < m_shipCount; ++k)
            {
                if (!m_entries[k].m_active)
                {
                    m_entries[k].m_data.SetSelected(0);
                    m_entries[k].m_icon.SetState(0);
                    if (m_entries[m_selectedIndex].m_data.m_target == (dword)m_entries[k].m_ship)
                    {
                        m_entries[k].m_data.SetSelected(1);
                        m_entries[k].m_icon.SetState(1);
                    }
                }
            }
            return m_shipCount;
        }
    }

    m_currentShip = (dword)m_playerShip;
    m_shipInfo.SetSystem((SQC_SYSTEM *)m_currentShip);
    for (int j = 0; j < 4; ++j)
        m_actionIcons[j].SetActive(0);
    int action = m_entries[m_selectedIndex].m_data.m_actionIndex;
    m_actionIcons[action].SetActive(1);
    for (int k = 0; k < m_shipCount; ++k)
    {
        if (!m_entries[k].m_active)
        {
            m_entries[k].m_data.SetSelected(0);
            m_entries[k].m_icon.SetState(0);
            if (m_entries[m_selectedIndex].m_data.m_target == (dword)m_entries[k].m_ship)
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
    m_entries[m_selectedIndex].m_data.m_actionIndex++;
    if (m_entries[m_selectedIndex].m_data.m_actionIndex >= 4)
        m_entries[m_selectedIndex].m_data.m_actionIndex = 0;
    m_actionIcons[m_entries[m_selectedIndex].m_data.m_actionIndex].SetActive(1);
    return (int)m_command.SetText(g_actionText[m_entries[m_selectedIndex].m_data.m_actionIndex]);
}

int SQUAD_CONTROL::CycleActionPrev()
{
    for (int i = 0; i < 4; ++i)
        m_actionIcons[i].SetActive(0);
    m_entries[m_selectedIndex].m_data.m_actionIndex--;
    if (m_entries[m_selectedIndex].m_data.m_actionIndex < 0)
        m_entries[m_selectedIndex].m_data.m_actionIndex = 3;
    m_actionIcons[m_entries[m_selectedIndex].m_data.m_actionIndex].SetActive(1);
    return (int)m_command.SetText(g_actionText[m_entries[m_selectedIndex].m_data.m_actionIndex]);
}

int SQUAD_CONTROL::CycleCommandNext()
{
    for (int i = 0; i < 5; ++i)
        m_commandIcons[i].SetActive(0);
    SQC_SHIP_OBJECT *ship = m_playerShip;
    int attempts = 0;
    int commandEnabled;
    do
    {
        int flags = (int)ship->m_stateFlags;
        int nextCommand = m_commandIndex + 1;
        commandEnabled = 1;
        m_commandIndex = nextCommand;
        if (nextCommand >= 5)
            m_commandIndex = 0;
        switch (m_commandIndex)
        {
            case 0:
                if (!(flags & 1))
                    commandEnabled = 0;
                break;
            case 1:
                if (!(flags & 2) || !(flags & 0x40))
                    commandEnabled = 0;
                break;
            case 2:
                if (!(flags & 4))
                    commandEnabled = 0;
                break;
            case 3:
                if (!CountInactive())
                    commandEnabled = 0;
                break;
            case 4:
                if (!(flags & 0x10) || !(flags & 0x40))
                    commandEnabled = 0;
                break;
            default:
                break;
        }
        int result = ++attempts;
        if (attempts > 5)
        {
            m_uiMode = 1;
            return result;
        }
    } while (!commandEnabled);
    if (m_commandIndex >= 5)
        m_commandIndex = 0;
    m_commandIcons[m_commandIndex].SetActive(1);
    return (int)m_command.SetText(g_commandText[m_commandIndex]);
}

int SQUAD_CONTROL::CycleCommandPrev()
{
    for (int i = 0; i < 5; ++i)
        m_commandIcons[i].SetActive(0);
    for (;;)
    {
        int flags = (int)m_playerShip->m_stateFlags;
        int prev = m_commandIndex - 1;
        m_commandIndex = prev;
        if (prev < 0)
            m_commandIndex = 4;
        int commandEnabled = 1;
        switch (m_commandIndex)
        {
            case 0:
                if (!(flags & 1))
                    commandEnabled = 0;
                break;
            case 1:
                if (!(flags & 2) || !(flags & 0x40))
                    commandEnabled = 0;
                break;
            case 2:
                if (!(flags & 4))
                    commandEnabled = 0;
                break;
            case 3:
                if (!CountInactive())
                    commandEnabled = 0;
                break;
            case 4:
                if (!(flags & 0x10) || !(flags & 0x40))
                    commandEnabled = 0;
                break;
            default:
                break;
        }
        if (commandEnabled)
            break;
    }
    if (m_commandIndex >= 5)
        m_commandIndex = 0;
    m_commandIcons[m_commandIndex].SetActive(1);
    return (int)m_command.SetText(g_commandText[m_commandIndex]);
}

int SQUAD_CONTROL::UpdateCommandState()
{
    int flags = (int)m_playerShip->m_stateFlags;
    int result = m_commandIndex;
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
    BOOL passedTarget = 0;
    int i = 0;
    if (m_shipCount > 0)
    {
        do
        {
            if (!m_entries[i].m_active)
            {
                m_entries[i].m_data.SetSelected(0);
                m_entries[i].m_icon.SetState(0);
                if (passedTarget)
                {
                    m_entries[m_selectedIndex].m_data.m_target = (dword)m_entries[i].m_ship;
                    m_entries[i].m_data.SetSelected(1);
                    m_entries[i].m_icon.SetState(1);
                    return (int)((VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x0E, m_markerHandle, 0, g_strFormatLb_3,
                                                               m_entries[i].m_ship->m_id, 1));
                }
                if (m_entries[m_selectedIndex].m_data.m_target == (dword)m_entries[i].m_ship)
                    passedTarget = 1;
            }
            ++i;
        } while (i < m_shipCount);
    }
    int nextIndex = 0;
    if (m_shipCount > 0)
    {
        for (;;)
        {
            if (!m_entries[nextIndex].m_active)
                break;
            ++nextIndex;
            if (nextIndex >= m_shipCount)
                return nextIndex;
        }
        m_entries[m_selectedIndex].m_data.m_target = (dword)m_entries[nextIndex].m_ship;
        m_entries[nextIndex].m_data.SetSelected(1);
        m_entries[nextIndex].m_icon.SetState(1);
        return (int)((VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x0E, m_markerHandle, 0, g_strFormatLb_4,
                                                   m_entries[nextIndex].m_ship->m_id, 1));
    }
    return nextIndex;
}

int SQUAD_CONTROL::SelectOtherPrev()
{
    try
    {
        BOOL targetSeen = 0;
        for (int i = m_shipCount - 1; i >= 0; --i)
        {
            if (!m_entries[i].m_active)
            {
                m_entries[i].m_data.SetSelected(0);
                m_entries[i].m_icon.SetState(0);
                int selectionPosition = m_selectedIndex;
                if (targetSeen)
                {
                    m_entries[selectionPosition].m_data.m_target = (dword)m_entries[i].m_ship;
                    m_entries[i].m_data.SetSelected(1);
                    m_entries[i].m_icon.SetState(1);
                    return (int)((VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x0E, m_markerHandle, 0, g_strFormatLb_5,
                                                               m_entries[i].m_ship->m_id, 1));
                }
                targetSeen = (m_entries[selectionPosition].m_data.m_target == (dword)m_entries[i].m_ship);
            }
        }
        for (int prevPos = m_shipCount - 1; prevPos >= 0; --prevPos)
        {
            if (!m_entries[prevPos].m_active)
            {
                m_entries[m_selectedIndex].m_data.m_target = (dword)m_entries[prevPos].m_ship;
                m_entries[prevPos].m_data.SetSelected(1);
                m_entries[prevPos].m_icon.SetState(1);
                return (int)((VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x0E, m_markerHandle, 0, g_strFormatLb_6,
                                                           m_entries[prevPos].m_ship->m_id, 1));
            }
        }
        return 0;
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::SelectOtherPrev()");
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::SelectOtherPrev()");
        throw;
    }
}
