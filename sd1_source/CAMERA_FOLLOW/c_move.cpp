#include <windows.h>
#include "log.h"
#include <math.h>
#include "CAMERA_FOLLOW.h"

CVECTOR CAMERA_FOLLOW::Move(CVECTOR prev_pos, CVECTOR pos)
{
    try
    {
        CVECTOR queryExtents = CVECTOR(0.03f);
        CVECTOR queryAngles = CVECTOR(0.0f);

        CAMERA_MESH_ENTRY *hitList;
        int hitCount;
        int hitIndex;
        hitList = (CAMERA_MESH_ENTRY *)m_renderService->QueryCollision(
            (dword)&pos, (dword)&queryAngles, (dword)&queryExtents, (dword)&hitCount, 24, (dword)m_targetIds);
        if (!hitList)
            return pos;

        for (hitIndex = 0; hitIndex < hitCount; ++hitIndex)
        {
            CAMERA_ENTITY *entity = (CAMERA_ENTITY *)m_api->GetEntity(hitList[hitIndex].entityId);
            dword oldMeshState = (dword)m_renderService->SetAnimIndex(entity->meshHandle, 0);
            Vertex3DF *vertices;
            Triangle3DF *triangles;
            CAMERA_MESH_INFO *mesh = (CAMERA_MESH_INFO *)m_renderService->GetTrack(
                (dword)&vertices, (dword)&triangles, entity->meshHandle, hitList[hitIndex].packedInfo >> 16);
            m_renderService->SetAnimIndex(entity->meshHandle, oldMeshState);
            if (!mesh)
                throw g_strGeometryError;

            int triIndex = (int)(hitList[hitIndex].packedInfo & 0xFFFF);
            Vertex3DF *vertexA = &vertices[triangles[triIndex].indices[0]];
            Vertex3DF *vertexB = &vertices[triangles[triIndex].indices[1]];
            Vertex3DF *vertexC = &vertices[triangles[triIndex].indices[2]];

            CVECTOR worldA;
            worldA.x = vertexA->pos.x * entity->matrix[0] + vertexA->pos.y * entity->matrix[4]
                       + vertexA->pos.z * entity->matrix[8] + entity->matrix[12];
            worldA.y = vertexA->pos.x * entity->matrix[1] + vertexA->pos.y * entity->matrix[5]
                       + vertexA->pos.z * entity->matrix[9] + entity->matrix[13];
            worldA.z = vertexA->pos.x * entity->matrix[2] + vertexA->pos.y * entity->matrix[6]
                       + vertexA->pos.z * entity->matrix[10] + entity->matrix[14];

            CVECTOR worldB;
            worldB.x = vertexB->pos.x * entity->matrix[0] + vertexB->pos.y * entity->matrix[4]
                       + vertexB->pos.z * entity->matrix[8] + entity->matrix[12];
            worldB.y = vertexB->pos.x * entity->matrix[1] + vertexB->pos.y * entity->matrix[5]
                       + vertexB->pos.z * entity->matrix[9] + entity->matrix[13];
            worldB.z = vertexB->pos.x * entity->matrix[2] + vertexB->pos.y * entity->matrix[6]
                       + vertexB->pos.z * entity->matrix[10] + entity->matrix[14];

            CVECTOR worldC;
            worldC.x = vertexC->pos.x * entity->matrix[0] + vertexC->pos.y * entity->matrix[4]
                       + vertexC->pos.z * entity->matrix[8] + entity->matrix[12];
            worldC.y = vertexC->pos.x * entity->matrix[1] + vertexC->pos.y * entity->matrix[5]
                       + vertexC->pos.z * entity->matrix[9] + entity->matrix[13];
            worldC.z = vertexC->pos.x * entity->matrix[2] + vertexC->pos.y * entity->matrix[6]
                       + vertexC->pos.z * entity->matrix[10] + entity->matrix[14];

            CVECTOR edgeCross = (worldB - worldA) ^ (worldC - worldA);
            float edgeLength = (float)sqrt(~edgeCross);
#pragma inline_depth(0)
            CVECTOR normal = CVECTOR(edgeCross.x / edgeLength, edgeCross.y / edgeLength, edgeCross.z / edgeLength);
#pragma inline_depth()
            float planeOffset = normal.x * worldA.x + normal.y * worldA.y + normal.z * worldA.z;

            CVECTOR moveDir = CVECTOR(pos.x - prev_pos.x, pos.y - prev_pos.y, pos.z - prev_pos.z);
            CVECTOR farPosition = prev_pos + moveDir * 99.9f;
            float prevPlaneDist = prev_pos.x * normal.x + prev_pos.y * normal.y + prev_pos.z * normal.z - planeOffset;
            float farPlaneDist =
                farPosition.x * normal.x + farPosition.y * normal.y + farPosition.z * normal.z - planeOffset;
            if (farPlaneDist * prevPlaneDist < 0.0f)
            {
                CVECTOR rayDelta =
                    CVECTOR(farPosition.x - prev_pos.x, farPosition.y - prev_pos.y, farPosition.z - prev_pos.z);
                float hitT = prevPlaneDist / (prevPlaneDist - farPlaneDist);
                CVECTOR offset = rayDelta * hitT;
                float offsetLength = (float)sqrt(~offset);
                float dirLength = (float)sqrt(~moveDir);
                CVECTOR normalDisplacement = normal * prevPlaneDist + offset;
                CVECTOR candidate = prev_pos + normalDisplacement * dirLength / offsetLength;

                int candidateCount;
                CAMERA_MESH_ENTRY *candidateHit = (CAMERA_MESH_ENTRY *)m_renderService->QueryCollision(
                    (dword)&candidate, (dword)&queryAngles, (dword)&queryExtents, (dword)&candidateCount, 0x1c,
                    (dword)m_targetIds);
                if (!candidateHit)
                    return candidate;
            }
        }
        return prev_pos;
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
