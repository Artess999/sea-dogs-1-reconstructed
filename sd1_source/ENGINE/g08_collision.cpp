#include <windows.h>
#include "g_view.h"
#include <math.h>
#include "g08_geometry.h"
#include "g09_layer.h"

// Canonical owners for shared core objects:
//   0x77DD28  G01 g_server (SERVER; 0x421D90 is G02 ENGINE_SERVER::GetCoreIndex)
//   0x7C55DC  G01 g_layerList (LAYER*[0x400]; 0x4125C0 is G09 LAYER::GetEntity)
class ENGINE_ENTITY;

extern SERVER g_server;  // 0x77DD28 (G01)

// Global collision query workspace (reference 0x439E20).
CollisionQueryState g_collisionQuery;

static void ClipPolygonAgainstPlane(float poly[64][3], int *polyCount, const float *normal, float planeDist,
                                    float width)
{
    int vertexCount = *polyCount;
    int pos = 0;
    int neg = 0;
    int i;

    for (i = 0; i < vertexCount; ++i)
    {
        float pointDistance = poly[i][0] * normal[0] + poly[i][1] * normal[1] + poly[i][2] * normal[2] - planeDist;
        if (pointDistance > 0.0)
            ++pos;
        if (pointDistance + width < 0.0)
            ++neg;
    }
    if (pos == vertexCount || neg == vertexCount)
    {
        *polyCount = 0;
        return;
    }
    if (pos + neg == 0)
        return;

    float tmp[64][3];
    int outputCount = 0;
    for (i = 0; i < vertexCount; ++i)
    {
        int j = (i + 1 == vertexCount) ? 0 : (i + 1);
        tmp[outputCount][0] = poly[i][0];
        tmp[outputCount][1] = poly[i][1];
        tmp[outputCount][2] = poly[i][2];
        ++outputCount;

        float dA = poly[i][0] * normal[0] + poly[i][1] * normal[1] + poly[i][2] * normal[2] - planeDist;
        float dB = poly[j][0] * normal[0] + poly[j][1] * normal[1] + poly[j][2] * normal[2] - planeDist;
        double denom = (double)dA - (double)dB;

        if ((dA > 0.0 && dB + width < 0.0) || (dB > 0.0 && dA + width < 0.0))
        {
            double firstFraction = fabs((double)dA / denom);
            double widthFraction = fabs(((double)dA + (double)width) / denom);
            float p0[3];
            float pw[3];
            int axis;
            for (axis = 0; axis < 3; ++axis)
            {
                double diff = (double)poly[j][axis] - (double)poly[i][axis];
                p0[axis] = (float)(poly[i][axis] + diff * firstFraction);
                pw[axis] = (float)(poly[i][axis] + diff * widthFraction);
            }
            if (dA <= 0.0)
            {
                tmp[outputCount][0] = pw[0];
                tmp[outputCount][1] = pw[1];
                tmp[outputCount][2] = pw[2];
                ++outputCount;
                tmp[outputCount][0] = p0[0];
                tmp[outputCount][1] = p0[1];
                tmp[outputCount][2] = p0[2];
                ++outputCount;
            }
            else
            {
                tmp[outputCount][0] = p0[0];
                tmp[outputCount][1] = p0[1];
                tmp[outputCount][2] = p0[2];
                ++outputCount;
                tmp[outputCount][0] = pw[0];
                tmp[outputCount][1] = pw[1];
                tmp[outputCount][2] = pw[2];
                ++outputCount;
            }
        }
        else if (dA * dB < 0.0)
        {
            double fraction = fabs((double)dA / denom);
            int axis;
            for (axis = 0; axis < 3; ++axis)
                tmp[outputCount][axis] =
                    (float)(poly[i][axis] + ((double)poly[j][axis] - (double)poly[i][axis]) * fraction);
            ++outputCount;
        }
        else if ((dA + width) * (dB + width) < 0.0)
        {
            double fraction = fabs(((double)dA + (double)width) / denom);
            int axis;
            for (axis = 0; axis < 3; ++axis)
                tmp[outputCount][axis] =
                    (float)(poly[i][axis] + ((double)poly[j][axis] - (double)poly[i][axis]) * fraction);
            ++outputCount;
        }
    }

    int writeIndex = 0;
    for (i = 0; i < outputCount; ++i)
    {
        float pointDistance = tmp[i][0] * normal[0] + tmp[i][1] * normal[1] + tmp[i][2] * normal[2] - planeDist;
        if (pointDistance > 0.00001 || pointDistance + width < -0.00001)
            continue;
        poly[writeIndex][0] = tmp[i][0];
        poly[writeIndex][1] = tmp[i][1];
        poly[writeIndex][2] = tmp[i][2];
        ++writeIndex;
    }
    *polyCount = writeIndex;
}

void *CollisionWorld::TestObject(CollisionObject *obj)
{
    float dx = g_collisionQuery.m_origin[0] - obj->m_position[0];
    float dy = g_collisionQuery.m_origin[1] - obj->m_position[1];
    float dz = g_collisionQuery.m_origin[2] - obj->m_position[2];

    g_collisionQuery.m_transformedOrigin[0] =
        dx * obj->m_rotation[0][0] + dy * obj->m_rotation[0][1] + dz * obj->m_rotation[0][2];
    g_collisionQuery.m_transformedOrigin[1] =
        dx * obj->m_rotation[1][0] + dy * obj->m_rotation[1][1] + dz * obj->m_rotation[1][2];
    g_collisionQuery.m_transformedOrigin[2] =
        dx * obj->m_rotation[2][0] + dy * obj->m_rotation[2][1] + dz * obj->m_rotation[2][2];

    for (int k = 0; k < 3; ++k)
    {
        const float *row = (k == 0)   ? g_collisionQuery.m_rotRow0
                           : (k == 1) ? g_collisionQuery.m_rotRow1
                                      : g_collisionQuery.m_rotRow2;
        for (int j = 0; j < 3; ++j)
        {
            g_collisionQuery.m_planes[k][j] =
                row[0] * obj->m_rotation[j][0] + row[1] * obj->m_rotation[j][1] + row[2] * obj->m_rotation[j][2];
        }
    }

    float planeDist[3];
    planeDist[0] = (g_collisionQuery.m_corner0[0] - obj->m_position[0]) * g_collisionQuery.m_rotRow0[0]
                   + (g_collisionQuery.m_corner0[1] - obj->m_position[1]) * g_collisionQuery.m_rotRow0[1]
                   + (g_collisionQuery.m_corner0[2] - obj->m_position[2]) * g_collisionQuery.m_rotRow0[2];
    planeDist[1] = (g_collisionQuery.m_corner1[0] - obj->m_position[0]) * g_collisionQuery.m_rotRow1[0]
                   + (g_collisionQuery.m_corner1[1] - obj->m_position[1]) * g_collisionQuery.m_rotRow1[1]
                   + (g_collisionQuery.m_corner1[2] - obj->m_position[2]) * g_collisionQuery.m_rotRow1[2];
    planeDist[2] = (g_collisionQuery.m_corner2[0] - obj->m_position[0]) * g_collisionQuery.m_rotRow2[0]
                   + (g_collisionQuery.m_corner2[1] - obj->m_position[1]) * g_collisionQuery.m_rotRow2[1]
                   + (g_collisionQuery.m_corner2[2] - obj->m_position[2]) * g_collisionQuery.m_rotRow2[2];

    int sectorIndex = obj->m_sectorIndex;
    if (sectorIndex == -1)
        return 0;

    CollisionSector *sector = &m_sectors[sectorIndex];
    g_collisionQuery.m_meshTable = sector->m_meshTable->m_meshes;
    CollisionNode *root = sector->m_rootNode;
    if (!root)
        return (g_collisionQuery.m_hitCount > 0) ? (void *)&g_collisionQuery.m_hits[0] : 0;

    int stackIndex = -1;
    CollisionNode *nodeStack[0x100];
    CollisionNode *current = root;

    while (current)
    {
        float planeDistance = g_collisionQuery.m_transformedOrigin[0] * current->m_plane[0]
                              + g_collisionQuery.m_transformedOrigin[1] * current->m_plane[1]
                              + g_collisionQuery.m_transformedOrigin[2] * current->m_plane[2] - current->m_planeDist;
        float absDistance = (float)fabs(planeDistance);

        if (absDistance < g_collisionQuery.m_tolerance && g_collisionQuery.m_hitCount != 0x400)
        {
            int facePos = 0;
            while (1)
            {
                dword faceRef = current->m_faces[facePos];
                int skipFace = 0;

                if (g_collisionQuery.m_scanStart > g_collisionQuery.m_hitCount)
                {
                    skipFace = 1;
                }
                else
                {
                    for (int hitIndex = g_collisionQuery.m_scanStart; hitIndex < g_collisionQuery.m_hitCount;
                         ++hitIndex)
                    {
                        if (g_collisionQuery.m_hits[hitIndex].m_faceIndex == (faceRef & 0x7FFFFFFF))
                        {
                            skipFace = 1;
                            break;
                        }
                    }
                }

                if (!skipFace)
                {
                    CollisionMesh *mesh = g_collisionQuery.m_meshTable[(faceRef >> 16) & 0x7FFF];
                    unsigned short *indices = mesh->IndexArray();
                    int triBase = (int)(faceRef & 0xFFFF) * 3;
                    CollisionMeshVertex *vertex0 = mesh->VertexAt(indices[triBase + 0]);
                    CollisionMeshVertex *vertex1 = mesh->VertexAt(indices[triBase + 1]);
                    CollisionMeshVertex *vertex2 = mesh->VertexAt(indices[triBase + 2]);

                    float poly[64][3];
                    poly[0][0] = vertex0->x;
                    poly[0][1] = vertex0->y;
                    poly[0][2] = vertex0->z;
                    poly[1][0] = vertex1->x;
                    poly[1][1] = vertex1->y;
                    poly[1][2] = vertex1->z;
                    poly[2][0] = vertex2->x;
                    poly[2][1] = vertex2->y;
                    poly[2][2] = vertex2->z;

                    int reject = 0;
                    for (int k = 0; k < 3; ++k)
                    {
                        int pos = 0;
                        int neg = 0;
                        for (int vertexIndex = 0; vertexIndex < 3; ++vertexIndex)
                        {
                            float vertexDistance = poly[vertexIndex][0] * g_collisionQuery.m_planes[k][0]
                                                   + poly[vertexIndex][1] * g_collisionQuery.m_planes[k][1]
                                                   + poly[vertexIndex][2] * g_collisionQuery.m_planes[k][2]
                                                   - planeDist[k];
                            if (vertexDistance > 0.0)
                                ++pos;
                            if (vertexDistance + g_collisionQuery.m_slabWidth[k] < 0.0)
                                ++neg;
                        }
                        if (pos == 3 || neg == 3)
                        {
                            reject = 1;
                            break;
                        }
                    }

                    int polyCount = 3;
                    if (!reject)
                    {
                        for (int k = 0; k < 3; ++k)
                        {
                            ClipPolygonAgainstPlane(poly, &polyCount, g_collisionQuery.m_planes[k], planeDist[k],
                                                    g_collisionQuery.m_slabWidth[k]);
                            if (polyCount <= 0)
                                break;
                        }
                    }

                    if (!reject && polyCount > 0)
                    {
                        int count = g_collisionQuery.m_hitCount;
                        g_collisionQuery.m_hits[count].m_objectId = obj->m_id;
                        g_collisionQuery.m_hits[count].m_faceIndex = faceRef & 0x7FFFFFFF;
                        g_collisionQuery.m_hitCount = count + 1;
                        if ((g_collisionQuery.m_flags & 4) != 0)
                            return (void *)&g_collisionQuery.m_hits[0];
                    }
                }

                if ((faceRef & 0x80000000) != 0)
                    break;
                ++facePos;
                if (g_collisionQuery.m_hitCount >= 0x400)
                    break;
            }
        }

        if (absDistance >= g_collisionQuery.m_tolerance)
        {
            if (planeDistance < 0.0)
                current = current->m_left;
            else
                current = current->m_right;
        }
        else
        {
            if (current->m_right)
            {
                ++stackIndex;
                nodeStack[stackIndex] = current->m_right;
            }
            current = current->m_left;
        }

        while (!current && stackIndex >= 0)
        {
            current = nodeStack[stackIndex];
            --stackIndex;
        }
    }

    return (g_collisionQuery.m_hitCount > 0) ? (void *)&g_collisionQuery.m_hits[0] : 0;
}

void *CollisionWorld::Query(int layerHandle, float *origin, float *angles, float *extents, int *outCount, int flags,
                            int *handles)
{
    ENGINE_SERVER *server = ViewAs<ENGINE_SERVER>(&g_server);
    int layerIndex = server->GetCoreIndex(layerHandle);
    if (layerIndex < 0)
        return 0;

    g_collisionQuery.m_hitCount = 0;
    g_collisionQuery.m_scanStart = 0;

    float ex = extents[0];
    float ey = extents[1];
    float ez = extents[2];
    g_collisionQuery.m_tolerance = (float)sqrt(ex * ex + ey * ey + ez * ez);

    float cy = (float)cos(angles[1]);
    float sy = (float)sin(angles[1]);
    float cx = (float)cos(angles[0]);
    float sx = (float)sin(angles[0]);
    float cz = (float)cos(angles[2]);
    float sz = (float)sin(angles[2]);

    float r00 = sz * sx * sy + cz * cy;
    float r01 = sz * cx;
    float r02 = sz * sx * cy - cz * sy;
    float r10 = cz * sx * sy - sz * cy;
    float r11 = cz * cx;
    float r12 = cz * sx * cy + sz * sy;
    float r20 = cx * sy;
    float r21 = -sx;
    float r22 = cx * cy;

    g_collisionQuery.m_origin[0] = origin[0];
    g_collisionQuery.m_origin[1] = origin[1];
    g_collisionQuery.m_origin[2] = origin[2];

    g_collisionQuery.m_corner0[0] = origin[0] + r00 * extents[0];
    g_collisionQuery.m_corner0[1] = origin[1] + r01 * extents[0];
    g_collisionQuery.m_corner0[2] = origin[2] + r02 * extents[0];

    g_collisionQuery.m_corner1[0] = origin[0] + r10 * extents[1];
    g_collisionQuery.m_corner1[1] = origin[1] + r11 * extents[1];
    g_collisionQuery.m_corner1[2] = origin[2] + r12 * extents[1];

    g_collisionQuery.m_corner2[0] = origin[0] + r20 * extents[2];
    g_collisionQuery.m_corner2[1] = origin[1] + r21 * extents[2];
    g_collisionQuery.m_corner2[2] = origin[2] + r22 * extents[2];

    g_collisionQuery.m_rotRow0[0] = r00;
    g_collisionQuery.m_rotRow0[1] = r01;
    g_collisionQuery.m_rotRow0[2] = r02;
    g_collisionQuery.m_rotRow1[0] = r10;
    g_collisionQuery.m_rotRow1[1] = r11;
    g_collisionQuery.m_rotRow1[2] = r12;
    g_collisionQuery.m_rotRow2[0] = r20;
    g_collisionQuery.m_rotRow2[1] = r21;
    g_collisionQuery.m_rotRow2[2] = r22;

    g_collisionQuery.m_slabWidth[0] = extents[0] + extents[0];
    g_collisionQuery.m_slabWidth[1] = extents[1] + extents[1];
    g_collisionQuery.m_slabWidth[2] = extents[2] + extents[2];
    g_collisionQuery.m_flags = flags;

    int filterStartIndex = 0;
    int extraFilterStart = 0;
    if ((flags & 0x18) != 0 && (flags & 3) != 3)
    {
        if (handles[0] != -1)
        {
            int *handleCursor = handles;
            do
            {
                ++handleCursor;
                ++filterStartIndex;
            } while (*handleCursor != -1);
        }
        extraFilterStart = ++filterStartIndex;
    }

    if ((flags & 3) == 1)
    {
        for (int *handleCursor = handles; *handleCursor != -1; ++handleCursor)
        {
            LAYER *layer = g_server.m_layerPtrs[layerIndex];
            ENGINE_ENTITY *entity = layer->GetEntity(*handleCursor);
            CollisionObject *obj = (CollisionObject *)entity;
            if (obj)
            {
                float ddx = obj->m_position[0] - origin[0];
                float ddy = obj->m_position[1] - origin[1];
                float ddz = obj->m_position[2] - origin[2];
                float radius = g_collisionQuery.m_tolerance + obj->m_radius;
                if (ddx * ddx + ddy * ddy + ddz * ddz <= radius * radius)
                {
                    TestObject(obj);
                    if ((flags & 4) != 0 && g_collisionQuery.m_hitCount > 0)
                        return (void *)&g_collisionQuery.m_hits[0];
                }
            }
        }
    }
    else
    {
        LAYER *layer = g_server.m_layerPtrs[layerIndex];
        for (int objIndex = 0; objIndex < layer->m_entityCount; ++objIndex)
        {
            CollisionObject *obj = (CollisionObject *)layer->m_entities[objIndex];
            if ((obj->m_flags & 8) == 0)
                continue;

            if ((flags & 3) != 3)
            {
                int foundIndex = 0;
                int handle = handles[0];
                if ((flags & 3) == 0)
                {
                    if (handle != -1)
                    {
                        int *handleCursor = handles;
                        while (1)
                        {
                            if (obj->m_filterIdB == (dword)handle)
                                break;
                            handle = handleCursor[1];
                            ++handleCursor;
                            ++foundIndex;
                            if (handle == -1)
                                break;
                        }
                    }
                }
                else
                {
                    if (handle != -1)
                    {
                        int *handleCursor = handles;
                        while (1)
                        {
                            if (obj->m_filterIdC == (dword)handle)
                                break;
                            handle = handleCursor[1];
                            ++handleCursor;
                            ++foundIndex;
                            if (handle == -1)
                                break;
                        }
                    }
                }
                if (handles[foundIndex] == -1)
                {
                    filterStartIndex = extraFilterStart;
                    continue;
                }
                filterStartIndex = extraFilterStart;
            }

            if ((flags & 0x18) != 0)
            {
                int filterIndex = filterStartIndex;
                int kind = flags & 0x18;
                int handle = handles[filterIndex];
                if (handle != -1)
                {
                    int *handleCursor = &handles[filterIndex];
                    while (1)
                    {
                        int match;
                        if (kind == 8)
                            match = (obj->m_filterIdB == (dword)handle);
                        else if (kind == 0x10)
                            match = (obj->m_id == (dword)handle);
                        else
                            match = (obj->m_filterIdC == (dword)handle);
                        if (match)
                            break;
                        handle = handleCursor[1];
                        ++handleCursor;
                        ++filterIndex;
                        if (handle == -1)
                            break;
                    }
                }
                if (handles[filterIndex] != -1)
                {
                    filterStartIndex = extraFilterStart;
                    continue;
                }
                filterStartIndex = extraFilterStart;
            }

            float ddx = obj->m_position[0] - origin[0];
            float ddy = obj->m_position[1] - origin[1];
            float ddz = obj->m_position[2] - origin[2];
            float radius = g_collisionQuery.m_tolerance + obj->m_radius;
            if (ddx * ddx + ddy * ddy + ddz * ddz <= radius * radius)
            {
                TestObject(obj);
                if ((flags & 4) != 0 && g_collisionQuery.m_hitCount > 0)
                    return (void *)&g_collisionQuery.m_hits[0];
            }
        }
    }

    *outCount = g_collisionQuery.m_hitCount;
    return (g_collisionQuery.m_hitCount != 0) ? (void *)&g_collisionQuery.m_hits[0] : 0;
}
