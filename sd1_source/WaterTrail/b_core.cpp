#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "WATER_TRAIL.h"

// ---- WATER_TRAIL_CORE ----------------------------------------------------

WATER_TRAIL_CORE::WATER_TRAIL_CORE()
{
    m_4104 = 0;
    m_410C = 0;
    for (int i = 0; i < 64; ++i)
        m_counts[i] = rand() & 3;
}

WATER_TRAIL_CORE::~WATER_TRAIL_CORE()
{
}

void WATER_TRAIL_CORE::SetField34(float value)
{
    for (int i = 0; i < 128; ++i)
        m_points[i].m_34 = value;
}

void WATER_TRAIL_CORE::SetField28(float value)
{
    float v = value * 0.8f;
    TRAIL_POINT * p = m_points;
    int n = 128;
    do
    {
        p->m_3D = 0;
        p->m_28 = v;
        ++p;
    }
    while (--n);
}

int WATER_TRAIL_CORE::Spawn(int trailIndex, float px, float pz, float power,
                            float sinv, float cosv, float size, float pAx,
                            float pAz)
{
    int minValue = (int)m_counts[0];
    int selected = 0;
    byte allEqual = 1;
    for (int i = 1; i < 64; ++i)
    {
        int value = (int)m_counts[i];
        if (minValue > value)
        {
            minValue = value;
            selected = i;
        }
        allEqual = allEqual && (minValue == value);
    }
    if (allEqual || (rand() & 0xF) != 0)
        selected = rand() & 0x3F;
    ++m_counts[selected];
    return m_points[trailIndex].Reset(selected, px, pz, power, sinv, cosv,
                                      size, pAx, pAz);
}

void WATER_TRAIL_CORE::Update(dword delta, float * pA, float * pB,
                              float sinv, float cosv, float power)
{
    float v8 = m_4108 + 0.5f;
    if (v8 < 0.01f)
        v8 = 0.01f;
    m_4118 = (dword)(int)(10.0f / v8);
    m_4104 += delta;
    float dt = (float)delta * 0.001f;
    for (int i = 0; i < 128; ++i)
        m_points[i].Update(dt);
    (void)g_sea->WaveHeight(pA[0], pA[2]);

    if (power <= 0.025f)
    {
        m_410C = 0;
        return;
    }

    float ax = pA[0], ay = pA[1], az = pA[2];
    float bx = pB[0], by = pB[1], bz = pB[2];
    for (int j = 0; j < 8; ++j)
    {
        float mx = (bx + ax) * 0.5f;
        float my = (by + ay) * 0.5f;
        float mz = (bz + az) * 0.5f;
        if (g_sea->WaveHeight(mx, mz) <= my)
        {
            bx = mx;
            by = my;
            bz = mz;
        }
        else
        {
            ax = mx;
            ay = my;
            az = mz;
        }
    }
    float midx = (bx + ax) * 0.5f;
    float midy = (by + ay) * 0.5f;
    float midz = (bz + az) * 0.5f;

    if (!m_410C)
    {
        Spawn(128, midx, midz, power, sinv, cosv, m_4108, pA[0], pA[2]);
        m_4110 = midx;
        m_4114 = midz;
        m_410C = 1;
        m_4104 = 0;
        return;
    }

    dword frames = m_4104 / m_4118;
    float lastX = m_4110;
    float lastZ = m_4114;
    if (frames)
    {
        float stepX = (midx - lastX) / (float)frames;
        float stepY = (midy - ay) / (float)frames;
        float stepZ = (midz - lastZ) / (float)frames;
        float px = lastX + stepX;
        float py = ay + stepY;
        float pz = lastZ + stepZ;
        while (frames > 0)
        {
            int index = 0;
            while (m_points[index].active)
            {
                ++index;
                if (index >= 128)
                    break;
            }
            if (index >= 128)
                break;
            Spawn(index, px, pz, power, sinv, cosv, m_4108, pA[0], pA[2]);
            px += stepX;
            m_4104 -= m_4118;
            --frames;
            py += stepY;
            pz += stepZ;
        }
    }
    m_4110 = midx;
    m_4114 = midz;
}

void WATER_TRAIL_CORE::Render(SERVICE * renderer, float alpha, float * color)
{
    if (g_frothTexture == -1)
        g_frothTexture = (int)renderer->v06(g_frothTextureName);
    int count = 0;
    for (int i = 0; i < 128; ++i)
        m_points[i].Append(m_vertices, &count, alpha, color);
    renderer->v27(19, 2);
    renderer->v27(20, 2);
    renderer->v44(0, (dword)g_frothTexture, 1, 1, (dword)count, m_vertices);
}
