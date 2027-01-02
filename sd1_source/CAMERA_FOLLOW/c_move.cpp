#include <windows.h>
#include "log.h"
#include <math.h>
#include "CAMERA_FOLLOW.h"

static inline float VectorLength(const CVECTOR &sourceVec)
{
    return (float)sqrt(~sourceVec);
}

static inline CVECTOR NormalizeVector(const CVECTOR &sourceVec, float length)
{
    return CVECTOR(sourceVec.x / length, sourceVec.y / length, sourceVec.z / length);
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
        CVECTOR viewAngles;
        viewAngles = CVECTOR(0.0f);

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
                GAME_ENTITY *hitEntity;
                dword oldState;
                CVECTOR farPos;
                dword triangleIndex;
                GeometryGroup *mesh;
                CVECTOR vertexWorldC;
                CVECTOR normalDir;
                Triangle3DF *triList;
                CVECTOR vertexWorldB;
                CVECTOR nextPos;

                hitEntity = (GAME_ENTITY *)m_api->GetEntity(hitList[hitIndex].entityId);
                if (!hitEntity)
                {
                    continue;
                }
                oldState = (dword)m_renderService->SetAnimIndex(hitEntity->m_handle, 0);
                mesh = (GeometryGroup *)m_renderService->GetTrack((dword)&points, (dword)&triList, hitEntity->m_handle,
                                                                  hitList[hitIndex].packedInfo >> 16);
                m_renderService->SetAnimIndex(hitEntity->m_handle, oldState);
                if (!mesh)
                    throw "a head of geometry does not exists";

                triangleIndex = hitList[hitIndex].packedInfo & 0xFFFF;
                firstPoint = &points[triList[triangleIndex].indices[0]];
                secondVertex = &points[triList[triangleIndex].indices[1]];
                thirdPoint = &points[triList[triangleIndex].indices[2]];

                worldPosA.x = firstPoint->x * hitEntity->m_matrix.m00 + firstPoint->y * hitEntity->m_matrix.m10
                              + firstPoint->z * hitEntity->m_matrix.m20 + hitEntity->m_matrix.m30;
                worldPosA.y = firstPoint->x * hitEntity->m_matrix.m01 + firstPoint->y * hitEntity->m_matrix.m11
                              + firstPoint->z * hitEntity->m_matrix.m21 + hitEntity->m_matrix.m31;
                worldPosA.z = firstPoint->x * hitEntity->m_matrix.m02 + firstPoint->y * hitEntity->m_matrix.m12
                              + firstPoint->z * hitEntity->m_matrix.m22 + hitEntity->m_matrix.m32;

                vertexWorldB.x = secondVertex->x * hitEntity->m_matrix.m00 + secondVertex->y * hitEntity->m_matrix.m10
                                 + secondVertex->z * hitEntity->m_matrix.m20 + hitEntity->m_matrix.m30;
                vertexWorldB.y = secondVertex->x * hitEntity->m_matrix.m01 + secondVertex->y * hitEntity->m_matrix.m11
                                 + secondVertex->z * hitEntity->m_matrix.m21 + hitEntity->m_matrix.m31;
                vertexWorldB.z = secondVertex->x * hitEntity->m_matrix.m02 + secondVertex->y * hitEntity->m_matrix.m12
                                 + secondVertex->z * hitEntity->m_matrix.m22 + hitEntity->m_matrix.m32;

                vertexWorldC.x = thirdPoint->x * hitEntity->m_matrix.m00 + thirdPoint->y * hitEntity->m_matrix.m10
                                 + thirdPoint->z * hitEntity->m_matrix.m20 + hitEntity->m_matrix.m30;
                vertexWorldC.y = thirdPoint->x * hitEntity->m_matrix.m01 + thirdPoint->y * hitEntity->m_matrix.m11
                                 + thirdPoint->z * hitEntity->m_matrix.m21 + hitEntity->m_matrix.m31;
                vertexWorldC.z = thirdPoint->x * hitEntity->m_matrix.m02 + thirdPoint->y * hitEntity->m_matrix.m12
                                 + thirdPoint->z * hitEntity->m_matrix.m22 + hitEntity->m_matrix.m32;

                normalDir = MakeNormal((vertexWorldB - worldPosA) ^ (vertexWorldC - worldPosA));
                planeDistance = normalDir | worldPosA;

                farPos = prev_pos + (pos - prev_pos) * 99.9f;
                prevDist = (prev_pos | normalDir) - planeDistance;
                farPlaneDistance = (farPos | normalDir) - planeDistance;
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
