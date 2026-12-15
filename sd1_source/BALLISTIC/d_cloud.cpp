#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "BALLISTIC.h"

BALLISTIC_CLOUD::BALLISTIC_CLOUD()
{
    for (int i = 0; i < 4; ++i)
    {
        BALLISTIC_CLOUD_RECORD * rec = &m_rec[i];
        float a, b, r;
        r = ((float)rand() * 0.000021362304f + 0.3f) * 0.01f;
        a = (float)rand() * 0.0001917476f;
        b = (float)rand() * 0.0001917476f;
        rec->pos[0] = cos(a) * r * cos(b);
        rec->pos[1] = sin(b) * r;
        rec->pos[2] = sin(a) * r * cos(b);

        int flags = rand();
        float a1 = (float)rand() * 0.000028762142f + 0.1f;
        float a2 = (float)rand() * 0.000028762142f + 0.1f;
        if (flags & 1)
            a1 = -a1;
        if (flags & 2)
            a2 = -a2;

        float c1 = cos(a1);
        float s1 = sin(a1);
        float c2 = cos(a2);
        float s2 = sin(a2);

        rec->matrix[0] = c2 * c1;
        rec->matrix[1] = 0.0f;
        rec->matrix[2] = s2 * c1;
        rec->matrix[3] = -(c2 * s1);
        rec->matrix[4] = 0.0f;
        rec->matrix[5] = -(s2 * s1);
        rec->matrix[6] = 0.0f;
        rec->matrix[7] = 0.0f;
        rec->matrix[8] = 0.0f;
    }
}
