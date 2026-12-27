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

    m_controls = (KEY_TABLE *)(VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)dispatchObject))(dispatchObject, 0xBD4, 0,
                                                                                             0, g_eventData);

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

    m_gameInfo = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (!m_gameInfo)
        return 0;
    m_pitchOffset = 0.0f;
    m_coordinator = 0;
    return 1;
}

static inline float VectorLength(const CVECTOR &v)
{
    return (float)sqrt(~v);
}

static inline CVECTOR NormalizeVector(const CVECTOR &v)
{
    float len = CVECTOR::GetLength(v);
    return CVECTOR(v.x / len, v.y / len, v.z / len);
}

dword Camera::Execute(dword time)
{
    try
    {
        CVECTOR localPos;
        int targetCount;
        CAMERA_VIEW_DESC viewDesc;
        int foundId;
        CAMERA_ENTITY *followTarget;
        float elapsedTime = (float)time * 0.001f;
        if (m_targetMarkerId > 0 && m_viewScale != 1.2f)
        {
            (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 13, m_targetMarkerId, -1, g_strLl, 0, 0);
        }

        if ((m_lookMode != 0 || m_targetId == -1) && (m_controlFlags & 1) != 0)
        {
            m_viewScale = m_viewScale - elapsedTime * 1.5f;
            if (m_viewScale < 0.3f)
                m_viewScale = 0.3f;
        }
        else
        {
            m_viewScale = m_viewScale + elapsedTime * 1.5f;
            if (m_viewScale > 1.2f)
                m_viewScale = 1.2f;
        }

        if (m_lookMode)
            m_renderService->SetGamma(0.2f - (m_viewScale - 0.3f) * 0.2111111f);

        viewDesc.mode = 8;
        viewDesc.scale = m_viewScale;
        m_api->UpdateCamera(0, &viewDesc);

        m_soundService->SetSoundParams(CVECTOR(m_matrix[12], m_matrix[13], m_matrix[14]),
                                       CVECTOR(m_angles[0], m_angles[1], m_angles[2]));

        if (m_lookMode)
        {
            CVECTOR edgeStartVec;
            int next;
            float edgePlaneOffset;
            float sideEndPos;
            float perpPlaneDist;
            CVECTOR perpendicular;
            float targetRangeDist;
            float tSide;
            float hitRatio;
            float currentLen;
            CVECTOR edgeNorm;
            CVECTOR vertexEndVec;
            int edgeIndex;
            unsigned short *meshIndexPtr;
            Vertex3DF *meshVerticesPtr;
            int triangleCursor;
            CAMERA_MESH_INFO *meshRecord;
            float minHitT;
            int partIndexValue;
            CVECTOR bestPoint;
            long totalParts;
            float facing;
            Triangle3DF *hitTriangleData;
            CVECTOR lookAtPos;
            Vertex3DF *traceVerts;
            float camSpeed;
            dword targetId;
            CAMERA_ENTITY *lookEntity;
            CAMERA_ENTITY *oldEntity;
            float traceDistance;

            lookEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_lookTargetId);
            if (m_controlsEnabled && lookEntity)
            {
                oldEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_lastTargetId);
                if (oldEntity)
                {
                    facing = oldEntity->matrix[8] * m_matrix[8] + oldEntity->matrix[9] * m_matrix[9]
                             + oldEntity->matrix[10] * m_matrix[10];
                    m_values.roll = (facing - 1.0f) * oldEntity->roll;
                    m_values.pitch = (facing - 1.0f) * oldEntity->pitch + m_pitchOffset;
                }

                lookAtPos = m_currentPos;
                camSpeed = 0.15f;
                if (m_controlFlags & 0x20)
                    camSpeed = 0.5f;
                if (m_controlsEnabled && m_moveForward)
                {
                    lookAtPos.x += (float)sin(m_values.yaw) * camSpeed * elapsedTime;
                    lookAtPos.z += (float)cos(m_values.yaw) * camSpeed * elapsedTime;
                }
                if (m_controlsEnabled && m_moveBackward)
                {
                    lookAtPos.x -= (float)sin(m_values.yaw) * camSpeed * elapsedTime;
                    lookAtPos.z -= (float)cos(m_values.yaw) * camSpeed * elapsedTime;
                }
                if (m_controlFlags & 2)
                {
                    m_heightOffset = elapsedTime * 0.06f + m_heightOffset;
                    if (m_heightOffset > 0.06f)
                        m_heightOffset = 0.06f;
                }
                if (m_controlFlags & 4)
                {
                    m_heightOffset = m_heightOffset - elapsedTime * 0.06f;
                    if (m_heightOffset < 0.0f)
                        m_heightOffset = 0.0f;
                }

                traceDistance = trace(lookEntity->meshHandle, &traceVerts, &hitTriangleData, &lookAtPos);
                if (traceDistance <= 1.0f)
                {
                    lookAtPos.y = traceDistance + m_heightOffset;
                }
                else
                {
                    minHitT = 1.0f;
                    totalParts = m_renderService->GetFrameCount(lookEntity->meshHandle);
                    for (partIndexValue = 0; partIndexValue < totalParts; ++partIndexValue)
                    {
                        meshRecord = (CAMERA_MESH_INFO *)m_renderService->GetTrack(
                            (dword)&meshVerticesPtr, (dword)&meshIndexPtr, lookEntity->meshHandle,
                            (dword)partIndexValue);
                        for (triangleCursor = 0; triangleCursor < meshRecord->triangleCount; ++triangleCursor)
                        {
                            for (edgeIndex = 0; edgeIndex < 3; ++edgeIndex)
                            {
                                next = edgeIndex + 1;
                                if (next == 3)
                                    next = 0;
                                edgeStartVec =
                                    CVECTOR(meshVerticesPtr[meshIndexPtr[triangleCursor * 3 + edgeIndex]].pos.x, 0.0f,
                                            meshVerticesPtr[meshIndexPtr[triangleCursor * 3 + edgeIndex]].pos.z);
                                vertexEndVec =
                                    CVECTOR(meshVerticesPtr[meshIndexPtr[triangleCursor * 3 + next]].pos.x, 0.0f,
                                            meshVerticesPtr[meshIndexPtr[triangleCursor * 3 + next]].pos.z);
                                edgeNorm = NormalizeVector(CVECTOR(-((vertexEndVec - edgeStartVec).z), 0.0f,
                                                                   ((vertexEndVec - edgeStartVec).x)));
                                edgePlaneOffset = edgeNorm | edgeStartVec;
                                targetRangeDist = (edgeNorm | lookAtPos) - edgePlaneOffset;
                                currentLen = (edgeNorm | m_currentPos) - edgePlaneOffset;
                                hitRatio = targetRangeDist / (targetRangeDist - currentLen);
                                if (hitRatio >= 0.0 && hitRatio <= minHitT)
                                {
                                    perpendicular = NormalizeVector(
                                        CVECTOR(-((m_currentPos - lookAtPos).z), 0.0f, ((m_currentPos - lookAtPos).x)));
                                    perpPlaneDist = perpendicular | lookAtPos;
                                    targetRangeDist = (perpendicular | edgeStartVec) - perpPlaneDist;
                                    sideEndPos = (perpendicular | vertexEndVec) - perpPlaneDist;
                                    tSide = targetRangeDist / (targetRangeDist - sideEndPos);
                                    if (tSide >= 0.0 && tSide <= 1.0)
                                    {
                                        minHitT = hitRatio;
                                        if (currentLen > 0.0)
                                            edgeNorm = -edgeNorm;
                                        bestPoint =
                                            edgeNorm * 1.01f * (edgeNorm | (m_currentPos - lookAtPos) * hitRatio)
                                            + lookAtPos;
                                    }
                                }
                            }
                        }
                    }

                    lookAtPos = bestPoint;
                    traceDistance = trace(lookEntity->meshHandle, &traceVerts, &hitTriangleData, &lookAtPos);
                    if (traceDistance <= 1.0f)
                    {
                        lookAtPos.y = traceDistance + m_heightOffset;
                    }
                    else
                    {
                        lookAtPos = m_currentPos;
                    }
                }

                m_values.pos[0] = lookAtPos.x;
                m_values.pos[1] = lookAtPos.y;
                m_values.pos[2] = lookAtPos.z;
                m_renderService->UpdateEntityTransform(m_id);
                targetId = m_api->FindEntityByName(g_strTarget, 0);
                m_renderService->UpdateEntityTransform(targetId);
                m_currentPos = lookAtPos;
            }
            return 1;
        }
        else
        {
            targetCount = 0;
            foundId = (int)m_api->FindEntityByName(g_strIsland, 0);
            if (foundId != -1)
            {
                CAMERA_ENTITY *islandRef = (CAMERA_ENTITY *)m_api->GetEntity((dword)foundId);
                m_targetIds[targetCount++] = islandRef->entityId;
            }
            foundId = (int)m_api->FindEntityByName(g_strModel, 0);
            if (foundId != -1)
            {
                CAMERA_ENTITY *modelEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)foundId);
                m_targetIds[targetCount++] = modelEntity->entityId;
            }
            foundId = (int)m_api->FindEntityByName(g_strFort, 0);
            if (foundId != -1)
            {
                CAMERA_ENTITY *fortObject = (CAMERA_ENTITY *)m_api->GetEntity((dword)foundId);
                m_targetIds[targetCount++] = fortObject->entityId;
            }
            m_targetIds[targetCount++] = -1;
            m_targetIds[targetCount++] = m_lastTargetId;
            m_targetIds[targetCount++] = -1;

            if (m_lastTargetId == -1)
            {
                CAMERA_ENTITY *lastTargetEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                if (lastTargetEntity)
                {
                    m_values.pos[0] = lastTargetEntity->pos[0] - (float)sin(m_values.yaw) * m_viewDistance;
                    m_values.pos[1] = 0.5f;
                    m_values.pos[2] = lastTargetEntity->pos[2] - (float)cos(m_values.yaw) * m_viewDistance;
                    m_lastTargetId = m_targetId;
                }
            }

            if (m_snapToTarget == 1)
            {
                CAMERA_ENTITY *snapEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                if (snapEntity)
                {
                    m_currentPos = CVECTOR(snapEntity->pos[0], snapEntity->pos[1], snapEntity->pos[2]);
                    m_snapToTarget = 0;
                }
            }

            localPos = m_currentPos;

            followTarget = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
            if (followTarget)
            {
                if (m_yawFollowTarget)
                    m_values.yaw = followTarget->yaw - m_targetYawOffset;

                float facingValue = (followTarget->matrix[0] * m_matrix[8] + followTarget->matrix[1] * m_matrix[9])
                                    + followTarget->matrix[2] * m_matrix[10];
                m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(facingValue)) * followTarget->radius;
                m_renderService->UpdateEntityTransform(m_id);
                localPos.x = followTarget->matrix[12] - m_viewDistance * m_matrix[8];
                localPos.y = followTarget->matrix[13] - m_viewDistance * m_matrix[9];
                localPos.z = followTarget->matrix[14] - m_matrix[10] * m_viewDistance;

                if (m_api->GetCursorState(0) == 2)
                {
                    if (m_moveBackward)
                    {
                        m_distanceBias = elapsedTime + elapsedTime + m_distanceBias;
                        if (m_distanceBias > 1.0f / followTarget->radius)
                            m_distanceBias = 1.0f / followTarget->radius;
                    }
                    if (m_moveForward)
                    {
                        m_distanceBias = m_distanceBias - (elapsedTime + elapsedTime);
                        if (m_distanceBias < 0.0)
                            m_distanceBias = 0.0f;
                    }
                }

                SEA_API *seaApi = (SEA_API *)m_api->GetEntity((dword)m_api->FindEntityByName(g_strSea, 0));
                if (seaApi)
                {
                    float waveLevel = seaApi->WaveHeight(localPos.x, localPos.z);
                    if (localPos.y < waveLevel + 0.1f)
                        localPos.y = waveLevel + 0.1f;
                }
            }
            else
            {
                float speedAmount = 0.5f;
                if (m_controlFlags & 0x20)
                    speedAmount = 2.0f;
                if (m_moveForward)
                {
                    localPos.x += (float)sin(m_values.yaw) * speedAmount * elapsedTime;
                    localPos.z += (float)cos(m_values.yaw) * speedAmount * elapsedTime;
                }
                if (m_moveBackward)
                {
                    localPos.x -= (float)sin(m_values.yaw) * speedAmount * elapsedTime;
                    localPos.z -= (float)cos(m_values.yaw) * speedAmount * elapsedTime;
                }
                if (m_controlFlags & 8)
                {
                    localPos.x -= (float)cos(m_values.yaw) * speedAmount * elapsedTime;
                    localPos.z += (float)sin(m_values.yaw) * speedAmount * elapsedTime;
                }
                if (m_controlFlags & 0x10)
                {
                    localPos.x += (float)cos(m_values.yaw) * speedAmount * elapsedTime;
                    localPos.z -= (float)sin(m_values.yaw) * speedAmount * elapsedTime;
                }
                if (m_controlFlags & 4)
                    localPos.y -= speedAmount * elapsedTime;
                if (m_controlFlags & 2)
                    localPos.y += speedAmount * elapsedTime;
            }

            m_renderService->SetGamma(0.03f);

            if ((float)sqrt(~(m_currentPos - localPos)) < 6.0f)
            {
                CVECTOR queryExtents(0.03f, 0.03f, 0.03f);
                CVECTOR queryAngles(0.0f, 0.0f, 0.0f);
                int hitCount;
                CAMERA_MESH_ENTRY *hitArray = (CAMERA_MESH_ENTRY *)m_renderService->QueryCollision(
                    (dword)&m_currentPos, (dword)&queryAngles, (dword)&queryExtents, (dword)&hitCount, 0x1c,
                    (dword)m_targetIds);
                if (hitArray != 0)
                {
                    while (m_currentPos.z += 0.03f, hitArray != 0)
                    {
                        hitArray = (CAMERA_MESH_ENTRY *)m_renderService->QueryCollision(
                            (dword)&m_currentPos, (dword)&queryAngles, (dword)&queryExtents, (dword)&hitCount, 0x1c,
                            (dword)m_targetIds);
                    }
                }

                int step;
                for (step = 0; step < 0x14; ++step)
                {
                    if ((float)sqrt(~(m_currentPos - localPos)) > 0.03f)
                    {
                        CVECTOR candidateLocation = m_currentPos + NormalizeVector(localPos - m_currentPos) * 0.03f;
                        m_currentPos = Move(m_currentPos, candidateLocation);
                    }
                    else
                    {
                        localPos = Move(m_currentPos, localPos);
                        break;
                    }
                }

                if (VectorLength(m_currentPos - localPos) > 0.03f)
                {
                    localPos = m_currentPos;
                    if (followTarget)
                    {
                        CVECTOR targetPos;
                        CVECTOR yawDirection;
                        CVECTOR pitchDirVec;
                        double pitchDotValue;
                        targetPos = CVECTOR(followTarget->matrix[12], localPos.y, followTarget->matrix[14]);
                        yawDirection = !(targetPos - localPos);
                        if (yawDirection.x >= 0.0f)
                            m_values.yaw = (float)acos(yawDirection.z);
                        else
                            m_values.yaw = -(float)acos(yawDirection.z);

                        targetPos =
                            CVECTOR(followTarget->matrix[12], followTarget->matrix[13], followTarget->matrix[14]);
                        pitchDirVec = !(targetPos - localPos);
                        pitchDotValue = pitchDirVec | yawDirection;
                        if (pitchDotValue < -1.0)
                            pitchDotValue = -1.0;
                        if (pitchDotValue > 1.0)
                            pitchDotValue = 1.0;
                        m_values.pitch = (float)acos(pitchDotValue);
                    }
                }
            }

            m_values.pos[0] = localPos.x;
            m_values.pos[1] = localPos.y;
            m_values.pos[2] = localPos.z;
            m_currentPos = localPos;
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
                    if (m_gameInfo->languageMask & 1)
                        dx = -dx;
                    if (m_gameInfo->languageMask & 2)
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
    try
    {
        MESSAGE_HEAD head;
        CAMERA_ENTITY *pTarget;
        dword dataArg;
        CAMERA_FOLLOW_WORD *payloadPtr;
        CAMERA_VIEW *view;
        dword selector;
        CAMERA_ENTITY *sourceEntity;
        CAMERA_ENTITY *marker;
        CVECTOR accum;
        int i;
        CAMERA_ENTITY *entityObj;
        Vertex3DF *vertList;
        float faceDot;
        SEA_API *seaIface;
        unsigned short *idxArray;
        CVECTOR cameraDir;
        CVECTOR dir;
        float height;
        if (!pData)
            return 0;

        head = ((CAMERA_FOLLOW_MESSAGE *)pData)->head;
        payloadPtr = (CAMERA_FOLLOW_WORD *)pData;
        payloadPtr += 4;

        switch ((int)head.type)
        {
            case 0x17:
                m_api->SetupCursor(2, 0);
                break;

            case 0x0E:
                m_currentPos.x = payloadPtr[0].f;
                ++payloadPtr;
                m_currentPos.y = payloadPtr[0].f;
                ++payloadPtr;
                m_currentPos.z = payloadPtr[0].f;
                ++payloadPtr;
                m_values.pos[0] = m_currentPos.x;
                m_values.pos[1] = m_currentPos.y;
                m_values.pos[2] = m_currentPos.z;
                m_values.pitch = payloadPtr[0].f;
                ++payloadPtr;
                m_values.yaw = payloadPtr[0].f;
                ++payloadPtr;
                m_values.roll = payloadPtr[0].f;
                ++payloadPtr;
                break;

            case 0x14:
                m_mouseSensitivity = payloadPtr[0].f;
                break;

            case 0x7EA:
            {
                selector = payloadPtr[0].d;
                ++payloadPtr;
                if (selector == 0)
                {
                    m_targetId = (long)payloadPtr[0].d;
                    m_lastTargetId = (long)payloadPtr[0].d;
                    if (m_targetMarkerId < 0)
                    {
                        m_targetMarkerId = (long)m_api->CreateEntityDefault(g_strTarget_2, 0x1ff, 0);
                        if (m_targetId > 0 && m_targetMarkerId > 0)
                        {
                            marker = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetMarkerId);
                            sourceEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                            if (marker && sourceEntity)
                            {
                                marker->owner = sourceEntity->owner;
                                break;
                            }
                        }
                    }
                }
                else
                {
                    m_lookTargetId = (long)payloadPtr[0].d;
                    entityObj = (CAMERA_ENTITY *)m_api->GetEntity(payloadPtr[0].d);
                    if (!entityObj)
                        break;
                    m_renderService->GetTrack((dword)&vertList, (dword)&idxArray, entityObj->meshHandle, 0);
                    accum = CVECTOR(0.0f, 0.0f, 0.0f);
                    for (i = 0; i < 3; ++i)
                    {
                        accum.x += vertList[idxArray[i]].pos.x;
                        accum.y += vertList[idxArray[i]].pos.y;
                        accum.z += vertList[idxArray[i]].pos.z;
                    }
                    m_values.pos[0] = accum.x * 0.33333334f;
                    m_values.pos[1] = accum.y * 0.33333334f;
                    m_values.pos[2] = accum.z * 0.33333334f;
                    m_savedLookPos = accum * 0.33333334f;
                    if (m_lookMode == 1)
                    {
                        m_attachedEntityId = m_lookTargetId;
                        m_currentPos = m_savedLookPos;
                    }
                }
                break;
            }

            case 0x13:
            {
                if (!m_lookMode)
                    break;
                m_lookMode = 0;
                if (m_targetMarkerId > 0)
                {
                    (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 13, m_targetMarkerId, -1, g_strLl_5, 0,
                                                                          0);
                }
                m_attachedEntityId = -1;
                m_savedLookPos = CVECTOR(m_values.pos[0], m_values.pos[1], m_values.pos[2]);

                pTarget = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                if (pTarget)
                {
                    faceDot = pTarget->matrix[0] * m_matrix[8]
                              + (pTarget->matrix[1] * m_matrix[9] + (pTarget->matrix[2] * m_matrix[10]));
                    m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(faceDot)) * pTarget->radius;
                    m_renderService->UpdateEntityTransform(m_id);
                    m_values.pos[0] = pTarget->matrix[12] - m_viewDistance * m_matrix[8];
                    m_values.pos[1] = pTarget->matrix[13] - m_matrix[9] * m_viewDistance;
                    m_values.pos[2] = pTarget->matrix[14] - m_viewDistance * (m_matrix[10]);

                    seaIface = (SEA_API *)m_api->GetEntity((dword)m_api->FindEntityByName(g_strSea_2, 0));
                    if (seaIface)
                    {
                        height = seaIface->WaveHeight(m_values.pos[0], m_values.pos[2]);
                        if (m_values.pos[1] < height + 0.1f)
                            m_values.pos[1] = height + 0.1f;
                    }
                }

                view = (CAMERA_VIEW *)m_api->GetCamera(0);
                if (!view)
                    break;
                view->pos.x = m_values.pos[0];
                view->pos.y = m_values.pos[1];
                view->pos.z = m_values.pos[2];

                if (pTarget)
                {
                    dir = !(CVECTOR(pTarget->matrix[12], view->pos.y, pTarget->matrix[14]) - view->pos);
                    if (dir.x >= 0.0f)
                        m_values.yaw = (float)acos(dir.z);
                    else
                        m_values.yaw = -(float)acos(dir.z);

                    cameraDir = !(CVECTOR(pTarget->matrix[12], pTarget->matrix[13], pTarget->matrix[14]) - view->pos);
                    m_values.pitch = (float)acos(dir | cameraDir);
                }
                view->pitch = m_values.pitch;
                view->yaw = m_values.yaw;
                view->roll = m_values.roll;
                break;
            }

            case 0x7ED:
            {
                dataArg = payloadPtr[0].d;
                (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 13, m_targetMarkerId, -1, g_strLl_4,
                                                                      dataArg, 0);
                break;
            }

            default:
                break;
        }
        return 1;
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
