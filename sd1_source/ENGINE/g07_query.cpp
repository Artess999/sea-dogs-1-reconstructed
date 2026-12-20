#include <windows.h>
#include "g_view.h"
#include <math.h>
#include "g07_geometry.h"

static __inline bool ObjectSegmentRangeTest(const GeometryObject *object,
                                   const float *start, const float *end)
{
    float v53 = end[0] - start[0];
    float v54 = end[2] - start[2];
    float v55 = object->m_pos[0] - start[0];
    float v56 = object->m_pos[2] - start[2];
    float v90 = (object->m_pos[1] - start[1]) * v54 -
                v56 * (end[1] - start[1]);
    float v91 = v56 * v53 - v54 * v55;
    float px = object->m_pos[0] - start[0];
    float py = object->m_pos[1] - start[1];
    float pz = object->m_pos[2] - start[2];
    float dx = end[0] - start[0];
    float dy = end[1] - start[1];
    float dz = end[2] - start[2];
    float cz = px * dy - py * dx;
    double cx = v90;
    double cy = v91;
    double distSq = (cx * cx + cy * cy + cz * cz) / (dx * dx + dy * dy + dz * dz);
    double radius = object->m_radius;
    return radius * radius > distSq;
}

static __inline void TransformWorldToObject(const GeometryObject *object,
                                   const float *world, float out[3])
{
    float px = world[0] - object->m_pos[0];
    float py = world[1] - object->m_pos[1];
    float pz = world[2] - object->m_pos[2];
    out[0] = px * object->m_row0[0] + pz * object->m_row0[2] + py * object->m_row0[1];
    out[1] = pz * object->m_row1[2] + py * object->m_row1[1] + px * object->m_row1[0];
    out[2] = px * object->m_row2[0] + pz * object->m_row2[2] + py * object->m_row2[1];
}

// 0x405c70
char EngineGeometry::TraceBsp(BspNode *node, const double *start, const double *end)
{
    double v3;
    double v4;
    while (1)
    {
        v3 = (double)node->m_normal[2] * start[2] +
             (double)node->m_normal[1] * start[1] +
             (double)node->m_normal[0] * start[0] - (double)node->m_d;
        v4 = (double)node->m_normal[2] * end[2] +
             (double)node->m_normal[1] * end[1] +
             (double)node->m_normal[0] * end[0] - (double)node->m_d;
        if (v4 * v3 < 0.0)
            break;
        if (v3 <= 0.0)
        {
            if (!node->m_back)
                return 0;
            node = node->m_back;
        }
        else
        {
            if (!node->m_front)
                return 0;
            node = node->m_front;
        }
    }

    double v48 = end[0] - start[0];
    double v49 = end[1] - start[1];
    double v50 = end[2] - start[2];
    double v32 = v3 / (v3 - v4);
    double point[3];
    point[0] = v32 * v48 + start[0];
    point[1] = v32 * v49 + start[1];
    point[2] = v32 * v50 + start[2];

    BspNode *nearNode;
    BspNode *farNode;
    if (v3 <= 0.0)
    {
        nearNode = node->m_back;
        farNode = node->m_front;
    }
    else
    {
        nearNode = node->m_front;
        farNode = node->m_back;
    }

    if (nearNode && TraceBsp(nearNode, start, point))
    {
        g_treeHitT = (float)(v32 * g_treeHitT);
        return 1;
    }

    dword *idPtr = &node->m_ids[0];
    while (1)
    {
        dword id = *idPtr;
        GeometryGroup *group = g_activeGroupTable[(id >> 16) & 0x7fff];
        GeometryTriangleIndices *triangles = group->GetTriangles();
        GeometryTriangleIndices &tri = triangles[(word)id];
        GeometryVertex *v0 = &group->m_vertices[tri.m_index[0]];
        GeometryVertex *v1 = &group->m_vertices[tri.m_index[1]];
        GeometryVertex *v2 = &group->m_vertices[tri.m_index[2]];

        double v12 = (double)v1->m_x - v0->m_x;
        double v40 = (double)v1->m_y - v0->m_y;
        double v41 = (double)v1->m_z - v0->m_z;
        double v15 = (double)v2->m_x - v0->m_x;
        double v16 = (double)v2->m_y - v0->m_y;
        double v17 = (double)v2->m_z - v0->m_z;
        double v18 = point[0] - v0->m_x;
        double v35 = point[1] - v0->m_y;
        double v37 = point[2] - v0->m_z;
        double v45 = v17 * v40 - v16 * v41;
        double v46 = v15 * v41 - v17 * v12;
        double v47 = v16 * v12 - v15 * v40;

        bool hit = false;
        if ((v37 * v40 - v35 * v41) * v45 +
            (v18 * v41 - v37 * v12) * v46 +
            (v35 * v12 - v18 * v40) * v47 >= 0.0)
        {
            double v21 = (double)v2->m_x - v1->m_x;
            double v22 = (double)v2->m_y - v1->m_y;
            double v23 = (double)v2->m_z - v1->m_z;
            double v36 = point[1] - v1->m_y;
            double v38 = point[2] - v1->m_z;
            double vx = point[0] - v1->m_x;
            if ((v22 * v38 - v23 * v36) * (v23 * v40 - v22 * v41) +
                (v22 * v12 - v21 * v40) * (v21 * v36 - v22 * vx) +
                (v21 * v41 - v23 * v12) * (v23 * vx - v21 * v38) >= 0.0)
            {
                hit = true;
            }
        }

        if (hit)
        {
            g_treeHitT = (float)v32;
            g_bspHitTriangleIndex = (word)id;
            g_bspHitGroupIndex = (id >> 16) & 0x7fff;
            double side = (double)node->m_normal[2] * v50 +
                          (double)node->m_normal[1] * v49 +
                          (double)node->m_normal[0] * v48;
            if (side < 0.0)
            {
                g_treeHitNormal[0] = node->m_normal[0];
                g_treeHitNormal[1] = node->m_normal[1];
                g_treeHitNormal[2] = node->m_normal[2];
            }
            else
            {
                g_treeHitNormal[0] = -node->m_normal[0];
                g_treeHitNormal[1] = -node->m_normal[1];
                g_treeHitNormal[2] = -node->m_normal[2];
            }
            return 1;
        }

        if ((int)id < 0)
            break;
        ++idPtr;
    }

    if (farNode && TraceBsp(farNode, point, end))
    {
        g_treeHitT = (float)((1.0 - v32) * g_treeHitT + v32);
        return 1;
    }
    return 0;
}

// 0x4055e0
char EngineGeometry::TraceMeshTriangles(const float *start, const float *end, int model)
{
    int v4 = model;
    char result = 0;
    char hitFlag = 0;
    GeometryModelData *modelData = (GeometryModelData *)m_records[model].m_parts[0];
    if (modelData->m_groupCount <= 0)
        return result;

    for (int groupIndex = 0; groupIndex < modelData->m_groupCount; ++groupIndex)
    {
        GeometryVertex *vertices;
        GeometryTriangleIndices *indices;
        GeometryGroup *group = G07FetchGroup(reinterpret_cast<G04_CACHE *>(this),
                                             &vertices, &indices, v4, groupIndex);
        for (int triangleIndex = 0; triangleIndex < (int)group->m_triangleCount; ++triangleIndex)
        {
            GeometryTriangleIndices &tri = indices[triangleIndex];
            GeometryVertex *v[3];
            v[0] = &vertices[tri.m_index[0]];
            v[1] = &vertices[tri.m_index[1]];
            v[2] = &vertices[tri.m_index[2]];

            float p[3][3];
            for (int n = 0; n < 3; ++n)
            {
                p[n][0] = v[n]->m_z * group->m_axisZ[0] +
                          group->m_axisY[0] * v[n]->m_y +
                          group->m_axisX[0] * v[n]->m_x + group->m_origin[0];
                p[n][1] = group->m_axisX[1] * v[n]->m_x +
                          v[n]->m_z * group->m_axisZ[1] +
                          v[n]->m_y * group->m_axisY[1] + group->m_origin[1];
                p[n][2] = group->m_axisY[2] * v[n]->m_y +
                          v[n]->m_x * group->m_axisX[2] +
                          v[n]->m_z * group->m_axisZ[2] + group->m_origin[2];
            }

            float v39 = p[1][0] - p[0][0];
            float v40 = p[1][1] - p[0][1];
            float v41 = p[1][2] - p[0][2];
            float v36 = p[2][0] - p[0][0];
            float v37 = p[2][1] - p[0][1];
            float v38 = p[2][2] - p[0][2];
            float v53 = v38 * v40 - v37 * v41;
            float v54 = v41 * v36 - v38 * v39;
            float v55 = v37 * v39 - v40 * v36;

            float v29 = (float)sqrt(v55 * v55 + v54 * v54 + v53 * v53);
            float normalInput[3] = { v53, v54, v55 };
            float normal[3];
            GeometryScaleVector(normal, normalInput, v29);

            double v16 = (double)normal[2] * p[0][2] +
                         (double)normal[1] * p[0][1] +
                         (double)normal[0] * p[0][0];
            float v30 = (float)((double)normal[0] * start[0] +
                                (double)normal[2] * start[2] +
                                (double)normal[1] * start[1] - v16);
            double v17 = (double)normal[2] * end[2] +
                         (double)normal[1] * end[1] +
                         (double)normal[0] * end[0] - v16;
            if (v17 * v30 < 0.0)
            {
                float v31 = (float)(v30 / (v30 - v17));
                if (v31 < g_bestHitDistance)
                {
                    double v18 = (double)end[0] - start[0];
                    float v72 = end[1] - start[1];
                    float v71 = end[2] - start[2];
                    float v78 = v72 * v31;
                    float v79 = v71 * v31;
                    float v56 = (float)(v18 * v31 + start[0]);
                    float v57 = v78 + start[1];
                    float v58 = v79 + start[2];

                    double v19 = (double)v56 - p[0][0];
                    double v20 = (double)v57 - p[0][1];
                    double v21 = (double)v58 - p[0][2];
                    double v59 = v21 * v40 - v20 * v41;
                    double v60 = v41 * v19 - v21 * v39;
                    double v61 = v20 * v39 - v40 * v19;
                    double v82 = v20 * v38 - v21 * v37;
                    double v83 = v21 * v36 - v38 * v19;
                    if ((v19 * v37 - v20 * v36) * v61 + v83 * v60 + v82 * v59 >= 0.0)
                    {
                        double v22 = (double)p[2][0] - p[1][0];
                        double v23 = (double)p[2][1] - p[1][1];
                        double v24 = (double)p[2][2] - p[1][2];
                        double v67 = (double)v56 - p[1][0];
                        double v68 = (double)v57 - p[1][1];
                        double v25 = (double)v58 - p[1][2];
                        double v76 = v68 * v24 - v25 * v23;
                        double v77 = v25 * v22 - v24 * v67;
                        if ((v23 * v67 - v68 * v22) * v61 + v77 * v60 + v76 * v59 < 0.0)
                        {
                            if (v18 * normal[0] + v71 * normal[2] + v72 * normal[1] >= 0.0)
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
                            g_bestHitDistance = v31;
                            hitFlag = 1;
                        }
                    }
                }
            }
        }
    }
    return hitFlag;
}

// 0x406130
char EngineGeometry::IntersectMesh(GeometryMesh *mesh, const float *start, const float *end)
{
    char result = 0;
    int triangleIndex = 0;
    if (mesh->m_triangleCount <= 0)
        return result;

    for (triangleIndex = 0; triangleIndex < mesh->m_triangleCount; ++triangleIndex)
    {
        GeometryMeshTriangle &tri = mesh->m_triangles[triangleIndex];
        GeometryMeshVertex *v0 = &mesh->m_vertices[tri.m_index[0]];
        GeometryMeshVertex *v1 = &mesh->m_vertices[tri.m_index[1]];
        GeometryMeshVertex *v2 = &mesh->m_vertices[tri.m_index[2]];

        float v45 = end[0] - start[0];
        float v46 = end[1] - start[1];
        float v47 = end[2] - start[2];
        float v35 = v0->m_x;
        float v36 = v0->m_y;
        float v37 = v0->m_z;
        float v55 = v1->m_x - v35;
        float v56 = v1->m_y - v36;
        float v57 = v1->m_z - v37;
        float v42 = v2->m_x - v35;
        float v43 = v2->m_y - v36;
        float v44 = v2->m_z - v37;
        float v48 = v44 * v46 - v43 * v47;
        float v49 = v47 * v42 - v44 * v45;
        float v50 = v43 * v45 - v46 * v42;
        double v15 = (double)v50 * v57 + (double)v49 * v56 + (double)v48 * v55;
        if (v15 <= -0.000001 || v15 >= 0.000001)
        {
            float v32 = (float)(1.0 / v15);
            float v30 = start[2] - v37;
            float v29 = start[1] - v36;
            float v28 = start[0] - v35;
            GeometryVec3 relative;
            relative.Set(v28, v29, v30);
            float v39 = relative.m_x;
            float v40 = relative.m_y;
            float v41 = relative.m_z;
            double v17 = ((double)v50 * v41 +
                          (double)v49 * v40 + (double)v48 * v39) * v32;
            float v38 = (float)v17;
            if (v17 >= 0.0f && v38 <= 1.0)
            {
                float v52 = v40 * v57 - v41 * v56;
                float v53 = v41 * v55 - v57 * v39;
                double v18 = (double)v56 * v39 - (double)v40 * v55;
                float v54 = (float)v18;
                double v19 = (v18 * v47 + (double)v53 * v46 + (double)v52 * v45) * v32;
                if (v19 >= 0.0f && v19 + v38 <= 1.0)
                {
                    double v20 = ((double)v53 * v43 + (double)v54 * v44 +
                                  (double)v52 * v42) * v32;
                    if (v20 >= 0.0f && v20 <= 1.0)
                    {
                        g_bestHitDistance = (float)v20;
                        float e1[3] = { v55, v56, v57 };
                        float e2[3] = { v42, v43, v44 };
                        float crossNormal[3];
                        GeometryCross(crossNormal, e1, e2);
                        float len = (float)sqrt(GeometryLengthSquared(crossNormal));
                        float normal[3];
                        GeometryScaleVector(normal, crossNormal, len);
                        float direction[3];
                        GeometrySubtractVector(direction, end, start);
                        if (GeometryDot(normal, direction) >= 0.0)
                        {
                            float neg[3];
                            GeometryNegateVector(neg, normal);
                            g_hitNormal[0] = neg[0];
                            g_hitNormal[1] = neg[1];
                            g_hitNormal[2] = neg[2];
                        }
                        else
                        {
                            g_hitNormal[0] = normal[0];
                            g_hitNormal[1] = normal[1];
                            g_hitNormal[2] = normal[2];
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
double EngineGeometry::TraceModel(int model, const float *start, const float *end,
                                  dword *objectIdOut, dword *groupOut,
                                  dword *triangleOut, float *normalOut,
                                  char flags, const dword *idList)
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
            const dword *p = idList;
            while (*p != 0xffffffffu)
            {
                ++p;
                ++filterCount;
            }
        }
        filterCount++;
    }

    int filterMode = flags & 3;
    if (filterMode != 1)
    {
        LAYER *modelResource = g_server.m_layerPtrs[modelSlot];
        for (int objIndex = 0; objIndex < modelResource->m_entityCount; ++objIndex)
        {
            GeometryObject *object = (GeometryObject *)modelResource->m_entities[objIndex];
            dword objFlags = object->m_flags;
            if ((objFlags & 8) == 0)
                continue;

            if (filterMode != 3)
            {
                int listIndex = 0;
                dword value = idList[0];
                if (filterMode)
                {
                    if (value != 0xffffffffu)
                    {
                        const dword *p = idList;
                        while (value != 0xffffffffu)
                        {
                            if (object->m_id3 == value)
                                break;
                            value = p[1];
                            ++p;
                            ++listIndex;
                        }
                    }
                }
                else if (value != 0xffffffffu)
                {
                    const dword *p = idList;
                    while (value != 0xffffffffu)
                    {
                        if (object->m_id2 == value)
                            break;
                        value = p[1];
                        ++p;
                        ++listIndex;
                    }
                }
                if (idList[listIndex] == 0xffffffffu)
                    continue;
            }

            if (extraFilter)
            {
                int listIndex = filterCount;
                if (extraFilter == 8)
                {
                    dword value = idList[filterCount];
                    const dword *p = &idList[filterCount];
                    while (value != 0xffffffffu)
                    {
                        if (object->m_id2 == value)
                            break;
                        value = p[1];
                        ++p;
                        ++listIndex;
                    }
                }
                else if (extraFilter == 16)
                {
                    dword value = idList[filterCount];
                    const dword *p = &idList[filterCount];
                    while (value != 0xffffffffu)
                    {
                        if (object->m_id == value)
                            break;
                        value = p[1];
                        ++p;
                        ++listIndex;
                    }
                }
                else
                {
                    dword value = idList[filterCount];
                    const dword *p = &idList[filterCount];
                    while (value != 0xffffffffu)
                    {
                        if (object->m_id3 == value)
                            break;
                        value = p[1];
                        ++p;
                        ++listIndex;
                    }
                }
                if (idList[listIndex] != 0xffffffffu)
                    continue;
            }

            if (!ObjectSegmentRangeTest(object, start, end))
                continue;

            if ((objFlags & 2) && object->m_geometry.m_cacheIndex == -1)
                continue;
            if ((objFlags & 0x40) && !object->m_geometry.m_cacheIndex)
                continue;

            char v61 = 0;
            float startLocal[3];
            float endLocal[3];
            TransformWorldToObject(object, start, startLocal);
            TransformWorldToObject(object, end, endLocal);

            if ((objFlags & 2) != 0)
            {
                int cacheIndex = object->m_geometry.m_cacheIndex;
                GeometryModelData *modelData =
                    (GeometryModelData *)m_records[cacheIndex].m_parts[0];
                g_activeGroupTable = &modelData->m_groups[0];
                if (modelData->m_useTriangleScan)
                {
                    v61 = TraceMeshTriangles(startLocal, endLocal, cacheIndex);
                    if ((objFlags & 0x40) != 0)
                        v61 = IntersectMesh(object->m_geometry.m_mesh, startLocal, endLocal);
                    if (v61)
                        *objectIdOut = object->m_id;
                    continue;
                }
                BspNode *root = (BspNode *)m_records[cacheIndex].m_extra.m_pointer;
                if (!root)
                    continue;
                double startD[3] = { startLocal[0], startLocal[1], startLocal[2] };
                double endD[3] = { endLocal[0], endLocal[1], endLocal[2] };
                if (TraceBsp(root, startD, endD) && g_treeHitT < g_bestHitDistance)
                {
                    g_bestHitDistance = g_treeHitT;
                    g_hitGroupIndex = g_bspHitGroupIndex;
                    g_hitTriangleIndex = g_bspHitTriangleIndex;
                    g_hitNormal[0] = g_treeHitNormal[0];
                    g_hitNormal[1] = g_treeHitNormal[1];
                    g_hitNormal[2] = g_treeHitNormal[2];
                    v61 = 1;
                }
                if ((objFlags & 0x40) != 0)
                    v61 = IntersectMesh(object->m_geometry.m_mesh, startLocal, endLocal);
                if (v61)
                    *objectIdOut = object->m_id;
                continue;
            }

            if ((objFlags & 0x40) != 0)
                v61 = IntersectMesh(object->m_geometry.m_mesh, startLocal, endLocal);
            if (v61)
                *objectIdOut = object->m_id;
        }
    }
    else if (idList[0] != 0xffffffffu)
    {
        LAYER *modelResource = g_server.m_layerPtrs[modelSlot];
        const dword *idPtr = idList;
        while (*idPtr != 0xffffffffu)
        {
            GeometryObject *object = (GeometryObject *)modelResource->GetEntity((int)*idPtr);
            if (!object)
            {
                ++idPtr;
                continue;
            }

            if (!ObjectSegmentRangeTest(object, start, end))
            {
                ++idPtr;
                continue;
            }

            dword objFlags = object->m_flags;
            int v28 = objFlags & 2;
            if (v28 && object->m_geometry.m_cacheIndex == -1)
            {
                ++idPtr;
                continue;
            }
            int v29 = objFlags & 0x40;
            if (v29 && !object->m_geometry.m_cacheIndex)
            {
                ++idPtr;
                continue;
            }

            char v61 = 0;
            float startLocal[3];
            float endLocal[3];
            TransformWorldToObject(object, start, startLocal);
            TransformWorldToObject(object, end, endLocal);

            if (!v28)
            {
                if (v29)
                {
                    v61 = IntersectMesh(object->m_geometry.m_mesh, startLocal, endLocal);
                    if (v61)
                        *objectIdOut = object->m_id;
                }
                ++idPtr;
                continue;
            }

            int cacheIndex = object->m_geometry.m_cacheIndex;
            GeometryModelData *modelData =
                (GeometryModelData *)m_records[cacheIndex].m_parts[0];
            g_activeGroupTable = &modelData->m_groups[0];
            if (modelData->m_useTriangleScan)
            {
                v61 = TraceMeshTriangles(startLocal, endLocal, cacheIndex);
                if (v61)
                    *objectIdOut = object->m_id;
                ++idPtr;
                continue;
            }

            BspNode *root = (BspNode *)m_records[cacheIndex].m_extra.m_pointer;
            if (root)
            {
                double startD[3] = { startLocal[0], startLocal[1], startLocal[2] };
                double endD[3] = { endLocal[0], endLocal[1], endLocal[2] };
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
            ++idPtr;
        }
    }

    *groupOut = g_hitGroupIndex;
    *triangleOut = g_hitTriangleIndex;
    normalOut[0] = g_hitNormal[0];
    normalOut[1] = g_hitNormal[1];
    normalOut[2] = g_hitNormal[2];
    return g_bestHitDistance;
}
