#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "WATER_TRAIL.h"

// ---- TRAIL_POINT ---------------------------------------------------------

TRAIL_POINT::TRAIL_POINT()
{
    active = 0;
    m_3D = 1;
    m_34 = 0.8f;
    m_2C = 0.8f;
}

TRAIL_POINT::~TRAIL_POINT()
{
}

int TRAIL_POINT::Reset(int slot, float px, float pz, float power, float sinv,
                       float cosv, float size, float pAx, float pAz)
{
    float v25 = size * 4.0f;
    age = 0.0f;
    float v12 = ((float)rand() * 2.4414809e-5f + 0.5f) * 0.7f;
    life = v12;
    invLife = 1.0f / v12;
    float v13 = ((0.7f - (float)rand() * 4.2725911e-5f) * v25 + 1.0f) * power;
    vx = v13 * sinv;
    vz = v13 * cosv;
    float v14 = ((float)rand() * 3.0518511e-6f + 0.9f) * size * 0.9f;
    float v32 = -(v14 * cosv);
    float v15 = v14 * sinv;
    float v33;
    float v30;
    if (slot & 0x20)
    {
        v33 = v32 + pAx - sinv * m_34 * 0.35f;
        v30 = v15 + pAz - cosv * m_34 * 0.35f;
    }
    else
    {
        v33 = pAx - v32 - sinv * m_34 * 0.35f;
        v30 = pAz - v15 - cosv * m_34 * 0.35f;
    }
    float v18 = (float)rand() * 9.5370342e-7f
              + (float)(slot & 0x1F) * 0.03125f;
    x = (v33 - px) * v18 + px;
    z = (v30 - pz) * v18 + pz;
    y = g_sea->WaveHeight(x, z);
    float v20 = v13 * 10.0f;
    float v27 = v20;
    if (v20 <= 1.0f)
    {
        if (v27 < 0.3f)
            v27 = 0.3f;
    }
    else
    {
        v27 = 1.0f;
    }
    if (m_3D)
        m_28 = v25 * 0.8f;
    float v29 = 1.0f - v18;
    m_2C = (v29 * 0.2f + 0.8f) * m_28 * v27;
    float v22 = ((float)rand() * 4.8829617e-5f + 0.2f) * v27;
    float v23 = v22 + v22;
    m_30 = v23;
    if (v23 < 0.0f)
        m_30 = 0.0f;
    if (m_30 > 1.0f)
        m_30 = 1.0f;
    m_24 = (v29 * 0.4f + 0.6f) * v25 * v27 * 0.04f;
    int result = rand();
    active = 1;
    m_38 = (float)result * 0.00019175345f;
    return result;
}

void TRAIL_POINT::Update(float delta)
{
    if (active)
    {
        age += delta;
        x += delta * vx;
        z += delta * vz;
        if (age > life)
            active = 0;
    }
}

void TRAIL_POINT::Append(TRAIL_CORE_VERTEX * buffer, int * count, float alpha,
                         float * color)
{
    if (!active)
        return;

    float v15 = invLife * age;
    float v7 = (float)pow((double)(1.0f - v15), 0.5f) * m_30 * alpha * 0.5f;
    int v8 = (int)(v7 * color[0]);
    int v9 = (int)(v7 * color[1]);
    int v10 = (int)(v7 * color[2]);
    if (v8 > 255)
        v8 = 255;
    else if (v8 < 0)
        v8 = 0;
    if (v9 > 255)
        v9 = 255;
    else if (v9 < 0)
        v9 = 0;
    if (v10 > 255)
        v10 = 255;
    else if (v10 < 0)
        v10 = 0;

    int index = *count;
    TRAIL_CORE_VERTEX * v = &buffer[index];
    v->m_00 = 0;
    v->diffuse = (v10 | ((v9 | (v8 << 8)) << 8));
    v->m_1C = 0;
    v->m_10 = (v15 + 1.0f) * 0.5f * m_2C;
    v->m_14 = m_38;
    v->x = x;
    v->z = z;
    v->y = ((0.25f - (v15 - 0.5f) * (v15 - 0.5f)) * 4.0f - 0.5f)
           * m_24 + y;
    *count = index + 1;
}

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
