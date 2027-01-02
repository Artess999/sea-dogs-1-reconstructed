#include <windows.h>
#include "engine_views.h"
#include "sea_entity.h"
#include "log.h"
#include <math.h>
#include "CAMERA_FOLLOW.h"

inline CVECTOR operator-(const CVECTOR &lhs, const GAME_VECTOR &rhs)
{
    return CVECTOR(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}

static const char g_funcExecuteName[] = "Camera::Execute(DWORD time)";
static const char g_funcProcessName[] = "Camera::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)";
static const char g_funcProcessDataName[] = "Camera::ProcessMessage(BYTE* pData)";
const char g_funcMoveName[] = "Camera::Move(CVECTOR prev_pos, CVECTOR pos)";
const char g_funcTraceName[] = "Camera::trace(long geoid, Vertex3DF** _vrt, Triangle3DF** _trg, CVECTOR *pos)";
LOG *g_log = 0;
static char g_eventData[CAMERA_FOLLOW_EVENT_DATA_CAPACITY];

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new Camera;
}

Camera::Camera()
{
    m_api = 0;
    m_renderService = 0;
    m_soundService = 0;
    m_coordinator = 0;
    m_controls = 0;
}

BOOL Camera::Init(void *apiPtr)
{
    VAPI *api = (VAPI *)apiPtr;
    if (!api)
    {
        return 0;
    }
    g_log = (LOG *)api->GetLog();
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

    m_controls = (KEY_TABLE *)(VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)dispatchObject))(
        dispatchObject, MSG_CORE_GET_CONTROLS, 0, 0, g_eventData);
    if (!m_controls)
    {
        return 0;
    }

    m_currentPos = CVECTOR(0.0f);
    m_savedLookPos = CVECTOR(0.0f);

    m_flags = 0x15;
    m_categoryFlags = 1;
    m_viewDistance = 2.0f;
    m_mouseSensitivity = 0.002f;
    m_lookTargetId = -1;
    m_lastTargetId = -1;
    m_targetId = -1;
    m_controlsEnabled = 1;
    m_lookMode = 0;
    m_yawFollowTarget = 0;
    m_pos.x = 0.0f;
    m_pos.y = 0.2f;
    m_pos.z = 0.0f;
    m_distanceBias = 1.0f;
    m_heightOffset = 0.03f;

    m_api->SetupCursor(2, 0);
    m_api->SetWatcher(1, m_id, 2);

    ENGINE_CAMERA_RECORD desc;
    desc.m_flags = 4;
    desc.m_entityA = m_id;
    desc.m_entityB = -1;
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

static inline float VectorLength(const CVECTOR &sourceVec)
{
    return (float)sqrt(~sourceVec);
}

static inline CVECTOR NormalizeVector(const CVECTOR &sourceVec)
{
    float length = CVECTOR::GetLength(sourceVec);
    return CVECTOR(sourceVec.x / length, sourceVec.y / length, sourceVec.z / length);
}

long Camera::Execute(dword time)
{
    try
    {
        CVECTOR localPos;
        int targetCount;
        ENGINE_CAMERA_RECORD viewDesc;
        int foundId;
        GAME_ENTITY *followTarget;
        float elapsedTime = (float)time * 0.001f;
        if (m_targetMarkerId > 0 && m_viewScale != 1.2f)
        {
            (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, MSG_ENGINE_SET_PARAMETER, m_targetMarkerId, -1,
                                                                  "ll", 0, 0);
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

        viewDesc.m_flags = 8;
        viewDesc.m_fov = m_viewScale;
        m_api->UpdateCamera(0, &viewDesc);

        m_soundService->SetSoundParams(CVECTOR(m_matrix.m[12], m_matrix.m[13], m_matrix.m[14]),
                                       CVECTOR(m_angles.x, m_angles.y, m_angles.z));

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
            GeometryGroup *meshRecord;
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
            GAME_ENTITY *lookEntity;
            GAME_ENTITY *oldEntity;
            float traceDistance;

            lookEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_lookTargetId);
            if (m_controlsEnabled && lookEntity)
            {
                oldEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_lastTargetId);
                if (oldEntity)
                {
                    facing = oldEntity->m_matrix.m20 * m_matrix.m[8] + oldEntity->m_matrix.m21 * m_matrix.m[9]
                             + oldEntity->m_matrix.m22 * m_matrix.m[10];
                    m_dir.z = (facing - 1.0f) * oldEntity->m_dir.z;
                    m_dir.x = (facing - 1.0f) * oldEntity->m_dir.x + m_pitchOffset;
                }

                lookAtPos = m_currentPos;
                camSpeed = 0.15f;
                if (m_controlFlags & 0x20)
                    camSpeed = 0.5f;
                if (m_controlsEnabled && m_moveForward)
                {
                    lookAtPos.x += (float)sin(m_dir.y) * camSpeed * elapsedTime;
                    lookAtPos.z += (float)cos(m_dir.y) * camSpeed * elapsedTime;
                }
                if (m_controlsEnabled && m_moveBackward)
                {
                    lookAtPos.x -= (float)sin(m_dir.y) * camSpeed * elapsedTime;
                    lookAtPos.z -= (float)cos(m_dir.y) * camSpeed * elapsedTime;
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

                traceDistance = trace(lookEntity->m_handle, &traceVerts, &hitTriangleData, &lookAtPos);
                if (traceDistance <= 1.0f)
                {
                    lookAtPos.y = traceDistance + m_heightOffset;
                }
                else
                {
                    minHitT = 1.0f;
                    bestPoint = lookAtPos;
                    totalParts = m_renderService->GetFrameCount(lookEntity->m_handle);
                    for (partIndexValue = 0; partIndexValue < totalParts; ++partIndexValue)
                    {
                        meshRecord = (GeometryGroup *)m_renderService->GetTrack(
                            (dword)&meshVerticesPtr, (dword)&meshIndexPtr, lookEntity->m_handle, (dword)partIndexValue);
                        if (!meshRecord || !meshVerticesPtr || !meshIndexPtr)
                        {
                            continue;
                        }
                        for (triangleCursor = 0; triangleCursor < meshRecord->m_triangleCount; ++triangleCursor)
                        {
                            for (edgeIndex = 0; edgeIndex < 3; ++edgeIndex)
                            {
                                next = edgeIndex + 1;
                                if (next == 3)
                                    next = 0;
                                edgeStartVec =
                                    CVECTOR(meshVerticesPtr[meshIndexPtr[triangleCursor * 3 + edgeIndex]].x, 0.0f,
                                            meshVerticesPtr[meshIndexPtr[triangleCursor * 3 + edgeIndex]].z);
                                vertexEndVec = CVECTOR(meshVerticesPtr[meshIndexPtr[triangleCursor * 3 + next]].x, 0.0f,
                                                       meshVerticesPtr[meshIndexPtr[triangleCursor * 3 + next]].z);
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
                    traceDistance = trace(lookEntity->m_handle, &traceVerts, &hitTriangleData, &lookAtPos);
                    if (traceDistance <= 1.0f)
                    {
                        lookAtPos.y = traceDistance + m_heightOffset;
                    }
                    else
                    {
                        lookAtPos = m_currentPos;
                    }
                }

                m_pos.x = lookAtPos.x;
                m_pos.y = lookAtPos.y;
                m_pos.z = lookAtPos.z;
                m_renderService->UpdateEntityTransform(m_id);
                targetId = m_api->FindEntityByName("target", 0);
                m_renderService->UpdateEntityTransform(targetId);
                m_currentPos = lookAtPos;
            }
            return 1;
        }
        else
        {
            targetCount = 0;
            foundId = (int)m_api->FindEntityByName("island", 0);
            if (foundId != -1)
            {
                GAME_ENTITY *islandRef = (GAME_ENTITY *)m_api->GetEntity((dword)foundId);
                m_targetIds[targetCount++] = islandRef->m_serviceId;
            }
            foundId = (int)m_api->FindEntityByName("model", 0);
            if (foundId != -1)
            {
                GAME_ENTITY *modelEntity = (GAME_ENTITY *)m_api->GetEntity((dword)foundId);
                m_targetIds[targetCount++] = modelEntity->m_serviceId;
            }
            foundId = (int)m_api->FindEntityByName("fort", 0);
            if (foundId != -1)
            {
                GAME_ENTITY *fortObject = (GAME_ENTITY *)m_api->GetEntity((dword)foundId);
                m_targetIds[targetCount++] = fortObject->m_serviceId;
            }
            m_targetIds[targetCount++] = -1;
            m_targetIds[targetCount++] = m_lastTargetId;
            m_targetIds[targetCount++] = -1;

            if (m_lastTargetId == -1)
            {
                GAME_ENTITY *lastTargetEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_targetId);
                if (lastTargetEntity)
                {
                    m_pos.x = lastTargetEntity->m_pos.x - (float)sin(m_dir.y) * m_viewDistance;
                    m_pos.y = 0.5f;
                    m_pos.z = lastTargetEntity->m_pos.z - (float)cos(m_dir.y) * m_viewDistance;
                    m_lastTargetId = m_targetId;
                }
            }

            if (m_snapToTarget == 1)
            {
                GAME_ENTITY *snapEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_targetId);
                if (snapEntity)
                {
                    m_currentPos = CVECTOR(snapEntity->m_pos.x, snapEntity->m_pos.y, snapEntity->m_pos.z);
                    m_snapToTarget = 0;
                }
            }

            localPos = m_currentPos;

            followTarget = (GAME_ENTITY *)m_api->GetEntity((dword)m_targetId);
            if (followTarget)
            {
                if (m_yawFollowTarget)
                    m_dir.y = followTarget->m_dir.y - m_targetYawOffset;

                float facingValue =
                    (followTarget->m_matrix.m00 * m_matrix.m[8] + followTarget->m_matrix.m01 * m_matrix.m[9])
                    + followTarget->m_matrix.m02 * m_matrix.m[10];
                m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(facingValue)) * followTarget->m_radius;
                m_renderService->UpdateEntityTransform(m_id);
                localPos.x = followTarget->m_matrix.m30 - m_viewDistance * m_matrix.m[8];
                localPos.y = followTarget->m_matrix.m31 - m_viewDistance * m_matrix.m[9];
                localPos.z = followTarget->m_matrix.m32 - m_matrix.m[10] * m_viewDistance;

                if (m_api->GetCursorState(0) == 2)
                {
                    if (m_moveBackward)
                    {
                        m_distanceBias = elapsedTime + elapsedTime + m_distanceBias;
                        if (m_distanceBias > 1.0f / followTarget->m_radius)
                            m_distanceBias = 1.0f / followTarget->m_radius;
                    }
                    if (m_moveForward)
                    {
                        m_distanceBias = m_distanceBias - (elapsedTime + elapsedTime);
                        if (m_distanceBias < 0.0)
                            m_distanceBias = 0.0f;
                    }
                }

                SEA *seaApi = (SEA *)m_api->GetEntity((dword)m_api->FindEntityByName("sea", 0));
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
                    localPos.x += (float)sin(m_dir.y) * speedAmount * elapsedTime;
                    localPos.z += (float)cos(m_dir.y) * speedAmount * elapsedTime;
                }
                if (m_moveBackward)
                {
                    localPos.x -= (float)sin(m_dir.y) * speedAmount * elapsedTime;
                    localPos.z -= (float)cos(m_dir.y) * speedAmount * elapsedTime;
                }
                if (m_controlFlags & 8)
                {
                    localPos.x -= (float)cos(m_dir.y) * speedAmount * elapsedTime;
                    localPos.z += (float)sin(m_dir.y) * speedAmount * elapsedTime;
                }
                if (m_controlFlags & 0x10)
                {
                    localPos.x += (float)cos(m_dir.y) * speedAmount * elapsedTime;
                    localPos.z -= (float)sin(m_dir.y) * speedAmount * elapsedTime;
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
                        targetPos = CVECTOR(followTarget->m_matrix.m30, localPos.y, followTarget->m_matrix.m32);
                        yawDirection = !(targetPos - localPos);
                        if (yawDirection.x >= 0.0f)
                            m_dir.y = (float)acos(yawDirection.z);
                        else
                            m_dir.y = -(float)acos(yawDirection.z);

                        targetPos =
                            CVECTOR(followTarget->m_matrix.m30, followTarget->m_matrix.m31, followTarget->m_matrix.m32);
                        pitchDirVec = !(targetPos - localPos);
                        pitchDotValue = pitchDirVec | yawDirection;
                        if (pitchDotValue < -1.0)
                            pitchDotValue = -1.0;
                        if (pitchDotValue > 1.0)
                            pitchDotValue = 1.0;
                        m_dir.x = (float)acos(pitchDotValue);
                    }
                }
            }

            m_pos.x = localPos.x;
            m_pos.y = localPos.y;
            m_pos.z = localPos.z;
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

long Camera::ProcessMessage(dword Msg, dword wParam, dword lParam)
{
    try
    {
        long cursorPos[2];
        if (!m_coordinator)
        {
            m_coordinator = (COORDINATOR *)m_api->GetEntity(m_api->FindEntityByName("coordinator", 0));
        }

        if (GetAsyncKeyState(VK_CONTROL) != 0 && Msg == WM_KEYDOWN && wParam == 'L' && m_coordinator != 0
            && (m_coordinator->GetInt(13) & 0x10) != 0)
        {
            dword entityId = m_api->FindEntityByName("ship", 0);
            while (true)
            {
                GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity(entityId);
                PLAYER *owner = entity ? entity->m_owner : 0;
                if (entity && owner && owner->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
                {
                    entity->m_pos.x = m_pos.x;
                    entity->m_pos.z = m_pos.z;
                    entity->m_dir.y = m_dir.y;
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
                    GAME_ENTITY *lockEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_lastTargetId);
                    if (lockEntity)
                    {
                        float facingDot = lockEntity->m_matrix.m00 * m_matrix.m[8]
                                          + lockEntity->m_matrix.m01 * m_matrix.m[9]
                                          + lockEntity->m_matrix.m02 * m_matrix.m[10];
                        m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(facingDot)) * lockEntity->m_radius;
                        m_renderService->UpdateEntityTransform(m_id);
                        m_pos.x = lockEntity->m_matrix.m30 - m_viewDistance * m_matrix.m[8];
                        m_pos.y = lockEntity->m_matrix.m31 - m_viewDistance * m_matrix.m[9];
                        m_pos.z = lockEntity->m_matrix.m32 - m_matrix.m[10] * m_viewDistance;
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
                dword ballisticId = m_api->CreateEntityDefault("ballistic", 0x21, 0);
                (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(
                    m_api, MSG_ENGINE_SET_DATA, ballisticId, m_id, "l_fff_ff_ff", m_linkId, m_matrix.m[12],
                    m_matrix.m[13], m_matrix.m[14], -m_angles.x, m_angles.y, 8.0, 50.0);
            }
        }

        switch (Msg)
        {
            case WM_MOUSEMOVE:
                if (m_controlsEnabled)
                {
                    GAME_ENTITY *targetEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_targetId);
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
                        m_dir.y = dx + m_dir.y;
                        m_pitchOffset = m_pitchOffset + dy;
                        if (m_pitchOffset > 0.67f)
                            m_pitchOffset = 0.67f;
                        if (m_pitchOffset < -1.6f)
                            m_pitchOffset = -1.6f;
                    }
                    else if (!targetEntity)
                    {
                        m_dir.y = dx + m_dir.y;
                        m_dir.x = dy + m_dir.x;
                    }
                    else
                    {
                        if (m_yawFollowTarget)
                            m_targetYawOffset = m_targetYawOffset - dx;
                        else
                            m_dir.y = dx + m_dir.y;
                        m_dir.x = dy * 0.5f + m_dir.x;
                        if (m_dir.x > 0.32f)
                            m_dir.x = 0.32f;
                        if (m_dir.x < -0.4f)
                            m_dir.x = -0.4f;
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
                        (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, MSG_ENGINE_SET_DATA,
                                                                              m_targetMarkerId, -1, "l", 0);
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
                        m_dir.y = m_angles.y;
                        m_dir.z = 0.0f;
                        m_lookMode = 0;
                        if (m_targetMarkerId > 0)
                        {
                            (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, MSG_ENGINE_SET_PARAMETER,
                                                                                  m_targetMarkerId, -1, "ll", 0, 0);
                        }
                        GAME_ENTITY *attachedEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_refId);
                        m_refId = -1;
                        m_savedLookPos = CVECTOR(m_pos.x, m_pos.y, m_pos.z);
                        GAME_ENTITY *newTarget = (GAME_ENTITY *)m_api->GetEntity((dword)m_targetId);
                        if (newTarget)
                        {
                            m_renderService->UpdateEntityTransform(m_id);
                            float lookFacingDot = newTarget->m_matrix.m00 * m_matrix.m[8]
                                                  + newTarget->m_matrix.m01 * m_matrix.m[9]
                                                  + newTarget->m_matrix.m02 * m_matrix.m[10];
                            m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(lookFacingDot)) * newTarget->m_radius;
                            if (attachedEntity)
                            {
                                m_currentPos.x =
                                    (attachedEntity->m_matrix.m10 * m_pos.y + attachedEntity->m_matrix.m00 * m_pos.x)
                                    + attachedEntity->m_matrix.m20 * m_pos.z + attachedEntity->m_matrix.m30;
                                m_currentPos.y =
                                    (attachedEntity->m_matrix.m11 * m_pos.y + attachedEntity->m_matrix.m01 * m_pos.x)
                                    + attachedEntity->m_matrix.m21 * m_pos.z + attachedEntity->m_matrix.m31;
                                m_currentPos.z =
                                    (attachedEntity->m_matrix.m12 * m_pos.y + attachedEntity->m_matrix.m02 * m_pos.x)
                                    + attachedEntity->m_matrix.m22 * m_pos.z + attachedEntity->m_matrix.m32;
                            }
                            m_pos.x = newTarget->m_matrix.m30 - m_viewDistance * m_matrix.m[8];
                            m_pos.y = newTarget->m_matrix.m31 - m_viewDistance * m_matrix.m[9];
                            m_pos.z = newTarget->m_matrix.m32 - m_viewDistance * m_matrix.m[10];
                        }
                    }
                    else
                    {
                        GAME_ENTITY *lookEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_lookTargetId);
                        if (lookEntity)
                        {
                            if ((m_savedLookPos.y + m_savedLookPos.z) + m_savedLookPos.x == 0.0)
                            {
                                Vertex3DF *pVertices = 0;
                                unsigned short *indexPtr = 0;
                                m_renderService->GetTrack((dword)&pVertices, (dword)&indexPtr, lookEntity->m_handle, 0);
                                if (pVertices && indexPtr)
                                {
                                    CVECTOR sum = CVECTOR(0.0f, 0.0f, 0.0f);
                                    for (int vertIdx = 0; vertIdx < 3; ++vertIdx)
                                    {
                                        sum.x += pVertices[indexPtr[vertIdx]].x;
                                        sum.y += pVertices[indexPtr[vertIdx]].y;
                                        sum.z += pVertices[indexPtr[vertIdx]].z;
                                    }
                                    m_pos.x = sum.x * 0.33333334f;
                                    m_pos.y = sum.y * 0.33333334f;
                                    m_pos.z = sum.z * 0.33333334f;
                                }
                            }
                            else
                            {
                                m_pos.x = m_savedLookPos.x;
                                m_pos.y = m_savedLookPos.y;
                                m_pos.z = m_savedLookPos.z;
                            }
                            m_currentPos = CVECTOR(m_pos.x, m_pos.y, m_pos.z);
                            m_refId = m_lookTargetId;
                            m_lookMode = 1;
                            (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, MSG_ENGINE_SET_PARAMETER,
                                                                                  m_targetMarkerId, -1, "ll", 1, 0);
                            m_dir.y = m_dir.y - lookEntity->m_angles.y;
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
                            (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, MSG_ENGINE_SET_DATA,
                                                                                  m_targetMarkerId, -1, "l", 1);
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
                            GAME_ENTITY *yawEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_targetId);
                            if (yawEntity)
                                m_targetYawOffset = yawEntity->m_dir.y - m_dir.y;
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

long Camera::ProcessMessage(LPBYTE pData)
{
    try
    {
        MESSAGE_HEAD head;
        GAME_ENTITY *pTarget;
        dword dataArg;
        CAMERA_FOLLOW_WORD *payloadPtr;
        ENGINE_CAMERA_RECORD *view;
        dword selector;
        GAME_ENTITY *sourceEntity;
        GAME_ENTITY *marker;
        CVECTOR accum;
        int i;
        GAME_ENTITY *entityObj;
        Vertex3DF *vertList;
        float faceDot;
        SEA *seaIface;
        unsigned short *idxArray;
        CVECTOR cameraDir;
        CVECTOR dir;
        float height;
        if (!pData)
            return 0;

        head = ((CAMERA_FOLLOW_MESSAGE *)pData)->head;
        payloadPtr = (CAMERA_FOLLOW_WORD *)pData;
        payloadPtr += CAMERA_FOLLOW_MESSAGE_HEAD_WORD_COUNT;

        switch ((int)head.type)
        {
            case MSG_ENGINE_DEACTIVATE_INTERFACE:
                m_api->SetupCursor(2, 0);
                break;

            case MSG_ENGINE_SET_DATA:
                m_currentPos.x = payloadPtr[0].floatValue;
                ++payloadPtr;
                m_currentPos.y = payloadPtr[0].floatValue;
                ++payloadPtr;
                m_currentPos.z = payloadPtr[0].floatValue;
                ++payloadPtr;
                m_pos.x = m_currentPos.x;
                m_pos.y = m_currentPos.y;
                m_pos.z = m_currentPos.z;
                m_dir.x = payloadPtr[0].floatValue;
                ++payloadPtr;
                m_dir.y = payloadPtr[0].floatValue;
                ++payloadPtr;
                m_dir.z = payloadPtr[0].floatValue;
                ++payloadPtr;
                break;

            case MSG_CAMERA_SET_SENSITIVITY:
                m_mouseSensitivity = payloadPtr[0].floatValue;
                break;

            case MSG_CAMERA_FOLLOW_SET_TARGET:
            {
                selector = payloadPtr[0].dwordValue;
                ++payloadPtr;
                if (selector == 0)
                {
                    m_targetId = (long)payloadPtr[0].dwordValue;
                    m_lastTargetId = (long)payloadPtr[0].dwordValue;
                    if (m_targetMarkerId < 0)
                    {
                        m_targetMarkerId = (long)m_api->CreateEntityDefault("target", 0x1ff, 0);
                        if (m_targetId > 0 && m_targetMarkerId > 0)
                        {
                            marker = (GAME_ENTITY *)m_api->GetEntity((dword)m_targetMarkerId);
                            sourceEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_targetId);
                            if (marker && sourceEntity)
                            {
                                marker->m_owner = sourceEntity->m_owner;
                                break;
                            }
                        }
                    }
                }
                else
                {
                    m_lookTargetId = (long)payloadPtr[0].dwordValue;
                    entityObj = (GAME_ENTITY *)m_api->GetEntity(payloadPtr[0].dwordValue);
                    if (!entityObj)
                        break;
                    vertList = 0;
                    idxArray = 0;
                    m_renderService->GetTrack((dword)&vertList, (dword)&idxArray, entityObj->m_handle, 0);
                    if (!vertList || !idxArray)
                    {
                        break;
                    }
                    accum = CVECTOR(0.0f, 0.0f, 0.0f);
                    for (i = 0; i < 3; ++i)
                    {
                        accum.x += vertList[idxArray[i]].x;
                        accum.y += vertList[idxArray[i]].y;
                        accum.z += vertList[idxArray[i]].z;
                    }
                    m_pos.x = accum.x * 0.33333334f;
                    m_pos.y = accum.y * 0.33333334f;
                    m_pos.z = accum.z * 0.33333334f;
                    m_savedLookPos = accum * 0.33333334f;
                    if (m_lookMode == 1)
                    {
                        m_refId = m_lookTargetId;
                        m_currentPos = m_savedLookPos;
                    }
                }
                break;
            }

            case MSG_CAMERA_FOLLOW_RELEASE_LOOK:
            {
                if (!m_lookMode)
                    break;
                m_lookMode = 0;
                if (m_targetMarkerId > 0)
                {
                    (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, MSG_ENGINE_SET_PARAMETER,
                                                                          m_targetMarkerId, -1, "ll", 0, 0);
                }
                m_refId = -1;
                m_savedLookPos = CVECTOR(m_pos.x, m_pos.y, m_pos.z);

                pTarget = (GAME_ENTITY *)m_api->GetEntity((dword)m_targetId);
                if (pTarget)
                {
                    faceDot = pTarget->m_matrix.m00 * m_matrix.m[8]
                              + (pTarget->m_matrix.m01 * m_matrix.m[9] + (pTarget->m_matrix.m02 * m_matrix.m[10]));
                    m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(faceDot)) * pTarget->m_radius;
                    m_renderService->UpdateEntityTransform(m_id);
                    m_pos.x = pTarget->m_matrix.m30 - m_viewDistance * m_matrix.m[8];
                    m_pos.y = pTarget->m_matrix.m31 - m_matrix.m[9] * m_viewDistance;
                    m_pos.z = pTarget->m_matrix.m32 - m_viewDistance * (m_matrix.m[10]);

                    seaIface = (SEA *)m_api->GetEntity((dword)m_api->FindEntityByName("sea", 0));
                    if (seaIface)
                    {
                        height = seaIface->WaveHeight(m_pos.x, m_pos.z);
                        if (m_pos.y < height + 0.1f)
                            m_pos.y = height + 0.1f;
                    }
                }

                view = (ENGINE_CAMERA_RECORD *)m_api->GetCamera(0);
                if (!view)
                    break;
                view->m_vecA.x = m_pos.x;
                view->m_vecA.y = m_pos.y;
                view->m_vecA.z = m_pos.z;

                if (pTarget)
                {
                    dir = !(CVECTOR(pTarget->m_matrix.m30, view->m_vecA.y, pTarget->m_matrix.m32) - view->m_vecA);
                    if (dir.x >= 0.0f)
                        m_dir.y = (float)acos(dir.z);
                    else
                        m_dir.y = -(float)acos(dir.z);

                    cameraDir =
                        !(CVECTOR(pTarget->m_matrix.m30, pTarget->m_matrix.m31, pTarget->m_matrix.m32) - view->m_vecA);
                    m_dir.x = (float)acos(dir | cameraDir);
                }
                view->m_vecB.x = m_dir.x;
                view->m_vecB.y = m_dir.y;
                view->m_vecB.z = m_dir.z;
                break;
            }

            case MSG_CAMERA_SET_AIM_STATE:
            {
                dataArg = payloadPtr[0].dwordValue;
                (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, MSG_ENGINE_SET_PARAMETER, m_targetMarkerId,
                                                                      -1, "ll", dataArg, 0);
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
