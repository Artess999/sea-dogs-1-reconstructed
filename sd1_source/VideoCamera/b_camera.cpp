#include <windows.h>
#include "float_control.h"
#include <ddraw.h>
#include "engine_views.h"
#include "sea_entity.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <io.h>
#include "VideoCamera.h"
#include "message_cursor.h"

inline CVECTOR operator-(const CVECTOR &lhs, const GAME_VECTOR &rhs)
{
    return CVECTOR(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new VideoCamera;
}

VideoCamera::VideoCamera()
{
    m_api = 0;
    m_api2d = 0;
    m_renderService = 0;
    m_soundService = 0;
    m_recording = 0;
}

VideoCamera::~VideoCamera()
{
    if (m_api)
    {
        m_api->SetWatcher(0, m_id, 0);
    }
}

float VideoCamera::Collide(dword handle, float **outVerts, dword **outIdx, float *point)
{
    float *vertices;
    unsigned short *indices;
    GeometryGroup *meshInfo = (GeometryGroup *)m_renderService->GetTrack((dword)&vertices, (dword)&indices, handle, 0);
    if (!meshInfo)
    {
        return 999.99902f;
    }
    int triangleCount = meshInfo->m_triangleCount;
    int triangleIndex = 0;
    if (triangleCount <= 0)
        return 999.99902f;

    while (triangleIndex < triangleCount)
    {
        int edgeIndex;
        for (edgeIndex = 0; edgeIndex < VIDEOCAMERA_TRIANGLE_VERTEX_COUNT; ++edgeIndex)
        {
            float *vertexA = vertices
                             + indices[triangleIndex * VIDEOCAMERA_TRIANGLE_VERTEX_COUNT + edgeIndex]
                                   * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE;
            float *vertexB;
            if (edgeIndex == 2)
                vertexB = vertices
                          + indices[triangleIndex * VIDEOCAMERA_TRIANGLE_VERTEX_COUNT]
                                * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE;
            else
                vertexB = vertices
                          + indices[triangleIndex * VIDEOCAMERA_TRIANGLE_VERTEX_COUNT + edgeIndex + 1]
                                * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE;
            float *vertexC;
            if (edgeIndex == 0)
                vertexC = vertices
                          + indices[triangleIndex * VIDEOCAMERA_TRIANGLE_VERTEX_COUNT + 2]
                                * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE;
            else
                vertexC = vertices
                          + indices[triangleIndex * VIDEOCAMERA_TRIANGLE_VERTEX_COUNT + edgeIndex - 1]
                                * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE;

            CVECTOR pointRel(point[0] - vertexA[0], 0.0f, point[2] - vertexA[2]);
            CVECTOR edgeB(vertexB[0] - vertexA[0], 0.0f, vertexB[2] - vertexA[2]);
            CVECTOR edgeC(vertexC[0] - vertexA[0], 0.0f, vertexC[2] - vertexA[2]);
            CVECTOR pointCross = edgeB ^ pointRel;
            CVECTOR edgeCross = edgeB ^ edgeC;
            if (pointCross.y * edgeCross.y < 0.0)
                break;
        }
        if (edgeIndex == VIDEOCAMERA_TRIANGLE_VERTEX_COUNT)
        {
            float *triA =
                vertices
                + indices[triangleIndex * VIDEOCAMERA_TRIANGLE_VERTEX_COUNT] * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE;
            float *triVertex = vertices
                               + indices[triangleIndex * VIDEOCAMERA_TRIANGLE_VERTEX_COUNT + 1]
                                     * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE;
            CVECTOR ab(triVertex[0] - triA[0], triVertex[1] - triA[1], triVertex[2] - triA[2]);
            triVertex = vertices
                        + indices[triangleIndex * VIDEOCAMERA_TRIANGLE_VERTEX_COUNT + 2]
                              * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE;
            CVECTOR ac(triVertex[0] - triA[0], triVertex[1] - triA[1], triVertex[2] - triA[2]);
            CVECTOR cross = ab ^ ac;
            float crossLength = (float)sqrt(cross.z * cross.z + cross.y * cross.y + cross.x * cross.x);
            CVECTOR normal(cross.x / crossLength, cross.y / crossLength, cross.z / crossLength);
            CVECTOR triPos(triA);
            float planeOffset = triPos.x * normal.x + normal.y * triPos.y + normal.z * triPos.z;
            float pointDotX = normal.x * point[0];
            float pointDotZ = normal.z * point[2];
            float planeDistance = pointDotX - normal.y + pointDotZ - planeOffset;
            *outVerts = vertices;
            *outIdx = reinterpret_cast<dword *>(&indices[triangleIndex * VIDEOCAMERA_TRIANGLE_VERTEX_COUNT]);
            float mirrorPlaneDistance = normal.y;
            mirrorPlaneDistance += pointDotZ;
            mirrorPlaneDistance += pointDotX;
            mirrorPlaneDistance -= planeOffset;
            return (planeDistance + planeDistance) / (planeDistance - mirrorPlaneDistance) - 1.0f;
        }
        ++triangleIndex;
    }
    return 999.99902f;
}

BOOL VideoCamera::Init(void *api)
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
    if (!m_api2d)
    {
        return 0;
    }

    m_cameraPos = CVECTOR(0.0f, 0.0f, 0.0f);
    m_savedCameraPos = CVECTOR(0.0f, 0.0f, 0.0f);

    m_flags = 0x15;
    m_categoryFlags = 5;
    m_cameraDistance = 2.0f;
    m_mouseSensitivity = 0.002f;
    m_attachEntityId = -1;
    m_targetEntityId = -1;
    m_followEntityId = -1;
    m_mouseLookEnabled = 1;
    m_attached = 0;
    m_pos.x = 0.0f;
    m_pos.y = 0.2f;
    m_pos.z = 0.0f;
    m_distanceOffset = 1.0f;
    m_collisionOffset = 0.03f;

    m_api->SetupCursor(2, 0);
    m_api->SetWatcher(1, m_id, 2);

    ENGINE_CAMERA_RECORD desc;
    desc.m_flags = 4;
    desc.m_entityA = m_id;
    desc.m_entityB = -1;
    m_targetMarkerId = -1;
    m_zoom = 1.2f;
    m_positionInitialized = 1;
    m_moveBackward = 0;
    m_moveForward = 0;
    m_inputFlags = 0;
    m_api->UpdateCamera(0, &desc);

    m_recording = 0;
    DDSURFACEDESC2 *mode = (DDSURFACEDESC2 *)m_renderService->GetTextureDesc(-1);
    if (!mode)
    {
        return 0;
    }
    m_pitch = mode->lPitch;
    m_screenWidth = mode->dwWidth;
    m_screenHeight = mode->dwHeight;
    switch (mode->ddpfPixelFormat.dwRGBBitCount)
    {
        case 16:
            mode->ddpfPixelFormat.dwGBitMask = 0x07E0;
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

    m_hud.InitFont(mode->dwWidth, mode->dwHeight);
    return 1;
}

long VideoCamera::Execute(dword delta)
{
    if (m_recording && m_api2d)
    {
        unsigned int *pixels = (unsigned int *)m_api2d->LockSprite(-1);
        m_writer.Frame(pixels, (int)m_pitch, (int)m_bytesPerPixel);
        m_api2d->UnlockSprite(-1, pixels);
        if (!m_writer.WriteFrame())
        {
            m_recording = 0;
            m_writer.Close();
        }
    }

    CVECTOR desiredPos = m_cameraPos;

    m_hud.Tick((int)delta);
    float dt = (float)delta * 0.001f;

    if (m_targetMarkerId > 0 && m_zoom != 1.2f)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_PARAMETER, m_targetMarkerId, -1, "ll", 0, 0);
    }

    if ((m_attached != 0 || m_followEntityId == -1) && (m_inputFlags & 1) != 0)
    {
        m_zoom = m_zoom - dt * 1.5f;
        if (m_zoom < 0.3f)
            m_zoom = 0.3f;
    }
    else
    {
        m_zoom = m_zoom + dt * 1.5f;
        if (m_zoom > 1.2f)
            m_zoom = 1.2f;
    }

    if (m_attached != 0)
        m_renderService->SetGamma(0.2f - (m_zoom - 0.3f) * 0.2111111f);
    else
        m_renderService->SetGamma(0.1f);

    ENGINE_CAMERA_RECORD desc;
    desc.m_flags = 8;
    desc.m_fov = m_zoom;
    m_api->UpdateCamera(0, &desc);

    CVECTOR viewVec(m_angles.x, m_angles.y, m_angles.z);
    CVECTOR posVec(m_matrix.m[12], m_matrix.m[13], m_matrix.m[14]);
    m_soundService->SetSoundParams(posVec, viewVec);

    if (m_attached != 0)
    {
        GAME_ENTITY *obj = (GAME_ENTITY *)m_api->GetEntity((dword)m_attachEntityId);
        if (m_mouseLookEnabled != 0 && obj != 0)
        {
            desiredPos = m_cameraPos;
            if (m_moveForward)
            {
                desiredPos.x += (float)sin(m_dir.y) * dt * 0.15f;
                desiredPos.z += (float)cos(m_dir.y) * dt * 0.15f;
            }
            if (m_moveBackward)
            {
                desiredPos.x -= (float)sin(m_dir.y) * dt * 0.15f;
                desiredPos.z -= (float)cos(m_dir.y) * dt * 0.15f;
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

            CVECTOR point;
            bool hitFound = false;
            float *verts;
            dword *indices;
            float collisionDistance = Collide(obj->m_handle, &verts, &indices, &desiredPos.x);

            if (collisionDistance <= 1.0f)
            {
                desiredPos.y = collisionDistance + m_collisionOffset;
            }
            else
            {
                float bestT = 1.0f;
                long parts = m_renderService->GetFrameCount(obj->m_handle);
                for (int part = 0; part < parts; ++part)
                {
                    float *meshVerts;
                    unsigned short *meshIdx;
                    GeometryGroup *mesh = (GeometryGroup *)m_renderService->GetTrack((dword)&meshVerts, (dword)&meshIdx,
                                                                                     obj->m_handle, (dword)part);
                    if (!mesh)
                    {
                        continue;
                    }
                    int triCount = mesh->m_triangleCount;
                    if (triCount > 0)
                    {
                        int base = 0;
                        for (int triangleIndex = 0; triangleIndex < triCount; ++triangleIndex)
                        {
                            for (int edgeIndex = 0; edgeIndex < VIDEOCAMERA_TRIANGLE_VERTEX_COUNT; ++edgeIndex)
                            {
                                int nextEdge = edgeIndex + 1;
                                if (nextEdge == VIDEOCAMERA_TRIANGLE_VERTEX_COUNT)
                                    nextEdge = 0;
                                int vertexIndex = meshIdx[base + edgeIndex];
                                CVECTOR edgeStartVec =
                                    CVECTOR(meshVerts[vertexIndex * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE], 0.0f,
                                            meshVerts[vertexIndex * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE + 2]);
                                int nextVertexIndex = meshIdx[base + nextEdge];
                                CVECTOR edgeEndVec =
                                    CVECTOR(meshVerts[nextVertexIndex * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE], 0.0f,
                                            meshVerts[nextVertexIndex * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE + 2]);
                                CVECTOR edge(edgeEndVec.x - edgeStartVec.x, 0.0f, edgeEndVec.z - edgeStartVec.z);
                                CVECTOR normal = !(edge ^ CVECTOR(0.0f, 1.0f, 0.0f));
                                CVECTOR unitNormal = normal;
                                float planeOffset = normal | edgeStartVec;
                                float targetPlaneDist = (normal | desiredPos) - planeOffset;
                                float currentPlaneDist = (normal | m_cameraPos) - planeOffset;
                                float hitT = targetPlaneDist / (targetPlaneDist - currentPlaneDist);
                                if (0.0 <= hitT && hitT <= bestT)
                                {
                                    CVECTOR ray = m_cameraPos - desiredPos;
                                    CVECTOR perp = !(ray ^ CVECTOR(0.0f, 1.0f, 0.0f));
                                    float perpPlane = perp | desiredPos;
                                    float sideStart = (perp | edgeStartVec) - perpPlane;
                                    float sideEnd = (perp | edgeEndVec) - perpPlane;
                                    float sideT = sideStart / (sideStart - sideEnd);
                                    if (0.0 <= sideT && sideT <= 1.0)
                                    {
                                        bestT = hitT;
                                        if (0.0 < currentPlaneDist)
                                            unitNormal = -unitNormal;
                                        CVECTOR travel = m_cameraPos - desiredPos;
                                        CVECTOR offset = travel * hitT;
                                        CVECTOR scaledNormal = unitNormal * 1.01f;
                                        float hitDot = unitNormal | offset;
                                        point = scaledNormal * hitDot + desiredPos;
                                        hitFound = true;
                                    }
                                }
                            }
                            base += VIDEOCAMERA_TRIANGLE_VERTEX_COUNT;
                        }
                    }
                }
                if (hitFound)
                {
                    desiredPos = point;
                }
                collisionDistance = Collide(obj->m_handle, &verts, &indices, &desiredPos.x);
                if (collisionDistance <= 1.0f)
                {
                    desiredPos.y = collisionDistance + m_collisionOffset;
                }
                else
                {
                    desiredPos = m_cameraPos;
                }
            }

            m_pos.x = desiredPos.x;
            m_pos.y = desiredPos.y;
            m_pos.z = desiredPos.z;
            m_renderService->UpdateEntityTransform(m_id);
            dword targetId = m_api->FindEntityByName("target", 0);
            m_renderService->UpdateEntityTransform(targetId);
            m_cameraPos = desiredPos;
            return 1;
        }
        return 1;
    }

    int targetCount = 0;
    int entityId = (int)m_api->FindEntityByName("island", 0);
    if (entityId != -1)
    {
        GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)entityId);
        if (entity)
        {
            m_targetIds[targetCount++] = (long)entity->m_serviceId;
        }
    }
    entityId = (int)m_api->FindEntityByName("model", 0);
    if (entityId != -1)
    {
        GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)entityId);
        if (entity)
        {
            m_targetIds[targetCount++] = (long)entity->m_serviceId;
        }
    }
    entityId = (int)m_api->FindEntityByName("fort", 0);
    if (entityId != -1)
    {
        GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)entityId);
        if (entity)
        {
            m_targetIds[targetCount++] = (long)entity->m_serviceId;
        }
    }
    m_targetIds[targetCount] = -1;
    ++targetCount;
    m_targetIds[targetCount] = m_targetEntityId;
    m_targetIds[targetCount + 1] = -1;

    if (m_targetEntityId == -1)
    {
        GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
        if (entity)
        {
            m_pos.y = 0.5f;
            m_targetEntityId = m_followEntityId;
            m_pos.x = entity->m_pos.x - (float)sin(m_dir.y) * m_cameraDistance;
            m_pos.z = entity->m_pos.z - (float)cos(m_dir.y) * m_cameraDistance;
        }
    }

    if (m_positionInitialized == 1)
    {
        GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
        if (entity)
        {
            m_cameraPos = CVECTOR(entity->m_pos.x, entity->m_pos.y, entity->m_pos.z);
            m_positionInitialized = 0;
        }
    }

    GAME_ENTITY *obj = (GAME_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
    if (obj != 0)
    {
        float facingDot = obj->m_matrix.m[2] * m_matrix.m[10];
        facingDot += obj->m_matrix.m[1] * m_matrix.m[9];
        facingDot += obj->m_matrix.m[0] * m_matrix.m[8];
        m_cameraDistance = (m_distanceOffset + 2.0f - (float)fabs(facingDot)) * obj->m_radius;
        m_renderService->UpdateEntityTransform(m_id);
        desiredPos.x = obj->m_matrix.m[12] - m_cameraDistance * m_matrix.m[8];
        desiredPos.y = obj->m_matrix.m[13] - m_cameraDistance * m_matrix.m[9];
        desiredPos.z = obj->m_matrix.m[14] - m_cameraDistance * m_matrix.m[10];
        if (m_api->GetCursorState(0) == 2)
        {
            if (m_moveBackward)
            {
                m_distanceOffset = m_distanceOffset + (dt + dt);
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
        SEA *sea = (SEA *)m_api->GetEntity((dword)m_api->FindEntityByName("sea", 0));
        if (sea)
        {
            float seaHeight = sea->WaveHeight(desiredPos.x, desiredPos.z) + 0.1f;
            if (desiredPos.y < seaHeight)
                desiredPos.y = seaHeight;
        }
    }
    else
    {
        float speed = 0.5f;
        if (GetAsyncKeyState(VK_SHIFT) != 0)
            speed = 2.0f;
        if (m_moveForward)
        {
            desiredPos.x += (float)sin(m_dir.y) * speed * dt;
            desiredPos.z += (float)cos(m_dir.y) * speed * dt;
        }
        if (m_moveBackward)
        {
            desiredPos.x -= (float)sin(m_dir.y) * speed * dt;
            desiredPos.z -= (float)cos(m_dir.y) * speed * dt;
        }
        if (m_inputFlags & 8)
        {
            desiredPos.x -= (float)cos(m_dir.y) * speed * dt;
            desiredPos.z += (float)sin(m_dir.y) * speed * dt;
        }
        if (m_inputFlags & 0x10)
        {
            desiredPos.x += (float)cos(m_dir.y) * speed * dt;
            desiredPos.z -= (float)sin(m_dir.y) * speed * dt;
        }
        if (m_inputFlags & 4)
            desiredPos.y -= speed * dt;
        if (m_inputFlags & 2)
            desiredPos.y += speed * dt;
    }

    for (int iteration = 0; iteration < 10; ++iteration)
    {
        CVECTOR distanceVec = m_cameraPos - desiredPos;
        if ((float)sqrt(~distanceVec) <= 0.03f)
        {
            desiredPos = MoveTo(m_cameraPos, desiredPos);
            break;
        }
        CVECTOR direction = desiredPos - m_cameraPos;
        CVECTOR unitDir = !direction;
        CVECTOR offset = unitDir * 0.03f;
        CVECTOR candidatePos = m_cameraPos + offset;
        m_cameraPos = MoveTo(m_cameraPos, candidatePos);
    }

    CVECTOR remainVec = m_cameraPos - desiredPos;
    if (0.03f < (float)sqrt(~remainVec))
    {
        desiredPos = m_cameraPos;
        if (obj != 0)
        {
            CVECTOR targetPos(obj->m_matrix.m[12], desiredPos.y, obj->m_matrix.m[14]);
            CVECTOR yawDir = !(targetPos - desiredPos);
            if (yawDir.x >= 0.0f)
                m_dir.y = (float)acos(yawDir.z);
            else
                m_dir.y = -(float)acos(yawDir.z);
            targetPos = CVECTOR(obj->m_matrix.m[12], obj->m_matrix.m[13], obj->m_matrix.m[14]);
            CVECTOR pitchDir = !(targetPos - desiredPos);
            ResetFloatingPointUnit();
            m_dir.x = (float)acos(pitchDir | yawDir);
        }
    }

    m_pos.x = desiredPos.x;
    m_pos.y = desiredPos.y;
    m_pos.z = desiredPos.z;
    m_cameraPos = desiredPos;
    return 1;
}

long VideoCamera::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    dword cursorPos[2];
    switch (msg)
    {
        case WM_KEYDOWN:
        {
            switch (wparam)
            {
                case VK_CONTROL:
                    m_inputFlags |= 1u;
                    if (!m_attached)
                        return 0;
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_targetMarkerId, -1, "l", 1);
                    return 0;

                case 'h':
                    m_inputFlags |= 2u;
                    return 0;

                case 'b':
                    m_inputFlags |= 4u;
                    return 0;
                case 'd':
                    m_inputFlags |= 8u;
                    return 0;
                case 'f':
                    m_inputFlags |= 0x10u;
                    return 0;
                case 'Q':
                {
                    m_followEntityId = m_targetEntityId;
                    if (m_attached)
                    {
                        m_attached = 0;
                        if (m_targetMarkerId > 0)
                            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_PARAMETER, m_targetMarkerId, -1, "ll",
                                                          0, 0);
                        GAME_ENTITY *oldObj = (GAME_ENTITY *)m_api->GetEntity((dword)m_refId);
                        m_savedCameraPos = CVECTOR(m_pos.x, m_pos.y, m_pos.z);
                        m_refId = -1;
                        GAME_ENTITY *newObj = (GAME_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
                        if (!newObj)
                            return 0;
                        float facingDot = newObj->m_matrix.m[1] * m_matrix.m[9] + newObj->m_matrix.m[0] * m_matrix.m[8];
                        float facingDotZ = newObj->m_matrix.m[2] * m_matrix.m[10];
                        m_cameraDistance =
                            (m_distanceOffset + 2.0f - (float)fabs(facingDot + facingDotZ)) * newObj->m_radius;
                        m_renderService->UpdateEntityTransform(m_id);
                        if (oldObj)
                        {
                            m_cameraPos.x = oldObj->m_matrix.m[8] * m_pos.z + oldObj->m_matrix.m[4] * m_pos.y
                                            + oldObj->m_matrix.m[0] * m_pos.x + oldObj->m_matrix.m[12];
                            m_cameraPos.y = oldObj->m_matrix.m[9] * m_pos.z + oldObj->m_matrix.m[5] * m_pos.y
                                            + oldObj->m_matrix.m[1] * m_pos.x + oldObj->m_matrix.m[13];
                            m_cameraPos.z = oldObj->m_matrix.m[10] * m_pos.z + oldObj->m_matrix.m[6] * m_pos.y
                                            + oldObj->m_matrix.m[2] * m_pos.x + oldObj->m_matrix.m[14];
                        }
                        else
                        {
                            m_cameraPos = m_savedCameraPos;
                        }
                        m_pos.x = newObj->m_matrix.m[12] - m_matrix.m[8] * m_cameraDistance;
                        m_pos.y = newObj->m_matrix.m[13] - m_matrix.m[9] * m_cameraDistance;
                        m_pos.z = newObj->m_matrix.m[14] - m_cameraDistance * m_matrix.m[10];
                        return 0;
                    }
                    GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_attachEntityId);
                    if (!entity)
                        return 0;
                    if (m_savedCameraPos.z + m_savedCameraPos.x + m_savedCameraPos.y == 0.0)
                    {
                        float *verts;
                        unsigned short *indices;
                        m_renderService->GetTrack((dword)&verts, (dword)&indices, entity->m_handle, 0);
                        CVECTOR pos = CVECTOR(0.0f, 0.0f, 0.0f);
                        for (int corner = 0; corner < VIDEOCAMERA_TRIANGLE_VERTEX_COUNT; ++corner)
                        {
                            int vertexIndex = indices[corner];
                            pos.x += verts[vertexIndex * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE + 0];
                            pos.y += verts[vertexIndex * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE + 1];
                            pos.z += verts[vertexIndex * VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE + 2];
                        }
                        m_pos.x = pos.x * 0.33333334f;
                        m_pos.y = pos.y * 0.33333334f;
                        m_pos.z = pos.z * 0.33333334f;
                    }
                    else
                    {
                        m_pos.x = m_savedCameraPos.x;
                        m_pos.y = m_savedCameraPos.y;
                        m_pos.z = m_savedCameraPos.z;
                    }
                    m_cameraPos = CVECTOR(m_pos.x, m_pos.y, m_pos.z);
                    m_refId = m_attachEntityId;
                    m_attached = 1;
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_PARAMETER, m_targetMarkerId, -1, "ll", 1, 0);
                    return 0;
                }

                case 'T':
                {
                    dword entityId = m_api->FindEntityByName("ship", 0);
                    GAME_ENTITY *entity;
                    for (;;)
                    {
                        entity = (GAME_ENTITY *)m_api->GetEntity(entityId);
                        if (entity)
                        {
                            PLAYER *owner = entity->m_owner;
                            if (owner && owner->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
                            {
                                break;
                            }
                        }
                        entityId = m_api->SelectNextEntity();
                        if ((long)entityId <= 0)
                            return 0;
                    }
                    entity->m_pos.x = m_pos.x;
                    entity->m_pos.z = m_pos.z;
                    entity->m_dir.y = m_dir.y;
                    return 0;
                }

                case 'F':
                {
                    if (m_attached)
                        return 0;
                    if (m_followEntityId == -1)
                    {
                        m_followEntityId = m_targetEntityId;
                        GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_targetEntityId);
                        if (!entity)
                            return 0;
                        float facingDot = entity->m_matrix.m[1] * m_matrix.m[9] + entity->m_matrix.m[0] * m_matrix.m[8];
                        float facingDotZ = entity->m_matrix.m[2] * m_matrix.m[10];
                        m_cameraDistance =
                            (m_distanceOffset + 2.0f - (float)fabs(facingDot + facingDotZ)) * entity->m_radius;
                        m_renderService->UpdateEntityTransform(m_id);
                        m_pos.x = entity->m_matrix.m[12] - m_matrix.m[8] * m_cameraDistance;
                        m_pos.y = entity->m_matrix.m[13] - m_matrix.m[9] * m_cameraDistance;
                        m_pos.z = entity->m_matrix.m[14] - m_cameraDistance * m_matrix.m[10];
                        return 0;
                    }
                    m_followEntityId = -1;
                    return 0;
                }

                case VK_NUMPAD0:
                {
                    dword eventId = (dword)(VAPI_SEND_EVENT_FOR_REPLY_OF(m_api))(
                        m_api, MSG_ENGINE_SET_DATA, 0, m_targetEntityId, "l_fff_fff_ff", m_id, m_matrix.m[12],
                        m_matrix.m[13], m_matrix.m[14], -m_angles.x, m_angles.y, 8.0, 50.0);
                    m_api->CreateEntityDefault("cannonball", -1, eventId);
                    return 0;
                }

                case 's':
                {
                    if (m_recording || m_bytesPerPixel == -1)
                        return 0;
                    int fileIndex = 0;
                    while (true)
                    {
                        sprintf(m_filename, "video_%x.avi", fileIndex);
                        if (_access(m_filename, 0) == -1)
                            break;
                        ++fileIndex;
                    }
                    SHORT shiftState = GetAsyncKeyState(VK_SHIFT);
                    bool shiftDown = shiftState != 0;
                    if (shiftDown)
                        ShowCursor(1);
                    unsigned int screenWidth = m_screenWidth;
                    unsigned int screenHeight = m_screenHeight;
                    m_recording = m_writer.Open(m_filename, screenWidth, screenHeight, (byte)shiftDown);
                    if (shiftDown)
                        ShowCursor(0);
                    m_api->SetupCursor(0, 0);
                    if (!m_recording)
                        return 0;
                    void *systemApi = m_api->GetCoreInterface(-1);
                    if (!systemApi)
                    {
                        m_writer.Close();
                        m_recording = 0;
                        return 0;
                    }
                    (VAPI_SEND_MESSAGE_OF((VAPI *)systemApi))((VAPI *)systemApi, MSG_ENGINE_SET_OVERRIDE_DELTA, 2, -1,
                                                              "l", 40);
                    return 0;
                }

                case 't':
                {
                    if (!m_recording)
                        return 0;
                    void *systemApi = m_api->GetCoreInterface(-1);
                    if (systemApi)
                    {
                        (VAPI_SEND_MESSAGE_OF(
                            (VAPI *)systemApi))((VAPI *)systemApi, MSG_ENGINE_SET_OVERRIDE_DELTA, 2, -1, "l", -1);
                    }
                    m_writer.Close();
                    m_recording = 0;
                    return 0;
                }

                default:
                    return 0;
            }
        }

        case WM_KEYUP:
        {
            switch (wparam)
            {
                case VK_CONTROL:
                    m_inputFlags &= ~1u;
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_targetMarkerId, -1, "l", 0);
                    return 0;
                case 'h':
                    m_inputFlags &= ~2u;
                    return 0;
                case 'b':
                    m_inputFlags &= ~4u;
                    return 0;
                case 'd':
                    m_inputFlags &= ~8u;
                    return 0;
                case 'f':
                    m_inputFlags &= ~0x10u;
                    return 0;
                default:
                    return 0;
            }
        }

        case WM_MOUSEMOVE:
        {
            if (!m_mouseLookEnabled)
                return 0;
            GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
            m_api->GetCursorState(cursorPos);
            float cursorScale = (m_zoom - 0.3f) * 0.8333333f + 0.25f;
            long deltaX = (long)(lparam & 0xFFFF) - (long)cursorPos[0];
            long deltaY = (long)(lparam >> 16) - (long)cursorPos[1];
            float yawDelta = (float)deltaX * cursorScale * m_mouseSensitivity;
            float pitchDelta = (float)deltaY;
            pitchDelta *= cursorScale;
            pitchDelta *= m_mouseSensitivity;
            if (m_attached)
            {
                m_dir.y = yawDelta + m_dir.y;
                m_dir.x = pitchDelta + m_dir.x;
                if (m_dir.x > 0.67f)
                    m_dir.x = 0.67f;
                if (m_dir.x < -1.6f)
                    m_dir.x = -1.6f;
                return 0;
            }
            float yawStep = yawDelta;
            m_dir.y = yawStep + m_dir.y;
            if (!entity)
            {
                m_dir.x = pitchDelta + m_dir.x;
                return 0;
            }
            m_dir.x = pitchDelta * 0.5f + m_dir.x;
            if (m_dir.x > 0.32f)
                m_dir.x = 0.32f;
            if (m_dir.x < -0.4f)
                m_dir.x = -0.4f;
            return 0;
        }

        case WM_LBUTTONDOWN:
            m_moveForward = 1;
            return 0;

        case WM_LBUTTONUP:
            m_moveForward = 0;
            return 0;

        case WM_RBUTTONDOWN:
            m_moveBackward = 1;
            return 0;

        case WM_RBUTTONUP:
            m_moveBackward = 0;
            return 0;

        case WM_MBUTTONDOWN:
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

long VideoCamera::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
    GAME_ENTITY *entity;
    ENGINE_CAMERA_RECORD *view;
    CVECTOR dir;
    CVECTOR cameraDir;

    switch ((long)messageHead.type)
    {
        case MSG_ENGINE_SET_DATA:
        {
            m_cameraPos.x = cursor.PeekFloat();
            cursor.SkipWords(1);
            m_cameraPos.y = cursor.PeekFloat();
            cursor.SkipWords(1);
            m_cameraPos.z = cursor.PeekFloat();
            cursor.SkipWords(1);
            m_pos.x = m_cameraPos.x;
            m_pos.y = m_cameraPos.y;
            m_pos.z = m_cameraPos.z;
            m_dir.x = cursor.PeekFloat();
            cursor.SkipWords(1);
            m_dir.y = cursor.PeekFloat();
            cursor.SkipWords(1);
            m_dir.z = cursor.PeekFloat();
            cursor.SkipWords(1);
            break;
        }

        case MSG_CAMERA_FOLLOW_RELEASE_LOOK:
        {
            m_attached = 0;
            if (m_targetMarkerId > 0)
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_PARAMETER, m_targetMarkerId, -1, "ll", 0, 0);
            m_savedCameraPos = CVECTOR(m_pos.x, m_pos.y, m_pos.z);
            m_refId = -1;

            entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
            if (entity)
            {
                float facingDot = entity->m_matrix.m[1] * m_matrix.m[9] + entity->m_matrix.m[0] * m_matrix.m[8];
                float facingDotZ = entity->m_matrix.m[2] * m_matrix.m[10];
                m_cameraDistance = (m_distanceOffset + 2.0f - (float)fabs(facingDot + facingDotZ)) * entity->m_radius;
                m_renderService->UpdateEntityTransform(m_id);
                m_pos.x = entity->m_matrix.m[12] - (m_matrix.m[8] * 1.0f) * m_cameraDistance;
                m_pos.y = entity->m_matrix.m[13] - m_matrix.m[9] * m_cameraDistance;
                m_pos.z = entity->m_matrix.m[14] - m_cameraDistance * (m_matrix.m[10]);

                SEA *sea = (SEA *)m_api->GetEntity((dword)m_api->FindEntityByName("sea", 0));
                if (sea)
                {
                    float seaHeight = sea->WaveHeight(m_pos.x, m_pos.z) + 0.1f;
                    if (m_pos.y < seaHeight)
                        m_pos.y = seaHeight;
                }
            }

            view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
            if (!view)
                break;

            view->m_vecA.x = m_pos.x;
            view->m_vecA.y = m_pos.y;
            view->m_vecA.z = m_pos.z;

            if (entity)
            {
                dir = !(CVECTOR(entity->m_matrix.m[12], view->m_vecA.y, entity->m_matrix.m[14]) - view->m_vecA);
                if (dir.x >= 0.0f)
                    m_dir.y = (float)acos(dir.z);
                else
                    m_dir.y = -(float)acos(dir.z);

                cameraDir =
                    !(CVECTOR(entity->m_matrix.m[12], entity->m_matrix.m[13], entity->m_matrix.m[14]) - view->m_vecA);
                m_dir.x = (float)acos(dir | cameraDir);
            }

            view->m_vecB.x = m_dir.x;
            view->m_vecB.y = m_dir.y;
            view->m_vecB.z = m_dir.z;
            break;
        }

        case MSG_CAMERA_SET_SENSITIVITY:
            m_mouseSensitivity = cursor.PeekFloat(0);
            break;

        case MSG_ENGINE_DEACTIVATE_INTERFACE:
            m_api->SetupCursor(2, 0);
            break;

        case MSG_VIDEOCAMERA_SET_TARGET:
        {
            if (cursor.ReadWord() == 0)
            {
                m_followEntityId = (long)cursor.PeekWord();
                m_targetEntityId = (long)cursor.PeekWord();
                if (m_targetMarkerId < 0)
                {
                    m_targetMarkerId = (long)m_api->CreateEntityDefault("target", 0x40, 0);
                    if (m_followEntityId > 0 && m_targetMarkerId > 0)
                    {
                        GAME_ENTITY *destination = (GAME_ENTITY *)m_api->GetEntity((dword)m_targetMarkerId);
                        GAME_ENTITY *source = (GAME_ENTITY *)m_api->GetEntity((dword)m_followEntityId);
                        if (destination && source)
                        {
                            destination->m_owner = source->m_owner;
                        }
                    }
                }
            }
            else
            {
                m_attachEntityId = (long)cursor.PeekWord();
            }
            break;
        }

        case MSG_CAMERA_SET_AIM_STATE:
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_PARAMETER, m_targetMarkerId, -1, "ll",
                                          cursor.PeekWord(0), 0);
            break;

        default:
            break;
    }
    return 1;
}
