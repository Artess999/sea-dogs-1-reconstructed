#include <windows.h>
#include "g_view.h"
#include <math.h>
#include "g07_geometry.h"

struct GeometryFileHeader
{
    dword m_version;    // +0x00
    dword m_countA;     // +0x04
    dword m_countB;     // +0x08
    dword m_extra;      // +0x0c
    dword m_dataBytes;  // +0x10
};

static G04_CACHE *GetGlobalG04Cache()
{
    return ViewAs<G04_CACHE>(&g_geometryCache);
}

// The serialized BSP (version 1) stores child links as byte offsets from the
// output node block; this typed cursor keeps the offset conversion in one
// place.
union BSP_ADDRESS_VIEW
{
    BspNode *m_node;
    byte *m_bytes;
};

static BspNode *BspNodeAtByteOffset(BspNode *base, dword byteOffset)
{
    BSP_ADDRESS_VIEW view;
    view.m_node = base;
    view.m_bytes += byteOffset;
    return view.m_node;
}

static BspNode *BspNodeFromWordCursor(dword *cursor)
{
    return reinterpret_cast<BspNode *>(cursor);
}

struct BSP_OUTPUT_CURSOR
{
    BspNode *m_node;

    BSP_OUTPUT_CURSOR(BspNode *node) : m_node(node)
    {
    }

    BspNode *Node() const
    {
        return m_node;
    }

    dword *Ids() const
    {
        return &m_node->m_ids[0];
    }

    void Advance(dword *idEnd)
    {
        m_node = BspNodeFromWordCursor(idEnd);
    }
};

static __inline double PointPlaneDistance(const GeometryVertexKey &key, const double planeNormal[3], double planeD,
                                          dword key0, dword key1, dword key2)
{
    if (key.m_index == key0 || key.m_index == key1 || key.m_index == key2)
        return 0.0;
    return planeNormal[0] * key.m_x + planeNormal[1] * key.m_y + planeNormal[2] * key.m_z - planeD;
}

// 0x403140
BspNode *BspBuildNode::Build(GeometryTriangle **triangles, int count)
{
    g_bestScore = 0xffffffffu;
    g_bestTriangleIndex = 0;

    if (count <= 10)
    {
        for (g_candidateLoop = 0; g_candidateLoop < count; ++g_candidateLoop)
        {
            g_curSplitCount = 0;
            g_frontCount = 0;
            m_backCount = 0;

            GeometryTriangle *candidate = triangles[g_candidateLoop];
            g_currentTriangle = candidate;
            g_planeKey0 = candidate->m_v[0].m_index;
            g_planeKey1 = candidate->m_v[1].m_index;
            g_planeKey2 = candidate->m_v[2].m_index;
            g_candidateNormal = candidate->m_normal;
            g_candidatePlaneD = candidate->m_d;

            g_otherLoop = 0;
            while (1)
            {
                if (g_otherLoop != g_candidateLoop)
                {
                    GeometryTriangle *other = triangles[g_otherLoop];
                    g_currentTriangle = other;

                    g_vertexDistances[0] = PointPlaneDistance(other->m_v[0], g_candidateNormal, g_candidatePlaneD,
                                                              g_planeKey0, g_planeKey1, g_planeKey2);
                    g_vertexDistances[1] = PointPlaneDistance(other->m_v[1], g_candidateNormal, g_candidatePlaneD,
                                                              g_planeKey0, g_planeKey1, g_planeKey2);
                    g_vertexDistances[2] = PointPlaneDistance(other->m_v[2], g_candidateNormal, g_candidatePlaneD,
                                                              g_planeKey0, g_planeKey1, g_planeKey2);

                    if (g_vertexDistances[0] * g_vertexDistances[0] >= (0.00001 * 0.00001)
                        || g_vertexDistances[1] * g_vertexDistances[1] >= (0.00001 * 0.00001)
                        || g_vertexDistances[2] * g_vertexDistances[2] >= (0.00001 * 0.00001))
                    {
                        if (g_vertexDistances[0] < -0.00001 || g_vertexDistances[1] < -0.00001
                            || g_vertexDistances[2] < -0.00001)
                        {
                            if (g_vertexDistances[0] > 0.00001 || g_vertexDistances[1] > 0.00001
                                || g_vertexDistances[2] > 0.00001)
                                ++g_curSplitCount;
                            else
                                ++m_backCount;
                        }
                        else
                        {
                            ++g_frontCount;
                        }
                    }
                }

                ++g_otherLoop;
                if (g_otherLoop >= count)
                    break;
            }

            int back = m_backCount;
            int front = g_frontCount;
            int diff;
            if (front <= back)
                diff = back - front;
            else
                diff = front - back;
            g_curScore = diff + 10 * g_curSplitCount;
            if ((dword)g_curScore < g_bestScore)
            {
                g_bestTriangleIndex = g_candidateLoop;
                g_bestScore = (dword)g_curScore;
                g_bestBackCount = back;
                g_bestFrontCount = front;
                g_bestSplitCount = g_curSplitCount;
            }
        }
    }
    else
    {
        int bits = (int)ceil(log((double)count) / log(2.0));
        int bitIndex = 0;
        if (bits > 0)
        {
            int bitPos = g_geometryBitPosition;
            do
            {
                int value =
                    (((g_geometryBitBuffer[bitPos >> 3] >> (bitPos & 7)) & 1) << bitIndex) | g_bestTriangleIndex;
                ++bitPos;
                ++bitIndex;
                g_bestTriangleIndex = value;
            } while (bitIndex < bits);
            g_geometryBitPosition = bitPos;
        }
    }

    BspNode *record = g_bspNodeWrite;
    g_planeTriangle = *triangles[g_bestTriangleIndex];
    record->m_normal[0] = (float)g_planeTriangle.m_normal[0];
    record->m_normal[1] = (float)g_planeTriangle.m_normal[1];
    record->m_normal[2] = (float)g_planeTriangle.m_normal[2];
    record->m_d = (float)g_planeTriangle.m_d;
    m_record = record;

    g_bspIdWrite = &record->m_ids[0];
    m_frontTriangles = static_cast<GeometryTriangle **>(::operator new(8 * count));
    m_backTriangles = static_cast<GeometryTriangle **>(::operator new(8 * count));
    m_backCount = 0;
    *g_bspIdWrite = g_planeTriangle.m_id;
    ++g_bspIdWrite;
    g_frontCount = 0;
    g_nodeIdCount = 1;
    g_otherLoop = 0;

    if (count > 0)
    {
        while (1)
        {
            GeometryTriangle *triangle = triangles[g_otherLoop];
            g_currentTriangle = triangle;

            g_vertexDistances[0] = PointPlaneDistance(triangle->m_v[0], g_planeTriangle.m_normal, g_planeTriangle.m_d,
                                                      g_planeTriangle.m_v[0].m_index, g_planeTriangle.m_v[1].m_index,
                                                      g_planeTriangle.m_v[2].m_index);
            g_vertexDistances[1] = PointPlaneDistance(triangle->m_v[1], g_planeTriangle.m_normal, g_planeTriangle.m_d,
                                                      g_planeTriangle.m_v[0].m_index, g_planeTriangle.m_v[1].m_index,
                                                      g_planeTriangle.m_v[2].m_index);
            g_vertexDistances[2] = PointPlaneDistance(triangle->m_v[2], g_planeTriangle.m_normal, g_planeTriangle.m_d,
                                                      g_planeTriangle.m_v[0].m_index, g_planeTriangle.m_v[1].m_index,
                                                      g_planeTriangle.m_v[2].m_index);

            if (g_vertexDistances[0] * g_vertexDistances[0] < (0.00001 * 0.00001)
                && g_vertexDistances[1] * g_vertexDistances[1] < (0.00001 * 0.00001)
                && g_vertexDistances[2] * g_vertexDistances[2] < (0.00001 * 0.00001))
            {
                int found = 0;
                if (g_nodeIdCount > 0)
                {
                    dword *idCursor = g_bspIdWrite - 1;
                    while (found < g_nodeIdCount)
                    {
                        if (*idCursor == triangle->m_id)
                            break;
                        ++found;
                        --idCursor;
                    }
                }
                if (found == g_nodeIdCount)
                {
                    *g_bspIdWrite = triangle->m_id;
                    ++g_bspIdWrite;
                    ++g_nodeIdCount;
                }
                ::operator delete(triangle);
            }
            else if (!(g_vertexDistances[0] < -0.00001 || g_vertexDistances[1] < -0.00001
                       || g_vertexDistances[2] < -0.00001))
            {
                m_frontTriangles[g_frontCount] = triangle;
                ++g_frontCount;
            }
            else if (!(g_vertexDistances[0] > 0.00001 || g_vertexDistances[1] > 0.00001
                       || g_vertexDistances[2] > 0.00001))
            {
                m_backTriangles[m_backCount] = triangle;
                ++m_backCount;
            }
            else
            {
                int odd;
                if (g_vertexDistances[2] * g_vertexDistances[1] < 0.0)
                {
                    odd = 1;
                    if (g_vertexDistances[2] * g_vertexDistances[0] < 0.0)
                        odd = 2;
                }
                else
                {
                    odd = 0;
                }
                g_oddVertex = odd;
                int next = odd + 1;
                if (next > 2)
                    next = odd - 2;
                g_nextVertexIndex = next;
                int prev = odd - 1;
                if (prev < 0)
                    prev += 3;
                g_prevVertexIndex = prev;

                double product = g_vertexDistances[odd] * g_vertexDistances[next];
                double dOdd = g_vertexDistances[odd];
                double denominator1;
                if (product < 0.0)
                    denominator1 = dOdd - g_vertexDistances[next];
                else
                    denominator1 = dOdd + g_vertexDistances[next];
                double fraction1 = dOdd / denominator1;
                if (fraction1 < 0.0)
                    fraction1 = -fraction1;

                double edgeDx1 = triangle->m_v[next].m_x - triangle->m_v[odd].m_x;
                double edgeDy1 = triangle->m_v[next].m_y - triangle->m_v[odd].m_y;
                double edgeDz1 = triangle->m_v[next].m_z - triangle->m_v[odd].m_z;
                g_intersection1.m_x = edgeDx1 * fraction1 + triangle->m_v[odd].m_x;
                g_intersection1.m_y = edgeDy1 * fraction1 + triangle->m_v[odd].m_y;
                g_intersection1.m_z = edgeDz1 * fraction1 + triangle->m_v[odd].m_z;
                g_intersection1.m_index = (dword)g_nextVertexKey;
                ++g_nextVertexKey;

                double denominator2;
                if (product < 0.0)
                    denominator2 = dOdd - g_vertexDistances[prev];
                else
                    denominator2 = g_vertexDistances[prev] + dOdd;
                double fraction2 = dOdd / denominator2;
                if (fraction2 < 0.0)
                    fraction2 = -fraction2;
                g_secondEdgeT = fraction2;

                double edgeDx2 = triangle->m_v[prev].m_x - triangle->m_v[odd].m_x;
                double edgeDy2 = triangle->m_v[prev].m_y - triangle->m_v[odd].m_y;
                double edgeDz2 = triangle->m_v[prev].m_z - triangle->m_v[odd].m_z;
                g_intersection2.m_x = edgeDx2 * fraction2 + triangle->m_v[odd].m_x;
                g_intersection2.m_y = edgeDy2 * fraction2 + triangle->m_v[odd].m_y;
                g_intersection2.m_z = edgeDz2 * fraction2 + triangle->m_v[odd].m_z;
                g_intersection2.m_index = (dword)g_nextVertexKey;
                ++g_nextVertexKey;

                GeometryTriangle *triangleA = new GeometryTriangle();
                g_lastAllocatedTriangle = triangleA;
                triangleA->m_id = triangle->m_id;
                triangleA->m_normal[0] = triangle->m_normal[0];
                triangleA->m_normal[1] = triangle->m_normal[1];
                triangleA->m_normal[2] = triangle->m_normal[2];
                triangleA->m_d = triangle->m_d;
                triangleA->m_v[0] = triangle->m_v[odd];
                triangleA->m_v[1] = g_intersection1;
                triangleA->m_v[2] = g_intersection2;
                if (dOdd < 0.0)
                {
                    m_backTriangles[m_backCount] = triangleA;
                    ++m_backCount;
                }
                else
                {
                    m_frontTriangles[g_frontCount] = triangleA;
                    ++g_frontCount;
                }

                GeometryTriangle *triangleB = new GeometryTriangle();
                g_lastAllocatedTriangle = triangleB;
                triangleB->m_id = triangle->m_id;
                triangleB->m_normal[0] = triangle->m_normal[0];
                triangleB->m_normal[1] = triangle->m_normal[1];
                triangleB->m_normal[2] = triangle->m_normal[2];
                triangleB->m_d = triangle->m_d;
                triangleB->m_v[0] = g_intersection1;
                triangleB->m_v[1] = triangle->m_v[next];
                triangleB->m_v[2] = triangle->m_v[prev];
                if (dOdd >= 0.0)
                {
                    m_backTriangles[m_backCount] = triangleB;
                    ++m_backCount;
                }
                else
                {
                    m_frontTriangles[g_frontCount] = triangleB;
                    ++g_frontCount;
                }

                GeometryTriangle *triangleC = new GeometryTriangle();
                g_lastAllocatedTriangle = triangleC;
                triangleC->m_id = triangle->m_id;
                triangleC->m_normal[0] = triangle->m_normal[0];
                triangleC->m_normal[1] = triangle->m_normal[1];
                triangleC->m_normal[2] = triangle->m_normal[2];
                triangleC->m_d = triangle->m_d;
                triangleC->m_v[0] = g_intersection2;
                triangleC->m_v[1] = g_intersection1;
                triangleC->m_v[2] = triangle->m_v[prev];
                if (dOdd >= 0.0)
                {
                    m_backTriangles[m_backCount] = triangleC;
                    ++m_backCount;
                }
                else
                {
                    m_frontTriangles[g_frontCount] = triangleC;
                    ++g_frontCount;
                }

                ::operator delete(triangle);
            }

            ++g_otherLoop;
            if (g_otherLoop >= count)
                break;
        }
    }

    g_bspIdWrite[-1] |= 0x80000000u;
    g_bspNodeWrite = BspNodeFromWordCursor(g_bspIdWrite);
    ::operator delete(triangles);

    BspNode *result = m_record;
    if (g_frontCount > 0)
    {
        m_frontChild = new BspBuildNode();
        result->m_front = m_frontChild->Build(m_frontTriangles, g_frontCount);
    }
    else
    {
        m_frontChild = 0;
        result->m_front = 0;
    }

    if (m_backCount > 0)
    {
        m_backChild = new BspBuildNode();
        result->m_back = m_backChild->Build(m_backTriangles, m_backCount);
    }
    else
    {
        m_backChild = 0;
        result->m_back = 0;
    }
    return result;
}

// 0x403db0
BspNode *EngineGeometry::LoadGeometry(int model, HANDLE hFile)
{
    GeometryFileHeader header;
    DWORD bytesRead;

    ReadFile(hFile, &header, 0x14, &bytesRead, 0);
    if (header.m_version == 1)
    {
        dword *source = static_cast<dword *>(::operator new(4 * ((int)header.m_dataBytes / 4)));
        BspNode *outBase = static_cast<BspNode *>(::operator new(
            4 * ((((unsigned int)(24 * (header.m_countA + header.m_countB))) >> 2) + (int)header.m_dataBytes / 4)));
        ReadFile(hFile, source, header.m_dataBytes, &bytesRead, 0);

        BSP_OUTPUT_CURSOR outCursor(outBase);
        dword *src = source;
        for (int i = 0; i < (int)(header.m_countB + header.m_countA); ++i)
        {
            BspNode *node = outCursor.Node();
            if (*src)
                node->m_front = BspNodeAtByteOffset(outBase, *src);
            else
                node->m_front = 0;
            ++src;
            if (*src)
                node->m_back = BspNodeAtByteOffset(outBase, *src);
            else
                node->m_back = 0;
            ++src;

            dword *idWrite = outCursor.Ids();
            while ((int)*src >= 0)
            {
                *idWrite = *src;
                ++idWrite;
                ++src;
            }
            *idWrite = *src;
            ++idWrite;
            ++src;

            GeometryVertex *vertices;
            GeometryTriangleIndices *indices;
            dword firstId = node->m_ids[0];
            G07FetchGroup(reinterpret_cast<G04_CACHE *>(this), &vertices, &indices, model,
                          (firstId & 0x7fff0000u) >> 16);
            GeometryTriangleIndices &triIndices = indices[firstId & 0xffffu];
            GeometryVertex *vertex0 = &vertices[triIndices.m_index[0]];
            GeometryVertex *vertex1 = &vertices[triIndices.m_index[1]];
            GeometryVertex *vertex2 = &vertices[triIndices.m_index[2]];

            double point0[3] = {vertex0->m_x, vertex0->m_y, vertex0->m_z};
            double point1[3] = {vertex1->m_x, vertex1->m_y, vertex1->m_z};
            double point2[3] = {vertex2->m_x, vertex2->m_y, vertex2->m_z};
            double edge1[3] = {point1[0] - point0[0], point1[1] - point0[1], point1[2] - point0[2]};
            double edge2[3] = {point2[0] - point0[0], point2[1] - point0[1], point2[2] - point0[2]};
            double nx = edge1[1] * edge2[2] - edge1[2] * edge2[1];
            double ny = edge1[2] * edge2[0] - edge1[0] * edge2[2];
            double nz = edge1[0] * edge2[1] - edge1[1] * edge2[0];
            double len = sqrt(nx * nx + ny * ny + nz * nz);
            double inv = 1.0 / len;
            nx *= inv;
            ny *= inv;
            nz *= inv;
            node->m_normal[0] = (float)nx;
            node->m_normal[1] = (float)ny;
            node->m_normal[2] = (float)nz;
            node->m_d = (float)(nz * point0[2] + ny * point0[1] + nx * point0[0]);

            outCursor.Advance(idWrite);
        }

        ::operator delete(source);
        return outBase;
    }

    BspNode *outBase = static_cast<BspNode *>(
        ::operator new(4 * (header.m_extra + (((unsigned int)(24 * (header.m_countA + header.m_countB))) >> 2))));
    g_geometryBitBuffer = static_cast<byte *>(::operator new(header.m_dataBytes));
    g_geometryBitPosition = 0;
    ReadFile(hFile, g_geometryBitBuffer, header.m_dataBytes, &bytesRead, 0);

    int totalTriangles = 0;
    G04_CACHE *globalGeometry = GetGlobalG04Cache();
    int groupCount = globalGeometry->GetFrameCount(model);
    for (int j = 0; j < groupCount; ++j)
    {
        GeometryVertex *vertices;
        GeometryTriangleIndices *indices;
        GeometryGroup *group = G07FetchGroup(globalGeometry, &vertices, &indices, model, j);
        totalTriangles += group->m_triangleCount;
    }

    GeometryTriangle **triangleList = static_cast<GeometryTriangle **>(::operator new(4 * totalTriangles));
    int triangleCount = 0;
    for (int j2 = 0; j2 < groupCount; ++j2)
    {
        GeometryVertex *vertices;
        GeometryTriangleIndices *indices;
        GeometryGroup *group = G07FetchGroup(globalGeometry, &vertices, &indices, model, j2);
        for (int k = 0; k < (int)group->m_triangleCount; ++k)
        {
            GeometryTriangle *triangle = new GeometryTriangle();
            const GeometryTriangleIndices &triIndices = indices[k];
            for (int n = 0; n < 3; ++n)
            {
                GeometryVertex *vertex = &vertices[triIndices.m_index[n]];
                triangle->m_v[n].m_x = (double)vertex->m_x;
                triangle->m_v[n].m_y = (double)vertex->m_y;
                triangle->m_v[n].m_z = (double)vertex->m_z;
                int ii = 0;
                while (ii < (int)group->m_vertexCount
                       && (vertices[ii].m_x != vertex->m_x || vertices[ii].m_y != vertex->m_y
                           || vertices[ii].m_z != vertex->m_z))
                {
                    ++ii;
                }
                triangle->m_v[n].m_index = (dword)ii | ((dword)j2 << 16);
            }

            double point0[3] = {triangle->m_v[0].m_x, triangle->m_v[0].m_y, triangle->m_v[0].m_z};
            double point1[3] = {triangle->m_v[1].m_x, triangle->m_v[1].m_y, triangle->m_v[1].m_z};
            double point2[3] = {triangle->m_v[2].m_x, triangle->m_v[2].m_y, triangle->m_v[2].m_z};
            double edge1[3] = {point1[0] - point0[0], point1[1] - point0[1], point1[2] - point0[2]};
            double edge2[3] = {point2[0] - point0[0], point2[1] - point0[1], point2[2] - point0[2]};
            double nx = edge1[1] * edge2[2] - edge1[2] * edge2[1];
            double ny = edge1[2] * edge2[0] - edge1[0] * edge2[2];
            double nz = edge1[0] * edge2[1] - edge1[1] * edge2[0];
            double len = sqrt(nx * nx + ny * ny + nz * nz);
            double inv = 1.0 / len;
            triangle->m_normal[0] = nx * inv;
            triangle->m_normal[1] = ny * inv;
            triangle->m_normal[2] = nz * inv;
            triangle->m_d = point0[0] * triangle->m_normal[0] + point0[1] * triangle->m_normal[1]
                            + point0[2] * triangle->m_normal[2];
            triangle->m_id = (dword)k | ((dword)j2 << 16);
            triangleList[triangleCount++] = triangle;
        }
    }

    g_nextVertexKey = triangleList[triangleCount - 1]->m_v[2].m_index + 1;
    g_bspNodeWrite = outBase;
    BspBuildNode *tree = new BspBuildNode();
    tree->Build(triangleList, totalTriangles);
    ::operator delete(g_geometryBitBuffer);
    if (tree)
        delete tree;
    return outBase;
}
