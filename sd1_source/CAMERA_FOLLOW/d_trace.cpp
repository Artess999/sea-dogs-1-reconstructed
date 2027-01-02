#include <windows.h>
#include "log.h"
#include <math.h>
#include "CAMERA_FOLLOW.h"

dword KEY_TABLE::Find(dword type, dword code)
{
    int entryIndex;
    for (entryIndex = 0; entryIndex < (int)(KEY_TABLE_ENTRY_CAPACITY); ++entryIndex)
    {
        if (m_entries[entryIndex].m_type == type
            && (m_entries[entryIndex].m_primaryKey == code || m_entries[entryIndex].m_secondaryKey == code))
            return entryIndex;
    }
    return -1;
}

float Camera::trace(long geoid, Vertex3DF **_vrt, Triangle3DF **_trg, CVECTOR *pos)
{
    try
    {
        Triangle3DF *triangles;
        Vertex3DF *vertexList;
        int triIndex;
        GeometryGroup *model;
        model = (GeometryGroup *)m_renderService->GetTrack((dword)&vertexList, (dword)&triangles, (dword)geoid, 0);
        if (!model || !vertexList || !triangles)
        {
            return 999.9990234375f;
        }
        triIndex = 0;
        while (triIndex < model->m_triangleCount)
        {
            int edgeIndex;
            for (edgeIndex = 0; edgeIndex < CAMERA_FOLLOW_TRIANGLE_VERTEX_COUNT; ++edgeIndex)
            {
                Vertex3DF *edgeStart = &vertexList[triangles[triIndex].indices[edgeIndex]];
                Vertex3DF *followingVertex;
                if (edgeIndex == 2)
                    followingVertex = &vertexList[triangles[triIndex].indices[0]];
                else
                    followingVertex = &vertexList[triangles[triIndex].indices[edgeIndex + 1]];
                Vertex3DF *previousVertex;
                if (edgeIndex == 0)
                    previousVertex = &vertexList[triangles[triIndex].indices[2]];
                else
                    previousVertex = &vertexList[triangles[triIndex].indices[edgeIndex - 1]];
                CVECTOR toPoint = CVECTOR(pos->x - edgeStart->x, 0.0f, pos->z - edgeStart->z);
                CVECTOR edgeOffset =
                    CVECTOR(followingVertex->x - edgeStart->x, 0.0f, followingVertex->z - edgeStart->z);
                CVECTOR otherOffset = CVECTOR(previousVertex->x - edgeStart->x, 0.0f, previousVertex->z - edgeStart->z);
                CVECTOR pointCross = edgeOffset ^ toPoint;
                CVECTOR edgeOtherCross = edgeOffset ^ otherOffset;
                if (pointCross.y * edgeOtherCross.y < 0.0)
                    break;
            }

            if (edgeIndex == 3)
            {
                Vertex3DF *firstCorner = &vertexList[triangles[triIndex].indices[0]];
                Vertex3DF *pointVertex = &vertexList[triangles[triIndex].indices[1]];
                CVECTOR triangleEdgeA = CVECTOR(pointVertex->x - firstCorner->x, pointVertex->y - firstCorner->y,
                                                pointVertex->z - firstCorner->z);
                pointVertex = &vertexList[triangles[triIndex].indices[2]];
                CVECTOR secondEdge = CVECTOR(pointVertex->x - firstCorner->x, pointVertex->y - firstCorner->y,
                                             pointVertex->z - firstCorner->z);
                CVECTOR polyNormal = !(triangleEdgeA ^ secondEdge);
                float planeEquation = polyNormal | CVECTOR(firstCorner->x, firstCorner->y, firstCorner->z);
                float signedDelta = polyNormal.x * pos->x - polyNormal.y + polyNormal.z * pos->z - planeEquation;
                float mirrorDelta = polyNormal.y + polyNormal.z * pos->z + polyNormal.x * pos->x - planeEquation;
                *_vrt = vertexList;
                *_trg = &triangles[triIndex];
                return (signedDelta + signedDelta) / (signedDelta - mirrorDelta) - 1.0f;
            }
            ++triIndex;
        }
        return 999.9990234375f;
    }
    catch (char *error)
    {
        ((LOG *)g_log)->AppendTrace((void *)error);
        ((LOG *)g_log)->AppendTrace((void *)g_funcTraceName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcTraceName);
        throw;
    }
}
