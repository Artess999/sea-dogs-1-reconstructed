#include <windows.h>
#include "g_view.h"
#include <math.h>
#include "g07_geometry.h"

extern const float g_f_zero;   // 0x4312A0 (g12_math.cpp)
extern const double g_d_zero;  // 0x4312A8 (g12_math.cpp)

static __inline void TransformWorldToObject(const GeometryObject *object, float posX, float posY, float posZ,
                                            const float *start, const float *end, float startLocal[3],
                                            float endLocal[3])
{
    float px = start[0] - posX;
    float py = start[1] - posY;
    float pz = start[2] - posZ;
    float ex = end[0] - posX;
    float ey = end[1] - posY;
    float ez = end[2] - posZ;
    startLocal[0] = pz * object->m_row0[2] + py * object->m_row0[1] + px * object->m_row0[0];
    startLocal[1] = px * object->m_row1[0] + py * object->m_row1[1] + pz * object->m_row1[2];
    startLocal[2] = pz * object->m_row2[2] + py * object->m_row2[1] + px * object->m_row2[0];
    endLocal[0] = ez * object->m_row0[2] + ey * object->m_row0[1] + ex * object->m_row0[0];
    endLocal[1] = ex * object->m_row1[0] + ey * object->m_row1[1] + ez * object->m_row1[2];
    endLocal[2] = ez * object->m_row2[2] + ey * object->m_row2[1] + ex * object->m_row2[0];
}

// 0x405c70
char EngineGeometry::TraceBsp(BspNode *node, const double *start, const double *end)
{
    double startDistance;
    double endDistance;
    while (1)
    {
        startDistance = (double)node->m_normal[2] * start[2] + (double)node->m_normal[1] * start[1]
                        + (double)node->m_normal[0] * start[0] - (double)node->m_d;
        endDistance = (double)node->m_normal[2] * end[2] + (double)node->m_normal[1] * end[1]
                      + (double)node->m_normal[0] * end[0] - (double)node->m_d;
        if (endDistance * startDistance < g_d_zero)
            break;
        if (startDistance > g_d_zero)
        {
            if (!node->m_front)
                return 0;
            node = node->m_front;
        }
        else
        {
            if (!node->m_back)
                return 0;
            node = node->m_back;
        }
    }

    double dirX = end[0] - start[0];
    double dirY = end[1] - start[1];
    double dirZ = end[2] - start[2];
    double splitT = startDistance / (startDistance - endDistance);
    double point[3];
    point[0] = splitT * dirX + start[0];
    point[1] = splitT * dirY + start[1];
    point[2] = splitT * dirZ + start[2];

    BspNode *nearNode;
    BspNode *farNode;
    if (startDistance > g_d_zero)
    {
        nearNode = node->m_front;
        farNode = node->m_back;
    }
    else
    {
        nearNode = node->m_back;
        farNode = node->m_front;
    }

    if (nearNode && TraceBsp(nearNode, start, point))
    {
        g_treeHitT = (float)(splitT * g_treeHitT);
        return 1;
    }

    int index = 0;
    dword *idPtr = &node->m_ids[0];
    while (1)
    {
        int id = (int)*idPtr;
        GeometryGroup *group = g_activeGroupTable[(id >> 16) & 0x7fff];
        GeometryTriangleIndices *triangles = group->GetTriangles();
        GeometryTriangleIndices &tri = triangles[(word)id];
        GeometryVertex *vertex0 = &group->m_vertices[tri.m_index[0]];
        GeometryVertex *vertex1 = &group->m_vertices[tri.m_index[1]];
        GeometryVertex *vertex2 = &group->m_vertices[tri.m_index[2]];

        double edge1X = (double)vertex1->m_x - vertex0->m_x;
        double edge1Y = (double)vertex1->m_y - vertex0->m_y;
        double edge1Z = (double)vertex1->m_z - vertex0->m_z;
        double edge2X = (double)vertex2->m_x - vertex0->m_x;
        double edge2Y = (double)vertex2->m_y - vertex0->m_y;
        double edge2Z = (double)vertex2->m_z - vertex0->m_z;
        double toPointX = point[0] - vertex0->m_x;
        double toPointY = point[1] - vertex0->m_y;
        double toPointZ = point[2] - vertex0->m_z;
        double edgeCrossX = edge2Z * edge1Y - edge2Y * edge1Z;
        double edgeCrossY = edge2X * edge1Z - edge2Z * edge1X;
        double edgeCrossZ = edge2Y * edge1X - edge2X * edge1Y;

        if ((toPointZ * edge1Y - toPointY * edge1Z) * edgeCrossX + (toPointX * edge1Z - toPointZ * edge1X) * edgeCrossY
                + (toPointY * edge1X - toPointX * edge1Y) * edgeCrossZ
            >= g_d_zero)
        {
            if ((toPointY * edge2Z - toPointZ * edge2Y) * edgeCrossX
                    + (toPointZ * edge2X - toPointX * edge2Z) * edgeCrossY
                    + (toPointX * edge2Y - toPointY * edge2X) * edgeCrossZ
                >= g_d_zero)
            {
                double edge3X = (double)vertex2->m_x - vertex1->m_x;
                double edge3Y = (double)vertex2->m_y - vertex1->m_y;
                double edge3Z = (double)vertex2->m_z - vertex1->m_z;
                if ((edge3Y * (point[2] - vertex1->m_z) - edge3Z * (point[1] - vertex1->m_y))
                            * (edge3Z * edge1Y - edge3Y * edge1Z)
                        + (edge3Y * edge1X - edge3X * edge1Y)
                              * (edge3X * (point[1] - vertex1->m_y) - edge3Y * (point[0] - vertex1->m_x))
                        + (edge3X * edge1Z - edge3Z * edge1X)
                              * (edge3Z * (point[0] - vertex1->m_x) - edge3X * (point[2] - vertex1->m_z))
                    >= g_d_zero)
                {
                    g_treeHitT = (float)splitT;
                    int hitId = (int)node->m_ids[index];
                    g_bspHitGroupIndex = (hitId >> 16) & 0x7fff;
                    g_bspHitTriangleIndex = (word)hitId;
                    double side = (double)node->m_normal[2] * dirZ + (double)node->m_normal[1] * dirY
                                  + (double)node->m_normal[0] * dirX;
                    if (side >= g_d_zero)
                    {
                        g_treeHitNormal[1] = -node->m_normal[1];
                        g_treeHitNormal[0] = -node->m_normal[0];
                        g_treeHitNormal[2] = -node->m_normal[2];
                    }
                    else
                    {
                        g_treeHitNormal[1] = node->m_normal[1];
                        g_treeHitNormal[0] = node->m_normal[0];
                        g_treeHitNormal[2] = node->m_normal[2];
                    }
                    return 1;
                }
            }
        }

        if ((id & 0x80000000) != 0)
            break;
        ++index;
        ++idPtr;
    }

    if (farNode && TraceBsp(farNode, point, end))
    {
        g_treeHitT = (float)((g_d_one - splitT) * g_treeHitT + splitT);
        return 1;
    }
    return 0;
}

// 0x4055e0
char EngineGeometry::TraceMeshTriangles(const float *start, const float *end, int model)
{
    char result;
    int groupIndex;
    int triangleIndex;
    GeometryVertex *vertices;
    GeometryTriangleIndices *indices;
    GeometryGroup *group;
    GeometryVertex *vertex;
    float triPos[3][3];
    float edge1X, edge1Y, edge1Z;
    float edge2X, edge2Y, edge2Z;
    float crossX, crossY, crossZ;
    float normalInput[3];
    float normalLength;
    float normalBuffer[3];
    float *normal;
    float normalX, normalY, normalZ;
    float planeD, startDist, endDist, hitT;
    float segmentDx, segmentDy, segmentDz;
    float hitX, hitY, hitZ;
    float fromV0X, fromV0Y, fromV0Z;
    float baryCrossX, baryCrossY, baryCrossZ, baryCross2Y, baryCross2Z;
    float edge3X, edge3Y, edge3Z;
    float fromV1X, fromV1Y, fromV1Z;
    float edge3CrossX, edge3CrossY;

    result = 0;
    if (((GeometryModelData *)m_records[model].m_parts[0])->m_groupCount <= 0)
        return result;
    for (groupIndex = 0; groupIndex < ((GeometryModelData *)m_records[model].m_parts[0])->m_groupCount; ++groupIndex)
    {
        group = G07FetchGroup(reinterpret_cast<G04_CACHE *>(this), &vertices, &indices, model, groupIndex);
        for (triangleIndex = 0; triangleIndex < (int)group->m_triangleCount; ++triangleIndex)
        {
            GeometryTriangleIndices &tri = indices[triangleIndex];
            vertex = &vertices[tri.m_index[0]];
            triPos[0][0] = vertex->m_z * group->m_axisZ[0] + group->m_axisY[0] * vertex->m_y
                           + group->m_axisX[0] * vertex->m_x + group->m_origin[0];
            triPos[0][1] = group->m_axisX[1] * vertex->m_x + vertex->m_z * group->m_axisZ[1]
                           + vertex->m_y * group->m_axisY[1] + group->m_origin[1];
            triPos[0][2] = group->m_axisY[2] * vertex->m_y + vertex->m_x * group->m_axisX[2]
                           + vertex->m_z * group->m_axisZ[2] + group->m_origin[2];

            vertex = &vertices[tri.m_index[1]];
            triPos[1][0] = vertex->m_z * group->m_axisZ[0] + group->m_axisY[0] * vertex->m_y
                           + group->m_axisX[0] * vertex->m_x + group->m_origin[0];
            triPos[1][1] = group->m_axisX[1] * vertex->m_x + vertex->m_z * group->m_axisZ[1]
                           + vertex->m_y * group->m_axisY[1] + group->m_origin[1];
            triPos[1][2] = group->m_axisY[2] * vertex->m_y + vertex->m_x * group->m_axisX[2]
                           + vertex->m_z * group->m_axisZ[2] + group->m_origin[2];

            vertex = &vertices[tri.m_index[2]];
            triPos[2][0] = vertex->m_z * group->m_axisZ[0] + group->m_axisY[0] * vertex->m_y
                           + group->m_axisX[0] * vertex->m_x + group->m_origin[0];
            triPos[2][1] = group->m_axisX[1] * vertex->m_x + vertex->m_z * group->m_axisZ[1]
                           + vertex->m_y * group->m_axisY[1] + group->m_origin[1];
            triPos[2][2] = group->m_axisY[2] * vertex->m_y + vertex->m_x * group->m_axisX[2]
                           + vertex->m_z * group->m_axisZ[2] + group->m_origin[2];

            edge1X = triPos[1][0] - triPos[0][0];
            edge1Y = triPos[1][1] - triPos[0][1];
            edge1Z = triPos[1][2] - triPos[0][2];
            edge2X = triPos[2][0] - triPos[0][0];
            edge2Y = triPos[2][1] - triPos[0][1];
            edge2Z = triPos[2][2] - triPos[0][2];
            crossX = edge2Z * edge1Y - edge2Y * edge1Z;
            crossY = edge1Z * edge2X - edge2Z * edge1X;
            crossZ = edge2Y * edge1X - edge1Y * edge2X;

            normalInput[0] = crossX;
            normalInput[1] = crossY;
            normalInput[2] = crossZ;
            normalLength = (float)sqrt(crossZ * crossZ + crossY * crossY + crossX * crossX);
            normal = GeometryScaleVector(normalBuffer, normalInput, normalLength);
            normalX = normal[0];
            normalY = normal[1];
            normalZ = normal[2];

            planeD = normalZ * triPos[0][2] + normalY * triPos[0][1] + normalX * triPos[0][0];
            startDist = normalX * start[0] + normalZ * start[2] + normalY * start[1] - planeD;
            endDist = normalZ * end[2] + normalY * end[1] + normalX * end[0] - planeD;
            if (endDist * startDist < g_f_zero)
            {
                hitT = startDist / (startDist - endDist);
                if (hitT < g_bestHitDistance)
                {
                    segmentDx = end[0] - start[0];
                    segmentDy = end[1] - start[1];
                    segmentDz = end[2] - start[2];
                    hitX = segmentDx * hitT + start[0];
                    hitY = segmentDy * hitT + start[1];
                    hitZ = segmentDz * hitT + start[2];

                    fromV0X = hitX - triPos[0][0];
                    fromV0Y = hitY - triPos[0][1];
                    fromV0Z = hitZ - triPos[0][2];
                    baryCrossX = fromV0Z * edge1Y - fromV0Y * edge1Z;
                    baryCrossY = edge1Z * fromV0X - fromV0Z * edge1X;
                    baryCrossZ = fromV0Y * edge1X - edge1Y * fromV0X;
                    baryCross2Y = fromV0Y * edge2Z - fromV0Z * edge2Y;
                    baryCross2Z = fromV0Z * edge2X - edge2Z * fromV0X;
                    if ((fromV0X * edge2Y - fromV0Y * edge2X) * baryCrossZ + baryCross2Z * baryCrossY
                            + baryCross2Y * baryCrossX
                        >= g_d_zero)
                    {
                        edge3X = triPos[2][0] - triPos[1][0];
                        edge3Y = triPos[2][1] - triPos[1][1];
                        edge3Z = triPos[2][2] - triPos[1][2];
                        fromV1X = hitX - triPos[1][0];
                        fromV1Y = hitY - triPos[1][1];
                        fromV1Z = hitZ - triPos[1][2];
                        edge3CrossX = fromV1Y * edge3Z - fromV1Z * edge3Y;
                        edge3CrossY = fromV1Z * edge3X - edge3Z * fromV1X;
                        if ((edge3Y * fromV1X - fromV1Y * edge3X) * baryCrossZ + edge3CrossY * baryCrossY
                                + edge3CrossX * baryCrossX
                            < g_d_zero)
                        {
                            if (segmentDx * normalX + segmentDz * normalZ + segmentDy * normalY >= g_d_zero)
                            {
                                g_hitNormal[0] = -normal[0];
                                g_hitNormal[1] = -normal[1];
                                g_hitNormal[2] = -normal[2];
                            }
                            else
                            {
                                g_hitNormal[0] = normal[0];
                                g_hitNormal[1] = normal[1];
                                g_hitNormal[2] = normal[2];
                            }
                            g_hitGroupIndex = (dword)groupIndex;
                            g_hitTriangleIndex = (dword)triangleIndex;
                            g_bestHitDistance = hitT;
                            result = 1;
                        }
                    }
                }
            }
        }
    }
    return result;
}

static __inline GeometryVec3 GeometrySubtractVertices(const GeometryMeshVertex *a, const GeometryVec3 &b)
{
    GeometryVec3 result;
    float x = a->m_x - b.m_x;
    float y = a->m_y - b.m_y;
    float z = a->m_z - b.m_z;
    result.m_x = x;
    result.m_y = y;
    result.m_z = z;
    return result;
}

static __inline float GeometryDotInline(const float *left, const float *right)
{
    return left[2] * right[2] + left[1] * right[1] + left[0] * right[0];
}

static __inline GeometryVec3 GeometryCrossInline(const float *left, const float *right)
{
    GeometryVec3 result;
    result.m_x = right[2] * left[1] - left[2] * right[1];
    result.m_y = left[2] * right[0] - right[2] * left[0];
    result.m_z = left[0] * right[1] - right[0] * left[1];
    return result;
}

// 0x406130
char EngineGeometry::IntersectMesh(GeometryMesh *mesh, const float *start, const float *end)
{
    char result = 0;
    int triangleIndex = 0;
    for (triangleIndex = 0; triangleIndex < mesh->m_triangleCount; ++triangleIndex)
    {
        GeometryMeshTriangle &tri = mesh->m_triangles[triangleIndex];
        GeometryVec3 vertex0Vec = *reinterpret_cast<GeometryVec3 *>(&mesh->m_vertices[tri.m_index[0]]);

        float rayDir[3];
        rayDir[0] = end[0] - start[0];
        rayDir[1] = end[1] - start[1];
        rayDir[2] = end[2] - start[2];
        float vertex0X = vertex0Vec.m_x;
        float vertex0Y = vertex0Vec.m_y;
        float vertex0Z = vertex0Vec.m_z;
        GeometryMeshVertex *vertex1 = &mesh->m_vertices[tri.m_index[1]];
        GeometryVec3 edge1 = GeometrySubtractVertices(vertex1, vertex0Vec);
        const float *edge1f = reinterpret_cast<const float *>(&edge1);
        GeometryMeshVertex *vertex2 = &mesh->m_vertices[tri.m_index[2]];
        GeometryVec3 edge2Result;
        edge2Result.m_x = vertex2->m_x - vertex0X;
        edge2Result.m_y = vertex2->m_y - vertex0Y;
        edge2Result.m_z = vertex2->m_z - vertex0Z;
        float edge2[3];
        GeometryVec3 *edge2View = reinterpret_cast<GeometryVec3 *>(edge2);
        *edge2View = edge2Result;
        GeometryVec3 crossRayEdge2 = GeometryCrossInline(rayDir, reinterpret_cast<const float *>(&edge2Result));
        float determinant =
            crossRayEdge2.m_z * edge1.m_z + crossRayEdge2.m_y * edge1.m_y + crossRayEdge2.m_x * edge1.m_x;
        if (determinant <= -0.000001f || determinant >= 0.000001f)
        {
            float invDeterminant = 1.0f / determinant;
            GeometryVec3 relative;
            GeometryVec3 *relativePtr = relative.Set(start[0] - vertex0X, start[1] - vertex0Y, start[2] - vertex0Z);
            float relativeVec[3];
            relativeVec[0] = relativePtr->m_x;
            relativeVec[1] = relativePtr->m_y;
            relativeVec[2] = relativePtr->m_z;
            float baryU = (crossRayEdge2.m_z * relativeVec[2] + crossRayEdge2.m_y * relativeVec[1]
                           + crossRayEdge2.m_x * relativeVec[0])
                          * invDeterminant;
            if (baryU >= g_f_zero && baryU <= g_d_one)
            {
                GeometryVec3 crossRelEdge1 = GeometryCrossInline(relativeVec, edge1f);
                float baryV =
                    GeometryDotInline(reinterpret_cast<const float *>(&crossRelEdge1), rayDir) * invDeterminant;
                if (baryV >= g_f_zero && baryV + baryU <= g_d_one)
                {
                    float hitDistance =
                        (crossRelEdge1.m_x * edge2[0] + crossRelEdge1.m_z * edge2[2] + crossRelEdge1.m_y * edge2[1])
                        * invDeterminant;
                    if (hitDistance >= g_f_zero && hitDistance <= g_d_one)
                    {
                        g_bestHitDistance = hitDistance;
                        float crossNormal[3];
                        float *crossPtr = GeometryCross(crossNormal, edge1f, edge2);
                        float len = (float)sqrt(GeometryLengthSquared(crossPtr));
                        float scaledNormal[3];
                        float *scaledPtr = GeometryScaleVector(scaledNormal, crossPtr, len);
                        float normal[3] = {scaledPtr[0], scaledPtr[1], scaledPtr[2]};
                        float direction[3];
                        float *directionPtr = GeometrySubtractVector(direction, end, start);
                        if (GeometryDot(normal, directionPtr) < g_d_zero)
                        {
                            g_hitNormal[0] = normal[0];
                            g_hitNormal[1] = normal[1];
                            g_hitNormal[2] = normal[2];
                        }
                        else
                        {
                            float neg[3];
                            float *negPtr = GeometryNegateVector(neg, normal);
                            g_hitNormal[0] = negPtr[0];
                            g_hitNormal[1] = negPtr[1];
                            g_hitNormal[2] = negPtr[2];
                        }
                        g_hitTriangleIndex = (dword)triangleIndex;
                        g_hitGroupIndex = 0xffffffffu;
                        result = 1;
                    }
                }
            }
        }
    }
    return result;
}

// 0x404d00
float EngineGeometry::TraceModel(int model, const float *start, const float *end, dword *objectIdOut, dword *groupOut,
                                 dword *triangleOut, float *normalOut, dword flags, const dword *idList)
{
    int modelSlot = ViewAs<ENGINE_SERVER>(&g_server)->GetCoreIndex(model);
    if (modelSlot < 0)
        return 999.9990234375f;

    g_bestHitDistance = 999.9990234375f;
    int filterCount = 0;
    int extraFilter = flags & 0x18;
    if (extraFilter != 0 && (flags & 3) != 3)
    {
        if (idList[0] != 0xffffffffu)
        {
            const dword *idCursor = idList;
            do
            {
                ++idCursor;
                ++filterCount;
            } while (*idCursor != 0xffffffffu);
        }
        ++filterCount;
    }

    int filterMode = flags & 3;
    if (filterMode == 1)
    {
        if (idList[0] != 0xffffffffu)
        {
            const dword *idPtr = idList;
            do
            {
                GeometryObject *object = (GeometryObject *)g_server.m_layerPtrs[modelSlot]->GetEntity((int)*idPtr);
                if (!object)
                    continue;

                float posX = object->m_pos[0];
                float posY = object->m_pos[1];
                float posZ = object->m_pos[2];
                float dx = end[0] - start[0];
                float dy = end[1] - start[1];
                float dz = end[2] - start[2];
                float px = posX - start[0];
                float py = posY - start[1];
                float pz = posZ - start[2];
                float cx = py * dz - pz * dy;
                float cy = pz * dx - px * dz;
                float cz = px * dy - dx * py;
                float radius = object->m_radius;
                float distSq = (cx * cx + cy * cy + cz * cz) / (dy * dy + dz * dz + dx * dx);
                if (!(distSq < radius * radius))
                    continue;

                dword objFlags = object->m_flags;
                int useCache = objFlags & 2;
                if (useCache && object->m_geometry.m_cacheIndex == -1)
                    continue;
                int useMesh = objFlags & 0x40;
                if (useMesh && !object->m_geometry.m_cacheIndex)
                    continue;

                float startLocal[3];
                float endLocal[3];
                TransformWorldToObject(object, posX, posY, posZ, start, end, startLocal, endLocal);

                if (useCache)
                {
                    int cacheIndex = object->m_geometry.m_cacheIndex;
                    GeometryModelData *modelData = (GeometryModelData *)m_records[cacheIndex].m_parts[0];
                    g_activeGroupTable = &modelData->m_groups[0];
                    if (modelData->m_useTriangleScan == 0)
                    {
                        BspNode *root = (BspNode *)m_records[cacheIndex].m_extra.m_pointer;
                        if (root)
                        {
                            double startD[3] = {startLocal[0], startLocal[1], startLocal[2]};
                            double endD[3] = {endLocal[0], endLocal[1], endLocal[2]};
                            if (TraceBsp(root, startD, endD) && g_treeHitT < g_bestHitDistance)
                            {
                                g_bestHitDistance = g_treeHitT;
                                g_hitTriangleIndex = g_bspHitTriangleIndex;
                                g_hitGroupIndex = g_bspHitGroupIndex;
                                g_hitNormal[0] = g_treeHitNormal[0];
                                g_hitNormal[1] = g_treeHitNormal[1];
                                g_hitNormal[2] = g_treeHitNormal[2];
                                *objectIdOut = object->m_id;
                            }
                        }
                    }
                    else
                    {
                        char hit = TraceMeshTriangles(startLocal, endLocal, cacheIndex);
                        if (hit)
                            *objectIdOut = object->m_id;
                    }
                }
                else
                {
                    if (useMesh)
                    {
                        char hit = IntersectMesh(object->m_geometry.m_mesh, startLocal, endLocal);
                        if (hit)
                            *objectIdOut = object->m_id;
                    }
                }
            } while (*++idPtr != 0xffffffffu);
        }
    }
    else
    {
        for (int objIndex = 0; objIndex < g_server.m_layerPtrs[modelSlot]->m_entityCount; ++objIndex)
        {
            GeometryObject *object = (GeometryObject *)g_server.m_layerPtrs[modelSlot]->m_entities[objIndex];
            dword objFlags = object->m_flags;
            if ((objFlags & 8) == 0)
                continue;

            if (filterMode != 3)
            {
                int foundIndex = 0;
                dword handle = idList[0];
                if (filterMode == 0)
                {
                    if (handle != 0xffffffffu)
                    {
                        const dword *idCursor = idList;
                        while (1)
                        {
                            if (object->m_id2 == handle)
                                break;
                            ++idCursor;
                            handle = *idCursor;
                            ++foundIndex;
                            if (handle == 0xffffffffu)
                                break;
                        }
                    }
                }
                else
                {
                    if (handle != 0xffffffffu)
                    {
                        const dword *idCursor = idList;
                        while (1)
                        {
                            if (object->m_id3 == handle)
                                break;
                            ++idCursor;
                            handle = *idCursor;
                            ++foundIndex;
                            if (handle == 0xffffffffu)
                                break;
                        }
                    }
                }
                if (idList[foundIndex] == 0xffffffffu)
                    continue;
            }

            if (extraFilter != 0)
            {
                int filterIndex = filterCount;
                if (extraFilter == 8)
                {
                    dword handle = idList[filterCount];
                    if (handle != 0xffffffffu)
                    {
                        const dword *idCursor = &idList[filterCount];
                        while (1)
                        {
                            if (object->m_id2 == handle)
                                break;
                            ++idCursor;
                            handle = *idCursor;
                            ++filterIndex;
                            if (handle == 0xffffffffu)
                                break;
                        }
                    }
                }
                else if (extraFilter == 0x10)
                {
                    dword handle = idList[filterCount];
                    if (handle != 0xffffffffu)
                    {
                        const dword *idCursor = &idList[filterCount];
                        while (1)
                        {
                            if (object->m_id == handle)
                                break;
                            ++idCursor;
                            handle = *idCursor;
                            ++filterIndex;
                            if (handle == 0xffffffffu)
                                break;
                        }
                    }
                }
                else if (extraFilter == 0x18)
                {
                    dword handle = idList[filterCount];
                    if (handle != 0xffffffffu)
                    {
                        const dword *idCursor = &idList[filterCount];
                        while (1)
                        {
                            if (object->m_id3 == handle)
                                break;
                            ++idCursor;
                            handle = *idCursor;
                            ++filterIndex;
                            if (handle == 0xffffffffu)
                                break;
                        }
                    }
                }
                if (idList[filterIndex] != 0xffffffffu)
                    continue;
            }

            float posX = object->m_pos[0];
            float posY = object->m_pos[1];
            float posZ = object->m_pos[2];
            float dx = end[0] - start[0];
            float dy = end[1] - start[1];
            float dz = end[2] - start[2];
            float px = posX - start[0];
            float py = posY - start[1];
            float pz = posZ - start[2];
            float cx = py * dz - pz * dy;
            float cy = pz * dx - px * dz;
            float cz = px * dy - dx * py;
            float radius = object->m_radius;
            float distSq = (cx * cx + cy * cy + cz * cz) / (dy * dy + dz * dz + dx * dx);
            if (!(distSq < radius * radius))
                continue;

            if ((objFlags & 2) && object->m_geometry.m_cacheIndex == -1)
                continue;
            if ((objFlags & 0x40) && !object->m_geometry.m_cacheIndex)
                continue;

            char hit = 0;
            float startLocal[3];
            float endLocal[3];
            TransformWorldToObject(object, posX, posY, posZ, start, end, startLocal, endLocal);

            if ((objFlags & 2) != 0)
            {
                int cacheIndex = object->m_geometry.m_cacheIndex;
                GeometryModelData *modelData = (GeometryModelData *)m_records[cacheIndex].m_parts[0];
                g_activeGroupTable = &modelData->m_groups[0];
                if (modelData->m_useTriangleScan == 0)
                {
                    BspNode *root = (BspNode *)m_records[cacheIndex].m_extra.m_pointer;
                    if (!root)
                        continue;
                    double startD[3] = {startLocal[0], startLocal[1], startLocal[2]};
                    double endD[3] = {endLocal[0], endLocal[1], endLocal[2]};
                    if (TraceBsp(root, startD, endD) && g_treeHitT < g_bestHitDistance)
                    {
                        g_bestHitDistance = g_treeHitT;
                        g_hitGroupIndex = g_bspHitGroupIndex;
                        g_hitTriangleIndex = g_bspHitTriangleIndex;
                        g_hitNormal[0] = g_treeHitNormal[0];
                        g_hitNormal[1] = g_treeHitNormal[1];
                        g_hitNormal[2] = g_treeHitNormal[2];
                        hit = 1;
                    }
                }
                else
                {
                    hit = TraceMeshTriangles(startLocal, endLocal, cacheIndex);
                }
            }

            if ((objFlags & 0x40) != 0)
                hit = IntersectMesh(object->m_geometry.m_mesh, startLocal, endLocal);
            if (hit)
                *objectIdOut = object->m_id;
        }
    }

    *groupOut = g_hitGroupIndex;
    *triangleOut = g_hitTriangleIndex;
    normalOut[0] = g_hitNormal[0];
    normalOut[1] = g_hitNormal[1];
    normalOut[2] = g_hitNormal[2];
    return g_bestHitDistance;
}
