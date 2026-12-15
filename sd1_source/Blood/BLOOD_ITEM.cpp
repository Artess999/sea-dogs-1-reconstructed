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

    for (int i = 0; i < 32; ++i)
    {
        m_vertex[i].m_00 = 0;
        m_vertex[i].x = px;
        m_vertex[i].y = py;
        m_vertex[i].z = pz;
        m_vertex[i].u = 0.005f;
        m_vertex[i].m_14 = 0;
        m_vertex[i].color = 0xFFFFFF;
        m_vertex[i].m_1C = 0;

        float rnd = (float)rand() * (1.5f / 32767.0f) + 0.5f;

        m_vel[i][0] = ((float)rand() * (1.4f / 32767.0f) + 0.3f) * rnd * mat[8];
        m_vel[i][1] = ((float)rand() * (0.6f / 32767.0f) + 0.7f) * mat[9] * rnd;
        m_vel[i][2] = ((float)rand() * (1.4f / 32767.0f) + 0.3f) * mat[10] * rnd;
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

        for (int i = 0; i < 32; ++i)
        {
            m_vel[i][1] -= gravity;

            m_vertex[i].x += step * m_vel[i][0];
            m_vertex[i].y += step * m_vel[i][1];
            m_vertex[i].z += step * m_vel[i][2];

            m_04 &= (m_vertex[i].y < 0.0f);

            long shade = (long)(m_vertex[i].y * 364.28571f);

            if (shade > 255)
                shade = 255;
            else if (shade < 0)
                shade = 0;

            m_vertex[i].color = (dword)((shade << 16) | (shade << 8) | shade);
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
