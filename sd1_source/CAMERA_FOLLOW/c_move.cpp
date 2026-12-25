#include <windows.h>
#include "log.h"
#include <math.h>
#include "CAMERA_FOLLOW.h"

static inline float VectorLength(const CVECTOR &v)
{
    return (float)sqrt(~v);
}

static inline CVECTOR NormalizeVector(const CVECTOR &v, float len)
{
#pragma inline_depth(0)
    return CVECTOR(v.x / len, v.y / len, v.z / len);
#pragma inline_depth()
}

static inline CVECTOR MakeNormal(const CVECTOR &cross)
{
    return NormalizeVector(cross, VectorLength(cross));
}

CVECTOR Camera::Move(CVECTOR prev_pos, CVECTOR pos)
{
    try
    {
        CVECTOR queryExtents = CVECTOR(0.03f);
        CAMERA_MESH_ENTRY *hitList;
        int hitNum;
        int hitIndex;
        CVECTOR viewAngles = CVECTOR(0.0f);

        hitList = (CAMERA_MESH_ENTRY *)m_renderService->QueryCollision(
            (dword)&pos, (dword)&viewAngles, (dword)&queryExtents, (dword)&hitNum, 24, (dword)m_targetIds);
        if (hitList)
        {
            for (hitIndex = 0; hitIndex < hitNum; ++hitIndex)
            {
                CVECTOR worldPosA;
                Vertex3DF *points;
                CVECTOR hitOffset;
                float prevDist;
                float farPlaneDistance;
                Vertex3DF *firstPoint;
                Vertex3DF *secondVertex;
                Vertex3DF *thirdPoint;
                float planeDistance;
                CAMERA_MESH_ENTRY *hitPtr;
                int hitResultCount;
                CVECTOR scaledOffset;
                CAMERA_ENTITY *hitEntity;
                dword oldState;
                CVECTOR farPos;
                int triangleIndex;
                CAMERA_MESH_INFO *mesh;
                CVECTOR vertexWorldC;
                CVECTOR normalDir;
                Triangle3DF *triList;
                CVECTOR vertexWorldB;
                CVECTOR nextPos;

                hitEntity = (CAMERA_ENTITY *)m_api->GetEntity(hitList[hitIndex].entityId);
                oldState = (dword)m_renderService->SetAnimIndex(hitEntity->meshHandle, 0);
                mesh = (CAMERA_MESH_INFO *)m_renderService->GetTrack(
                    (dword)&points, (dword)&triList, hitEntity->meshHandle, hitList[hitIndex].packedInfo >> 16);
                m_renderService->SetAnimIndex(hitEntity->meshHandle, oldState);
                if (!mesh)
                    throw g_strGeometryError;

                triangleIndex = (int)(hitList[hitIndex].packedInfo & 0xFFFF);
                firstPoint = &points[triList[triangleIndex].indices[0]];
                secondVertex = &points[triList[triangleIndex].indices[1]];
                thirdPoint = &points[triList[triangleIndex].indices[2]];

                worldPosA.x = firstPoint->pos.x * hitEntity->matrix[0] + firstPoint->pos.y * hitEntity->matrix[4]
                              + firstPoint->pos.z * hitEntity->matrix[8] + hitEntity->matrix[12];
                worldPosA.y = firstPoint->pos.x * hitEntity->matrix[1] + firstPoint->pos.y * hitEntity->matrix[5]
                              + firstPoint->pos.z * hitEntity->matrix[9] + hitEntity->matrix[13];
                worldPosA.z = firstPoint->pos.x * hitEntity->matrix[2] + firstPoint->pos.y * hitEntity->matrix[6]
                              + firstPoint->pos.z * hitEntity->matrix[10] + hitEntity->matrix[14];

                vertexWorldB.x = secondVertex->pos.x * hitEntity->matrix[0] + secondVertex->pos.y * hitEntity->matrix[4]
                                 + secondVertex->pos.z * hitEntity->matrix[8] + hitEntity->matrix[12];
                vertexWorldB.y = secondVertex->pos.x * hitEntity->matrix[1] + secondVertex->pos.y * hitEntity->matrix[5]
                                 + secondVertex->pos.z * hitEntity->matrix[9] + hitEntity->matrix[13];
                vertexWorldB.z = secondVertex->pos.x * hitEntity->matrix[2] + secondVertex->pos.y * hitEntity->matrix[6]
                                 + secondVertex->pos.z * hitEntity->matrix[10] + hitEntity->matrix[14];

                vertexWorldC.x = thirdPoint->pos.x * hitEntity->matrix[0] + thirdPoint->pos.y * hitEntity->matrix[4]
                                 + thirdPoint->pos.z * hitEntity->matrix[8] + hitEntity->matrix[12];
                vertexWorldC.y = thirdPoint->pos.x * hitEntity->matrix[1] + thirdPoint->pos.y * hitEntity->matrix[5]
                                 + thirdPoint->pos.z * hitEntity->matrix[9] + hitEntity->matrix[13];
                vertexWorldC.z = thirdPoint->pos.x * hitEntity->matrix[2] + thirdPoint->pos.y * hitEntity->matrix[6]
                                 + thirdPoint->pos.z * hitEntity->matrix[10] + hitEntity->matrix[14];

                normalDir = MakeNormal((vertexWorldB - worldPosA) ^ (vertexWorldC - worldPosA));
                planeDistance = normalDir.x * worldPosA.x + normalDir.y * worldPosA.y + normalDir.z * worldPosA.z;

                farPos = prev_pos + (pos - prev_pos) * 99.9f;
                prevDist =
                    prev_pos.x * normalDir.x + prev_pos.y * normalDir.y + prev_pos.z * normalDir.z - planeDistance;
                farPlaneDistance =
                    farPos.x * normalDir.x + farPos.y * normalDir.y + farPos.z * normalDir.z - planeDistance;
                if (farPlaneDistance * prevDist < 0.0f)
                {
                    hitOffset = (farPos - prev_pos) * (prevDist / (prevDist - farPlaneDistance));
                    scaledOffset =
                        (normalDir * prevDist + hitOffset) * VectorLength(pos - prev_pos) / VectorLength(hitOffset);
                    nextPos = prev_pos + scaledOffset;

                    hitPtr = (CAMERA_MESH_ENTRY *)m_renderService->QueryCollision(
                        (dword)&nextPos, (dword)&viewAngles, (dword)&queryExtents, (dword)&hitResultCount, 0x1c,
                        (dword)m_targetIds);
                    if (!hitPtr)
                        return nextPos;
                }
            }
            return prev_pos;
        }
        return pos;
    }
    catch (char *error)
    {
        ((LOG *)g_log)->AppendTrace((void *)error);
        ((LOG *)g_log)->AppendTrace((void *)g_funcMoveName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcMoveName);
        throw;
    }
}
