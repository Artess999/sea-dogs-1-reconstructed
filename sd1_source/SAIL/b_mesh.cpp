#include <windows.h>
#include <math.h>
#include <string.h>
#include "SAIL.h"

signed char g_map32[32] = {0, 0, 0, 1, 2, 2, 2, 3, 0, 1, 1, 1, 2, 3, 3, 3,
                           4, 4, 4, 5, 6, 6, 6, 7, 4, 5, 5, 5, 6, 7, 7, 7};
signed char g_group32[32] = {0,  1,  2,  8,  3,  9,  10, 11, 4,  5,  6,  12, 7,  13, 14, 15,
                             16, 17, 18, 24, 19, 25, 26, 27, 20, 21, 22, 28, 23, 29, 30, 31};
signed char g_group8Map[8] = {0, 0, 0, 1, 0, 1, 1, 1};
signed char g_group8[8] = {0, 1, 2, 4, 3, 5, 6, 7};
signed char g_map16[16] = {0, 0, 0, 0, 1, 1, 1, 2, 3, 1, 2, 2, 2, 3, 3, 3};
signed char g_group16[16] = {0, 1, 2, 3, 4, 5, 6, 9, 10, 11, 12, 7, 8, 13, 14, 15};

static __inline float NoiseSum4(dword &noiseIndex)
{
    noiseIndex = g_noiseIndex & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
    float sample0 = (float)g_noise[noiseIndex];
    noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
    float sample1 = (float)g_noise[noiseIndex];
    noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
    float sample2 = (float)g_noise[noiseIndex];
    noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
    float sample3 = (float)g_noise[noiseIndex];
    return sample0 + sample1 + sample2 + sample3;
}

static __inline void SetTri(SAIL_TRI &tri, dword vertex0, dword vertex1, dword vertex2, dword color)
{
    tri.i0 = vertex0;
    tri.i1 = vertex1;
    tri.i2 = vertex2;
    tri.color = color;
}

static __inline void ResetCloth(SAIL_CLOTH *cloth)
{
    cloth->Reset();
}

SAIL_CLOTH::SAIL_CLOTH(SAIL_DESC *desc, int normalColor, int blockedColor)
{
    m_normalColor = (dword)normalColor;
    m_blockedColor = (dword)blockedColor;
    float vx = desc->m_cornerA.x - desc->m_cornerB.x;
    float vy = desc->m_cornerA.y - desc->m_cornerB.y;
    float vz = desc->m_cornerA.z - desc->m_cornerB.z;
    float wx = desc->m_cornerC.x - desc->m_cornerB.x;
    float wy = desc->m_cornerC.y - desc->m_cornerB.y;
    float wz = desc->m_cornerC.z - desc->m_cornerB.z;
    m_level = 0;
    m_render = 0;
    m_windForceBias = 0.0f;
    m_windMaxSpeed = 0.0f;
    m_windScale = 0.0f;
    m_normalX = wz * vy - wy * vz;
    m_normalY = wx * vz - wz * vx;
    m_normalZ = wy * vx - wx * vy;
    float lenSq = m_normalX * m_normalX;
    lenSq += m_normalZ * m_normalZ;
    lenSq += m_normalY * m_normalY;
    float inv = 1.0f / (float)sqrt(lenSq);
    m_normalX = m_normalX * inv;
    m_normalY = m_normalY * inv;
    m_normalZ = m_normalZ * inv;
    m_normalOffset = desc->m_scale * -0.3f;
    if (fabs(-0.5) >= 0.01f)
    {
        m_windScale = 0.5f;
        dword noiseIndex;
        float noiseSum = NoiseSum4(noiseIndex);
        float wind = ((noiseSum - 9.0f) * 0.1f + 1.0f) * 0.5f;
        g_noiseIndex = noiseIndex + 1;
        if (wind < 0.0f)
            wind = 0.0f;
        m_windMaxSpeed = wind * 10.0f;
        m_windForceBias = wind * 0.6f - 0.03f;
        float turbulence = (1.0f - (0.9f - wind) * ((0.9f - 0.5f) * 1.234568f)) * 0.5f;
        m_turbulence = turbulence;
        if (turbulence < 0.0f)
            m_turbulence = 0.0f;
        ResetCloth(this);
    }
    m_mask = 0;
    m_scale = 1.0f;
}

void SAIL_CLOTH::Reset()
{
}

void SAIL_CLOTH::ApplyColors(float *color, float *)
{
}

void SAIL_CLOTH::SetWindAngleEnabled(byte value)
{
}

void SAIL_CLOTH::UpdateLevel(unsigned int level)
{
    if (level > 2)
        level = 2;
    if (m_level != level)
    {
        m_level = level;
        UpdateLod();
    }
}

void SAIL_CLOTH::RandomWind()
{
    dword noiseIndex;
    float noiseSum = NoiseSum4(noiseIndex);
    float wind = ((noiseSum - 9.0f) * 0.1f + 1.0f) * m_windScale;
    g_noiseIndex = noiseIndex + 1;
    if (wind < 0.0f)
        wind = 0.0f;
    m_windMaxSpeed = wind * 10.0f;
    m_windForceBias = wind * 0.6f - 0.03f;
    m_turbulence = (1.0f - (0.9f - wind) * (0.9f - m_windScale) * 1.234568f) * 0.5f;
    if (m_turbulence < 0.0f)
        m_turbulence = 0.0f;
    Reset();
}

void SAIL_CLOTH::UpdateWind(float, float)
{
    if (fabs(m_windScale - 0.9f) >= 0.01f)
    {
        m_windScale = 0.9f;
        dword noiseIndex;
        float noiseSum = NoiseSum4(noiseIndex);
        float wind = ((noiseSum - 9.0f) * 0.1f + 1.0f) * 0.9f;
        g_noiseIndex = noiseIndex + 1;
        if (wind < 0.0f)
            wind = 0.0f;
        m_windMaxSpeed = wind * 10.0f;
        m_windForceBias = wind * 0.6f - 0.03f;
        m_turbulence = (1.0f - (0.9f - wind) * (0.9f - m_windScale) * 1.234568f) * 0.5f;
        if (m_turbulence < 0.0f)
            m_turbulence = 0.0f;
        Reset();
    }
}

float SAIL_CLOTH::GetAngle()
{
    float length = sqrt(m_normalX * m_normalX + m_normalZ * m_normalZ);
    if (length == 0.0f)
        return 0.0f;
    float angle = (float)acos(m_normalZ / length);
    return angle;
}

void SAIL_MESH::BuildVertex(unsigned int gx, unsigned int gy, int index, SAIL_DESC *desc)
{
    m_verts[index].u = (float)gx * 0.248249992f;
    m_verts[index].v = (float)gy * 0.248249992f;
    m_verts[index].color = 0xFFFFFF;
    m_verts[index].specular = 0;
    SAIL_VERTEX *vertex = &m_verts[index];
    float normY = (float)gy * 0.25f;
    float centeredY = normY - 0.5f;
    float curveX = ((float)gx * 0.25f - 0.5f) * (1.0f - (0.25f - centeredY * centeredY) * 0.4f) + 0.5f;
    float xFalloff = 0.25f - (curveX - 0.5f) * (curveX - 0.5f);
    float curveY = (1.0f - xFalloff * 0.4f) * normY;
    int renderIndex = gx + gy * 5;
    float xValue = ((1.0f - curveY) * desc->m_cornerB.x + curveY * desc->m_cornerC.x) * curveX
                   + ((1.0f - curveY) * desc->m_cornerA.x + curveY * desc->m_cornerD.x) * (1.0f - curveX);
    vertex->x = xValue;
    m_render[renderIndex].baseX = vertex->x;
    float yValue = ((1.0f - curveY) * desc->m_cornerB.y + curveY * desc->m_cornerC.y) * curveX
                   + ((1.0f - curveY) * desc->m_cornerA.y + curveY * desc->m_cornerD.y) * (1.0f - curveX);
    vertex->y = yValue;
    m_render[renderIndex].baseY = vertex->y;
    float zValue = ((1.0f - curveY) * desc->m_cornerB.z + curveY * desc->m_cornerC.z) * curveX
                   + ((1.0f - curveY) * desc->m_cornerA.z + curveY * desc->m_cornerD.z) * (1.0f - curveX);
    vertex->z = zValue;
    m_render[renderIndex].baseZ = vertex->z;
    float shadeInput = xFalloff * 4.0f;
    float shade = (shadeInput * 0.8f + 0.2f) * ((0.25f - (curveY - 0.5f) * (curveY - 0.5f)) * 4.0f) * 3.0f;
    m_render[renderIndex].minPos = shade;
    m_render[renderIndex].pos = shade;
    m_render[renderIndex].index = index;
    if (!g_scaleReady)
    {
        float colorShape = (0.25f - (curveY - 0.3f) * (curveY - 0.3f)) * 4.0f;
        float colorScale = colorShape * shadeInput * 0.15f + 0.85f;
        g_colorScale[index] = colorScale;
        if (g_colorScale[index] > 1.0f)
            g_colorScale[index] = 1.0f;
        if (g_colorScale[index] < 0.0f)
            g_colorScale[index] = 0.0f;
    }
}

static __inline float EdgeLengthSquared(const float *from, const float *to)
{
    return (from[2] - to[2]) * (from[2] - to[2]) + (from[1] - to[1]) * (from[1] - to[1])
           + (from[0] - to[0]) * (from[0] - to[0]);
}

SAIL_MESH::SAIL_MESH(SAIL_DESC *desc, int normalColor, int blockedColor) : SAIL_CLOTH(desc, normalColor, blockedColor)
{
    m_render = AlignRenderStorage(m_renderStorage);
    memset(m_render, 0, sizeof(m_vertices) / sizeof(m_vertices[0]) * sizeof(SAIL_RENDER_VERTEX));
    m_invLengthAB = 1.0f / (float)sqrt(EdgeLengthSquared(desc->m_cornerA.v, desc->m_cornerB.v));
    m_verts = m_vertices;
    m_faces32 = m_faces32Data;
    m_faces8 = m_faces8Data;
    m_faces2 = m_faces2Data;
    m_invLengthAC = 1.0f / (float)sqrt(EdgeLengthSquared(desc->m_cornerA.v, desc->m_cornerC.v));

    BuildVertex(0, 0, 0, desc);
    BuildVertex(4, 0, 1, desc);
    BuildVertex(0, 4, 2, desc);
    BuildVertex(4, 4, 3, desc);
    BuildVertex(2, 0, 4, desc);
    BuildVertex(0, 2, 5, desc);
    BuildVertex(2, 2, 6, desc);
    BuildVertex(4, 2, 7, desc);
    BuildVertex(2, 4, 8, desc);
    BuildVertex(1, 0, 9, desc);
    BuildVertex(3, 0, 10, desc);
    BuildVertex(0, 1, 11, desc);
    BuildVertex(1, 1, 12, desc);
    BuildVertex(2, 1, 13, desc);
    BuildVertex(3, 1, 14, desc);
    BuildVertex(4, 1, 15, desc);
    BuildVertex(1, 2, 16, desc);
    BuildVertex(3, 2, 17, desc);
    BuildVertex(0, 3, 18, desc);
    BuildVertex(1, 3, 19, desc);
    BuildVertex(2, 3, 20, desc);
    BuildVertex(3, 3, 21, desc);
    BuildVertex(4, 3, 22, desc);
    BuildVertex(1, 4, 23, desc);
    BuildVertex(3, 4, 24, desc);

    dword color = m_normalColor;
    SetTri(m_faces32[0], 0, 9, 11, color);
    SetTri(m_faces32[1], 12, 11, 9, color);
    SetTri(m_faces32[2], 9, 4, 12, color);
    SetTri(m_faces32[3], 13, 12, 4, color);
    SetTri(m_faces32[4], 4, 10, 13, color);
    SetTri(m_faces32[5], 14, 13, 10, color);
    SetTri(m_faces32[6], 10, 1, 14, color);
    SetTri(m_faces32[7], 15, 14, 1, color);
    SetTri(m_faces32[8], 11, 12, 5, color);
    SetTri(m_faces32[9], 16, 5, 12, color);
    SetTri(m_faces32[10], 12, 13, 16, color);
    SetTri(m_faces32[11], 6, 16, 13, color);
    SetTri(m_faces32[12], 13, 14, 6, color);
    SetTri(m_faces32[13], 17, 6, 14, color);
    SetTri(m_faces32[14], 14, 15, 17, color);
    SetTri(m_faces32[15], 7, 17, 15, color);
    SetTri(m_faces32[16], 5, 16, 18, color);
    SetTri(m_faces32[17], 19, 18, 16, color);
    SetTri(m_faces32[18], 16, 6, 19, color);
    SetTri(m_faces32[19], 20, 19, 6, color);
    SetTri(m_faces32[20], 6, 17, 20, color);
    SetTri(m_faces32[21], 21, 20, 17, color);
    SetTri(m_faces32[22], 17, 7, 21, color);
    SetTri(m_faces32[23], 22, 21, 7, color);
    SetTri(m_faces32[24], 18, 19, 2, color);
    SetTri(m_faces32[25], 23, 2, 19, color);
    SetTri(m_faces32[26], 19, 20, 23, color);
    SetTri(m_faces32[27], 8, 23, 20, color);
    SetTri(m_faces32[28], 20, 21, 8, color);
    SetTri(m_faces32[29], 24, 8, 21, color);
    SetTri(m_faces32[30], 21, 22, 24, color);
    SetTri(m_faces32[31], 3, 24, 22, color);

    SetTri(m_faces8[0], 0, 4, 5, color);
    SetTri(m_faces8[1], 6, 5, 4, color);
    SetTri(m_faces8[2], 4, 1, 6, color);
    SetTri(m_faces8[3], 7, 6, 1, color);
    SetTri(m_faces8[4], 5, 6, 2, color);
    SetTri(m_faces8[5], 8, 2, 6, color);
    SetTri(m_faces8[6], 6, 7, 8, color);
    SetTri(m_faces8[7], 3, 8, 7, color);

    SetTri(m_faces2[0], 0, 1, 2, color);
    SetTri(m_faces2[1], 3, 2, 1, color);

    m_next.m_flags = 0;
    m_next.verts = m_verts;
    m_next.unk_18 = -1;
    m_next.unk_14 = 0;
    if (m_level == 2)
    {
        m_next.faces = m_faces2;
        m_next.triCount = SAIL_MESH_LOD0_FACE2_COUNT;
        m_next.vertCount = 4;
    }
    else if (m_level == 1)
    {
        m_next.faces = m_faces8;
        m_next.triCount = SAIL_MESH_LOD0_FACE8_COUNT;
        m_next.vertCount = 9;
    }
    else
    {
        m_next.faces = m_faces32;
        m_next.triCount = SAIL_MESH_LOD0_FACE_COUNT;
        m_next.vertCount = SAIL_MESH_LOD0_VERTEX_COUNT;
    }
    m_active = m_next;
    m_mask = 0;
    m_windAngleEnabled = 1;
    g_scaleReady = 1;
}

void SAIL_MESH::UpdateLod()
{
    if (m_level == 2)
    {
        m_next.faces = m_faces2;
        m_next.triCount = SAIL_MESH_LOD0_FACE2_COUNT;
        m_next.vertCount = 4;
    }
    else if (m_level == 1)
    {
        m_next.faces = m_faces8;
        m_next.triCount = SAIL_MESH_LOD0_FACE8_COUNT;
        m_next.vertCount = 9;
    }
    else
    {
        m_next.faces = m_faces32;
        m_next.triCount = SAIL_MESH_LOD0_FACE_COUNT;
        m_next.vertCount = SAIL_MESH_LOD0_VERTEX_COUNT;
    }
}

void SAIL_MESH::ApplyColors(float *color, float *)
{
    for (unsigned int vertexIndex = 0; vertexIndex < SAIL_MESH_LOD0_VERTEX_COUNT; ++vertexIndex)
    {
        float scale = g_colorScale[vertexIndex];
        CVECTOR channels;
        channels.x = scale * color[0];
        channels.y = scale * color[1];
        channels.z = scale * color[2];
        dword packedColor = (TruncToDword(channels.x * 255.0f) << 16) | (TruncToDword(channels.y * 255.0f) << 8)
                            | TruncToDword(channels.z * 255.0f);
        m_verts[vertexIndex].color = packedColor;
    }
}

byte SAIL_MESH::GetWindAngleEnabled()
{
    return m_windAngleEnabled;
}

void SAIL_MESH::SetWindAngleEnabled(byte value)
{
    m_windAngleEnabled = value;
}

void SAIL_MESH::Block(unsigned int index)
{
    if (index > 0x1F)
        return;
    dword faceBit = 1 << index;
    if (m_mask & faceBit)
        return;
    m_mask |= faceBit;
    m_faces32[index].color = m_blockedColor;
    UpdateNeighbors(index);
}

void SAIL_MESH::Release()
{
    if (!m_mask)
        return;
    dword maskBit = 1;
    if (!(m_mask & 1))
    {
        do
        {
            maskBit <<= 1;
        } while (!(m_mask & maskBit));
    }
    m_mask &= ~maskBit;
    int faceIndex = 0;
    while (!(maskBit & 1))
    {
        maskBit >>= 1;
        ++faceIndex;
    }
    m_faces32[faceIndex].color = m_normalColor;
    UpdateNeighbors(faceIndex);
}

void SAIL_MESH::ChangeColors(int blockedColor, int normalColor)
{
    dword oldColor = m_blockedColor;
    for (int faceIndex = 0; faceIndex < SAIL_MESH_LOD0_FACE_COUNT; ++faceIndex)
    {
        if (m_faces32[faceIndex].color == oldColor)
            m_faces32[faceIndex].color = blockedColor;
        else
            m_faces32[faceIndex].color = normalColor;
    }
    for (int lowerFaceIndex = 0; lowerFaceIndex < SAIL_MESH_LOD0_FACE8_COUNT; ++lowerFaceIndex)
    {
        if (m_faces8[lowerFaceIndex].color == oldColor)
            m_faces32[lowerFaceIndex].color = blockedColor;
        else
            m_faces8[lowerFaceIndex].color = normalColor;
    }
    for (int lowestFaceIndex = 0; lowestFaceIndex < SAIL_MESH_LOD0_FACE2_COUNT; ++lowestFaceIndex)
    {
        if (m_faces2[lowestFaceIndex].color == oldColor)
            m_faces32[lowestFaceIndex].color = blockedColor;
        else
            m_faces2[lowestFaceIndex].color = normalColor;
    }
    m_normalColor = normalColor;
    m_blockedColor = blockedColor;
}

void SAIL_MESH::UpdateNeighbors(int index)
{
    int group2 = 0;
    int group = g_map32[index];
    dword blockedColor = m_blockedColor;
    unsigned int blockedCount = 0;
    if (m_faces32[g_group32[group * 4 + 0]].color == blockedColor)
        ++blockedCount;
    if (m_faces32[g_group32[group * 4 + 1]].color == blockedColor)
        ++blockedCount;
    if (m_faces32[g_group32[group * 4 + 2]].color == blockedColor)
        ++blockedCount;
    if (m_faces32[g_group32[group * 4 + 3]].color == blockedColor)
        ++blockedCount;
    if (blockedCount >= 2)
        m_faces8[group].color = blockedColor;
    else
        m_faces8[group].color = m_normalColor;
    group2 = g_group8Map[group];
    blockedCount = 0;
    if (m_faces8[g_group8[group2 * 4 + 0]].color == blockedColor)
        ++blockedCount;
    if (m_faces8[g_group8[group2 * 4 + 1]].color == blockedColor)
        ++blockedCount;
    if (m_faces8[g_group8[group2 * 4 + 2]].color == blockedColor)
        ++blockedCount;
    if (m_faces8[g_group8[group2 * 4 + 3]].color == blockedColor)
        ++blockedCount;
    if (blockedCount >= 2)
        m_faces2[group2].color = blockedColor;
    else
        m_faces2[group2].color = m_normalColor;
}

void SAIL_MESH_LOD0::UpdateVertexInterior(int index)
{
    float neighborAverage =
        (m_render[index - 5].pos + m_render[index + 5].pos + m_render[index + 1].pos + m_render[index - 1].pos) * 0.25f;
    float velocity = ((neighborAverage - m_render[index].pos) * 0.7f + m_render[index].force + m_windForceBias) * 0.01f
                     + m_render[index].vel;
    m_render[index].vel = velocity;
    m_render[index].pos = velocity + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windMaxSpeed)
        m_render[index].vel = m_windMaxSpeed;
    if (neighborAverage - m_render[index].pos > 1.0f)
        m_render[index].pos = neighborAverage - 1.0f;
    if (neighborAverage - m_render[index].pos < -1.0f)
        m_render[index].pos = neighborAverage + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float offset = m_normalOffset * m_render[index].pos;
    m_verts[m_render[index].index].x = offset * m_normalX + m_render[index].baseX;
    m_verts[m_render[index].index].y = offset * m_normalY + m_render[index].baseY;
    m_verts[m_render[index].index].z = offset * m_normalZ + m_render[index].baseZ;
}

void SAIL_MESH_LOD0::UpdateVertexLeftEdge(int index)
{
    float neighborAverage = (m_render[index - 5].pos + m_render[index + 5].pos + m_render[index + 1].pos) * 0.25f;
    float velocity = ((neighborAverage - m_render[index].pos) * 0.7f + m_render[index].force + m_windForceBias) * 0.01f
                     + m_render[index].vel;
    m_render[index].vel = velocity;
    velocity = (m_render[index + 5].vel + m_render[index - 5].vel + m_render[index + 1].vel + velocity) * 0.25f;
    m_render[index].vel = velocity;
    m_render[index].pos = velocity + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windMaxSpeed)
        m_render[index].vel = m_windMaxSpeed;
    if (neighborAverage - m_render[index].pos > 1.0f)
        m_render[index].pos = neighborAverage - 1.0f;
    if (neighborAverage - m_render[index].pos < -1.0f)
        m_render[index].pos = neighborAverage + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float offset = m_normalOffset * m_render[index].pos;
    m_verts[m_render[index].index].x = offset * m_normalX + m_render[index].baseX;
    m_verts[m_render[index].index].y = offset * m_normalY + m_render[index].baseY;
    m_verts[m_render[index].index].z = offset * m_normalZ + m_render[index].baseZ;
}

void SAIL_MESH_LOD0::UpdateVertexRightEdge(int index)
{
    float neighborAverage = (m_render[index - 5].pos + m_render[index + 5].pos + m_render[index - 1].pos) * 0.25f;
    float velocity = ((neighborAverage - m_render[index].pos) * 0.7f + m_render[index].force + m_windForceBias) * 0.01f
                     + m_render[index].vel;
    m_render[index].vel = velocity;
    velocity = (m_render[index + 5].vel + m_render[index - 5].vel + m_render[index - 1].vel + velocity) * 0.25f;
    m_render[index].vel = velocity;
    m_render[index].pos = velocity + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windMaxSpeed)
        m_render[index].vel = m_windMaxSpeed;
    if (neighborAverage - m_render[index].pos > 1.0f)
        m_render[index].pos = neighborAverage - 1.0f;
    if (neighborAverage - m_render[index].pos < -1.0f)
        m_render[index].pos = neighborAverage + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float offset = m_normalOffset * m_render[index].pos;
    m_verts[m_render[index].index].x = offset * m_normalX + m_render[index].baseX;
    m_verts[m_render[index].index].y = offset * m_normalY + m_render[index].baseY;
    m_verts[m_render[index].index].z = offset * m_normalZ + m_render[index].baseZ;
}

void SAIL_MESH_LOD0::UpdateVertexBottomEdge(int index)
{
    float neighborAverage = (m_render[index - 5].pos + m_render[index + 1].pos + m_render[index - 1].pos) * 0.25f;
    float velocity = ((neighborAverage - m_render[index].pos) * 0.7f + m_render[index].force + m_windForceBias) * 0.01f
                     + m_render[index].vel;
    m_render[index].vel = velocity;
    velocity = (m_render[index - 5].vel + m_render[index + 1].vel + m_render[index - 1].vel + velocity) * 0.25f;
    m_render[index].vel = velocity;
    m_render[index].pos = velocity + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windMaxSpeed)
        m_render[index].vel = m_windMaxSpeed;
    if (neighborAverage - m_render[index].pos > 1.0f)
        m_render[index].pos = neighborAverage - 1.0f;
    if (neighborAverage - m_render[index].pos < -1.0f)
        m_render[index].pos = neighborAverage + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float offset = m_normalOffset * m_render[index].pos;
    m_verts[m_render[index].index].x = offset * m_normalX + m_render[index].baseX;
    m_verts[m_render[index].index].y = offset * m_normalY + m_render[index].baseY;
    m_verts[m_render[index].index].z = offset * m_normalZ + m_render[index].baseZ;
}

void SAIL_MESH_LOD0::UpdateVertexInteriorScaled(int index, float scale)
{
    float neighborAverage =
        (m_render[index - 5].pos + m_render[index + 5].pos + m_render[index + 1].pos + m_render[index - 1].pos) * 0.25f;
    float velocity = ((neighborAverage - m_render[index].pos) * 0.7f + m_render[index].force + m_windForceBias) * 0.01f
                     + m_render[index].vel;
    m_render[index].vel = velocity;
    velocity =
        (m_render[index + 5].vel + m_render[index - 5].vel + m_render[index + 1].vel + m_render[index - 1].vel) * 0.001f
        + velocity;
    m_render[index].vel = velocity;
    m_render[index].pos = velocity + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windMaxSpeed)
        m_render[index].vel = m_windMaxSpeed;
    if (neighborAverage - m_render[index].pos > 1.0f)
        m_render[index].pos = neighborAverage - 1.0f;
    if (neighborAverage - m_render[index].pos < -1.0f)
        m_render[index].pos = neighborAverage + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float offset = scale * m_normalOffset * m_render[index].pos;
    m_verts[m_render[index].index].x = offset * m_normalX + m_render[index].baseX;
    m_verts[m_render[index].index].y = offset * m_normalY + m_render[index].baseY;
    m_verts[m_render[index].index].z = offset * m_normalZ + m_render[index].baseZ;
}

void SAIL_MESH_LOD0::UpdateVertexLeftEdgeScaled(int index, float scale)
{
    float neighborAverage = (m_render[index - 5].pos + m_render[index + 5].pos + m_render[index + 1].pos) * 0.25f;
    float velocity = ((neighborAverage - m_render[index].pos) * 0.7f + m_render[index].force + m_windForceBias) * 0.01f
                     + m_render[index].vel;
    m_render[index].vel = velocity;
    velocity = (m_render[index + 5].vel + m_render[index - 5].vel + m_render[index + 1].vel + velocity) * 0.25f;
    m_render[index].vel = velocity;
    m_render[index].pos = velocity + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windMaxSpeed)
        m_render[index].vel = m_windMaxSpeed;
    if (neighborAverage - m_render[index].pos > 1.0f)
        m_render[index].pos = neighborAverage - 1.0f;
    if (neighborAverage - m_render[index].pos < -1.0f)
        m_render[index].pos = neighborAverage + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float offset = m_normalOffset * m_render[index].pos * scale;
    m_verts[m_render[index].index].x = offset * m_normalX + m_render[index].baseX;
    m_verts[m_render[index].index].y = offset * m_normalY + m_render[index].baseY;
    m_verts[m_render[index].index].z = offset * m_normalZ + m_render[index].baseZ;
}

void SAIL_MESH_LOD0::UpdateVertexRightEdgeScaled(int index, float scale)
{
    float neighborAverage = (m_render[index - 5].pos + m_render[index + 5].pos + m_render[index - 1].pos) * 0.25f;
    float velocity = ((neighborAverage - m_render[index].pos) * 0.7f + m_render[index].force + m_windForceBias) * 0.01f
                     + m_render[index].vel;
    m_render[index].vel = velocity;
    velocity = (m_render[index + 5].vel + m_render[index - 5].vel + m_render[index - 1].vel + velocity) * 0.25f;
    m_render[index].vel = velocity;
    m_render[index].pos = velocity + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windMaxSpeed)
        m_render[index].vel = m_windMaxSpeed;
    if (neighborAverage - m_render[index].pos > 1.0f)
        m_render[index].pos = neighborAverage - 1.0f;
    if (neighborAverage - m_render[index].pos < -1.0f)
        m_render[index].pos = neighborAverage + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float offset = scale * m_normalOffset * m_render[index].pos;
    m_verts[m_render[index].index].x = offset * m_normalX + m_render[index].baseX;
    m_verts[m_render[index].index].y = offset * m_normalY + m_render[index].baseY;
    m_verts[m_render[index].index].z = offset * m_normalZ + m_render[index].baseZ;
}

void SAIL_MESH_LOD0::UpdateVertexBottomEdgeScaled(int index, float scale)
{
    float neighborAverage = (m_render[index - 5].pos + m_render[index + 1].pos + m_render[index - 1].pos) * 0.25f;
    float velocity = ((neighborAverage - m_render[index].pos) * 0.7f + m_render[index].force + m_windForceBias) * 0.01f
                     + m_render[index].vel;
    m_render[index].vel = velocity;
    velocity = (m_render[index - 5].vel + m_render[index + 1].vel + m_render[index - 1].vel + velocity) * 0.25f;
    m_render[index].vel = velocity;
    m_render[index].pos = velocity + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windMaxSpeed)
        m_render[index].vel = m_windMaxSpeed;
    if (neighborAverage - m_render[index].pos > 1.0f)
        m_render[index].pos = neighborAverage - 1.0f;
    if (neighborAverage - m_render[index].pos < -1.0f)
        m_render[index].pos = neighborAverage + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float offset = scale * m_normalOffset * m_render[index].pos;
    m_verts[m_render[index].index].x = offset * m_normalX + m_render[index].baseX;
    m_verts[m_render[index].index].y = offset * m_normalY + m_render[index].baseY;
    m_verts[m_render[index].index].z = offset * m_normalZ + m_render[index].baseZ;
}

void SAIL_MESH_LOD0::MoveVertexToward(int target, int source, float factor)
{
    int targetIndex = m_render[target].index;
    int sourceIndex = m_render[source].index;
    m_verts[targetIndex].x = (m_verts[targetIndex].x - m_verts[sourceIndex].x) * factor;
    m_verts[targetIndex].y = (m_verts[targetIndex].y - m_verts[sourceIndex].y) * factor;
    m_verts[targetIndex].z = (m_verts[targetIndex].z - m_verts[sourceIndex].z) * factor;
}

void SAIL_MESH_LOD0::AddVertexPosition(int target, int source)
{
    int targetVertexIndex = m_render[target].index;
    int sourceVertexIndex = m_render[source].index;
    m_verts[targetVertexIndex].x = m_verts[targetVertexIndex].x + m_verts[sourceVertexIndex].x;
    m_verts[targetVertexIndex].y = m_verts[targetVertexIndex].y + m_verts[sourceVertexIndex].y;
    m_verts[targetVertexIndex].z = m_verts[targetVertexIndex].z + m_verts[sourceVertexIndex].z;
}

void SAIL_MESH_LOD0::CommitVertex(int index, float scale)
{
    SAIL_RENDER_VERTEX *renderVertex = &m_render[index];
    float offset = scale * m_normalOffset * m_render[index].pos;
    SAIL_VERTEX *vertex = &m_verts[renderVertex->index];
    vertex->x = offset * m_normalX + renderVertex->baseX;
    vertex->y = offset * m_normalY + renderVertex->baseY;
    vertex->z = offset * m_normalZ + renderVertex->baseZ;
}

void SAIL_MESH_LOD0::UpdateLod()
{
    m_savedLevel = m_level;
    if (m_furled)
        m_level = 2;
    SAIL_MESH::UpdateLod();
}

void SAIL_MESH_LOD0::TransitionForward()
{
    m_transitionForward = 1;
    m_transitionBackward = 0;
    m_level = m_savedLevel;
    m_furled = 0;
}

void SAIL_MESH_LOD0::TransitionBackward()
{
    m_transitionForward = 0;
    m_transitionBackward = 1;
    m_furled = 0;
    m_level = m_savedLevel;
    SAIL_MESH::UpdateLod();
}

byte SAIL_MESH_LOD0::IsFurled()
{
    return m_furled;
}

SAIL_MESH_LOD0::SAIL_MESH_LOD0(SAIL_DESC *desc, int normalColor, int blockedColor, char startExpanded)
    : SAIL_MESH(desc, normalColor, blockedColor)
{
    m_savedLevel = m_level;
    m_noiseTimer = 0;
    m_stepTimer = 100;
    m_transitionDirty = 1;
    m_furled = 0;
    m_transitionBackward = 0;
    m_transitionForward = 0;
    m_rowBlend4 = 1.0f;
    m_rowBlend3 = 1.0f;
    m_rowBlend2 = 1.0f;
    m_rowBlend1 = 1.0f;
    Advance(1000);
    if (!startExpanded)
    {
        m_level = m_savedLevel;
        m_rowBlend4 = 0.05f;
        m_rowBlend3 = 0.05f;
        m_rowBlend2 = 0.05f;
        m_rowBlend1 = 0.05f;
        m_transitionForward = 0;
        m_transitionBackward = 1;
        m_furled = 0;
        SAIL_MESH::UpdateLod();
        Advance(100);
        m_transitionForward = 1;
        m_transitionBackward = 0;
        m_level = m_savedLevel;
        m_furled = 0;
        Advance(1000);
    }
}

void SAIL_MESH_LOD1::BuildVertex(unsigned int gx, unsigned int gy, int renderIndex, int clothIndex, SAIL_DESC *desc)
{
    m_verts[clothIndex].u = (float)gx * 0.248249992f;
    m_verts[clothIndex].v = (float)gy * 0.248249992f;
    m_verts[clothIndex].color = 0xFFFFFF;
    m_verts[clothIndex].specular = 0;
    SAIL_VERTEX *vertex = &m_verts[clothIndex];
    float blendA = (float)gy * 0.25f;
    float rowRatio = 1.0f;
    if (gy != 0)
        rowRatio = 1.0f - (float)gx / (float)gy;
    blendA = (1.0f - (0.25f - (rowRatio - 0.5f) * (rowRatio - 0.5f)) * 0.15f) * blendA;
    float blendB = (1.0f - (0.25f - (blendA - 0.4f) * (blendA - 0.4f)) * 0.5f) * rowRatio;
    if (blendB > 1.0f)
        blendB = 1.0f;
    float invBlendA = 1.0f - blendA;
    float cornerAx = invBlendA * desc->m_cornerA.x;
    float edgeABx = blendA * desc->m_cornerB.x + cornerAx;
    float cornerCx = blendA * desc->m_cornerC.x + cornerAx;
    float cornerAy = invBlendA * desc->m_cornerA.y;
    float edgeABy = blendA * desc->m_cornerB.y + cornerAy;
    float cornerCy = blendA * desc->m_cornerC.y + cornerAy;
    float cornerAz = invBlendA * desc->m_cornerA.z;
    float edgeABz = blendA * desc->m_cornerB.z + cornerAz;
    float cornerCz = blendA * desc->m_cornerC.z + cornerAz;
    float edgeFactor = (0.25f - (blendB - 0.7f) * (blendB - 0.7f)) * 4.0f;
    if (edgeFactor < 0.0f)
        edgeFactor = 0.0f;
    if (edgeFactor > 1.0f)
        edgeFactor = 1.0f;
    float shade = (0.25f - (blendA - 0.5f) * (blendA - 0.5f)) * 4.0f;
    shade *= edgeFactor;
    shade *= 2.15f;
    m_render[renderIndex].minPos = shade;
    m_render[renderIndex].pos = shade;
    vertex->x = (cornerCx - edgeABx) * blendB + edgeABx;
    m_render[renderIndex].baseX = vertex->x;
    vertex->y = (cornerCy - edgeABy) * blendB + edgeABy;
    m_render[renderIndex].baseY = vertex->y;
    vertex->z = (cornerCz - edgeABz) * blendB + edgeABz;
    m_render[renderIndex].baseZ = vertex->z;
    m_render[renderIndex].index = clothIndex;
    if (!g_scaleReadyLod1)
    {
        float colorScale = (0.25f - (blendA - 0.3f) * (blendA - 0.3f)) * 4.0f;
        colorScale *= 0.1f;
        colorScale += 0.9f;
        g_colorScaleLod1[clothIndex] = colorScale;
        if (g_colorScaleLod1[clothIndex] > 1.0f)
            g_colorScaleLod1[clothIndex] = 1.0f;
        if (g_colorScaleLod1[clothIndex] < 0.0f)
            g_colorScaleLod1[clothIndex] = 0.0f;
    }
}

void SAIL_MESH_LOD1::CalcTargetPos(unsigned int gx, unsigned int gy, int index, SAIL_DESC *desc)
{
    float normY = (float)gy * 0.25f;
    float rowRatio = 1.0f;
    if (gy != 0)
        rowRatio = 1.0f - (float)gx / (float)gy;
    float invNormY = 1.0f - normY;
    float cornerAx = invNormY * desc->m_cornerA.x;
    float edgeABx = normY * desc->m_cornerB.x + cornerAx;
    float cornerAy = invNormY * desc->m_cornerA.y;
    float edgeABy = normY * desc->m_cornerB.y + cornerAy;
    float cornerAz = invNormY * desc->m_cornerA.z;
    float edgeABz = normY * desc->m_cornerB.z + cornerAz;
    m_target[index][0] = ((normY * desc->m_cornerD.x + cornerAx) - edgeABx) * rowRatio + edgeABx;
    m_target[index][1] = ((normY * desc->m_cornerD.y + cornerAy) - edgeABy) * rowRatio + edgeABy;
    m_target[index][2] = ((normY * desc->m_cornerD.z + cornerAz) - edgeABz) * rowRatio + edgeABz;
}

SAIL_MESH_LOD1::SAIL_MESH_LOD1(SAIL_DESC *desc, int normalColor, int blockedColor)
    : SAIL_CLOTH(desc, normalColor, blockedColor)
{
    m_render = AlignRenderStorage(m_renderStorage);
    memset(m_render, 0, sizeof(m_vertices) / sizeof(m_vertices[0]) * sizeof(SAIL_RENDER_VERTEX));
    m_normalX = -m_normalX;
    m_normalY = -m_normalY;
    m_normalZ = -m_normalZ;
    float edgeCBZ = (desc->m_cornerC.z - desc->m_cornerB.z);
    float edgeCBY = (desc->m_cornerC.y - desc->m_cornerB.y);
    float edgeCBX = (desc->m_cornerC.x - desc->m_cornerB.x);
    float edgeABZ = (desc->m_cornerA.z - desc->m_cornerB.z);
    float edgeABY = (desc->m_cornerA.y - desc->m_cornerB.y);
    float edgeABX = (desc->m_cornerA.x - desc->m_cornerB.x);
    m_verts = m_vertices;
    m_faces32 = m_faces16Data;
    m_faces8 = m_faces4Data;
    m_faces2 = m_faces1Data;
    m_invLengthCB = 1.0f / (float)sqrt(edgeCBZ * edgeCBZ + edgeCBY * edgeCBY + edgeCBX * edgeCBX);
    m_invLengthAB = 1.0f / (float)sqrt(edgeABZ * edgeABZ + edgeABY * edgeABY + edgeABX * edgeABX);

    BuildVertex(0, 0, 0, 0, desc);
    BuildVertex(0, 4, 10, 1, desc);
    BuildVertex(4, 4, 14, 2, desc);
    BuildVertex(0, 2, 3, 3, desc);
    BuildVertex(2, 2, 5, 4, desc);
    BuildVertex(2, 4, 12, 5, desc);
    BuildVertex(0, 1, 1, 6, desc);
    BuildVertex(1, 1, 2, 7, desc);
    BuildVertex(1, 2, 4, 8, desc);
    BuildVertex(0, 3, 6, 9, desc);
    BuildVertex(1, 3, 7, 10, desc);
    BuildVertex(2, 3, 8, 11, desc);
    BuildVertex(3, 3, 9, 12, desc);
    BuildVertex(1, 4, 11, 13, desc);
    BuildVertex(3, 4, 13, 14, desc);

    CalcTargetPos(0, 0, 0, desc);
    CalcTargetPos(0, 4, 1, desc);
    CalcTargetPos(4, 4, 2, desc);
    CalcTargetPos(0, 2, 3, desc);
    CalcTargetPos(2, 2, 4, desc);
    CalcTargetPos(2, 4, 5, desc);
    CalcTargetPos(0, 1, 6, desc);
    CalcTargetPos(1, 1, 7, desc);
    CalcTargetPos(1, 2, 8, desc);
    CalcTargetPos(0, 3, 9, desc);
    CalcTargetPos(1, 3, 10, desc);
    CalcTargetPos(2, 3, 11, desc);
    CalcTargetPos(3, 3, 12, desc);
    CalcTargetPos(1, 4, 13, desc);
    CalcTargetPos(3, 4, 14, desc);

    dword color = m_normalColor;
    SetTri(m_faces32[0], 6, 7, 0, color);
    SetTri(m_faces32[1], 6, 7, 3, color);
    SetTri(m_faces32[2], 8, 3, 7, color);
    SetTri(m_faces32[3], 8, 4, 7, color);
    SetTri(m_faces32[4], 3, 8, 9, color);
    SetTri(m_faces32[5], 10, 9, 8, color);
    SetTri(m_faces32[6], 8, 4, 10, color);
    SetTri(m_faces32[7], 11, 10, 4, color);
    SetTri(m_faces32[8], 11, 12, 4, color);
    SetTri(m_faces32[9], 9, 10, 1, color);
    SetTri(m_faces32[10], 13, 1, 10, color);
    SetTri(m_faces32[11], 10, 11, 13, color);
    SetTri(m_faces32[12], 5, 13, 11, color);
    SetTri(m_faces32[13], 11, 12, 5, color);
    SetTri(m_faces32[14], 14, 5, 12, color);
    SetTri(m_faces32[15], 14, 2, 12, color);

    SetTri(m_faces8[0], 3, 4, 0, color);
    SetTri(m_faces8[1], 3, 4, 1, color);
    SetTri(m_faces8[2], 5, 1, 4, color);
    SetTri(m_faces8[3], 5, 2, 4, color);

    SetTri(m_faces2[0], 1, 2, 0, color);

    m_next.m_flags = 0;
    m_next.verts = m_verts;
    m_next.unk_18 = -1;
    m_next.unk_14 = 0;
    if (m_level == 2)
    {
        m_next.faces = m_faces2;
        m_next.triCount = 1;
        m_next.vertCount = 3;
    }
    else if (m_level == 1)
    {
        m_next.faces = m_faces8;
        m_next.triCount = 4;
        m_next.vertCount = 6;
    }
    else
    {
        m_next.faces = m_faces32;
        m_next.triCount = SAIL_MESH_LOD1_FACE_COUNT;
        m_next.vertCount = SAIL_MESH_LOD1_VERTEX_COUNT;
    }
    m_active = m_next;
    m_mask = 0;
    g_scaleReadyLod1 = 1;
}

void SAIL_MESH_LOD1::UpdateLod()
{
    if (m_level == 2)
    {
        m_next.faces = m_faces2;
        m_next.triCount = 1;
        m_next.vertCount = 3;
    }
    else if (m_level == 1)
    {
        m_next.faces = m_faces8;
        m_next.triCount = 4;
        m_next.vertCount = 6;
    }
    else
    {
        m_next.faces = m_faces32;
        m_next.triCount = SAIL_MESH_LOD1_FACE_COUNT;
        m_next.vertCount = SAIL_MESH_LOD1_VERTEX_COUNT;
    }
}

void SAIL_MESH_LOD1::ApplyColors(float *color, float *)
{
    for (unsigned int vertexIndex = 0; vertexIndex < SAIL_MESH_LOD1_VERTEX_COUNT; ++vertexIndex)
    {
        float scale = g_colorScaleLod1[vertexIndex];
        CVECTOR channels;
        channels.x = scale * color[0];
        channels.y = scale * color[1];
        channels.z = scale * color[2];
        dword packedColor = (TruncToDword(channels.x * 255.0f) << 16) | (TruncToDword(channels.y * 255.0f) << 8)
                            | TruncToDword(channels.z * 255.0f);
        m_verts[vertexIndex].color = packedColor;
    }
}

byte SAIL_MESH_LOD1::GetWindAngleEnabled()
{
    return 0;
}

void SAIL_MESH_LOD1::Block(unsigned int index)
{
    if (index > SAIL_MESH_LOD1_FACE_COUNT - 1)
        return;
    dword faceMask = 3 << (2 * index);
    if (m_mask & faceMask)
        return;
    m_mask |= faceMask;
    m_faces32[index].color = m_blockedColor;
    UpdateNeighbors(index);
}

void SAIL_MESH_LOD1::Release()
{
    if (!m_mask)
        return;
    dword maskBit = 3;
    if (!(m_mask & 3))
    {
        do
        {
            maskBit <<= 2;
        } while (!(m_mask & maskBit));
    }
    m_mask &= ~maskBit;
    unsigned int faceIndex = 0;
    while (!(maskBit & 1))
    {
        maskBit >>= 1;
        ++faceIndex;
    }
    faceIndex >>= 1;
    m_faces32[faceIndex].color = m_normalColor;
    UpdateNeighbors(faceIndex);
}

void SAIL_MESH_LOD1::ChangeColors(int blockedColor, int normalColor)
{
    dword oldColor = m_blockedColor;
    SAIL_TRI *facePtr = m_faces32;
    SAIL_TRI *upperFacePtr = facePtr;
    for (int remainingFaces = SAIL_MESH_LOD1_FACE_COUNT; remainingFaces != 0; --remainingFaces, ++facePtr)
    {
        if (facePtr->color == oldColor)
            facePtr->color = blockedColor;
        else
            facePtr->color = normalColor;
    }
    SAIL_TRI *lowerFacePtr = m_faces8;
    for (int remainingLower = 4; remainingLower != 0; --remainingLower, ++upperFacePtr, ++lowerFacePtr)
    {
        if (lowerFacePtr->color == oldColor)
            upperFacePtr->color = blockedColor;
        else
            lowerFacePtr->color = normalColor;
    }
    if (m_faces2[0].color == oldColor)
        m_faces32[0].color = blockedColor;
    else
        m_faces2[0].color = normalColor;
    m_normalColor = normalColor;
    m_blockedColor = blockedColor;
}

void SAIL_MESH_LOD1::UpdateNeighbors(int index)
{
    int group = g_map16[index];
    dword blockedColor = m_blockedColor;
    unsigned int blockedCount = 0;
    if (m_faces32[g_group16[group * 4 + 0]].color == blockedColor)
        ++blockedCount;
    if (m_faces32[g_group16[group * 4 + 1]].color == blockedColor)
        ++blockedCount;
    if (m_faces32[g_group16[group * 4 + 2]].color == blockedColor)
        ++blockedCount;
    if (m_faces32[g_group16[group * 4 + 3]].color == blockedColor)
        ++blockedCount;
    if (blockedCount >= 2)
        m_faces8[group].color = blockedColor;
    else
        m_faces8[group].color = m_normalColor;
    blockedCount = 0;
    if (m_faces8[0].color == blockedColor)
        ++blockedCount;
    if (m_faces8[1].color == blockedColor)
        ++blockedCount;
    if (m_faces8[2].color == blockedColor)
        ++blockedCount;
    if (m_faces8[3].color == blockedColor)
        ++blockedCount;
    if (blockedCount >= 2)
        m_faces2[0].color = blockedColor;
    else
        m_faces2[0].color = m_normalColor;
}

void SAIL_MESH_LOD1_LOW::UpdateVertexFourNeighbors(int index, int neighborA, int neighborB)
{
    float neighborAverage =
        (m_render[index + 1].pos + m_render[neighborA].pos + m_render[neighborB].pos + m_render[index - 1].pos) * 0.25f;
    float velocity = ((neighborAverage - m_render[index].pos) * 0.6f + m_render[index].force + m_windForceBias) * 0.01f
                     + m_render[index].vel;
    m_render[index].vel = velocity;
    m_render[index].pos = velocity + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.99f;
    if (m_render[index].vel > m_windMaxSpeed)
        m_render[index].vel = m_windMaxSpeed;
    if (neighborAverage - m_render[index].pos > 1.0f)
        m_render[index].pos = neighborAverage - 1.0f;
    if (neighborAverage - m_render[index].pos < -1.0f)
        m_render[index].pos = neighborAverage + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float offset = m_normalOffset * m_render[index].pos;
    m_verts[m_render[index].index].x = offset * m_normalX + m_render[index].baseX;
    m_verts[m_render[index].index].y = offset * m_normalY + m_render[index].baseY;
    m_verts[m_render[index].index].z = offset * m_normalZ + m_render[index].baseZ;
}

void SAIL_MESH_LOD1_LOW::UpdateVertexThreeNeighbors(int index, int neighborA, int neighborB)
{
    float neighborAverage = (m_render[index + 1].pos + m_render[neighborA].pos + m_render[neighborB].pos) * 0.25f;
    float velocity = ((neighborAverage - m_render[index].pos) * 0.6f + m_render[index].force + m_windForceBias) * 0.01f
                     + m_render[index].vel;
    m_render[index].vel = velocity;
    m_render[index].pos = velocity + m_render[index].pos;
    m_render[index].pos = m_render[index].pos + m_render[index].vel;
    m_render[index].vel = m_render[index].vel * 0.99f;
    if (m_render[index].vel > m_windMaxSpeed)
        m_render[index].vel = m_windMaxSpeed;
    if (neighborAverage - m_render[index].pos > 1.0f)
        m_render[index].pos = neighborAverage - 1.0f;
    if (neighborAverage - m_render[index].pos < -1.0f)
        m_render[index].pos = neighborAverage + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float offset = m_normalOffset * m_render[index].pos;
    m_verts[m_render[index].index].x = offset * m_normalX + m_render[index].baseX;
    m_verts[m_render[index].index].y = offset * m_normalY + m_render[index].baseY;
    m_verts[m_render[index].index].z = offset * m_normalZ + m_render[index].baseZ;
}

void SAIL_MESH_LOD1_LOW::UpdateVertexThreeNeighborsSmoothed(int index, int neighborA)
{
    float neighborAverage = (m_render[index + 1].pos + m_render[index - 1].pos + m_render[neighborA].pos) * 0.25f;
    float velocity = ((neighborAverage - m_render[index].pos) * 0.6f + m_render[index].force + m_windForceBias) * 0.01f
                     + m_render[index].vel;
    m_render[index].vel = velocity;
    velocity = (m_render[neighborA].vel + m_render[index + 1].vel + m_render[index - 1].vel + velocity) * 0.25f;
    m_render[index].vel = velocity;
    m_render[index].pos = velocity + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.99f;
    if (m_render[index].vel > m_windMaxSpeed)
        m_render[index].vel = m_windMaxSpeed;
    if (neighborAverage - m_render[index].pos > 1.0f)
        m_render[index].pos = neighborAverage - 1.0f;
    if (neighborAverage - m_render[index].pos < -1.0f)
        m_render[index].pos = neighborAverage + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float offset = m_normalOffset * m_render[index].pos;
    m_verts[m_render[index].index].x = offset * m_normalX + m_render[index].baseX;
    m_verts[m_render[index].index].y = offset * m_normalY + m_render[index].baseY;
    m_verts[m_render[index].index].z = offset * m_normalZ + m_render[index].baseZ;
}

void SAIL_MESH_LOD1_LOW::BlendTarget(int index)
{
    float invBlend = 1.0f - m_blendFactor;
    int vertexIndex = m_render[index].index;
    m_verts[vertexIndex].x = m_verts[vertexIndex].x * m_blendFactor + invBlend * m_target[vertexIndex][0];
    m_verts[vertexIndex].y = m_verts[vertexIndex].y * m_blendFactor + invBlend * m_target[vertexIndex][1];
    m_verts[vertexIndex].z = m_verts[vertexIndex].z * m_blendFactor + invBlend * m_target[vertexIndex][2];
}

void SAIL_MESH_LOD1_LOW::CommitVertex(int index)
{
    SAIL_RENDER_VERTEX *renderVertex = &m_render[index];
    float offset = m_normalOffset * m_render[index].pos;
    SAIL_VERTEX *vertex = &m_verts[renderVertex->index];
    vertex->x = offset * m_normalX + renderVertex->baseX;
    vertex->y = offset * m_normalY + renderVertex->baseY;
    vertex->z = offset * m_normalZ + renderVertex->baseZ;
}

SAIL_MESH_LOD1_LOW::SAIL_MESH_LOD1_LOW(SAIL_DESC *desc, int normalColor, int blockedColor, char startExpanded)
    : SAIL_MESH_LOD1(desc, normalColor, blockedColor)
{
    m_savedLevel = m_level;
    m_noiseTimer = 0;
    m_transitionDirty = 1;
    m_furled = 0;
    m_transitionBackward = 0;
    if (startExpanded)
    {
        m_blendFactor = 1.0f;
        m_transitionForward = 0;
        return;
    }
    m_blendFactor = 0.0f;
    m_transitionForward = 0;
    m_transitionBackward = 1;
    m_furled = 0;
    SAIL_MESH_LOD1::UpdateLod();
    Advance(100);
    m_level = m_savedLevel;
    m_transitionForward = 1;
    m_transitionBackward = 0;
    m_furled = 0;
    Advance(1000);
}

void SAIL_MESH_LOD1_LOW::UpdateLod()
{
    m_savedLevel = m_level;
    if (m_furled)
        m_level = 2;
    SAIL_MESH_LOD1::UpdateLod();
}

void SAIL_MESH_LOD1_LOW::TransitionForward()
{
    m_transitionForward = 1;
    m_transitionBackward = 0;
    m_level = m_savedLevel;
    m_furled = 0;
}

void SAIL_MESH_LOD1_LOW::TransitionBackward()
{
    m_transitionBackward = 1;
    m_transitionForward = 0;
    m_furled = 0;
    m_level = m_savedLevel;
    SAIL_MESH_LOD1::UpdateLod();
}

byte SAIL_MESH_LOD1_LOW::IsFurled()
{
    return m_furled;
}

void SAIL_MESH_LOD0::Advance(int delta)
{
    if (m_furled)
        return;
    m_stepTimer += delta;
    if (m_transitionForward)
    {
        float rampStep = (float)delta * m_scale * 0.0004f;
        float nextBlend = m_rowBlend1 - rampStep;
        m_rowBlend1 = nextBlend;
        if (nextBlend <= 0.05f)
        {
            nextBlend = m_rowBlend2 - rampStep;
            m_rowBlend1 = 0.05f;
            m_rowBlend2 = nextBlend;
            if (nextBlend <= 0.05f)
            {
                nextBlend = m_rowBlend3 - rampStep;
                m_rowBlend2 = 0.05f;
                m_rowBlend3 = nextBlend;
                if (nextBlend <= 0.05f)
                {
                    nextBlend = m_rowBlend4 - rampStep;
                    m_rowBlend3 = 0.05f;
                    m_rowBlend4 = nextBlend;
                    if (nextBlend <= 0.05f)
                    {
                        m_rowBlend4 = 0.05f;
                        m_furled = 1;
                        m_transitionForward = 0;
                        UpdateLod();
                        m_transitionDirty = 1;
                    }
                }
            }
        }
    }
    if (m_transitionBackward)
    {
        float rampStep = (float)delta * m_scale * 0.001f;
        float nextBlend = m_rowBlend4 + rampStep;
        m_rowBlend4 = nextBlend;
        if (nextBlend >= 1.0f)
        {
            nextBlend = rampStep + m_rowBlend3;
            m_rowBlend4 = 1.0f;
            m_rowBlend3 = nextBlend;
            if (nextBlend >= 1.0f)
            {
                nextBlend = rampStep + m_rowBlend2;
                m_rowBlend3 = 1.0f;
                m_rowBlend2 = nextBlend;
                if (nextBlend >= 1.0f)
                {
                    nextBlend = rampStep + m_rowBlend1;
                    m_rowBlend2 = 1.0f;
                    m_rowBlend1 = nextBlend;
                    if (nextBlend >= 1.0f)
                    {
                        m_rowBlend1 = 1.0f;
                        m_furled = 0;
                        m_transitionBackward = 0;
                        m_transitionDirty = 1;
                    }
                }
            }
        }
    }
    if (m_noiseTimer == 0)
    {
        unsigned int currentLevel = m_level;
        m_noiseTimer = 29;
        if (currentLevel == 1)
        {
            SAIL_RENDER_VERTEX *render = m_render;
            dword noiseIndex = g_noiseIndex & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            int sample0 = g_noise[noiseIndex];
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[10].force = (float)sample0 * m_turbulence;
            render[12].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[14].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[22].force = (float)g_noise[noiseIndex] * m_turbulence;
            g_noiseIndex = noiseIndex + 1;
        }
        else if (currentLevel == 0)
        {
            dword noiseIndex = g_noiseIndex & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            int sample0 = g_noise[noiseIndex];
            SAIL_RENDER_VERTEX *render = m_render;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[5].force = (float)sample0 * m_turbulence;
            render[6].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[7].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[8].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[9].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[10].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[11].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[12].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[13].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[14].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[15].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[16].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[17].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[18].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[19].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[21].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[22].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[23].force = (float)g_noise[noiseIndex] * m_turbulence;
            g_noiseIndex = noiseIndex + 1;
        }
    }
    m_noiseTimer--;

    if (m_transitionForward || m_transitionBackward || m_transitionDirty)
    {
        m_transitionDirty = 0;
        if (m_level > 1)
        {
            float averageWeight = (m_rowBlend4 + m_rowBlend3 + m_rowBlend2 + m_rowBlend1) * 0.25f;
            float invBlend = 1.0f - averageWeight;
            m_verts[m_render[20].index].x = invBlend * m_render[0].baseX + averageWeight * m_render[20].baseX;
            m_verts[m_render[20].index].y = invBlend * m_render[0].baseY + averageWeight * m_render[20].baseY;
            m_verts[m_render[20].index].z = invBlend * m_render[0].baseZ + averageWeight * m_render[20].baseZ;
            m_verts[m_render[24].index].x = invBlend * m_render[4].baseX + averageWeight * m_render[24].baseX;
            m_verts[m_render[24].index].y = invBlend * m_render[4].baseY + averageWeight * m_render[24].baseY;
            m_verts[m_render[24].index].z = invBlend * m_render[4].baseZ + averageWeight * m_render[24].baseZ;
            return;
        }
        if (m_level == 1)
        {
            float topHalfWeight = (m_rowBlend2 + m_rowBlend1) * 0.5f;
            float bottomHalfWeight = (m_rowBlend4 + m_rowBlend3) * 0.5f;
            if (m_stepTimer > 100)
            {
                m_stepTimer = 0;
                UpdateVertexLeftEdgeScaled(10, topHalfWeight);
                UpdateVertexInteriorScaled(12, topHalfWeight);
                UpdateVertexInteriorScaled(14, topHalfWeight);
                UpdateVertexBottomEdgeScaled(22, bottomHalfWeight);
            }
            else
            {
                float offset = m_render[10].pos * m_normalOffset * topHalfWeight;
                SAIL_VERTEX *vertex = &m_verts[m_render[10].index];
                vertex->x = offset * m_normalX + m_render[10].baseX;
                vertex->y = offset * m_normalY + m_render[10].baseY;
                vertex->z = offset * m_normalZ + m_render[10].baseZ;
                offset = m_render[12].pos * m_normalOffset * topHalfWeight;
                vertex = &m_verts[m_render[12].index];
                vertex->x = offset * m_normalX + m_render[12].baseX;
                vertex->y = offset * m_normalY + m_render[12].baseY;
                vertex->z = offset * m_normalZ + m_render[12].baseZ;
                CommitVertex(14, topHalfWeight);
                CommitVertex(22, bottomHalfWeight);
            }
            CommitVertex(20, bottomHalfWeight);
            CommitVertex(24, bottomHalfWeight);
            MoveVertexToward(20, 10, bottomHalfWeight);
            MoveVertexToward(22, 12, bottomHalfWeight);
            MoveVertexToward(24, 14, bottomHalfWeight);
            MoveVertexToward(10, 0, topHalfWeight);
            MoveVertexToward(12, 2, topHalfWeight);
            MoveVertexToward(14, 4, topHalfWeight);
            AddVertexPosition(10, 0);
            AddVertexPosition(12, 2);
            AddVertexPosition(14, 4);
            AddVertexPosition(20, 10);
            AddVertexPosition(22, 12);
            AddVertexPosition(24, 14);
            return;
        }
        float row1Weight = m_rowBlend1;
        float row2Weight = (m_rowBlend2 + m_rowBlend1) * 0.5f;
        float row4Weight = m_rowBlend4 + m_rowBlend3;
        float row3Weight = (row4Weight + m_rowBlend2 + row1Weight) * 0.25f;
        row4Weight = row4Weight * 0.5f;
        if (m_stepTimer > 100)
        {
            m_stepTimer = 0;
            UpdateVertexLeftEdgeScaled(5, row1Weight);
            UpdateVertexInteriorScaled(6, m_rowBlend1);
            UpdateVertexInteriorScaled(7, m_rowBlend1);
            UpdateVertexInteriorScaled(8, m_rowBlend1);
            UpdateVertexRightEdgeScaled(9, m_rowBlend1);
            UpdateVertexLeftEdgeScaled(10, row2Weight);
            UpdateVertexInteriorScaled(11, row2Weight);
            UpdateVertexInteriorScaled(12, row2Weight);
            UpdateVertexInteriorScaled(13, row2Weight);
            UpdateVertexRightEdgeScaled(14, row2Weight);
            UpdateVertexLeftEdgeScaled(15, row3Weight);
            UpdateVertexInteriorScaled(16, row3Weight);
            UpdateVertexInteriorScaled(17, row3Weight);
            UpdateVertexInteriorScaled(18, row3Weight);
            UpdateVertexRightEdgeScaled(19, row3Weight);
            UpdateVertexBottomEdgeScaled(21, row4Weight);
            UpdateVertexBottomEdgeScaled(22, row4Weight);
            UpdateVertexBottomEdgeScaled(23, row4Weight);
        }
        else
        {
            CommitVertex(5, row1Weight);
            CommitVertex(6, m_rowBlend1);
            CommitVertex(7, m_rowBlend1);
            CommitVertex(8, m_rowBlend1);
            CommitVertex(9, m_rowBlend1);
            CommitVertex(10, row2Weight);
            CommitVertex(11, row2Weight);
            CommitVertex(12, row2Weight);
            CommitVertex(13, row2Weight);
            CommitVertex(14, row2Weight);
            CommitVertex(15, row3Weight);
            CommitVertex(16, row3Weight);
            CommitVertex(17, row3Weight);
            CommitVertex(18, row3Weight);
            CommitVertex(19, row3Weight);
            CommitVertex(21, row4Weight);
            CommitVertex(22, row4Weight);
            CommitVertex(23, row4Weight);
        }
        CommitVertex(20, row4Weight);
        CommitVertex(24, row4Weight);
        MoveVertexToward(20, 15, m_rowBlend4);
        MoveVertexToward(21, 16, m_rowBlend4);
        MoveVertexToward(22, 17, m_rowBlend4);
        MoveVertexToward(23, 18, m_rowBlend4);
        MoveVertexToward(24, 19, m_rowBlend4);
        MoveVertexToward(15, 10, m_rowBlend3);
        MoveVertexToward(16, 11, m_rowBlend3);
        MoveVertexToward(17, 12, m_rowBlend3);
        MoveVertexToward(18, 13, m_rowBlend3);
        MoveVertexToward(19, 14, m_rowBlend3);
        MoveVertexToward(10, 5, m_rowBlend2);
        MoveVertexToward(11, 6, m_rowBlend2);
        MoveVertexToward(12, 7, m_rowBlend2);
        MoveVertexToward(13, 8, m_rowBlend2);
        MoveVertexToward(14, 9, m_rowBlend2);
        MoveVertexToward(5, 0, m_rowBlend1);
        MoveVertexToward(6, 1, m_rowBlend1);
        MoveVertexToward(7, 2, m_rowBlend1);
        MoveVertexToward(8, 3, m_rowBlend1);
        MoveVertexToward(9, 4, m_rowBlend1);
        AddVertexPosition(5, 0);
        AddVertexPosition(6, 1);
        AddVertexPosition(7, 2);
        AddVertexPosition(8, 3);
        AddVertexPosition(9, 4);
        AddVertexPosition(10, 5);
        AddVertexPosition(11, 6);
        AddVertexPosition(12, 7);
        AddVertexPosition(13, 8);
        AddVertexPosition(14, 9);
        AddVertexPosition(15, 10);
        AddVertexPosition(16, 11);
        AddVertexPosition(17, 12);
        AddVertexPosition(18, 13);
        AddVertexPosition(19, 14);
        AddVertexPosition(20, 15);
        AddVertexPosition(21, 16);
        AddVertexPosition(22, 17);
        AddVertexPosition(23, 18);
        AddVertexPosition(24, 19);
        return;
    }

    if (m_stepTimer < 100)
        return;
    m_stepTimer = 0;
    if (m_level > 1)
        return;

    if (m_level == 1)
    {
        {
            float neighborAverage = (m_render[15].pos + m_render[11].pos + m_render[5].pos) * 0.25f;
            float newVelocity =
                ((neighborAverage - m_render[10].pos) * 0.7f + m_render[10].force + m_windForceBias) * 0.01f
                + m_render[10].vel;
            m_render[10].vel = newVelocity;
            newVelocity = (m_render[15].vel + m_render[11].vel + m_render[5].vel + newVelocity) * 0.25f;
            m_render[10].vel = newVelocity;
            m_render[10].pos = newVelocity + m_render[10].pos;
            m_render[10].vel *= 0.9f;
            if (m_render[10].vel > m_windMaxSpeed)
                m_render[10].vel = m_windMaxSpeed;
            if (neighborAverage - m_render[10].pos > 1.0f)
                m_render[10].pos = neighborAverage - 1.0f;
            if (neighborAverage - m_render[10].pos < -1.0f)
                m_render[10].pos = neighborAverage + 1.0f;
            if (m_render[10].pos < m_render[10].minPos)
                m_render[10].pos = m_render[10].minPos;
            float offset = m_render[10].pos;
            offset *= m_normalOffset;
            m_verts[m_render[10].index].x = offset * m_normalX + m_render[10].baseX;
            m_verts[m_render[10].index].y = offset * m_normalY + m_render[10].baseY;
            m_verts[m_render[10].index].z = offset * m_normalZ + m_render[10].baseZ;
        }
        {
            float neighborAverage = (m_render[17].pos + m_render[13].pos + m_render[11].pos + m_render[7].pos) * 0.25f;
            float newVelocity =
                ((neighborAverage - m_render[12].pos) * 0.7f + m_render[12].force + m_windForceBias) * 0.01f
                + m_render[12].vel;
            m_render[12].vel = newVelocity;
            m_render[12].pos = newVelocity + m_render[12].pos;
            m_render[12].vel *= 0.9f;
            if (m_render[12].vel > m_windMaxSpeed)
                m_render[12].vel = m_windMaxSpeed;
            if (neighborAverage - m_render[12].pos > 1.0f)
                m_render[12].pos = neighborAverage - 1.0f;
            if (neighborAverage - m_render[12].pos < -1.0f)
                m_render[12].pos = neighborAverage + 1.0f;
            if (m_render[12].pos < m_render[12].minPos)
                m_render[12].pos = m_render[12].minPos;
            float offset = m_render[12].pos * m_normalOffset;
            m_verts[m_render[12].index].x = offset * m_normalX + m_render[12].baseX;
            m_verts[m_render[12].index].y = offset * m_normalY + m_render[12].baseY;
            m_verts[m_render[12].index].z = offset * m_normalZ + m_render[12].baseZ;
        }
        {
            float neighborAverage = (m_render[19].pos + m_render[15].pos + m_render[13].pos + m_render[9].pos) * 0.25f;
            float newVelocity =
                ((neighborAverage - m_render[14].pos) * 0.7f + m_render[14].force + m_windForceBias) * 0.01f
                + m_render[14].vel;
            m_render[14].vel = newVelocity;
            m_render[14].pos = newVelocity + m_render[14].pos;
            m_render[14].vel *= 0.9f;
            if (m_render[14].vel > m_windMaxSpeed)
                m_render[14].vel = m_windMaxSpeed;
            if (neighborAverage - m_render[14].pos > 1.0f)
                m_render[14].pos = neighborAverage - 1.0f;
            if (neighborAverage - m_render[14].pos < -1.0f)
                m_render[14].pos = neighborAverage + 1.0f;
            if (m_render[14].pos < m_render[14].minPos)
                m_render[14].pos = m_render[14].minPos;
            float offset = m_normalOffset;
            offset *= m_render[14].pos;
            m_verts[m_render[14].index].x = offset * m_normalX + m_render[14].baseX;
            m_verts[m_render[14].index].y = offset * m_normalY + m_render[14].baseY;
            m_verts[m_render[14].index].z = offset * m_normalZ + m_render[14].baseZ;
        }
        {
            float neighborAverage = (m_render[23].pos + m_render[21].pos + m_render[17].pos) * 0.25f;
            float newVelocity =
                ((neighborAverage - m_render[22].pos) * 0.7f + m_render[22].force + m_windForceBias) * 0.01f
                + m_render[22].vel;
            m_render[22].vel = newVelocity;
            newVelocity = (m_render[23].vel + m_render[21].vel + m_render[17].vel + newVelocity) * 0.25f;
            m_render[22].vel = newVelocity;
            m_render[22].pos = newVelocity + m_render[22].pos;
            m_render[22].vel *= 0.9f;
            if (m_render[22].vel > m_windMaxSpeed)
                m_render[22].vel = m_windMaxSpeed;
            if (neighborAverage - m_render[22].pos > 1.0f)
                m_render[22].pos = neighborAverage - 1.0f;
            if (neighborAverage - m_render[22].pos < -1.0f)
                m_render[22].pos = neighborAverage + 1.0f;
            if (m_render[22].pos < m_render[22].minPos)
                m_render[22].pos = m_render[22].minPos;
            float offset = m_render[22].pos * m_normalOffset;
            m_verts[m_render[22].index].x = offset * m_normalX + m_render[22].baseX;
            m_verts[m_render[22].index].y = offset * m_normalY + m_render[22].baseY;
            m_verts[m_render[22].index].z = offset * m_normalZ + m_render[22].baseZ;
        }
        return;
    }

    {
        float neighborAverage = (m_render[10].pos + m_render[6].pos + m_render[0].pos) * 0.25f;
        float newVelocity = ((neighborAverage - m_render[5].pos) * 0.7f + m_render[5].force + m_windForceBias) * 0.01f
                            + m_render[5].vel;
        m_render[5].vel = newVelocity;
        newVelocity = (m_render[10].vel + m_render[6].vel + m_render[0].vel + newVelocity) * 0.25f;
        m_render[5].vel = newVelocity;
        m_render[5].pos = newVelocity + m_render[5].pos;
        m_render[5].vel *= 0.9f;
        if (m_render[5].vel > m_windMaxSpeed)
            m_render[5].vel = m_windMaxSpeed;
        if (neighborAverage - m_render[5].pos > 1.0f)
            m_render[5].pos = neighborAverage - 1.0f;
        if (neighborAverage - m_render[5].pos < -1.0f)
            m_render[5].pos = neighborAverage + 1.0f;
        if (m_render[5].pos < m_render[5].minPos)
            m_render[5].pos = m_render[5].minPos;
        float offset = m_normalOffset;
        offset *= m_render[5].pos;
        m_verts[m_render[5].index].x = offset * m_normalX + m_render[5].baseX;
        m_verts[m_render[5].index].y = offset * m_normalY + m_render[5].baseY;
        m_verts[m_render[5].index].z = offset * m_normalZ + m_render[5].baseZ;
    }
    {
        float neighborAverage = (m_render[11].pos + m_render[7].pos + m_render[5].pos + m_render[1].pos) * 0.25f;
        float newVelocity = ((neighborAverage - m_render[6].pos) * 0.7f + m_render[6].force + m_windForceBias) * 0.01f
                            + m_render[6].vel;
        m_render[6].vel = newVelocity;
        m_render[6].pos = newVelocity + m_render[6].pos;
        m_render[6].vel *= 0.9f;
        if (m_render[6].vel > m_windMaxSpeed)
            m_render[6].vel = m_windMaxSpeed;
        if (neighborAverage - m_render[6].pos > 1.0f)
            m_render[6].pos = neighborAverage - 1.0f;
        if (neighborAverage - m_render[6].pos < -1.0f)
            m_render[6].pos = neighborAverage + 1.0f;
        if (m_render[6].pos < m_render[6].minPos)
            m_render[6].pos = m_render[6].minPos;
        float offset = m_render[6].pos;
        offset *= m_normalOffset;
        m_verts[m_render[6].index].x = offset * m_normalX + m_render[6].baseX;
        m_verts[m_render[6].index].y = offset * m_normalY + m_render[6].baseY;
        m_verts[m_render[6].index].z = offset * m_normalZ + m_render[6].baseZ;
    }
    {
        float neighborAverage = (m_render[12].pos + m_render[8].pos + m_render[6].pos + m_render[2].pos) * 0.25f;
        float newVelocity = ((neighborAverage - m_render[7].pos) * 0.7f + m_render[7].force + m_windForceBias) * 0.01f
                            + m_render[7].vel;
        m_render[7].vel = newVelocity;
        m_render[7].pos = newVelocity + m_render[7].pos;
        m_render[7].vel *= 0.9f;
        if (m_render[7].vel > m_windMaxSpeed)
            m_render[7].vel = m_windMaxSpeed;
        if (neighborAverage - m_render[7].pos > 1.0f)
            m_render[7].pos = neighborAverage - 1.0f;
        if (neighborAverage - m_render[7].pos < -1.0f)
            m_render[7].pos = neighborAverage + 1.0f;
        if (m_render[7].pos < m_render[7].minPos)
            m_render[7].pos = m_render[7].minPos;
        float offset = m_render[7].pos;
        offset *= m_normalOffset;
        m_verts[m_render[7].index].x = offset * m_normalX + m_render[7].baseX;
        m_verts[m_render[7].index].y = offset * m_normalY + m_render[7].baseY;
        m_verts[m_render[7].index].z = offset * m_normalZ + m_render[7].baseZ;
    }
    {
        float neighborAverage = (m_render[13].pos + m_render[9].pos + m_render[7].pos + m_render[3].pos) * 0.25f;
        float newVelocity = ((neighborAverage - m_render[8].pos) * 0.7f + m_render[8].force + m_windForceBias) * 0.01f
                            + m_render[8].vel;
        m_render[8].vel = newVelocity;
        m_render[8].pos = newVelocity + m_render[8].pos;
        m_render[8].vel *= 0.9f;
        if (m_render[8].vel > m_windMaxSpeed)
            m_render[8].vel = m_windMaxSpeed;
        if (neighborAverage - m_render[8].pos > 1.0f)
            m_render[8].pos = neighborAverage - 1.0f;
        if (neighborAverage - m_render[8].pos < -1.0f)
            m_render[8].pos = neighborAverage + 1.0f;
        if (m_render[8].pos < m_render[8].minPos)
            m_render[8].pos = m_render[8].minPos;
        float offset = m_normalOffset;
        offset *= m_render[8].pos;
        m_verts[m_render[8].index].x = offset * m_normalX + m_render[8].baseX;
        m_verts[m_render[8].index].y = offset * m_normalY + m_render[8].baseY;
        m_verts[m_render[8].index].z = offset * m_normalZ + m_render[8].baseZ;
    }
    {
        float neighborAverage = (m_render[14].pos + m_render[8].pos + m_render[4].pos) * 0.25f;
        float newVelocity = ((neighborAverage - m_render[9].pos) * 0.7f + m_render[9].force + m_windForceBias) * 0.01f
                            + m_render[9].vel;
        m_render[9].vel = newVelocity;
        newVelocity = (m_render[14].vel + m_render[8].vel + m_render[4].vel + newVelocity) * 0.25f;
        m_render[9].vel = newVelocity;
        m_render[9].pos = newVelocity + m_render[9].pos;
        m_render[9].vel *= 0.9f;
        if (m_render[9].vel > m_windMaxSpeed)
            m_render[9].vel = m_windMaxSpeed;
        if (neighborAverage - m_render[9].pos > 1.0f)
            m_render[9].pos = neighborAverage - 1.0f;
        if (neighborAverage - m_render[9].pos < -1.0f)
            m_render[9].pos = neighborAverage + 1.0f;
        if (m_render[9].pos < m_render[9].minPos)
            m_render[9].pos = m_render[9].minPos;
        float offset = m_render[9].pos * m_normalOffset;
        m_verts[m_render[9].index].x = offset * m_normalX + m_render[9].baseX;
        m_verts[m_render[9].index].y = offset * m_normalY + m_render[9].baseY;
        m_verts[m_render[9].index].z = offset * m_normalZ + m_render[9].baseZ;
    }
    {
        float neighborAverage = (m_render[15].pos + m_render[11].pos + m_render[5].pos) * 0.25f;
        float newVelocity = ((neighborAverage - m_render[10].pos) * 0.7f + m_render[10].force + m_windForceBias) * 0.01f
                            + m_render[10].vel;
        m_render[10].vel = newVelocity;
        newVelocity = (m_render[15].vel + m_render[11].vel + m_render[5].vel + newVelocity) * 0.25f;
        m_render[10].vel = newVelocity;
        m_render[10].pos = newVelocity + m_render[10].pos;
        m_render[10].vel *= 0.9f;
        if (m_render[10].vel > m_windMaxSpeed)
            m_render[10].vel = m_windMaxSpeed;
        if (neighborAverage - m_render[10].pos > 1.0f)
            m_render[10].pos = neighborAverage - 1.0f;
        if (neighborAverage - m_render[10].pos < -1.0f)
            m_render[10].pos = neighborAverage + 1.0f;
        if (m_render[10].pos < m_render[10].minPos)
            m_render[10].pos = m_render[10].minPos;
        float offset = m_render[10].pos;
        offset *= m_normalOffset;
        m_verts[m_render[10].index].x = offset * m_normalX + m_render[10].baseX;
        m_verts[m_render[10].index].y = offset * m_normalY + m_render[10].baseY;
        m_verts[m_render[10].index].z = offset * m_normalZ + m_render[10].baseZ;
    }
    {
        float neighborAverage = (m_render[16].pos + m_render[12].pos + m_render[10].pos + m_render[6].pos) * 0.25f;
        float newVelocity = ((neighborAverage - m_render[11].pos) * 0.7f + m_render[11].force + m_windForceBias) * 0.01f
                            + m_render[11].vel;
        m_render[11].vel = newVelocity;
        m_render[11].pos = newVelocity + m_render[11].pos;
        m_render[11].vel *= 0.9f;
        if (m_render[11].vel > m_windMaxSpeed)
            m_render[11].vel = m_windMaxSpeed;
        if (neighborAverage - m_render[11].pos > 1.0f)
            m_render[11].pos = neighborAverage - 1.0f;
        if (neighborAverage - m_render[11].pos < -1.0f)
            m_render[11].pos = neighborAverage + 1.0f;
        if (m_render[11].pos < m_render[11].minPos)
            m_render[11].pos = m_render[11].minPos;
        float offset = m_render[11].pos;
        offset *= m_normalOffset;
        m_verts[m_render[11].index].x = offset * m_normalX + m_render[11].baseX;
        m_verts[m_render[11].index].y = offset * m_normalY + m_render[11].baseY;
        m_verts[m_render[11].index].z = offset * m_normalZ + m_render[11].baseZ;
    }
    UpdateVertexInterior(12);
    UpdateVertexInterior(13);
    UpdateVertexRightEdge(14);
    UpdateVertexLeftEdge(15);
    UpdateVertexInterior(16);
    UpdateVertexInterior(17);
    UpdateVertexInterior(18);
    UpdateVertexRightEdge(19);
    UpdateVertexBottomEdge(21);
    UpdateVertexBottomEdge(22);
    UpdateVertexBottomEdge(23);
}

void SAIL_MESH_LOD1_LOW::Advance(int delta)
{
    if (m_furled)
        return;
    m_stepTimer += delta;
    if (m_transitionForward)
    {
        float nextBlend = m_blendFactor - (float)delta * m_scale * 0.0002f;
        m_blendFactor = nextBlend;
        if (nextBlend <= 0.0f)
        {
            m_blendFactor = 0.0f;
            m_furled = 1;
            m_transitionForward = 0;
            UpdateLod();
            m_transitionDirty = 1;
        }
    }
    if (m_transitionBackward)
    {
        float nextBlend = (float)delta * m_scale * 0.0005f + m_blendFactor;
        m_blendFactor = nextBlend;
        if (nextBlend >= 1.0f)
        {
            m_blendFactor = 1.0f;
            m_furled = 0;
            m_transitionBackward = 0;
            m_transitionDirty = 1;
        }
    }
    if (m_noiseTimer == 0)
    {
        unsigned int currentLevel = m_level;
        m_noiseTimer = 22;
        if (currentLevel == 1)
        {
            dword noiseIndex = g_noiseIndex & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            float sample0 = (float)g_noise[noiseIndex];
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            float sample1 = (float)g_noise[noiseIndex];
            m_render[3].force = sample0 * m_turbulence;
            m_render[12].force = sample1 * m_turbulence;
            g_noiseIndex = noiseIndex + 1;
        }
        else if (currentLevel == 0)
        {
            dword noiseIndex = g_noiseIndex & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            int sample0 = g_noise[noiseIndex];
            SAIL_RENDER_VERTEX *render = m_render;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[1].force = (float)sample0 * m_turbulence;
            render[3].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[4].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[6].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[7].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[8].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[11].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[12].force = (float)g_noise[noiseIndex] * m_turbulence;
            noiseIndex = (noiseIndex + 1) & ((sizeof(g_noise) / sizeof(g_noise[0])) - 1);
            render[13].force = (float)g_noise[noiseIndex] * m_turbulence;
            g_noiseIndex = noiseIndex + 1;
        }
    }
    m_noiseTimer--;
    if ((m_transitionForward == 0) & (m_transitionBackward == 0) & (m_transitionDirty == 0))
    {
        if (m_stepTimer >= 100)
        {
            m_stepTimer = 0;
            if (m_level <= 1)
            {
                if (m_level == 1)
                {
                    {
                        float neighborAverage = (m_render[6].pos + m_render[4].pos + m_render[1].pos) * 0.25f;
                        float velocity =
                            ((neighborAverage - m_render[3].pos) * 0.6f + m_render[3].force + m_windForceBias) * 0.01f
                            + m_render[3].vel;
                        m_render[3].vel = velocity;
                        m_render[3].pos = velocity + m_render[3].pos;
                        m_render[3].pos = m_render[3].pos + m_render[3].vel;
                        m_render[3].vel = m_render[3].vel * 0.99f;
                        if (m_render[3].vel > m_windMaxSpeed)
                            m_render[3].vel = m_windMaxSpeed;
                        if (neighborAverage - m_render[3].pos > 1.0f)
                            m_render[3].pos = neighborAverage - 1.0f;
                        if (neighborAverage - m_render[3].pos < -1.0f)
                            m_render[3].pos = neighborAverage + 1.0f;
                        if (m_render[3].pos < m_render[3].minPos)
                            m_render[3].pos = m_render[3].minPos;
                        float offset = m_render[3].pos;
                        offset = offset * m_normalOffset;
                        m_verts[m_render[3].index].x = offset * m_normalX + m_render[3].baseX;
                        m_verts[m_render[3].index].y = offset * m_normalY + m_render[3].baseY;
                        m_verts[m_render[3].index].z = offset * m_normalZ + m_render[3].baseZ;
                    }
                    {
                        float neighborAverage = (m_render[13].pos + m_render[11].pos + m_render[8].pos) * 0.25f;
                        float newVelocity =
                            ((neighborAverage - m_render[12].pos) * 0.6f + m_render[12].force + m_windForceBias) * 0.01f
                            + m_render[12].vel;
                        m_render[12].vel = newVelocity;
                        newVelocity = (m_render[13].vel + m_render[11].vel + m_render[8].vel + newVelocity) * 0.25f;
                        m_render[12].vel = newVelocity;
                        m_render[12].pos = newVelocity + m_render[12].pos;
                        m_render[12].vel *= 0.99f;
                        if (m_render[12].vel > m_windMaxSpeed)
                            m_render[12].vel = m_windMaxSpeed;
                        if (neighborAverage - m_render[12].pos > 1.0f)
                            m_render[12].pos = neighborAverage - 1.0f;
                        if (neighborAverage - m_render[12].pos < -1.0f)
                            m_render[12].pos = neighborAverage + 1.0f;
                        if (m_render[12].pos < m_render[12].minPos)
                            m_render[12].pos = m_render[12].minPos;
                        float offset = m_normalOffset;
                        offset = offset * m_render[12].pos;
                        m_verts[m_render[12].index].x = offset * m_normalX + m_render[12].baseX;
                        m_verts[m_render[12].index].y = offset * m_normalY + m_render[12].baseY;
                        m_verts[m_render[12].index].z = offset * m_normalZ + m_render[12].baseZ;
                    }
                    return;
                }
                {
                    float neighborAverage = (m_render[3].pos + m_render[2].pos + m_render[0].pos) * 0.25f;
                    float velocity =
                        ((neighborAverage - m_render[1].pos) * 0.6f + m_render[1].force + m_windForceBias) * 0.01f
                        + m_render[1].vel;
                    m_render[1].vel = velocity;
                    m_render[1].pos = velocity + m_render[1].pos;
                    m_render[1].pos = m_render[1].pos + m_render[1].vel;
                    m_render[1].vel = m_render[1].vel * 0.99f;
                    if (m_render[1].vel > m_windMaxSpeed)
                        m_render[1].vel = m_windMaxSpeed;
                    if (neighborAverage - m_render[1].pos > 1.0f)
                        m_render[1].pos = neighborAverage - 1.0f;
                    if (neighborAverage - m_render[1].pos < -1.0f)
                        m_render[1].pos = neighborAverage + 1.0f;
                    if (m_render[1].pos < m_render[1].minPos)
                        m_render[1].pos = m_render[1].minPos;
                    float offset = m_normalOffset;
                    offset = offset * m_render[1].pos;
                    m_verts[m_render[1].index].x = offset * m_normalX + m_render[1].baseX;
                    m_verts[m_render[1].index].y = offset * m_normalY + m_render[1].baseY;
                    m_verts[m_render[1].index].z = offset * m_normalZ + m_render[1].baseZ;
                }
                {
                    float neighborAverage = (m_render[6].pos + m_render[4].pos + m_render[1].pos) * 0.25f;
                    float velocity =
                        ((neighborAverage - m_render[3].pos) * 0.6f + m_render[3].force + m_windForceBias) * 0.01f
                        + m_render[3].vel;
                    m_render[3].vel = velocity;
                    m_render[3].pos = velocity + m_render[3].pos;
                    m_render[3].pos = m_render[3].pos + m_render[3].vel;
                    m_render[3].vel = m_render[3].vel * 0.99f;
                    if (m_render[3].vel > m_windMaxSpeed)
                        m_render[3].vel = m_windMaxSpeed;
                    if (neighborAverage - m_render[3].pos > 1.0f)
                        m_render[3].pos = neighborAverage - 1.0f;
                    if (neighborAverage - m_render[3].pos < -1.0f)
                        m_render[3].pos = neighborAverage + 1.0f;
                    if (m_render[3].pos < m_render[3].minPos)
                        m_render[3].pos = m_render[3].minPos;
                    float offset = m_render[3].pos;
                    offset = offset * m_normalOffset;
                    m_verts[m_render[3].index].x = offset * m_normalX + m_render[3].baseX;
                    m_verts[m_render[3].index].y = offset * m_normalY + m_render[3].baseY;
                    m_verts[m_render[3].index].z = offset * m_normalZ + m_render[3].baseZ;
                }
                UpdateVertexFourNeighbors(4, 2, 7);
                UpdateVertexThreeNeighbors(6, 3, 10);
                UpdateVertexFourNeighbors(7, 4, 11);
                UpdateVertexFourNeighbors(8, 5, 12);
                UpdateVertexThreeNeighborsSmoothed(11, 7);
                UpdateVertexThreeNeighborsSmoothed(12, 8);
                UpdateVertexThreeNeighborsSmoothed(13, 9);
                return;
            }
        }
        return;
    }

    m_transitionDirty = 0;
    {
        float offset = m_render[10].pos * m_normalOffset;
        SAIL_VERTEX *vertex = &m_verts[m_render[10].index];
        vertex->x = offset * m_normalX + m_render[10].baseX;
        vertex->y = offset * m_normalY + m_render[10].baseY;
        vertex->z = offset * m_normalZ + m_render[10].baseZ;
    }
    if (m_level > 1)
    {
        BlendTarget(10);
    }
    if (m_level == 1)
    {
        if (m_stepTimer < 100)
        {
            m_stepTimer = 0;
            UpdateVertexThreeNeighbors(3, 1, 6);
            UpdateVertexThreeNeighborsSmoothed(12, 8);
        }
        else
        {
            CommitVertex(3);
            CommitVertex(12);
        }
        BlendTarget(3);
        BlendTarget(10);
        BlendTarget(12);
    }
    else
    {
        if (m_stepTimer < 100)
        {
            m_stepTimer = 0;
            UpdateVertexThreeNeighbors(1, 0, 3);
            UpdateVertexThreeNeighbors(3, 1, 6);
            UpdateVertexFourNeighbors(4, 2, 7);
            UpdateVertexThreeNeighbors(6, 3, 10);
            UpdateVertexFourNeighbors(7, 4, 11);
            UpdateVertexFourNeighbors(8, 5, 12);
            UpdateVertexThreeNeighborsSmoothed(11, 7);
            UpdateVertexThreeNeighborsSmoothed(12, 8);
            UpdateVertexThreeNeighborsSmoothed(13, 9);
        }
        else
        {
            CommitVertex(1);
            CommitVertex(3);
            CommitVertex(4);
            CommitVertex(6);
            CommitVertex(7);
            CommitVertex(8);
            CommitVertex(11);
            CommitVertex(12);
            CommitVertex(13);
        }
        BlendTarget(1);
        BlendTarget(3);
        BlendTarget(4);
        BlendTarget(6);
        BlendTarget(7);
        BlendTarget(8);
        BlendTarget(10);
        BlendTarget(11);
        BlendTarget(12);
        BlendTarget(13);
    }
}
