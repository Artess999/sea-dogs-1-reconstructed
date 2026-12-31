#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

static const char g_traceSquadControlAddSco[] = "SQUAD_CONTROL::ADD_sco(long engine_id)";
static const char g_traceSquadControlAddAllSco[] = "SQUAD_CONTROL::ADDALL_sco()";
static const char g_traceSquadControlDelAllSco[] = "SQUAD_CONTROL::DELALL_sco()";
static const char g_traceSquadControlDelSco[] = "SQUAD_CONTROL::DEL_sco(long engine_id)";

void SQUAD_CONTROL::ADD_sco(long engine_id)
{
    try
    {
        dword shipServiceId = 0;
        GAME_ENTITY *shipEntity = (GAME_ENTITY *)m_api->GetEntity(engine_id);
        if (shipEntity)
            shipServiceId = shipEntity->m_serviceId;
        if (m_shipCount >= SQC_ENTRY_CAPACITY)
            return;
        m_entries[m_shipCount].m_shipId = engine_id;
        m_entries[m_shipCount].m_ship = 0;
        m_entries[m_shipCount].m_data.m_target = 0;
        m_entries[m_shipCount].m_data.m_actionIndex = SQUAD_ACTION_FOLLOW_ME;
        memset(m_entries[m_shipCount].unk_00C, 0, sizeof(m_entries[m_shipCount].unk_00C));
        m_shipCount++;
        m_rebuildList = 1;
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlAddSco);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlAddSco);
        throw;
    }
}

int SQUAD_CONTROL::DEL_sco(long engine_id)
{
    int index;
    int j;
    PLAYER *oldShip;
    try
    {
        if (m_selectedIndex >= 0 && m_selectedIndex < m_shipCount)
            oldShip = m_entries[m_selectedIndex].m_ship;
        else
            oldShip = 0;
        for (index = 0; index < m_shipCount; ++index)
        {
            if (m_entries[index].m_shipId != engine_id)
                continue;
            j = index;
            while (j < m_shipCount - 1)
            {
                memcpy(&m_entries[j], &m_entries[j + 1], sizeof(m_entries[j]));
                ++j;
            }
            --m_shipCount;
            for (index = 0; index < m_shipCount; ++index)
            {
                if (m_entries[index].m_ship == oldShip)
                {
                    m_selectedIndex = index;
                    return index;
                }
            }
            m_selectedIndex = FindPlayerIndex();
            return m_selectedIndex;
        }
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlDelSco);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlDelSco);
        throw;
    }
    return index;
}

void SQUAD_CONTROL::ADDALL_sco()
{
    try
    {
        int entityId = (int)m_api->FindEntityByName("ship", 0);
        if (entityId < 0)
            return;
        do
        {
            ADD_sco(entityId);
            entityId = (int)m_api->SelectNextEntity();
        } while (entityId > 0);
        m_currentShip = (dword)m_playerShip;
        m_shipInfo.SetSystem((PLAYER *)m_playerShip);
        entityId = (int)m_api->FindEntityByName("fort", 0);
        if (entityId < 0)
            return;
        ADD_sco(entityId);
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlAddAllSco);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlAddAllSco);
        throw;
    }
}

void SQUAD_CONTROL::DELALL_sco()
{
    try
    {
        for (int i = 0; i < m_shipCount; ++i)
        {
            m_entries[i].m_shipId = -1;
            m_entries[i].m_ship = 0;
        }
        m_shipCount = 0;
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlDelAllSco);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)g_traceSquadControlDelAllSco);
        throw;
    }
}
