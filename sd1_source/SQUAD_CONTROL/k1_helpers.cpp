#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

int SQUAD_CONTROL::AddShip(long engineId)
{
    try
    {
        SQC_ENTITY * ent = (SQC_ENTITY *)m_api->v40(engineId);
        (void)ent;
        int result = m_shipCount;
        if (result < 256)
        {
            SQC_ENTRY & e = m_entries[result];
            e.m_shipId = engineId;
            e.m_ship = 0;
            e.m_data.m_338 = 0;
            e.m_data.m_334 = 0;
            e.m_00C[0] = 0;
            e.m_00C[1] = 0;
            e.m_00C[2] = 0;
            m_shipCount++;
            m_rebuildList = 1;
        }
        return result;
    }
    catch (int e)
    {
        ((SQC_LOG *)g_logObject)->v01(&e);
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::ADD_sco(long engine_id)");
        throw;
    }
    catch (...)
    {
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::ADD_sco(long engine_id)");
        throw;
    }
}


int SQUAD_CONTROL::DelShip(long engineId)
{
    try
    {
        SQC_SHIP_OBJECT * old = 0;
        int sel = m_selectedIndex;
        if (sel >= 0 && sel < m_shipCount)
            old = m_entries[sel].m_ship;
        int i;
        for (i = 0; i < m_shipCount; ++i)
        {
            if (m_entries[i].m_shipId == engineId)
            {
                while (i < m_shipCount - 1)
                {
                    memcpy(&m_entries[i], &m_entries[i + 1], 0x658);
                    ++i;
                }
                --m_shipCount;
                int result;
                for (result = 0; result < m_shipCount; ++result)
                {
                    if (m_entries[result].m_ship == old)
                        break;
                }
                if (result >= m_shipCount)
                    result = FindPlayerIndex();
                m_selectedIndex = result;
                return result;
            }
        }
        return i;
    }
    catch (int e)
    {
        ((SQC_LOG *)g_logObject)->v01(&e);
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::DEL_sco(long engine_id)");
        throw;
    }
    catch (...)
    {
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::DEL_sco(long engine_id)");
        throw;
    }
}



void SQUAD_CONTROL::AddAllShips()
{
    try
    {
        int id = (int)m_api->v42(aShip_1, 0);
        if (id >= 0)
        {
            do
            {
                AddShip(id);
                id = (int)m_api->v43();
            }
            while (id > 0);
            m_66820 = (dword)m_playerShip;
            m_shipInfo.SetSystem((SQC_SYSTEM *)m_playerShip);
            id = (int)m_api->v42(aFort, 0);
            if (id >= 0)
                AddShip(id);
        }
    }
    catch (int e)
    {
        ((SQC_LOG *)g_logObject)->v01(&e);
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::ADDALL_sco()");
        throw;
    }
    catch (...)
    {
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::ADDALL_sco()");
        throw;
    }
}


#pragma optimize("g", off)
void SQUAD_CONTROL::DelAllShips()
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
    catch (int e)
    {
        ((SQC_LOG *)g_logObject)->v01(&e);
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::DELALL_sco()");
        throw;
    }
    catch (...)
    {
        ((SQC_LOG *)g_logObject)->v01((void *)"SQUAD_CONTROL::DELALL_sco()");
        throw;
    }
}
#pragma optimize("", on)
