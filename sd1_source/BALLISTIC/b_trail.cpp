#include <math.h>
#include <string.h>
#include <windows.h>
#include "BALLISTIC.h"

BALLISTIC_TRAIL::BALLISTIC_TRAIL()
{
    m_accum = 0;
    m_total = 0;
    m_prevX = 0.0f;
    m_prevY = 0.0f;
    m_prevZ = 0.0f;
    m_dx = 0.0f;
    m_dy = 0.0f;
    m_dz = 0.0f;
    memset(m_points, 0, sizeof(m_points));
    m_frameParity = 0;
}

BALLISTIC_TRAIL::~BALLISTIC_TRAIL()
{
}

void BALLISTIC_TRAIL::Add(int delta, float x, float y, float z)
{
    m_total += delta;
    m_frameParity = (m_total / 100) & 1;
    m_accum += delta;

    if (m_accum >= 50)
    {
        m_dx = m_prevX - x;
        m_dy = m_prevY - y;
        m_dz = m_prevZ - z;
        m_prevX = x;
        m_prevY = y;
        m_prevZ = z;
        m_accum = 0;

        float lengthSquared = m_dx * m_dx + m_dy * m_dy + m_dz * m_dz;
        if (lengthSquared == 0.0f)
            return;

        float invLength = 1.0f / (float)sqrt(lengthSquared);
        m_dx *= invLength;
        m_dy *= invLength;
        m_dz *= invLength;
    }

    float offset = 0.01f;
    for (int i = 0; i < BALLISTIC_TRAIL_POINT_COUNT; ++i)
    {
        m_points[i].x = offset * m_dx + x;
        m_points[i].y = offset * m_dy + y;
        m_points[i].z = offset * m_dz + z;
        offset += 0.005f;
    }
}
