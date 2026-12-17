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

// ---- TRAIL_PARTICLE ------------------------------------------------------

TRAIL_PARTICLE::TRAIL_PARTICLE()
{
    prev = 0;
    next = 0;
    age = 0;
    life = 0.0f;
    m_38 = 0.0f;
    m_14 = 0.0f;
    m_28 = 1.0f;
    m_2C = 1.0f;
}

TRAIL_PARTICLE::~TRAIL_PARTICLE()
{
}

void TRAIL_PARTICLE::Update(int delta)
{
    if (!this)
        return;
    TRAIL_PARTICLE * cur = this;
    for (;;)
    {
        cur->age += delta;
        float agef = (float)cur->age;
        if (!(agef < cur->life))
        {
            TRAIL_PARTICLE * other = cur->prev;
            if (!other
                || (float)other->age >= other->life
                || other == this)
                break;
        }
        if (cur == this || !cur->next)
            cur->m_14 = 0.0f;
        else
            cur->m_14 = 1.0f - agef / cur->life;
        if (cur->m_14 < 0.0f)
            cur->m_14 = 0.0f;
        float t = agef * cur->m_44;
        float t2 = t * t;
        cur->m_40 = t2;
        if (cur->m_40 > 1.0f)
            cur->m_40 = 1.0f;
        cur->m_14 = cur->m_40 * cur->m_14 * 0.8f;
        float radius = (float)pow((double)(agef / cur->life), 0.4f)
                     * cur->m_38 + 0.005f;
        cur->x1 = cur->x - radius * cur->dirCos;
        cur->z1 = cur->z + radius * cur->dirSin;
        cur->x2 = cur->x + radius * cur->dirCos;
        cur->z2 = cur->z - radius * cur->dirSin;
        cur = cur->next;
        if (!cur)
            return;
    }
    while (cur)
    {
        TRAIL_PARTICLE * p = cur->prev;
        if (p)
            p->next = 0;
        cur->prev = 0;
        cur = cur->next;
    }
}

void TRAIL_PARTICLE::Render(SERVICE * renderer, float alpha, float * color)
{
    if (!g_seaObject)
        return;
    g_colorPtr = color;
    if (alpha <= 0.01f)
        return;
    if (color[0] + color[1] + color[2] < 5.0f)
        return;

    float minX = x1;
    float maxX = x1;
    float minZ = z1;
    float maxZ = z1;
    TRAIL_PARTICLE * tail = 0;
    for (TRAIL_PARTICLE * p = this; p; p = p->next)
    {
        p->m_14 *= alpha;
        if (minX > p->x1)
            minX = p->x1;
        if (maxX < p->x1)
            maxX = p->x1;
        if (minZ > p->z1)
            minZ = p->z1;
        if (maxZ < p->z1)
            maxZ = p->z1;
        if (minX > p->x2)
            minX = p->x2;
        if (maxX < p->x2)
            maxX = p->x2;
        if (minZ > p->z2)
            minZ = p->z2;
        if (maxZ < p->z2)
            maxZ = p->z2;
        tail = p;
    }

    TRAIL_PARTICLES_MESH * sea = (TRAIL_PARTICLES_MESH *)g_seaObject;
    TRAIL_SEA_MESH * mesh = (TRAIL_SEA_MESH *)sea->mesh;
    g_renderDesc.m_candidateCount = 0;
    TRAIL_MESH_VERTEX * vertices = mesh->vertices;
    TRAIL_FACE * faces = mesh->faces;
    int faceCount = mesh->faceCount;
    if (faceCount > 0)
    {
        int * cand = g_candidates;
        for (int i = 0; i < faceCount; ++i)
        {
            TRAIL_MESH_VERTEX * v0 = &vertices[faces[i].v0];
            TRAIL_MESH_VERTEX * v1 = &vertices[faces[i].v1];
            TRAIL_MESH_VERTEX * v2 = &vertices[faces[i].v2];
            if ((v0->x >= minX || v1->x >= minX || v2->x >= minX)
                && (v0->x <= maxX || v1->x <= maxX || v2->x <= maxX)
                && (v0->z >= minZ || v1->z >= minZ || v2->z >= minZ)
                && (maxZ >= v0->z || maxZ >= v1->z || maxZ >= v2->z))
            {
                *cand = i;
                g_renderDesc.m_candidateCount++;
                ++cand;
                if (cand >= (int *)&g_579D4)
                    break;
            }
        }
    }
    if (g_renderDesc.m_candidateCount == 0)
        return;

    if (g_trailTexture == -1)
    {
        g_trailTexture = (int)renderer->v06(g_trailTextureName);
        for (int i = 0; i < 2048; ++i)
        {
            g_indices[i].i0 = 3 * i;
            g_indices[i].i1 = 3 * i + 1;
            g_indices[i].i2 = 3 * i + 2;
            g_indices[i].texture = g_trailTexture;
        }
        g_renderDesc.m_14 = 0xFFFFFFFF;
        g_renderDesc.m_18 = 0xFFFFFFFF;
        memset(g_renderDesc.matrix, 0, sizeof(g_renderDesc.matrix));
        g_renderDesc.m_00 = 0;
        g_renderDesc.m_10 = 0;
        g_renderDesc.m_0C = 0;
        g_renderDesc.indices = g_indices;
        g_renderDesc.vertices = &g_renderTriangles[0].v[0];
        g_renderDesc.matrix[0] = 1.0f;
        g_renderDesc.matrix[5] = 1.0f;
        g_renderDesc.matrix[10] = 1.0f;
        g_renderDesc.matrix[15] = 1.0f;
    }
    renderer->v35(g_renderDesc.matrix);

    TRAIL_PARTICLE * cur = tail;
    while (cur->prev)
    {
        TRAIL_PARTICLE * prev = cur->prev;
        int count = BuildStrip(prev, cur, vertices, faces, this->m_3C);
        if (count != 0)
        {
            g_renderDesc.m_10 = count;
            g_renderDesc.m_0C = count * 3;
            renderer->v13(&g_renderDesc);
        }
        cur = prev;
    }
}

// ---- BuildStrip ----------------------------------------------------------

#pragma optimize("y", off)
int __fastcall BuildStrip(TRAIL_PARTICLE * a1, TRAIL_PARTICLE * a2,
                          TRAIL_MESH_VERTEX * vertices, TRAIL_FACE * faces,
                          float heightOffset)
{
    float alphaDiff = a2->m_14 - a1->m_14;

    g_lineB.nx = a2->dirSin;
    g_lineB.nz = a2->dirCos;
    g_lineA.nx = -a1->dirSin;
    g_lineA.nz = -a1->dirCos;
    g_lineA.d = g_lineA.nz * a1->z + g_lineA.nx * a1->x;
    g_lineB.d = g_lineB.nz * a2->z + g_lineB.nx * a2->x;

    float dz1 = a2->z1 - a1->z1;
    float v9 = -dz1;
    g_edge1Line.nz = a2->x1 - a1->x1;
    float inv1 = 1.0f / sqrt(g_edge1Line.nz * g_edge1Line.nz + v9 * v9);
    g_edge1Line.nx = v9 * inv1;
    g_edge1Line.nz *= inv1;
    g_edge1Line.d = g_edge1Line.nx * a1->x1 + g_edge1Line.nz * a1->z1;

    float v11 = a2->z2 - a1->z2;
    float v12 = -(a2->x2 - a1->x2);
    g_edge2Line.nz = v12;
    float inv2 = 1.0f / sqrt(v12 * g_edge2Line.nz + v11 * v11);
    g_edge2Line.nx = v11 * inv2;
    g_edge2Line.nz = g_edge2Line.nz * inv2;
    g_edge2Line.d = g_edge2Line.nz * a1->z2 + g_edge2Line.nx * a1->x2;

    float cross1 = g_lineB.nz * g_lineA.nx - g_lineB.nx * g_lineA.nz;
    if (fabsf(cross1) > 0.0000099999997f)
    {
        float inv = 1.0f / cross1;
        g_579DC = 1;
        g_centerX = (g_lineB.nz * g_lineA.d
                     - g_lineB.d * g_lineA.nz) * inv;
        g_centerZ = (g_lineB.d * g_lineA.nx
                     - g_lineB.nx * g_lineA.d) * inv;
        g_579E0 = g_edge1Line.nx * g_centerX
                + g_edge1Line.nz * g_centerZ - g_edge1Line.d;
        g_579D4 = g_edge2Line.nx * g_centerX
                + g_edge2Line.nz * g_centerZ - g_edge2Line.d;
        float dx = a1->x1 - a2->x1;
        float dz = a1->z1 - a2->z1;
        float len2 = dx * dx + dz * dz;
        if (len2 != 0.0f)
        {
            g_579D8 = 1.0f / sqrt(len2);
        }
        else
        {
            dx = a1->x2 - a2->x2;
            dz = a1->z2 - a2->z2;
            g_579DC = 5;
            len2 = dx * dx + dz * dz;
            g_579D8 = len2;
            if (len2 != 0.0f)
                g_579D8 = 1.0f / sqrt(len2);
            else
                g_579DC = 1;
        }
    }
    else
    {
        float cross2 = g_edge2Line.nz * g_edge1Line.nx
                     - g_edge2Line.nx * g_edge1Line.nz;
        if (fabsf(cross2) > 0.0000099999997f)
        {
            float inv = 1.0f / cross2;
            g_579DC = 0;
            g_centerX = (g_edge2Line.nz * g_edge1Line.d
                         - g_edge2Line.d * g_edge1Line.nz) * inv;
            g_centerZ = (g_edge2Line.d * g_edge1Line.nx
                         - g_edge2Line.nx * g_edge1Line.d) * inv;
            g_579E0 = g_lineA.nx * g_centerX
                    + g_lineA.nz * g_centerZ - g_lineA.d;
            g_579D4 = g_lineB.nx * g_centerX
                    + g_lineB.nz * g_centerZ - g_lineB.d;
            float dx = a1->x1 - a1->x2;
            float dz = a1->z1 - a1->z2;
            float len2 = dx * dx + dz * dz;
            if (len2 != 0.0f)
            {
                g_579D8 = 1.0f / sqrt(len2);
            }
            else
            {
                dx = a2->x1 - a2->x2;
                dz = a2->z1 - a2->z2;
                g_579DC = 4;
                len2 = dx * dx + dz * dz;
                g_579D8 = len2;
                if (len2 != 0.0f)
                    g_579D8 = 1.0f / sqrt(len2);
                else
                    g_579DC = 0;
            }
        }
        else
        {
            g_579DC = 2;
        }
    }

    int outCount = 0;
    int candIndex = 0;
    int * candPtr = g_candidates;
    if (g_renderDesc.m_candidateCount <= 0)
        return 0;
    while (candIndex < (int)g_renderDesc.m_candidateCount)
    {
        if (outCount >= 2048)
            break;
        g_polyCount = 3;
        TRAIL_FACE * face = &faces[*candPtr];
        TRAIL_MESH_VERTEX * sv0 = &vertices[face->v0];
        TRAIL_MESH_VERTEX * sv1 = &vertices[face->v1];
        TRAIL_MESH_VERTEX * sv2 = &vertices[face->v2];
        g_polyCur[0].x = sv0->x;
        g_polyCur[0].y = sv0->y;
        g_polyCur[0].z = sv0->z;
        g_polyCur[1].x = sv1->x;
        g_polyCur[1].y = sv1->y;
        g_polyCur[1].z = sv1->z;
        g_polyCur[2].x = sv2->x;
        g_polyCur[2].y = sv2->y;
        g_polyCur[2].z = sv2->z;

        int flags = 0;
        for (int i = 0; i < (int)g_polyCount; ++i)
        {
            float value = g_lineA.Eval(g_polyCur[i]);
            g_polyCur[i].dist = value;
            if (value > 0.0f)
            {
                g_polyCur[i].flag = 1;
                flags |= 2;
            }
            else
            {
                g_polyCur[i].flag = 0;
                flags |= 1;
            }
        }

        byte drop = 0;
        if (flags == 2)
        {
            drop = 1;
        }
        else if (flags == 1)
        {
            g_polyCount = 0;
        }
        else
        {
            int outN = 0;
            for (int i = 0; i < 3; ++i)
            {
                int next = (i + 1 < 3) ? i + 1 : 0;
                if (g_polyCur[i].flag)
                {
                    g_polyOut[outN].CopyXYZ(g_polyCur[i]);
                    ++outN;
                }
                if (g_polyCur[i].flag != g_polyCur[next].flag)
                {
                    IntersectClipVertices(&g_polyCur[i], &g_polyCur[next],
                                          &g_polyOut[outN]);
                    ++outN;
                }
            }
            TRAIL_CLIP_VERTEX * tmp = g_polyCur;
            g_polyCur = g_polyOut;
            g_polyOut = tmp;
            g_polyCount = outN;
        }
        g_dropCandidate = drop;

        if (g_polyCount >= 3)
        {
            ClipPolygon(&g_lineB);
            if (g_polyCount >= 3)
            {
                ClipPolygon(&g_edge1Line);
                if (g_polyCount >= 3)
                    ClipPolygon(&g_edge2Line);
            }
        }
        if (g_polyCount < 3)
            g_polyCount = 0;

        if (drop)
        {
            int lastIndex = g_renderDesc.m_candidateCount - 1;
            g_renderDesc.m_candidateCount = lastIndex;
            *candPtr = g_candidates[lastIndex];
            --candIndex;
            --candPtr;
        }

        int polyCount = g_polyCount;
        if (polyCount > 2)
        {
            for (int k = 2; k < polyCount; ++k)
            {
                if (outCount >= 2048)
                    break;
                TRAIL_TRIANGLE_RECORD * rec = &g_renderTriangles[outCount];
                TRAIL_MESH_VERTEX * v0 = &rec->v[0];
                TRAIL_MESH_VERTEX * v1 = &rec->v[1];
                TRAIL_MESH_VERTEX * v2 = &rec->v[2];
                TRAIL_CLIP_VERTEX * c0 = &g_polyCur[0];
                TRAIL_CLIP_VERTEX * c1 = &g_polyCur[k - 1];
                TRAIL_CLIP_VERTEX * c2 = &g_polyCur[k];

                v0->specular = 0xFF000000;
                v0->x = c0->x;
                v0->y = c0->y + heightOffset;
                v0->z = c0->z;
                if ((g_579DC & ~4) == 0)
                {
                    float outAx, outAz, outBx, outBz;
                    ProjectVertexD10(v0, &outAx, &outAz, &outBx, &outBz,
                                     &g_lineA, &g_lineB);
                    if ((g_579DC & 4) == 0)
                    {
                        if (g_579D8 != 0.0f)
                        {
                            float dx = a1->x1 - outAx;
                            float dz = a1->z1 - outAz;
                            v0->u = sqrt(dx * dx + dz * dz) * g_579D8;
                        }
                        else
                        {
                            v0->u = 0.0f;
                        }
                    }
                    else
                    {
                        float dx = a2->x1 - outAx;
                        float dz = a2->z1 - outAz;
                        v0->u = sqrt(dx * dx + dz * dz) * g_579D8;
                    }
                    float ddz = outAz - outBz;
                    float ddx = outAx - outBx;
                    float denom = ddz * ddz + ddx * ddx;
                    if (denom == 0.0f)
                    {
                        v0->v = 0.0f;
                    }
                    else
                    {
                        float dz = v0->z - outAz;
                        float dx = v0->x - outAx;
                        v0->v = sqrt((dx * dx + dz * dz) / denom);
                    }
                }
                else if ((g_579DC & ~4) == 1)
                {
                    ProjectVertexE00(v0, a1, a2);
                }
                else
                {
                    v0->u = g_edge1Line.Eval(v0->x, v0->z);
                    v0->v = g_lineA.Eval(v0->x, v0->z);
                }
                {
                    float f = alphaDiff * v0->v + a1->m_14;
                    int c0c = (int)(f * g_colorPtr[0]);
                    int c1c = (int)(f * g_colorPtr[1]);
                    int c2c = (int)(f * g_colorPtr[2]);
                    v0->diffuse = (c2c | ((c1c | (c0c << 8)) << 8));
                }

                v1->specular = 0xFF000000;
                v1->x = c1->x;
                v1->y = c1->y + heightOffset;
                v1->z = c1->z;
                if ((g_579DC & ~4) == 0)
                {
                    float outAx, outAz, outBx, outBz;
                    ProjectVertexD10(v1, &outAx, &outAz, &outBx, &outBz,
                                     &g_lineA, &g_lineB);
                    if ((g_579DC & 4) == 0)
                    {
                        if (g_579D8 != 0.0f)
                        {
                            float dx = a1->x1 - outAx;
                            float dz = a1->z1 - outAz;
                            v1->u = sqrt(dx * dx + dz * dz) * g_579D8;
                        }
                        else
                        {
                            v1->u = 0.0f;
                        }
                    }
                    else
                    {
                        float dx = a2->x1 - outAx;
                        float dz = a2->z1 - outAz;
                        v1->u = sqrt(dx * dx + dz * dz) * g_579D8;
                    }
                    float ddz = outAz - outBz;
                    float ddx = outAx - outBx;
                    float denom = ddz * ddz + ddx * ddx;
                    if (denom == 0.0f)
                    {
                        v1->v = 0.0f;
                    }
                    else
                    {
                        float dz = v1->z - outAz;
                        float dx = v1->x - outAx;
                        v1->v = sqrt((dx * dx + dz * dz) / denom);
                    }
                }
                else if ((g_579DC & ~4) == 1)
                {
                    ProjectVertexE00(v1, a1, a2);
                }
                else
                {
                    FinishVertexFA0(v1, a1, a2);
                }
                {
                    float f = alphaDiff * v1->v + a1->m_14;
                    int c0c = (int)(f * g_colorPtr[0]);
                    int c1c = (int)(f * g_colorPtr[1]);
                    int c2c = (int)(f * g_colorPtr[2]);
                    v1->diffuse = (c2c | ((c1c | (c0c << 8)) << 8));
                }

                v2->specular = 0xFF000000;
                v2->x = c2->x;
                v2->y = c2->y + heightOffset;
                v2->z = c2->z;
                if ((g_579DC & ~4) == 0)
                {
                    float outAx, outAz, outBx, outBz;
                    ProjectVertexD10(v2, &outAx, &outAz, &outBx, &outBz,
                                     &g_lineA, &g_lineB);
                    if ((g_579DC & 4) == 0)
                    {
                        if (g_579D8 != 0.0f)
                        {
                            float dx = a1->x1 - outAx;
                            float dz = a1->z1 - outAz;
                            v2->u = sqrt(dx * dx + dz * dz) * g_579D8;
                        }
                        else
                        {
                            v2->u = 0.0f;
                        }
                    }
                    else
                    {
                        float dx = a2->x1 - outAx;
                        float dz = a2->z1 - outAz;
                        v2->u = sqrt(dx * dx + dz * dz) * g_579D8;
                    }
                    float ddz = outAz - outBz;
                    float ddx = outAx - outBx;
                    float denom = ddz * ddz + ddx * ddx;
                    if (denom == 0.0f)
                    {
                        v2->v = 0.0f;
                    }
                    else
                    {
                        float dz = v2->z - outAz;
                        float dx = v2->x - outAx;
                        v2->v = sqrt((dx * dx + dz * dz) / denom);
                    }
                }
                else if ((g_579DC & ~4) == 1)
                {
                    ProjectVertexE00(v2, a1, a2);
                }
                else
                {
                    FinishVertexFA0(v2, a1, a2);
                }
                {
                    float f = alphaDiff * v2->v + a1->m_14;
                    int c0c = (int)(f * g_colorPtr[0]);
                    int c1c = (int)(f * g_colorPtr[1]);
                    int c2c = (int)(f * g_colorPtr[2]);
                    v2->diffuse = (c2c | ((c1c | (c0c << 8)) << 8));
                }
                ++outCount;
            }
        }
        ++candIndex;
        ++candPtr;
    }
    return outCount;
}

#pragma optimize("y", on)
