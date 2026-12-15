#include <windows.h>
#include <math.h>
#include "BALLISTIC.h"

BALLISTIC_TRAIL::BALLISTIC_TRAIL()
{
    m_accum = 0;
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

        float len2 = m_dx * m_dx + m_dy * m_dy + m_dz * m_dz;
        if (len2 == 0.0f)
            return;

        float inv = 1.0f / (float)sqrt(len2);
        m_dx *= inv;
        m_dy *= inv;
        m_dz *= inv;
    }

    float t = 0.01f;
    for (int i = 0; i < 4; ++i)
    {
        m_points[i].x = t * m_dx + x;
        m_points[i].y = t * m_dy + y;
        m_points[i].z = t * m_dz + z;
        t += 0.005f;
    }
}
