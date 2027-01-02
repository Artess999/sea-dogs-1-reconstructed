#include <windows.h>
#include "g_view.h"
#include <math.h>
#include <string.h>
#include <stddef.h>
#include "g07_geometry.h"

enum
{
    BSP_SPLIT_OUTPUT_PER_SIDE = 2
};

struct GeometryFileHeader
{
    dword m_version;
    dword m_countA;
    dword m_countB;
    dword m_extraWords;
    dword m_dataBytes;
};

static __inline int BspSourceWordCount(dword byteCount)
{
    return (int)byteCount / (int)sizeof(dword);
}

static __inline dword BspNodeStorageWordCount(dword nodeCount)
{
    return (unsigned int)(offsetof(BspNode, m_ids) * nodeCount) / sizeof(dword);
}

static __inline BspNode *BspNodeAtByteOffset(BspNode *base, dword byteOffset)
{
    return reinterpret_cast<BspNode *>(reinterpret_cast<byte *>(base) + byteOffset);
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

static __inline bool GetPointPlaneDot(const double *point, dword vertexKey, const double *planeNormal, dword firstKey,
                                      dword secondKey, dword thirdKey, double *dotProduct)
{
    g_tempVertexKey = vertexKey;
    if (vertexKey == firstKey || vertexKey == secondKey || vertexKey == thirdKey)
        return false;
    double dot = planeNormal[0] * point[0];
    dot += planeNormal[1] * point[1];
    dot += planeNormal[2] * point[2];
    *dotProduct = dot;
    return true;
}

struct DoubleVector
{
    double m_x;
    double m_y;
    double m_z;
};

struct BspBuildScratch
{
    DoubleVector m_intersection2;
    DoubleVector m_intersection1;
    DoubleVector m_scaled2;
    DoubleVector m_scaled1;
    DoubleVector m_edge2;
    DoubleVector m_edge1;
    double m_planeDot[ENGINE_VECTOR_COMPONENT_COUNT];
};

static __inline void CopyIntersectionPosition(GeometryVertexKey &vertex, const DoubleVector &position)
{
    memcpy(&vertex.m_x, &position, sizeof(position));
}

static __inline void SubtractVertexPosition(DoubleVector &outPosition, const double *to, const double *from)
{
    outPosition.m_x = to[0] - from[0];
    outPosition.m_y = to[1] - from[1];
    outPosition.m_z = to[2] - from[2];
}

static __inline void ScalePosition(DoubleVector &outPosition, const DoubleVector &in, double scale)
{
    outPosition.m_x = in.m_x * scale;
    outPosition.m_y = in.m_y * scale;
    outPosition.m_z = in.m_z * scale;
}

static __inline void OffsetPosition(DoubleVector &outPosition, const DoubleVector &in, const double *origin)
{
    outPosition.m_x = in.m_x + origin[0];
    outPosition.m_y = in.m_y + origin[1];
    outPosition.m_z = in.m_z + origin[2];
}

BspNode *BspBuildNode::Build(GeometryTriangle **triangles, int triangleCount)
{
    BspBuildScratch scratch;
    double product;
    double denominator1;
    double fraction1;
    double denominator2;

    g_bestScore = -1;
    g_bestTriangleIndex = 0;

    if (triangleCount > 10)
    {
        int bits = (int)ceil(log((double)triangleCount) / log(2.0));
        int bitIndex = 0;
        if (bits > 0)
        {
            int bitPos = g_geometryBitPosition;
            do
            {
                g_bestTriangleIndex |= ((g_geometryBitBuffer[bitPos >> 3] >> (bitPos & 7)) & 1) << bitIndex;
                ++bitPos;
                ++bitIndex;
            } while (bitIndex < bits);
            g_geometryBitPosition = bitPos;
        }
    }
    else
    {
        for (g_candidateLoop = 0; g_candidateLoop < triangleCount; ++g_candidateLoop)
        {
            g_curSplitCount = 0;
            g_frontCount = 0;
            m_backCount = 0;

            GeometryTriangle *candidate = triangles[g_candidateLoop];
            g_planeKey0 = candidate->m_v[0].m_index;
            g_planeKey1 = candidate->m_v[1].m_index;
            g_planeKey2 = candidate->m_v[2].m_index;
            g_candidateNormal = candidate->m_normal;
            g_candidatePlaneD = candidate->m_d;

            for (g_otherLoop = 0; g_otherLoop < triangleCount; ++g_otherLoop)
            {
                if (g_otherLoop == g_candidateLoop)
                    continue;

                g_currentTriangle = triangles[g_otherLoop];
                if (GetPointPlaneDot(&g_currentTriangle->m_v[0].m_x, g_currentTriangle->m_v[0].m_index,
                                     g_candidateNormal, g_planeKey0, g_planeKey1, g_planeKey2, &scratch.m_planeDot[2]))
                    g_vertexDistances[0] = scratch.m_planeDot[2] - g_candidatePlaneD;
                else
                    g_vertexDistances[0] = 0.0;
                if (GetPointPlaneDot(&g_currentTriangle->m_v[1].m_x, g_currentTriangle->m_v[1].m_index,
                                     g_candidateNormal, g_planeKey0, g_planeKey1, g_planeKey2, &scratch.m_planeDot[1]))
                    g_vertexDistances[1] = scratch.m_planeDot[1] - g_candidatePlaneD;
                else
                    g_vertexDistances[1] = 0.0;
                if (GetPointPlaneDot(&g_currentTriangle->m_v[2].m_x, g_currentTriangle->m_v[2].m_index,
                                     g_candidateNormal, g_planeKey0, g_planeKey1, g_planeKey2, &scratch.m_planeDot[0]))
                    g_vertexDistances[2] = scratch.m_planeDot[0] - g_candidatePlaneD;
                else
                    g_vertexDistances[2] = 0.0;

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

            int diff;
            if (g_frontCount > m_backCount)
                diff = g_frontCount - m_backCount;
            else
                diff = m_backCount - g_frontCount;
            g_curScore = 10 * g_curSplitCount + diff;
            if ((dword)g_curScore < g_bestScore)
            {
                g_bestTriangleIndex = g_candidateLoop;
                g_bestScore = (dword)g_curScore;
                g_bestBackCount = m_backCount;
                g_bestFrontCount = g_frontCount;
                g_bestSplitCount = g_curSplitCount;
            }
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
    m_frontTriangles = static_cast<GeometryTriangle **>(
        ::operator new(sizeof(GeometryTriangle *) * BSP_SPLIT_OUTPUT_PER_SIDE * triangleCount));
    m_backTriangles = static_cast<GeometryTriangle **>(
        ::operator new(sizeof(GeometryTriangle *) * BSP_SPLIT_OUTPUT_PER_SIDE * triangleCount));
    m_backCount = 0;
    *g_bspIdWrite = g_planeTriangle.m_id;
    ++g_bspIdWrite;
    g_frontCount = 0;
    g_nodeIdCount = 1;

    for (g_otherLoop = 0; g_otherLoop < triangleCount; ++g_otherLoop)
    {
        g_currentTriangle = triangles[g_otherLoop];

        if (GetPointPlaneDot(&g_currentTriangle->m_v[0].m_x, g_currentTriangle->m_v[0].m_index,
                             g_planeTriangle.m_normal, g_planeTriangle.m_v[0].m_index, g_planeTriangle.m_v[1].m_index,
                             g_planeTriangle.m_v[2].m_index, &scratch.m_planeDot[0]))
            g_vertexDistances[0] = scratch.m_planeDot[0] - g_planeTriangle.m_d;
        else
            g_vertexDistances[0] = 0.0;
        if (GetPointPlaneDot(&g_currentTriangle->m_v[1].m_x, g_currentTriangle->m_v[1].m_index,
                             g_planeTriangle.m_normal, g_planeTriangle.m_v[0].m_index, g_planeTriangle.m_v[1].m_index,
                             g_planeTriangle.m_v[2].m_index, &scratch.m_planeDot[1]))
            g_vertexDistances[1] = scratch.m_planeDot[1] - g_planeTriangle.m_d;
        else
            g_vertexDistances[1] = 0.0;
        if (GetPointPlaneDot(&g_currentTriangle->m_v[2].m_x, g_currentTriangle->m_v[2].m_index,
                             g_planeTriangle.m_normal, g_planeTriangle.m_v[0].m_index, g_planeTriangle.m_v[1].m_index,
                             g_planeTriangle.m_v[2].m_index, &scratch.m_planeDot[2]))
            g_vertexDistances[2] = scratch.m_planeDot[2] - g_planeTriangle.m_d;
        else
            g_vertexDistances[2] = 0.0;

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
                    if (*idCursor == g_currentTriangle->m_id)
                        break;
                    ++found;
                    --idCursor;
                }
            }
            if (found == g_nodeIdCount)
            {
                *g_bspIdWrite = g_currentTriangle->m_id;
                ++g_bspIdWrite;
                ++g_nodeIdCount;
            }
            ::operator delete(g_currentTriangle);
        }
        else if (!(g_vertexDistances[0] < -0.00001 || g_vertexDistances[1] < -0.00001
                   || g_vertexDistances[2] < -0.00001))
        {
            m_frontTriangles[g_frontCount] = g_currentTriangle;
            ++g_frontCount;
        }
        else if (!(g_vertexDistances[0] > 0.00001 || g_vertexDistances[1] > 0.00001 || g_vertexDistances[2] > 0.00001))
        {
            m_backTriangles[m_backCount] = g_currentTriangle;
            ++m_backCount;
        }
        else
        {
            int odd;
            if (g_vertexDistances[2] * g_vertexDistances[1] < g_d_zero)
            {
                odd = 1;
                if (g_vertexDistances[2] * g_vertexDistances[0] < g_d_zero)
                    odd = 2;
            }
            else
            {
                odd = 0;
            }
            g_oddVertex = odd;
            g_nextVertexIndex = odd + 1;
            if (g_nextVertexIndex > 2)
                g_nextVertexIndex = odd - 2;
            g_prevVertexIndex = odd - 1;
            if (g_prevVertexIndex < 0)
                g_prevVertexIndex += 3;

            product = g_vertexDistances[g_oddVertex] * g_vertexDistances[g_nextVertexIndex];
            if (product < g_d_zero)
                denominator1 = g_vertexDistances[g_oddVertex] - g_vertexDistances[g_nextVertexIndex];
            else
                denominator1 = g_vertexDistances[g_oddVertex] + g_vertexDistances[g_nextVertexIndex];
            fraction1 = g_vertexDistances[g_oddVertex] / denominator1;
            if (fraction1 < g_d_zero)
                fraction1 = -fraction1;

            SubtractVertexPosition(scratch.m_edge1, &g_currentTriangle->m_v[g_nextVertexIndex].m_x,
                                   &g_currentTriangle->m_v[g_oddVertex].m_x);
            ScalePosition(scratch.m_scaled1, scratch.m_edge1, fraction1);
            OffsetPosition(scratch.m_intersection1, scratch.m_scaled1, &g_currentTriangle->m_v[g_oddVertex].m_x);
            CopyIntersectionPosition(g_intersection1, scratch.m_intersection1);
            g_intersection1.m_index = (dword)g_nextVertexKey;
            ++g_nextVertexKey;

            if (product < g_d_zero)
                denominator2 = g_vertexDistances[g_oddVertex] - g_vertexDistances[g_prevVertexIndex];
            else
                denominator2 = g_vertexDistances[g_prevVertexIndex] + g_vertexDistances[g_oddVertex];
            g_secondEdgeT = g_vertexDistances[g_oddVertex] / denominator2;
            if (g_secondEdgeT < g_d_zero)
                g_secondEdgeT = -g_secondEdgeT;

            SubtractVertexPosition(scratch.m_edge2, &g_currentTriangle->m_v[g_prevVertexIndex].m_x,
                                   &g_currentTriangle->m_v[g_oddVertex].m_x);
            ScalePosition(scratch.m_scaled2, scratch.m_edge2, g_secondEdgeT);
            OffsetPosition(scratch.m_intersection2, scratch.m_scaled2, &g_currentTriangle->m_v[g_oddVertex].m_x);
            CopyIntersectionPosition(g_intersection2, scratch.m_intersection2);
            g_intersection2.m_index = (dword)g_nextVertexKey;
            ++g_nextVertexKey;
            GeometryTriangle *triangleA = new GeometryTriangle();
            g_lastAllocatedTriangle = triangleA;
            triangleA->m_id = g_currentTriangle->m_id;
            memcpy(triangleA->m_normal, g_currentTriangle->m_normal, sizeof(triangleA->m_normal));
            triangleA->m_d = g_currentTriangle->m_d;
            triangleA->m_v[0] = g_currentTriangle->m_v[g_oddVertex];
            triangleA->m_v[1] = g_intersection1;
            triangleA->m_v[2] = g_intersection2;
            if (g_vertexDistances[g_oddVertex] < g_d_zero)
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
            triangleB->m_id = g_currentTriangle->m_id;
            memcpy(triangleB->m_normal, g_currentTriangle->m_normal, sizeof(triangleB->m_normal));
            triangleB->m_d = g_currentTriangle->m_d;
            triangleB->m_v[0] = g_intersection1;
            triangleB->m_v[1] = g_currentTriangle->m_v[g_nextVertexIndex];
            triangleB->m_v[2] = g_currentTriangle->m_v[g_prevVertexIndex];
            if (g_vertexDistances[g_oddVertex] >= g_d_zero)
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
            triangleC->m_id = g_currentTriangle->m_id;
            memcpy(triangleC->m_normal, g_currentTriangle->m_normal, sizeof(triangleC->m_normal));
            triangleC->m_d = g_currentTriangle->m_d;
            triangleC->m_v[0] = g_intersection2;
            triangleC->m_v[1] = g_intersection1;
            triangleC->m_v[2] = g_currentTriangle->m_v[g_prevVertexIndex];
            if (g_vertexDistances[g_oddVertex] >= g_d_zero)
            {
                m_backTriangles[m_backCount] = triangleC;
                ++m_backCount;
            }
            else
            {
                m_frontTriangles[g_frontCount] = triangleC;
                ++g_frontCount;
            }

            ::operator delete(g_currentTriangle);
        }
    }

    g_bspIdWrite[-1] |= 0x80000000u;
    g_bspNodeWrite = BspNodeFromWordCursor(g_bspIdWrite);
    ::operator delete(triangles);

    BspNode *node = m_record;
    if (g_frontCount > 0)
    {
        m_frontChild = new BspBuildNode();
        node->m_front = m_frontChild->Build(m_frontTriangles, g_frontCount);
    }
    else
    {
        ::operator delete(m_frontTriangles);
        m_frontTriangles = 0;
        m_frontChild = 0;
        node->m_front = 0;
    }

    if (m_backCount > 0)
    {
        m_backChild = new BspBuildNode();
        node->m_back = m_backChild->Build(m_backTriangles, m_backCount);
    }
    else
    {
        ::operator delete(m_backTriangles);
        m_backTriangles = 0;
        m_backChild = 0;
        node->m_back = 0;
    }
    return node;
}


struct DVECTOR
{
    union
    {
        struct
        {
            double x;
            double y;
            double z;
        };

        double m_v[3];
    };

    double &operator[](int index)
    {
        return m_v[index];
    }

    const double &operator[](int index) const
    {
        return m_v[index];
    }

    DVECTOR()
    {
    }

    DVECTOR(double scalar)
    {
        x = scalar;
        y = scalar;
        z = scalar;
    }

    DVECTOR(double _x, double _y, double _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }

    DVECTOR(double components[3])
    {
        x = components[0];
        y = components[1];
        z = components[2];
    }

    DVECTOR(const CVECTOR &vector)
    {
        x = vector.x;
        y = vector.y;
        z = vector.z;
    }

    inline DVECTOR &operator+=(const DVECTOR &rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    inline DVECTOR &operator-=(const DVECTOR &rhs)
    {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }

    inline DVECTOR &operator*=(const DVECTOR &rhs)
    {
        x *= rhs.x;
        y *= rhs.y;
        z *= rhs.z;
        return *this;
    }

    inline DVECTOR &operator/=(const DVECTOR &rhs)
    {
        x /= rhs.x;
        y /= rhs.y;
        z /= rhs.z;
        return *this;
    }

    void Normalize()
    {
        double magnitude = sqrt(x * x + y * y + z * z);
        double inv = g_d_one / magnitude;
        x *= inv;
        y *= inv;
        z *= inv;
    }

    inline DVECTOR &operator/=(double scale)
    {
        double _f = 1.0 / scale;
        x *= _f;
        y *= _f;
        z *= _f;
        return *this;
    }

    friend inline double operator~(const DVECTOR &vector)
    {
        return vector.x * vector.x + vector.y * vector.y + vector.z * vector.z;
    }

    friend inline DVECTOR operator!(const DVECTOR &vector)
    {
        double length = 1.0 / sqrt(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
        return DVECTOR(vector.x * length, vector.y * length, vector.z * length);
    }

    friend inline DVECTOR operator+(const DVECTOR &vector)
    {
        return vector;
    }

    friend inline DVECTOR operator+(const DVECTOR &lhs, const DVECTOR &rhs)
    {
        return DVECTOR(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z);
    }

    friend inline DVECTOR operator-(const DVECTOR &vector)
    {
        return DVECTOR(-vector.x, -vector.y, -vector.z);
    }

    friend inline DVECTOR operator-(const DVECTOR &lhs, const DVECTOR &rhs)
    {
        return DVECTOR(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
    }

    friend inline DVECTOR operator*(const DVECTOR &lhs, const DVECTOR &rhs)
    {
        return DVECTOR(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z);
    }

    friend inline DVECTOR operator*(const DVECTOR &lhs, double scale)
    {
        return DVECTOR(lhs.x * scale, lhs.y * scale, lhs.z * scale);
    }

    friend inline DVECTOR operator/(const DVECTOR &lhs, const DVECTOR &rhs)
    {
        return DVECTOR(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z);
    }

    friend inline DVECTOR operator/(const DVECTOR &lhs, double scale)
    {
        double _f = 1.0 / scale;
        return DVECTOR(lhs.x * _f, lhs.y * _f, lhs.z * _f);
    }

    friend inline DVECTOR operator^(const DVECTOR &lhs, const DVECTOR &rhs)
    {
        DVECTOR crossProduct;
        crossProduct[0] = lhs[1] * rhs[2] - lhs[2] * rhs[1];
        crossProduct[1] = lhs[2] * rhs[0] - lhs[0] * rhs[2];
        crossProduct[2] = lhs[0] * rhs[1] - lhs[1] * rhs[0];
        return crossProduct;
    }

    friend inline double operator|(const DVECTOR &lhs, const DVECTOR &rhs)
    {
        return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
    }
};

struct CVECTOR_FROM_DVECTOR : public CVECTOR
{
    CVECTOR_FROM_DVECTOR(const DVECTOR &vector)
    {
        x = (float)vector.x;
        y = (float)vector.y;
        z = (float)vector.z;
    }
};

struct GeometryVertexKeyDV
{
    dword m_index;
    dword m_pad;
    DVECTOR m_pos;
};

struct GeometryTriangleDV
{
    dword m_id;
    dword m_pad04;
    GeometryVertexKeyDV m_v[3];
    DVECTOR m_normal;
    double m_d;
};

struct BspNodeDV
{
    BspNode *m_back;
    BspNode *m_front;
    CVECTOR m_normal;
    float m_d;
    dword m_ids[1];
};

struct BspBuildNodeCtor : public BspBuildNode
{
    BspBuildNodeCtor()
    {
    }
};

BspNode *GEOMETRY::LoadGeometry(int model, HANDLE hFile)
{
    GeometryFileHeader geometryHeader;
    DWORD bytesRead;
    BspNode *baseNode;

    ReadFile(hFile, &geometryHeader, sizeof(geometryHeader), &bytesRead, 0);
    if (geometryHeader.m_version == 1)
    {
        dword *source = new dword[BspSourceWordCount(geometryHeader.m_dataBytes)];
        dword *cursor = source;
        baseNode = reinterpret_cast<BspNode *>(
            new dword[BspSourceWordCount(geometryHeader.m_dataBytes)
                      + BspNodeStorageWordCount(geometryHeader.m_countB + geometryHeader.m_countA)]);
        ReadFile(hFile, cursor, geometryHeader.m_dataBytes, &bytesRead, 0);

        BspNodeDV *nodeCursor = ViewAs<BspNodeDV>(baseNode);
        for (int index = 0; index < (int)(geometryHeader.m_countA + geometryHeader.m_countB); ++index)
        {
            if (*cursor)
                nodeCursor->m_front = BspNodeAtByteOffset(baseNode, *cursor);
            else
                nodeCursor->m_front = 0;
            ++cursor;
            if (*cursor)
                nodeCursor->m_back = BspNodeAtByteOffset(baseNode, *cursor);
            else
                nodeCursor->m_back = 0;
            ++cursor;

            dword *ids = &nodeCursor->m_ids[0];
            while ((int)*cursor >= 0)
            {
                *ids = *cursor;
                ++ids;
                ++cursor;
            }
            *ids = *cursor;
            ++ids;
            ++cursor;

            GeometryVertex *nodeVerts;
            GeometryTriangleIndices *geomIndices;
            GeometryGroup *bodyGroup =
                GetTrack(reinterpret_cast<void **>(&nodeVerts), reinterpret_cast<void **>(&geomIndices), model,
                         static_cast<int>(nodeCursor->m_ids[0] & 0x7fff0000u) >> 16);
            dword faceIndex = nodeCursor->m_ids[0] & 0xffffu;
            GeometryVertex *triVertex0 = &nodeVerts[geomIndices[faceIndex].m_index[0]];
            GeometryVertex *vertex1 = &nodeVerts[geomIndices[faceIndex].m_index[1]];
            GeometryVertex *pVertex2 = &nodeVerts[geomIndices[faceIndex].m_index[2]];

            DVECTOR vertexPos0 = DVECTOR(triVertex0->m_x, triVertex0->m_y, triVertex0->m_z);
            DVECTOR vertexPos1 = DVECTOR(vertex1->m_x, vertex1->m_y, vertex1->m_z);
            DVECTOR vertexPos2 = DVECTOR(pVertex2->m_x, pVertex2->m_y, pVertex2->m_z);
            DVECTOR faceNormal = (vertexPos1 - vertexPos0) ^ (vertexPos2 - vertexPos0);
            faceNormal.Normalize();
            nodeCursor->m_normal = CVECTOR_FROM_DVECTOR(faceNormal);
            nodeCursor->m_d = (float)(faceNormal | vertexPos0);

            nodeCursor = ViewAs<BspNodeDV>(ids);
        }

        delete[] source;
        return baseNode;
    }

    baseNode =
        reinterpret_cast<BspNode *>(new dword[BspNodeStorageWordCount(geometryHeader.m_countB + geometryHeader.m_countA)
                                              + geometryHeader.m_extraWords]);
    g_geometryBitBuffer = new byte[geometryHeader.m_dataBytes];
    g_geometryBitPosition = 0;
    ReadFile(hFile, g_geometryBitBuffer, geometryHeader.m_dataBytes, &bytesRead, 0);

    int totalTriangles = 0;
    int frameCount = g_geometryCache.GetFrameCount(model);
    GeometryVertex *vertexData;
    GeometryTriangleIndices *faceIndexArray;
    int loopIndex;
    for (loopIndex = 0; loopIndex < frameCount; ++loopIndex)
    {
        GeometryGroup *group = g_geometryCache.GetTrack(reinterpret_cast<void **>(&vertexData),
                                                        reinterpret_cast<void **>(&faceIndexArray), model, loopIndex);
        totalTriangles += group->m_triangleCount;
    }

    GeometryTriangleDV **triangleList = new GeometryTriangleDV *[totalTriangles];
    int meshTriCount = 0;
    for (loopIndex = 0; loopIndex < frameCount; ++loopIndex)
    {
        GeometryGroup *group = g_geometryCache.GetTrack(reinterpret_cast<void **>(&vertexData),
                                                        reinterpret_cast<void **>(&faceIndexArray), model, loopIndex);
        for (int k = 0; k < (int)group->m_triangleCount; ++k)
        {
            triangleList[meshTriCount] = new GeometryTriangleDV();
            for (int n = 0; n < ENGINE_TRIANGLE_VERTEX_COUNT; ++n)
            {
                GeometryVertex *vertex = &vertexData[faceIndexArray[k].m_index[n]];
                triangleList[meshTriCount]->m_v[n].m_pos = DVECTOR(vertex->m_x, vertex->m_y, vertex->m_z);
                int ii = 0;
                for (; ii < group->m_vertexCount; ++ii)
                {
                    if (vertexData[ii].m_x == vertex->m_x && vertexData[ii].m_y == vertex->m_y
                        && vertexData[ii].m_z == vertex->m_z)
                    {
                        break;
                    }
                }
                triangleList[meshTriCount]->m_v[n].m_index = ((dword)loopIndex << 16) | (dword)ii;
            }

            triangleList[meshTriCount]->m_normal =
                (triangleList[meshTriCount]->m_v[1].m_pos - triangleList[meshTriCount]->m_v[0].m_pos)
                ^ (triangleList[meshTriCount]->m_v[2].m_pos - triangleList[meshTriCount]->m_v[0].m_pos);
            triangleList[meshTriCount]->m_normal.Normalize();
            triangleList[meshTriCount]->m_d =
                triangleList[meshTriCount]->m_v[0].m_pos | triangleList[meshTriCount]->m_normal;
            triangleList[meshTriCount]->m_id = ((dword)loopIndex << 16) | (dword)k;
            ++meshTriCount;
        }
    }

    g_nextVertexKey = meshTriCount > 0 ? triangleList[meshTriCount - 1]->m_v[2].m_index + 1 : 0;
    g_bspNodeWrite = baseNode;
    BspBuildNode *nodeTree = new BspBuildNodeCtor();
    nodeTree->Build(reinterpret_cast<GeometryTriangle **>(triangleList), totalTriangles);
    delete[] g_geometryBitBuffer;
    delete nodeTree;
    return baseNode;
}
