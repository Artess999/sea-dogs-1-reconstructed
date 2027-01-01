#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "WATER_TRAIL.h"

void TRAIL_CLIP_VERTEX::CopyXYZ(const TRAIL_CLIP_VERTEX &src)
{
    x = src.x;
    y = src.y;
    z = src.z;
}

float TRAIL_LINE::Eval(const TRAIL_CLIP_VERTEX &vertex) const
{
    return vertex.z * nz + vertex.x * nx - offset;
}

float TRAIL_LINE::Eval(float x, float z) const
{
    return z * nz + x * nx - offset;
}

void __fastcall IntersectClipVertices(const TRAIL_CLIP_VERTEX *first, const TRAIL_CLIP_VERTEX *second,
                                      TRAIL_CLIP_VERTEX *out)
{
    float denom = first->dist - second->dist;
    if (denom == 0.0f)
    {
        out->x = first->x;
        out->y = first->y;
        out->z = first->z;
        return;
    }
    float edgeFraction = first->dist / denom;
    out->x = (second->x - first->x) * edgeFraction + first->x;
    out->y = (second->y - first->y) * edgeFraction + first->y;
    out->z = (second->z - first->z) * edgeFraction + first->z;
}

void __fastcall ProjectVertexToLines(const TRAIL_MESH_VERTEX *vertex, float *outAx, float *outAz, float *outBx,
                                     float *outBz, const TRAIL_LINE *lineA, const TRAIL_LINE *lineB)
{
    float lineAValue = lineA->nz * vertex->z + vertex->x * lineA->nx - lineA->offset;
    float lineADiff = g_centerDistanceA - lineAValue;
    if (lineADiff != 0.0f)
    {
        float scale = g_centerDistanceA / lineADiff;
        *outAx = (vertex->x - g_centerX) * scale + g_centerX;
        *outAz = (vertex->z - g_centerZ) * scale + g_centerZ;
    }
    else
    {
        *outAx = g_centerX;
        *outAz = g_centerZ;
    }
    float lineBValue = lineB->nz * vertex->z + vertex->x * lineB->nx - lineB->offset;
    float lineBDiff = g_centerDistanceB - lineBValue;
    if (lineBDiff != 0.0f)
    {
        float scale = g_centerDistanceB / lineBDiff;
        *outBx = (vertex->x - g_centerX) * scale + g_centerX;
        *outBz = (vertex->z - g_centerZ) * scale + g_centerZ;
    }
    else
    {
        *outBx = g_centerX;
        *outBz = g_centerZ;
    }
}

void __fastcall ProjectVertexToEdges(TRAIL_MESH_VERTEX *vertex, TRAIL_PARTICLE *refParticle, TRAIL_PARTICLE *)
{
    float edge1Value = g_edge1Line.nx * vertex->x + g_edge1Line.nz * vertex->z - g_edge1Line.offset;
    float outAx;
    float outAz;
    float edge1Diff = g_centerDistanceA - edge1Value;
    if (edge1Diff != 0.0f)
    {
        float scale = g_centerDistanceA / edge1Diff;
        outAx = (vertex->x - g_centerX) * scale + g_centerX;
        outAz = (vertex->z - g_centerZ) * scale + g_centerZ;
    }
    else
    {
        outAx = g_centerX;
        outAz = g_centerZ;
    }
    float edge2Value = g_edge2Line.nx * vertex->x + g_edge2Line.nz * vertex->z - g_edge2Line.offset;
    float outBx;
    float outBz;
    float edge2Diff = g_centerDistanceB - edge2Value;
    if (edge2Diff != 0.0f)
    {
        float scale = g_centerDistanceB / edge2Diff;
        outBx = (vertex->x - g_centerX) * scale + g_centerX;
        outBz = (vertex->z - g_centerZ) * scale + g_centerZ;
    }
    else
    {
        outBx = g_centerX;
        outBz = g_centerZ;
    }
    if ((g_projectionMode & 4) == 0)
    {
        if (g_edgeLengthScale != 0.0f)
        {
            float dx = refParticle->leftX - outAx;
            float dz = refParticle->leftZ - outAz;
            float dist = sqrt(dx * dx + dz * dz);
            vertex->v = dist * g_edgeLengthScale;
        }
        else
        {
            vertex->v = 0.0f;
        }
    }
    else
    {
        float dx = refParticle->rightX - outAx;
        float dz = refParticle->rightZ - outAz;
        float dist = sqrt(dx * dx + dz * dz);
        vertex->v = dist * g_edgeLengthScale;
    }
    float spanX = outAx - outBx;
    float spanZ = outAz - outBz;
    float denom = spanZ * spanZ + spanX * spanX;
    if (denom != 0.0f)
    {
        float dz = vertex->z - outAz;
        float dx = vertex->x - outAx;
        float uValue = sqrt((dx * dx + dz * dz) / denom);
        vertex->u = uValue;
    }
    else
    {
        vertex->u = 0.0f;
    }
}

void __fastcall FinishVertexUV(TRAIL_MESH_VERTEX *vertex, TRAIL_PARTICLE *, TRAIL_PARTICLE *)
{
    vertex->u = g_edge1Line.nx * vertex->x + g_edge1Line.nz * vertex->z - g_edge1Line.offset;
    vertex->v = g_lineA.nx * vertex->x + g_lineA.nz * vertex->z - g_lineA.offset;
}

byte __fastcall ClipPolygon(TRAIL_LINE *line)
{
    dword polygonVertexCount = g_polyCount;
    if (polygonVertexCount < 3)
        return 0;
    int flags = 0;
    for (dword i = 0; i < polygonVertexCount; ++i)
    {
        float vertexDistance = g_polyCur[i].z * line->nz;
        vertexDistance += g_polyCur[i].x * line->nx;
        vertexDistance -= line->offset;
        g_polyCur[i].dist = vertexDistance;
        if (vertexDistance <= 0.0f)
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
    for (dword j = 0; j < polygonVertexCount; ++j)
    {
        if (g_polyCur[j].flag)
        {
            TRAIL_CLIP_VERTEX *out = &g_polyOut[outCount++];
            out->x = g_polyCur[j].x;
            out->y = g_polyCur[j].y;
            out->z = g_polyCur[j].z;
        }
        dword nextIndex = next;
        if (nextIndex >= polygonVertexCount)
            nextIndex = 0;
        if (g_polyCur[j].flag != g_polyCur[nextIndex].flag)
        {
            float denom = g_polyCur[j].dist - g_polyCur[nextIndex].dist;
            if (denom == 0.0f)
            {
                g_polyOut[outCount].x = g_polyCur[j].x;
                g_polyOut[outCount].y = g_polyCur[j].y;
                g_polyOut[outCount].z = g_polyCur[j].z;
            }
            else
            {
                float edgeFraction = g_polyCur[j].dist / denom;
                g_polyOut[outCount].x = (g_polyCur[nextIndex].x - g_polyCur[j].x) * edgeFraction + g_polyCur[j].x;
                g_polyOut[outCount].y = (g_polyCur[nextIndex].y - g_polyCur[j].y) * edgeFraction + g_polyCur[j].y;
                g_polyOut[outCount].z = (g_polyCur[nextIndex].z - g_polyCur[j].z) * edgeFraction + g_polyCur[j].z;
            }
            ++outCount;
        }
        ++next;
    }
    TRAIL_CLIP_VERTEX *swapBuffer = g_polyCur;
    g_polyCur = g_polyOut;
    g_polyOut = swapBuffer;
    g_polyCount = outCount;
    return 1;
}
