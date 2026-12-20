#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "BALLISTIC.h"

BALLISTIC_CLOUD::BALLISTIC_CLOUD()
{
    for (int i = 0; i < 4; ++i)
    {
        BALLISTIC_CLOUD_RECORD *record = &m_records[i];
        float azimuth, elevation, radius;
        radius = ((float)rand() * 0.000021362304f + 0.3f) * 0.01f;
        azimuth = (float)rand() * 0.0001917476f;
        elevation = (float)rand() * 0.0001917476f;
        record->pos[0] = cos(azimuth) * radius * cos(elevation);
        record->pos[1] = sin(elevation) * radius;
        record->pos[2] = sin(azimuth) * radius * cos(elevation);

        int signFlags = rand();
        float rotationA = (float)rand() * 0.000028762142f + 0.1f;
        float rotationB = (float)rand() * 0.000028762142f + 0.1f;
        if (signFlags & 1)
            rotationA = -rotationA;
        if (signFlags & 2)
            rotationB = -rotationB;

        float cosA = cos(rotationA);
        float sinA = sin(rotationA);
        float cosB = cos(rotationB);
        float sinB = sin(rotationB);

        record->matrix[0] = cosB * cosA;
        record->matrix[1] = 0.0f;
        record->matrix[2] = sinB * cosA;
        record->matrix[3] = -(cosB * sinA);
        record->matrix[4] = 0.0f;
        record->matrix[5] = -(sinB * sinA);
        record->matrix[6] = 0.0f;
        record->matrix[7] = 0.0f;
        record->matrix[8] = 0.0f;
    }
}
