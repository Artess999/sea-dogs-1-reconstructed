#include <windows.h>
#include "engine_views.h"
#include "log.h"
#include <math.h>
#include "CAMERA_FOLLOW.h"

static const char g_funcExecuteName[] = "Camera::Execute(DWORD time)";
static const char g_funcProcessName[] = "Camera::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)";
static const char g_funcProcessDataName[] = "Camera::ProcessMessage(BYTE* pData)";
const char g_funcMoveName[] = "Camera::Move(CVECTOR prev_pos, CVECTOR pos)";
const char g_funcTraceName[] = "Camera::trace(long geoid, Vertex3DF** _vrt, Triangle3DF** _trg, CVECTOR *pos)";

// Module string data, declaration order matches the reference .data block.
static char g_strLl[] = "ll";
static char g_strTarget[] = "target";
static char g_strIsland[] = "island";
static char g_strModel[] = "model";
static char g_strFort[] = "fort";
static char g_strSea[] = "sea";
static char g_strCoordinator[] = "coordinator";
static char g_strShip[] = "ship";
static char g_strBallistic[] = "ballistic";
static char g_strFireFormat[] = "l_fff_ff_ff";
static char g_strLl_2[] = "ll";
static char g_strLl_3[] = "ll";
static char g_strL[] = "l";
static char g_strL_2[] = "l";
static char g_strLl_4[] = "ll";
static char g_strTarget_2[] = "target";
static char g_strLl_5[] = "ll";
static char g_strSea_2[] = "sea";
char g_strGeometryError[] = "a head of geometry does not exists";
static char g_strLl_6[] = "ll";

void *g_log = 0;
static char g_eventData[4];

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new Camera;
}

dword Camera::Init(void *apiPtr)
{
    VAPI *api = (VAPI *)apiPtr;
    g_log = api->GetLog();
    m_api = api;
    if (!m_api)
        return 0;

    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderService)
        return 0;

    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    void *dispatchObject = m_api->GetCoreInterface(-1);
    if (!dispatchObject)
        return 0;

    m_controls = (CAMERA_FOLLOW_CONTROLS *)(VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)dispatchObject))(
        dispatchObject, 0xBD4, 0, 0, g_eventData);

    m_currentPos = CVECTOR(0.0f);
    m_savedLookPos = CVECTOR(0.0f);

    m_flags = 0x15;
    unk_40 = 1;
    m_viewDistance = 2.0f;
    m_mouseSensitivity = 0.002f;
    m_lookTargetId = -1;
    m_lastTargetId = -1;
    m_targetId = -1;
    m_controlsEnabled = 1;
    m_lookMode = 0;
    m_yawFollowTarget = 0;
    m_values.pos[0] = 0.0f;
    m_values.pos[1] = 0.2f;
    m_values.pos[2] = 0.0f;
    m_distanceBias = 1.0f;
    m_heightOffset = 0.03f;

    m_api->SetupCursor(2, 0);
    m_api->SetWatcher(1, m_id, 2);

    CAMERA_VIEW_DESC desc;
    desc.mode = 4;
    desc.handle = m_id;
    desc.flag = -1;
    m_targetMarkerId = -1;
    m_viewScale = 1.2f;
    m_snapToTarget = 1;
    m_moveBackward = 0;
    m_moveForward = 0;
    m_controlFlags = 0;
    m_api->UpdateCamera(0, &desc);

    m_gameInfo = (CAMERA_GAMEINFO *)m_api->GetGameConfig();
    if (!m_gameInfo)
        return 0;
    m_pitchOffset = 0.0f;
    m_coordinator = 0;
    return 1;
}

dword Camera::Execute(dword time)
{
    try
    {
        float dt = (float)time * 0.001f;
        if (m_targetMarkerId > 0 && m_viewScale != 1.2f)
        {
            (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 13, m_targetMarkerId, -1, g_strLl, 0, 0);
        }

        if ((m_lookMode == 0 && m_targetId != -1) || (m_controlFlags & 1) == 0)
        {
            m_viewScale = m_viewScale + dt * 1.5f;
            if (m_viewScale > 1.2f)
                m_viewScale = 1.2f;
        }
        else
        {
            m_viewScale = m_viewScale - dt * 1.5f;
            if (m_viewScale < 0.3f)
                m_viewScale = 0.3f;
        }

        if (m_lookMode)
            m_renderService->SetGamma(0.2f - (m_viewScale - 0.3f) * 0.2111111f);

        CAMERA_VIEW_DESC desc;
        desc.mode = 8;
        desc.scale = m_viewScale;
        m_api->UpdateCamera(0, &desc);

        CVECTOR angles;
        angles.x = m_angles[0];
        angles.y = m_angles[1];
        angles.z = m_angles[2];
        CVECTOR viewPos;
        viewPos.x = m_matrix[12];
        viewPos.y = m_matrix[13];
        viewPos.z = m_matrix[14];
        m_soundService->SetSoundParams(viewPos, angles);

        if (m_lookMode == 0)
        {
            int targetCount = 0;
            int entityId = (int)m_api->FindEntityByName(g_strIsland, 0);
            if (entityId != -1)
            {
                CAMERA_ENTITY *entity = (CAMERA_ENTITY *)m_api->GetEntity((dword)entityId);
                m_targetIds[targetCount++] = entity->entityId;
            }
            entityId = (int)m_api->FindEntityByName(g_strModel, 0);
            if (entityId != -1)
            {
                CAMERA_ENTITY *entity = (CAMERA_ENTITY *)m_api->GetEntity((dword)entityId);
                m_targetIds[targetCount++] = entity->entityId;
            }
            entityId = (int)m_api->FindEntityByName(g_strFort, 0);
            if (entityId != -1)
            {
                CAMERA_ENTITY *entity = (CAMERA_ENTITY *)m_api->GetEntity((dword)entityId);
                m_targetIds[targetCount++] = entity->entityId;
            }
            m_targetIds[targetCount++] = -1;
            m_targetIds[targetCount++] = m_lastTargetId;
            m_targetIds[targetCount++] = -1;

            if (m_lastTargetId == -1)
            {
                CAMERA_ENTITY *entity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                if (entity)
                {
                    m_values.pos[0] = entity->pos[0] - (float)sin(m_values.yaw) * m_viewDistance;
                    m_values.pos[1] = 0.5f;
                    m_values.pos[2] = entity->pos[2] - (float)cos(m_values.yaw) * m_viewDistance;
                    m_lastTargetId = m_targetId;
                }
            }

            if (m_snapToTarget == 1)
            {
                CAMERA_ENTITY *entity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                if (entity)
                {
                    m_currentPos.x = entity->pos[0];
                    m_currentPos.y = entity->pos[1];
                    m_currentPos.z = entity->pos[2];
                    m_snapToTarget = 0;
                }
            }

            CVECTOR localPos;
            localPos.x = m_currentPos.x;
            localPos.y = m_currentPos.y;
            localPos.z = m_currentPos.z;

            CAMERA_ENTITY *targetEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
            if (targetEntity == 0)
            {
                float speed = 0.5f;
                if (m_controlFlags & 0x20)
                    speed = 2.0f;
                if (m_moveForward)
                {
                    localPos.x += (float)sin(m_values.yaw) * speed * dt;
                    localPos.z += (float)cos(m_values.yaw) * speed * dt;
                }
                if (m_moveBackward)
                {
                    localPos.x -= (float)sin(m_values.yaw) * speed * dt;
                    localPos.z -= (float)cos(m_values.yaw) * speed * dt;
                }
                if (m_controlFlags & 8)
                {
                    localPos.x -= (float)cos(m_values.yaw) * speed * dt;
                    localPos.z += (float)sin(m_values.yaw) * speed * dt;
                }
                if (m_controlFlags & 0x10)
                {
                    localPos.x += (float)cos(m_values.yaw) * speed * dt;
                    localPos.z -= (float)sin(m_values.yaw) * speed * dt;
                }
                if (m_controlFlags & 4)
                    localPos.y -= speed * dt;
                if (m_controlFlags & 2)
                    localPos.y += speed * dt;
            }
            else
            {
                if (m_yawFollowTarget)
                    m_values.yaw = targetEntity->yaw - m_targetYawOffset;

                float facingDot = targetEntity->matrix[0] * m_matrix[8] + targetEntity->matrix[1] * m_matrix[9]
                                  + targetEntity->matrix[2] * m_matrix[10];
                m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(facingDot)) * targetEntity->radius;
                m_renderService->UpdateEntityTransform(m_id);
                localPos.x = targetEntity->matrix[12] - m_viewDistance * m_matrix[8];
                localPos.y = targetEntity->matrix[13] - m_viewDistance * m_matrix[9];
                localPos.z = targetEntity->matrix[14] - m_viewDistance * m_matrix[10];

                if (m_api->GetCursorState(0) == 2)
                {
                    if (m_moveBackward)
                    {
                        m_distanceBias = dt + dt + m_distanceBias;
                        float limit = 1.0f / targetEntity->radius;
                        if (limit < m_distanceBias)
                            m_distanceBias = limit;
                    }
                    if (m_moveForward)
                    {
                        m_distanceBias = m_distanceBias - (dt + dt);
                        if (m_distanceBias < 0.0f)
                            m_distanceBias = 0.0f;
                    }
                }

                int seaId = (int)m_api->FindEntityByName(g_strSea, 0);
                SEA_API *seaApi = (SEA_API *)m_api->GetEntity((dword)seaId);
                if (seaApi)
                {
                    float waterLevel = seaApi->WaveHeight(localPos.x, localPos.z) + 0.1f;
                    if (localPos.y < waterLevel)
                        localPos.y = waterLevel;
                }
            }

            m_renderService->SetGamma(0.03f);

            float dx = m_currentPos.x - localPos.x;
            float dy = m_currentPos.y - localPos.y;
            float dz = m_currentPos.z - localPos.z;
            if ((float)sqrt(dx * dx + dy * dy + dz * dz) < 6.0f)
            {
                CVECTOR queryAngles;
                queryAngles.x = 0.0f;
                queryAngles.y = 0.0f;
                queryAngles.z = 0.0f;
                CVECTOR queryExtents;
                queryExtents.x = 0.03f;
                queryExtents.y = 0.03f;
                queryExtents.z = 0.03f;
                int hitCount;
                CAMERA_MESH_ENTRY *hitList = (CAMERA_MESH_ENTRY *)m_renderService->QueryCollision(
                    (dword)&m_currentPos, (dword)&queryAngles, (dword)&queryExtents, (dword)&hitCount, 0x1c,
                    (dword)m_targetIds);
                if (hitList != 0)
                {
                    while (hitList != 0)
                    {
                        m_currentPos.z += 0.03f;
                        hitList = (CAMERA_MESH_ENTRY *)m_renderService->QueryCollision(
                            (dword)&m_currentPos, (dword)&queryAngles, (dword)&queryExtents, (dword)&hitCount, 0x1c,
                            (dword)m_targetIds);
                    }
                }

                int step;
                for (step = 0; step < 0x14; ++step)
                {
                    float ddx = m_currentPos.x - localPos.x;
                    float ddy = m_currentPos.y - localPos.y;
                    float ddz = m_currentPos.z - localPos.z;
                    if ((float)sqrt(ddx * ddx + ddy * ddy + ddz * ddz) <= 0.03f)
                    {
                        CVECTOR movedPos = Move(m_currentPos, localPos);
                        localPos = movedPos;
                        break;
                    }

                    float toX = localPos.x - m_currentPos.x;
                    float toY = localPos.y - m_currentPos.y;
                    float toZ = localPos.z - m_currentPos.z;
                    float length = (float)sqrt(toX * toX + toY * toY + toZ * toZ);
                    float stepX = toX / length;
                    float stepY = toY / length;
                    float stepZ = toZ / length;
                    CVECTOR candidate;
                    candidate.x = stepX * 0.03f + m_currentPos.x;
                    candidate.y = stepY * 0.03f + m_currentPos.y;
                    candidate.z = stepZ * 0.03f + m_currentPos.z;
                    CVECTOR movedPos = Move(m_currentPos, candidate);
                    m_currentPos = movedPos;
                }

                float offsetX = m_currentPos.x - localPos.x;
                float offsetY = m_currentPos.y - localPos.y;
                float offsetZ = m_currentPos.z - localPos.z;
                if ((float)sqrt(offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ) > 0.03f)
                {
                    localPos.x = m_currentPos.x;
                    localPos.y = m_currentPos.y;
                    localPos.z = m_currentPos.z;
                    if (targetEntity != 0)
                    {
                        float yawDx = targetEntity->matrix[12] - localPos.x;
                        float yawDz = targetEntity->matrix[14] - localPos.z;
                        float yawDistance = (float)sqrt(yawDx * yawDx + yawDz * yawDz);
                        float yawDirX = yawDx / yawDistance;
                        float yawDirY = 0.0f / yawDistance;
                        float yawDirZ = yawDz / yawDistance;
                        if (yawDirX < 0.0f)
                            m_values.yaw = -(float)acos(yawDirZ);
                        else
                            m_values.yaw = (float)acos(yawDirZ);

                        float pitchDx = targetEntity->matrix[12] - localPos.x;
                        float pitchDy = targetEntity->matrix[13] - localPos.y;
                        float pitchDz = targetEntity->matrix[14] - localPos.z;
                        float pitchDistance = (float)sqrt(pitchDx * pitchDx + pitchDy * pitchDy + pitchDz * pitchDz);
                        float pitchDirX = pitchDx / pitchDistance;
                        float pitchDirY = pitchDy / pitchDistance;
                        float pitchDirZ = pitchDz / pitchDistance;
                        double pitchDot = pitchDirX * yawDirX + pitchDirY * yawDirY + pitchDirZ * yawDirZ;
                        if (pitchDot < -1.0)
                            pitchDot = -1.0;
                        if (pitchDot > 1.0)
                            pitchDot = 1.0;
                        m_values.pitch = (float)acos(pitchDot);
                    }
                }
            }

            m_values.pos[0] = localPos.x;
            m_values.pos[1] = localPos.y;
            m_values.pos[2] = localPos.z;
            m_currentPos = localPos;
        }
        else
        {
            CAMERA_ENTITY *targetEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_lookTargetId);
            if (m_controlsEnabled && targetEntity)
            {
                CAMERA_ENTITY *oldEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_lastTargetId);
                if (oldEntity)
                {
                    float facingDot = oldEntity->matrix[8] * m_matrix[8] + oldEntity->matrix[9] * m_matrix[9]
                                      + oldEntity->matrix[10] * m_matrix[10];
                    float tiltBlend = facingDot - 1.0f;
                    m_values.roll = tiltBlend * oldEntity->roll;
                    m_values.pitch = tiltBlend * oldEntity->pitch + m_pitchOffset;
                }

                CVECTOR localPos;
                localPos.x = m_currentPos.x;
                localPos.y = m_currentPos.y;
                localPos.z = m_currentPos.z;
                float speed = 0.15f;
                if (m_controlFlags & 0x20)
                    speed = 0.5f;
                if (m_controlsEnabled)
                {
                    if (m_moveForward)
                    {
                        localPos.x += (float)sin(m_values.yaw) * speed * dt;
                        localPos.z += (float)cos(m_values.yaw) * speed * dt;
                    }
                    if (m_controlsEnabled && m_moveBackward)
                    {
                        localPos.x -= (float)sin(m_values.yaw) * speed * dt;
                        localPos.z -= (float)cos(m_values.yaw) * speed * dt;
                    }
                }
                if (m_controlFlags & 2)
                {
                    m_heightOffset = dt * 0.06f + m_heightOffset;
                    if (m_heightOffset > 0.06f)
                        m_heightOffset = 0.06f;
                }
                if (m_controlFlags & 4)
                {
                    m_heightOffset = m_heightOffset - dt * 0.06f;
                    if (m_heightOffset < 0.0f)
                        m_heightOffset = 0.0f;
                }

                Vertex3DF *hitVertices = 0;
                Triangle3DF *hitTriangles = 0;
                float traceDistance = trace(targetEntity->meshHandle, &hitVertices, &hitTriangles, &localPos);
                if (1.0f < traceDistance)
                {
                    float bestHitT = 1.0f;
                    CVECTOR bestPosition = localPos;
                    long partCount = m_renderService->GetFrameCount(targetEntity->meshHandle);
                    int partIndex;
                    for (partIndex = 0; partIndex < partCount; ++partIndex)
                    {
                        Vertex3DF *meshVertices;
                        unsigned short *meshIndices;
                        CAMERA_MESH_INFO *mesh = (CAMERA_MESH_INFO *)m_renderService->GetTrack(
                            (dword)&meshVertices, (dword)&meshIndices, targetEntity->meshHandle, (dword)partIndex);
                        int triCount = mesh->triangleCount;
                        int triIndex;
                        for (triIndex = 0; triIndex < triCount; ++triIndex)
                        {
                            int edgeIndex;
                            for (edgeIndex = 0; edgeIndex < 3; ++edgeIndex)
                            {
                                int nextEdge = edgeIndex + 1;
                                if (nextEdge == 3)
                                    nextEdge = 0;
                                Vertex3DF *edgeStart = &meshVertices[meshIndices[triIndex * 3 + edgeIndex]];
                                Vertex3DF *edgeEnd = &meshVertices[meshIndices[triIndex * 3 + nextEdge]];

                                float edgeDz = edgeEnd->pos.z - edgeStart->pos.z;
                                float edgeDx = edgeEnd->pos.x - edgeStart->pos.x;
                                float normalZ = -edgeDz;
                                float normalX = 0.0f;
                                float normalY = 0.0f;
                                float edgeLength = (float)sqrt(normalZ * normalZ + edgeDx * edgeDx);
                                normalZ = normalZ / edgeLength;
                                normalY = 0.0f / edgeLength;
                                normalX = edgeDx / edgeLength;
                                float edgePlane = normalX * edgeStart->pos.z + normalZ * edgeStart->pos.x;
                                float targetDistance =
                                    (normalZ * localPos.x + normalX * localPos.z + normalY * localPos.y) - edgePlane;
                                float currentDistance =
                                    (normalZ * m_currentPos.x + normalX * m_currentPos.z + normalY * m_currentPos.y)
                                    - edgePlane;
                                float hitT = targetDistance / (targetDistance - currentDistance);
                                if (0.0f <= hitT && hitT <= bestHitT)
                                {
                                    float rayDz = m_currentPos.z - localPos.z;
                                    float rayDy = m_currentPos.y - localPos.y;
                                    float rayDx = m_currentPos.x - localPos.x;
                                    float perpZ = 0.0f - rayDz;
                                    float perpX = rayDx - 0.0f;
                                    float perpLength = (float)sqrt(perpZ * perpZ + perpX * perpX);
                                    float perpNormalZ = perpZ / perpLength;
                                    float perpNormalY = 0.0f / perpLength;
                                    float perpNormalX = perpX / perpLength;
                                    float perpPlane = perpNormalX * localPos.x + perpNormalZ * localPos.z;
                                    float sideStart = (perpNormalX * edgeStart->pos.z + perpNormalZ * edgeStart->pos.x
                                                       + perpNormalY * edgeStart->pos.y)
                                                      - perpPlane;
                                    float sideEnd = (perpNormalX * edgeEnd->pos.z + perpNormalZ * edgeEnd->pos.x
                                                     + perpNormalY * edgeEnd->pos.y)
                                                    - perpPlane;
                                    float sideT = sideStart / (sideStart - sideEnd);
                                    if (0.0f <= sideT && sideT <= 1.0f)
                                    {
                                        if (0.0f < currentDistance)
                                        {
                                            normalX = -normalX;
                                            normalY = -normalY;
                                            normalZ = -normalZ;
                                        }
                                        float travelDz = m_currentPos.z - localPos.z;
                                        float travelDy = m_currentPos.y - localPos.y;
                                        float travelDx = m_currentPos.x - localPos.x;
                                        float offsetX = travelDx * hitT;
                                        float offsetY = travelDy * hitT;
                                        float offsetZ = travelDz * hitT;
                                        float offsetNormalZ = normalZ * 1.01f;
                                        float offsetNormalY = normalY * 1.01f;
                                        float offsetNormalX = normalX * 1.01f;
                                        float hitDot = offsetZ * normalZ + normalX * offsetX + normalY * offsetY;
                                        float hitPosX = offsetNormalX * hitDot + localPos.x;
                                        float hitPosY = offsetNormalY * hitDot + localPos.y;
                                        float hitPosZ = offsetNormalZ * hitDot + localPos.z;
                                        bestHitT = hitT;
                                        bestPosition.x = hitPosX;
                                        bestPosition.y = hitPosY;
                                        bestPosition.z = hitPosZ;
                                    }
                                }
                            }
                        }
                    }

                    localPos = bestPosition;
                    traceDistance = trace(targetEntity->meshHandle, &hitVertices, &hitTriangles, &localPos);
                    if (1.0f < traceDistance)
                    {
                        localPos.x = m_currentPos.x;
                        localPos.y = m_currentPos.y;
                        localPos.z = m_currentPos.z;
                    }
                    else
                    {
                        localPos.y = traceDistance + m_heightOffset;
                    }
                }
                else
                {
                    localPos.y = traceDistance + m_heightOffset;
                }

                m_values.pos[0] = localPos.x;
                m_values.pos[1] = localPos.y;
                m_values.pos[2] = localPos.z;
                m_renderService->UpdateEntityTransform(m_id);
                dword targetId = m_api->FindEntityByName(g_strTarget, 0);
                m_renderService->UpdateEntityTransform(targetId);
                m_currentPos = localPos;
            }
        }
        return 1;
    }
    catch (char *error)
    {
        ((LOG *)g_log)->AppendTrace((void *)error);
        ((LOG *)g_log)->AppendTrace((void *)g_funcExecuteName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcExecuteName);
        throw;
    }
}

dword Camera::ProcessMessage(dword Msg, dword wParam, dword lParam)
{
    try
    {
        long cursorPos[2];
        if (!m_coordinator)
        {
            m_coordinator = (COORDINATOR_API *)m_api->GetEntity(m_api->FindEntityByName(g_strCoordinator, 0));
        }

        if (GetAsyncKeyState(VK_CONTROL) != 0 && Msg == WM_KEYDOWN && wParam == 'L' && m_coordinator != 0
            && (m_coordinator->GetInt(13) & 0x10) != 0)
        {
            dword entityId = m_api->FindEntityByName(g_strShip, 0);
            while (true)
            {
                CAMERA_ENTITY *entity = (CAMERA_ENTITY *)m_api->GetEntity(entityId);
                CAMERA_OWNER *owner = entity->owner;
                if (entity && owner && owner->state == 1)
                {
                    entity->pos[0] = m_values.pos[0];
                    entity->pos[2] = m_values.pos[2];
                    entity->yaw = m_values.yaw;
                    return 0;
                }
                entityId = m_api->SelectNextEntity();
                if ((int)entityId <= 0)
                    break;
            }
        }

        if (GetAsyncKeyState(VK_CONTROL) && Msg == WM_KEYDOWN && wParam == 'F')
        {
            if (m_coordinator != 0 && (m_coordinator->GetInt(13) & 0x20) != 0 && !m_lookMode)
            {
                if (m_targetId == -1)
                {
                    m_targetId = m_lastTargetId;
                    CAMERA_ENTITY *lockEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_lastTargetId);
                    if (lockEntity)
                    {
                        float facingDot = lockEntity->matrix[0] * m_matrix[8] + lockEntity->matrix[1] * m_matrix[9]
                                          + lockEntity->matrix[2] * m_matrix[10];
                        m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(facingDot)) * lockEntity->radius;
                        m_renderService->UpdateEntityTransform(m_id);
                        m_values.pos[0] = lockEntity->matrix[12] - m_viewDistance * m_matrix[8];
                        m_values.pos[1] = lockEntity->matrix[13] - m_viewDistance * m_matrix[9];
                        m_values.pos[2] = lockEntity->matrix[14] - m_matrix[10] * m_viewDistance;
                    }
                }
                else
                {
                    m_targetId = -1;
                }
            }
        }
        else if (Msg == WM_KEYDOWN && wParam == VK_NUMPAD0)
        {
            if (m_coordinator != 0 && (m_coordinator->GetInt(13) & 4) != 0)
            {
                dword ballisticId = m_api->CreateEntityDefault(g_strBallistic, 0x21, 0);
                (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 0xE, ballisticId, m_id, g_strFireFormat,
                                                                      unk_34, m_matrix[12], m_matrix[13], m_matrix[14],
                                                                      -m_angles[0], m_angles[1], 8.0, 50.0);
            }
        }

        switch (Msg)
        {
            case WM_MOUSEMOVE:
                if (m_controlsEnabled)
                {
                    CAMERA_ENTITY *targetEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                    m_api->GetCursorState(cursorPos);
                    float dx = (float)((long)(lParam & 0xFFFF) - cursorPos[0]);
                    float dy = (float)((long)(lParam >> 16) - cursorPos[1]);
                    if (m_gameInfo->flags & 1)
                        dx = -dx;
                    if (m_gameInfo->flags & 2)
                        dy = -dy;
                    dx = ((m_viewScale - 0.3f) * 0.8333333f + 0.25f) * dx;
                    dy = ((m_viewScale - 0.3f) * 0.8333333f + 0.25f) * dy;
                    dx = dx * m_mouseSensitivity;
                    dy = dy * m_mouseSensitivity;
                    if (m_lookMode)
                    {
                        m_values.yaw = dx + m_values.yaw;
                        m_pitchOffset = m_pitchOffset + dy;
                        if (m_pitchOffset > 0.67f)
                            m_pitchOffset = 0.67f;
                        if (m_pitchOffset < -1.6f)
                            m_pitchOffset = -1.6f;
                    }
                    else if (!targetEntity)
                    {
                        m_values.yaw = dx + m_values.yaw;
                        m_values.pitch = dy + m_values.pitch;
                    }
                    else
                    {
                        if (m_yawFollowTarget)
                            m_targetYawOffset = m_targetYawOffset - dx;
                        else
                            m_values.yaw = dx + m_values.yaw;
                        m_values.pitch = dy * 0.5f + m_values.pitch;
                        if (m_values.pitch > 0.32f)
                            m_values.pitch = 0.32f;
                        if (m_values.pitch < -0.4f)
                            m_values.pitch = -0.4f;
                    }
                }
                break;

            case WM_KEYUP:
                switch (m_controls->Find(0, (int)wParam))
                {
                    case 0xA:
                        m_moveForward = 0;
                        break;
                    case 0xB:
                        m_moveBackward = 0;
                        break;
                    case 0x15:
                        m_controlFlags &= ~1u;
                        (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 0xE, m_targetMarkerId, -1,
                                                                              g_strL_2, 0);
                        break;
                    case 0x23:
                        m_controlFlags &= ~2u;
                        break;
                    case 0x24:
                        m_controlFlags &= ~4u;
                        break;
                    case 0x25:
                        m_controlFlags &= ~0x20u;
                        break;
                    default:
                        return 0;
                }
                return 0;

            case WM_KEYDOWN:
                if (m_controls->Find(0, (int)wParam) == 9)
                {
                    m_targetId = m_lastTargetId;
                    if (m_lookMode)
                    {
                        m_values.yaw = m_angles[1];
                        m_values.roll = 0.0f;
                        m_lookMode = 0;
                        if (m_targetMarkerId > 0)
                        {
                            (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 13, m_targetMarkerId, -1,
                                                                                  g_strLl_2, 0, 0);
                        }
                        CAMERA_ENTITY *attachedEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_attachedEntityId);
                        m_attachedEntityId = -1;
                        m_savedLookPos = CVECTOR(m_values.pos[0], m_values.pos[1], m_values.pos[2]);
                        CAMERA_ENTITY *newTarget = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                        if (newTarget)
                        {
                            m_renderService->UpdateEntityTransform(m_id);
                            float lookFacingDot = newTarget->matrix[0] * m_matrix[8]
                                                  + newTarget->matrix[1] * m_matrix[9]
                                                  + newTarget->matrix[2] * m_matrix[10];
                            m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(lookFacingDot)) * newTarget->radius;
                            m_currentPos.x = (attachedEntity->matrix[4] * m_values.pos[1]
                                              + attachedEntity->matrix[0] * m_values.pos[0])
                                             + attachedEntity->matrix[8] * m_values.pos[2] + attachedEntity->matrix[12];
                            m_currentPos.y = (attachedEntity->matrix[5] * m_values.pos[1]
                                              + attachedEntity->matrix[1] * m_values.pos[0])
                                             + attachedEntity->matrix[9] * m_values.pos[2] + attachedEntity->matrix[13];
                            m_currentPos.z = (attachedEntity->matrix[6] * m_values.pos[1]
                                              + attachedEntity->matrix[2] * m_values.pos[0])
                                             + attachedEntity->matrix[10] * m_values.pos[2]
                                             + attachedEntity->matrix[14];
                            m_values.pos[0] = newTarget->matrix[12] - m_viewDistance * m_matrix[8];
                            m_values.pos[1] = newTarget->matrix[13] - m_viewDistance * m_matrix[9];
                            m_values.pos[2] = newTarget->matrix[14] - m_viewDistance * m_matrix[10];
                        }
                    }
                    else
                    {
                        CAMERA_ENTITY *lookEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_lookTargetId);
                        if (lookEntity)
                        {
                            if ((m_savedLookPos.y + m_savedLookPos.z) + m_savedLookPos.x == 0.0)
                            {
                                Vertex3DF *pVertices;
                                unsigned short *indexPtr;
                                m_renderService->GetTrack((dword)&pVertices, (dword)&indexPtr, lookEntity->meshHandle,
                                                          0);
                                CVECTOR sum = CVECTOR(0.0f, 0.0f, 0.0f);
                                for (int vertIdx = 0; vertIdx < 3; ++vertIdx)
                                {
                                    sum.x += pVertices[indexPtr[vertIdx]].pos.x;
                                    sum.y += pVertices[indexPtr[vertIdx]].pos.y;
                                    sum.z += pVertices[indexPtr[vertIdx]].pos.z;
                                }
                                m_values.pos[0] = sum.x * 0.33333334f;
                                m_values.pos[1] = sum.y * 0.33333334f;
                                m_values.pos[2] = sum.z * 0.33333334f;
                            }
                            else
                            {
                                m_values.pos[0] = m_savedLookPos.x;
                                m_values.pos[1] = m_savedLookPos.y;
                                m_values.pos[2] = m_savedLookPos.z;
                            }
                            m_currentPos = CVECTOR(m_values.pos[0], m_values.pos[1], m_values.pos[2]);
                            m_attachedEntityId = m_lookTargetId;
                            m_lookMode = 1;
                            (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 13, m_targetMarkerId, -1,
                                                                                  g_strLl_3, 1, 0);
                            m_values.yaw = m_values.yaw - lookEntity->unk_108;
                        }
                    }
                }

                switch (m_controls->Find(0, (int)wParam))
                {
                    case 0xA:
                        m_moveForward = 1;
                        return 0;
                    case 0xB:
                        m_moveBackward = 1;
                        return 0;
                    case 0x15:
                        m_controlFlags |= 1;
                        if (m_lookMode)
                        {
                            (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 0xE, m_targetMarkerId, -1,
                                                                                  g_strL, 1);
                        }
                        break;
                    case 0x25:
                        m_controlFlags |= 0x20;
                        return 0;
                    case 0x23:
                        m_controlFlags |= 2;
                        return 0;
                    case 0x24:
                        m_controlFlags |= 4;
                        return 0;
                    case 0x28:
                        m_yawFollowTarget = !m_yawFollowTarget;
                        if (m_yawFollowTarget)
                        {
                            CAMERA_ENTITY *yawEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                            if (yawEntity)
                                m_targetYawOffset = yawEntity->yaw - m_values.yaw;
                        }
                        return 0;
                    default:
                        return 0;
                }
                return 0;
        }
        return 0;
    }
    catch (char *error)
    {
        ((LOG *)g_log)->AppendTrace((void *)error);
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcessName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcessName);
        throw;
    }
}

dword Camera::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;
    try
    {
        CAMERA_FOLLOW_MESSAGE *msg = (CAMERA_FOLLOW_MESSAGE *)pData;
        MESSAGE_HEAD head = msg->head;
        switch (head.type)
        {
            case 0x17:
                m_api->SetupCursor(2, 0);
                return 1;

            case 0x0E:
                m_currentPos.x = msg->floats[0];
                m_currentPos.y = msg->floats[1];
                m_currentPos.z = msg->floats[2];
                m_values.pos[0] = m_currentPos.x;
                m_values.pos[1] = m_currentPos.y;
                m_values.pos[2] = m_currentPos.z;
                m_values.pitch = msg->floats[3];
                m_values.yaw = msg->floats[4];
                m_values.roll = msg->floats[5];
                return 1;

            case 0x14:
                m_mouseSensitivity = msg->floats[0];
                return 1;

            case 0x13:
            {
                if (!m_lookMode)
                    return 1;
                m_lookMode = 0;
                if (m_targetMarkerId > 0)
                {
                    (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 13, m_targetMarkerId, -1, g_strLl_5, 0,
                                                                          0);
                }
                m_attachedEntityId = -1;
                m_savedLookPos.x = m_values.pos[0];
                m_savedLookPos.y = m_values.pos[1];
                m_savedLookPos.z = m_values.pos[2];

                CAMERA_ENTITY *targetEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                if (targetEntity)
                {
                    float facingDot = targetEntity->matrix[0] * m_matrix[8] + targetEntity->matrix[1] * m_matrix[9]
                                      + targetEntity->matrix[2] * m_matrix[10];
                    m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(facingDot)) * targetEntity->radius;
                    m_renderService->UpdateEntityTransform(m_id);
                    m_values.pos[0] = targetEntity->matrix[12] - m_viewDistance * m_matrix[8];
                    m_values.pos[1] = targetEntity->matrix[13] - m_viewDistance * m_matrix[9];
                    m_values.pos[2] = targetEntity->matrix[14] - m_viewDistance * m_matrix[10];

                    int seaId = (int)m_api->FindEntityByName(g_strSea_2, 0);
                    SEA_API *seaApi = (SEA_API *)m_api->GetEntity((dword)seaId);
                    if (seaApi)
                    {
                        float waterLevel = seaApi->WaveHeight(m_values.pos[0], m_values.pos[2]) + 0.1f;
                        if (m_values.pos[1] < waterLevel)
                            m_values.pos[1] = waterLevel;
                    }
                }

                CAMERA_VIEW *view = (CAMERA_VIEW *)m_api->GetCamera(0);
                if (!view)
                    return 1;
                view->x = m_values.pos[0];
                view->y = m_values.pos[1];
                view->z = m_values.pos[2];

                if (targetEntity)
                {
                    float posY = m_values.pos[1];
                    float dx = targetEntity->matrix[12] - view->x;
                    float dy = posY - view->y;
                    float dz = targetEntity->matrix[14] - view->z;
                    float targetDistance = (float)sqrt(dx * dx + dy * dy + dz * dz);
                    float targetDirX = dx / targetDistance;
                    float targetDirY = dy / targetDistance;
                    float targetDirZ = dz / targetDistance;
                    if (targetDirX < 0.0f)
                        m_values.yaw = -(float)acos(targetDirZ);
                    else
                        m_values.yaw = (float)acos(targetDirZ);

                    float viewDx = targetEntity->matrix[12] - view->x;
                    float viewDy = targetEntity->matrix[13] - view->y;
                    float viewDz = targetEntity->matrix[14] - view->z;
                    float viewLength = (float)sqrt(viewDx * viewDx + viewDy * viewDy + viewDz * viewDz);
                    float viewDirX = viewDx / viewLength;
                    float viewDirY = viewDy / viewLength;
                    float viewDirZ = viewDz / viewLength;
                    m_values.pitch = (float)acos(viewDirZ * targetDirZ + viewDirY * targetDirY + viewDirX * targetDirX);
                }
                view->pitch = m_values.pitch;
                view->yaw = m_values.yaw;
                view->roll = m_values.roll;
                return 1;
            }

            case 0x7EA:
            {
                dword selector = msg->dwords[0];
                dword payloadId = msg->dwords[1];
                if (selector != 0)
                {
                    m_lookTargetId = (long)payloadId;
                    CAMERA_ENTITY *entity = (CAMERA_ENTITY *)m_api->GetEntity(payloadId);
                    if (!entity)
                        return 1;
                    Vertex3DF *vertices;
                    unsigned short *indices;
                    m_renderService->GetTrack((dword)&vertices, (dword)&indices, entity->meshHandle, 0);
                    float sumX = 0.0f;
                    float sumY = 0.0f;
                    float sumZ = 0.0f;
                    int vertexIndex;
                    for (vertexIndex = 0; vertexIndex < 3; ++vertexIndex)
                    {
                        Vertex3DF *vertex = &vertices[indices[vertexIndex]];
                        sumX += vertex->pos.x;
                        sumY += vertex->pos.y;
                        sumZ += vertex->pos.z;
                    }
                    m_values.pos[0] = sumX * 0.33333334f;
                    m_values.pos[1] = sumY * 0.33333334f;
                    m_values.pos[2] = sumZ * 0.33333334f;
                    m_savedLookPos.x = m_values.pos[0];
                    m_savedLookPos.y = m_values.pos[1];
                    m_savedLookPos.z = m_values.pos[2];
                    if (m_lookMode == 1)
                    {
                        m_attachedEntityId = m_lookTargetId;
                        m_currentPos.x = m_savedLookPos.x;
                        m_currentPos.y = m_savedLookPos.y;
                        m_currentPos.z = m_savedLookPos.z;
                    }
                }
                else
                {
                    m_targetId = (long)payloadId;
                    m_lastTargetId = (long)payloadId;
                    if (m_targetMarkerId < 0)
                    {
                        m_targetMarkerId = (long)m_api->CreateEntityDefault(g_strTarget_2, 0x1ff, 0);
                        if (m_targetId > 0 && m_targetMarkerId > 0)
                        {
                            CAMERA_ENTITY *markerEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetMarkerId);
                            CAMERA_ENTITY *sourceEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                            if (markerEntity && sourceEntity)
                            {
                                markerEntity->owner = sourceEntity->owner;
                                return 1;
                            }
                        }
                    }
                }
                return 1;
            }

            case 0x7ED:
                (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 13, m_targetMarkerId, -1, g_strLl_4,
                                                                      msg->dwords[0], 0);
                return 1;

            default:
                return 1;
        }
    }
    catch (char *error)
    {
        ((LOG *)g_log)->AppendTrace((void *)error);
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcessDataName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcessDataName);
        throw;
    }
}
