#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

static const char g_traceSquadControlSelectOtherPrev[] = "SQUAD_CONTROL::SelectOtherPrev()";

static __inline long GetShipId(PLAYER *ship)
{
    return ship->m_profile.m_nodeHandle;
}

void SQUAD_CONTROL::ActivateSelection()
{
    BOOL currentFound = 0;
    int index;
    int selected;
    int j;
    int k;
    int action;

    for (index = 0; index < m_shipCount; ++index)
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
                m_shipInfo.SetSystem((PLAYER *)m_currentShip);
                for (j = 0; j < SQUAD_ACTION_COUNT; ++j)
                    m_actionIcons[j].SetActive(0);
                action = m_entries[m_selectedIndex].m_data.m_actionIndex;
                m_actionIcons[action].SetActive(1);
                for (k = 0; k < m_shipCount; ++k)
                {
                    if (!m_entries[k].m_active)
                    {
                        m_entries[k].m_data.SetSelected(0);
                        m_entries[k].m_icon.SetState(0);
                        if (m_entries[m_selectedIndex].m_data.m_target == m_entries[k].m_ship)
                        {
                            m_entries[k].m_data.SetSelected(1);
                            m_entries[k].m_icon.SetState(1);
                        }
                    }
                }
                return;
            }
            if (m_currentShip == (dword)m_entries[index].m_ship)
                currentFound = 1;
        }
    }

    for (selected = 0; selected < m_shipCount; ++selected)
    {
        if (m_entries[selected].m_active)
        {
            m_currentShip = (dword)m_entries[selected].m_ship;
            m_selectedIndex = selected;
            m_entries[selected].m_data.SetSelected(1);
            m_entries[selected].m_icon.SetState(1);
            m_shipInfo.SetSystem((PLAYER *)m_currentShip);
            for (j = 0; j < SQUAD_ACTION_COUNT; ++j)
                m_actionIcons[j].SetActive(0);
            action = m_entries[m_selectedIndex].m_data.m_actionIndex;
            m_actionIcons[action].SetActive(1);
            for (k = 0; k < m_shipCount; ++k)
            {
                if (!m_entries[k].m_active)
                {
                    m_entries[k].m_data.SetSelected(0);
                    m_entries[k].m_icon.SetState(0);
                    if (m_entries[m_selectedIndex].m_data.m_target == m_entries[k].m_ship)
                    {
                        m_entries[k].m_data.SetSelected(1);
                        m_entries[k].m_icon.SetState(1);
                    }
                }
            }
            return;
        }
    }

    m_currentShip = (dword)m_playerShip;
    m_shipInfo.SetSystem((PLAYER *)m_currentShip);
    for (j = 0; j < SQUAD_ACTION_COUNT; ++j)
        m_actionIcons[j].SetActive(0);
    action = m_entries[m_selectedIndex].m_data.m_actionIndex;
    m_actionIcons[action].SetActive(1);
    for (k = 0; k < m_shipCount; ++k)
    {
        if (!m_entries[k].m_active)
        {
            m_entries[k].m_data.SetSelected(0);
            m_entries[k].m_icon.SetState(0);
            if (m_entries[m_selectedIndex].m_data.m_target == m_entries[k].m_ship)
            {
                m_entries[k].m_data.SetSelected(1);
                m_entries[k].m_icon.SetState(1);
            }
        }
    }
    return;
}

int SQUAD_CONTROL::CycleActionNext()
{
    for (int i = 0; i < SQUAD_ACTION_COUNT; ++i)
        m_actionIcons[i].SetActive(0);
    m_entries[m_selectedIndex].m_data.m_actionIndex++;
    if (m_entries[m_selectedIndex].m_data.m_actionIndex >= SQUAD_ACTION_COUNT)
        m_entries[m_selectedIndex].m_data.m_actionIndex = SQUAD_ACTION_FOLLOW_ME;
    m_actionIcons[m_entries[m_selectedIndex].m_data.m_actionIndex].SetActive(1);
    return (int)m_command.SetText(g_actionText[m_entries[m_selectedIndex].m_data.m_actionIndex]);
}

int SQUAD_CONTROL::CycleActionPrev()
{
    for (int i = 0; i < SQUAD_ACTION_COUNT; ++i)
        m_actionIcons[i].SetActive(0);
    m_entries[m_selectedIndex].m_data.m_actionIndex--;
    if (m_entries[m_selectedIndex].m_data.m_actionIndex < 0)
        m_entries[m_selectedIndex].m_data.m_actionIndex = SQUAD_ACTION_RUN_AWAY;
    m_actionIcons[m_entries[m_selectedIndex].m_data.m_actionIndex].SetActive(1);
    return (int)m_command.SetText(g_actionText[m_entries[m_selectedIndex].m_data.m_actionIndex]);
}

int SQUAD_CONTROL::CycleCommandNext()
{
    int attempts = 0;
    for (int i = 0; i < SQUAD_COMMAND_COUNT; ++i)
        m_commandIcons[i].SetActive(0);
    PLAYER *ship = m_playerShip;
    int commandEnabled;
    do
    {
        int flags = (int)ship->m_pointers.m_stateFlags;
        int nextCommand = m_commandIndex + 1;
        commandEnabled = 1;
        m_commandIndex = nextCommand;
        if (m_commandIndex >= SQUAD_COMMAND_COUNT)
            m_commandIndex = SQUAD_COMMAND_SEA_MAP;
        switch (m_commandIndex)
        {
            case SQUAD_COMMAND_SEA_MAP:
                if (!(flags & 1))
                    commandEnabled = 0;
                break;
            case SQUAD_COMMAND_LAND:
                if (!(flags & 2) || !(flags & 0x40))
                    commandEnabled = 0;
                break;
            case SQUAD_COMMAND_BOARDING:
                if (!(flags & 4))
                    commandEnabled = 0;
                break;
            case SQUAD_COMMAND_SAIL_TO:
                if (!CountInactive())
                    commandEnabled = 0;
                break;
            case SQUAD_COMMAND_ASSAULT:
                if (!(flags & 0x10) || !(flags & 0x40))
                    commandEnabled = 0;
                break;
            default:
                break;
        }
        ++attempts;
        if (attempts > 5)
        {
            m_uiMode = 1;
            return attempts;
        }
    } while (!commandEnabled);
    if (m_commandIndex >= SQUAD_COMMAND_COUNT)
        m_commandIndex = SQUAD_COMMAND_SEA_MAP;
    m_commandIcons[m_commandIndex].SetActive(1);
    return (int)m_command.SetText(g_commandText[m_commandIndex]);
}

int SQUAD_CONTROL::CycleCommandPrev()
{
    for (int i = 0; i < SQUAD_COMMAND_COUNT; ++i)
        m_commandIcons[i].SetActive(0);
    PLAYER *ship = m_playerShip;
    for (;;)
    {
        int flags = (int)ship->m_pointers.m_stateFlags;
        m_commandIndex--;
        if (m_commandIndex < 0)
            m_commandIndex = SQUAD_COMMAND_ASSAULT;
        int commandEnabled = 1;
        switch (m_commandIndex)
        {
            case SQUAD_COMMAND_SEA_MAP:
                if (!(flags & 1))
                    commandEnabled = 0;
                break;
            case SQUAD_COMMAND_LAND:
                if (!(flags & 2) || !(flags & 0x40))
                    commandEnabled = 0;
                break;
            case SQUAD_COMMAND_BOARDING:
                if (!(flags & 4))
                    commandEnabled = 0;
                break;
            case SQUAD_COMMAND_SAIL_TO:
                if (!CountInactive())
                    commandEnabled = 0;
                break;
            case SQUAD_COMMAND_ASSAULT:
                if (!(flags & 0x10) || !(flags & 0x40))
                    commandEnabled = 0;
                break;
            default:
                break;
        }
        if (commandEnabled)
            break;
    }
    if (m_commandIndex >= SQUAD_COMMAND_COUNT)
        m_commandIndex = SQUAD_COMMAND_SEA_MAP;
    m_commandIcons[m_commandIndex].SetActive(1);
    return (int)m_command.SetText(g_commandText[m_commandIndex]);
}

int SQUAD_CONTROL::UpdateCommandState()
{
    int flags = (int)m_playerShip->m_pointers.m_stateFlags;
    int result = m_commandIndex;
    switch (result)
    {
        case SQUAD_COMMAND_SEA_MAP:
            if (!(flags & 1))
                result = CycleCommandNext();
            break;
        case SQUAD_COMMAND_LAND:
            if (!(flags & 2))
                result = CycleCommandNext();
            break;
        case SQUAD_COMMAND_BOARDING:
            if (!(flags & 4))
                result = CycleCommandNext();
            break;
        case SQUAD_COMMAND_SAIL_TO:
            result = CountInactive();
            if (!result)
                result = CycleCommandNext();
            break;
        case SQUAD_COMMAND_ASSAULT:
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
    for (int i = 0; i < m_shipCount; ++i)
    {
        if (!m_entries[i].m_active)
        {
            m_entries[i].m_data.SetSelected(0);
            m_entries[i].m_icon.SetState(0);
            if (passedTarget)
            {
                m_entries[m_selectedIndex].m_data.m_target = m_entries[i].m_ship;
                m_entries[i].m_data.SetSelected(1);
                m_entries[i].m_icon.SetState(1);
                return (int)((VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_markerHandle, 0, "lb",
                                                           m_entries[i].m_ship->m_profile.m_nodeHandle, 1));
            }
            if (m_entries[m_selectedIndex].m_data.m_target == m_entries[i].m_ship)
                passedTarget = 1;
        }
    }
    int nextIndex;
    for (nextIndex = 0; nextIndex < m_shipCount; ++nextIndex)
    {
        if (!m_entries[nextIndex].m_active)
        {
            m_entries[m_selectedIndex].m_data.m_target = m_entries[nextIndex].m_ship;
            m_entries[nextIndex].m_data.SetSelected(1);
            m_entries[nextIndex].m_icon.SetState(1);
            return (int)((VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_markerHandle, 0, "lb",
                                                       m_entries[nextIndex].m_ship->m_profile.m_nodeHandle, 1));
        }
    }
    return nextIndex;
}

int SQUAD_CONTROL::SelectOtherPrev()
{
    BOOL targetSeen;
    int i;
    try
    {
        targetSeen = 0;
        for (i = m_shipCount - 1; i >= 0; --i)
        {
            if (!m_entries[i].m_active)
            {
                m_entries[i].m_data.SetSelected(0);
                m_entries[i].m_icon.SetState(0);
                if (targetSeen)
                {
                    m_entries[m_selectedIndex].m_data.m_target = m_entries[i].m_ship;
                    m_entries[i].m_data.SetSelected(1);
                    m_entries[i].m_icon.SetState(1);
                    return (int)m_api->Send_Message(MSG_ENGINE_SET_DATA, m_markerHandle, 0, "lb",
                                                    GetShipId(m_entries[i].m_ship), 1);
                }
                if (m_entries[m_selectedIndex].m_data.m_target == m_entries[i].m_ship)
                    targetSeen = 1;
            }
        }
        for (i = m_shipCount - 1; i >= 0; --i)
        {
            if (m_entries[i].m_active)
                continue;
            m_entries[m_selectedIndex].m_data.m_target = m_entries[i].m_ship;
            m_entries[i].m_data.SetSelected(1);
            m_entries[i].m_icon.SetState(1);
            return (int)m_api->Send_Message(MSG_ENGINE_SET_DATA, m_markerHandle, 0, "lb",
                                            GetShipId(m_entries[i].m_ship), 1);
        }
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlSelectOtherPrev);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlSelectOtherPrev);
        throw;
    }
    return i;
}
