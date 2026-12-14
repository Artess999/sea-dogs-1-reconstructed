#include <windows.h>
#include <stdlib.h>
#include "BLOOD_ITEM.h"

// The texture index the module keeps for its lifetime (0xFFFFFFFF until the
// first successful load), shared by all blood items.
static long s_texture = -1;

BLOOD_ITEM::BLOOD_ITEM()
{
    m_04 = 1;
}

BLOOD_ITEM::~BLOOD_ITEM()
{
}

void BLOOD_ITEM::Spawn(float * mat, float * scale, BLOOD_FRAME * frame)
{
    (void)frame;

    float px = mat[4] * scale[1] + scale[2] * mat[8] + mat[0] * scale[0] + mat[12];
    float py = mat[1] * scale[0] + mat[5] * scale[1] + scale[2] * mat[9] + mat[13];
    float pz = mat[2] * scale[0] + mat[6] * scale[1] + scale[2] * mat[10] + mat[14];

    float * v = &m_vertex[0].x;

    for (int i = 0; i < 32; ++i)
    {
        *((dword *)v - 1) = 0;
        v[0] = px;
        v[1] = py;
        v[2] = pz;
        v[3] = 0.005f;
        *((dword *)v + 4) = 0;
        *((dword *)v + 5) = 0xFFFFFF;
        *((dword *)v + 6) = 0;

        float rnd = (float)rand() * (1.5f / 32767.0f) + 0.5f;

        m_vel[i][0] = ((float)rand() * (1.4f / 32767.0f) + 0.3f) * rnd * mat[8];
        m_vel[i][1] = ((float)rand() * (0.6f / 32767.0f) + 0.7f) * mat[9] * rnd;
        m_vel[i][2] = ((float)rand() * (1.4f / 32767.0f) + 0.3f) * mat[10] * rnd;

        v += 8;
    }

    m_04 = 0;
}

char BLOOD_ITEM::Update(SERVICE * service, dword delta)
{
    char result = m_04;

    if (!result)
    {
        if (s_texture == -1)
            s_texture = service->v06("blood.tf");

        float gravity = (float)delta * 0.009800001f;
        float step = (float)delta * 0.001f;

        float * v = &m_vertex[0].z;

        for (int i = 0; i < 32; ++i)
        {
            m_vel[i][1] -= gravity;

            v[-2] += step * m_vel[i][0];
            v[-1] += step * m_vel[i][1];
            v[0] += step * m_vel[i][2];

            m_04 &= (v[-1] < 0.0f);

            long shade = (long)(v[-1] * 364.28571f);

            if (shade > 255)
                shade = 255;
            else if (shade < 0)
                shade = 0;

            *((dword *)(v + 3)) = (shade << 16) | (shade << 8) | shade;

            v += 8;
        }

        service->v27(0x0E, 0);
        service->v27(0x0F, 0);
        service->v27(0x1B, 1);
        service->v27(0x13, 2);
        service->v27(0x14, 2);
        service->v44(0, (dword)s_texture, 1, 1, 32, &m_vertex[0]);
        service->v27(0x1B, 0);
        return service->v27(0x0E, 1);
    }

    return result;
}
