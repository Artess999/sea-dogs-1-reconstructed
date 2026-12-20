#include <windows.h>
#include <math.h>
#include <string.h>
#include "SAIL.h"

// Texture/group lookup tables in .rdata.
signed char g_map32[32] = { 0, 0, 0, 1, 2, 2, 2, 3, 0, 1, 1, 1, 2, 3, 3, 3,
                            4, 4, 4, 5, 6, 6, 6, 7, 4, 5, 5, 5, 6, 7, 7, 7 };
signed char g_group32[32] = { 0,  1,  2,  8,  3,  9,  10, 11, 4,  5,  6,  12, 7,  13, 14, 15,
                              16, 17, 18, 24, 19, 25, 26, 27, 20, 21, 22, 28, 23, 29, 30, 31 };
signed char g_group8Map[8] = { 0, 0, 0, 1, 0, 1, 1, 1 };
signed char g_group8[8] = { 0, 1, 2, 4, 3, 5, 6, 7 };
signed char g_map16[16] = { 0, 0, 0, 0, 1, 1, 1, 2, 3, 1, 2, 2, 2, 3, 3, 3 };
signed char g_group16[16] = { 0, 1, 2, 3, 4, 5, 6, 9, 10, 11, 12, 7, 8, 13, 14, 15 };

static __forceinline float NoiseSum4()
{
    dword idx = g_noiseIndex & 0x3FFF;
    float a = (float)g_noise[idx];
    idx = (idx + 1) & 0x3FFF;
    float b = (float)g_noise[idx];
    idx = (idx + 1) & 0x3FFF;
    float c = (float)g_noise[idx];
    idx = (idx + 1) & 0x3FFF;
    float d = (float)g_noise[idx];
    g_noiseIndex = idx + 1;
    return a + b + c + d;
}

static __forceinline void SetTri(SAIL_TRI & tri, dword a, dword b, dword c, dword color)
{
    tri.a = a;
    tri.b = b;
    tri.c = c;
    tri.color = color;
}

// ---------------------------------------------------------------------------
// SAIL_CLOTH
// ---------------------------------------------------------------------------

SAIL_CLOTH::SAIL_CLOTH(SAIL_DESC * desc, int a3, int a4)
{
    m_color1 = (dword)a3;
    m_color2 = (dword)a4;
    float vx = desc->m_a[0] - desc->m_b[0];
    float vy = desc->m_a[1] - desc->m_b[1];
    float vz = desc->m_a[2] - desc->m_b[2];
    float wx = desc->m_c[0] - desc->m_b[0];
    float wy = desc->m_c[1] - desc->m_b[1];
    float wz = desc->m_c[2] - desc->m_b[2];
    m_level = 0;
    m_render = 0;
    m_windB = 0.0f;
    m_windA = 0.0f;
    m_windScale = 0.0f;
    float nx = wz * vy - wy * vz;
    float ny = wx * vz - wz * vx;
    float nz = wy * vx - wx * vy;
    float inv = 1.0f / (float)sqrt(nx * nx + ny * ny + nz * nz);
    m_nx = nx * inv;
    m_ny = ny * inv;
    m_nz = nz * inv;
    m_offset = desc->m_scale * -0.3f;
    if (fabs(-0.5) >= 0.01)
    {
        m_windScale = 0.5f;
        float s = NoiseSum4();
        float v = ((s - 9.0f) * 0.1f + 1.0f) * 0.5f;
        if (v < 0.0f)
            v = 0.0f;
        m_windA = v * 10.0f;
        m_windB = v * 0.6f - 0.03f;
        float t = (1.0f - (0.9f - v) * 0.493827f) * 0.5f;
        m_turb = t;
        if (t < 0.0f)
            m_turb = 0.0f;
        Reset();
    }
    m_mask = 0;
    m_scale = 1.0f;
}

void SAIL_CLOTH::Reset()
{
}

void SAIL_CLOTH::ApplyColors(float * color, float * unused)
{
    (void)color;
    (void)unused;
}

void SAIL_CLOTH::SetFlagA(byte value)
{
    (void)value;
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
    float s = NoiseSum4();
    float v = ((s - 9.0f) * 0.1f + 1.0f) * m_windScale;
    if (v < 0.0f)
        v = 0.0f;
    m_windA = v * 10.0f;
    m_windB = v * 0.6f - 0.03f;
    m_turb = (1.0f - (0.9f - v) * (0.9f - m_windScale) * 1.234568f) * 0.5f;
    if (m_turb < 0.0f)
        m_turb = 0.0f;
    Reset();
}

void SAIL_CLOTH::UpdateWind(float unused1, float unused2)
{
    (void)unused1;
    (void)unused2;
    if (fabs(m_windScale - 0.9f) >= 0.01f)
    {
        m_windScale = 0.9f;
        float s = NoiseSum4();
        float v = ((s - 9.0f) * 0.1f + 1.0f) * 0.9f;
        if (v < 0.0f)
            v = 0.0f;
        m_windA = v * 10.0f;
        m_windB = v * 0.6f - 0.03f;
        float t = 0.5f;
        m_turb = t;
        if (t < 0.0f)
            m_turb = 0.0f;
        Reset();
    }
}

double SAIL_CLOTH::GetAngle()
{
    float l = sqrt(m_nx * m_nx + m_nz * m_nz);
    if (l == 0.0f)
        return 0.0f;
    double angle = acos(m_nz / l);
    return angle;
}

// ---------------------------------------------------------------------------
// SAIL_MESH (LOD0)
// ---------------------------------------------------------------------------

void SAIL_MESH::BuildVertex(unsigned int gx, unsigned int gy, int index, SAIL_DESC * desc)
{
    SAIL_VERTEX * v = &m_verts[index];
    v->u = (float)gx * 0.248249992f;
    v->v = (float)gy * 0.248249992f;
    float py = (float)gy * 0.25f;
    v->color = 0xFFFFFF;
    v->unk_24 = 0;
    float t1 = py - 0.5f;
    float fx = ((float)gx * 0.25f - 0.5f) * (1.0f - (0.25f - t1 * t1) * 0.4f) + 0.5f;
    float d1 = 0.25f - (fx - 0.5f) * (fx - 0.5f);
    float fy = (1.0f - d1 * 0.4f) * py;
    float a = 1.0f - fy;
    float b = 1.0f - fx;
    SAIL_RENDER_VERTEX * rv = &m_render[gx + gy * 5];
    v->x = (fy * desc->m_d[0] + a * desc->m_a[0]) * b + (fy * desc->m_c[0] + a * desc->m_b[0]) * fx;
    rv->baseX = v->x;
    v->y = (fy * desc->m_d[1] + a * desc->m_a[1]) * b + (fy * desc->m_c[1] + a * desc->m_b[1]) * fx;
    rv->baseY = v->y;
    v->z = (fy * desc->m_d[2] + a * desc->m_a[2]) * b + (fy * desc->m_c[2] + a * desc->m_b[2]) * fx;
    rv->baseZ = v->z;
    float shadeInput = d1 * 4.0f;
    float shade = (shadeInput * 0.8f + 0.2f) * (0.25f - (fy - 0.5f) * (fy - 0.5f)) * 4.0f * 3.0f;
    rv->minPos = shade;
    rv->pos = shade;
    rv->index = index;
    if (!g_scaleReady)
    {
        float c = (0.25f - (fy - 0.3f) * (fy - 0.3f)) * 4.0f * shadeInput * 0.15f + 0.85f;
        g_colorScale[index] = c;
        if (g_colorScale[index] > 1.0f)
            g_colorScale[index] = 1.0f;
        if (g_colorScale[index] < 0.0f)
            g_colorScale[index] = 0.0f;
    }
}

SAIL_MESH::SAIL_MESH(SAIL_DESC * desc, int a3, int a4) : SAIL_CLOTH(desc, a3, a4)
{
    m_render = (SAIL_RENDER_VERTEX *)(((dword)m_renderStorage + 0xF) & ~0xFu);
    memset(m_render, 0, sizeof(m_renderStorage));
    float az = desc->m_a[2] - desc->m_b[2];
    float ay = desc->m_a[1] - desc->m_b[1];
    float ax = desc->m_a[0] - desc->m_b[0];
    m_scaleA = 1.0f / (float)sqrt(az * az + ay * ay + ax * ax);
    m_verts = m_vertices;
    m_faces32 = m_faces32Data;
    m_faces8 = m_faces8Data;
    m_faces2 = m_faces2Data;
    az = desc->m_a[2] - desc->m_c[2];
    ay = desc->m_a[1] - desc->m_c[1];
    ax = desc->m_a[0] - desc->m_c[0];
    m_scaleB = 1.0f / (float)sqrt(az * az + ay * ay + ax * ax);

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

    dword c = m_color1;
    SetTri(m_faces32[0], 0, 9, 11, c);
    SetTri(m_faces32[1], 12, 11, 9, c);
    SetTri(m_faces32[2], 9, 4, 12, c);
    SetTri(m_faces32[3], 13, 12, 4, c);
    SetTri(m_faces32[4], 4, 10, 13, c);
    SetTri(m_faces32[5], 14, 13, 10, c);
    SetTri(m_faces32[6], 10, 1, 14, c);
    SetTri(m_faces32[7], 15, 14, 1, c);
    SetTri(m_faces32[8], 11, 12, 5, c);
    SetTri(m_faces32[9], 16, 5, 12, c);
    SetTri(m_faces32[10], 12, 13, 16, c);
    SetTri(m_faces32[11], 6, 16, 13, c);
    SetTri(m_faces32[12], 13, 14, 6, c);
    SetTri(m_faces32[13], 17, 6, 14, c);
    SetTri(m_faces32[14], 14, 15, 17, c);
    SetTri(m_faces32[15], 7, 17, 15, c);
    SetTri(m_faces32[16], 5, 16, 18, c);
    SetTri(m_faces32[17], 19, 18, 16, c);
    SetTri(m_faces32[18], 16, 6, 19, c);
    SetTri(m_faces32[19], 20, 19, 6, c);
    SetTri(m_faces32[20], 6, 17, 20, c);
    SetTri(m_faces32[21], 21, 20, 17, c);
    SetTri(m_faces32[22], 17, 7, 21, c);
    SetTri(m_faces32[23], 22, 21, 7, c);
    SetTri(m_faces32[24], 18, 19, 2, c);
    SetTri(m_faces32[25], 23, 2, 19, c);
    SetTri(m_faces32[26], 19, 20, 23, c);
    SetTri(m_faces32[27], 8, 23, 20, c);
    SetTri(m_faces32[28], 20, 21, 8, c);
    SetTri(m_faces32[29], 24, 8, 21, c);
    SetTri(m_faces32[30], 21, 22, 24, c);
    SetTri(m_faces32[31], 3, 24, 22, c);

    SetTri(m_faces8[0], 0, 4, 5, c);
    SetTri(m_faces8[1], 6, 5, 4, c);
    SetTri(m_faces8[2], 4, 1, 6, c);
    SetTri(m_faces8[3], 7, 6, 1, c);
    SetTri(m_faces8[4], 5, 6, 2, c);
    SetTri(m_faces8[5], 8, 2, 6, c);
    SetTri(m_faces8[6], 6, 7, 8, c);
    SetTri(m_faces8[7], 3, 8, 7, c);

    SetTri(m_faces2[0], 0, 1, 2, c);
    SetTri(m_faces2[1], 3, 2, 1, c);

    m_next.unk_00 = 0;
    m_next.verts = m_verts;
    m_next.unk_14 = 0;
    m_next.unk_18 = -1;
    if (m_level == 2)
    {
        m_next.faces = m_faces2;
        m_next.triCount = 2;
        m_next.vertCount = 4;
    }
    else if (m_level == 1)
    {
        m_next.faces = m_faces8;
        m_next.triCount = 8;
        m_next.vertCount = 9;
    }
    else
    {
        m_next.faces = m_faces32;
        m_next.triCount = 32;
        m_next.vertCount = 25;
    }
    m_active = m_next;
    m_mask = 0;
    m_flagA = 1;
    g_scaleReady = 1;
}

void SAIL_MESH::UpdateLod()
{
    if (m_level == 2)
    {
        m_next.faces = m_faces2;
        m_next.triCount = 2;
        m_next.vertCount = 4;
    }
    else if (m_level == 1)
    {
        m_next.faces = m_faces8;
        m_next.triCount = 8;
        m_next.vertCount = 9;
    }
    else
    {
        m_next.faces = m_faces32;
        m_next.triCount = 32;
        m_next.vertCount = 25;
    }
}

void SAIL_MESH::ApplyColors(float * color, float * unused)
{
    (void)unused;
    for (unsigned int i = 0; i < 25; ++i)
    {
        float s = g_colorScale[i];
        float r = s * color[0];
        float g = s * color[1];
        float b = s * color[2];
        dword c = ((dword)(int)(r * 255.0f) << 16) | ((dword)(int)(g * 255.0f) << 8) | (dword)(int)(b * 255.0f);
        m_verts[i].color = c;
    }
}

byte SAIL_MESH::GetFlagA()
{
    return m_flagA;
}

void SAIL_MESH::SetFlagA(byte value)
{
    m_flagA = value;
}

void SAIL_MESH::Block(unsigned int index)
{
    if (index > 0x1F)
        return;
    dword bit = 1 << index;
    if (m_mask & bit)
        return;
    m_mask |= bit;
    m_faces32[index].color = m_color2;
    UpdateNeighbors(index);
}

void SAIL_MESH::Release()
{
    if (!m_mask)
        return;
    dword bit = 1;
    if (!(m_mask & 1))
    {
        do
        {
            bit <<= 1;
        } while (!(m_mask & bit));
    }
    m_mask &= ~bit;
    int index = 0;
    while (!(bit & 1))
    {
        bit >>= 1;
        ++index;
    }
    m_faces32[index].color = m_color1;
    UpdateNeighbors(index);
}

void SAIL_MESH::ChangeColors(int a, int b)
{
    dword oldColor = m_color2;
    for (int i = 0; i < 32; ++i)
    {
        if (m_faces32[i].color == oldColor)
            m_faces32[i].color = (dword)a;
        else
            m_faces32[i].color = (dword)b;
    }
    for (int j = 0; j < 8; ++j)
    {
        if (m_faces8[j].color == oldColor)
            m_faces32[j].color = (dword)a;
        else
            m_faces8[j].color = (dword)b;
    }
    for (int k = 0; k < 2; ++k)
    {
        if (m_faces2[k].color == oldColor)
            m_faces32[k].color = (dword)a;
        else
            m_faces2[k].color = (dword)b;
    }
    m_color1 = (dword)b;
    m_color2 = (dword)a;
}

void SAIL_MESH::UpdateNeighbors(int index)
{
    int group = g_map32[index];
    dword c2 = m_color2;
    unsigned int count = 0;
    if (m_faces32[g_group32[group * 4 + 0]].color == c2)
        ++count;
    if (m_faces32[g_group32[group * 4 + 1]].color == c2)
        ++count;
    if (m_faces32[g_group32[group * 4 + 2]].color == c2)
        ++count;
    if (m_faces32[g_group32[group * 4 + 3]].color == c2)
        ++count;
    if (count >= 2)
        m_faces8[group].color = c2;
    else
        m_faces8[group].color = m_color1;
    int group2 = g_group8Map[group];
    count = 0;
    if (m_faces8[g_group8[group2 * 4 + 0]].color == c2)
        ++count;
    if (m_faces8[g_group8[group2 * 4 + 1]].color == c2)
        ++count;
    if (m_faces8[g_group8[group2 * 4 + 2]].color == c2)
        ++count;
    if (m_faces8[g_group8[group2 * 4 + 3]].color == c2)
        ++count;
    if (count >= 2)
        m_faces2[group2].color = c2;
    else
        m_faces2[group2].color = m_color1;
}

// ---------------------------------------------------------------------------
// SAIL_MESH_LOD0 helpers (LOD0 mesh methods)
// ---------------------------------------------------------------------------

void SAIL_MESH_LOD0::UpdateVertexA(int index)
{
    float avg =
        (m_render[index - 5].pos + m_render[index + 5].pos + m_render[index + 1].pos + m_render[index - 1].pos) * 0.25f;
    float v = ((avg - m_render[index].pos) * 0.7f + m_render[index].force + m_windB) * 0.01f + m_render[index].vel;
    m_render[index].vel = v;
    m_render[index].pos = v + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windA)
        m_render[index].vel = m_windA;
    if (avg - m_render[index].pos > 1.0f)
        m_render[index].pos = avg - 1.0f;
    if (avg - m_render[index].pos < -1.0f)
        m_render[index].pos = avg + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float d = m_offset * m_render[index].pos;
    m_verts[m_render[index].index].x = d * m_nx + m_render[index].baseX;
    m_verts[m_render[index].index].y = d * m_ny + m_render[index].baseY;
    m_verts[m_render[index].index].z = d * m_nz + m_render[index].baseZ;
}
void SAIL_MESH_LOD0::UpdateVertexB(int index)
{
    float avg = (m_render[index - 5].pos + m_render[index + 5].pos + m_render[index + 1].pos) * 0.25f;
    float v = ((avg - m_render[index].pos) * 0.7f + m_render[index].force + m_windB) * 0.01f + m_render[index].vel;
    m_render[index].vel = v;
    v = (m_render[index + 5].vel + m_render[index - 5].vel + m_render[index + 1].vel + v) * 0.25f;
    m_render[index].vel = v;
    m_render[index].pos = v + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windA)
        m_render[index].vel = m_windA;
    if (avg - m_render[index].pos > 1.0f)
        m_render[index].pos = avg - 1.0f;
    if (avg - m_render[index].pos < -1.0f)
        m_render[index].pos = avg + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float d = m_offset * m_render[index].pos;
    m_verts[m_render[index].index].x = d * m_nx + m_render[index].baseX;
    m_verts[m_render[index].index].y = d * m_ny + m_render[index].baseY;
    m_verts[m_render[index].index].z = d * m_nz + m_render[index].baseZ;
}
void SAIL_MESH_LOD0::UpdateVertexC(int index)
{
    float avg = (m_render[index - 5].pos + m_render[index + 5].pos + m_render[index - 1].pos) * 0.25f;
    float v = ((avg - m_render[index].pos) * 0.7f + m_render[index].force + m_windB) * 0.01f + m_render[index].vel;
    m_render[index].vel = v;
    v = (m_render[index + 5].vel + m_render[index - 5].vel + m_render[index - 1].vel + v) * 0.25f;
    m_render[index].vel = v;
    m_render[index].pos = v + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windA)
        m_render[index].vel = m_windA;
    if (avg - m_render[index].pos > 1.0f)
        m_render[index].pos = avg - 1.0f;
    if (avg - m_render[index].pos < -1.0f)
        m_render[index].pos = avg + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float d = m_offset * m_render[index].pos;
    m_verts[m_render[index].index].x = d * m_nx + m_render[index].baseX;
    m_verts[m_render[index].index].y = d * m_ny + m_render[index].baseY;
    m_verts[m_render[index].index].z = d * m_nz + m_render[index].baseZ;
}
void SAIL_MESH_LOD0::UpdateVertexD(int index)
{
    float avg = (m_render[index - 5].pos + m_render[index + 1].pos + m_render[index - 1].pos) * 0.25f;
    float v = ((avg - m_render[index].pos) * 0.7f + m_render[index].force + m_windB) * 0.01f + m_render[index].vel;
    m_render[index].vel = v;
    v = (m_render[index - 5].vel + m_render[index + 1].vel + m_render[index - 1].vel + v) * 0.25f;
    m_render[index].vel = v;
    m_render[index].pos = v + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windA)
        m_render[index].vel = m_windA;
    if (avg - m_render[index].pos > 1.0f)
        m_render[index].pos = avg - 1.0f;
    if (avg - m_render[index].pos < -1.0f)
        m_render[index].pos = avg + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float d = m_offset * m_render[index].pos;
    m_verts[m_render[index].index].x = d * m_nx + m_render[index].baseX;
    m_verts[m_render[index].index].y = d * m_ny + m_render[index].baseY;
    m_verts[m_render[index].index].z = d * m_nz + m_render[index].baseZ;
}
void SAIL_MESH_LOD0::UpdateVertexE(int index, float scale)
{
    float avg =
        (m_render[index - 5].pos + m_render[index + 5].pos + m_render[index + 1].pos + m_render[index - 1].pos) * 0.25f;
    float v = ((avg - m_render[index].pos) * 0.7f + m_render[index].force + m_windB) * 0.01f + m_render[index].vel;
    m_render[index].vel = v;
    v = (m_render[index + 5].vel + m_render[index - 5].vel + m_render[index + 1].vel + m_render[index - 1].vel) *
            0.001f +
        v;
    m_render[index].vel = v;
    m_render[index].pos = v + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windA)
        m_render[index].vel = m_windA;
    if (avg - m_render[index].pos > 1.0f)
        m_render[index].pos = avg - 1.0f;
    if (avg - m_render[index].pos < -1.0f)
        m_render[index].pos = avg + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float d = scale * m_offset * m_render[index].pos;
    m_verts[m_render[index].index].x = d * m_nx + m_render[index].baseX;
    m_verts[m_render[index].index].y = d * m_ny + m_render[index].baseY;
    m_verts[m_render[index].index].z = d * m_nz + m_render[index].baseZ;
}
void SAIL_MESH_LOD0::UpdateVertexF(int index, float scale)
{
    float avg = (m_render[index - 5].pos + m_render[index + 5].pos + m_render[index + 1].pos) * 0.25f;
    float v = ((avg - m_render[index].pos) * 0.7f + m_render[index].force + m_windB) * 0.01f + m_render[index].vel;
    m_render[index].vel = v;
    v = (m_render[index + 5].vel + m_render[index - 5].vel + m_render[index + 1].vel + v) * 0.25f;
    m_render[index].vel = v;
    m_render[index].pos = v + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windA)
        m_render[index].vel = m_windA;
    if (avg - m_render[index].pos > 1.0f)
        m_render[index].pos = avg - 1.0f;
    if (avg - m_render[index].pos < -1.0f)
        m_render[index].pos = avg + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float d = m_offset * m_render[index].pos * scale;
    m_verts[m_render[index].index].x = d * m_nx + m_render[index].baseX;
    m_verts[m_render[index].index].y = d * m_ny + m_render[index].baseY;
    m_verts[m_render[index].index].z = d * m_nz + m_render[index].baseZ;
}
void SAIL_MESH_LOD0::UpdateVertexG(int index, float scale)
{
    float avg = (m_render[index - 5].pos + m_render[index + 5].pos + m_render[index - 1].pos) * 0.25f;
    float v = ((avg - m_render[index].pos) * 0.7f + m_render[index].force + m_windB) * 0.01f + m_render[index].vel;
    m_render[index].vel = v;
    v = (m_render[index + 5].vel + m_render[index - 5].vel + m_render[index - 1].vel + v) * 0.25f;
    m_render[index].vel = v;
    m_render[index].pos = v + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windA)
        m_render[index].vel = m_windA;
    if (avg - m_render[index].pos > 1.0f)
        m_render[index].pos = avg - 1.0f;
    if (avg - m_render[index].pos < -1.0f)
        m_render[index].pos = avg + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float d = scale * m_offset * m_render[index].pos;
    m_verts[m_render[index].index].x = d * m_nx + m_render[index].baseX;
    m_verts[m_render[index].index].y = d * m_ny + m_render[index].baseY;
    m_verts[m_render[index].index].z = d * m_nz + m_render[index].baseZ;
}
void SAIL_MESH_LOD0::UpdateVertexH(int index, float scale)
{
    float avg = (m_render[index - 5].pos + m_render[index + 1].pos + m_render[index - 1].pos) * 0.25f;
    float v = ((avg - m_render[index].pos) * 0.7f + m_render[index].force + m_windB) * 0.01f + m_render[index].vel;
    m_render[index].vel = v;
    v = (m_render[index - 5].vel + m_render[index + 1].vel + m_render[index - 1].vel + v) * 0.25f;
    m_render[index].vel = v;
    m_render[index].pos = v + m_render[index].pos;
    m_render[index].vel = m_render[index].vel * 0.9f;
    if (m_render[index].vel > m_windA)
        m_render[index].vel = m_windA;
    if (avg - m_render[index].pos > 1.0f)
        m_render[index].pos = avg - 1.0f;
    if (avg - m_render[index].pos < -1.0f)
        m_render[index].pos = avg + 1.0f;
    if (m_render[index].pos < m_render[index].minPos)
        m_render[index].pos = m_render[index].minPos;
    float d = scale * m_offset * m_render[index].pos;
    m_verts[m_render[index].index].x = d * m_nx + m_render[index].baseX;
    m_verts[m_render[index].index].y = d * m_ny + m_render[index].baseY;
    m_verts[m_render[index].index].z = d * m_nz + m_render[index].baseZ;
}
void SAIL_MESH_LOD0::MoveVertexToward(int target, int source, float t)
{
    SAIL_VERTEX * vt = &m_verts[m_render[target].index];
    SAIL_VERTEX * vs = &m_verts[m_render[source].index];
    vt->x = (vt->x - vs->x) * t;
    vt->y = (vt->y - vs->y) * t;
    vt->z = (vt->z - vs->z) * t;
}

void SAIL_MESH_LOD0::AddVertexPosition(int target, int source)
{
    int ti = m_render[target].index;
    int si = m_render[source].index;
    m_verts[ti].x = m_verts[ti].x + m_verts[si].x;
    m_verts[ti].y = m_verts[ti].y + m_verts[si].y;
    m_verts[ti].z = m_verts[ti].z + m_verts[si].z;
}

void SAIL_MESH_LOD0::CommitVertex(int index, float scale)
{
    SAIL_RENDER_VERTEX * r = &m_render[index];
    float d = scale * m_offset * r->pos;
    SAIL_VERTEX * v = &m_verts[r->index];
    v->x = d * m_nx + r->baseX;
    v->y = d * m_ny + r->baseY;
    v->z = d * m_nz + r->baseZ;
}

void SAIL_MESH_LOD0::UpdateLod()
{
    m_0A58 = m_level;
    if (m_0A56)
        m_level = 2;
    SAIL_MESH::UpdateLod();
}

void SAIL_MESH_LOD0::TransitionForward()
{
    m_0A54 = 1;
    m_0A55 = 0;
    m_level = m_0A58;
    m_0A56 = 0;
}

void SAIL_MESH_LOD0::TransitionBackward()
{
    m_0A54 = 0;
    m_0A55 = 1;
    m_0A56 = 0;
    m_level = m_0A58;
    SAIL_MESH::UpdateLod();
}

byte SAIL_MESH_LOD0::GetFlagB()
{
    return m_0A56;
}

// ---------------------------------------------------------------------------
// SAIL_MESH_LOD0 constructor
// ---------------------------------------------------------------------------

SAIL_MESH_LOD0::SAIL_MESH_LOD0(SAIL_DESC * desc, int a3, int a4, char a5) : SAIL_MESH(desc, a3, a4)
{
    m_0A58 = m_level;
    m_0A5C = 0;
    m_0A60 = 100;
    m_0A57 = 1;
    m_0A56 = 0;
    m_0A55 = 0;
    m_0A54 = 0;
    m_0A50 = 1.0f;
    m_0A4C = 1.0f;
    m_0A48 = 1.0f;
    m_0A44 = 1.0f;
    Advance(1000);
    if (!a5)
    {
        m_level = m_0A58;
        m_0A50 = 0.05f;
        m_0A4C = 0.05f;
        m_0A48 = 0.05f;
        m_0A44 = 0.05f;
        m_0A54 = 0;
        m_0A55 = 1;
        m_0A56 = 0;
        SAIL_MESH::UpdateLod();
        Advance(100);
        m_0A54 = 1;
        m_0A55 = 0;
        m_level = m_0A58;
        m_0A56 = 0;
        Advance(1000);
    }
}

// ---------------------------------------------------------------------------
// SAIL_MESH_LOD1 (15 vertices, 16/4/1 triangles)
// ---------------------------------------------------------------------------

void SAIL_MESH_LOD1::BuildVertex(unsigned int gx, unsigned int gy, int renderIndex, int clothIndex, SAIL_DESC * desc)
{
    SAIL_VERTEX * v = &m_verts[clothIndex];
    v->u = (float)gx * 0.248249992f;
    v->v = (float)gy * 0.248249992f;
    float py = (float)gy * 0.25f;
    v->color = 0xFFFFFF;
    v->unk_24 = 0;
    float ratio = 1.0f;
    if (gy != 0)
        ratio = 1.0f - (float)gx / (float)gy;
    float a = (1.0f - (0.25f - (ratio - 0.5f) * (ratio - 0.5f)) * 0.15f) * py;
    float b = (1.0f - (0.25f - (a - 0.4f) * (a - 0.4f)) * 0.5f) * ratio;
    if (b > 1.0f)
        b = 1.0f;
    float c = 1.0f - a;
    float ax = c * desc->m_a[0];
    float bx = a * desc->m_b[0] + ax;
    float cx = desc->m_c[0];
    float ay = c * desc->m_a[1];
    float by = a * desc->m_b[1] + ay;
    float cy = desc->m_c[1];
    float az = c * desc->m_a[2];
    float bz = a * desc->m_b[2] + az;
    float cz = desc->m_c[2];
    float d = (0.25f - (b - 0.7f) * (b - 0.7f)) * 4.0f;
    if (d < 0.0f)
        d = 0.0f;
    if (d > 1.0f)
        d = 1.0f;
    SAIL_RENDER_VERTEX * rv = &m_render[renderIndex];
    float shade = (0.25f - (a - 0.5f) * (a - 0.5f)) * 4.0f * d * 2.15f;
    rv->minPos = shade;
    rv->pos = shade;
    v->x = ((a * cx + ax) - bx) * b + bx;
    rv->baseX = v->x;
    v->y = ((a * cy + ay) - by) * b + by;
    rv->baseY = v->y;
    v->z = ((a * cz + az) - bz) * b + bz;
    rv->baseZ = v->z;
    rv->index = clothIndex;
    if (!g_scaleReadyLod1)
    {
        float s = (0.25f - (a - 0.3f) * (a - 0.3f)) * 4.0f * 0.1f + 0.9f;
        g_colorScaleLod1[clothIndex] = s;
        if (g_colorScaleLod1[clothIndex] > 1.0f)
            g_colorScaleLod1[clothIndex] = 1.0f;
        if (g_colorScaleLod1[clothIndex] < 0.0f)
            g_colorScaleLod1[clothIndex] = 0.0f;
    }
}

void SAIL_MESH_LOD1::CalcTargetPos(unsigned int gx, unsigned int gy, int index, SAIL_DESC * desc)
{
    float f1 = (float)gy * 0.25f;
    float ratio = 1.0f;
    if (gy != 0)
        ratio = 1.0f - (float)gx / (float)gy;
    float f2 = 1.0f - f1;
    float ax = f2 * desc->m_a[0];
    float bx = f1 * desc->m_b[0] + ax;
    float ay = f2 * desc->m_a[1];
    float by = f1 * desc->m_b[1] + ay;
    float az = f2 * desc->m_a[2];
    float bz = f1 * desc->m_b[2] + az;
    m_target[index][0] = ((f1 * desc->m_d[0] + ax) - bx) * ratio + bx;
    m_target[index][1] = ((f1 * desc->m_d[1] + ay) - by) * ratio + by;
    m_target[index][2] = ((f1 * desc->m_d[2] + az) - bz) * ratio + bz;
}

SAIL_MESH_LOD1::SAIL_MESH_LOD1(SAIL_DESC * desc, int a3, int a4) : SAIL_CLOTH(desc, a3, a4)
{
    m_render = (SAIL_RENDER_VERTEX *)(((dword)m_renderStorage + 0xF) & ~0xFu);
    memset(m_render, 0, sizeof(m_renderStorage));
    m_nx = -m_nx;
    m_ny = -m_ny;
    m_nz = -m_nz;
    float cz = desc->m_c[2] - desc->m_b[2];
    float cy = desc->m_c[1] - desc->m_b[1];
    float cx = desc->m_c[0] - desc->m_b[0];
    float az = desc->m_a[2] - desc->m_b[2];
    float ay = desc->m_a[1] - desc->m_b[1];
    float ax = desc->m_a[0] - desc->m_b[0];
    m_verts = m_vertices;
    m_faces32 = m_faces16Data;
    m_faces8 = m_faces4Data;
    m_faces2 = m_faces1Data;
    m_61C = 1.0f / (float)sqrt(cz * cz + cy * cy + cx * cx);
    m_620 = 1.0f / (float)sqrt(az * az + ay * ay + ax * ax);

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

    dword c = m_color1;
    SetTri(m_faces32[0], 6, 7, 0, c);
    SetTri(m_faces32[1], 6, 7, 3, c);
    SetTri(m_faces32[2], 8, 3, 7, c);
    SetTri(m_faces32[3], 8, 4, 7, c);
    SetTri(m_faces32[4], 3, 8, 9, c);
    SetTri(m_faces32[5], 10, 9, 8, c);
    SetTri(m_faces32[6], 8, 4, 10, c);
    SetTri(m_faces32[7], 11, 10, 4, c);
    SetTri(m_faces32[8], 11, 12, 4, c);
    SetTri(m_faces32[9], 9, 10, 1, c);
    SetTri(m_faces32[10], 13, 1, 10, c);
    SetTri(m_faces32[11], 10, 11, 13, c);
    SetTri(m_faces32[12], 5, 13, 11, c);
    SetTri(m_faces32[13], 11, 12, 5, c);
    SetTri(m_faces32[14], 14, 5, 12, c);
    SetTri(m_faces32[15], 14, 2, 12, c);

    SetTri(m_faces8[0], 3, 4, 0, c);
    SetTri(m_faces8[1], 3, 4, 1, c);
    SetTri(m_faces8[2], 5, 1, 4, c);
    SetTri(m_faces8[3], 5, 2, 4, c);

    SetTri(m_faces2[0], 1, 2, 0, c);

    m_next.unk_00 = 0;
    m_next.verts = m_verts;
    m_next.unk_14 = 0;
    m_next.unk_18 = -1;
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
        m_next.triCount = 16;
        m_next.vertCount = 15;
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
        m_next.triCount = 16;
        m_next.vertCount = 15;
    }
}

void SAIL_MESH_LOD1::ApplyColors(float * color, float * unused)
{
    (void)unused;
    for (unsigned int i = 0; i < 15; ++i)
    {
        float s = g_colorScaleLod1[i];
        float r = s * color[0];
        float g = s * color[1];
        float b = s * color[2];
        dword c = ((dword)(int)(r * 255.0f) << 16) | ((dword)(int)(g * 255.0f) << 8) | (dword)(int)(b * 255.0f);
        m_verts[i].color = c;
    }
}

byte SAIL_MESH_LOD1::GetFlagA()
{
    return 0;
}

void SAIL_MESH_LOD1::Block(unsigned int index)
{
    if (index > 0x0F)
        return;
    dword mask = 3 << (2 * index);
    if (m_mask & mask)
        return;
    m_mask |= mask;
    m_faces32[index].color = m_color2;
    UpdateNeighbors(index);
}

void SAIL_MESH_LOD1::Release()
{
    if (!m_mask)
        return;
    dword bit = 3;
    if (!(m_mask & 3))
    {
        do
        {
            bit <<= 2;
        } while (!(m_mask & bit));
    }
    m_mask &= ~bit;
    int index = 0;
    while (!(bit & 1))
    {
        bit >>= 1;
        ++index;
    }
    index >>= 1;
    m_faces32[index].color = m_color1;
    UpdateNeighbors(index);
}

void SAIL_MESH_LOD1::ChangeColors(int a, int b)
{
    dword oldColor = m_color2;
    SAIL_TRI * f32 = m_faces32;
    for (int n1 = 16; n1 != 0; --n1, ++f32)
    {
        if (f32->color == oldColor)
            f32->color = (dword)a;
        else
            f32->color = (dword)b;
    }
    SAIL_TRI * f8 = m_faces8;
    SAIL_TRI * f32b = m_faces32;
    for (int n2 = 4; n2 != 0; --n2, ++f8, ++f32b)
    {
        if (f8->color == oldColor)
            f32b->color = (dword)a;
        else
            f8->color = (dword)b;
    }
    if (m_faces2[0].color == oldColor)
        m_faces32[0].color = (dword)a;
    else
        m_faces2[0].color = (dword)b;
    m_color1 = (dword)b;
    m_color2 = (dword)a;
}

void SAIL_MESH_LOD1::UpdateNeighbors(int index)
{
    int group = g_map16[index];
    dword c2 = m_color2;
    unsigned int count = 0;
    if (m_faces32[g_group16[group * 4 + 0]].color == c2)
        ++count;
    if (m_faces32[g_group16[group * 4 + 1]].color == c2)
        ++count;
    if (m_faces32[g_group16[group * 4 + 2]].color == c2)
        ++count;
    if (m_faces32[g_group16[group * 4 + 3]].color == c2)
        ++count;
    if (count >= 2)
        m_faces8[group].color = c2;
    else
        m_faces8[group].color = m_color1;
    count = 0;
    if (m_faces8[0].color == c2)
        ++count;
    if (m_faces8[1].color == c2)
        ++count;
    if (m_faces8[2].color == c2)
        ++count;
    if (m_faces8[3].color == c2)
        ++count;
    if (count >= 2)
        m_faces2[0].color = c2;
    else
        m_faces2[0].color = m_color1;
}

// ---------------------------------------------------------------------------
// SAIL_MESH_LOD1_LOW helpers
// ---------------------------------------------------------------------------

void SAIL_MESH_LOD1_LOW::UpdateA(int i, int a, int b)
{
    float avg = (m_render[i + 1].pos + m_render[a].pos + m_render[b].pos + m_render[i - 1].pos) * 0.25f;
    float v = ((avg - m_render[i].pos) * 0.6f + m_render[i].force + m_windB) * 0.01f + m_render[i].vel;
    m_render[i].vel = v;
    m_render[i].pos = v + m_render[i].pos;
    m_render[i].vel = m_render[i].vel * 0.99f;
    if (m_render[i].vel > m_windA)
        m_render[i].vel = m_windA;
    if (avg - m_render[i].pos > 1.0f)
        m_render[i].pos = avg - 1.0f;
    if (avg - m_render[i].pos < -1.0f)
        m_render[i].pos = avg + 1.0f;
    if (m_render[i].pos < m_render[i].minPos)
        m_render[i].pos = m_render[i].minPos;
    float d = m_offset * m_render[i].pos;
    m_verts[m_render[i].index].x = d * m_nx + m_render[i].baseX;
    m_verts[m_render[i].index].y = d * m_ny + m_render[i].baseY;
    m_verts[m_render[i].index].z = d * m_nz + m_render[i].baseZ;
}

void SAIL_MESH_LOD1_LOW::UpdateB(int i, int a, int b)
{
    float avg = (m_render[i + 1].pos + m_render[a].pos + m_render[b].pos) * 0.25f;
    float v = ((avg - m_render[i].pos) * 0.6f + m_render[i].force + m_windB) * 0.01f + m_render[i].vel;
    m_render[i].vel = v;
    m_render[i].pos = v + m_render[i].pos;
    m_render[i].pos = m_render[i].pos + m_render[i].vel;
    m_render[i].vel = m_render[i].vel * 0.99f;
    if (m_render[i].vel > m_windA)
        m_render[i].vel = m_windA;
    if (avg - m_render[i].pos > 1.0f)
        m_render[i].pos = avg - 1.0f;
    if (avg - m_render[i].pos < -1.0f)
        m_render[i].pos = avg + 1.0f;
    if (m_render[i].pos < m_render[i].minPos)
        m_render[i].pos = m_render[i].minPos;
    float d = m_offset * m_render[i].pos;
    m_verts[m_render[i].index].x = d * m_nx + m_render[i].baseX;
    m_verts[m_render[i].index].y = d * m_ny + m_render[i].baseY;
    m_verts[m_render[i].index].z = d * m_nz + m_render[i].baseZ;
}

void SAIL_MESH_LOD1_LOW::UpdateC(int i, int a)
{
    float avg = (m_render[i + 1].pos + m_render[i - 1].pos + m_render[a].pos) * 0.25f;
    float v = ((avg - m_render[i].pos) * 0.6f + m_render[i].force + m_windB) * 0.01f + m_render[i].vel;
    m_render[i].vel = v;
    v = (m_render[a].vel + m_render[i + 1].vel + m_render[i - 1].vel + v) * 0.25f;
    m_render[i].vel = v;
    m_render[i].pos = v + m_render[i].pos;
    m_render[i].vel = m_render[i].vel * 0.99f;
    if (m_render[i].vel > m_windA)
        m_render[i].vel = m_windA;
    if (avg - m_render[i].pos > 1.0f)
        m_render[i].pos = avg - 1.0f;
    if (avg - m_render[i].pos < -1.0f)
        m_render[i].pos = avg + 1.0f;
    if (m_render[i].pos < m_render[i].minPos)
        m_render[i].pos = m_render[i].minPos;
    float d = m_offset * m_render[i].pos;
    m_verts[m_render[i].index].x = d * m_nx + m_render[i].baseX;
    m_verts[m_render[i].index].y = d * m_ny + m_render[i].baseY;
    m_verts[m_render[i].index].z = d * m_nz + m_render[i].baseZ;
}

void SAIL_MESH_LOD1_LOW::BlendTarget(int index)
{
    float f = 1.0f - m_6D8;
    int k = m_render[index].index;
    m_verts[k].x = m_verts[k].x * m_6D8 + f * m_target[k][0];
    m_verts[k].y = m_verts[k].y * m_6D8 + f * m_target[k][1];
    m_verts[k].z = m_verts[k].z * m_6D8 + f * m_target[k][2];
}

void SAIL_MESH_LOD1_LOW::CommitVertex(int index)
{
    SAIL_RENDER_VERTEX * r = &m_render[index];
    float d = m_offset * r->pos;
    SAIL_VERTEX * v = &m_verts[r->index];
    v->x = d * m_nx + r->baseX;
    v->y = d * m_ny + r->baseY;
    v->z = d * m_nz + r->baseZ;
}

SAIL_MESH_LOD1_LOW::SAIL_MESH_LOD1_LOW(SAIL_DESC * desc, int a3, int a4, char a5) : SAIL_MESH_LOD1(desc, a3, a4)
{
    m_6E0 = m_level;
    m_6E4 = 0;
    m_6DF = 1;
    m_6DE = 0;
    m_6DD = 0;
    if (a5)
    {
        m_6D8 = 1.0f;
        m_6DC = 0;
        return;
    }
    m_6D8 = 0.0f;
    m_6DC = 0;
    m_6DD = 1;
    m_6DE = 0;
    SAIL_MESH_LOD1::UpdateLod();
    Advance(100);
    m_level = m_6E0;
    m_6DC = 1;
    m_6DD = 0;
    m_6DE = 0;
    Advance(1000);
}

void SAIL_MESH_LOD1_LOW::UpdateLod()
{
    m_6E0 = m_level;
    if (m_6DE)
        m_level = 2;
    SAIL_MESH_LOD1::UpdateLod();
}

void SAIL_MESH_LOD1_LOW::TransitionForward()
{
    m_6DC = 1;
    m_6DD = 0;
    m_level = m_6E0;
    m_6DE = 0;
}

void SAIL_MESH_LOD1_LOW::TransitionBackward()
{
    m_6DD = 1;
    m_6DC = 0;
    m_6DE = 0;
    m_level = m_6E0;
    SAIL_MESH_LOD1::UpdateLod();
}

byte SAIL_MESH_LOD1_LOW::GetFlagB()
{
    return m_6DE;
}

// ---------------------------------------------------------------------------
// SAIL_MESH_LOD0::Advance (0x10003EB0)
// ---------------------------------------------------------------------------

void SAIL_MESH_LOD0::Advance(int delta)
{
    if (m_0A56)
        return;
    m_0A60 += delta;
    if (m_0A54)
    {
        float step = (float)delta * m_scale * 0.0004f;
        float v = m_0A44 - step;
        m_0A44 = v;
        if (v <= 0.05f)
        {
            v = m_0A48 - step;
            m_0A44 = 0.05f;
            m_0A48 = v;
            if (v <= 0.05f)
            {
                v = m_0A4C - step;
                m_0A48 = 0.05f;
                m_0A4C = v;
                if (v <= 0.05f)
                {
                    v = m_0A50 - step;
                    m_0A4C = 0.05f;
                    m_0A50 = v;
                    if (v <= 0.05f)
                    {
                        m_0A50 = 0.05f;
                        m_0A56 = 1;
                        m_0A54 = 0;
                        UpdateLod();
                        m_0A57 = 1;
                    }
                }
            }
        }
    }
    if (m_0A55)
    {
        float step = (float)delta * m_scale * 0.001f;
        float v = m_0A50 + step;
        m_0A50 = v;
        if (v >= 1.0f)
        {
            v = step + m_0A4C;
            m_0A50 = 1.0f;
            m_0A4C = v;
            if (v >= 1.0f)
            {
                v = step + m_0A48;
                m_0A4C = 1.0f;
                m_0A48 = v;
                if (v >= 1.0f)
                {
                    v = step + m_0A44;
                    m_0A48 = 1.0f;
                    m_0A44 = v;
                    if (v >= 1.0f)
                    {
                        m_0A44 = 1.0f;
                        m_0A56 = 0;
                        m_0A55 = 0;
                        m_0A57 = 1;
                    }
                }
            }
        }
    }
    if (m_0A5C == 0)
    {
        int level = m_level;
        m_0A5C = 29;
        if (level == 1)
        {
            dword idx = g_noiseIndex & 0x3FFF;
            m_render[10].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[12].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[14].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[22].force = (float)(signed char)g_noise[idx] * m_turb;
            g_noiseIndex = idx + 1;
        }
        else if (level == 0)
        {
            dword idx = g_noiseIndex & 0x3FFF;
            m_render[5].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[6].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[7].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[8].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[9].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[10].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[11].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[12].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[13].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[14].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[15].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[16].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[17].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[18].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[19].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[21].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[22].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[23].force = (float)(signed char)g_noise[idx] * m_turb;
            g_noiseIndex = idx + 1;
        }
    }
    m_0A5C--;

    if (m_0A54 || m_0A55 || m_0A57)
    {
        m_0A57 = 0;
        if (m_level > 1)
        {
            float avg = (m_0A50 + m_0A4C + m_0A48 + m_0A44) * 0.25f;
            float f = 1.0f - avg;
            int i20 = m_render[20].index;
            m_verts[i20].x = f * m_render[0].baseX + avg * m_render[20].baseX;
            m_verts[i20].y = f * m_render[0].baseY + avg * m_render[20].baseY;
            m_verts[i20].z = f * m_render[0].baseZ + avg * m_render[20].baseZ;
            int i24 = m_render[24].index;
            m_verts[i24].x = f * m_render[4].baseX + avg * m_render[24].baseX;
            m_verts[i24].y = f * m_render[4].baseY + avg * m_render[24].baseY;
            m_verts[i24].z = f * m_render[4].baseZ + avg * m_render[24].baseZ;
            return;
        }
        if (m_level == 1)
        {
            float f6 = (m_0A48 + m_0A44) * 0.5f;
            float f8 = (m_0A50 + m_0A4C) * 0.5f;
            if (m_0A60 < 0x65)
            {
                float d = m_render[10].pos * m_offset * f6;
                SAIL_VERTEX * vt = &m_verts[m_render[10].index];
                vt->x = d * m_nx + m_render[10].baseX;
                vt->y = d * m_ny + m_render[10].baseY;
                vt->z = d * m_nz + m_render[10].baseZ;
                d = m_render[12].pos * m_offset * f6;
                vt = &m_verts[m_render[12].index];
                vt->x = d * m_nx + m_render[12].baseX;
                vt->y = d * m_ny + m_render[12].baseY;
                vt->z = d * m_nz + m_render[12].baseZ;
                CommitVertex(14, f6);
                CommitVertex(22, f8);
            }
            else
            {
                m_0A60 = 0;
                UpdateVertexF(10, f6);
                UpdateVertexE(12, f6);
                UpdateVertexE(14, f6);
                UpdateVertexH(22, f8);
            }
            CommitVertex(20, f8);
            CommitVertex(24, f8);
            MoveVertexToward(20, 10, f8);
            MoveVertexToward(22, 12, f8);
            MoveVertexToward(24, 14, f8);
            MoveVertexToward(10, 0, f6);
            MoveVertexToward(12, 2, f6);
            MoveVertexToward(14, 4, f6);
            AddVertexPosition(10, 0);
            AddVertexPosition(12, 2);
            AddVertexPosition(14, 4);
            AddVertexPosition(20, 10);
            AddVertexPosition(22, 12);
            AddVertexPosition(24, 14);
            return;
        }
        float f6 = m_0A44;
        float f8 = (m_0A48 + m_0A44) * 0.5f;
        float f7 = m_0A50 + m_0A4C;
        float f9 = (f7 + m_0A48 + f6) * 0.25f;
        f7 = f7 * 0.5f;
        if (m_0A60 < 0x65)
        {
            CommitVertex(5, f6);
            CommitVertex(6, m_0A44);
            CommitVertex(7, m_0A44);
            CommitVertex(8, m_0A44);
            CommitVertex(9, m_0A44);
            CommitVertex(10, f8);
            CommitVertex(11, f8);
            CommitVertex(12, f8);
            CommitVertex(13, f8);
            CommitVertex(14, f8);
            CommitVertex(15, f9);
            CommitVertex(16, f9);
            CommitVertex(17, f9);
            CommitVertex(18, f9);
            CommitVertex(19, f9);
            CommitVertex(21, f7);
            CommitVertex(22, f7);
            CommitVertex(23, f7);
        }
        else
        {
            m_0A60 = 0;
            UpdateVertexF(5, f6);
            UpdateVertexE(6, m_0A44);
            UpdateVertexE(7, m_0A44);
            UpdateVertexE(8, m_0A44);
            UpdateVertexG(9, m_0A44);
            UpdateVertexF(10, f8);
            UpdateVertexE(11, f8);
            UpdateVertexE(12, f8);
            UpdateVertexE(13, f8);
            UpdateVertexG(14, f8);
            UpdateVertexF(15, f9);
            UpdateVertexE(16, f9);
            UpdateVertexE(17, f9);
            UpdateVertexE(18, f9);
            UpdateVertexG(19, f9);
            UpdateVertexH(21, f7);
            UpdateVertexH(22, f7);
            UpdateVertexH(23, f7);
        }
        CommitVertex(20, f7);
        CommitVertex(24, f7);
        MoveVertexToward(20, 15, m_0A50);
        MoveVertexToward(21, 16, m_0A50);
        MoveVertexToward(22, 17, m_0A50);
        MoveVertexToward(23, 18, m_0A50);
        MoveVertexToward(24, 19, m_0A50);
        MoveVertexToward(15, 10, m_0A4C);
        MoveVertexToward(16, 11, m_0A4C);
        MoveVertexToward(17, 12, m_0A4C);
        MoveVertexToward(18, 13, m_0A4C);
        MoveVertexToward(19, 14, m_0A4C);
        MoveVertexToward(10, 5, m_0A48);
        MoveVertexToward(11, 6, m_0A48);
        MoveVertexToward(12, 7, m_0A48);
        MoveVertexToward(13, 8, m_0A48);
        MoveVertexToward(14, 9, m_0A48);
        MoveVertexToward(5, 0, m_0A44);
        MoveVertexToward(6, 1, m_0A44);
        MoveVertexToward(7, 2, m_0A44);
        MoveVertexToward(8, 3, m_0A44);
        MoveVertexToward(9, 4, m_0A44);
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

    if (m_0A60 < 100)
        return;
    m_0A60 = 0;
    if (m_level >= 2)
        return;

    SAIL_RENDER_VERTEX * r = m_render;
    if (m_level == 1)
    {
        {
            float avg = (r[15].pos + r[11].pos + r[5].pos) * 0.25f;
            float v = ((avg - r[10].pos) * 0.7f + r[10].force + m_windB) * 0.01f + r[10].vel;
            r[10].vel = v;
            v = (r[15].vel + r[11].vel + r[5].vel + v) * 0.25f;
            r[10].vel = v;
            r[10].pos = v + r[10].pos;
            r[10].vel *= 0.9f;
            if (r[10].vel > m_windA)
                r[10].vel = m_windA;
            if (avg - r[10].pos > 1.0f)
                r[10].pos = avg - 1.0f;
            if (avg - r[10].pos < -1.0f)
                r[10].pos = avg + 1.0f;
            if (r[10].pos < r[10].minPos)
                r[10].pos = r[10].minPos;
            float d = m_offset * r[10].pos;
            SAIL_VERTEX * vt = &m_verts[r[10].index];
            vt->x = d * m_nx + r[10].baseX;
            vt->y = d * m_ny + r[10].baseY;
            vt->z = d * m_nz + r[10].baseZ;
        }
        {
            float avg = (r[17].pos + r[13].pos + r[11].pos) * 0.25f;
            float v = ((avg - r[12].pos) * 0.7f + r[12].force + m_windB) * 0.01f + r[12].vel;
            r[12].vel = v;
            v = (r[17].vel + r[13].vel + r[11].vel + v) * 0.25f;
            r[12].vel = v;
            r[12].pos = v + r[12].pos;
            r[12].vel *= 0.9f;
            if (r[12].vel > m_windA)
                r[12].vel = m_windA;
            if (avg - r[12].pos > 1.0f)
                r[12].pos = avg - 1.0f;
            if (avg - r[12].pos < -1.0f)
                r[12].pos = avg + 1.0f;
            if (r[12].pos < r[12].minPos)
                r[12].pos = r[12].minPos;
            float d = m_offset * r[12].pos;
            SAIL_VERTEX * vt = &m_verts[r[12].index];
            vt->x = d * m_nx + r[12].baseX;
            vt->y = d * m_ny + r[12].baseY;
            vt->z = d * m_nz + r[12].baseZ;
        }
        {
            float avg = (r[19].pos + r[15].pos + r[13].pos) * 0.25f;
            float v = ((avg - r[14].pos) * 0.7f + r[14].force + m_windB) * 0.01f + r[14].vel;
            r[14].vel = v;
            v = (r[19].vel + r[15].vel + r[13].vel + v) * 0.25f;
            r[14].vel = v;
            r[14].pos = v + r[14].pos;
            r[14].vel *= 0.9f;
            if (r[14].vel > m_windA)
                r[14].vel = m_windA;
            if (avg - r[14].pos > 1.0f)
                r[14].pos = avg - 1.0f;
            if (avg - r[14].pos < -1.0f)
                r[14].pos = avg + 1.0f;
            if (r[14].pos < r[14].minPos)
                r[14].pos = r[14].minPos;
            float d = m_offset * r[14].pos;
            SAIL_VERTEX * vt = &m_verts[r[14].index];
            vt->x = d * m_nx + r[14].baseX;
            vt->y = d * m_ny + r[14].baseY;
            vt->z = d * m_nz + r[14].baseZ;
        }
        {
            float avg = (r[23].pos + r[21].pos + r[17].pos) * 0.25f;
            float v = ((avg - r[22].pos) * 0.7f + r[22].force + m_windB) * 0.01f + r[22].vel;
            r[22].vel = v;
            v = (r[23].vel + r[21].vel + r[17].vel + v) * 0.25f;
            r[22].vel = v;
            r[22].pos = v + r[22].pos;
            r[22].vel *= 0.9f;
            if (r[22].vel > m_windA)
                r[22].vel = m_windA;
            if (avg - r[22].pos > 1.0f)
                r[22].pos = avg - 1.0f;
            if (avg - r[22].pos < -1.0f)
                r[22].pos = avg + 1.0f;
            if (r[22].pos < r[22].minPos)
                r[22].pos = r[22].minPos;
            float d = m_offset * r[22].pos;
            SAIL_VERTEX * vt = &m_verts[r[22].index];
            vt->x = d * m_nx + r[22].baseX;
            vt->y = d * m_ny + r[22].baseY;
            vt->z = d * m_nz + r[22].baseZ;
        }
        return;
    }

    {
        float avg = (r[10].pos + r[6].pos + r[0].pos) * 0.25f;
        float v = ((avg - r[5].pos) * 0.7f + r[5].force + m_windB) * 0.01f + r[5].vel;
        r[5].vel = v;
        v = (r[10].vel + r[6].vel + r[0].vel + v) * 0.25f;
        r[5].vel = v;
        r[5].pos = v + r[5].pos;
        r[5].vel *= 0.9f;
        if (r[5].vel > m_windA)
            r[5].vel = m_windA;
        if (avg - r[5].pos > 1.0f)
            r[5].pos = avg - 1.0f;
        if (avg - r[5].pos < -1.0f)
            r[5].pos = avg + 1.0f;
        if (r[5].pos < r[5].minPos)
            r[5].pos = r[5].minPos;
        float d = m_offset * r[5].pos;
        SAIL_VERTEX * vt = &m_verts[r[5].index];
        vt->x = d * m_nx + r[5].baseX;
        vt->y = d * m_ny + r[5].baseY;
        vt->z = d * m_nz + r[5].baseZ;
    }
    {
        float avg = (r[11].pos + r[7].pos + r[5].pos + r[1].pos) * 0.25f;
        float v = ((avg - r[6].pos) * 0.7f + r[6].force + m_windB) * 0.01f + r[6].vel;
        r[6].vel = v;
        r[6].pos = v + r[6].pos;
        r[6].vel *= 0.9f;
        if (r[6].vel > m_windA)
            r[6].vel = m_windA;
        if (avg - r[6].pos > 1.0f)
            r[6].pos = avg - 1.0f;
        if (avg - r[6].pos < -1.0f)
            r[6].pos = avg + 1.0f;
        if (r[6].pos < r[6].minPos)
            r[6].pos = r[6].minPos;
        float d = m_offset * r[6].pos;
        SAIL_VERTEX * vt = &m_verts[r[6].index];
        vt->x = d * m_nx + r[6].baseX;
        vt->y = d * m_ny + r[6].baseY;
        vt->z = d * m_nz + r[6].baseZ;
    }
    {
        float avg = (r[12].pos + r[8].pos + r[6].pos + r[2].pos) * 0.25f;
        float v = ((avg - r[7].pos) * 0.7f + r[7].force + m_windB) * 0.01f + r[7].vel;
        r[7].vel = v;
        r[7].pos = v + r[7].pos;
        r[7].vel *= 0.9f;
        if (r[7].vel > m_windA)
            r[7].vel = m_windA;
        if (avg - r[7].pos > 1.0f)
            r[7].pos = avg - 1.0f;
        if (avg - r[7].pos < -1.0f)
            r[7].pos = avg + 1.0f;
        if (r[7].pos < r[7].minPos)
            r[7].pos = r[7].minPos;
        float d = m_offset * r[7].pos;
        SAIL_VERTEX * vt = &m_verts[r[7].index];
        vt->x = d * m_nx + r[7].baseX;
        vt->y = d * m_ny + r[7].baseY;
        vt->z = d * m_nz + r[7].baseZ;
    }
    {
        float avg = (r[13].pos + r[9].pos + r[7].pos + r[3].pos) * 0.25f;
        float v = ((avg - r[8].pos) * 0.7f + r[8].force + m_windB) * 0.01f + r[8].vel;
        r[8].vel = v;
        r[8].pos = v + r[8].pos;
        r[8].vel *= 0.9f;
        if (r[8].vel > m_windA)
            r[8].vel = m_windA;
        if (avg - r[8].pos > 1.0f)
            r[8].pos = avg - 1.0f;
        if (avg - r[8].pos < -1.0f)
            r[8].pos = avg + 1.0f;
        if (r[8].pos < r[8].minPos)
            r[8].pos = r[8].minPos;
        float d = m_offset * r[8].pos;
        SAIL_VERTEX * vt = &m_verts[r[8].index];
        vt->x = d * m_nx + r[8].baseX;
        vt->y = d * m_ny + r[8].baseY;
        vt->z = d * m_nz + r[8].baseZ;
    }
    {
        float avg = (r[14].pos + r[8].pos + r[4].pos) * 0.25f;
        float v = ((avg - r[9].pos) * 0.7f + r[9].force + m_windB) * 0.01f + r[9].vel;
        r[9].vel = v;
        v = (r[14].vel + r[8].vel + r[4].vel + v) * 0.25f;
        r[9].vel = v;
        r[9].pos = v + r[9].pos;
        r[9].vel *= 0.9f;
        if (r[9].vel > m_windA)
            r[9].vel = m_windA;
        if (avg - r[9].pos > 1.0f)
            r[9].pos = avg - 1.0f;
        if (avg - r[9].pos < -1.0f)
            r[9].pos = avg + 1.0f;
        if (r[9].pos < r[9].minPos)
            r[9].pos = r[9].minPos;
        float d = m_offset * r[9].pos;
        SAIL_VERTEX * vt = &m_verts[r[9].index];
        vt->x = d * m_nx + r[9].baseX;
        vt->y = d * m_ny + r[9].baseY;
        vt->z = d * m_nz + r[9].baseZ;
    }
    {
        float avg = (r[15].pos + r[11].pos + r[5].pos) * 0.25f;
        float v = ((avg - r[10].pos) * 0.7f + r[10].force + m_windB) * 0.01f + r[10].vel;
        r[10].vel = v;
        v = (r[15].vel + r[11].vel + r[5].vel + v) * 0.25f;
        r[10].vel = v;
        r[10].pos = v + r[10].pos;
        r[10].vel *= 0.9f;
        if (r[10].vel > m_windA)
            r[10].vel = m_windA;
        if (avg - r[10].pos > 1.0f)
            r[10].pos = avg - 1.0f;
        if (avg - r[10].pos < -1.0f)
            r[10].pos = avg + 1.0f;
        if (r[10].pos < r[10].minPos)
            r[10].pos = r[10].minPos;
        float d = m_offset * r[10].pos;
        SAIL_VERTEX * vt = &m_verts[r[10].index];
        vt->x = d * m_nx + r[10].baseX;
        vt->y = d * m_ny + r[10].baseY;
        vt->z = d * m_nz + r[10].baseZ;
    }
    {
        float avg = (r[16].pos + r[12].pos + r[10].pos + r[6].pos) * 0.25f;
        float v = ((avg - r[11].pos) * 0.7f + r[11].force + m_windB) * 0.01f + r[11].vel;
        r[11].vel = v;
        r[11].pos = v + r[11].pos;
        r[11].vel *= 0.9f;
        if (r[11].vel > m_windA)
            r[11].vel = m_windA;
        if (avg - r[11].pos > 1.0f)
            r[11].pos = avg - 1.0f;
        if (avg - r[11].pos < -1.0f)
            r[11].pos = avg + 1.0f;
        if (r[11].pos < r[11].minPos)
            r[11].pos = r[11].minPos;
        float d = m_offset * r[11].pos;
        SAIL_VERTEX * vt = &m_verts[r[11].index];
        vt->x = d * m_nx + r[11].baseX;
        vt->y = d * m_ny + r[11].baseY;
        vt->z = d * m_nz + r[11].baseZ;
    }
    UpdateVertexA(12);
    UpdateVertexA(13);
    UpdateVertexC(14);
    UpdateVertexB(15);
    UpdateVertexA(16);
    UpdateVertexA(17);
    UpdateVertexA(18);
    UpdateVertexC(19);
    UpdateVertexD(21);
    UpdateVertexD(22);
    UpdateVertexD(23);
}

// ---------------------------------------------------------------------------
// SAIL_MESH_LOD1_LOW::Advance (0x100070F0)
// ---------------------------------------------------------------------------

void SAIL_MESH_LOD1_LOW::Advance(int delta)
{
    if (m_6DE)
        return;
    m_6E8 += delta;
    if (m_6DC)
    {
        float v = m_6D8 - (float)delta * m_scale * 0.0002f;
        m_6D8 = v;
        if (v <= 0.0f)
        {
            m_6D8 = 0.0f;
            m_6DE = 1;
            m_6DC = 0;
            UpdateLod();
            m_6DF = 1;
        }
    }
    if (m_6DD)
    {
        float v = (float)delta * m_scale * 0.0005f + m_6D8;
        m_6D8 = v;
        if (v >= 1.0f)
        {
            m_6D8 = 1.0f;
            m_6DE = 0;
            m_6DD = 0;
            m_6DF = 1;
        }
    }
    if (m_6E4 == 0)
    {
        int level = m_level;
        m_6E4 = 22;
        if (level == 1)
        {
            dword idx = g_noiseIndex & 0x3FFF;
            m_render[3].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[12].force = (float)(signed char)g_noise[idx] * m_turb;
            g_noiseIndex = idx + 1;
        }
        else if (level == 0)
        {
            dword idx = g_noiseIndex & 0x3FFF;
            m_render[1].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[3].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[4].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[6].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[7].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[8].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[11].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[12].force = (float)(signed char)g_noise[idx] * m_turb;
            idx = (idx + 1) & 0x3FFF;
            m_render[13].force = (float)(signed char)g_noise[idx] * m_turb;
            g_noiseIndex = idx + 1;
        }
    }
    m_6E4--;
    if (!m_6DC && !m_6DF && !m_6DD)
    {
        if (m_6E8 > 99)
        {
            m_6E8 = 0;
            if (m_level < 2)
            {
                SAIL_RENDER_VERTEX * r = m_render;
                if (m_level != 1)
                {
                    {
                        float avg = (r[3].pos + r[2].pos + r[0].pos) * 0.25f;
                        float v = ((avg - r[1].pos) * 0.6f + r[1].force + m_windB) * 0.01f + r[1].vel;
                        r[1].vel = v;
                        float p = v + r[1].pos;
                        r[1].pos = p + r[1].vel;
                        r[1].vel *= 0.99f;
                        if (r[1].vel > m_windA)
                            r[1].vel = m_windA;
                        if (avg - r[1].pos > 1.0f)
                            r[1].pos = avg - 1.0f;
                        if (avg - r[1].pos < -1.0f)
                            r[1].pos = avg + 1.0f;
                        if (r[1].pos < r[1].minPos)
                            r[1].pos = r[1].minPos;
                        float d = m_offset * r[1].pos;
                        SAIL_VERTEX * vt = &m_verts[r[1].index];
                        vt->x = d * m_nx + r[1].baseX;
                        vt->y = d * m_ny + r[1].baseY;
                        vt->z = d * m_nz + r[1].baseZ;
                    }
                    {
                        float avg = (r[6].pos + r[4].pos + r[1].pos) * 0.25f;
                        float v = ((avg - r[3].pos) * 0.6f + r[3].force + m_windB) * 0.01f + r[3].vel;
                        r[3].vel = v;
                        float p = v + r[3].pos;
                        r[3].pos = p + r[3].vel;
                        r[3].vel *= 0.99f;
                        if (r[3].vel > m_windA)
                            r[3].vel = m_windA;
                        if (avg - r[3].pos > 1.0f)
                            r[3].pos = avg - 1.0f;
                        if (avg - r[3].pos < -1.0f)
                            r[3].pos = avg + 1.0f;
                        if (r[3].pos < r[3].minPos)
                            r[3].pos = r[3].minPos;
                        float d = m_offset * r[3].pos;
                        SAIL_VERTEX * vt = &m_verts[r[3].index];
                        vt->x = d * m_nx + r[3].baseX;
                        vt->y = d * m_ny + r[3].baseY;
                        vt->z = d * m_nz + r[3].baseZ;
                    }
                    UpdateA(4, 2, 7);
                    UpdateB(6, 3, 10);
                    UpdateA(7, 4, 11);
                    UpdateA(8, 5, 12);
                    UpdateC(11, 7);
                    UpdateC(12, 8);
                    UpdateC(13, 9);
                    return;
                }
                {
                    float avg = (r[6].pos + r[4].pos + r[1].pos) * 0.25f;
                    float v = ((avg - r[3].pos) * 0.6f + r[3].force + m_windB) * 0.01f + r[3].vel;
                    r[3].vel = v;
                    float p = v + r[3].pos;
                    r[3].pos = p + r[3].vel;
                    r[3].vel *= 0.99f;
                    if (r[3].vel > m_windA)
                        r[3].vel = m_windA;
                    if (avg - r[3].pos > 1.0f)
                        r[3].pos = avg - 1.0f;
                    if (avg - r[3].pos < -1.0f)
                        r[3].pos = avg + 1.0f;
                    if (r[3].pos < r[3].minPos)
                        r[3].pos = r[3].minPos;
                    float d = m_offset * r[3].pos;
                    SAIL_VERTEX * vt = &m_verts[r[3].index];
                    vt->x = d * m_nx + r[3].baseX;
                    vt->y = d * m_ny + r[3].baseY;
                    vt->z = d * m_nz + r[3].baseZ;
                }
                {
                    float avg = (r[13].pos + r[11].pos + r[8].pos) * 0.25f;
                    float v = ((avg - r[12].pos) * 0.6f + r[12].force + m_windB) * 0.01f + r[12].vel;
                    r[12].vel = v;
                    v = (r[13].vel + r[11].vel + r[8].vel + v) * 0.25f;
                    r[12].vel = v;
                    r[12].pos = v + r[12].pos;
                    r[12].vel *= 0.99f;
                    if (r[12].vel > m_windA)
                        r[12].vel = m_windA;
                    if (avg - r[12].pos > 1.0f)
                        r[12].pos = avg - 1.0f;
                    if (avg - r[12].pos < -1.0f)
                        r[12].pos = avg + 1.0f;
                    if (r[12].pos < r[12].minPos)
                        r[12].pos = r[12].minPos;
                    float d = m_offset * r[12].pos;
                    SAIL_VERTEX * vt = &m_verts[r[12].index];
                    vt->x = d * m_nx + r[12].baseX;
                    vt->y = d * m_ny + r[12].baseY;
                    vt->z = d * m_nz + r[12].baseZ;
                }
                return;
            }
            return;
        }
        return;
    }

    m_6DF = 0;
    SAIL_RENDER_VERTEX * r = m_render;
    {
        float d = r[10].pos * m_offset;
        SAIL_VERTEX * vt = &m_verts[r[10].index];
        vt->x = d * m_nx + r[10].baseX;
        vt->y = d * m_ny + r[10].baseY;
        vt->z = d * m_nz + r[10].baseZ;
    }
    int level = m_level;
    if (level > 1)
    {
        BlendTarget(10);
        level = m_level;
    }
    if (level == 1)
    {
        if (m_6E8 < 100)
        {
            m_6E8 = 0;
            UpdateB(3, 1, 6);
            UpdateC(12, 8);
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
        if (m_6E8 < 100)
        {
            m_6E8 = 0;
            UpdateB(1, 0, 3);
            UpdateB(3, 1, 6);
            UpdateA(4, 2, 7);
            UpdateB(6, 3, 10);
            UpdateA(7, 4, 11);
            UpdateA(8, 5, 12);
            UpdateC(11, 7);
            UpdateC(12, 8);
            UpdateC(13, 9);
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
