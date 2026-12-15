#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "TORNADO.h"

// The particle subsystem embedded at Tornado+0x16C.

TORNADO_PARTICLES::TORNADO_PARTICLES()
{
    for (int i = 0; i < 256; i++)
        m_states[i].g = 3.0f;
    m_timer = 16.0f;
}

TORNADO_PARTICLES::~TORNADO_PARTICLES()
{
}

void TORNADO_PARTICLES::Update(float delta, float x, float z)
{
    m_timer += delta * 3.0f;
    m_count = 0;

    for (int i = 0; i < 256; i++)
    {
        TORNADO_PARTICLE_STATE * s = &m_states[i];

        if (s->g < 3.0f)
        {
            s->a += delta * s->b;
            s->c += delta * s->d;
            s->e += delta * s->f;
            s->g += delta;
        }
        else if (m_timer >= 1.0f)
        {
            s->g = (float)rand() * 0.000045777764f;
            s->a = (float)rand() * 0.000027466658f + 0.5f;
            s->b = ((float)rand() * 0.000015259255f + 0.5f) * 0.8f;
            s->c = (float)rand() * 0.00019175345f;
            s->d = ((float)rand() * 0.000015259255f + 0.5f) * 1.5f;
            s->e = (float)rand() * 0.0000030518511f;
            float t = (float)rand() * 0.000024414809f + 0.2f;
            s->f = t * t + t * t;
        }

        if (s->g < 3.0f)
        {
            float v = s->g * 0.33333334f;
            m_vertices[m_count].f00 = 0;
            m_vertices[m_count].x = (float)sin(s->c) * s->a + x;
            m_vertices[m_count].f08 = s->e;
            m_vertices[m_count].z = (float)cos(s->c) * s->a + z;
            m_vertices[m_count].f14 = 0;
            m_vertices[m_count].size = (float)sqrt(v) + (float)sqrt(v);
            m_vertices[m_count].index = (dword)(int)(v * 15.0f);
            m_vertices[m_count].color = 0xFFFFFF;
            m_count++;
        }
    }
}
