#include <windows.h>
#include "g_view.h"
#include <math.h>
#include "g08_geometry.h"
#include "g09_layer.h"

extern const float g_f_zero;
extern const double g_d_zero;

class ENGINE_ENTITY;

extern SERVER g_server;

CollisionQueryState g_collisionQuery;

enum
{
    ENGINE_COLLISION_NODE_STACK_CAPACITY = 256
};

static inline GAME_VECTOR MakeCollisionVector(float x, float y, float z)
{
    GAME_VECTOR result = {x, y, z};
    return result;
}

void *CollisionWorld::TestObject(CollisionObject *obj)
{
    float position[3];
    position[0] = obj->m_position[0];
    position[1] = obj->m_position[1];
    position[2] = obj->m_position[2];
    dword objectId = obj->m_id;

    g_collisionQuery.m_transformedOrigin[0] = (g_collisionQuery.m_origin[0] - position[0]) * obj->m_rotation[0][0]
                                              + (g_collisionQuery.m_origin[1] - position[1]) * obj->m_rotation[0][1]
                                              + (g_collisionQuery.m_origin[2] - position[2]) * obj->m_rotation[0][2];
    g_collisionQuery.m_transformedOrigin[1] = (g_collisionQuery.m_origin[0] - position[0]) * obj->m_rotation[1][0]
                                              + (g_collisionQuery.m_origin[1] - position[1]) * obj->m_rotation[1][1]
                                              + (g_collisionQuery.m_origin[2] - position[2]) * obj->m_rotation[1][2];
    g_collisionQuery.m_transformedOrigin[2] = (g_collisionQuery.m_origin[0] - position[0]) * obj->m_rotation[2][0]
                                              + (g_collisionQuery.m_origin[1] - position[1]) * obj->m_rotation[2][1]
                                              + (g_collisionQuery.m_origin[2] - position[2]) * obj->m_rotation[2][2];

    g_collisionQuery.m_planes[0][0] = g_collisionQuery.m_rotRow0.x * obj->m_rotation[0][0]
                                      + g_collisionQuery.m_rotRow0.y * obj->m_rotation[0][1]
                                      + g_collisionQuery.m_rotRow0.z * obj->m_rotation[0][2];
    g_collisionQuery.m_planes[0][1] = g_collisionQuery.m_rotRow0.x * obj->m_rotation[1][0]
                                      + g_collisionQuery.m_rotRow0.y * obj->m_rotation[1][1]
                                      + g_collisionQuery.m_rotRow0.z * obj->m_rotation[1][2];
    g_collisionQuery.m_planes[0][2] = g_collisionQuery.m_rotRow0.x * obj->m_rotation[2][0]
                                      + g_collisionQuery.m_rotRow0.y * obj->m_rotation[2][1]
                                      + g_collisionQuery.m_rotRow0.z * obj->m_rotation[2][2];
    g_collisionQuery.m_planes[1][0] = g_collisionQuery.m_rotRow1.x * obj->m_rotation[0][0]
                                      + g_collisionQuery.m_rotRow1.y * obj->m_rotation[0][1]
                                      + g_collisionQuery.m_rotRow1.z * obj->m_rotation[0][2];
    g_collisionQuery.m_planes[1][1] = g_collisionQuery.m_rotRow1.x * obj->m_rotation[1][0]
                                      + g_collisionQuery.m_rotRow1.y * obj->m_rotation[1][1]
                                      + g_collisionQuery.m_rotRow1.z * obj->m_rotation[1][2];
    g_collisionQuery.m_planes[1][2] = g_collisionQuery.m_rotRow1.x * obj->m_rotation[2][0]
                                      + g_collisionQuery.m_rotRow1.y * obj->m_rotation[2][1]
                                      + g_collisionQuery.m_rotRow1.z * obj->m_rotation[2][2];
    g_collisionQuery.m_planes[2][0] = g_collisionQuery.m_rotRow2.x * obj->m_rotation[0][0]
                                      + g_collisionQuery.m_rotRow2.y * obj->m_rotation[0][1]
                                      + g_collisionQuery.m_rotRow2.z * obj->m_rotation[0][2];
    g_collisionQuery.m_planes[2][1] = g_collisionQuery.m_rotRow2.x * obj->m_rotation[1][0]
                                      + g_collisionQuery.m_rotRow2.y * obj->m_rotation[1][1]
                                      + g_collisionQuery.m_rotRow2.z * obj->m_rotation[1][2];
    g_collisionQuery.m_planes[2][2] = g_collisionQuery.m_rotRow2.x * obj->m_rotation[2][0]
                                      + g_collisionQuery.m_rotRow2.y * obj->m_rotation[2][1]
                                      + g_collisionQuery.m_rotRow2.z * obj->m_rotation[2][2];

    float planeDist[3];
    planeDist[0] = (g_collisionQuery.m_corner0.x - position[0]) * g_collisionQuery.m_rotRow0.x
                   + (g_collisionQuery.m_corner0.y - position[1]) * g_collisionQuery.m_rotRow0.y
                   + (g_collisionQuery.m_corner0.z - position[2]) * g_collisionQuery.m_rotRow0.z;
    planeDist[1] = (g_collisionQuery.m_corner1.x - position[0]) * g_collisionQuery.m_rotRow1.x
                   + (g_collisionQuery.m_corner1.y - position[1]) * g_collisionQuery.m_rotRow1.y
                   + (g_collisionQuery.m_corner1.z - position[2]) * g_collisionQuery.m_rotRow1.z;
    planeDist[2] = (g_collisionQuery.m_corner2.x - position[0]) * g_collisionQuery.m_rotRow2.x
                   + (g_collisionQuery.m_corner2.y - position[1]) * g_collisionQuery.m_rotRow2.y
                   + (g_collisionQuery.m_corner2.z - position[2]) * g_collisionQuery.m_rotRow2.z;

    int sectorIndex = obj->m_sectorIndex;
    if (sectorIndex == -1)
        return 0;

    CollisionSector *sector = &m_sectors[sectorIndex];
    g_collisionQuery.m_meshTable = sector->m_meshTable->m_meshes;
    CollisionNode *root = sector->m_rootNode;
    if (!root)
        return (g_collisionQuery.m_hitCount > 0) ? (void *)&g_collisionQuery.m_hits[0] : 0;

    int stackIndex = -1;
    CollisionNode *nodeStack[ENGINE_COLLISION_NODE_STACK_CAPACITY];
    CollisionNode *current = root;

    while (current)
    {
        float planeDistance = g_collisionQuery.m_transformedOrigin[0] * current->m_plane[0]
                              + g_collisionQuery.m_transformedOrigin[1] * current->m_plane[1]
                              + g_collisionQuery.m_transformedOrigin[2] * current->m_plane[2] - current->m_planeDist;
        float absDistance = (float)fabs(planeDistance);

        if (absDistance < g_collisionQuery.m_tolerance && g_collisionQuery.m_hitCount != COLLISION_HIT_CAPACITY)
        {
            int facePos = 0;
            CollisionHit *hit = g_collisionQuery.m_hits + g_collisionQuery.m_hitCount;
            while (1)
            {
                dword faceRef = current->m_faces[facePos];
                int hitIndex;
                for (hitIndex = g_collisionQuery.m_scanStart; hitIndex < g_collisionQuery.m_hitCount; ++hitIndex)
                {
                    if (g_collisionQuery.m_hits[hitIndex].m_faceIndex == (faceRef & 0x7FFFFFFF))
                        break;
                }

                if (hitIndex == g_collisionQuery.m_hitCount)
                {
                    CollisionMesh *mesh = g_collisionQuery.m_meshTable[(faceRef >> 16) & 0x7FFF];
                    unsigned short *indices = mesh->IndexArray() + (faceRef & 0xFFFF) * 3;

                    float poly[16][3];
                    poly[0][0] = mesh->m_vertices[indices[0]].x;
                    poly[0][1] = mesh->m_vertices[indices[0]].y;
                    poly[0][2] = mesh->m_vertices[indices[0]].z;
                    poly[1][0] = mesh->m_vertices[indices[1]].x;
                    poly[1][1] = mesh->m_vertices[indices[1]].y;
                    poly[1][2] = mesh->m_vertices[indices[1]].z;
                    poly[2][0] = mesh->m_vertices[indices[2]].x;
                    poly[2][1] = mesh->m_vertices[indices[2]].y;
                    poly[2][2] = mesh->m_vertices[indices[2]].z;

                    int reject = 0;
                    for (int k = 0; k < ENGINE_COLLISION_PLANE_COUNT; ++k)
                    {
                        int pos = 0;
                        int neg = 0;
                        float vertexDistance = poly[0][0] * g_collisionQuery.m_planes[k][0]
                                               + poly[0][1] * g_collisionQuery.m_planes[k][1]
                                               + poly[0][2] * g_collisionQuery.m_planes[k][2] - planeDist[k];
                        if (vertexDistance > g_d_zero)
                            ++pos;
                        if (vertexDistance + g_collisionQuery.m_slabWidth[k] < g_d_zero)
                            ++neg;
                        vertexDistance = poly[1][0] * g_collisionQuery.m_planes[k][0]
                                         + poly[1][1] * g_collisionQuery.m_planes[k][1]
                                         + poly[1][2] * g_collisionQuery.m_planes[k][2] - planeDist[k];
                        if (vertexDistance > g_d_zero)
                            ++pos;
                        if (vertexDistance + g_collisionQuery.m_slabWidth[k] < g_d_zero)
                            ++neg;
                        vertexDistance = poly[2][0] * g_collisionQuery.m_planes[k][0]
                                         + poly[2][1] * g_collisionQuery.m_planes[k][1]
                                         + poly[2][2] * g_collisionQuery.m_planes[k][2] - planeDist[k];
                        if (vertexDistance > g_d_zero)
                            ++pos;
                        if (vertexDistance + g_collisionQuery.m_slabWidth[k] < g_d_zero)
                            ++neg;
                        if (pos == 3 || neg == 3)
                        {
                            reject = 1;
                            break;
                        }
                    }

                    int polyCount = 3;
                    if (!reject)
                    {
                        for (int k = 0; k < ENGINE_COLLISION_PLANE_COUNT; ++k)
                        {
                            const float *normal = g_collisionQuery.m_planes[k];
                            float planeDistValue = planeDist[k];
                            float width = g_collisionQuery.m_slabWidth[k];
                            int polygonVertexCount = polyCount;

                            int pos = 0;
                            int neg = 0;
                            int i;
                            float normalY = normal[1];

                            for (i = 0; i < polygonVertexCount; ++i)
                            {
                                float distance = poly[i][0] * normal[0] + poly[i][1] * normalY + poly[i][2] * normal[2]
                                                 - planeDistValue;
                                if (distance > g_d_zero)
                                    ++pos;
                                if (distance + width < g_d_zero)
                                    ++neg;
                            }
                            if (pos == polygonVertexCount || neg == polygonVertexCount)
                            {
                                polyCount = 0;
                                break;
                            }
                            if (pos + neg == 0)
                                continue;

                            for (i = 0; i < polygonVertexCount; ++i)
                            {
                                int j = i + 1;
                                if (j == polygonVertexCount)
                                    j = 0;

                                float dA = poly[i][0] * normal[0] + poly[i][1] * normalY + poly[i][2] * normal[2]
                                           - planeDistValue;
                                float dB = poly[j][0] * normal[0] + poly[j][1] * normalY + poly[j][2] * normal[2]
                                           - planeDistValue;

                                if ((dA > g_d_zero && dB + width < g_d_zero)
                                    || (dB > g_d_zero && dA + width < g_d_zero))
                                {
                                    float edgeFraction = (float)fabs(dA / (dA - dB));
                                    float delta0[3];
                                    delta0[0] = poly[j][0] - poly[i][0];
                                    delta0[1] = poly[j][1] - poly[i][1];
                                    delta0[2] = poly[j][2] - poly[i][2];
                                    float scaled0[3];
                                    scaled0[0] = delta0[0] * edgeFraction;
                                    scaled0[1] = delta0[1] * edgeFraction;
                                    scaled0[2] = delta0[2] * edgeFraction;
                                    float edgePoint[3];
                                    edgePoint[0] = scaled0[0] + poly[i][0];
                                    edgePoint[1] = scaled0[1] + poly[i][1];
                                    edgePoint[2] = scaled0[2] + poly[i][2];

                                    float slabFraction = (float)fabs((dA + width) / ((dA + width) - (dB + width)));
                                    float delta1[3];
                                    delta1[0] = poly[j][0] - poly[i][0];
                                    delta1[1] = poly[j][1] - poly[i][1];
                                    delta1[2] = poly[j][2] - poly[i][2];
                                    float scaled1[3];
                                    scaled1[0] = delta1[0] * slabFraction;
                                    scaled1[1] = delta1[1] * slabFraction;
                                    scaled1[2] = delta1[2] * slabFraction;
                                    float pw[3];
                                    pw[0] = scaled1[0] + poly[i][0];
                                    pw[1] = scaled1[1] + poly[i][1];
                                    pw[2] = scaled1[2] + poly[i][2];

                                    for (int k = polygonVertexCount - 1; k > i; --k)
                                    {
                                        poly[k + 2][0] = poly[k][0];
                                        poly[k + 2][1] = poly[k][1];
                                        poly[k + 2][2] = poly[k][2];
                                    }
                                    polygonVertexCount += 2;
                                    if (dA <= g_d_zero)
                                    {
                                        poly[i + 1][0] = pw[0];
                                        poly[i + 1][1] = pw[1];
                                        poly[i + 1][2] = pw[2];
                                        poly[i + 2][0] = edgePoint[0];
                                        poly[i + 2][1] = edgePoint[1];
                                        poly[i + 2][2] = edgePoint[2];
                                    }
                                    else
                                    {
                                        poly[i + 1][0] = edgePoint[0];
                                        poly[i + 1][1] = edgePoint[1];
                                        poly[i + 1][2] = edgePoint[2];
                                        poly[i + 2][0] = pw[0];
                                        poly[i + 2][1] = pw[1];
                                        poly[i + 2][2] = pw[2];
                                    }
                                    i += 2;
                                }
                                else if (dA * dB < g_d_zero)
                                {
                                    float edgeFraction = (float)fabs(dA / (dA - dB));
                                    float dx = poly[j][0] - poly[i][0];
                                    float dy = poly[j][1] - poly[i][1];
                                    float dz = poly[j][2] - poly[i][2];
                                    float scaled[3];
                                    scaled[0] = dx * edgeFraction;
                                    scaled[1] = dy * edgeFraction;
                                    scaled[2] = dz * edgeFraction;
                                    float point[3];
                                    point[0] = scaled[0] + poly[i][0];
                                    point[1] = scaled[1] + poly[i][1];
                                    point[2] = scaled[2] + poly[i][2];

                                    for (int k = polygonVertexCount - 1; k > i; --k)
                                    {
                                        poly[k + 1][0] = poly[k][0];
                                        poly[k + 1][1] = poly[k][1];
                                        poly[k + 1][2] = poly[k][2];
                                    }
                                    polygonVertexCount += 1;
                                    poly[i + 1][0] = point[0];
                                    poly[i + 1][1] = point[1];
                                    poly[i + 1][2] = point[2];
                                    i += 1;
                                }
                                else if ((dA + width) * (dB + width) < g_d_zero)
                                {
                                    float dAw = dA + width;
                                    float dBw = dB + width;
                                    float edgeFraction = (float)fabs(dAw / (dAw - dBw));
                                    float dx = poly[j][0] - poly[i][0];
                                    float dy = poly[j][1] - poly[i][1];
                                    float dz = poly[j][2] - poly[i][2];
                                    float scaled[3];
                                    scaled[0] = dx * edgeFraction;
                                    scaled[1] = dy * edgeFraction;
                                    scaled[2] = dz * edgeFraction;
                                    float point[3];
                                    point[0] = scaled[0] + poly[i][0];
                                    point[1] = scaled[1] + poly[i][1];
                                    point[2] = scaled[2] + poly[i][2];

                                    for (int k = polygonVertexCount - 1; k > i; --k)
                                    {
                                        poly[k + 1][0] = poly[k][0];
                                        poly[k + 1][1] = poly[k][1];
                                        poly[k + 1][2] = poly[k][2];
                                    }
                                    polygonVertexCount += 1;
                                    poly[i + 1][0] = point[0];
                                    poly[i + 1][1] = point[1];
                                    poly[i + 1][2] = point[2];
                                    i += 1;
                                }
                            }

                            for (i = 0; i < polygonVertexCount; ++i)
                            {
                                float distance = poly[i][0] * normal[0] + poly[i][1] * normalY + poly[i][2] * normal[2]
                                                 - planeDistValue;
                                if (distance > 0.00001 || distance + width < -0.00001)
                                {
                                    for (int k = i; k < polygonVertexCount - 1; ++k)
                                    {
                                        poly[k][0] = poly[k + 1][0];
                                        poly[k][1] = poly[k + 1][1];
                                        poly[k][2] = poly[k + 1][2];
                                    }
                                    --polygonVertexCount;
                                    --i;
                                }
                            }
                            polyCount = polygonVertexCount;
                            if (polyCount <= 0)
                                break;
                        }
                    }

                    if (!reject && polyCount > 0)
                    {
                        hit->m_objectId = objectId;
                        hit->m_faceIndex = faceRef & 0x7FFFFFFF;
                        ++hit;
                        ++g_collisionQuery.m_hitCount;
                        if ((g_collisionQuery.m_flags & 4) != 0)
                            return (void *)&g_collisionQuery.m_hits[0];
                    }
                }

                if ((faceRef & 0x80000000) != 0)
                    break;
                ++facePos;
                if (hit == g_collisionQuery.m_hits + COLLISION_HIT_CAPACITY)
                    break;
            }
        }

        if (absDistance >= g_collisionQuery.m_tolerance)
        {
            if (planeDistance < g_f_zero)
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
    int layerIndex = g_server.GetCoreIndex(layerHandle);
    if (layerIndex < 0)
        return 0;

    g_collisionQuery.m_hitCount = 0;
    g_collisionQuery.m_scanStart = 0;

    g_collisionQuery.m_tolerance =
        (float)sqrt((double)(extents[0] * extents[0] + extents[1] * extents[1] + extents[2] * extents[2]));

    float cy = (float)cos(angles[1]);
    float sy = (float)sin(angles[1]);
    float cx = (float)cos(angles[0]);
    float sx = (float)sin(angles[0]);
    float cz = (float)cos(angles[2]);
    float sz = (float)sin(angles[2]);

    float m00 = sz * sx * sy + cz * cy;
    float m10 = cz * sx * sy - sz * cy;
    float m20 = cx * sy;
    float m01 = sz * cx;
    float m11 = cz * cx;
    float m21 = -sx;
    float m02 = sz * sx * cy - cz * sy;
    float m12 = cz * sx * cy + sz * sy;
    float m22 = cx * cy;

    g_collisionQuery.m_origin[0] = origin[0];
    g_collisionQuery.m_origin[1] = origin[1];
    g_collisionQuery.m_origin[2] = origin[2];

    g_collisionQuery.m_corner0 =
        MakeCollisionVector(origin[0] + m00 * extents[0], origin[1] + m01 * extents[0], origin[2] + m02 * extents[0]);
    g_collisionQuery.m_corner1 =
        MakeCollisionVector(origin[0] + m10 * extents[1], origin[1] + m11 * extents[1], origin[2] + m12 * extents[1]);
    g_collisionQuery.m_corner2 =
        MakeCollisionVector(origin[0] + m20 * extents[2], origin[1] + m21 * extents[2], origin[2] + m22 * extents[2]);

    g_collisionQuery.m_rotRow0 = MakeCollisionVector(m00, m01, m02);
    g_collisionQuery.m_rotRow1 = MakeCollisionVector(m10, m11, m12);
    g_collisionQuery.m_rotRow2 = MakeCollisionVector(m20, m21, m22);

    g_collisionQuery.m_slabWidth[0] = extents[0] + extents[0];
    g_collisionQuery.m_slabWidth[1] = extents[1] + extents[1];
    g_collisionQuery.m_slabWidth[2] = extents[2] + extents[2];
    g_collisionQuery.m_flags = flags;

    int filterStart = 0;
    int filterKind = flags & 0x18;
    if (filterKind != 0 && (flags & 3) != 3)
    {
        if (handles[0] != -1)
        {
            int *handleCursor = handles;
            do
            {
                ++handleCursor;
                ++filterStart;
            } while (*handleCursor != -1);
        }
        ++filterStart;
    }

    if ((flags & 3) == 1)
    {
        bool earlyExit = (flags & 4) != 0;
        for (int *handleCursor = handles; *handleCursor != -1; ++handleCursor)
        {
            int handle = *handleCursor;
            LAYER *layer = g_server.m_layerPtrs[layerIndex];
            CollisionObject *obj = (CollisionObject *)layer->GetEntity(handle);
            GAME_VECTOR pos = MakeCollisionVector(obj->m_position[0], obj->m_position[1], obj->m_position[2]);
            float ddx = pos.x - origin[0];
            float ddy = pos.y - origin[1];
            float ddz = pos.z - origin[2];
            float radius = g_collisionQuery.m_tolerance + obj->m_radius;
            if (ddx * ddx + ddy * ddy + ddz * ddz <= radius * radius)
            {
                TestObject(obj);
                if (earlyExit && g_collisionQuery.m_hitCount > 0)
                    return (void *)&g_collisionQuery.m_hits[0];
            }
        }
    }
    else
    {
        for (int objIndex = 0; objIndex < g_server.m_layerPtrs[layerIndex]->m_entityCount; ++objIndex)
        {
            CollisionObject *obj = (CollisionObject *)g_server.m_layerPtrs[layerIndex]->m_entities[objIndex];
            if ((obj->m_flags & 8) == 0)
                continue;

            if ((flags & 3) != 3)
            {
                int foundIndex = 0;
                if ((flags & 3) == 0)
                {
                    if (handles[0] != -1)
                    {
                        while (1)
                        {
                            if (obj->m_filterIdB == (dword)handles[foundIndex])
                                break;
                            ++foundIndex;
                            if (handles[foundIndex] == -1)
                                break;
                        }
                    }
                }
                else
                {
                    if (handles[0] != -1)
                    {
                        while (1)
                        {
                            if (obj->m_filterIdC == (dword)handles[foundIndex])
                                break;
                            ++foundIndex;
                            if (handles[foundIndex] == -1)
                                break;
                        }
                    }
                }
                if (handles[foundIndex] == -1)
                    continue;
            }

            if (filterKind != 0)
            {
                int filterIndex = filterStart;
                switch (filterKind)
                {
                    case 8:
                        while (handles[filterIndex] != -1 && obj->m_filterIdB != (dword)handles[filterIndex])
                            ++filterIndex;
                        break;
                    case 0x10:
                        while (handles[filterIndex] != -1 && obj->m_id != (dword)handles[filterIndex])
                            ++filterIndex;
                        break;
                    case 0x18:
                        while (handles[filterIndex] != -1 && obj->m_filterIdC != (dword)handles[filterIndex])
                            ++filterIndex;
                        break;
                }
                if (handles[filterIndex] != -1)
                    continue;
            }

            GAME_VECTOR pos = MakeCollisionVector(obj->m_position[0], obj->m_position[1], obj->m_position[2]);
            float ddx = pos.x - origin[0];
            float ddy = pos.y - origin[1];
            float ddz = pos.z - origin[2];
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
    if (g_collisionQuery.m_hitCount == 0)
        return 0;
    return (void *)&g_collisionQuery.m_hits[0];
}
