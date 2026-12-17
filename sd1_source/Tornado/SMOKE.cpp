#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "TORNADO.h"

// The 0x83B0-byte smoke mesh object allocated by Tornado::Init.

TORNADO_SMOKE::TORNADO_SMOKE(int texture)
{
    int i;

    for (i = 0; i < 17; i++)
    {
        float a = (float)i * 0.39269909f;
        float s = (float)sin(a);
        m_rings[i].a = s;
        m_rings[i].b = (float)cos(a);
        m_rings[i].c = (float)i * 0.0625f;
        m_rings[i].d = s * 0.1f + 1.0f;
    }
    m_rings[16].d = m_rings[0].d;

    for (i = 0; i < 24; i++)
    {
        float t = (float)i * 0.043478262f;
        float p6 = (float)pow(t, 6.0);
        m_radial[i].radius = p6 * 31.200001f + t * 0.19999999f + 1.0f;
        m_radial[i].c = (0.25f - (t - 0.3f) * (t - 0.3f)) * 4.0f;
        m_radial[i].t = t;
        m_radial[i].p6 = p6;
        m_radial[i].zero = 0;
        m_radial[i].x100 = t * 100.0f;
        m_radial[i].y = (1.0f - (float)pow(t, 0.5)) * 76.5f;
    }

    TORNADO_SMOKE_CELL * p = m_cells;
    int k = 0;
    int row = 1;
    while (row < 0x188)
    {
        int idx = row;
        int n = 16;
        do
        {
            m_cells[k].f00 = (dword)(idx - 1);
            m_cells[k].f04 = (dword)idx;
            m_cells[k].f08 = (dword)(idx + 16);
            m_cells[k].tex0 = (dword)texture;
            m_cells[k].f10 = (dword)(idx + 16);
            m_cells[k].f14 = (dword)idx;
            m_cells[k].f18 = (dword)(idx + 17);
            m_cells[k].tex1 = (dword)texture;
            idx++;
            k++;
        } while (--n);
        row += 17;
    }

    m_mesh.cellCount = 0x2E0;
    m_mesh.f14 = 0;
    m_mesh.f18 = 0;
    m_mesh.f00 = 0;
    m_mesh.cells = p;
    m_mesh.vertices = m_vertices;
    m_mesh.vertexCount = 0x198;

    m_838C = (float)rand() * 0.00019175345f;
    m_8390 = (float)rand() * 0.00019175345f;
    m_8394 = (float)rand() * 0.00019175345f;
    m_8398 = (float)rand() * 0.00019175345f;
    m_839C = (float)rand() * 0.00019175345f;
    m_83A0 = (float)rand() * 0.00019175345f;
    m_83A4 = (float)rand() * 0.00019175345f;
}

void TORNADO_SMOKE::Update(float delta)
{
    int i, j;

    m_838C -= delta * 1.9f;
    while (m_838C < 0.0f)
        m_838C += 1.0f;

    m_8390 -= delta * 0.4f;
    while (m_8390 < 0.0f)
        m_8390 += 20.0f;

    m_839C += delta * 0.005f;
    while (m_839C > 6.2831855f)
        m_839C -= 6.2831855f;

    m_83A0 += delta * 0.0023f;
    while (m_83A0 > 6.2831855f)
        m_83A0 -= 6.2831855f;

    m_8394 += (float)cos(m_839C) * delta * 0.09f;
    while (m_8394 > 6.2831855f)
        m_8394 -= 6.2831855f;

    m_8398 += (float)cos(m_83A0) * delta * 0.073f;
    while (m_8398 > 6.2831855f)
        m_8398 -= 6.2831855f;

    m_83A4 += (0.4f - (float)rand() * 0.000021362956f) * delta * 2.1f;
    while (m_83A4 < 0.0f)
        m_83A4 += 6.2831855f;

    for (i = 0; i < 17; i++)
    {
        m_rings[i].d = (float)sin((float)i * 0.39269909f + m_8394 * 4.0500002f)
                       * 0.1f + 1.0f;
    }

    int k = 0;
    for (i = 0; i < 24; i++)
    {
        float offX = (float)sin(m_radial[i].t * 3.6000001f + m_8394)
                     * m_radial[i].c * 8.0f;
        float offZ = (float)sin(m_radial[i].t * 2.9200001f + m_8398)
                     * m_radial[i].c * 8.0f;

        if (i == 0)
        {
            m_83A8 = offX;
            m_83AC = offZ;
        }

        for (j = 0; j < 17; j++, k++)
        {
            float brightness = (float)sin((m_radial[i].t * 4.3000002f
                                           + m_83A4) * m_rings[j].d);
            brightness = (brightness + 1.0f) * 0.5f;
            double square = (double)brightness * brightness;
            float sq = (float)square;
            int brightnessByte = (int)(sq * m_radial[i].y);
            dword c = (dword)brightnessByte;

            m_vertices[k].color = (c << 16) | (c << 8) | c;
            m_vertices[k].back = 0xFF000000;
            m_vertices[k].x = m_rings[j].a * m_radial[i].radius + offX;
            m_vertices[k].f04 = m_radial[i].x100;
            float radius = m_radial[i].radius;
            m_vertices[k].z = radius * m_rings[j].b + offZ;
            m_vertices[k].tw = m_rings[j].c + m_838C;
            m_vertices[k].th = m_radial[i].t * 20.0f + m_8390;
        }
    }
}
