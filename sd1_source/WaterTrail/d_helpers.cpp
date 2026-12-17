#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "WATER_TRAIL.h"

// ---- TRAIL_CLIP_VERTEX / TRAIL_LINE helpers ------------------------------

void TRAIL_CLIP_VERTEX::CopyXYZ(const TRAIL_CLIP_VERTEX & src)
{
    x = src.x;
    y = src.y;
    z = src.z;
}

float TRAIL_LINE::Eval(const TRAIL_CLIP_VERTEX & v) const
{
    return v.z * nz + v.x * nx - d;
}

float TRAIL_LINE::Eval(float x, float z) const
{
    return z * nz + x * nx - d;
}

void __fastcall IntersectClipVertices(const TRAIL_CLIP_VERTEX * a,
                                      const TRAIL_CLIP_VERTEX * b,
                                      TRAIL_CLIP_VERTEX * out)
{
    float denom = a->dist - b->dist;
    if (denom == 0.0f)
    {
        out->x = a->x;
        out->y = a->y;
        out->z = a->z;
        return;
    }
    float t = a->dist / denom;
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

void __fastcall ProjectVertexD10(const TRAIL_MESH_VERTEX * vertex,
                                 float * outAx, float * outAz,
                                 float * outBx, float * outBz,
                                 const TRAIL_LINE * lineA,
                                 const TRAIL_LINE * lineB)
{
    float valA = lineA->nz * vertex->z + vertex->x * lineA->nx - lineA->d;
    float diffA = g_579E0 - valA;
    if (diffA != 0.0f)
    {
        float f = g_579E0 / diffA;
        *outAx = (vertex->x - g_centerX) * f + g_centerX;
        *outAz = (vertex->z - g_centerZ) * f + g_centerZ;
    }
    else
    {
        *outAx = g_centerX;
        *outAz = g_centerZ;
    }
    float valB = lineB->nz * vertex->z + vertex->x * lineB->nx - lineB->d;
    float diffB = g_579D4 - valB;
    if (diffB != 0.0f)
    {
        float f = g_579D4 / diffB;
        *outBx = (vertex->x - g_centerX) * f + g_centerX;
        *outBz = (vertex->z - g_centerZ) * f + g_centerZ;
    }
    else
    {
        *outBx = g_centerX;
        *outBz = g_centerZ;
    }
}

void __fastcall ProjectVertexE00(TRAIL_MESH_VERTEX * vertex,
                                 TRAIL_PARTICLE * ref,
                                 TRAIL_PARTICLE * unused)
{
    (void)unused;
    float val1 = g_edge1Line.nx * vertex->x
               + g_edge1Line.nz * vertex->z - g_edge1Line.d;
    float outAx;
    float outAz;
    float diff1 = g_579E0 - val1;
    if (diff1 != 0.0f)
    {
        float f = g_579E0 / diff1;
        outAx = (vertex->x - g_centerX) * f + g_centerX;
        outAz = (vertex->z - g_centerZ) * f + g_centerZ;
    }
    else
    {
        outAx = g_centerX;
        outAz = g_centerZ;
    }
    float val2 = g_edge2Line.nx * vertex->x
               + g_edge2Line.nz * vertex->z - g_edge2Line.d;
    float outBx;
    float outBz;
    float diff2 = g_579D4 - val2;
    if (diff2 != 0.0f)
    {
        float f = g_579D4 / diff2;
        outBx = (vertex->x - g_centerX) * f + g_centerX;
        outBz = (vertex->z - g_centerZ) * f + g_centerZ;
    }
    else
    {
        outBx = g_centerX;
        outBz = g_centerZ;
    }
    if ((g_579DC & 4) == 0)
    {
        if (g_579D8 == 0.0f)
        {
            vertex->v = 0.0f;
        }
        else
        {
            float dx = ref->x1 - outAx;
            float dz = ref->z1 - outAz;
            vertex->v = sqrt(dx * dx + dz * dz) * g_579D8;
        }
    }
    else
    {
        float dx = ref->x2 - outAx;
        float dz = ref->z2 - outAz;
        vertex->v = sqrt(dx * dx + dz * dz) * g_579D8;
    }
    float ddz = outAz - outBz;
    float ddx = outAx - outBx;
    float denom = ddz * ddz + ddx * ddx;
    if (denom != 0.0f)
    {
        float dz = vertex->z - outAz;
        float dx = vertex->x - outAx;
        vertex->u = sqrt((dx * dx + dz * dz) / denom);
    }
    else
    {
        vertex->u = 0.0f;
    }
}

void __fastcall FinishVertexFA0(TRAIL_MESH_VERTEX * vertex,
                                TRAIL_PARTICLE * a, TRAIL_PARTICLE * b)
{
    (void)a;
    (void)b;
    vertex->u = g_edge1Line.nx * vertex->x
              + g_edge1Line.nz * vertex->z - g_edge1Line.d;
    vertex->v = g_lineA.nx * vertex->x
              + g_lineA.nz * vertex->z - g_lineA.d;
}

byte __fastcall ClipPolygon(TRAIL_LINE * line)
{
    dword count = g_polyCount;
    if (count < 3)
        return 0;
    int flags = 0;
    for (dword i = 0; i < count; ++i)
    {
        float value = g_polyCur[i].z * line->nz
                    + g_polyCur[i].x * line->nx - line->d;
        g_polyCur[i].dist = value;
        if (value <= 0.0f)
        {
            g_polyCur[i].flag = 0;
            flags |= 1;
        }
        else
        {
            g_polyCur[i].flag = 1;
            flags |= 2;
        }
    }
    if (flags == 2)
        return 0;
    if (flags == 1)
    {
        g_polyCount = 0;
        return 1;
    }

    int outCount = 0;
    dword next = 1;
    for (dword j = 0; j < count; ++j)
    {
        if (g_polyCur[j].flag)
        {
            g_polyOut[outCount].x = g_polyCur[j].x;
            g_polyOut[outCount].y = g_polyCur[j].y;
            g_polyOut[outCount].z = g_polyCur[j].z;
            ++outCount;
        }
        dword ni = 0;
        if (next < count)
            ni = next;
        if (g_polyCur[j].flag != g_polyCur[ni].flag)
        {
            float denom = g_polyCur[j].dist - g_polyCur[ni].dist;
            if (denom == 0.0f)
            {
                g_polyOut[outCount].x = g_polyCur[j].x;
                g_polyOut[outCount].y = g_polyCur[j].y;
                g_polyOut[outCount].z = g_polyCur[j].z;
            }
            else
            {
                float t = g_polyCur[j].dist / denom;
                g_polyOut[outCount].x = (g_polyCur[ni].x - g_polyCur[j].x) * t
                                      + g_polyCur[j].x;
                g_polyOut[outCount].y = (g_polyCur[ni].y - g_polyCur[j].y) * t
                                      + g_polyCur[j].y;
                g_polyOut[outCount].z = (g_polyCur[ni].z - g_polyCur[j].z) * t
                                      + g_polyCur[j].z;
            }
            ++outCount;
        }
        ++next;
    }
    TRAIL_CLIP_VERTEX * tmp = g_polyCur;
    g_polyCur = g_polyOut;
    g_polyOut = tmp;
    g_polyCount = outCount;
    return 1;
}
