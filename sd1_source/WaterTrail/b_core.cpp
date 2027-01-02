#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "WATER_TRAIL.h"

WATER_TRAIL_CORE::WATER_TRAIL_CORE()
{
    accumTime = 0;
    started = 0;
    for (int i = 0; i < (int)(WATERTRAIL_COUNT_TABLE_CAPACITY); ++i)
        m_counts[i] = rand() & 3;
}

WATER_TRAIL_CORE::~WATER_TRAIL_CORE()
{
}

void WATER_TRAIL_CORE::SetTrailOffset(float value)
{
    for (int i = 0; i < (int)(WATERTRAIL_POINT_COUNT); ++i)
        m_points[i].trailOffset = value;
}

void WATER_TRAIL_CORE::SetBaseSize(float value)
{
    float scaledValue = value * 0.8f;
    for (int i = 0; i < (int)(WATERTRAIL_POINT_COUNT); ++i)
    {
        m_points[i].autoSize = 0;
        m_points[i].baseSize = scaledValue;
    }
}

int WATER_TRAIL_CORE::Spawn(int trailIndex, float px, float pz, float power, float sinv, float cosv, float size,
                            float pAx, float pAz)
{
    byte allEqual = 1;
    int minValue = (int)m_counts[0];
    int i = 1;
    int selected = 0;
    for (; i < (int)(WATERTRAIL_COUNT_TABLE_CAPACITY); ++i)
    {
        int trailCount = (int)m_counts[i];
        if (minValue > trailCount)
        {
            minValue = trailCount;
            selected = i;
        }
        allEqual = allEqual && (minValue == trailCount);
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
    for (int i = 0; i < (int)(WATERTRAIL_POINT_COUNT); ++i)
        m_points[i].Update(deltaSeconds);
    g_sea->WaveHeight(pointA[0], pointA[2]);

    if (power > 0.025f)
    {
        CVECTOR rangeStart, rangeEnd;
        memcpy(&rangeStart, pointA, sizeof(rangeStart));
        memcpy(&rangeEnd, pointB, sizeof(rangeEnd));
        CVECTOR mid;
        for (int j = 0; j < 8; ++j)
        {
            mid = rangeStart;
            mid += rangeEnd;
            mid *= 0.5f;
            if (g_sea->WaveHeight(mid.x, mid.z) > mid.y)
            {
                rangeStart = mid;
            }
            else
            {
                rangeEnd = mid;
            }
        }
        mid = rangeStart;
        mid += rangeEnd;
        mid *= 0.5f;
        if (started)
        {
            dword frames = accumTime / spawnInterval;
            CVECTOR last;
            last.x = lastX;
            last.y = rangeStart.y;
            last.z = lastZ;
            CVECTOR step;
            CVECTOR diff;
            if (frames)
            {
                diff.x = mid.x - last.x;
                diff.y = mid.y - last.y;
                diff.z = mid.z - last.z;
                step.x = diff.x / (float)frames;
                step.y = diff.y / (float)frames;
                step.z = diff.z / (float)frames;
            }
            if (frames)
            {
                float spawnX = lastX + step.x;
                float spawnY = rangeStart.y + step.y;
                float spawnZ = lastZ + step.z;
                while (frames > 0)
                {
                    int index = 0;
                    while (m_points[index].active)
                    {
                        ++index;
                        if (index >= (int)(WATERTRAIL_POINT_COUNT))
                            break;
                    }
                    if (index >= (int)(WATERTRAIL_POINT_COUNT))
                        break;
                    Spawn(index, spawnX, spawnZ, power, sinv, cosv, pointSize, pointA[0], pointA[2]);
                    spawnX += step.x;
                    accumTime -= spawnInterval;
                    --frames;
                    spawnY += step.y;
                    spawnZ += step.z;
                }
            }
            lastX = mid.x;
            lastZ = mid.z;
        }
        else
        {
            int index = 0;
            while (m_points[index].active)
            {
                ++index;
                if (index >= (int)(WATERTRAIL_POINT_COUNT))
                {
                    break;
                }
            }
            if (index < (int)(WATERTRAIL_POINT_COUNT))
            {
                Spawn(index, mid.x, mid.z, power, sinv, cosv, pointSize, pointA[0], pointA[2]);
            }
            lastX = mid.x;
            lastZ = mid.z;
            started = 1;
            accumTime = 0;
        }
    }
    else
    {
        started = 0;
    }
}

void WATER_TRAIL_CORE::Render(SERVICE *renderer, float alpha, float *color)
{
    if (g_frothTexture == INVALID_TEXTURE)
        g_frothTexture = (int)renderer->LoadTextureResource((dword) "froth.tf");
    int pointCount = 0;
    for (int i = 0; i < (int)(WATERTRAIL_POINT_COUNT); ++i)
        m_points[i].Append(m_vertices, &pointCount, alpha, color);
    renderer->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    renderer->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_ONE);
    renderer->DrawSpriteQuads(0, (dword)g_frothTexture, 1, 1, (dword)pointCount, (dword)m_vertices);
}
