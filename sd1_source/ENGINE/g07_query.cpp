#include <windows.h>
#include "cvector.h"
#include "g_view.h"
#include <math.h>
#include "g07_geometry.h"

extern const float g_f_zero;
extern const double g_d_zero;

static __inline void TransformWorldToObject(const ENGINE_ENTITY *geometryObject, float posX, float posY, float posZ,
                                            const float *start, const float *end, float startLocal[3],
                                            float endLocal[3])
{
    float px = start[0] - posX;
    float py = start[1] - posY;
    float pz = start[2] - posZ;
    float ex = end[0] - posX;
    float ey = end[1] - posY;
    float ez = end[2] - posZ;
    startLocal[0] = pz * geometryObject->m_matrix.m4[0][2] + py * geometryObject->m_matrix.m4[0][1]
                    + px * geometryObject->m_matrix.m4[0][0];
    startLocal[1] = px * geometryObject->m_matrix.m4[1][0] + py * geometryObject->m_matrix.m4[1][1]
                    + pz * geometryObject->m_matrix.m4[1][2];
    startLocal[2] = pz * geometryObject->m_matrix.m4[2][2] + py * geometryObject->m_matrix.m4[2][1]
                    + px * geometryObject->m_matrix.m4[2][0];
    endLocal[0] = ez * geometryObject->m_matrix.m4[0][2] + ey * geometryObject->m_matrix.m4[0][1]
                  + ex * geometryObject->m_matrix.m4[0][0];
    endLocal[1] = ex * geometryObject->m_matrix.m4[1][0] + ey * geometryObject->m_matrix.m4[1][1]
                  + ez * geometryObject->m_matrix.m4[1][2];
    endLocal[2] = ez * geometryObject->m_matrix.m4[2][2] + ey * geometryObject->m_matrix.m4[2][1]
                  + ex * geometryObject->m_matrix.m4[2][0];
}

char GEOMETRY::TraceBsp(BspNode *node, const double *start, const double *end)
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
        g_collisionQuery.m_bspTail.m_treeHitT *= splitT;
        return 1;
    }

    int index = 0;
    dword *idPtr = &node->m_ids[0];
    while (1)
    {
        int id = (int)*idPtr;
        GeometryGroup *group = g_collisionQuery.m_activeGroupTable[(id >> 16) & 0x7fff];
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
                    g_collisionQuery.m_bspTail.m_treeHitT = (float)splitT;
                    int hitId = (int)node->m_ids[index];
                    g_collisionQuery.m_bspTail.m_bspHitGroupIndex = (hitId >> 16) & 0x7fff;
                    g_collisionQuery.m_bspHitTriangleIndex = (word)hitId;
                    double side = (double)node->m_normal[2] * dirZ + (double)node->m_normal[1] * dirY
                                  + (double)node->m_normal[0] * dirX;
                    if (side >= g_d_zero)
                    {
                        g_collisionQuery.m_treeHitNormal[1] = -node->m_normal[1];
                        g_collisionQuery.m_treeHitNormal[0] = -node->m_normal[0];
                        g_collisionQuery.m_treeHitNormal[2] = -node->m_normal[2];
                    }
                    else
                    {
                        g_collisionQuery.m_treeHitNormal[1] = node->m_normal[1];
                        g_collisionQuery.m_treeHitNormal[0] = node->m_normal[0];
                        g_collisionQuery.m_treeHitNormal[2] = node->m_normal[2];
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
        g_collisionQuery.m_bspTail.m_treeHitT =
            (float)((g_d_one - splitT) * g_collisionQuery.m_bspTail.m_treeHitT + splitT);
        return 1;
    }
    return 0;
}

static __inline CVECTOR GeometryCrossVector(const CVECTOR &left, const CVECTOR &right)
{
    CVECTOR crossProduct;
    crossProduct.x = left.y * right.z - left.z * right.y;
    crossProduct.y = left.z * right.x - left.x * right.z;
    crossProduct.z = left.x * right.y - left.y * right.x;
    return crossProduct;
}

char GEOMETRY::TraceMeshTriangles(const float *start, const float *end, int model)
{
    char intersected = 0;
    int groupIndex;
    int triangleIndex;
    GeometryVertex *vertices;
    GeometryTriangleIndices *indices;
    GeometryGroup *group;
    GeometryVertex *vertex;
    float triPos[3][3];
    CVECTOR edgeV0V1;
    CVECTOR edgeV0V2;
    CVECTOR cross;
    CVECTOR normalInput;
    float normalLength;
    CVECTOR normalBuffer;
    float planeD, startDist, endDist, hitT;
    CVECTOR hit;
    CVECTOR fromV0;
    CVECTOR baryCross, baryCross2;
    CVECTOR edgeV1V2;
    CVECTOR fromV1;
    CVECTOR edge3Cross;

    for (groupIndex = 0; groupIndex < ((GeometryModelData *)m_records[model].m_lods[0])->m_groupCount; ++groupIndex)
    {
        group = GetTrack((void **)&vertices, (void **)&indices, model, groupIndex);
        for (triangleIndex = 0; triangleIndex < (int)group->m_triangleCount; ++triangleIndex)
        {
            GeometryTriangleIndices &tri = indices[triangleIndex];
            vertex = &vertices[tri.m_index[0]];
            triPos[0][0] = vertex->m_z * group->m_matrix.m20 + group->m_matrix.m10 * vertex->m_y
                           + group->m_matrix.m00 * vertex->m_x + group->m_matrix.m30;
            triPos[0][1] = group->m_matrix.m01 * vertex->m_x + vertex->m_z * group->m_matrix.m21
                           + vertex->m_y * group->m_matrix.m11 + group->m_matrix.m31;
            triPos[0][2] = group->m_matrix.m12 * vertex->m_y + vertex->m_x * group->m_matrix.m02
                           + vertex->m_z * group->m_matrix.m22 + group->m_matrix.m32;

            vertex = &vertices[tri.m_index[1]];
            triPos[1][0] = vertex->m_z * group->m_matrix.m20 + group->m_matrix.m10 * vertex->m_y
                           + group->m_matrix.m00 * vertex->m_x + group->m_matrix.m30;
            triPos[1][1] = group->m_matrix.m01 * vertex->m_x + vertex->m_z * group->m_matrix.m21
                           + vertex->m_y * group->m_matrix.m11 + group->m_matrix.m31;
            triPos[1][2] = group->m_matrix.m12 * vertex->m_y + vertex->m_x * group->m_matrix.m02
                           + vertex->m_z * group->m_matrix.m22 + group->m_matrix.m32;

            vertex = &vertices[tri.m_index[2]];
            triPos[2][0] = vertex->m_z * group->m_matrix.m20 + group->m_matrix.m10 * vertex->m_y
                           + group->m_matrix.m00 * vertex->m_x + group->m_matrix.m30;
            triPos[2][1] = group->m_matrix.m01 * vertex->m_x + vertex->m_z * group->m_matrix.m21
                           + group->m_matrix.m11 * vertex->m_y + group->m_matrix.m31;
            triPos[2][2] = group->m_matrix.m12 * vertex->m_y + vertex->m_x * group->m_matrix.m02
                           + vertex->m_z * group->m_matrix.m22 + group->m_matrix.m32;

            edgeV0V1 = *reinterpret_cast<CVECTOR *>(triPos[1]) - *reinterpret_cast<CVECTOR *>(triPos[0]);
            edgeV0V2 = *reinterpret_cast<CVECTOR *>(triPos[2]) - *reinterpret_cast<CVECTOR *>(triPos[0]);
            cross = GeometryCrossVector(edgeV0V1, edgeV0V2);
            normalInput = cross;
            normalLength = (float)sqrt(cross | cross);
            const float &normalLengthRef = normalLength;
            float *normalPtr = GeometryScaleVector(normalBuffer.v, normalInput.v, normalLengthRef);
            CVECTOR normal = *reinterpret_cast<const CVECTOR *>(normalPtr);

            planeD = normal | *reinterpret_cast<const CVECTOR *>(triPos[0]);
            startDist = (normal | *reinterpret_cast<const CVECTOR *>(start)) - planeD;
            endDist = (normal | *reinterpret_cast<const CVECTOR *>(end)) - planeD;
            if (endDist * startDist < g_f_zero)
            {
                hitT = startDist / (startDist - endDist);
                const float &bestRef = g_collisionQuery.m_bspTail.m_bestHitDistance;
                if (hitT < bestRef)
                {
                    hit =
                        *reinterpret_cast<const CVECTOR *>(start)
                        + (*reinterpret_cast<const CVECTOR *>(end) - *reinterpret_cast<const CVECTOR *>(start)) * hitT;
                    fromV0 = hit - *reinterpret_cast<CVECTOR *>(triPos[0]);
                    baryCross = edgeV0V1 ^ fromV0;
                    baryCross2 = fromV0 ^ edgeV0V2;
                    if ((baryCross2 | baryCross) >= g_d_zero)
                    {
                        edgeV1V2 = *reinterpret_cast<CVECTOR *>(triPos[2]) - *reinterpret_cast<CVECTOR *>(triPos[1]);
                        fromV1 = hit - *reinterpret_cast<CVECTOR *>(triPos[1]);
                        edge3Cross = fromV1 ^ edgeV1V2;
                        if ((edge3Cross | baryCross) < g_d_zero)
                        {
                            if ((normal
                                 | (*reinterpret_cast<const CVECTOR *>(end)
                                    - *reinterpret_cast<const CVECTOR *>(start)))
                                < g_d_zero)
                            {
                                g_collisionQuery.m_hitNormal[0] = normalPtr[0];
                                g_collisionQuery.m_hitNormal[1] = normalPtr[1];
                                g_collisionQuery.m_hitNormal[2] = normalPtr[2];
                            }
                            else
                            {
                                g_collisionQuery.m_hitNormal[0] = -normal.x;
                                g_collisionQuery.m_hitNormal[1] = -normal.y;
                                g_collisionQuery.m_hitNormal[2] = -normal.z;
                            }
                            g_collisionQuery.m_hitGroupIndex = (dword)groupIndex;
                            g_collisionQuery.m_hitTriangleIndex = (dword)triangleIndex;
                            g_collisionQuery.m_bspTail.m_bestHitDistance = hitT;
                            intersected = 1;
                        }
                    }
                }
            }
        }
    }
    return intersected;
}

static __inline GeometryVec3 GeometrySubtractVertices(const GeometryMeshVertex *vertex, const GeometryVec3 &offset)
{
    GeometryVec3 differenceVector;
    float x = vertex->m_x - offset.m_x;
    float y = vertex->m_y - offset.m_y;
    float z = vertex->m_z - offset.m_z;
    differenceVector.m_x = x;
    differenceVector.m_y = y;
    differenceVector.m_z = z;
    return differenceVector;
}

static __inline float GeometryDotInline(const float *left, const float *right)
{
    return left[2] * right[2] + left[1] * right[1] + left[0] * right[0];
}

static __inline GeometryVec3 GeometryCrossInline(const float *left, const float *right)
{
    GeometryVec3 crossProduct;
    crossProduct.m_x = right[2] * left[1] - left[2] * right[1];
    crossProduct.m_y = left[2] * right[0] - right[2] * left[0];
    crossProduct.m_z = left[0] * right[1] - right[0] * left[1];
    return crossProduct;
}

char GEOMETRY::IntersectMesh(GeometryMesh *mesh, const float *start, const float *end)
{
    char intersected = 0;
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
        GeometryVec3 edgeToVertex1 = GeometrySubtractVertices(vertex1, vertex0Vec);
        const float *edgeToVertex1Floats = reinterpret_cast<const float *>(&edgeToVertex1);
        GeometryMeshVertex *vertex2 = &mesh->m_vertices[tri.m_index[2]];
        GeometryVec3 edge2Result;
        edge2Result.m_x = vertex2->m_x - vertex0X;
        edge2Result.m_y = vertex2->m_y - vertex0Y;
        edge2Result.m_z = vertex2->m_z - vertex0Z;
        float edgeToVertex2[3];
        GeometryVec3 *edgeToVertex2View = reinterpret_cast<GeometryVec3 *>(edgeToVertex2);
        *edgeToVertex2View = edge2Result;
        GeometryVec3 crossRayEdge2 = GeometryCrossInline(rayDir, reinterpret_cast<const float *>(&edge2Result));
        float determinant = crossRayEdge2.m_z * edgeToVertex1.m_z + crossRayEdge2.m_y * edgeToVertex1.m_y
                            + crossRayEdge2.m_x * edgeToVertex1.m_x;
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
                GeometryVec3 crossRelEdge1 = GeometryCrossInline(relativeVec, edgeToVertex1Floats);
                float baryV =
                    GeometryDotInline(reinterpret_cast<const float *>(&crossRelEdge1), rayDir) * invDeterminant;
                if (baryV >= g_f_zero && baryV + baryU <= g_d_one)
                {
                    float hitDistance = (crossRelEdge1.m_x * edgeToVertex2[0] + crossRelEdge1.m_z * edgeToVertex2[2]
                                         + crossRelEdge1.m_y * edgeToVertex2[1])
                                        * invDeterminant;
                    if (hitDistance >= g_f_zero && hitDistance <= g_d_one)
                    {
                        g_collisionQuery.m_bspTail.m_bestHitDistance = hitDistance;
                        float crossNormal[3];
                        float *crossPtr = GeometryCross(crossNormal, edgeToVertex1Floats, edgeToVertex2);
                        float length = (float)sqrt(GeometryLengthSquared(crossPtr));
                        float scaledNormal[3];
                        float *scaledPtr = GeometryScaleVector(scaledNormal, crossPtr, length);
                        float normal[3] = {scaledPtr[0], scaledPtr[1], scaledPtr[2]};
                        float direction[3];
                        float *directionPtr = GeometrySubtractVector(direction, end, start);
                        if (GeometryDot(normal, directionPtr) < g_d_zero)
                        {
                            g_collisionQuery.m_hitNormal[0] = normal[0];
                            g_collisionQuery.m_hitNormal[1] = normal[1];
                            g_collisionQuery.m_hitNormal[2] = normal[2];
                        }
                        else
                        {
                            float neg[3];
                            float *negPtr = GeometryNegateVector(neg, normal);
                            g_collisionQuery.m_hitNormal[0] = negPtr[0];
                            g_collisionQuery.m_hitNormal[1] = negPtr[1];
                            g_collisionQuery.m_hitNormal[2] = negPtr[2];
                        }
                        g_collisionQuery.m_hitTriangleIndex = (dword)triangleIndex;
                        g_collisionQuery.m_hitGroupIndex = -1;
                        intersected = 1;
                    }
                }
            }
        }
    }
    return intersected;
}

static __inline char SkipByBoundingSphere(const ENGINE_ENTITY *geometryObject, const float *start, const float *end,
                                          float posX, float posY, float posZ)
{
    float dx = end[0] - start[0];
    float dy = end[1] - start[1];
    float dz = end[2] - start[2];
    float px = posX - start[0];
    float py = posY - start[1];
    float pz = posZ - start[2];
    float cx = py * dz - pz * dy;
    float cy = pz * dx - px * dz;
    float cz = px * dy - dx * py;
    float radius = geometryObject->m_radius;
    float distSq = (cx * cx + cy * cy + cz * cz) / (dy * dy + dz * dz + dx * dx);
    return !(distSq < radius * radius);
}

float GEOMETRY::TraceModel(int model, const float *start, const float *end, dword *objectIdOut, dword *groupOut,
                           dword *triangleOut, float *normalOut, dword flags, const dword *idList)
{
    int modelSlot = g_server.GetCoreIndex(model);
    if (modelSlot < 0)
        return 999.9990234375f;

    g_collisionQuery.m_bspTail.m_bestHitDistance = 999.9990234375f;
    int filterCount = 0;
    int extraFilter = flags & 0x18;
    if (extraFilter != 0 && (flags & 3) != 3)
    {
        if (idList[0] != -1)
        {
            const dword *idCursor = idList;
            do
            {
                ++idCursor;
                ++filterCount;
            } while (*idCursor != -1);
        }
        ++filterCount;
    }

    int filterMode = flags & 3;
    if (filterMode == 1)
    {
        if (idList[0] != -1)
        {
            const dword *idPtr = idList;
            do
            {
                ENGINE_ENTITY *geometryObject = g_server.m_layerPtrs[modelSlot]->GetEntity((int)*idPtr);
                if (!geometryObject)
                    continue;

                float startLocal[3];
                float endLocal[3];
                float posX = geometryObject->m_matrix.m4[3][0];
                float posY = geometryObject->m_matrix.m4[3][1];
                float posZ = geometryObject->m_matrix.m4[3][2];
                if (SkipByBoundingSphere(geometryObject, start, end, posX, posY, posZ))
                    continue;

                dword objFlags = geometryObject->m_fields.m_flags;
                int useCache = objFlags & 2;
                if (useCache && geometryObject->m_fields.m_resourceIndex == -1)
                    continue;
                int useMesh = objFlags & 0x40;
                if (useMesh && !geometryObject->m_fields.m_resourceIndex)
                    continue;

                TransformWorldToObject(geometryObject, posX, posY, posZ, start, end, startLocal, endLocal);

                if (useCache)
                {
                    int cacheIndex = geometryObject->m_fields.m_resourceIndex;
                    GeometryModelData *modelData = (GeometryModelData *)m_records[cacheIndex].m_lods[0];
                    g_collisionQuery.m_activeGroupTable = &modelData->m_groups[0];
                    if (modelData->m_useTriangleScan == 0)
                    {
                        BspNode *root = m_records[cacheIndex].m_bsp.m_root;
                        if (root)
                        {
                            double startD[3] = {startLocal[0], startLocal[1], startLocal[2]};
                            double endD[3] = {endLocal[0], endLocal[1], endLocal[2]};
                            if (TraceBsp(root, startD, endD)
                                && g_collisionQuery.m_bspTail.m_bestHitDistance > g_collisionQuery.m_bspTail.m_treeHitT)
                            {
                                g_collisionQuery.m_bspTail.m_bestHitDistance = g_collisionQuery.m_bspTail.m_treeHitT;
                                g_collisionQuery.m_hitTriangleIndex = g_collisionQuery.m_bspHitTriangleIndex;
                                g_collisionQuery.m_hitGroupIndex = g_collisionQuery.m_bspTail.m_bspHitGroupIndex;
                                g_collisionQuery.m_hitNormal[0] = g_collisionQuery.m_treeHitNormal[0];
                                g_collisionQuery.m_hitNormal[1] = g_collisionQuery.m_treeHitNormal[1];
                                g_collisionQuery.m_hitNormal[2] = g_collisionQuery.m_treeHitNormal[2];
                                *objectIdOut = geometryObject->m_fields.m_id;
                            }
                        }
                    }
                    else
                    {
                        char hit = TraceMeshTriangles(startLocal, endLocal, cacheIndex);
                        if (hit)
                            *objectIdOut = geometryObject->m_fields.m_id;
                    }
                }
                else
                {
                    if (useMesh)
                    {
                        char hit = IntersectMesh(geometryObject->m_fields.m_mesh, startLocal, endLocal);
                        if (hit)
                            *objectIdOut = geometryObject->m_fields.m_id;
                    }
                }
            } while (*++idPtr != -1);
        }
    }
    else
    {
        char hit;
        for (int objIndex = 0; objIndex < g_server.m_layerPtrs[modelSlot]->m_entityCount; ++objIndex)
        {
            ENGINE_ENTITY *geometryObject = g_server.m_layerPtrs[modelSlot]->m_entities[objIndex];
            dword objFlags = geometryObject->m_fields.m_flags;
            if ((objFlags & 8) == 0)
                continue;

            if (filterMode != 3)
            {
                int foundIndex = 0;
                dword handle = idList[0];
                if (filterMode == 0)
                {
                    if (handle != -1)
                    {
                        const dword *idCursor = idList;
                        while (1)
                        {
                            if (geometryObject->m_fields.m_serviceId == handle)
                                break;
                            ++idCursor;
                            handle = *idCursor;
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
                        const dword *idCursor = idList;
                        while (1)
                        {
                            if (geometryObject->m_fields.m_linkId == handle)
                                break;
                            ++idCursor;
                            handle = *idCursor;
                            ++foundIndex;
                            if (handle == -1)
                                break;
                        }
                    }
                }
                if (idList[foundIndex] == -1)
                    continue;
            }

            if (extraFilter != 0)
            {
                int filterIndex = filterCount;
                if (extraFilter == 8)
                {
                    dword handle = idList[filterCount];
                    if (handle != -1)
                    {
                        const dword *idCursor = &idList[filterCount];
                        while (1)
                        {
                            if (geometryObject->m_fields.m_serviceId == handle)
                                break;
                            ++idCursor;
                            handle = *idCursor;
                            ++filterIndex;
                            if (handle == -1)
                                break;
                        }
                    }
                }
                else if (extraFilter == 0x10)
                {
                    dword handle = idList[filterCount];
                    if (handle != -1)
                    {
                        const dword *idCursor = &idList[filterCount];
                        while (1)
                        {
                            if (geometryObject->m_fields.m_id == handle)
                                break;
                            ++idCursor;
                            handle = *idCursor;
                            ++filterIndex;
                            if (handle == -1)
                                break;
                        }
                    }
                }
                else if (extraFilter == 0x18)
                {
                    dword handle = idList[filterCount];
                    if (handle != -1)
                    {
                        const dword *idCursor = &idList[filterCount];
                        while (1)
                        {
                            if (geometryObject->m_fields.m_linkId == handle)
                                break;
                            ++idCursor;
                            handle = *idCursor;
                            ++filterIndex;
                            if (handle == -1)
                                break;
                        }
                    }
                }
                if (idList[filterIndex] != -1)
                    continue;
            }

            hit = 0;
            float startLocal[3];
            float endLocal[3];
            float posX = geometryObject->m_matrix.m4[3][0];
            float posY = geometryObject->m_matrix.m4[3][1];
            float posZ = geometryObject->m_matrix.m4[3][2];
            if (SkipByBoundingSphere(geometryObject, start, end, posX, posY, posZ))
                continue;

            if ((objFlags & 2) && geometryObject->m_fields.m_resourceIndex == -1)
                continue;
            if ((objFlags & 0x40) && !geometryObject->m_fields.m_resourceIndex)
                continue;

            TransformWorldToObject(geometryObject, posX, posY, posZ, start, end, startLocal, endLocal);

            if ((objFlags & 2) != 0)
            {
                int cacheIndex = geometryObject->m_fields.m_resourceIndex;
                GeometryModelData *modelData = (GeometryModelData *)m_records[cacheIndex].m_lods[0];
                g_collisionQuery.m_activeGroupTable = &modelData->m_groups[0];
                if (modelData->m_useTriangleScan == 0)
                {
                    BspNode *root = m_records[cacheIndex].m_bsp.m_root;
                    if (!root)
                        continue;
                    double startD[3] = {startLocal[0], startLocal[1], startLocal[2]};
                    double endD[3] = {endLocal[0], endLocal[1], endLocal[2]};
                    if (TraceBsp(root, startD, endD)
                        && g_collisionQuery.m_bspTail.m_bestHitDistance > g_collisionQuery.m_bspTail.m_treeHitT)
                    {
                        g_collisionQuery.m_bspTail.m_bestHitDistance = g_collisionQuery.m_bspTail.m_treeHitT;
                        g_collisionQuery.m_hitGroupIndex = g_collisionQuery.m_bspTail.m_bspHitGroupIndex;
                        g_collisionQuery.m_hitTriangleIndex = g_collisionQuery.m_bspHitTriangleIndex;
                        g_collisionQuery.m_hitNormal[0] = g_collisionQuery.m_treeHitNormal[0];
                        g_collisionQuery.m_hitNormal[1] = g_collisionQuery.m_treeHitNormal[1];
                        g_collisionQuery.m_hitNormal[2] = g_collisionQuery.m_treeHitNormal[2];
                        hit = 1;
                    }
                }
                else
                {
                    hit = TraceMeshTriangles(startLocal, endLocal, cacheIndex);
                }
            }

            if ((objFlags & 0x40) != 0)
                hit = IntersectMesh(geometryObject->m_fields.m_mesh, startLocal, endLocal);
            if (hit)
                *objectIdOut = geometryObject->m_fields.m_id;
        }
    }

    *groupOut = g_collisionQuery.m_hitGroupIndex;
    *triangleOut = g_collisionQuery.m_hitTriangleIndex;
    normalOut[0] = g_collisionQuery.m_hitNormal[0];
    normalOut[1] = g_collisionQuery.m_hitNormal[1];
    normalOut[2] = g_collisionQuery.m_hitNormal[2];
    return g_collisionQuery.m_bspTail.m_bestHitDistance;
}
