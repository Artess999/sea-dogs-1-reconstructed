#include <windows.h>
#include <math.h>
#include <string.h>
#include "SEA.h"

// Module .data strings (the reference keeps two separate "coordinator"
// copies, one for Init and one for Realize).
static char g_coordinatorInit[] = "coordinator";
static char g_coordinator[] = "coordinator";
static char g_island[] = "island";

// Wave tables in .data/.bss, in the reference layout order.
static float g_waveCoef[14] = {0};           // 0x1000BB14 (rows at +4..)
static float g_ampSq[4] = {0};               // 0x1000BB50
static float g_amp[4] = {0};                 // 0x1000BB60
static float g_waveTime = 0;                 // 0x1000BB70
static float g_cosTable[1023] = {0};         // 0x1000BB74
static float g_sinWave[4] = {0};             // 0x1000CB70 (index 1..3 = CB74..)
static float g_heightAbs = 0;                // 0x1000CB84
static float g_heightSum = 0;                // 0x1000CB8C
static float g_heightInv = 0;                // 0x1000CBA0
static float g_phaseData[14] = {0};          // 0x1000CBA8
static float g_cosWave[4] = {0};             // 0x1000CBE0 (index 1..3 = CBE4..)
static float g_tableScale = 0;               // 0x1000CBF4

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    SEA * sea = new SEA;
    if (sea == 0)
        return 0;
    g_tableScale = 1024.0f / 6.28318530717958647692f;
    return sea;
}

SEA_BASE::SEA_BASE()
{
    memset(unk_84, 0, sizeof(unk_84));
    memset(unk_104, 0, sizeof(unk_104));
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_10 = (dword)-1;
}

dword SEA_BASE::Init(void * api)
{
    (void)api;
    m_0C = 0x10;
    return 1;
}

dword SEA_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword SEA_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

dword SEA_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword SEA_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword SEA_BASE::Set6(float v0, float v1, float v2, float v3, float v4,
                     float v5)
{
    m_value[0] = v0;
    m_value[1] = v1;
    m_value[2] = v2;
    m_value[3] = v3;
    m_value[4] = v4;
    m_value[5] = v5;
    return 1;
}

void SEA_MATRIX::Build(float tx, float ty, float tz, float ax, float ay,
                       float az, float unused)
{
    (void)unused;
    float ca = (float)cos(ay);
    float sa = (float)sin(ay);
    float cx = (float)cos(ax);
    float sx = (float)sin(ax);
    float cz = (float)cos(az);
    float sz = (float)sin(az);

    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[12] = tx;
    m[13] = ty;
    m[14] = tz;
    m[15] = 1.0f;

    m[0] = sz * sx * sa + cz * ca;
    m[1] = sz * cx;
    m[2] = sz * sx * ca - cz * sa;
    m[4] = cz * sx * sa - sz * ca;
    m[5] = cz * cx;
    m[6] = cz * sx * ca + sz * sa;
    m[8] = cx * sa;
    m[9] = -sx;
    m[10] = cx * ca;
}

// Generate the 1024-entry cosine table at 0x1000BB74.
void SEA::GenerateCosTable()
{
    int i = 0;
    float * p = g_cosTable;
    do
    {
        float angle = (float)i * 0.0061359233f;
        ++p;
        ++i;
        *(p - 1) = (float)cos(angle);
    }
    while ((int)p < (int)(g_cosTable + 1024));

    m_38210 = m_382A8;
    m_38208 = (float)(int)m_382A4;
    m_38240 = (float)m_382B0;
    m_381E4 = 10.0f;
    m_381E8 = 2;
    m_381EC = 3;
    m_381F0 = 7.0f;
    m_381F4 = 0.0081f;
    m_381F8 = 0.74f;
    m_381FC = 5.0f;
    m_38200 = 4.0f;
    m_38204 = 0;
    m_3820C = 0.7f;
    m_38214 = 1.0f;
    m_38234 = 200;
    m_38228 = 0;
    m_3822C = 0;
}

// Generate the directional wave coefficients (0x10002C50).
void SEA::BuildWaveTables()
{
    unsigned int i = 0;
    unsigned int count = m_381E8;
    unsigned int n = count + 1;
    if (n > 0)
    {
        float * angle = m_angles;
        do
        {
            float cv = (float)cos(*angle);
            ++i;
            ++angle;
            g_cosWave[i] = cv * m_38208;
            g_sinWave[i] = (float)sin(*(angle - 1)) * m_38208;
        }
        while (i < n);
    }

    float * walk = g_phaseData;
    unsigned int row = 0;
    float * rowStart = g_phaseData;
    unsigned int result;
    do
    {
        if (walk != g_phaseData + 4)
            g_ampSq[row] = g_amp[row] * g_amp[row] * 0.102040812f;

        unsigned int j = 1;
        if (j <= count)
        {
            do
            {
                int r = rand();
                count = m_381E8;
                ++j;
                *walk++ = (float)r * 0.00019175345f;
            }
            while (j <= count);
            walk = rowStart;
        }
        result = m_381EC;
        ++row;
        walk += 4;
        rowStart = walk;
    }
    while (row <= result);

    unsigned int result2 = m_381EC;
    g_heightSum = 0.0f;
    if (result2 >= 1)
    {
        float * out = &g_waveCoef[4];
        float * amp = &g_amp[1];
        float * outStart = &g_waveCoef[4];
        unsigned int outer = result2;
        do
        {
            unsigned int inner = m_381E8;
            if (inner >= 1)
            {
                float * angle = &m_angles[1];
                float curAmp = *amp;
                do
                {
                    float v24;
                    if (curAmp == 0.0f)
                    {
                        v24 = 0.000001f;
                    }
                    else
                    {
                        float arg =
                            (6825.5249f /
                             (m_381F0 * m_381F0 * m_381F0 * m_381F0)) *
                            -1.0f /
                            (float)pow(curAmp, (double)m_38200);
                        v24 = (float)exp(arg) *
                              (0.77792406f /
                               (float)pow(curAmp, (double)m_381FC));
                    }
                    float cv = (float)cos(*angle);
                    float v23 = cv;
                    float v17 = cv * v23 * 0.63661975f;
                    v17 = v17 * v24;
                    float v18 = (float)pow(v17 + v17, 0.5f);
                    *out = v18;
                    ++out;
                    ++angle;
                    --inner;
                    g_heightSum = v18 + g_heightSum;
                }
                while (inner);
            }
            out = outStart + 4;
            ++amp;
            outStart += 4;
        }
        while (--outer != 0);
    }

    g_heightAbs = (float)fabs(g_heightSum);
    g_heightInv = 125.0f / g_heightAbs;
}

dword SEA::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_saved10 = m_10;
    m_10 = (dword)&m_38180;
    m_pBlocks = m_blocks;
    m_38180 = 0;
    m_pVertices = m_vertices;

    unk_110 = SEA_VEC3(0.0f, 0.0f, 0.0f);
    unk_128 = SEA_VEC3(0.0f, 0.0f, 0.0f);
    unk_11C = SEA_VEC3(99999.0f, 99999.0f, 99999.0f);

    m_islandHandle = (dword)-1;
    m_islandRow = (dword)-1;
    m_0C = 0x51;
    m_38190 = 0;
    unk_134 = 99999.0f;
    m_mapWidth = 0;
    m_mapHeight = 0;
    m_pMap = 0;
    m_originX = 0.0f;
    m_originZ = 0.0f;
    m_gridStep = 0.6666666f;
    m_density = 1.5000001f;
    m_381D8 = 1.0f;
    m_time = 0;
    m_382A0 = 0.0003f;
    m_382A4 = 64;
    m_382A8 = 0.0005f;
    m_382B0 = 130;
    m_381D0 = 1.0f;
    m_381D4 = 1024.0f;
    m_382C0 = 6;
    m_382C8 = 0.0f;
    m_382C4 = 0.05f;
    m_382CC = 0.04f;
    m_382D0 = 36;
    m_382D4 = 0.0f;
    m_382D8 = 0.0f;

    m_pPhaseOffsets = new float[m_382C0];
    m_pSteps = new float[m_382C0];
    m_pCounts = new dword[m_382C0];
    m_pRingCounts = new dword[m_382C0];

    int count = (int)m_382C0;
    float *pOff = m_pPhaseOffsets;
    dword *pCnt = m_pCounts;
    float *pStep = m_pSteps;
    float step = m_382C4;
    for (int i = 0; i < count; ++i)
    {
        pCnt[i] = 3;
        pOff[i] = 0.0f;
        pStep[i] = step;
        step = step + step;
    }

    dword *pCountWalk = m_pCounts;
    pCountWalk[0] = 7;
    pCountWalk[1] = 4;
    dword total = 0;
    for (i = 0; i < count; ++i)
        total += pCountWalk[i] + 1;

    m_pRadial = new float[0x4000 / sizeof(float)];

    g_amp[0] = 0.0f;
    g_amp[1] = 0.87374097f;
    g_amp[2] = 1.18143296f;
    g_amp[3] = 1.42097998f;
    g_waveTime = 1.67267096f;
    g_cosTable[0] = 2.59677005f;

    m_angles[0] = 0.0f;
    m_angles[1] = -1.01100004f;
    m_angles[2] = -0.41100001f;
    m_angles[3] = 0.148f;
    m_angles[4] = 0.412f;
    m_angles[5] = 0.0f;
    m_angles[6] = 0.0f;

    GenerateCosTable();
    BuildWaveTables();
    Realize(1);

    m_381A0 = 0;
    SEA_COORDINATOR * coord = (SEA_COORDINATOR *)m_api->v40(
        m_api->v42(g_coordinatorInit, 0));
    if (coord)
        coord->SetInt(12, m_time);

    return 1;
}

dword SEA::Realize(dword delta)
{
    SEA_COORDINATOR * coord = (SEA_COORDINATOR *)m_api->v40(
        m_api->v42(g_coordinator, 0));
    if (coord)
    {
    m_time = coord->GetInt(12);
    m_382A0 = coord->GetFloat(6);

    float f7 = coord->GetFloat(7);
    m_38210 = f7;
    m_382A8 = f7;

    m_381D4 = coord->GetFloat(8);
    m_381D8 = (float)coord->GetInt(9);

    int c1 = coord->GetInt(4);
    int c2 = coord->GetInt(5);
    m_17C = (float)coord->GetInt(6);
    m_color1 = SEA_VEC3((float)(c1 >> 16), (float)((c1 >> 8) & 0xFF),
                        (float)(c1 & 0xFF));
    m_color2 = SEA_VEC3((float)(c2 >> 16), (float)((c2 >> 8) & 0xFF),
                        (float)(c2 & 0xFF));

    coord->GetVector(0, m_158.v);

    int cfg = coord->GetInt(3);
    if (m_382A4 != (dword)cfg)
    {
        m_382A4 = (dword)cfg;
        g_amp[0] = 0.0f;
        g_amp[1] = 0.87374097f;
        g_amp[2] = 1.18143296f;
        g_amp[3] = 1.42097998f;
        g_waveTime = 1.67267096f;
        g_cosTable[0] = 2.59677005f;
        m_angles[0] = 0.0f;
        m_angles[1] = -1.01100004f;
        m_angles[2] = -0.41100001f;
        m_angles[3] = 0.148f;
        m_angles[4] = 0.412f;
        m_angles[5] = 0.0f;
        m_angles[6] = 0.0f;
        GenerateCosTable();
        BuildWaveTables();
        Realize(1);
    }

    dword islandHandle = m_api->v42(g_island, 0);
    if (islandHandle != m_islandHandle)
    {
        m_islandHandle = islandHandle;
        SEA_ISLAND * island = (SEA_ISLAND *)m_api->v40(islandHandle);
        if (!island)
            return 0;

        m_originX = island->m_B4;
        m_originZ = island->m_BC;
        m_mapWidth = (int)((island->m_11C + island->m_11C) / m_gridStep);
        m_mapHeight = (int)((island->m_124 + island->m_124) / m_gridStep);

        if (m_pMap)
            delete [] m_pMap;
        m_pMap = new char[m_mapWidth * m_mapHeight];
        if (m_pMap)
        {
            memset(m_pMap, 1, m_mapWidth * m_mapHeight);
            m_islandRow = 0;
        }
    }

    SEA_VEC3 dir;
    coord->GetVector(1, dir.v);

    float len = (float)sqrt(m_vec.x * m_vec.x + m_vec.y * m_vec.y +
                            m_vec.z * m_vec.z);
    float nx = m_vec.x / len;
    float ny = m_vec.y / len;
    float nz = m_vec.z / len;
    float dot = dir.z * nz + dir.y * ny + dir.x * nx;
    if (dot < 0.95f)
    {
        m_islandRow = 0;
        m_vec = dir * 50.0f;
    }

    m_time += delta;
    coord->SetInt(12, m_time);
    return 1;
    }

    m_time += delta;
    return 1;
}

void SEA::f9(dword a, dword b, dword c, dword d, dword e)
{
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    (void)e;
}

dword SEA::SetSaved(dword value)
{
    dword old = m_saved10;
    m_saved10 = value;
    return old;
}

dword SEA::GetSaved()
{
    return m_saved10;
}

float SEA::CalcWaveHeight(float x, float z)
{
    float sum = 0.0f;
    float dir2 = x * g_cosWave[2] + z * g_sinWave[2];
    float dir3 = x * g_cosWave[3] + z * g_sinWave[3];
    for (unsigned int i = 0; i <= 2; ++i)
    {
        float amp = g_waveTime * g_amp[i + 1];
        int idx2 = ((int)((dir2 * g_ampSq[i + 1] - amp +
                           g_phaseData[(i + 1) * 4 + 0]) * g_tableScale)) &
                   0x3FF;
        int idx1 = ((int)((dir3 * g_ampSq[i + 1] - amp +
                           g_phaseData[(i + 1) * 4 + 1]) * g_tableScale)) &
                   0x3FF;
        float v = g_cosTable[idx1] * g_waveCoef[i * 4 + 5];
        sum = sum + g_cosTable[idx2] * g_waveCoef[i * 4 + 4] + v;
    }
    return (sum + g_heightAbs) * m_38210 * g_heightInv + m_value[1];
}

float SEA::WaveHeight(float x, float z)
{
    return CalcWaveHeight(x, z);
}

dword SEA::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    SEA_MESSAGE_VALUE * p = (SEA_MESSAGE_VALUE *)&message->reserved;
    if (head.type != 0x0E)
    {
        if (head.type != 0x9F)
            return 1;
        dword v0 = p[0].d;
        dword v1 = p[1].d;
        dword v2 = p[2].d;
        p++;
        m_381A0 = 1;
        m_381A4 = v0;
        m_381A8 = v1;
        m_381AC = v2;
        m_381B0 = 0.7f;
        return 1;
    }

    m_382A0 = p[0].f;
    p++;
    float f14 = p[0].f;
    p++;
    m_38210 = f14;
    m_382A8 = f14;
    m_381D0 = p[0].f;
    p++;
    m_381D4 = p[0].f;
    p++;
    dword cfg = p[0].d;
    p++;

    if (m_382A4 != cfg)
    {
        m_382A4 = cfg;
        g_amp[0] = 0.0f;
        g_amp[1] = 0.87374097f;
        g_amp[2] = 1.18143296f;
        g_amp[3] = 1.42097998f;
        g_waveTime = 1.67267096f;
        g_cosTable[0] = 2.59677005f;
        m_angles[0] = 0.0f;
        m_angles[1] = -1.01100004f;
        m_angles[2] = -0.41100001f;
        m_angles[3] = 0.148f;
        m_angles[4] = 0.412f;
        m_angles[5] = 0.0f;
        m_angles[6] = 0.0f;
        GenerateCosTable();
        BuildWaveTables();
        Realize(1);
    }

    dword islandHandle = p[0].d;
    p++;
    if (islandHandle != m_islandHandle)
    {
        m_islandHandle = islandHandle;
        SEA_ISLAND * island = (SEA_ISLAND *)m_api->v40(islandHandle);
        if (!island)
            return 0;

        m_originX = island->m_B4;
        m_originZ = island->m_BC;
        m_mapWidth = (int)((island->m_11C + island->m_11C) / m_gridStep);
        m_mapHeight = (int)((island->m_124 + island->m_124) / m_gridStep);

        if (m_pMap)
            delete [] m_pMap;
        m_pMap = new char[m_mapWidth * m_mapHeight];
        memset(m_pMap, 1, m_mapWidth * m_mapHeight);
    }

    m_islandRow = 0;
    m_vec.x = p[0].f * 50.0f;
    p++;
    m_vec.y = p[0].f * 50.0f;
    p++;
    m_vec.z = p[0].f * 50.0f;
    p++;
    m_381D8 = p[0].f;
    return 1;
}

// The reference keeps a frame pointer for f4 (the original timing read
// used inline rdtsc, which is omitted; see notes/sea.md).
#pragma optimize("y", off)
dword SEA::f4(dword a2, dword a3)
{
    (void)a2;
    dword vp = m_api->v73(a3);
    memset(m_value, 0, sizeof(m_value));
    SEA_VIEW * view = (SEA_VIEW *)m_api->v75(vp);
    m_382CC = view->m_10 * 0.037500001f;

    if (m_islandHandle != (dword)-1)
    {
        int row = (int)m_islandRow;
        if (row >= 0)
        {
            SEA_VEC3 start;
            SEA_VEC3 finish;
            dword info[2];
            start.y = 0.0f;
            info[0] = m_islandHandle;
            info[1] = 0xFFFFFFFF;
            int end = row + 1;
            if (end > m_mapHeight)
                end = m_mapHeight;
            for (; row < end; ++row)
            {
                if (row > 0 && row < m_mapHeight - 1)
                {
                    int rz = row - m_mapHeight / 2;
                    start.z = (float)rz * m_gridStep + m_originZ;
                    for (int col = 0; col < m_mapWidth; ++col)
                    {
                        if (col > 0 && col < m_mapWidth - 1)
                        {
                            int rx = col - m_mapWidth / 2;
                            float fx = (float)rx * m_gridStep + m_originX;
                            start.x = fx;
                            finish = start + m_vec;
                            float probe;
                            float out[6];
                            float hit = m_service->v32(start.v, finish.v,
                                                       &probe, &probe,
                                                       &probe, out, 1, info);
                            if (hit <= 1.0f)
                                m_pMap[row * m_mapWidth + col] = 0;
                            else
                                m_pMap[row * m_mapWidth + col] = 1;
                        }
                    }
                }
            }
            if (end == m_mapHeight)
                m_islandRow = (dword)-1;
            else
                m_islandRow = (dword)end;
        }
    }

    view = (SEA_VIEW *)m_api->v75(vp);
    SEA_VEC3 pos;
    SEA_VEC3 origPos;
    SEA_VEC3 ang;
    if (view)
    {
        pos = view->pos;
        origPos = pos;
        ang = view->ang;

        SEA_MATRIX mat;
        mat.Build(0.0f, 0.0f, 0.0f, ang.x, ang.y, ang.z, 1.0f);

        pos -= SEA_VEC3(mat.m[8], 0.0f, mat.m[10]) * 0.025f;
        if (ang.x > 0.0f)
            pos -= SEA_VEC3(mat.m[4], 0.0f, mat.m[6]) * 0.25f;
    }

    float cosX = (float)cos(ang.x);
    m_vertexCount = 0;
    m_blockCount = 0;
    float lookSin = (float)sin(ang.y) * cosX;
    float lookCos = (float)cos(ang.y) * cosX;
    float normA = 1.5707964f - ang.y;
    if (normA > 6.2831855f)
    {
        int k = 2 * (int)(normA * 0.15915494f);
        normA = normA - (float)k * 3.1415927f;
    }
    if (normA < 0.0f)
    {
        int k = 2 - -2 * (int)(normA * -0.15915494f);
        normA = (float)k * 3.1415927f + normA;
    }

    float dz = pos.z - m_382D8;
    m_382D8 = pos.z;
    float dx = pos.x - m_382D4;
    m_382D4 = pos.x;
    float scroll = (float)sin(normA) * dz + (float)cos(normA) * dx;

    for (int k = 0; k < (int)m_382C0; ++k)
    {
        float val = m_pPhaseOffsets[k] - scroll;
        m_pPhaseOffsets[k] = val;
        float step2 = m_pSteps[k] + m_pSteps[k];
        if (val > 0.0f)
        {
            double q = ceil(val / step2);
            m_pPhaseOffsets[k] = m_pPhaseOffsets[k] - q * step2;
        }
        if (-step2 > m_pPhaseOffsets[k])
        {
            double q = floor(-(m_pPhaseOffsets[k] / step2));
            m_pPhaseOffsets[k] = q * step2 + m_pPhaseOffsets[k];
        }
    }

    int baseIndex = (int)(normA / m_382CC);
    float * steps = m_pSteps;
    dword * counts = m_pCounts;
    int radialTotal = 0;
    double offsetAcc = m_382C8 * m_pSteps[0];
    for (int r = 0; r < (int)m_382C0; ++r)
    {
        int maxSeg = (int)counts[r];
        int first = (r != 0);
        if (r > 0)
        {
            if (-steps[r] > m_pPhaseOffsets[r])
                ++first;
        }
        int idx = first;
        if (first <= maxSeg)
        {
            float * out = m_pRadial + radialTotal;
            radialTotal += maxSeg - first + 1;
            do
            {
                double v = steps[r] * (double)idx + m_pPhaseOffsets[r] +
                           offsetAcc;
                if (v < 0.0f)
                    v = 0.0f;
                *out++ = (float)v;
                ++idx;
            }
            while (idx <= maxSeg);
        }
        double deltaR = steps[r] * (double)(dword)maxSeg;
        m_pRingCounts[r] = (dword)(maxSeg - first);
        offsetAcc = offsetAcc + deltaR;
    }

    int halfRange = (int)(m_382D0 >> 1);
    m_382EC = (dword)(baseIndex - halfRange);
    m_382F0 = (dword)(baseIndex + halfRange);
    m_382E8 = (dword)radialTotal;
    m_value[0] = m_value[1] / m_38210;
    g_waveTime = (float)m_time * m_382A0;

    float invSqrt = 1.0f / (float)sqrt(2.25);
    float halfInvSqrt = 0.5f / (float)sqrt(2.25);
    float invSqrtZ = 1.0f / (float)sqrt(2.25);
    float len = (float)sqrt(m_vec.x * m_vec.x + m_vec.y * m_vec.y +
                            m_vec.z * m_vec.z);
    float vecX = m_vec.x / len;
    float vecY = m_vec.y / len;
    float vecZ = m_vec.z / len;
    float brightScale = 0.2f / pos.y * m_381D4;

    int verticesPerSlice = radialTotal;
    for (int a = (int)m_382EC; a <= (int)m_382F0; ++a)
    {
        float angle = (float)a * m_382CC;
        float sinA = (float)sin(angle);
        float cosA = (float)cos(angle);
        int radialBase = 0;
        int ringLast = (int)m_382C0 - 1;
        for (int r = 0; r < (int)m_382C0; ++r)
        {
            float step = m_pSteps[r];
            float w = m_pPhaseOffsets[r] / (step + step) + 1.0f;
            int lastIdx = (int)m_pRingCounts[r];
            int startV = (int)m_vertexCount;
            int newCount = startV + lastIdx + 1;
            m_vertexCount = (dword)newCount;
            SEA_VERTEX * pv = m_vertices + startV;
            int slot = (int)r;
            float * rad = m_pRadial + radialBase;
            radialBase += lastIdx + 1;

            for (int j = 0; j <= lastIdx; ++j)
            {
                float radius = *rad++;
                if (slot == ringLast)
                {
                    if (j == lastIdx)
                        radius = 1000.0f;
                    if (j == lastIdx - 1)
                        radius = 10.0f;
                }

                float wx = radius * cosA + pos.x;
                float wz = radius * sinA + pos.z;
                pv->x = wx;
                pv->z = wz;

                float sum = 0.0f;
                float dir2 = wx * g_cosWave[2] + wz * g_sinWave[2];
                float dir3 = wx * g_cosWave[3] + wz * g_sinWave[3];
                for (int i = 0; i <= 2; ++i)
                {
                    float amp = g_waveTime * g_amp[i + 1];
                    int idx2 = ((int)((dir2 * g_ampSq[i + 1] - amp +
                                       g_phaseData[(i + 1) * 4 + 0]) * g_tableScale)) &
                               0x3FF;
                    int idx1 = ((int)((dir3 * g_ampSq[i + 1] - amp +
                                       g_phaseData[(i + 1) * 4 + 1]) * g_tableScale)) &
                               0x3FF;
                    float v = g_cosTable[idx1] * g_waveCoef[i * 4 + 5];
                    sum = sum + g_cosTable[idx2] * g_waveCoef[i * 4 + 4] + v;
                }
                float curHeight = (sum + g_heightAbs) * m_38210 * g_heightInv +
                                  m_value[1];
                pv->y = curHeight;

                int snapX = ((int)(pos.x * m_381D0 * 8.0)) >> 3;
                pv->texU = wx * m_381D0 - (float)snapX;
                int snapZ = ((int)(pos.z * m_381D0 * 8.0)) >> 3;
                pv->texV = wz * m_381D0 - (float)snapZ;

                int bright = (int)(((wz - origPos.z) * lookCos +
                                    (wx - origPos.x) * lookSin) * brightScale);
                if (bright > 255)
                    bright = 255;

                float gx = (wx - m_originX) * m_density;
                float gz = (wz - m_originZ) * m_density;
                int ix = ((int)(gx * 65536.0f)) >> 16;
                int iz = ((int)(gz * 65536.0f)) >> 16;
                int width = m_mapWidth;
                int cellX = (width >> 1) + ix;
                int cellY = (m_mapHeight >> 1) + iz;
                float fx = gx - (float)ix;
                float fz = gz - (float)iz;
                float w0 = 1.0f - fx;
                float wfz = 1.0f - fz;
                float terrain;
                if (slot == ringLast &&
                    (j == lastIdx || j == lastIdx - 1))
                {
                    terrain = 1.0f;
                }
                else
                {
                    if (m_islandHandle == (dword)-1 || cellX < 0 ||
                        cellY < 0 || cellX >= width - 1 ||
                        cellY >= m_mapHeight - 1)
                    {
                        terrain = wfz * w0 + w0 * fz + wfz * fx + fz * fx;
                    }
                    else
                    {
                        char * map = m_pMap;
                        int off = cellX + width * cellY;
                        terrain = (float)map[off + 1] * wfz * fx +
                                  (float)map[off + width + 1] * fz * fx +
                                  (float)map[off] * wfz * w0 +
                                  (float)map[off + width] * w0 * fz;
                    }
                }

                SEA_VEC3 normal;
                if (slot == ringLast &&
                    (j == lastIdx || j == lastIdx - 1))
                {
                    normal = SEA_VEC3(0.0f, 1.0f, 0.0f);
                }
                else
                {
                    float dirZ2 = (wz + 0.05f) * g_sinWave[2] + wx * g_cosWave[2];
                    float dirZ3 = (wz + 0.05f) * g_sinWave[3] + wx * g_cosWave[3];
                    float dirX2 = (wx + 0.05f) * g_cosWave[2] + wz * g_sinWave[2];
                    float dirX3 = (wx + 0.05f) * g_cosWave[3] + wz * g_sinWave[3];
                    SEA_VEC3 tx;
                    SEA_VEC3 tz;
                    tx = SEA_VEC3(0.05f, 0.0f, 0.0f);
                    tz = SEA_VEC3(0.0f, 0.0f, 0.05f);
                    float sumZ = 0.0f;
                    float sumX = 0.0f;
                    for (int i = 0; i <= 2; ++i)
                    {
                        float amp = g_waveTime * g_amp[i + 1];
                        int idxZ2 = ((int)((dirZ2 * g_ampSq[i + 1] - amp +
                                            g_phaseData[(i + 1) * 4 + 0]) * g_tableScale)) & 0x3FF;
                        int idxZ3 = ((int)((dirZ3 * g_ampSq[i + 1] - amp +
                                            g_phaseData[(i + 1) * 4 + 1]) * g_tableScale)) & 0x3FF;
                        int idxX2 = ((int)((dirX2 * g_ampSq[i + 1] - amp +
                                            g_phaseData[(i + 1) * 4 + 0]) * g_tableScale)) & 0x3FF;
                        int idxX3 = ((int)((dirX3 * g_ampSq[i + 1] - amp +
                                            g_phaseData[(i + 1) * 4 + 1]) * g_tableScale)) & 0x3FF;
                        sumZ = sumZ + g_cosTable[idxZ2] * g_waveCoef[i * 4 + 4] +
                               g_cosTable[idxZ3] * g_waveCoef[i * 4 + 5];
                        sumX = sumX + g_cosTable[idxX2] * g_waveCoef[i * 4 + 4] +
                               g_cosTable[idxX3] * g_waveCoef[i * 4 + 5];
                    }
                    float heightZ = (sumZ + g_heightAbs) * m_38210 * g_heightInv + m_value[1];
                    float heightX = (sumX + g_heightAbs) * m_38210 * g_heightInv + m_value[1];
                    tx.y = heightX - curHeight;
                    tz.y = heightZ - curHeight;
                    normal = SEA_VEC3(tx.z * tz.y - tz.z * tx.y,
                                      tx.x * tz.z - tz.x * tx.z,
                                      tz.x * tx.y - tx.x * tz.y);
                }

                float mag = (float)sqrt(normal.x * normal.x + normal.y * normal.y +
                                        normal.z * normal.z);
                float normalX = normal.x / mag;
                float normalY = normal.y / mag;
                float shade = (normal.z / mag * invSqrtZ +
                               normalY * halfInvSqrt + normalX * invSqrt -
                               0.15000001f) * 4.0f;
                if (radius > 1.5f)
                    shade = shade * radius * 0.66666669f;
                float glint = shade * (terrain * 0.30000001f + 0.69999999f);
                if (glint < 0.0f)
                    glint = 0.0f;
                else if (glint > 1.0f)
                    glint = 1.0f;
                dword ar = (dword)(int)(glint * m_color1.x);
                dword ag = (dword)(int)(glint * m_color1.y);
                dword ab = (dword)(int)(glint * m_color1.z);
                pv->diffuse = ((dword)bright << 24) | (ar << 16) |
                              (ag << 8) | ab;

                float ddx = wx - pos.x;
                float ddy = curHeight - pos.y;
                float ddz = wz - pos.z;
                float dist = (float)sqrt(ddz * ddz + ddy * ddy + ddx * ddx);
                float spec = terrain *
                    (ddz / dist * vecZ + ddy / dist * vecY +
                     ddx / dist * vecX) * 0.5f;
                if (spec < 0.0f)
                    spec = 0.0f;
                else if (spec > 1.0f)
                    spec = 1.0f;
                dword sr = (dword)(int)(spec * m_color2.x);
                dword sg = (dword)(int)(spec * m_color2.y);
                dword sb = (dword)(int)(spec * m_color2.z);
                pv->specular = (sr << 16) | (sg << 8) | sb;
                ++pv;
            }

            int count = (int)m_vertexCount;
            SEA_VERTEX * va = m_vertices;
            float yc = va[count - 2].y;
            va[count - 2].y = yc -
                (yc - 0.5f * (va[count - 1].y + va[count - 3].y)) * w;

            dword dc = va[count - 2].diffuse;
            dword dn = va[count - 1].diffuse;
            dword dp = va[count - 3].diffuse;
            float cr = (float)(dc & 0xFF0000);
            float cb = (float)(dc & 0xFF);
            float cg = (float)(dc & 0xFF00);
            dword out = (dc & 0xFF000000)
                | (((dword)(int)(cr - (cr - (float)((dn & 0xFF0000) +
                                                   (dp & 0xFF0000)) * 0.5f) * w)) & 0xFF0000)
                | (((dword)(int)(cg - (cg - (float)((dn & 0xFF00) +
                                                   (dp & 0xFF00)) * 0.5f) * w)) & 0xFF00)
                | (((dword)(int)(cb - (cb - (float)((dn & 0xFF) +
                                                   (dp & 0xFF)) * 0.5f) * w)) & 0xFF);
            va[count - 2].diffuse = out;
        }
    }

    m_3818C = m_vertexCount;
    int slices = (int)(m_382F0 - m_382EC);
    if (slices > 0)
    {
        int base = 4;
        int total = verticesPerSlice;
        do
        {
            if (total - 1 > 3)
            {
                int v127 = base;
                int cnt = total - 4;
                do
                {
                    m_blocks[m_blockCount].m_a = (dword)(v127 - 1);
                    m_blocks[m_blockCount].m_b = (dword)v127;
                    int v128 = v127 + total - 1;
                    m_blocks[m_blockCount].m_c = (dword)v128;
                    m_blocks[m_blockCount].m_d = m_saved10;
                    ++m_blockCount;

                    m_blocks[m_blockCount].m_a = (dword)v127;
                    m_blocks[m_blockCount].m_b = (dword)(v127 + total);
                    m_blocks[m_blockCount].m_c = (dword)v128;
                    m_blocks[m_blockCount].m_d = m_saved10;
                    ++v127;
                    ++m_blockCount;
                }
                while (--cnt != 0);
            }
            base += total;
        }
        while (--slices != 0);
    }

    m_38190 = m_blockCount;
    m_service->v27(22, 1);
    m_service->v27(21, 2);
    m_service->v27(27, 1);
    m_service->v27(15, 0);
    m_service->v27(19, 2);
    m_service->v27(20, 6);
    m_service->v27(28, 1);
    m_service->v13(&m_38180);
    m_service->v27(27, 0);
    m_service->v27(22, 3);
    return 1;
}
#pragma optimize("y", on)
