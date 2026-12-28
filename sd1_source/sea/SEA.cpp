#include <windows.h>
#include <math.h>
#include <string.h>
#include "SEA.h"
#include "coordinator.h"
#include "message_cursor.h"

// Module .data strings (the reference keeps two separate "coordinator"
// copies, one for Init and one for Realize).
static char g_strCoordinatorInit[] = "coordinator";
static char g_strCoordinator[] = "coordinator";
static char g_strIsland[] = "island";

// Wave tables in .data/.bss, in the reference layout order.
static float g_waveCoef[14] = {0};    // 0x1000BB14 (rows at +4..)
static float g_ampSq[4] = {0};        // 0x1000BB50
static float g_amp[4] = {0};          // 0x1000BB60
static float g_waveTime = 0;          // 0x1000BB70
static float g_cosTable[1023] = {0};  // 0x1000BB74
static float g_sinWave[4] = {0};      // 0x1000CB70 (index 1..3 = CB74..)
static float g_heightAbs = 0;         // 0x1000CB84
static float g_heightSum = 0;         // 0x1000CB8C
static float g_heightInv = 0;         // 0x1000CBA0
static float g_phaseData[14] = {0};   // 0x1000CBA8
static float g_cosWave[4] = {0};      // 0x1000CBE0 (index 1..3 = CBE4..)
static float g_tableScale = 0;        // 0x1000CBF4

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    SEA *sea = new SEA;
    if (sea == 0)
        return 0;
    g_tableScale = 1024.0f / 6.28318530717958647692f;
    return sea;
}

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles, 0, sizeof(m_angles));
    memset(m_value, 0, sizeof(m_value));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword GAME_ENTITY::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword GAME_ENTITY::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}

void SEA_MATRIX::Build(float tx, float ty, float tz, float ax, float ay, float az, float)
{
    float cosY = (float)cos(ay);
    float sinY = (float)sin(ay);
    float cosX = (float)cos(ax);
    float sinX = (float)sin(ax);
    float cosZ = (float)cos(az);

    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[12] = tx;
    m[13] = ty;
    m[14] = tz;
    m[15] = 1.0f;

    m[0] = (float)sin(az) * sinX * sinY + cosZ * cosY;
    m[1] = (float)sin(az) * cosX;
    m[2] = (float)sin(az) * sinX * cosY - cosZ * sinY;
    m[4] = cosZ * sinX * sinY - (float)sin(az) * cosY;
    m[5] = cosZ * cosX;
    m[6] = cosZ * sinX * cosY + (float)sin(az) * sinY;
    m[8] = cosX * sinY;
    m[9] = -sinX;
    m[10] = cosX * cosY;
}

// Generate the 1024-entry cosine table at 0x1000BB74.
void SEA::GenerateCosTable()
{
    int tableIndex = 0;
    float *tableCursor = g_cosTable;
    do
    {
        float angle = (float)tableIndex * 0.0061359233f;
        ++tableCursor;
        ++tableIndex;
        *(tableCursor - 1) = (float)cos(angle);
    } while ((int)tableCursor < (int)(g_cosTable + 1024));

    m_waveAmplitude = m_seaAmplitude;
    m_waveFrequency = TruncToFloat(m_seaFrequency);
    unk_38240 = (float)unk_382B0;
    unk_381E4 = 10.0f;
    m_waveDirectionCount = 2;
    m_waveLayerCount = 3;
    m_spectrumScale = 7.0f;
    unk_381F4 = 0.0081f;
    unk_381F8 = 0.74f;
    m_amplitudeExponent = 5.0f;
    m_decayExponent = 4.0f;
    unk_38204 = 0;
    unk_3820C = 0.7f;
    unk_38214 = 1.0f;
    unk_38234 = 200;
    unk_38228 = 0;
    unk_3822C = 0;
}

// Generate the directional wave coefficients (0x10002C50).
void SEA::BuildWaveTables()
{
    unsigned int directionIndex = 0;
    unsigned int directionCount = m_waveDirectionCount;
    unsigned int directionTotal = directionCount + 1;
    if (directionTotal > 0)
    {
        float *angleCursor = m_angles;
        do
        {
            float cosAngle = (float)cos(*angleCursor);
            ++directionIndex;
            ++angleCursor;
            g_cosWave[directionIndex] = cosAngle * m_waveFrequency;
            g_sinWave[directionIndex] = (float)sin(*(angleCursor - 1)) * m_waveFrequency;
        } while (directionIndex < directionTotal);
    }

    float *phaseBase = g_phaseData;
    unsigned int rowIndex = 0;
    do
    {
        if (phaseBase != g_phaseData + 4)
            g_ampSq[rowIndex] = g_amp[rowIndex] * g_amp[rowIndex] * 0.102040812f;

        unsigned int phaseIndex = 1;
        if (phaseIndex <= directionCount)
        {
            do
            {
                int randomValue = rand();
                directionCount = m_waveDirectionCount;
                phaseBase[phaseIndex - 1] = (float)randomValue * 0.00019175345f;
                ++phaseIndex;
            } while (phaseIndex <= directionCount);
        }
        ++rowIndex;
        phaseBase += 4;
    } while (rowIndex <= m_waveLayerCount);

    unsigned int layerCount = m_waveLayerCount;
    g_heightSum = 0.0f;
    if (layerCount >= 1)
    {
        const float &spectrumScale = m_spectrumScale;
        float *coefBase = &g_waveCoef[4];
        float *ampCursor = &g_amp[1];
        unsigned int remainingLayers = layerCount;
        do
        {
            unsigned int remainingDirections = m_waveDirectionCount;
            if (remainingDirections >= 1)
            {
                float *angleCursor = &m_angles[1];
                float currentAmplitude = *ampCursor;
                unsigned int dirIndex = 0;
                do
                {
                    float spectrumFactor;
                    if (currentAmplitude == 0.0f)
                    {
                        spectrumFactor = 0.000001f;
                    }
                    else
                    {
                        float decayTerm = (6825.5249f / (spectrumScale * spectrumScale * spectrumScale * spectrumScale))
                                          * -1.0f / (float)pow(currentAmplitude, (double)m_decayExponent);
                        spectrumFactor = (float)exp(decayTerm)
                                         * (0.77792406f / (float)pow(currentAmplitude, (double)m_amplitudeExponent));
                    }
                    float cosAngle = (float)cos(*angleCursor);
                    float cosCopy = cosAngle;
                    float coefTerm = cosAngle * cosCopy * 0.63661975f;
                    coefTerm = coefTerm * spectrumFactor;
                    float waveCoefficient = (float)pow(coefTerm + coefTerm, 0.5f);
                    coefBase[dirIndex] = waveCoefficient;
                    g_heightSum += coefBase[dirIndex];
                    ++angleCursor;
                    ++dirIndex;
                    --remainingDirections;
                } while (remainingDirections);
            }
            ++ampCursor;
            coefBase += 4;
        } while (--remainingLayers != 0);
    }

    g_heightAbs = (float)fabs(g_heightSum);
    g_heightInv = 125.0f / g_heightAbs;
}

BOOL SEA::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_textureHandle = m_handle;
    m_handle = (long)&unk_38180;
    m_pBlocks = m_blocks;
    unk_38180 = 0;
    m_pVertices = m_vertices;

    m_boundsA = CVECTOR(0.0f, 0.0f, 0.0f);
    unk_128 = CVECTOR(0.0f, 0.0f, 0.0f);
    m_flags = 0x51;
    m_meshBlockCount = 0;
    m_radius = 99999.0f;
    m_boundsB = CVECTOR(99999.0f, 99999.0f, 99999.0f);
    m_islandHandle = 0xFFFFFFFF;
    m_islandRow = 0xFFFFFFFF;
    m_mapWidth = 0;
    m_mapHeight = 0;
    m_pMap = 0;
    m_originX = 0.0f;
    m_originZ = 0.0f;
    m_gridStep = 0.6666666f;
    m_density = 1.5000001f;
    unk_381D8 = 1.0f;
    m_time = 0;
    m_seaSpeed = 0.0003f;
    m_seaFrequency = 64;
    m_seaAmplitude = 0.0005f;
    unk_382B0 = 130;
    m_textureScale = 1.0f;
    m_waterTransparency = 1024.0f;
    m_ringCount = 6;
    m_startOffset = 0.0f;
    m_baseStep = 0.05f;
    m_angleStep = 0.04f;
    m_sliceCount = 36;
    m_lastPosX = 0.0f;
    m_lastPosZ = 0.0f;

    m_pPhaseOffsets = new float[m_ringCount];
    m_pSteps = new float[m_ringCount];
    m_pCounts = new dword[m_ringCount];
    m_pRingCounts = new dword[m_ringCount];

    int ringCount = (int)m_ringCount;
    float stepValue = m_baseStep;
    for (int ringIndex = 0; ringIndex < ringCount; ++ringIndex)
    {
        m_pCounts[ringIndex] = 3;
        m_pPhaseOffsets[ringIndex] = 0.0f;
        m_pSteps[ringIndex] = stepValue;
        stepValue = stepValue + stepValue;
    }

    m_pCounts[0] = 7;
    m_pCounts[1] = 4;
    dword totalRadialSegments = 0;
    for (ringIndex = 0; ringIndex < ringCount; ++ringIndex)
        totalRadialSegments += m_pCounts[ringIndex] + 1;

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
    Execute(1);

    unk_381A0 = 0;
    COORDINATOR *coordinator = (COORDINATOR *)m_api->GetEntity(m_api->FindEntityByName(g_strCoordinatorInit, 0));
    if (coordinator)
        coordinator->SetInt(12, m_time);

    return 1;
}

long SEA::Execute(dword delta)
{
    COORDINATOR *coordinator = (COORDINATOR *)m_api->GetEntity(m_api->FindEntityByName(g_strCoordinator, 0));
    if (coordinator)
    {
        m_time = coordinator->GetInt(12);
        m_seaSpeed = coordinator->GetFloat(6);

        float amplitude = coordinator->GetFloat(7);
        m_waveAmplitude = amplitude;
        m_seaAmplitude = amplitude;

        m_waterTransparency = coordinator->GetFloat(8);
        int ambientLevel = coordinator->GetInt(9);
        unk_381D8 = (float)ambientLevel;

        int skyColor = coordinator->GetInt(4);
        int skySpecular = coordinator->GetInt(5);
        int skyBrightness = coordinator->GetInt(6);
        m_skyBrightArea = (float)skyBrightness;
        m_skyColor = CVECTOR((float)(skyColor >> 16), (float)((skyColor >> 8) & 0xFF), (float)(skyColor & 0xFF));
        m_skySpecular =
            CVECTOR((float)(skySpecular >> 16), (float)((skySpecular >> 8) & 0xFF), (float)(skySpecular & 0xFF));

        coordinator->GetVec3(0, (CVECTOR *)m_directColor.v);

        int frequency = coordinator->GetInt(3);
        if (m_seaFrequency != (dword)frequency)
        {
            m_seaFrequency = (dword)frequency;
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
            Execute(1);
        }

        dword islandHandle = m_api->FindEntityByName(g_strIsland, 0);
        if (islandHandle != m_islandHandle)
        {
            m_islandHandle = islandHandle;
            SEA_ISLAND *island = (SEA_ISLAND *)m_api->GetEntity(islandHandle);
            if (!island)
                return 0;

            m_originX = island->m_originX;
            m_originZ = island->m_originZ;
            m_mapWidth = (int)((island->m_halfWidth + island->m_halfWidth) / m_gridStep);
            m_mapHeight = (int)((island->m_halfHeight + island->m_halfHeight) / m_gridStep);

            if (m_pMap)
                delete[] m_pMap;
            m_pMap = new char[m_mapWidth * m_mapHeight];
            if (m_pMap)
            {
                memset(m_pMap, 1, m_mapWidth * m_mapHeight);
                m_islandRow = 0;
            }
        }

        CVECTOR sunDir;
        coordinator->GetVec3(1, (CVECTOR *)sunDir.v);

        float length = (float)sqrt(m_sunDir.x * m_sunDir.x + m_sunDir.y * m_sunDir.y + m_sunDir.z * m_sunDir.z);
        CVECTOR dir;
        dir.x = m_sunDir.x / length;
        dir.y = m_sunDir.y / length;
        dir.z = m_sunDir.z / length;
        float dirX = dir.x;
        float alignment = sunDir.z * dir.z + sunDir.y * dir.y;
        alignment += dirX * sunDir.x;
        if (alignment < 0.95f)
        {
            m_islandRow = 0;
            m_sunDir = sunDir * 50.0f;
        }

        m_time += delta;
        coordinator->SetInt(12, m_time);
        return 1;
    }

    m_time += delta;
    return 1;
}

// Slot 13 (+0x34): empty five-dword virtual hook; purpose unknown (see SEA.h).
void SEA::f9(dword, dword, dword, dword, dword)
{
}

dword SEA::SetSaved(dword value)
{
    dword previousValue = m_textureHandle;
    m_textureHandle = value;
    return previousValue;
}

dword SEA::GetSaved()
{
    return m_textureHandle;
}

float SEA::CalcWaveHeight(float x, float z)
{
    float waveSum = 0.0f;
    float dirWave2 = x * g_cosWave[2] + z * g_sinWave[2];
    float dirWave3 = x * g_cosWave[3] + z * g_sinWave[3];
    for (unsigned int layerIndex = 0; layerIndex <= 2; ++layerIndex)
    {
        int tableIndex2 = ((int)((dirWave2 * g_ampSq[layerIndex + 1] - g_waveTime * g_amp[layerIndex + 1]
                                  + g_phaseData[(layerIndex + 1) * 4 + 0])
                                 * g_tableScale))
                          & 0x3FF;
        int tableIndex1 = ((int)((dirWave3 * g_ampSq[layerIndex + 1] - g_waveTime * g_amp[layerIndex + 1]
                                  + g_phaseData[(layerIndex + 1) * 4 + 1])
                                 * g_tableScale))
                          & 0x3FF;
        float waveSample = g_cosTable[tableIndex1] * g_waveCoef[layerIndex * 4 + 5];
        waveSum = waveSum + g_cosTable[tableIndex2] * g_waveCoef[layerIndex * 4 + 4] + waveSample;
    }
    return (waveSum + g_heightAbs) * m_waveAmplitude * g_heightInv + m_value[1];
}

float SEA::WaveHeight(float x, float z)
{
    return CalcWaveHeight(x, z);
}

long SEA::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    SEA_MESSAGE_VALUE *cursor = (SEA_MESSAGE_VALUE *)&((MESSAGE_CURSOR *)pData)->payload.word.word0;
    if (head.type != 0x0E)
    {
        if (head.type == 0x9F)
        {
            cursor++;
            unk_381A0 = 1;
            unk_381A4 = cursor[-1].dwordValue;
            unk_381A8 = cursor[0].dwordValue;
            unk_381AC = cursor[1].dwordValue;
            unk_381B0 = 0.7f;
        }
    }
    else
    {
        m_seaSpeed = cursor[0].floatValue;
        cursor++;
        float amplitude = cursor[0].floatValue;
        cursor++;
        m_textureScale = cursor[0].floatValue;
        cursor++;
        m_waterTransparency = cursor[0].floatValue;
        cursor++;
        dword frequency = cursor[0].dwordValue;
        cursor++;
        m_waveAmplitude = amplitude;
        m_seaAmplitude = amplitude;

        if (m_seaFrequency != frequency)
        {
            m_seaFrequency = frequency;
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
            Execute(1);
        }

        dword islandHandle = cursor[0].dwordValue;
        cursor++;
        if (islandHandle != m_islandHandle)
        {
            m_islandHandle = islandHandle;
            SEA_ISLAND *island = (SEA_ISLAND *)m_api->GetEntity(islandHandle);
            if (!island)
                return 0;

            m_originX = island->m_originX;
            m_originZ = island->m_originZ;
            m_mapWidth = (int)((island->m_halfWidth + island->m_halfWidth) / m_gridStep);
            m_mapHeight = (int)((island->m_halfHeight + island->m_halfHeight) / m_gridStep);

            if (m_pMap)
                delete[] m_pMap;
            m_pMap = new char[m_mapWidth * m_mapHeight];
            memset(m_pMap, 1, m_mapWidth * m_mapHeight);
        }

        m_islandRow = 0;
        m_sunDir.x = cursor[0].floatValue * 50.0f;
        cursor++;
        m_sunDir.y = cursor[0].floatValue * 50.0f;
        cursor++;
        m_sunDir.z = cursor[0].floatValue * 50.0f;
        cursor++;
        unk_381D8 = cursor[0].floatValue;
    }
    return 1;
}

// The reference keeps a frame pointer for Realize; the inline rdtsc timing
// read is user-approved (2026-12-26, see notes/sea.md).
#pragma optimize("y", off)

long SEA::Realize(dword, long viewIndex)
{
    dword viewportId = m_api->GetCameraSlotByIndex(viewIndex);
    memset(m_value, 0, sizeof(m_value));
    SEA_VIEW *view = (SEA_VIEW *)m_api->GetCamera(viewportId);
    m_angleStep = view->m_fovScale * 0.037500001f;

    if (m_islandHandle != 0xFFFFFFFF)
    {
        int row = (int)m_islandRow;
        if (row >= 0)
        {
            CVECTOR start;
            CVECTOR finish;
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
                    int rowOffset = row - m_mapHeight / 2;
                    start.z = (float)rowOffset * m_gridStep + m_originZ;
                    for (int col = 0; col < m_mapWidth; ++col)
                    {
                        if (col > 0 && col < m_mapWidth - 1)
                        {
                            int colOffset = col - m_mapWidth / 2;
                            float worldX = (float)colOffset * m_gridStep + m_originX;
                            start.x = worldX;
                            finish = start + m_sunDir;
                            float probe;
                            float traceOut[6];
                            float hit =
                                m_service->TraceModel((dword)start.v, (dword)finish.v, (dword)&probe, (dword)&probe,
                                                      (dword)&probe, (dword)traceOut, 1, (dword)info);
                            if (hit <= 1.0f)
                                m_pMap[row * m_mapWidth + col] = 0;
                            else
                                m_pMap[row * m_mapWidth + col] = 1;
                        }
                    }
                }
            }
            if (end == m_mapHeight)
                m_islandRow = 0xFFFFFFFF;
            else
                m_islandRow = (dword)end;
        }
    }

    view = (SEA_VIEW *)m_api->GetCamera(viewportId);
    CVECTOR pos;
    CVECTOR origPos;
    CVECTOR ang;
    if (view)
    {
        pos = view->pos;
        origPos = pos;
        ang = view->ang;

        SEA_MATRIX mat;
        mat.Build(0.0f, 0.0f, 0.0f, ang.x, ang.y, ang.z, 1.0f);

        pos -= CVECTOR(mat.m[8], 0.0f, mat.m[10]) * 0.025f;
        if (ang.x > 0.0f)
            pos -= CVECTOR(mat.m[4], 0.0f, mat.m[6]) * 0.25f;
    }

    float cosPitch = (float)cos(ang.x);
    m_vertexCount = 0;
    m_blockCount = 0;
    float lookSin = (float)sin(ang.y) * cosPitch;
    float lookCos = (float)cos(ang.y) * cosPitch;
    float normalizedAngle = 1.5707964f - ang.y;
    if (normalizedAngle > 6.2831855f)
    {
        int halfTurns = 2 * (int)(normalizedAngle * 0.15915494f);
        normalizedAngle = normalizedAngle - (float)halfTurns * 3.1415927f;
    }
    if (normalizedAngle < 0.0f)
    {
        int halfTurns = 2 - -2 * (int)(normalizedAngle * -0.15915494f);
        normalizedAngle = (float)halfTurns * 3.1415927f + normalizedAngle;
    }

    float scrollOffset = (float)sin(normalizedAngle) * (pos.z - m_lastPosZ);
    scrollOffset += (float)cos(normalizedAngle) * (pos.x - m_lastPosX);
    m_lastPosZ = pos.z;
    m_lastPosX = pos.x;

    for (int phaseRingIndex = 0; phaseRingIndex < (int)m_ringCount; ++phaseRingIndex)
    {
        float phaseValue = m_pPhaseOffsets[phaseRingIndex] - scrollOffset;
        m_pPhaseOffsets[phaseRingIndex] = phaseValue;
        float doubleStep = m_pSteps[phaseRingIndex] + m_pSteps[phaseRingIndex];
        if (phaseValue > 0.0f)
        {
            double wrapPeriods = ceil(phaseValue / doubleStep);
            m_pPhaseOffsets[phaseRingIndex] = m_pPhaseOffsets[phaseRingIndex] - wrapPeriods * doubleStep;
        }
        if (-doubleStep > m_pPhaseOffsets[phaseRingIndex])
        {
            double wrapPeriods = floor(-(m_pPhaseOffsets[phaseRingIndex] / doubleStep));
            m_pPhaseOffsets[phaseRingIndex] = wrapPeriods * doubleStep + m_pPhaseOffsets[phaseRingIndex];
        }
    }

    int baseSliceIndex = (int)(normalizedAngle / m_angleStep);
    int radialTotal = 0;
    double offsetAccumulator = m_startOffset * m_pSteps[0];
    for (int buildRingIndex = 0; buildRingIndex < (int)m_ringCount; ++buildRingIndex)
    {
        int maxSegment = (int)m_pCounts[buildRingIndex];
        int firstSegment = (buildRingIndex != 0);
        if (buildRingIndex > 0)
        {
            if (-m_pSteps[buildRingIndex] > m_pPhaseOffsets[buildRingIndex])
                ++firstSegment;
        }
        int segmentIndex = firstSegment;
        if (firstSegment <= maxSegment)
        {
            float *radialCursor = m_pRadial + radialTotal;
            radialTotal += maxSegment - firstSegment + 1;
            do
            {
                float radialValue = (double)segmentIndex * m_pSteps[buildRingIndex] + m_pPhaseOffsets[buildRingIndex]
                                    + offsetAccumulator;
                if (radialValue < 0.0f)
                    radialValue = 0.0f;
                *radialCursor++ = radialValue;
                ++segmentIndex;
            } while (segmentIndex <= maxSegment);
        }
        double deltaRadius = DwordToDouble(maxSegment) * m_pSteps[buildRingIndex];
        m_pRingCounts[buildRingIndex] = (dword)(maxSegment - firstSegment);
        offsetAccumulator = offsetAccumulator + deltaRadius;
    }

    int halfSliceCount = (int)(m_sliceCount >> 1);
    m_firstSlice = (dword)(baseSliceIndex - halfSliceCount);
    m_lastSlice = (dword)(baseSliceIndex + halfSliceCount);
    m_radialCount = (dword)radialTotal;
    m_value[0] = m_value[1] / m_waveAmplitude;
    g_waveTime = (float)m_time * m_seaSpeed;

    float invSqrt = 1.0f / (float)sqrt(2.25);
    float halfInvSqrt = 0.5f / (float)sqrt(2.25);
    float invSqrtZ = 1.0f / (float)sqrt(2.25);
    float length = (float)sqrt(m_sunDir.x * m_sunDir.x + m_sunDir.y * m_sunDir.y + m_sunDir.z * m_sunDir.z);
    float dirVecX = m_sunDir.x / length;
    float dirVecY = m_sunDir.y / length;
    float dirVecZ = m_sunDir.z / length;
    float brightScale = 0.2f / pos.y * m_waterTransparency;
    // User-approved 2026-12-26: the reference reads the cycle counter here.
    dword timingStamp;
    __asm
    {
        rdtsc
        mov timingStamp, eax
    }

    int verticesPerSlice = radialTotal;
    for (int sliceIndex = (int)m_firstSlice; sliceIndex <= (int)m_lastSlice; ++sliceIndex)
    {
        float angle = (float)sliceIndex * m_angleStep;
        float sinA = (float)sin(angle);
        float cosA = (float)cos(angle);
        int radialBase = 0;
        int lastRing = (int)m_ringCount - 1;
        for (int ringIndex = 0; ringIndex < (int)m_ringCount; ++ringIndex)
        {
            float ringStep = m_pSteps[ringIndex];
            float blendWeight = m_pPhaseOffsets[ringIndex] / (ringStep + ringStep) + 1.0f;
            int lastPointIndex = (int)m_pRingCounts[ringIndex];
            int startVertex = (int)m_vertexCount;
            int newVertexCount = startVertex + lastPointIndex + 1;
            m_vertexCount = (dword)newVertexCount;
            SEA_VERTEX *vertex = m_vertices + startVertex;
            float *radialPtr = m_pRadial + radialBase;
            radialBase += lastPointIndex + 1;

            for (int pointIndex = 0; pointIndex <= lastPointIndex; ++pointIndex)
            {
                float radius = *radialPtr++;
                if (ringIndex == lastRing)
                {
                    if (pointIndex == lastPointIndex)
                        radius = 1000.0f;
                    if (pointIndex == lastPointIndex - 1)
                        radius = 10.0f;
                }

                float wx = radius * cosA + pos.x;
                float wz = radius * sinA + pos.z;
                vertex->x = wx;
                vertex->z = wz;

                float waveSum = 0.0f;
                float dirWave2 = wx * g_cosWave[2] + wz * g_sinWave[2];
                float dirWave3 = wx * g_cosWave[3] + wz * g_sinWave[3];
                for (int layerIndex = 0; layerIndex <= 2; ++layerIndex)
                {
                    int tableIndex2 = ((int)((dirWave2 * g_ampSq[layerIndex + 1] - g_waveTime * g_amp[layerIndex + 1]
                                              + g_phaseData[(layerIndex + 1) * 4 + 0])
                                             * g_tableScale))
                                      & 0x3FF;
                    int tableIndex1 = ((int)((dirWave3 * g_ampSq[layerIndex + 1] - g_waveTime * g_amp[layerIndex + 1]
                                              + g_phaseData[(layerIndex + 1) * 4 + 1])
                                             * g_tableScale))
                                      & 0x3FF;
                    float waveSample = g_cosTable[tableIndex1] * g_waveCoef[layerIndex * 4 + 5];
                    waveSum = waveSum + g_cosTable[tableIndex2] * g_waveCoef[layerIndex * 4 + 4] + waveSample;
                }
                float currentHeight = (waveSum + g_heightAbs) * m_waveAmplitude * g_heightInv + m_value[1];
                vertex->y = currentHeight;

                int snapX = ((int)(pos.x * m_textureScale * 8.0)) >> 3;
                vertex->texU = wx * m_textureScale - (float)snapX;
                int snapZ = ((int)(pos.z * m_textureScale * 8.0)) >> 3;
                vertex->texV = wz * m_textureScale - (float)snapZ;

                int brightness = (int)(((wz - origPos.z) * lookCos + (wx - origPos.x) * lookSin) * brightScale);
                if (brightness > 255)
                    brightness = 255;

                float gridX = (wx - m_originX) * m_density;
                float gridZ = (wz - m_originZ) * m_density;
                int cellOffsetX = ((int)(gridX * 65536.0f)) >> 16;
                int cellOffsetZ = ((int)(gridZ * 65536.0f)) >> 16;
                int width = m_mapWidth;
                int cellX = (width >> 1) + cellOffsetX;
                int cellY = (m_mapHeight >> 1) + cellOffsetZ;
                float fracX = gridX - (float)cellOffsetX;
                float fracZ = gridZ - (float)cellOffsetZ;
                float invFracX = 1.0f - fracX;
                float invFracZ = 1.0f - fracZ;
                float terrain;
                if (ringIndex == lastRing && (pointIndex == lastPointIndex || pointIndex == lastPointIndex - 1))
                {
                    terrain = 1.0f;
                }
                else
                {
                    if (m_islandHandle == 0xFFFFFFFF || cellX < 0 || cellY < 0 || cellX >= width - 1
                        || cellY >= m_mapHeight - 1)
                    {
                        terrain = invFracZ * invFracX + invFracX * fracZ + invFracZ * fracX + fracZ * fracX;
                    }
                    else
                    {
                        int cellOffset = cellX + width * cellY;
                        terrain = (float)m_pMap[cellOffset + 1] * invFracZ * fracX
                                  + (float)m_pMap[cellOffset + width + 1] * fracZ * fracX
                                  + (float)m_pMap[cellOffset] * invFracZ * invFracX
                                  + (float)m_pMap[cellOffset + width] * invFracX * fracZ;
                    }
                }

                CVECTOR normal;
                if (ringIndex == lastRing && (pointIndex == lastPointIndex || pointIndex == lastPointIndex - 1))
                {
                    normal = CVECTOR(0.0f, 1.0f, 0.0f);
                }
                else
                {
                    float dirZ2 = (wz + 0.05f) * g_sinWave[2] + wx * g_cosWave[2];
                    float dirZ3 = (wz + 0.05f) * g_sinWave[3] + wx * g_cosWave[3];
                    float dirX2 = (wx + 0.05f) * g_cosWave[2] + wz * g_sinWave[2];
                    float dirX3 = (wx + 0.05f) * g_cosWave[3] + wz * g_sinWave[3];
                    CVECTOR tangentX;
                    CVECTOR tangentZ;
                    tangentX = CVECTOR(0.05f, 0.0f, 0.0f);
                    tangentZ = CVECTOR(0.0f, 0.0f, 0.05f);
                    float sumZ = 0.0f;
                    float sumX = 0.0f;
                    for (int layerIndex = 0; layerIndex <= 2; ++layerIndex)
                    {
                        int idxZ2 = ((int)((dirZ2 * g_ampSq[layerIndex + 1] - g_waveTime * g_amp[layerIndex + 1]
                                            + g_phaseData[(layerIndex + 1) * 4 + 0])
                                           * g_tableScale))
                                    & 0x3FF;
                        int idxZ3 = ((int)((dirZ3 * g_ampSq[layerIndex + 1] - g_waveTime * g_amp[layerIndex + 1]
                                            + g_phaseData[(layerIndex + 1) * 4 + 1])
                                           * g_tableScale))
                                    & 0x3FF;
                        int idxX2 = ((int)((dirX2 * g_ampSq[layerIndex + 1] - g_waveTime * g_amp[layerIndex + 1]
                                            + g_phaseData[(layerIndex + 1) * 4 + 0])
                                           * g_tableScale))
                                    & 0x3FF;
                        int idxX3 = ((int)((dirX3 * g_ampSq[layerIndex + 1] - g_waveTime * g_amp[layerIndex + 1]
                                            + g_phaseData[(layerIndex + 1) * 4 + 1])
                                           * g_tableScale))
                                    & 0x3FF;
                        sumZ = sumZ + g_cosTable[idxZ2] * g_waveCoef[layerIndex * 4 + 4]
                               + g_cosTable[idxZ3] * g_waveCoef[layerIndex * 4 + 5];
                        sumX = sumX + g_cosTable[idxX2] * g_waveCoef[layerIndex * 4 + 4]
                               + g_cosTable[idxX3] * g_waveCoef[layerIndex * 4 + 5];
                    }
                    float heightZ = (sumZ + g_heightAbs) * m_waveAmplitude * g_heightInv + m_value[1];
                    float heightX = (sumX + g_heightAbs) * m_waveAmplitude * g_heightInv + m_value[1];
                    tangentX.y = heightX - currentHeight;
                    tangentZ.y = heightZ - currentHeight;
                    normal = CVECTOR(tangentX.z * tangentZ.y - tangentZ.z * tangentX.y,
                                     tangentX.x * tangentZ.z - tangentZ.x * tangentX.z,
                                     tangentZ.x * tangentX.y - tangentX.x * tangentZ.y);
                }

                float normalLength = (float)sqrt(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
                float normalX = normal.x / normalLength;
                float normalY = normal.y / normalLength;
                float shade =
                    (normal.z / normalLength * invSqrtZ + normalY * halfInvSqrt + normalX * invSqrt - 0.15000001f)
                    * 4.0f;
                if (radius > 1.5f)
                    shade = shade * radius * 0.66666669f;
                float glint = shade * (terrain * 0.30000001f + 0.69999999f);
                if (glint < 0.0f)
                    glint = 0.0f;
                else if (glint > 1.0f)
                    glint = 1.0f;
                dword diffuseR = TruncToDword(glint * m_skyColor.x);
                dword diffuseG = TruncToDword(glint * m_skyColor.y);
                dword diffuseB = TruncToDword(glint * m_skyColor.z);
                vertex->diffuse = ((dword)brightness << 24) | (diffuseR << 16) | (diffuseG << 8) | diffuseB;

                float toVertexX = wx - pos.x;
                float toVertexY = currentHeight - pos.y;
                float toVertexZ = wz - pos.z;
                float distance = (float)sqrt(toVertexZ * toVertexZ + toVertexY * toVertexY + toVertexX * toVertexX);
                float specularAmount =
                    terrain
                    * (toVertexZ / distance * dirVecZ + toVertexY / distance * dirVecY + toVertexX / distance * dirVecX)
                    * 0.5f;
                if (specularAmount < 0.0f)
                    specularAmount = 0.0f;
                else if (specularAmount > 1.0f)
                    specularAmount = 1.0f;
                dword specularR = TruncToDword(specularAmount * m_skySpecular.x);
                dword specularG = TruncToDword(specularAmount * m_skySpecular.y);
                dword specularB = TruncToDword(specularAmount * m_skySpecular.z);
                vertex->specular = (specularR << 16) | (specularG << 8) | specularB;
                ++vertex;
            }

            int vertexCount = (int)m_vertexCount;
            float centerY = m_vertices[vertexCount - 2].y;
            m_vertices[vertexCount - 2].y =
                centerY
                - (centerY - 0.5f * (m_vertices[vertexCount - 1].y + m_vertices[vertexCount - 3].y)) * blendWeight;

            dword centerDiffuse = m_vertices[vertexCount - 2].diffuse;
            dword nextDiffuse = m_vertices[vertexCount - 1].diffuse;
            dword prevDiffuse = m_vertices[vertexCount - 3].diffuse;
            float redChannel = (float)(centerDiffuse & 0xFF0000);
            float blueChannel = (float)(centerDiffuse & 0xFF);
            float greenChannel = (float)(centerDiffuse & 0xFF00);
            dword blendedColor =
                (centerDiffuse & 0xFF000000)
                | ((TruncToDword(redChannel
                                 - (redChannel - (float)((nextDiffuse & 0xFF0000) + (prevDiffuse & 0xFF0000)) * 0.5f)
                                       * blendWeight))
                   & 0xFF0000)
                | ((TruncToDword(greenChannel
                                 - (greenChannel - (float)((nextDiffuse & 0xFF00) + (prevDiffuse & 0xFF00)) * 0.5f)
                                       * blendWeight))
                   & 0xFF00)
                | ((TruncToDword(blueChannel
                                 - (blueChannel - (float)((nextDiffuse & 0xFF) + (prevDiffuse & 0xFF)) * 0.5f)
                                       * blendWeight))
                   & 0xFF);
            m_vertices[vertexCount - 2].diffuse = blendedColor;
        }
    }

    m_meshVertexCount = m_vertexCount;
    int sliceCount = (int)(m_lastSlice - m_firstSlice);
    if (sliceCount > 0)
    {
        int sliceBaseVertex = 4;
        int sliceVertexCount = verticesPerSlice;
        do
        {
            if (sliceVertexCount - 1 > 3)
            {
                int vertexIndex = sliceBaseVertex;
                int quadCount = sliceVertexCount - 4;
                do
                {
                    m_blocks[m_blockCount].i0 = (dword)(vertexIndex - 1);
                    m_blocks[m_blockCount].i1 = (dword)vertexIndex;
                    int nextVertexIndex = vertexIndex + sliceVertexCount - 1;
                    m_blocks[m_blockCount].i2 = (dword)nextVertexIndex;
                    m_blocks[m_blockCount].texture = m_textureHandle;
                    ++m_blockCount;

                    m_blocks[m_blockCount].i0 = (dword)vertexIndex;
                    m_blocks[m_blockCount].i1 = (dword)(vertexIndex + sliceVertexCount);
                    m_blocks[m_blockCount].i2 = (dword)nextVertexIndex;
                    m_blocks[m_blockCount].texture = m_textureHandle;
                    ++vertexIndex;
                    ++m_blockCount;
                } while (--quadCount != 0);
            }
            sliceBaseVertex += sliceVertexCount;
        } while (--sliceCount != 0);
    }

    m_meshBlockCount = m_blockCount;
    m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_NONE);
    m_service->SetRenderState(RENDER_STATE_TEXTUREMAPBLEND, RENDER_TBLEND_MODULATE);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 1);
    m_service->SetRenderState(RENDER_STATE_ALPHATESTENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_SRCBLEND, RENDER_BLEND_ONE);
    m_service->SetRenderState(RENDER_STATE_DESTBLEND, RENDER_BLEND_INVSRCALPHA);
    m_service->SetRenderState(RENDER_STATE_FOGENABLE, 1);
    m_service->DrawMesh((dword)&unk_38180);
    m_service->SetRenderState(RENDER_STATE_ALPHABLENDENABLE, 0);
    m_service->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    return 1;
}

#pragma optimize("y", on)
