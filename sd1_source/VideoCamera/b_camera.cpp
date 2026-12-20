#include <windows.h>
#include "engine_views.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <io.h>
#include "VideoCamera.h"
#include "message_cursor.h"

static char g_ll[] = "ll";
static char g_target[] = "target";
static char g_island[] = "island";
static char g_model[] = "model";
static char g_fort[] = "fort";
static char g_sea[] = "sea";
static char g_lKeyDown[] = "l";
static char g_llEnter[] = "ll";
static char g_llLeave[] = "ll";
static char g_ship[] = "ship";
static char g_fireFmt[] = "l_fff_fff_ff";
static char g_cannonball[] = "cannonball";
static char g_videoFmt[] = "video_%x.avi";
static char g_lRecordStart[] = "l";
static char g_lRecordStop[] = "l";
static char g_lKeyUp[] = "l";
static char g_llMsg[] = "ll";
static char g_targetMsg[] = "target";
static char g_llMsg2[] = "ll";
static char g_seaMsg[] = "sea";

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new VideoCamera;
}

VideoCamera::~VideoCamera()
{
    m_api->SetWatcher(0, m_id, 0);
}

float VideoCamera::Collide(dword handle, float **outVerts, dword **outIdx, float *point)
{
    float *vertices;
    unsigned short *indices;
    VIDEO_MESH_INFO *meshInfo =
        (VIDEO_MESH_INFO *)m_renderService->GetTrack((dword)&vertices, (dword)&indices, handle, 0);
    int triangleCount = meshInfo->triangleCount;
    if (triangleCount <= 0)
        return 999.99902f;

    int triangleBase = 0;
    for (int triangleIndex = 0; triangleIndex < triangleCount; ++triangleIndex)
    {
        unsigned short *triangleIndices = indices + triangleBase;
        int edgeIndex = 0;
        for (;;)
        {
            unsigned short *edgeIndexPtr = indices + triangleBase + edgeIndex;
            int vertexIndex = *edgeIndexPtr;
            float *vertexA = vertices + vertexIndex * 10;
            float *vertexB;
            if (edgeIndex == 2)
                vertexB = vertices + triangleIndices[0] * 10;
            else
                vertexB = vertices + triangleIndices[edgeIndex + 1] * 10;
            int prevVertexIndex;
            if (edgeIndex == 0)
                prevVertexIndex = triangleIndices[2];
            else
                prevVertexIndex = *(edgeIndexPtr - 1);
            float *vertexC = vertices + prevVertexIndex * 10;

            float pointRelX = point[0] - vertexA[0];
            float pointRelZ = point[2] - vertexA[2];
            float edgeBX = vertexB[0] - vertexA[0];
            float edgeBZ = vertexB[2] - vertexA[2];
            float edgeCX = vertexC[0] - vertexA[0];
            float edgeCZ = vertexC[2] - vertexA[2];

            if ((edgeBZ * edgeCX - edgeCZ * edgeBX) * (pointRelX * edgeBZ - pointRelZ * edgeBX) >= 0.0)
            {
                ++edgeIndex;
                if (edgeIndex < 3)
                    continue;
            }
            if (edgeIndex == 3)
            {
                unsigned short *triIndices = indices + triangleBase;
                float *triA = vertices + triIndices[0] * 10;
                float *triB = vertices + triIndices[1] * 10;
                float *triC = vertices + triIndices[2] * 10;

                float abX = triB[0] - triA[0];
                float abY = triB[1] - triA[1];
                float abZ = triB[2] - triA[2];
                float acX = triC[0] - triA[0];
                float acY = triC[1] - triA[1];
                float acZ = triC[2] - triA[2];
                float crossX = acZ * abY - acY * abZ;
                float crossY = abZ * acX - acZ * abX;
                float crossZ = abX * acY - abY * acX;
                float crossLength = (float)sqrt(crossZ * crossZ + crossY * crossY + crossX * crossX);
                float normalX = crossX / crossLength;
                float normalY = crossY / crossLength;
                float normalZ = crossZ / crossLength;
                float planeOffset = triA[2] * normalZ + triA[1] * normalY + normalX * triA[0];
                *outVerts = vertices;
                *outIdx = (dword *)triIndices;
                float pointDotX = normalX * point[0];
                float pointDotZ = normalZ * point[2];
                float planeDistance = pointDotX - normalY + pointDotZ - planeOffset;
                return (planeDistance + planeDistance)
                           / (planeDistance - (normalY + pointDotZ + pointDotX - planeOffset))
                       - 1.0f;
            }
            break;
        }
        triangleBase += 3;
    }
    return 999.99902f;
}

dword VideoCamera::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderService)
        return 0;

    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);

    m_cameraPos = VIDEO_VEC3(0.0f, 0.0f, 0.0f);
    m_savedCameraPos = VIDEO_VEC3(0.0f, 0.0f, 0.0f);

    m_flags = 0x15;
    unk_40 = 5;
    m_cameraDistance = 2.0f;
    m_mouseSensitivity = 0.002f;
    m_attachEntityId = -1;
    m_targetEntityId = -1;
    m_followEntityId = -1;
    m_mouseLookEnabled = 1;
    m_attached = 0;
    m_values.pos[0] = 0.0f;
    m_values.pos[1] = 0.2f;
    m_values.pos[2] = 0.0f;
    m_distanceOffset = 1.0f;
    m_collisionOffset = 0.03f;

    m_api->SetupCursor(2, 0);
    m_api->SetWatcher(1, m_id, 2);

    VIDEO_VIEW_DESC desc;
    desc.mode = 4;
    desc.handle = m_id;
    desc.flag = -1;
    m_targetMarkerId = -1;
    m_zoom = 1.2f;
    m_positionInitialized = 1;
    m_moveBackward = 0;
    m_moveForward = 0;
    m_inputFlags = 0;
    m_api->UpdateCamera(0, &desc);

    m_recording = 0;
    VIDEO_MODE *mode = (VIDEO_MODE *)m_renderService->GetTextureDesc((dword)-1);
    m_pitch = mode->pitch;
    m_screenWidth = mode->width;
    m_screenHeight = mode->height;
    switch (mode->bpp)
    {
        case 16:
            mode->unk_5C = 0x7F0;
            m_bytesPerPixel = 2;
            break;
        case 24:
            m_bytesPerPixel = 3;
            break;
        case 32:
            m_bytesPerPixel = 4;
            break;
        default:
            m_bytesPerPixel = -1;
            break;
    }

    m_hud.InitFont(mode->width, mode->height);
    return 1;
}

#pragma optimize("y", off)

dword VideoCamera::Execute(dword delta)
{
    if (m_recording)
    {
        unsigned int *pixels = (unsigned int *)m_api2d->LockSprite((dword)-1);
        m_writer.Frame(pixels, (int)m_pitch, (int)m_bytesPerPixel);
        m_api2d->UnlockSprite((dword)-1, pixels);
        if (!m_writer.WriteFrame())
        {
            m_recording = 0;
            m_writer.Close();
        }
    }

    float desiredX = m_cameraPos.x;
    float desiredY = m_cameraPos.y;
    float desiredZ = m_cameraPos.z;

    m_hud.Tick((int)delta);
    float dt = (float)delta * 0.001f;

    if (m_targetMarkerId > 0 && m_zoom != 1.2f)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 13, m_targetMarkerId, -1, g_ll, 0, 0);
    }

    if ((m_attached == 0 && m_followEntityId != -1) || (m_inputFlags & 1) == 0)
    {
        m_zoom = m_zoom + dt * 1.5f;
        if (m_zoom > 1.2f)
            m_zoom = 1.2f;
    }
    else
    {
        m_zoom = m_zoom - dt * 1.5f;
        if (m_zoom < 0.3f)
            m_zoom = 0.3f;
    }

    if (m_attached == 0)
        m_renderService->SetGamma(0.1f);
    else
        m_renderService->SetGamma(0.2f - (m_zoom - 0.3f) * 0.2111111f);

    VIDEO_VIEW_DESC desc;
    desc.mode = 8;
    desc.scale = m_zoom;
    m_api->UpdateCamera(0, &desc);

    VIDEO_VEC3 viewVec;
    viewVec.x = m_viewAngles[0];
    viewVec.y = m_viewAngles[1];
    viewVec.z = m_viewAngles[2];
    VIDEO_VEC3 posVec;
    posVec.x = m_matrix[12];
    posVec.y = m_matrix[13];
    posVec.z = m_matrix[14];
    m_soundService->SetSoundParams(FloatBitsToDword(posVec.x), FloatBitsToDword(posVec.y), FloatBitsToDword(posVec.z),
                                   FloatBitsToDword(viewVec.x), FloatBitsToDword(viewVec.y),
                                   FloatBitsToDword(viewVec.z));

    if (m_attached != 0)
    {
        VIDEO_ENTITY *obj = (VIDEO_ENTITY *)m_api->GetEntity((dword)m_attachEntityId);
        if (m_mouseLookEnabled != 0 && obj != 0)
        {
            desiredX = m_cameraPos.x;
            desiredY = m_cameraPos.y;
            desiredZ = m_cameraPos.z;
            if (m_moveForward)
            {
                desiredX += (float)sin(m_values.yaw) * dt * 0.15f;
                desiredZ += (float)cos(m_values.yaw) * dt * 0.15f;
            }
            if (m_moveBackward)
            {
                desiredX -= (float)sin(m_values.yaw) * dt * 0.15f;
                desiredZ -= (float)cos(m_values.yaw) * dt * 0.15f;
            }
            if (m_inputFlags & 2)
            {
                m_collisionOffset = dt * 0.06f + m_collisionOffset;
                if (m_collisionOffset > 0.06f)
                    m_collisionOffset = 0.06f;
            }
            if (m_inputFlags & 4)
            {
                m_collisionOffset = m_collisionOffset - dt * 0.06f;
                if (m_collisionOffset < 0.0f)
                    m_collisionOffset = 0.0f;
            }

            float point[3];
            point[0] = desiredX;
            point[1] = desiredY;
            point[2] = desiredZ;
            float *verts;
            dword *idx;
            float collisionDistance = Collide(obj->handle, &verts, &idx, point);

            if (1.0f < collisionDistance)
            {
                float bestT = 1.0f;
                long parts = m_renderService->GetFrameCount(obj->handle);
                for (int part = 0; part < parts; ++part)
                {
                    float *meshVerts;
                    unsigned short *meshIdx;
                    VIDEO_MESH_INFO *mesh = (VIDEO_MESH_INFO *)m_renderService->GetTrack(
                        (dword)&meshVerts, (dword)&meshIdx, obj->handle, (dword)part);
                    int triCount = mesh->triangleCount;
                    if (triCount > 0)
                    {
                        int base = 0;
                        for (int triangleIndex = 0; triangleIndex < triCount; ++triangleIndex)
                        {
                            for (int edgeIndex = 0; edgeIndex < 3; ++edgeIndex)
                            {
                                int vertexIndex = meshIdx[base + edgeIndex];
                                int nextVertexIndex = meshIdx[base + ((edgeIndex + 1) % 3)];
                                float *vertex = meshVerts + vertexIndex * 10;
                                float *nextVertex = meshVerts + nextVertexIndex * 10;
                                float vertexX = vertex[0];
                                float vertexZ = vertex[2];
                                float nextVertexX = nextVertex[0];
                                float nextVertexZ = nextVertex[2];

                                float edgeX = nextVertexX - vertexX;
                                float edgeZ = -(nextVertexZ - vertexZ);
                                float edgeLength = (float)sqrt(edgeZ * edgeZ + edgeX * edgeX + 0.0f);
                                float planeNormalX = edgeZ / edgeLength;
                                float planeNormalY = 0.0f / edgeLength;
                                float planeNormalZ = edgeX / edgeLength;
                                float planeOffset = planeNormalZ * vertexZ + planeNormalX * vertexX;
                                float targetPlaneDist =
                                    (planeNormalX * desiredX + planeNormalZ * desiredZ + planeNormalY * desiredY)
                                    - planeOffset;
                                float currentPlaneDist = (planeNormalX * m_cameraPos.x + planeNormalY * m_cameraPos.y
                                                          + planeNormalZ * m_cameraPos.z)
                                                         - planeOffset;
                                float hitT = targetPlaneDist / (targetPlaneDist - currentPlaneDist);
                                float unitX = planeNormalX;
                                float unitY = planeNormalY;
                                float unitZ = planeNormalZ;

                                if (0.0 <= hitT && hitT <= bestT)
                                {
                                    float dirZRaw = 0.0f - (m_cameraPos.z - desiredZ);
                                    float dirXRaw = (m_cameraPos.x - desiredX) - 0.0f;
                                    float dirLength = (float)sqrt(dirZRaw * dirZRaw + dirXRaw * dirXRaw + 0.0f);
                                    float planeNx = dirZRaw / dirLength;
                                    float planeNy = 0.0f / dirLength;
                                    float planeNz = dirXRaw / dirLength;
                                    float planeConstant = planeNx * desiredX + planeNz * desiredZ + planeNy * desiredY;
                                    float pointPlaneDist =
                                        (planeNz * vertexZ + planeNx * vertexX + 0.0f) - planeConstant;
                                    float edgeHitT =
                                        pointPlaneDist
                                        / (pointPlaneDist
                                           - ((planeNz * nextVertexZ + planeNx * nextVertexX + 0.0f) - planeConstant));
                                    if (0.0 <= edgeHitT && edgeHitT <= 1.0)
                                    {
                                        if (0.0 < currentPlaneDist)
                                        {
                                            unitX = -unitX;
                                            unitY = -unitY;
                                            unitZ = -unitZ;
                                        }
                                        float deltaX = m_cameraPos.x - desiredX;
                                        float deltaY = m_cameraPos.y - desiredY;
                                        float deltaZ = m_cameraPos.z - desiredZ;
                                        float scaledNx = unitX * 1.01f;
                                        float scaledNy = unitY * 1.01f;
                                        float scaledNz = unitZ * 1.01f;
                                        float hitDot =
                                            deltaX * hitT * unitX + deltaY * hitT * unitY + deltaZ * hitT * unitZ;
                                        float shiftX = scaledNx * hitDot;
                                        float shiftY = scaledNy * hitDot;
                                        float hitX = shiftX + desiredX;
                                        float hitY = shiftY + desiredY;
                                        float hitZ = hitDot * scaledNz + desiredZ;
                                        bestT = hitT;
                                        point[0] = hitX;
                                        point[1] = hitY;
                                        point[2] = hitZ;
                                    }
                                }
                            }
                            base += 3;
                        }
                    }
                }
                desiredX = point[0];
                desiredY = point[1];
                desiredZ = point[2];
                collisionDistance = Collide(obj->handle, &verts, &idx, point);
                if (1.0f < collisionDistance)
                {
                    desiredX = m_cameraPos.x;
                    desiredY = m_cameraPos.y;
                    desiredZ = m_cameraPos.z;
                }
                else
                {
                    desiredY = collisionDistance + m_collisionOffset;
                }
            }
            else
            {
                desiredY = collisionDistance + m_collisionOffset;
            }

            m_values.pos[0] = desiredX;
            m_values.pos[2] = desiredZ;
            m_values.pos[1] = desiredY;
            m_renderService->UpdateEntityTransform(m_id);
            dword targetId = m_api->FindEntityByName(g_target, 0);
            m_renderService->UpdateEntityTransform(targetId);
            m_cameraPos.x = desiredX;
            m_cameraPos.y = desiredY;
            m_cameraPos.z = desiredZ;
            return 1;
        }
        return 1;
    }

    int targetCount = 0;
    int entityId = (int)m_api->FindEntityByName(g_island, 0);
    if (entityId != -1)
    {
        VIDEO_ENTITY *entity = (VIDEO_ENTITY *)m_api->GetEntity((dword)entityId);
        m_targetIds[targetCount++] = (long)entity->id;
    }
    entityId = (int)m_api->FindEntityByName(g_model, 0);
    if (entityId != -1)
    {
        VIDEO_ENTITY *entity = (VIDEO_ENTITY *)m_api->GetEntity((dword)entityId);
        m_targetIds[targetCount++] = (long)entity->id;
    }
    entityId = (int)m_api->FindEntityByName(g_fort, 0);
    if (entityId != -1)
    {
        VIDEO_ENTITY *entity = (VIDEO_ENTITY *)m_api->GetEntity((dword)entityId);
        m_targetIds[targetCount++] = (long)entity->id;
    }
    m_targetIds[targetCount] = -1;
    m_targetIds[targetCount + 1] = m_targetEntityId;
    m_targetIds[targetCount + 2] = -1;

    if (m_targetEntityId == -1)
    {
        VIDEO_ENTITY *entity = (VIDEO_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
        if (entity)
        {
            m_values.pos[1] = 0.5f;
            m_targetEntityId = m_followEntityId;
            m_values.pos[0] = entity->pos[0] - (float)sin(m_values.yaw) * m_cameraDistance;
            m_values.pos[2] = entity->pos[2] - (float)cos(m_values.yaw) * m_cameraDistance;
        }
    }

    if (m_positionInitialized == 1)
    {
        VIDEO_ENTITY *entity = (VIDEO_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
        if (entity)
        {
            m_cameraPos.x = entity->pos[0];
            m_cameraPos.y = entity->pos[1];
            m_cameraPos.z = entity->pos[2];
            m_positionInitialized = 0;
        }
    }

    VIDEO_ENTITY *obj = (VIDEO_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
    if (obj == 0)
    {
        float speed = 0.5f;
        if (GetAsyncKeyState(0x10) != 0)
            speed = 2.0f;
        desiredX = m_cameraPos.x;
        desiredY = m_cameraPos.y;
        desiredZ = m_cameraPos.z;
        if (m_moveForward)
        {
            desiredX += (float)sin(m_values.yaw) * speed * dt;
            desiredZ += (float)cos(m_values.yaw) * speed * dt;
        }
        if (m_moveBackward)
        {
            desiredX -= (float)sin(m_values.yaw) * speed * dt;
            desiredZ -= (float)cos(m_values.yaw) * speed * dt;
        }
        if (m_inputFlags & 8)
        {
            desiredX -= (float)cos(m_values.yaw) * speed * dt;
            desiredZ += (float)sin(m_values.yaw) * speed * dt;
        }
        if (m_inputFlags & 0x10)
        {
            desiredX += (float)cos(m_values.yaw) * speed * dt;
            desiredZ -= (float)sin(m_values.yaw) * speed * dt;
        }
        if (m_inputFlags & 4)
            desiredY -= speed * dt;
        if (m_inputFlags & 2)
            desiredY += speed * dt;
    }
    else
    {
        m_cameraDistance =
            (m_distanceOffset + 2.0f
             - (float)fabs(obj->matrix[0] * m_matrix[8] + obj->matrix[1] * m_matrix[9] + obj->matrix[2] * m_matrix[10]))
            * obj->radius;
        m_renderService->UpdateEntityTransform(m_id);
        desiredX = obj->matrix[12] - m_cameraDistance * m_matrix[8];
        desiredY = obj->matrix[13] - m_cameraDistance * m_matrix[9];
        desiredZ = obj->matrix[14] - m_cameraDistance * m_matrix[10];
        if (m_api->GetCursorState(0) == 2)
        {
            if (m_moveBackward)
            {
                m_distanceOffset = dt + dt + m_distanceOffset;
                if (m_distanceOffset > 2.0f)
                    m_distanceOffset = 2.0f;
            }
            if (m_moveForward)
            {
                m_distanceOffset = m_distanceOffset - (dt + dt);
                if (m_distanceOffset < 0.0)
                    m_distanceOffset = 0.0f;
            }
        }
        int seaEntityId = (int)m_api->FindEntityByName(g_sea, 0);
        SEA_API *sea = (SEA_API *)m_api->GetEntity((dword)seaEntityId);
        if (sea)
        {
            float seaHeight = sea->WaveHeight(desiredX, desiredZ) + 0.1f;
            if (desiredY < seaHeight)
                desiredY = seaHeight;
        }
    }

    for (int iteration = 0; iteration < 10; ++iteration)
    {
        float deltaX = m_cameraPos.x - desiredX;
        float deltaY = m_cameraPos.y - desiredY;
        float deltaZ = m_cameraPos.z - desiredZ;
        if ((float)sqrt(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ) <= 0.03f)
        {
            VIDEO_VEC3 currentPos;
            currentPos.x = m_cameraPos.x;
            currentPos.y = m_cameraPos.y;
            currentPos.z = m_cameraPos.z;
            VIDEO_VEC3 targetPos;
            targetPos.x = desiredX;
            targetPos.y = desiredY;
            targetPos.z = desiredZ;
            VIDEO_VEC3 adjustedPos = MoveTo(currentPos, targetPos);
            desiredX = adjustedPos.x;
            desiredY = adjustedPos.y;
            desiredZ = adjustedPos.z;
            break;
        }
        float dirX = desiredX - m_cameraPos.x;
        float dirY = desiredY - m_cameraPos.y;
        float dirZ = desiredZ - m_cameraPos.z;
        float moveLength = (float)sqrt(dirX * dirX + dirY * dirY + dirZ * dirZ);
        float unitX = dirX / moveLength;
        float unitY = dirY / moveLength;
        float unitZ = dirZ / moveLength;
        VIDEO_VEC3 currentPos;
        currentPos.x = m_cameraPos.x;
        currentPos.y = m_cameraPos.y;
        currentPos.z = m_cameraPos.z;
        VIDEO_VEC3 candidatePos;
        candidatePos.x = unitX * 0.03f + m_cameraPos.x;
        candidatePos.y = unitY * 0.03f + m_cameraPos.y;
        candidatePos.z = unitZ * 0.03f + m_cameraPos.z;
        VIDEO_VEC3 movedPos = MoveTo(currentPos, candidatePos);
        m_cameraPos.x = movedPos.x;
        m_cameraPos.y = movedPos.y;
        m_cameraPos.z = movedPos.z;
    }

    float remainingX = m_cameraPos.x - desiredX;
    float remainingY = m_cameraPos.y - desiredY;
    float remainingZ = m_cameraPos.z - desiredZ;
    if (0.03f < (float)sqrt(remainingX * remainingX + remainingY * remainingY + remainingZ * remainingZ))
    {
        desiredX = m_cameraPos.x;
        desiredY = m_cameraPos.y;
        desiredZ = m_cameraPos.z;
        if (obj != 0)
        {
            float deltaX = obj->matrix[12] - desiredX;
            float deltaZ = obj->matrix[14] - desiredZ;
            float horizontalDistance = (float)sqrt(deltaX * deltaX + deltaZ * deltaZ);
            float unitX = deltaX / horizontalDistance;
            float unitY = 0.0f / horizontalDistance;
            float unitZ = deltaZ / horizontalDistance;
            m_values.yaw = (unitX < 0.0f) ? (float)(-acos(unitZ)) : (float)acos(unitZ);
            float lookDx = obj->matrix[12] - desiredX;
            float lookDy = obj->matrix[13] - desiredY;
            float lookDz = obj->matrix[14] - desiredZ;
            float lookDistance = (float)sqrt(lookDx * lookDx + lookDy * lookDy + lookDz * lookDz);
            float lookUnitX = lookDx / lookDistance;
            float lookUnitY = lookDy / lookDistance;
            float lookUnitZ = lookDz / lookDistance;
            m_values.pitch = (float)acos(lookUnitZ * unitZ + lookUnitY * unitY + lookUnitX * unitX);
        }
    }

    m_cameraPos.x = desiredX;
    m_cameraPos.y = desiredY;
    m_cameraPos.z = desiredZ;
    m_values.pos[0] = desiredX;
    m_values.pos[1] = desiredY;
    m_values.pos[2] = desiredZ;
    return 1;
}

#pragma optimize("y", on)

dword VideoCamera::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    switch (msg)
    {
        case 0x100:
        {
            switch (wparam)
            {
                case 17:
                    m_inputFlags |= 1u;
                    if (!m_attached)
                        return 0;
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, m_targetMarkerId, -1, g_lKeyDown, 1);
                    return 0;

                case 70:
                {
                    if (m_attached)
                        return 0;
                    if (m_followEntityId == -1)
                    {
                        VIDEO_ENTITY *entity = (VIDEO_ENTITY *)m_api->GetEntity((dword)m_targetEntityId);
                        m_followEntityId = m_targetEntityId;
                        if (!entity)
                            return 0;
                        m_cameraDistance =
                            (m_distanceOffset + 2.0f
                             - (float)fabs(entity->matrix[0] * m_matrix[8] + entity->matrix[1] * m_matrix[9]
                                           + entity->matrix[2] * m_matrix[10]))
                            * entity->radius;
                        m_renderService->UpdateEntityTransform(m_id);
                        m_values.pos[0] = entity->matrix[12] - m_cameraDistance * m_matrix[8];
                        m_values.pos[1] = entity->matrix[13] - m_cameraDistance * m_matrix[9];
                        m_values.pos[2] = entity->matrix[14] - m_cameraDistance * m_matrix[10];
                        return 0;
                    }
                    m_followEntityId = -1;
                    return 0;
                }

                case 81:
                {
                    m_followEntityId = m_targetEntityId;
                    if (m_attached)
                    {
                        m_attached = 0;
                        if (m_targetMarkerId > 0)
                            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 13, m_targetMarkerId, -1, g_llEnter, 0, 0);
                        VIDEO_ENTITY *oldObj = (VIDEO_ENTITY *)m_api->GetEntity((dword)m_previousEntityId);
                        m_savedCameraPos.x = m_values.pos[0];
                        m_savedCameraPos.y = m_values.pos[1];
                        m_savedCameraPos.z = m_values.pos[2];
                        m_previousEntityId = -1;
                        VIDEO_ENTITY *newObj = (VIDEO_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
                        if (!newObj)
                            return 0;
                        m_cameraDistance =
                            (m_distanceOffset + 2.0f
                             - (float)fabs(newObj->matrix[0] * m_matrix[8] + newObj->matrix[1] * m_matrix[9]
                                           + newObj->matrix[2] * m_matrix[10]))
                            * newObj->radius;
                        m_renderService->UpdateEntityTransform(m_id);
                        m_cameraPos.x = oldObj->matrix[8] * m_values.pos[2] + oldObj->matrix[4] * m_values.pos[1]
                                        + oldObj->matrix[0] * m_values.pos[0] + oldObj->matrix[12];
                        m_cameraPos.y = oldObj->matrix[9] * m_values.pos[2] + oldObj->matrix[5] * m_values.pos[1]
                                        + oldObj->matrix[1] * m_values.pos[0] + oldObj->matrix[13];
                        m_cameraPos.z = oldObj->matrix[10] * m_values.pos[2] + oldObj->matrix[6] * m_values.pos[1]
                                        + oldObj->matrix[2] * m_values.pos[0] + oldObj->matrix[14];
                        m_values.pos[0] = newObj->matrix[12] - m_cameraDistance * m_matrix[8];
                        m_values.pos[1] = newObj->matrix[13] - m_cameraDistance * m_matrix[9];
                        m_values.pos[2] = newObj->matrix[14] - m_cameraDistance * m_matrix[10];
                        return 0;
                    }
                    VIDEO_ENTITY *entity = (VIDEO_ENTITY *)m_api->GetEntity((dword)m_attachEntityId);
                    if (!entity)
                        return 0;
                    if (m_savedCameraPos.x + m_savedCameraPos.y + m_savedCameraPos.z == 0.0)
                    {
                        float *verts;
                        unsigned short *idx;
                        m_renderService->GetTrack((dword)&verts, (dword)&idx, entity->handle, 0);
                        float sz = 0;
                        float sy = 0;
                        float sx = 0;
                        for (int corner = 0; corner < 3; ++corner)
                        {
                            int vertexIndex = idx[corner];
                            sx += verts[vertexIndex * 10 + 0];
                            sy += verts[vertexIndex * 10 + 1];
                            sz += verts[vertexIndex * 10 + 2];
                        }
                        m_values.pos[0] = sx * 0.33333334f;
                        m_values.pos[1] = sy * 0.33333334f;
                        m_values.pos[2] = sz * 0.33333334f;
                    }
                    else
                    {
                        m_values.pos[0] = m_savedCameraPos.x;
                        m_values.pos[1] = m_savedCameraPos.y;
                        m_values.pos[2] = m_savedCameraPos.z;
                    }
                    m_cameraPos.x = m_values.pos[0];
                    m_cameraPos.y = m_values.pos[1];
                    m_cameraPos.z = m_values.pos[2];
                    m_previousEntityId = m_attachEntityId;
                    m_attached = 1;
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 13, m_targetMarkerId, -1, g_llLeave, 1, 0);
                    return 0;
                }

                case 84:
                {
                    dword entityId = m_api->FindEntityByName(g_ship, 0);
                    VIDEO_ENTITY *entity;
                    for (;;)
                    {
                        entity = (VIDEO_ENTITY *)m_api->GetEntity(entityId);
                        if (entity)
                        {
                            VIDEO_OWNER *owner = entity->owner;
                            if (owner && owner->state == 1)
                                break;
                        }
                        entityId = m_api->SelectNextEntity();
                        if ((long)entityId <= 0)
                            return 0;
                    }
                    entity->pos[0] = m_values.pos[0];
                    entity->pos[2] = m_values.pos[2];
                    entity->yaw = m_values.yaw;
                    return 0;
                }

                case 96:
                {
                    dword eventId = (dword)(VAPI_SEND_EVENT_FOR_REPLY_OF(m_api))(
                        m_api, 14, 0, m_targetEntityId, g_fireFmt, m_id, m_matrix[12], m_matrix[13], m_matrix[14],
                        -m_viewAngles[0], m_viewAngles[1], 8.0, 50.0);
                    m_api->CreateEntityDefault(g_cannonball, (dword)-1, eventId);
                    return 0;
                }

                case 98:
                    m_inputFlags |= 4u;
                    return 0;
                case 100:
                    m_inputFlags |= 8u;
                    return 0;
                case 102:
                    m_inputFlags |= 0x10u;
                    return 0;
                case 104:
                    m_inputFlags |= 2u;
                    return 0;

                case 115:
                {
                    if (m_recording || m_bytesPerPixel == -1)
                        return 0;
                    int fileIndex = 0;
                    while (true)
                    {
                        sprintf(m_filename, g_videoFmt, fileIndex);
                        if (_access(m_filename, 0) == -1)
                            break;
                        ++fileIndex;
                    }
                    SHORT shiftState = GetAsyncKeyState(0x10);
                    bool shiftDown = shiftState != 0;
                    if (shiftDown)
                        ShowCursor(1);
                    m_recording = m_writer.Open(m_filename, m_screenWidth, m_screenHeight, (byte)shiftDown);
                    if (shiftDown)
                        ShowCursor(0);
                    m_api->SetupCursor(0, 0);
                    if (!m_recording)
                        return 0;
                    void *systemApi = m_api->GetCoreInterface(-1);
                    (VAPI_SEND_MESSAGE_OF((VAPI *)systemApi))((VAPI *)systemApi, 0x23, 2, -1, g_lRecordStart, 40);
                    return 0;
                }

                case 116:
                {
                    if (!m_recording)
                        return 0;
                    void *systemApi = m_api->GetCoreInterface(-1);
                    (VAPI_SEND_MESSAGE_OF((VAPI *)systemApi))((VAPI *)systemApi, 0x23, 2, -1, g_lRecordStop, -1);
                    m_writer.Close();
                    m_recording = 0;
                    return 0;
                }

                default:
                    return 0;
            }
        }

        case 0x101:
        {
            switch (wparam)
            {
                case 17:
                    m_inputFlags &= ~1u;
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, m_targetMarkerId, -1, g_lKeyUp, 0);
                    return 0;
                case 98:
                    m_inputFlags &= ~4u;
                    return 0;
                case 100:
                    m_inputFlags &= ~8u;
                    return 0;
                case 102:
                    m_inputFlags &= ~0x10u;
                    return 0;
                case 104:
                    m_inputFlags &= ~2u;
                    return 0;
                default:
                    return 0;
            }
        }

        case 0x200:
        {
            if (!m_mouseLookEnabled)
                return 0;
            VIDEO_ENTITY *entity = (VIDEO_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
            dword cursorPos[2];
            m_api->GetCursorState(cursorPos);
            float cursorScale = (m_zoom - 0.3f) * 0.8333333f + 0.25f;
            long deltaX = (long)(lparam & 0xFFFF) - (long)cursorPos[0];
            long deltaY = (long)(lparam >> 16) - (long)cursorPos[1];
            float yawDelta = (float)deltaX * cursorScale * m_mouseSensitivity;
            float pitchDelta = (float)deltaY * cursorScale * m_mouseSensitivity;
            if (m_attached)
            {
                m_values.yaw = yawDelta + m_values.yaw;
                m_values.pitch = (float)deltaY * cursorScale * m_mouseSensitivity + m_values.pitch;
                if (m_values.pitch > 0.67f)
                    m_values.pitch = 0.67f;
                if (m_values.pitch < -1.6f)
                    m_values.pitch = -1.6f;
                return 0;
            }
            m_values.yaw = yawDelta + m_values.yaw;
            if (!entity)
            {
                m_values.pitch = pitchDelta + m_values.pitch;
                return 0;
            }
            m_values.pitch = pitchDelta * 0.5f + m_values.pitch;
            if (m_values.pitch > 0.32f)
                m_values.pitch = 0.32f;
            if (m_values.pitch < -0.4f)
                m_values.pitch = -0.4f;
            return 0;
        }

        case 0x201:
            m_moveForward = 1;
            return 0;

        case 0x202:
            m_moveForward = 0;
            return 0;

        case 0x204:
            m_moveBackward = 1;
            return 0;

        case 0x205:
            m_moveBackward = 0;
            return 0;

        case 0x207:
            if (m_api->GetCursorState(0) == 1)
            {
                m_api->SetupCursor(2, 0);
                m_mouseLookEnabled = 1;
            }
            else
            {
                m_api->SetupCursor(1, 0);
                m_mouseLookEnabled = 0;
            }
            return 0;

        default:
            return 0;
    }
}

dword VideoCamera::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;
    VIDEO_MESSAGE_CURSOR cursor;
    cursor.words = &((MESSAGE_CURSOR *)pData)->payload.word.word0;

    switch (messageHead.type)
    {
        case 0x0E:
        {
            memcpy(&m_cameraPos, cursor.words, sizeof(m_cameraPos));
            m_values.pos[0] = m_cameraPos.x;
            m_values.pos[1] = m_cameraPos.y;
            m_values.pos[2] = m_cameraPos.z;
            m_values.pitch = cursor.floats[3];
            m_values.yaw = cursor.floats[4];
            m_values.roll = cursor.floats[5];
            return 1;
        }

        case 0x13:
        {
            m_attached = 0;
            if (m_targetMarkerId > 0)
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 13, m_targetMarkerId, -1, g_llMsg2, 0, 0);
            m_savedCameraPos = VIDEO_VEC3(m_values.pos[0], m_values.pos[1], m_values.pos[2]);
            m_previousEntityId = -1;

            VIDEO_ENTITY *entity = (VIDEO_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
            if (entity)
            {
                m_cameraDistance = (m_distanceOffset + 2.0f
                                    - (float)fabs(entity->matrix[1] * m_matrix[9] + entity->matrix[0] * m_matrix[8]
                                                  + entity->matrix[2] * m_matrix[10]))
                                   * entity->radius;
                m_renderService->UpdateEntityTransform(m_id);
                m_values.pos[0] = entity->matrix[12] - m_cameraDistance * m_matrix[8];
                m_values.pos[1] = entity->matrix[13] - m_cameraDistance * m_matrix[9];
                m_values.pos[2] = entity->matrix[14] - m_cameraDistance * m_matrix[10];

                int seaEntityId = (int)m_api->FindEntityByName(g_seaMsg, 0);
                SEA_API *sea = (SEA_API *)m_api->GetEntity((dword)seaEntityId);
                if (sea)
                {
                    float seaHeight = sea->WaveHeight(m_values.pos[0], m_values.pos[2]) + 0.1f;
                    if (m_values.pos[1] < seaHeight)
                        m_values.pos[1] = seaHeight;
                }
            }

            VIDEO_VIEW *view = (VIDEO_VIEW *)m_api->GetCamera(0);
            if (!view)
                return 1;

            float posX = m_values.pos[0];
            float posY = m_values.pos[1];
            float posZ = m_values.pos[2];
            view->x = posX;
            view->y = posY;
            view->z = posZ;

            if (entity)
            {
                float targetDx = entity->matrix[12] - view->x;
                float targetDy = posY - view->y;
                float targetDz = entity->matrix[14] - view->z;
                float targetDistance = (float)sqrt(targetDz * targetDz + targetDy * targetDy + targetDx * targetDx);
                float unitX = targetDx / targetDistance;
                float unitY = targetDy / targetDistance;
                float unitZ = targetDz / targetDistance;
                m_values.yaw = (unitX < 0.0f) ? (float)(-acos(unitZ)) : (float)acos(unitZ);
                float lookDx = entity->matrix[12] - view->x;
                float lookDy = entity->matrix[13] - view->y;
                float lookDz = entity->matrix[14] - view->z;
                float lookDistance = (float)sqrt(lookDz * lookDz + lookDy * lookDy + lookDx * lookDx);
                float lookUnitX = lookDx / lookDistance;
                float lookUnitY = lookDy / lookDistance;
                float lookUnitZ = lookDz / lookDistance;
                m_values.pitch = (float)acos(lookUnitZ * unitZ + lookUnitY * unitY + lookUnitX * unitX);
            }

            view->pitch = m_values.pitch;
            view->yaw = m_values.yaw;
            view->roll = m_values.roll;
            return 1;
        }

        case 0x14:
            m_mouseSensitivity = cursor.floats[0];
            return 1;

        case 0x17:
            m_api->SetupCursor(2, 0);
            return 1;

        case 0x7EA:
        {
            if (cursor.words[0] != 0)
            {
                m_attachEntityId = (long)cursor.words[1];
                return 1;
            }
            m_followEntityId = (long)cursor.words[1];
            m_targetEntityId = (long)cursor.words[1];
            if (m_targetMarkerId < 0)
            {
                m_targetMarkerId = (long)m_api->CreateEntityDefault(g_targetMsg, 0x40, 0);
                if (m_followEntityId > 0 && m_targetMarkerId > 0)
                {
                    VIDEO_ENTITY *destination = (VIDEO_ENTITY *)m_api->GetEntity((dword)m_targetMarkerId);
                    VIDEO_ENTITY *source = (VIDEO_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
                    if (destination && source)
                    {
                        destination->owner = source->owner;
                        return 1;
                    }
                }
            }
            return 1;
        }

        case 0x7ED:
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 13, m_targetMarkerId, -1, g_llMsg, cursor.words[0], 0);
            return 1;

        default:
            return 1;
    }
}
