#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "TORNADO.h"

TORNADO_SMOKE::TORNADO_SMOKE(int texture)
{
    int i;

    for (i = 0; i < (int)(sizeof(m_rings) / sizeof(m_rings[0])); i++)
    {
        float angle = (float)i * 0.39269909f;
        float sinAngle = (float)sin(angle);
        m_rings[i].sinAngle = sinAngle;
        m_rings[i].cosAngle = (float)cos(angle);
        m_rings[i].u = (float)i * 0.0625f;
        m_rings[i].scale = sinAngle * 0.1f + 1.0f;
    }
    m_rings[(int)(sizeof(m_rings) / sizeof(m_rings[0])) - 1].scale = m_rings[0].scale;

    for (i = 0; i < (int)(sizeof(m_radial) / sizeof(m_radial[0])); i++)
    {
        float radialParam = (float)i * 0.043478262f;
        float power6 = (float)pow(radialParam, 6.0);
        m_radial[i].radius = power6 * 31.200001f + radialParam * 0.19999999f + 1.0f;
        m_radial[i].wobble = (0.25f - (radialParam - 0.3f) * (radialParam - 0.3f)) * 4.0f;
        m_radial[i].param = radialParam;
        m_radial[i].power6 = power6;
        m_radial[i].unk_10 = 0;
        m_radial[i].height = radialParam * 100.0f;
        m_radial[i].brightness = (1.0f - (float)pow(radialParam, 0.5)) * 76.5f;
    }

    TORNADO_SMOKE_CELL *cell = m_cells;
    int cellIndex = 0;
    int rowStart = 1;
    while (rowStart < 1 + TORNADO_SMOKE_CELL_ROWS * TORNADO_SMOKE_RINGS)
    {
        for (int column = 0; column < TORNADO_SMOKE_CELL_COLUMNS; column++, cellIndex++)
        {
            m_cells[cellIndex].index0 = (dword)(rowStart + column - 1);
            m_cells[cellIndex].index1 = (dword)(rowStart + column);
            m_cells[cellIndex].index2 = (dword)(rowStart + column + TORNADO_SMOKE_CELL_COLUMNS);
            m_cells[cellIndex].texture0 = (dword)texture;
            m_cells[cellIndex].index3 = (dword)(rowStart + column + TORNADO_SMOKE_CELL_COLUMNS);
            m_cells[cellIndex].index4 = (dword)(rowStart + column);
            m_cells[cellIndex].index5 = (dword)(rowStart + column + TORNADO_SMOKE_RINGS);
            m_cells[cellIndex].texture1 = (dword)texture;
        }
        rowStart += TORNADO_SMOKE_RINGS;
    }

    m_mesh.cellCount = (dword)(sizeof(m_cells) / sizeof(m_cells[0]) * TORNADO_SMOKE_TRIANGLES_PER_CELL);
    m_mesh.unk_14 = 0;
    m_mesh.unk_18 = 0;
    m_mesh.m_flags = 0;
    m_mesh.cells = cell;
    m_mesh.vertices = m_vertices;
    m_mesh.vertexCount = (dword)(sizeof(m_vertices) / sizeof(m_vertices[0]));

    m_texScrollU = (float)rand() * 0.00019175345f;
    m_texScrollV = (float)rand() * 0.00019175345f;
    m_ringPhase = (float)rand() * 0.00019175345f;
    m_radialPhase = (float)rand() * 0.00019175345f;
    m_ringDriftAngle = (float)rand() * 0.00019175345f;
    m_radialDriftAngle = (float)rand() * 0.00019175345f;
    m_brightnessPhase = (float)rand() * 0.00019175345f;
}

void TORNADO_SMOKE::Update(float delta)
{
    int i, j;

    m_texScrollU -= delta * 1.9f;
    while (m_texScrollU < 0.0f)
        m_texScrollU += 1.0f;

    m_texScrollV -= delta * 0.4f;
    while (m_texScrollV < 0.0f)
        m_texScrollV += 20.0f;

    m_ringDriftAngle += delta * 0.005f;
    while (m_ringDriftAngle > 6.2831855f)
        m_ringDriftAngle -= 6.2831855f;

    m_radialDriftAngle += delta * 0.0023f;
    while (m_radialDriftAngle > 6.2831855f)
        m_radialDriftAngle -= 6.2831855f;

    m_ringPhase += (float)cos(m_ringDriftAngle) * delta * 0.09f;
    while (m_ringPhase > 6.2831855f)
        m_ringPhase -= 6.2831855f;

    m_radialPhase += (float)cos(m_radialDriftAngle) * delta * 0.073f;
    while (m_radialPhase > 6.2831855f)
        m_radialPhase -= 6.2831855f;

    m_brightnessPhase += (0.4f - (float)rand() * 0.000021362956f) * delta * 2.1f;
    while (m_brightnessPhase < 0.0f)
        m_brightnessPhase += 6.2831855f;

    for (i = 0; i < (int)(sizeof(m_rings) / sizeof(m_rings[0])); i++)
    {
        m_rings[i].scale = (float)sin((float)i * 0.39269909f + m_ringPhase * 4.0500002f) * 0.1f + 1.0f;
    }

    int vertexIndex = 0;
    for (i = 0; i < (int)(sizeof(m_radial) / sizeof(m_radial[0])); i++)
    {
        float offX = (float)sin(m_radial[i].param * 3.6000001f + m_ringPhase) * m_radial[i].wobble * 8.0f;
        float offZ = (float)sin(m_radial[i].param * 2.9200001f + m_radialPhase) * m_radial[i].wobble * 8.0f;

        if (i == 0)
        {
            m_offsetX = offX;
            m_offsetZ = offZ;
        }

        for (j = 0; j < (int)(sizeof(m_rings) / sizeof(m_rings[0])); j++, vertexIndex++)
        {
            float brightness = (float)sin((m_radial[i].param * 4.3000002f + m_brightnessPhase) * m_rings[j].scale);
            brightness = (brightness + 1.0f) * 0.5f;
            double brightnessSquared = (double)brightness * brightness;
            float brightnessSq = (float)brightnessSquared;
            int brightnessByte = (int)(brightnessSq * m_radial[i].brightness);
            dword channel = (dword)brightnessByte;

            m_vertices[vertexIndex].color = (channel << 16) | (channel << 8) | channel;
            m_vertices[vertexIndex].back = 0xFF000000;
            m_vertices[vertexIndex].x = m_rings[j].sinAngle * m_radial[i].radius + offX;
            m_vertices[vertexIndex].y = m_radial[i].height;
            float radialRadius = m_radial[i].radius;
            m_vertices[vertexIndex].z = radialRadius * m_rings[j].cosAngle + offZ;
            m_vertices[vertexIndex].tw = m_rings[j].u + m_texScrollU;
            m_vertices[vertexIndex].th = m_radial[i].param * 20.0f + m_texScrollV;
        }
    }
}
