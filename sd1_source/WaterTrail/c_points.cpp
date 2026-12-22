#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "WATER_TRAIL.h"

// ---- TRAIL_POINT ---------------------------------------------------------

TRAIL_POINT::TRAIL_POINT()
{
    active = 0;
    autoSize = 1;
    trailOffset = 0.8f;
    pointSize = 0.8f;
}

TRAIL_POINT::~TRAIL_POINT()
{
}

int TRAIL_POINT::Reset(int slotIndex, float px, float pz, float power, float sinv, float cosv, float size, float pAx,
                       float pAz)
{
    float sizeScale = size * 4.0f;
    age = 0.0f;
    float lifeValue = ((float)rand() * 2.4414809e-5f + 0.5f) * 0.7f;
    life = lifeValue;
    invLife = 1.0f / lifeValue;
    float velocity = ((0.7f - (float)rand() * 4.2725911e-5f) * sizeScale + 1.0f) * power;
    vx = velocity * sinv;
    vz = velocity * cosv;
    float lateralDistance = ((float)rand() * 3.0518511e-6f + 0.9f) * size * 0.9f;
    float sideXOffset = -(lateralDistance * cosv);
    float sideZOffset = lateralDistance * sinv;
    float targetX;
    float targetZ;
    if (slotIndex & 0x20)
    {
        targetX = sideXOffset + pAx - sinv * trailOffset * 0.35f;
        targetZ = sideZOffset + pAz - cosv * trailOffset * 0.35f;
    }
    else
    {
        targetX = pAx - sideXOffset - sinv * trailOffset * 0.35f;
        targetZ = pAz - sideZOffset - cosv * trailOffset * 0.35f;
    }
    float spawnBlend = (float)rand() * 9.5370342e-7f + (float)(slotIndex & 0x1F) * 0.03125f;
    x = (targetX - px) * spawnBlend + px;
    z = (targetZ - pz) * spawnBlend + pz;
    y = g_sea->WaveHeight(x, z);
    float rawSpeedScale = velocity * 10.0f;
    float speedScale = rawSpeedScale;
    if (rawSpeedScale <= 1.0f)
    {
        if (speedScale < 0.3f)
            speedScale = 0.3f;
    }
    else
    {
        speedScale = 1.0f;
    }
    if (autoSize)
        baseSize = sizeScale * 0.8f;
    float invBlend = 1.0f - spawnBlend;
    pointSize = (invBlend * 0.2f + 0.8f) * baseSize * speedScale;
    float opacityBase = ((float)rand() * 4.8829617e-5f + 0.2f) * speedScale;
    float opacityValue = opacityBase + opacityBase;
    opacity = opacityValue;
    if (opacityValue < 0.0f)
        opacity = 0.0f;
    if (opacity > 1.0f)
        opacity = 1.0f;
    arcHeight = (invBlend * 0.4f + 0.6f) * sizeScale * speedScale * 0.04f;
    int randValue = rand();
    active = 1;
    rotation = (float)randValue * 0.00019175345f;
    return randValue;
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

void TRAIL_POINT::Append(TRAIL_CORE_VERTEX *buffer, int *count, float alpha, float *color)
{
    if (!active)
        return;

    float progress = invLife * age;
    float brightness = (float)pow((double)(1.0f - progress), 0.5f) * opacity * alpha * 0.5f;
    int red = (int)(brightness * color[0]);
    int green = (int)(brightness * color[1]);
    int blue = (int)(brightness * color[2]);
    if (red > 255)
        red = 255;
    else if (red < 0)
        red = 0;
    if (green > 255)
        green = 255;
    else if (green < 0)
        green = 0;
    if (blue > 255)
        blue = 255;
    else if (blue < 0)
        blue = 0;

    int index = *count;
    TRAIL_CORE_VERTEX *vertex = &buffer[index];
    vertex->unk_00 = 0;
    vertex->diffuse = (blue | ((green | (red << 8)) << 8));
    vertex->unk_1C = 0;
    vertex->size = (progress + 1.0f) * 0.5f * pointSize;
    vertex->rotation = rotation;
    vertex->x = x;
    vertex->z = z;
    vertex->y = ((0.25f - (progress - 0.5f) * (progress - 0.5f)) * 4.0f - 0.5f) * arcHeight + y;
    *count = index + 1;
}

// ---- TRAIL_PARTICLE ------------------------------------------------------

TRAIL_PARTICLE::TRAIL_PARTICLE()
{
    prev = 0;
    next = 0;
    age = 0;
    life = 0.0f;
    radius = 0.0f;
    opacity = 0.0f;
    widthScale = 1.0f;
    timeScale = 1.0f;
}

TRAIL_PARTICLE::~TRAIL_PARTICLE()
{
}

void TRAIL_PARTICLE::Update(int delta)
{
    TRAIL_PARTICLE *cur = this;
    if (cur)
    {
        while (cur)
        {
            cur->age += delta;
            float agef = (float)cur->age;
            if (!(agef < cur->life))
            {
                TRAIL_PARTICLE *previousParticle = cur->prev;
                if (!previousParticle || (float)previousParticle->age >= previousParticle->life
                    || previousParticle == this)
                    break;
            }
            if (cur == this || !cur->next)
                cur->opacity = 0.0f;
            else
                cur->opacity = 1.0f - agef / cur->life;
            if (cur->opacity < 0.0f)
                cur->opacity = 0.0f;
            float fadeTime = agef * cur->fadeRate;
            float fadeSquared = fadeTime * fadeTime;
            cur->fadeIn = fadeSquared;
            if (cur->fadeIn > 1.0f)
                cur->fadeIn = 1.0f;
            float fadeInValue = cur->fadeIn;
            cur->opacity = fadeInValue * cur->opacity * 0.8f;
            float ribbonRadius = (float)pow((double)(agef / cur->life), 0.4f) * cur->radius + 0.005f;
            cur->leftX = cur->x - ribbonRadius * cur->dirCos;
            cur->leftZ = cur->z + ribbonRadius * cur->dirSin;
            cur->rightX = cur->x + ribbonRadius * cur->dirCos;
            cur->rightZ = cur->z - ribbonRadius * cur->dirSin;
            cur = cur->next;
        }
        if (!cur)
            return;
        while (cur)
        {
            TRAIL_PARTICLE *previous = cur->prev;
            if (previous)
                previous->next = 0;
            cur->prev = 0;
            cur = cur->next;
        }
    }
}

void TRAIL_PARTICLE::Render(SERVICE *renderer, float alpha, float *color)
{
    if (!g_seaObject)
        return;
    g_colorPtr = color;
    if (alpha <= 0.01f)
        return;
    if (color[0] + color[1] + color[2] < 5.0f)
        return;

    float minX = leftX;
    float maxX = leftX;
    float minZ = leftZ;
    float maxZ = leftZ;
    TRAIL_PARTICLE *tail = 0;
    for (TRAIL_PARTICLE *particle = this; particle; particle = particle->next)
    {
        particle->opacity *= alpha;
        if (minX > particle->leftX)
            minX = particle->leftX;
        if (maxX < particle->leftX)
            maxX = particle->leftX;
        if (minZ > particle->leftZ)
            minZ = particle->leftZ;
        if (maxZ < particle->leftZ)
            maxZ = particle->leftZ;
        if (minX > particle->rightX)
            minX = particle->rightX;
        if (maxX < particle->rightX)
            maxX = particle->rightX;
        if (minZ > particle->rightZ)
            minZ = particle->rightZ;
        if (maxZ < particle->rightZ)
            maxZ = particle->rightZ;
        tail = particle;
    }

    TRAIL_SEA_MESH *mesh = (TRAIL_SEA_MESH *)g_seaObject->m_mesh;
    g_renderDesc.candidateCount = 0;
    TRAIL_MESH_VERTEX *vertices = mesh->vertices;
    TRAIL_FACE *faces = mesh->faces;
    int faceCount = mesh->faceCount;
    if (faceCount > 0)
    {
        int *candidate = g_candidates;
        for (int i = 0; i < faceCount; ++i)
        {
            TRAIL_MESH_VERTEX *vertex0 = &vertices[faces[i].index0];
            TRAIL_MESH_VERTEX *vertex1 = &vertices[faces[i].index1];
            TRAIL_MESH_VERTEX *vertex2 = &vertices[faces[i].index2];
            if ((vertex0->x >= minX || vertex1->x >= minX || vertex2->x >= minX)
                && (vertex0->x <= maxX || vertex1->x <= maxX || vertex2->x <= maxX)
                && (vertex0->z >= minZ || vertex1->z >= minZ || vertex2->z >= minZ)
                && (maxZ >= vertex0->z || maxZ >= vertex1->z || maxZ >= vertex2->z))
            {
                *candidate = i;
                g_renderDesc.candidateCount++;
                ++candidate;
                if (candidate >= (int *)&g_centerDistanceB)
                    break;
            }
        }
    }
    if (g_renderDesc.candidateCount == 0)
        return;

    if (g_trailTexture == -1)
    {
        g_trailTexture = (int)renderer->LoadTextureResource((dword)g_trailTextureName);
        for (int i = 0; i < 2048; ++i)
        {
            g_indices[i].i0 = 3 * i;
            g_indices[i].i1 = 3 * i + 1;
            g_indices[i].i2 = 3 * i + 2;
            g_indices[i].texture = g_trailTexture;
        }
        g_renderDesc.unk_14 = 0xFFFFFFFF;
        g_renderDesc.unk_18 = 0xFFFFFFFF;
        memset(g_renderDesc.matrix, 0, sizeof(g_renderDesc.matrix));
        g_renderDesc.unk_00 = 0;
        g_renderDesc.triangleCount = 0;
        g_renderDesc.vertexCount = 0;
        g_renderDesc.indices = g_indices;
        g_renderDesc.vertices = &g_renderTriangles[0].vertices[0];
        g_renderDesc.matrix[0] = 1.0f;
        g_renderDesc.matrix[5] = 1.0f;
        g_renderDesc.matrix[10] = 1.0f;
        g_renderDesc.matrix[15] = 1.0f;
    }
    renderer->ApplyTransform((dword)g_renderDesc.matrix);

    TRAIL_PARTICLE *current = tail;
    while (current->prev)
    {
        TRAIL_PARTICLE *previous = current->prev;
        int stripCount = BuildStrip(previous, current, vertices, faces, this->heightOffset);
        if (stripCount != 0)
        {
            g_renderDesc.triangleCount = stripCount;
            g_renderDesc.vertexCount = stripCount * 3;
            renderer->DrawMesh((dword)&g_renderDesc);
        }
        current = previous;
    }
}

// ---- BuildStrip ----------------------------------------------------------

#pragma optimize("y", off)

int __fastcall BuildStrip(TRAIL_PARTICLE *prevParticle, TRAIL_PARTICLE *currParticle, TRAIL_MESH_VERTEX *vertices,
                          TRAIL_FACE *faces, float heightOffset)
{
    float alphaDiff = currParticle->opacity - prevParticle->opacity;

    g_lineB.nx = currParticle->dirSin;
    g_lineB.nz = currParticle->dirCos;
    g_lineA.nx = -prevParticle->dirSin;
    g_lineA.nz = -prevParticle->dirCos;
    g_lineA.d = g_lineA.nz * prevParticle->z + g_lineA.nx * prevParticle->x;
    g_lineB.d = g_lineB.nz * currParticle->z + g_lineB.nx * currParticle->x;

    float edge1Dz = currParticle->leftZ - prevParticle->leftZ;
    float edge1NegDz = -edge1Dz;
    g_edge1Line.nz = currParticle->leftX - prevParticle->leftX;
    float edge1InvLen = 1.0f / sqrt(g_edge1Line.nz * g_edge1Line.nz + edge1NegDz * edge1NegDz);
    g_edge1Line.nx = edge1NegDz * edge1InvLen;
    g_edge1Line.nz *= edge1InvLen;
    g_edge1Line.d = g_edge1Line.nx * prevParticle->leftX + g_edge1Line.nz * prevParticle->leftZ;

    float edge2Dz = currParticle->rightZ - prevParticle->rightZ;
    float edge2NegDx = -(currParticle->rightX - prevParticle->rightX);
    g_edge2Line.nz = edge2NegDx;
    float edge2InvLen = 1.0f / sqrt(edge2NegDx * g_edge2Line.nz + edge2Dz * edge2Dz);
    g_edge2Line.nx = edge2Dz * edge2InvLen;
    g_edge2Line.nz = g_edge2Line.nz * edge2InvLen;
    g_edge2Line.d = g_edge2Line.nz * prevParticle->rightZ + g_edge2Line.nx * prevParticle->rightX;

    float lineCross = g_lineB.nz * g_lineA.nx - g_lineB.nx * g_lineA.nz;
    if (fabsf(lineCross) > 0.0000099999997f)
    {
        float invCross = 1.0f / lineCross;
        g_projectionMode = 1;
        g_centerX = (g_lineB.nz * g_lineA.d - g_lineB.d * g_lineA.nz) * invCross;
        g_centerZ = (g_lineB.d * g_lineA.nx - g_lineB.nx * g_lineA.d) * invCross;
        g_centerDistanceA = g_edge1Line.nx * g_centerX + g_edge1Line.nz * g_centerZ - g_edge1Line.d;
        g_centerDistanceB = g_edge2Line.nx * g_centerX + g_edge2Line.nz * g_centerZ - g_edge2Line.d;
        float dx = prevParticle->leftX - currParticle->leftX;
        float dz = prevParticle->leftZ - currParticle->leftZ;
        float len2 = dx * dx + dz * dz;
        if (len2 != 0.0f)
        {
            g_edgeLengthScale = 1.0f / sqrt(len2);
        }
        else
        {
            dx = prevParticle->rightX - currParticle->rightX;
            dz = prevParticle->rightZ - currParticle->rightZ;
            g_projectionMode = 5;
            len2 = dx * dx + dz * dz;
            g_edgeLengthScale = len2;
            if (len2 != 0.0f)
                g_edgeLengthScale = 1.0f / sqrt(len2);
            else
                g_projectionMode = 1;
        }
    }
    else
    {
        float edgeCross = g_edge2Line.nz * g_edge1Line.nx - g_edge2Line.nx * g_edge1Line.nz;
        if (fabsf(edgeCross) > 0.0000099999997f)
        {
            float invCross = 1.0f / edgeCross;
            g_projectionMode = 0;
            g_centerX = (g_edge2Line.nz * g_edge1Line.d - g_edge2Line.d * g_edge1Line.nz) * invCross;
            g_centerZ = (g_edge2Line.d * g_edge1Line.nx - g_edge2Line.nx * g_edge1Line.d) * invCross;
            g_centerDistanceA = g_lineA.nx * g_centerX + g_lineA.nz * g_centerZ - g_lineA.d;
            g_centerDistanceB = g_lineB.nx * g_centerX + g_lineB.nz * g_centerZ - g_lineB.d;
            float dx = prevParticle->leftX - prevParticle->rightX;
            float dz = prevParticle->leftZ - prevParticle->rightZ;
            float len2 = dx * dx + dz * dz;
            if (len2 != 0.0f)
            {
                g_edgeLengthScale = 1.0f / sqrt(len2);
            }
            else
            {
                dx = currParticle->leftX - currParticle->rightX;
                dz = currParticle->leftZ - currParticle->rightZ;
                g_projectionMode = 4;
                len2 = dx * dx + dz * dz;
                g_edgeLengthScale = len2;
                if (len2 != 0.0f)
                    g_edgeLengthScale = 1.0f / sqrt(len2);
                else
                    g_projectionMode = 0;
            }
        }
        else
        {
            g_projectionMode = 2;
        }
    }

    int outCount = 0;
    int candidateIndex = 0;
    int *candidatePtr = g_candidates;
    if (g_renderDesc.candidateCount <= 0)
        return 0;
    while (candidateIndex < (int)g_renderDesc.candidateCount)
    {
        if (outCount >= 2048)
            break;
        g_polyCount = 3;
        TRAIL_FACE *face = &faces[*candidatePtr];
        TRAIL_MESH_VERTEX *sourceVertex0 = &vertices[face->index0];
        TRAIL_MESH_VERTEX *sourceVertex1 = &vertices[face->index1];
        TRAIL_MESH_VERTEX *sourceVertex2 = &vertices[face->index2];
        g_polyCur[0].x = sourceVertex0->x;
        g_polyCur[0].y = sourceVertex0->y;
        g_polyCur[0].z = sourceVertex0->z;
        g_polyCur[1].x = sourceVertex1->x;
        g_polyCur[1].y = sourceVertex1->y;
        g_polyCur[1].z = sourceVertex1->z;
        g_polyCur[2].x = sourceVertex2->x;
        g_polyCur[2].y = sourceVertex2->y;
        g_polyCur[2].z = sourceVertex2->z;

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
            int outVertexCount = 0;
            for (int i = 0; i < 3; ++i)
            {
                int nextIndex = (i + 1 < 3) ? i + 1 : 0;
                if (g_polyCur[i].flag)
                {
                    g_polyOut[outVertexCount].CopyXYZ(g_polyCur[i]);
                    ++outVertexCount;
                }
                if (g_polyCur[i].flag != g_polyCur[nextIndex].flag)
                {
                    IntersectClipVertices(&g_polyCur[i], &g_polyCur[nextIndex], &g_polyOut[outVertexCount]);
                    ++outVertexCount;
                }
            }
            TRAIL_CLIP_VERTEX *swapBuffer = g_polyCur;
            g_polyCur = g_polyOut;
            g_polyOut = swapBuffer;
            g_polyCount = outVertexCount;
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
            int lastIndex = g_renderDesc.candidateCount - 1;
            g_renderDesc.candidateCount = lastIndex;
            *candidatePtr = g_candidates[lastIndex];
            --candidateIndex;
            --candidatePtr;
        }

        int polyCount = g_polyCount;
        if (polyCount > 2)
        {
            for (int k = 2; k < polyCount; ++k)
            {
                if (outCount >= 2048)
                    break;
                TRAIL_TRIANGLE_RECORD *rec = &g_renderTriangles[outCount];
                TRAIL_MESH_VERTEX *vertex0 = &rec->vertices[0];
                TRAIL_MESH_VERTEX *vertex1 = &rec->vertices[1];
                TRAIL_MESH_VERTEX *vertex2 = &rec->vertices[2];
                TRAIL_CLIP_VERTEX *clip0 = &g_polyCur[0];
                TRAIL_CLIP_VERTEX *clip1 = &g_polyCur[k - 1];
                TRAIL_CLIP_VERTEX *clip2 = &g_polyCur[k];

                vertex0->specular = 0xFF000000;
                vertex0->x = clip0->x;
                vertex0->y = clip0->y + heightOffset;
                vertex0->z = clip0->z;
                if ((g_projectionMode & ~4) == 0)
                {
                    float outAx, outAz, outBx, outBz;
                    ProjectVertexToLines(vertex0, &outAx, &outAz, &outBx, &outBz, &g_lineA, &g_lineB);
                    if ((g_projectionMode & 4) == 0)
                    {
                        if (g_edgeLengthScale != 0.0f)
                        {
                            float dx = prevParticle->leftX - outAx;
                            float dz = prevParticle->leftZ - outAz;
                            vertex0->u = sqrt(dx * dx + dz * dz) * g_edgeLengthScale;
                        }
                        else
                        {
                            vertex0->u = 0.0f;
                        }
                    }
                    else
                    {
                        float dx = currParticle->leftX - outAx;
                        float dz = currParticle->leftZ - outAz;
                        vertex0->u = sqrt(dx * dx + dz * dz) * g_edgeLengthScale;
                    }
                    float spanZ = outAz - outBz;
                    float spanX = outAx - outBx;
                    float denom = spanZ * spanZ + spanX * spanX;
                    if (denom == 0.0f)
                    {
                        vertex0->v = 0.0f;
                    }
                    else
                    {
                        float dz = vertex0->z - outAz;
                        float dx = vertex0->x - outAx;
                        vertex0->v = sqrt((dx * dx + dz * dz) / denom);
                    }
                }
                else if ((g_projectionMode & ~4) == 1)
                {
                    ProjectVertexToEdges(vertex0, prevParticle, currParticle);
                }
                else
                {
                    vertex0->u = g_edge1Line.Eval(vertex0->x, vertex0->z);
                    vertex0->v = g_lineA.Eval(vertex0->x, vertex0->z);
                }
                {
                    float alphaValue = alphaDiff * vertex0->v + prevParticle->opacity;
                    int red = (int)(alphaValue * g_colorPtr[0]);
                    int green = (int)(alphaValue * g_colorPtr[1]);
                    int blue = (int)(alphaValue * g_colorPtr[2]);
                    vertex0->diffuse = (blue | ((green | (red << 8)) << 8));
                }

                vertex1->specular = 0xFF000000;
                vertex1->x = clip1->x;
                vertex1->y = clip1->y + heightOffset;
                vertex1->z = clip1->z;
                if ((g_projectionMode & ~4) == 0)
                {
                    float outAx, outAz, outBx, outBz;
                    ProjectVertexToLines(vertex1, &outAx, &outAz, &outBx, &outBz, &g_lineA, &g_lineB);
                    if ((g_projectionMode & 4) == 0)
                    {
                        if (g_edgeLengthScale != 0.0f)
                        {
                            float dx = prevParticle->leftX - outAx;
                            float dz = prevParticle->leftZ - outAz;
                            vertex1->u = sqrt(dx * dx + dz * dz) * g_edgeLengthScale;
                        }
                        else
                        {
                            vertex1->u = 0.0f;
                        }
                    }
                    else
                    {
                        float dx = currParticle->leftX - outAx;
                        float dz = currParticle->leftZ - outAz;
                        vertex1->u = sqrt(dx * dx + dz * dz) * g_edgeLengthScale;
                    }
                    float spanZ = outAz - outBz;
                    float spanX = outAx - outBx;
                    float denom = spanZ * spanZ + spanX * spanX;
                    if (denom == 0.0f)
                    {
                        vertex1->v = 0.0f;
                    }
                    else
                    {
                        float dz = vertex1->z - outAz;
                        float dx = vertex1->x - outAx;
                        vertex1->v = sqrt((dx * dx + dz * dz) / denom);
                    }
                }
                else if ((g_projectionMode & ~4) == 1)
                {
                    ProjectVertexToEdges(vertex1, prevParticle, currParticle);
                }
                else
                {
                    FinishVertexUV(vertex1, prevParticle, currParticle);
                }
                {
                    float alphaValue = alphaDiff * vertex1->v + prevParticle->opacity;
                    int red = (int)(alphaValue * g_colorPtr[0]);
                    int green = (int)(alphaValue * g_colorPtr[1]);
                    int blue = (int)(alphaValue * g_colorPtr[2]);
                    vertex1->diffuse = (blue | ((green | (red << 8)) << 8));
                }

                vertex2->specular = 0xFF000000;
                vertex2->x = clip2->x;
                vertex2->y = clip2->y + heightOffset;
                vertex2->z = clip2->z;
                if ((g_projectionMode & ~4) == 0)
                {
                    float outAx, outAz, outBx, outBz;
                    ProjectVertexToLines(vertex2, &outAx, &outAz, &outBx, &outBz, &g_lineA, &g_lineB);
                    if ((g_projectionMode & 4) == 0)
                    {
                        if (g_edgeLengthScale != 0.0f)
                        {
                            float dx = prevParticle->leftX - outAx;
                            float dz = prevParticle->leftZ - outAz;
                            vertex2->u = sqrt(dx * dx + dz * dz) * g_edgeLengthScale;
                        }
                        else
                        {
                            vertex2->u = 0.0f;
                        }
                    }
                    else
                    {
                        float dx = currParticle->leftX - outAx;
                        float dz = currParticle->leftZ - outAz;
                        vertex2->u = sqrt(dx * dx + dz * dz) * g_edgeLengthScale;
                    }
                    float spanZ = outAz - outBz;
                    float spanX = outAx - outBx;
                    float denom = spanZ * spanZ + spanX * spanX;
                    if (denom == 0.0f)
                    {
                        vertex2->v = 0.0f;
                    }
                    else
                    {
                        float dz = vertex2->z - outAz;
                        float dx = vertex2->x - outAx;
                        vertex2->v = sqrt((dx * dx + dz * dz) / denom);
                    }
                }
                else if ((g_projectionMode & ~4) == 1)
                {
                    ProjectVertexToEdges(vertex2, prevParticle, currParticle);
                }
                else
                {
                    FinishVertexUV(vertex2, prevParticle, currParticle);
                }
                {
                    float alphaValue = alphaDiff * vertex2->v + prevParticle->opacity;
                    int red = (int)(alphaValue * g_colorPtr[0]);
                    int green = (int)(alphaValue * g_colorPtr[1]);
                    int blue = (int)(alphaValue * g_colorPtr[2]);
                    vertex2->diffuse = (blue | ((green | (red << 8)) << 8));
                }
                ++outCount;
            }
        }
        ++candidateIndex;
        ++candidatePtr;
    }
    return outCount;
}

#pragma optimize("y", on)
