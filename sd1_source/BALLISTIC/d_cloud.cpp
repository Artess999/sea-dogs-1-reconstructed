#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "BALLISTIC.h"

BALLISTIC_CLOUD::BALLISTIC_CLOUD()
{
    for (int i = 0; i < 4; ++i)
    {
        float radius, angle, elevation;
        radius = ((float)rand() * 0.000021362304f + 0.3f) * 0.01f;
        angle = (float)rand() * 0.0001917476f;
        elevation = (float)rand() * 0.0001917476f;
        m_records[i].pos[0] = cos(angle) * radius * cos(elevation);
        m_records[i].pos[1] = sin(elevation) * radius;
        m_records[i].pos[2] = sin(angle) * radius * cos(elevation);

        int signFlags = rand();
        // angle is dead after the position; reuse it for the first rotation.
        angle = (float)rand() * 0.000028762142f + 0.1f;
        float rotationB = (float)rand() * 0.000028762142f + 0.1f;
        if (signFlags & 1)
            angle = -angle;
        if (signFlags & 2)
            rotationB = -rotationB;

        float cosA = cos(angle);
        float sinA = sin(angle);
        float cosB = cos(rotationB);
        float sinB = sin(rotationB);

        m_records[i].matrix[0] = cosB * cosA;
        m_records[i].matrix[1] = 0.0f;
        m_records[i].matrix[2] = sinB * cosA;
        m_records[i].matrix[3] = -(cosB * sinA);
        m_records[i].matrix[4] = 0.0f;
        m_records[i].matrix[5] = -(sinB * sinA);
        m_records[i].matrix[6] = 0.0f;
        m_records[i].matrix[7] = 0.0f;
        m_records[i].matrix[8] = 0.0f;
    }
}
