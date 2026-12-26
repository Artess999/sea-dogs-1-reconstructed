// The reference BSP builder keeps an EBP frame and reloads aliased globals.
#pragma optimize("w", off)
#pragma optimize("y", off)
#include <windows.h>
#include "g_view.h"
#include <math.h>
#include <string.h>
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

static __inline BspNode *BspNodeAtByteOffset(BspNode *base, dword byteOffset)
{
    return reinterpret_cast<BspNode *>(byteOffset + reinterpret_cast<dword>(base));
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

static __inline bool GetPointPlaneDot(const double *point, dword vertexKey, const double planeNormal[3], dword key0,
                                      dword key1, dword key2, double *dotProduct)
{
    g_tempVertexKey = vertexKey;
    if (vertexKey == key0 || vertexKey == key1 || vertexKey == key2)
        return false;
    *dotProduct = planeNormal[0] * point[0] + planeNormal[1] * point[1] + planeNormal[2] * point[2];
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
    double m_planeDot[3];
};

static __inline void CopyIntersectionPosition(GeometryVertexKey &vertex, const DoubleVector &position)
{
    memcpy(&vertex.m_x, &position, sizeof(position));
}

static __inline void SubtractVertexPosition(DoubleVector &result, const GeometryVertexKey &to,
                                            const GeometryVertexKey &from)
{
    result.m_x = to.m_x - from.m_x;
    result.m_y = to.m_y - from.m_y;
    result.m_z = to.m_z - from.m_z;
}

static __inline void ScalePosition(DoubleVector &result, const DoubleVector &in, double scale)
{
    result.m_x = in.m_x * scale;
    result.m_y = in.m_y * scale;
    result.m_z = in.m_z * scale;
}

static __inline void OffsetPosition(DoubleVector &result, const DoubleVector &in, const GeometryVertexKey &origin)
{
    result.m_x = in.m_x + origin.m_x;
    result.m_y = in.m_y + origin.m_y;
    result.m_z = in.m_z + origin.m_z;
}

// 0x403140
BspNode *BspBuildNode::Build(GeometryTriangle **triangles, int count)
{
    BspBuildScratch scratch;
    double product;
    double denominator1;
    double fraction1;
    double denominator2;

    g_bestScore = 0xffffffffu;
    g_bestTriangleIndex = 0;

    if (count > 10)
    {
        int bits = (int)ceil(log((double)count) / log(2.0));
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
        for (g_candidateLoop = 0; g_candidateLoop < count; ++g_candidateLoop)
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

            for (g_otherLoop = 0; g_otherLoop < count; ++g_otherLoop)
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
    m_frontTriangles = static_cast<GeometryTriangle **>(::operator new(8 * count));
    m_backTriangles = static_cast<GeometryTriangle **>(::operator new(8 * count));
    m_backCount = 0;
    *g_bspIdWrite = g_planeTriangle.m_id;
    ++g_bspIdWrite;
    g_frontCount = 0;
    g_nodeIdCount = 1;

    for (g_otherLoop = 0; g_otherLoop < count; ++g_otherLoop)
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
            g_nextVertexIndex = odd + 1;
            if (g_nextVertexIndex > 2)
                g_nextVertexIndex = odd - 2;
            g_prevVertexIndex = odd - 1;
            if (g_prevVertexIndex < 0)
                g_prevVertexIndex += 3;

            product = g_vertexDistances[g_oddVertex] * g_vertexDistances[g_nextVertexIndex];
            if (product < 0.0)
                denominator1 = g_vertexDistances[g_oddVertex] - g_vertexDistances[g_nextVertexIndex];
            else
                denominator1 = g_vertexDistances[g_oddVertex] + g_vertexDistances[g_nextVertexIndex];
            fraction1 = g_vertexDistances[g_oddVertex] / denominator1;
            if (fraction1 < 0.0)
                fraction1 = -fraction1;

            SubtractVertexPosition(scratch.m_edge1, g_currentTriangle->m_v[g_nextVertexIndex],
                                   g_currentTriangle->m_v[g_oddVertex]);
            ScalePosition(scratch.m_scaled1, scratch.m_edge1, fraction1);
            OffsetPosition(scratch.m_intersection1, scratch.m_scaled1, g_currentTriangle->m_v[g_oddVertex]);
            CopyIntersectionPosition(g_intersection1, scratch.m_intersection1);
            g_intersection1.m_index = (dword)g_nextVertexKey;
            ++g_nextVertexKey;

            if (product < 0.0)
                denominator2 = g_vertexDistances[g_oddVertex] - g_vertexDistances[g_prevVertexIndex];
            else
                denominator2 = g_vertexDistances[g_prevVertexIndex] + g_vertexDistances[g_oddVertex];
            g_secondEdgeT = g_vertexDistances[g_oddVertex] / denominator2;
            if (g_secondEdgeT < 0.0)
                g_secondEdgeT = -g_secondEdgeT;

            SubtractVertexPosition(scratch.m_edge2, g_currentTriangle->m_v[g_prevVertexIndex],
                                   g_currentTriangle->m_v[g_oddVertex]);
            ScalePosition(scratch.m_scaled2, scratch.m_edge2, g_secondEdgeT);
            OffsetPosition(scratch.m_intersection2, scratch.m_scaled2, g_currentTriangle->m_v[g_oddVertex]);
            CopyIntersectionPosition(g_intersection2, scratch.m_intersection2);
            g_intersection2.m_index = (dword)g_nextVertexKey;
            ++g_nextVertexKey;

            GeometryTriangle *sourceA = g_currentTriangle;
            GeometryTriangle *triangleA = new GeometryTriangle();
            g_lastAllocatedTriangle = triangleA;
            triangleA->m_id = sourceA->m_id;
            memcpy(triangleA->m_normal, sourceA->m_normal, sizeof(triangleA->m_normal));
            triangleA->m_d = sourceA->m_d;
            triangleA->m_v[0] = sourceA->m_v[g_oddVertex];
            triangleA->m_v[1] = g_intersection1;
            triangleA->m_v[2] = g_intersection2;
            if (g_vertexDistances[g_oddVertex] < 0.0)
            {
                m_backTriangles[m_backCount] = triangleA;
                ++m_backCount;
            }
            else
            {
                m_frontTriangles[g_frontCount] = triangleA;
                ++g_frontCount;
            }

            GeometryTriangle *sourceB = g_currentTriangle;
            GeometryTriangle *triangleB = new GeometryTriangle();
            g_lastAllocatedTriangle = triangleB;
            triangleB->m_id = sourceB->m_id;
            memcpy(triangleB->m_normal, sourceB->m_normal, sizeof(triangleB->m_normal));
            triangleB->m_d = sourceB->m_d;
            triangleB->m_v[0] = g_intersection1;
            triangleB->m_v[1] = sourceB->m_v[g_nextVertexIndex];
            triangleB->m_v[2] = sourceB->m_v[g_prevVertexIndex];
            if (g_vertexDistances[g_oddVertex] >= 0.0)
            {
                m_backTriangles[m_backCount] = triangleB;
                ++m_backCount;
            }
            else
            {
                m_frontTriangles[g_frontCount] = triangleB;
                ++g_frontCount;
            }

            GeometryTriangle *sourceC = g_currentTriangle;
            GeometryTriangle *triangleC = new GeometryTriangle();
            g_lastAllocatedTriangle = triangleC;
            triangleC->m_id = sourceC->m_id;
            memcpy(triangleC->m_normal, sourceC->m_normal, sizeof(triangleC->m_normal));
            triangleC->m_d = sourceC->m_d;
            triangleC->m_v[0] = g_intersection2;
            triangleC->m_v[1] = g_intersection1;
            triangleC->m_v[2] = sourceC->m_v[g_prevVertexIndex];
            if (g_vertexDistances[g_oddVertex] >= 0.0)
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

#pragma optimize("g", off)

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

    DVECTOR(double a)
    {
        x = a;
        y = a;
        z = a;
    }

    DVECTOR(double _x, double _y, double _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }

    DVECTOR(double a[3])
    {
        x = a[0];
        y = a[1];
        z = a[2];
    }

    DVECTOR(const CVECTOR &d)
    {
        x = d.x;
        y = d.y;
        z = d.z;
    }

    inline DVECTOR &operator+=(const DVECTOR &v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    inline DVECTOR &operator-=(const DVECTOR &v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    inline DVECTOR &operator*=(const DVECTOR &v)
    {
        x *= v.x;
        y *= v.y;
        z *= v.z;
        return *this;
    }

    inline DVECTOR &operator/=(const DVECTOR &v)
    {
        x /= v.x;
        y /= v.y;
        z /= v.z;
        return *this;
    }

    void Normalize()
    {
        double len = sqrt(x * x + y * y + z * z);
        double inv = g_d_one / len;
        x *= inv;
        y *= inv;
        z *= inv;
    }

    inline DVECTOR &operator/=(double f)
    {
        double _f = 1.0 / f;
        x *= _f;
        y *= _f;
        z *= _f;
        return *this;
    }

    friend inline double operator~(const DVECTOR &v)
    {
        return v.x * v.x + v.y * v.y + v.z * v.z;
    }

    friend inline DVECTOR operator!(const DVECTOR &v)
    {
        double len = 1.0 / sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
        return DVECTOR(v.x * len, v.y * len, v.z * len);
    }

    friend inline DVECTOR operator+(const DVECTOR &v)
    {
        return v;
    }

    friend inline DVECTOR operator+(const DVECTOR &v1, const DVECTOR &v2)
    {
        return DVECTOR(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z);
    }

    friend inline DVECTOR operator-(const DVECTOR &v)
    {
        return DVECTOR(-v.x, -v.y, -v.z);
    }

    friend inline DVECTOR operator-(const DVECTOR &v1, const DVECTOR &v2)
    {
        return DVECTOR(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
    }

    friend inline DVECTOR operator*(const DVECTOR &v1, const DVECTOR &v2)
    {
        return DVECTOR(v1.x * v2.x, v1.y * v2.y, v1.z * v2.z);
    }

    friend inline DVECTOR operator*(const DVECTOR &v1, double f)
    {
        return DVECTOR(v1.x * f, v1.y * f, v1.z * f);
    }

    friend inline DVECTOR operator/(const DVECTOR &v1, const DVECTOR &v2)
    {
        return DVECTOR(v1.x / v2.x, v1.y / v2.y, v1.z / v2.z);
    }

    friend inline DVECTOR operator/(const DVECTOR &v1, double f)
    {
        double _f = 1.0 / f;
        return DVECTOR(v1.x * _f, v1.y * _f, v1.z * _f);
    }

    friend inline DVECTOR operator^(const DVECTOR &v1, const DVECTOR &v2)
    {
        DVECTOR r;
        r[0] = v1[1] * v2[2] - v1[2] * v2[1];
        r[1] = v1[2] * v2[0] - v1[0] * v2[2];
        r[2] = v1[0] * v2[1] - v1[1] * v2[0];
        return r;
    }

    friend inline double operator|(const DVECTOR &v1, const DVECTOR &v2)
    {
        return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
    }
};

struct CVECTOR_FROM_DVECTOR : public CVECTOR
{
    CVECTOR_FROM_DVECTOR(const DVECTOR &v)
    {
        x = (float)v.x;
        y = (float)v.y;
        z = (float)v.z;
    }
};

struct GeometryVertexKeyDV
{
    dword m_index;  // +0x00
    dword m_pad;    // +0x04
    DVECTOR m_pos;  // +0x08
};

struct GeometryTriangleDV
{
    dword m_id;                  // +0x00
    dword m_pad04;               // +0x04
    GeometryVertexKeyDV m_v[3];  // +0x08
    DVECTOR m_normal;            // +0x68
    double m_d;                  // +0x80
};

struct BspNodeDV
{
    BspNode *m_back;   // +0x00
    BspNode *m_front;  // +0x04
    CVECTOR m_normal;  // +0x08
    float m_d;         // +0x14
    dword m_ids[1];    // +0x18
};

struct BspBuildNodeCtor : public BspBuildNode
{
    BspBuildNodeCtor()
    {
    }
};

// 0x403db0
BspNode *EngineGeometry::LoadGeometry(int model, HANDLE hFile)
{
    GeometryFileHeader geometryHeader;
    DWORD bytesRead;
    BspNode *baseNode;

    ReadFile(hFile, &geometryHeader, 0x14, &bytesRead, 0);
    if (geometryHeader.m_version == 1)
    {
        dword *source = new dword[(int)geometryHeader.m_dataBytes / 4];
        dword *cursor = source;
        baseNode = reinterpret_cast<BspNode *>(
            new dword[(int)geometryHeader.m_dataBytes / 4
                      + (((unsigned int)(24 * (geometryHeader.m_countB + geometryHeader.m_countA))) >> 2)]);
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
            GeometryGroup *track = reinterpret_cast<GeometryGroup *>(ViewAs<G04_CACHE>(this)->GetTrack(
                reinterpret_cast<void **>(&nodeVerts), reinterpret_cast<void **>(&geomIndices), model,
                static_cast<int>(nodeCursor->m_ids[0] & 0x7fff0000u) >> 16));
            dword faceIndex = nodeCursor->m_ids[0] & 0xffffu;
            GeometryVertex *triVertex0 = &nodeVerts[geomIndices[faceIndex].m_index[0]];
            GeometryVertex *vertex1 = &nodeVerts[geomIndices[faceIndex].m_index[1]];
            GeometryVertex *pVertex2 = &nodeVerts[geomIndices[faceIndex].m_index[2]];

            DVECTOR vertexPos0 = DVECTOR(triVertex0->m_x, triVertex0->m_y, triVertex0->m_z);
            DVECTOR p1 = DVECTOR(vertex1->m_x, vertex1->m_y, vertex1->m_z);
            DVECTOR point2 = DVECTOR(pVertex2->m_x, pVertex2->m_y, pVertex2->m_z);
            DVECTOR faceNormal = (p1 - vertexPos0) ^ (point2 - vertexPos0);
            faceNormal.Normalize();
            nodeCursor->m_normal = CVECTOR_FROM_DVECTOR(faceNormal);
            nodeCursor->m_d = (float)(faceNormal | vertexPos0);

            nodeCursor = ViewAs<BspNodeDV>(ids);
        }

        delete[] source;
        return baseNode;
    }

    baseNode = reinterpret_cast<BspNode *>(
        new dword[(((unsigned int)(24 * (geometryHeader.m_countB + geometryHeader.m_countA))) >> 2)
                  + geometryHeader.m_extra]);
    g_geometryBitBuffer = new byte[geometryHeader.m_dataBytes];
    g_geometryBitPosition = 0;
    ReadFile(hFile, g_geometryBitBuffer, geometryHeader.m_dataBytes, &bytesRead, 0);

    int totalTriangles = 0;
    int frameCount = ViewAs<G04_CACHE>(&g_geometryCache)->GetFrameCount(model);
    GeometryVertex *vertexData;
    GeometryTriangleIndices *trackIndices;
    int loopIndex;
    for (loopIndex = 0; loopIndex < frameCount; ++loopIndex)
    {
        GeometryGroup *group = reinterpret_cast<GeometryGroup *>(
            ViewAs<G04_CACHE>(&g_geometryCache)
                ->GetTrack(reinterpret_cast<void **>(&vertexData), reinterpret_cast<void **>(&trackIndices), model,
                           loopIndex));
        totalTriangles += group->m_triangleCount;
    }

    GeometryTriangleDV **triangleList = new GeometryTriangleDV *[totalTriangles];
    int meshTriCount = 0;
    for (loopIndex = 0; loopIndex < frameCount; ++loopIndex)
    {
        GeometryGroup *group = reinterpret_cast<GeometryGroup *>(
            ViewAs<G04_CACHE>(&g_geometryCache)
                ->GetTrack(reinterpret_cast<void **>(&vertexData), reinterpret_cast<void **>(&trackIndices), model,
                           loopIndex));
        for (int k = 0; k < (int)group->m_triangleCount; ++k)
        {
            triangleList[meshTriCount] = new GeometryTriangleDV();
            for (int n = 0; n < 3; ++n)
            {
                GeometryVertex *vertex = &vertexData[trackIndices[k].m_index[n]];
                triangleList[meshTriCount]->m_v[n].m_pos = DVECTOR(vertex->m_x, vertex->m_y, vertex->m_z);
                int ii = 0;
                for (; ii < (int)group->m_vertexCount; ++ii)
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

    g_nextVertexKey = triangleList[meshTriCount - 1]->m_v[2].m_index + 1;
    g_bspNodeWrite = baseNode;
    BspBuildNode *nodeTree = new BspBuildNodeCtor();
    nodeTree->Build(reinterpret_cast<GeometryTriangle **>(triangleList), totalTriangles);
    delete[] g_geometryBitBuffer;
    delete nodeTree;
    return baseNode;
}
