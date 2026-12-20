#include <windows.h>
#include "log.h"
#include <math.h>
#include "CAMERA_FOLLOW.h"

int CAMERA_FOLLOW_CONTROLS::Find(int type, int code)
{
    int entryIndex;
    for (entryIndex = 0; entryIndex < 0x60; ++entryIndex)
    {
        if (m_entries[entryIndex].type == (dword)type
            && (m_entries[entryIndex].codeA == (dword)code || m_entries[entryIndex].codeB == (dword)code))
            return entryIndex;
    }
    return -1;
}

float CAMERA_FOLLOW::trace(long geoid, Vertex3DF **outVertices, Triangle3DF **outTriangles, CVECTOR *pos)
{
    try
    {
        Triangle3DF *triangles;
        Vertex3DF *vertexList;
        int triIndex;
        CAMERA_MESH_INFO *model;
        model = (CAMERA_MESH_INFO *)m_renderService->GetTrack((dword)&vertexList, (dword)&triangles, (dword)geoid, 0);
        triIndex = 0;
        while (triIndex < model->triangleCount)
        {
            int edgeIndex;
            for (edgeIndex = 0; edgeIndex < 3; ++edgeIndex)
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
                CVECTOR toPoint = CVECTOR(pos->x - edgeStart->pos.x, 0.0f, pos->z - edgeStart->pos.z);
                CVECTOR edgeOffset =
                    CVECTOR(followingVertex->pos.x - edgeStart->pos.x, 0.0f, followingVertex->pos.z - edgeStart->pos.z);
                CVECTOR otherOffset =
                    CVECTOR(previousVertex->pos.x - edgeStart->pos.x, 0.0f, previousVertex->pos.z - edgeStart->pos.z);
                CVECTOR pointCross = edgeOffset ^ toPoint;
                CVECTOR edgeOtherCross = edgeOffset ^ otherOffset;
                if (pointCross.y * edgeOtherCross.y < 0.0)
                    break;
            }

            if (edgeIndex == 3)
            {
                Vertex3DF *firstCorner = &vertexList[triangles[triIndex].indices[0]];
                Vertex3DF *pointVertex = &vertexList[triangles[triIndex].indices[1]];
                CVECTOR triangleEdgeA =
                    CVECTOR(pointVertex->pos.x - firstCorner->pos.x, pointVertex->pos.y - firstCorner->pos.y,
                            pointVertex->pos.z - firstCorner->pos.z);
                pointVertex = &vertexList[triangles[triIndex].indices[2]];
                CVECTOR secondEdge =
                    CVECTOR(pointVertex->pos.x - firstCorner->pos.x, pointVertex->pos.y - firstCorner->pos.y,
                            pointVertex->pos.z - firstCorner->pos.z);
                CVECTOR polyNormal = !(triangleEdgeA ^ secondEdge);
                float planeEquation = polyNormal | CVECTOR(firstCorner->pos.x, firstCorner->pos.y, firstCorner->pos.z);
                float signedDelta = polyNormal.x * pos->x - polyNormal.y + polyNormal.z * pos->z - planeEquation;
                float mirrorDelta = polyNormal.y + polyNormal.z * pos->z + polyNormal.x * pos->x - planeEquation;
                *outVertices = vertexList;
                *outTriangles = &triangles[triIndex];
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
