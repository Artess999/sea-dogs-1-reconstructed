// CMainMap::GoGoGo kept out-of-line from ProcessMessage callers.
#include <windows.h>
#include <math.h>
#include "MAP.h"

void CMainMap::GoGoGo()
{
    try
    {
        m_moveStartX = m_shipX;
        m_moveStartY = m_shipY;
        m_moveDeltaX = m_targetX - m_shipX;
        m_moveDeltaY = m_targetY - m_shipY;
        m_moveDistance = (float)sqrt((double)(m_moveDeltaX * m_moveDeltaX + m_moveDeltaY * m_moveDeltaY));
        m_moveProgress = 0.0f;
        if ((m_moveDeltaX != g_zeroFloat || m_moveDeltaY != g_zeroFloat) && g_firstMovePending != 0)
            g_firstMovePending = 0;
        m_prevShipX = m_shipX;
        m_prevShipY = m_shipY;
        m_moving = 1;
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace("void CMainMap::GoGoGo()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("void CMainMap::GoGoGo()");
        throw;
    }
}
