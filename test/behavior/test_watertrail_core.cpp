#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "WaterTrail/WATER_TRAIL.h"

BOOL SEA::Init(void *)
{
    return 0;
}

long SEA::Execute(dword)
{
    return 0;
}

long SEA::Realize(dword, long)
{
    return 0;
}

long SEA::ProcessMessage(LPBYTE)
{
    return 0;
}

float SEA::WaveHeight(float, float)
{
    return 0.0f;
}

dword SEA::SetSaved(dword)
{
    return 0;
}

void SEA::f9(dword, dword, dword, dword, dword)
{
}

dword SEA::GetSaved()
{
    return 0;
}

class WaterTrailTestSea : public SEA
{
public:
    virtual BOOL Init(void *) { return 0; }
    virtual long Execute(dword) { return 0; }
    virtual long Realize(dword, long) { return 0; }
    virtual long ProcessMessage(LPBYTE) { return 0; }
    virtual float WaveHeight(float, float)
    {
        return 0.0f;
    }
    virtual dword SetSaved(dword) { return 0; }
    virtual void f9(dword, dword, dword, dword, dword) {}
    virtual dword GetSaved() { return 0; }
};

SD1_TEST(watertrail_first_spawn_uses_valid_point_and_keeps_vertices)
{
    WaterTrailTestSea *sea = new WaterTrailTestSea;
    sea->m_pMap = 0;
    sea->m_pPhaseOffsets = 0;
    sea->m_pSteps = 0;
    sea->m_pCounts = 0;
    sea->m_pRadial = 0;
    sea->m_pRingCounts = 0;
    g_sea = sea;
    WATER_TRAIL_CORE *core = new WATER_TRAIL_CORE;
    memset(core->m_vertices, 0, sizeof(core->m_vertices));
    core->accumTime = 0;
    core->pointSize = 1.0f;
    core->started = 0;
    float pointA[3] = {0.0f, 0.0f, 0.0f};
    float pointB[3] = {1.0f, 0.0f, 1.0f};

    core->Update(16, pointA, pointB, 0.0f, 1.0f, 1.0f);

    SD1_CHECK_INT(core->started, 1);
    SD1_CHECK_INT(core->m_points[0].active, 1);
    for (int pointIndex = 1; pointIndex < WATERTRAIL_POINT_COUNT; ++pointIndex)
        SD1_CHECK_INT(core->m_points[pointIndex].active, 0);
    dword *vertexWords = (dword *)core->m_vertices;
    int wordCount = (int)(sizeof(TRAIL_CORE_VERTEX) * 2 / sizeof(dword));
    for (int wordIndex = 0; wordIndex < wordCount; ++wordIndex)
        SD1_CHECK_INT(vertexWords[wordIndex], 0);
    delete core;
    g_sea = 0;
    delete sea;
}
