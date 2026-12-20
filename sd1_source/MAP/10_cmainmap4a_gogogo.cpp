// CMainMap::GoGoGo kept out-of-line from ProcessMessage callers.
#include <windows.h>
#include <math.h>
#include "MAP.h"

void CMainMap::GoGoGo()
{
    m_moveStartX = m_shipX;
    m_moveStartY = m_shipY;
    float dx = m_targetX - m_shipX;
    float dy = m_targetY - m_shipY;
    m_moveDeltaX = dx;
    m_moveDeltaY = dy;
    m_moveDistance = (float)sqrt((double)(dx * dx + dy * dy));
    m_moveProgress = 0.0f;
    if ((dx != g_zeroFloat || dy != g_zeroFloat) && g_firstMovePending != 0)
        g_firstMovePending = 0;
    m_prevShipX = m_shipX;
    m_prevShipY = m_shipY;
    m_moving = 1;
}
