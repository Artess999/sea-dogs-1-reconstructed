#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "WATER_TRAIL.h"

// ---- WATER_TRAIL_CORE ----------------------------------------------------

WATER_TRAIL_CORE::WATER_TRAIL_CORE()
{
    accumTime = 0;
    started = 0;
    for (int i = 0; i < 64; ++i)
        m_counts[i] = rand() & 3;
}

WATER_TRAIL_CORE::~WATER_TRAIL_CORE()
{
}

void WATER_TRAIL_CORE::SetTrailOffset(float value)
{
    for (int i = 0; i < 128; ++i)
        m_points[i].trailOffset = value;
}

void WATER_TRAIL_CORE::SetBaseSize(float value)
{
    float scaledValue = value * 0.8f;
    TRAIL_POINT *point = m_points;
    int remaining = 128;
    do
    {
        point->autoSize = 0;
        point->baseSize = scaledValue;
        ++point;
    } while (--remaining);
}

int WATER_TRAIL_CORE::Spawn(int trailIndex, float px, float pz, float power, float sinv, float cosv, float size,
                            float pAx, float pAz)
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
    return m_points[trailIndex].Reset(selected, px, pz, power, sinv, cosv, size, pAx, pAz);
}

void WATER_TRAIL_CORE::Update(dword delta, float *pointA, float *pointB, float sinv, float cosv, float power)
{
    float adjustedSize = pointSize + 0.5f;
    if (adjustedSize < 0.01f)
        adjustedSize = 0.01f;
    spawnInterval = TruncToDword(10.0f / adjustedSize);
    accumTime += delta;
    float deltaSeconds = (float)delta * 0.001f;
    for (int i = 0; i < 128; ++i)
        m_points[i].Update(deltaSeconds);
    (void)g_sea->WaveHeight(pointA[0], pointA[2]);

    if (power <= 0.025f)
    {
        started = 0;
        return;
    }

    float ax = pointA[0], ay = pointA[1], az = pointA[2];
    float bx = pointB[0], by = pointB[1], bz = pointB[2];
    for (int j = 0; j < 8; ++j)
    {
        float sampleX = (bx + ax) * 0.5f;
        float sampleY = (by + ay) * 0.5f;
        float sampleZ = (bz + az) * 0.5f;
        if (g_sea->WaveHeight(sampleX, sampleZ) <= sampleY)
        {
            bx = sampleX;
            by = sampleY;
            bz = sampleZ;
        }
        else
        {
            ax = sampleX;
            ay = sampleY;
            az = sampleZ;
        }
    }
    float midX = (bx + ax) * 0.5f;
    float midY = (by + ay) * 0.5f;
    float midZ = (bz + az) * 0.5f;

    if (!started)
    {
        Spawn(128, midX, midZ, power, sinv, cosv, pointSize, pointA[0], pointA[2]);
        lastX = midX;
        lastZ = midZ;
        started = 1;
        accumTime = 0;
        return;
    }

    dword frames = accumTime / spawnInterval;
    float lastSpawnX = lastX;
    float lastSpawnZ = lastZ;
    if (frames)
    {
        float stepX = (midX - lastSpawnX) / (float)frames;
        float stepY = (midY - ay) / (float)frames;
        float stepZ = (midZ - lastSpawnZ) / (float)frames;
        float spawnX = lastSpawnX + stepX;
        float spawnY = ay + stepY;
        float spawnZ = lastSpawnZ + stepZ;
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
            Spawn(index, spawnX, spawnZ, power, sinv, cosv, pointSize, pointA[0], pointA[2]);
            spawnX += stepX;
            accumTime -= spawnInterval;
            --frames;
            spawnY += stepY;
            spawnZ += stepZ;
        }
    }
    lastX = midX;
    lastZ = midZ;
}

void WATER_TRAIL_CORE::Render(SERVICE *renderer, float alpha, float *color)
{
    if (g_frothTexture == -1)
        g_frothTexture = (int)renderer->LoadTextureResource((dword)g_frothTextureName);
    int count = 0;
    for (int i = 0; i < 128; ++i)
        m_points[i].Append(m_vertices, &count, alpha, color);
    renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    renderer->DrawSpriteQuads(0, (dword)g_frothTexture, 1, 1, (dword)count, (dword)m_vertices);
}
