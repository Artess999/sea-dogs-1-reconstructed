#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

int SQUAD_CONTROL::ADD_sco(long engine_id)
{
    try
    {
        SQC_ENTITY *shipEntity = (SQC_ENTITY *)m_api->GetEntity(engine_id);
        int entryIndex = m_shipCount;
        if (entryIndex < 256)
        {
            SQC_ENTRY &entry = m_entries[entryIndex];
            entry.m_shipId = engine_id;
            entry.m_ship = 0;
            entry.m_data.m_target = 0;
            entry.m_data.m_actionIndex = 0;
            entry.unk_00C[0] = 0;
            entry.unk_00C[1] = 0;
            entry.unk_00C[2] = 0;
            m_shipCount++;
            m_rebuildList = 1;
        }
        return entryIndex;
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::ADD_sco(long engine_id)");
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::ADD_sco(long engine_id)");
        throw;
    }
}

int SQUAD_CONTROL::DEL_sco(long engine_id)
{
    try
    {
        SQC_SHIP_OBJECT *oldShip = 0;
        int selected = m_selectedIndex;
        if (selected >= 0 && selected < m_shipCount)
            oldShip = m_entries[selected].m_ship;
        int i;
        for (i = 0; i < m_shipCount; ++i)
        {
            if (m_entries[i].m_shipId == engine_id)
            {
                while (i < m_shipCount - 1)
                {
                    memcpy(&m_entries[i], &m_entries[i + 1], 0x658);
                    ++i;
                }
                --m_shipCount;
                int newSelectedIndex;
                for (newSelectedIndex = 0; newSelectedIndex < m_shipCount; ++newSelectedIndex)
                {
                    if (m_entries[newSelectedIndex].m_ship == oldShip)
                        break;
                }
                if (newSelectedIndex >= m_shipCount)
                    newSelectedIndex = FindPlayerIndex();
                m_selectedIndex = newSelectedIndex;
                return newSelectedIndex;
            }
        }
        return i;
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::DEL_sco(long engine_id)");
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::DEL_sco(long engine_id)");
        throw;
    }
}

void SQUAD_CONTROL::ADDALL_sco()
{
    try
    {
        int entityId = (int)m_api->FindEntityByName(g_strShip_3, 0);
        if (entityId >= 0)
        {
            do
            {
                ADD_sco(entityId);
                entityId = (int)m_api->SelectNextEntity();
            } while (entityId > 0);
            m_currentShip = (dword)m_playerShip;
            m_shipInfo.SetSystem((SQC_SYSTEM *)m_playerShip);
            entityId = (int)m_api->FindEntityByName(g_strFort, 0);
            if (entityId >= 0)
                ADD_sco(entityId);
        }
    }
    catch (int errorCode)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)errorCode);
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::ADDALL_sco()");
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::ADDALL_sco()");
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
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::DELALL_sco()");
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_logObject)->AppendTrace((void *)"SQUAD_CONTROL::DELALL_sco()");
        throw;
    }
}
