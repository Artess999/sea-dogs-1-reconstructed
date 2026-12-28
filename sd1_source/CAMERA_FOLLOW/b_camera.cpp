#include <windows.h>
#include "engine_views.h"
#include "sea_entity.h"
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

LOG *g_log = 0;
static char g_eventData[4];

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new Camera;
}

BOOL Camera::Init(void *apiPtr)
{
    VAPI *api = (VAPI *)apiPtr;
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

    m_controls = (KEY_TABLE *)(VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)dispatchObject))(dispatchObject, 0xBD4, 0,
                                                                                             0, g_eventData);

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

static inline float VectorLength(const CVECTOR &v)
{
    return (float)sqrt(~v);
}

static inline CVECTOR NormalizeVector(const CVECTOR &v)
{
    float len = CVECTOR::GetLength(v);
    return CVECTOR(v.x / len, v.y / len, v.z / len);
}

long Camera::Execute(dword time)
{
    try
    {
        CVECTOR localPos;
        int targetCount;
        ENGINE_CAMERA_RECORD viewDesc;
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
                    facing = oldEntity->matrix.m20 * m_matrix.m[8] + oldEntity->matrix.m21 * m_matrix.m[9]
                             + oldEntity->matrix.m22 * m_matrix.m[10];
                    m_dir.z = (facing - 1.0f) * oldEntity->angles.z;
                    m_dir.x = (facing - 1.0f) * oldEntity->angles.x + m_pitchOffset;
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

                m_pos.x = lookAtPos.x;
                m_pos.y = lookAtPos.y;
                m_pos.z = lookAtPos.z;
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
                    m_pos.x = lastTargetEntity->pos.x - (float)sin(m_dir.y) * m_viewDistance;
                    m_pos.y = 0.5f;
                    m_pos.z = lastTargetEntity->pos.z - (float)cos(m_dir.y) * m_viewDistance;
                    m_lastTargetId = m_targetId;
                }
            }

            if (m_snapToTarget == 1)
            {
                CAMERA_ENTITY *snapEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                if (snapEntity)
                {
                    m_currentPos = CVECTOR(snapEntity->pos.x, snapEntity->pos.y, snapEntity->pos.z);
                    m_snapToTarget = 0;
                }
            }

            localPos = m_currentPos;

            followTarget = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
            if (followTarget)
            {
                if (m_yawFollowTarget)
                    m_dir.y = followTarget->angles.y - m_targetYawOffset;

                float facingValue =
                    (followTarget->matrix.m00 * m_matrix.m[8] + followTarget->matrix.m01 * m_matrix.m[9])
                    + followTarget->matrix.m02 * m_matrix.m[10];
                m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(facingValue)) * followTarget->radius;
                m_renderService->UpdateEntityTransform(m_id);
                localPos.x = followTarget->matrix.m30 - m_viewDistance * m_matrix.m[8];
                localPos.y = followTarget->matrix.m31 - m_viewDistance * m_matrix.m[9];
                localPos.z = followTarget->matrix.m32 - m_matrix.m[10] * m_viewDistance;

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

                SEA *seaApi = (SEA *)m_api->GetEntity((dword)m_api->FindEntityByName(g_strSea, 0));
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
                        targetPos = CVECTOR(followTarget->matrix.m30, localPos.y, followTarget->matrix.m32);
                        yawDirection = !(targetPos - localPos);
                        if (yawDirection.x >= 0.0f)
                            m_dir.y = (float)acos(yawDirection.z);
                        else
                            m_dir.y = -(float)acos(yawDirection.z);

                        targetPos =
                            CVECTOR(followTarget->matrix.m30, followTarget->matrix.m31, followTarget->matrix.m32);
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
            m_coordinator = (COORDINATOR *)m_api->GetEntity(m_api->FindEntityByName(g_strCoordinator, 0));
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
                    entity->pos.x = m_pos.x;
                    entity->pos.z = m_pos.z;
                    entity->angles.y = m_dir.y;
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
                        float facingDot = lockEntity->matrix.m00 * m_matrix.m[8]
                                          + lockEntity->matrix.m01 * m_matrix.m[9]
                                          + lockEntity->matrix.m02 * m_matrix.m[10];
                        m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(facingDot)) * lockEntity->radius;
                        m_renderService->UpdateEntityTransform(m_id);
                        m_pos.x = lockEntity->matrix.m30 - m_viewDistance * m_matrix.m[8];
                        m_pos.y = lockEntity->matrix.m31 - m_viewDistance * m_matrix.m[9];
                        m_pos.z = lockEntity->matrix.m32 - m_matrix.m[10] * m_viewDistance;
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
                (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(
                    m_api, 0xE, ballisticId, m_id, g_strFireFormat, m_linkId, m_matrix.m[12], m_matrix.m[13],
                    m_matrix.m[14], -m_angles.x, m_angles.y, 8.0, 50.0);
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
                        m_dir.y = m_angles.y;
                        m_dir.z = 0.0f;
                        m_lookMode = 0;
                        if (m_targetMarkerId > 0)
                        {
                            (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 13, m_targetMarkerId, -1,
                                                                                  g_strLl_2, 0, 0);
                        }
                        CAMERA_ENTITY *attachedEntity = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_refId);
                        m_refId = -1;
                        m_savedLookPos = CVECTOR(m_pos.x, m_pos.y, m_pos.z);
                        CAMERA_ENTITY *newTarget = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                        if (newTarget)
                        {
                            m_renderService->UpdateEntityTransform(m_id);
                            float lookFacingDot = newTarget->matrix.m00 * m_matrix.m[8]
                                                  + newTarget->matrix.m01 * m_matrix.m[9]
                                                  + newTarget->matrix.m02 * m_matrix.m[10];
                            m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(lookFacingDot)) * newTarget->radius;
                            m_currentPos.x =
                                (attachedEntity->matrix.m10 * m_pos.y + attachedEntity->matrix.m00 * m_pos.x)
                                + attachedEntity->matrix.m20 * m_pos.z + attachedEntity->matrix.m30;
                            m_currentPos.y =
                                (attachedEntity->matrix.m11 * m_pos.y + attachedEntity->matrix.m01 * m_pos.x)
                                + attachedEntity->matrix.m21 * m_pos.z + attachedEntity->matrix.m31;
                            m_currentPos.z =
                                (attachedEntity->matrix.m12 * m_pos.y + attachedEntity->matrix.m02 * m_pos.x)
                                + attachedEntity->matrix.m22 * m_pos.z + attachedEntity->matrix.m32;
                            m_pos.x = newTarget->matrix.m30 - m_viewDistance * m_matrix.m[8];
                            m_pos.y = newTarget->matrix.m31 - m_viewDistance * m_matrix.m[9];
                            m_pos.z = newTarget->matrix.m32 - m_viewDistance * m_matrix.m[10];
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
                                    sum.x += pVertices[indexPtr[vertIdx]].x;
                                    sum.y += pVertices[indexPtr[vertIdx]].y;
                                    sum.z += pVertices[indexPtr[vertIdx]].z;
                                }
                                m_pos.x = sum.x * 0.33333334f;
                                m_pos.y = sum.y * 0.33333334f;
                                m_pos.z = sum.z * 0.33333334f;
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
                            (VAPI_SEND_MESSAGE_OF((VAPI_DISPATCH_OBJECT *)m_api))(m_api, 13, m_targetMarkerId, -1,
                                                                                  g_strLl_3, 1, 0);
                            m_dir.y = m_dir.y - lookEntity->m_anglesY;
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
                                m_targetYawOffset = yawEntity->angles.y - m_dir.y;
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
        SEA *seaIface;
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
                m_pos.x = m_currentPos.x;
                m_pos.y = m_currentPos.y;
                m_pos.z = m_currentPos.z;
                m_dir.x = payloadPtr[0].f;
                ++payloadPtr;
                m_dir.y = payloadPtr[0].f;
                ++payloadPtr;
                m_dir.z = payloadPtr[0].f;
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
                m_refId = -1;
                m_savedLookPos = CVECTOR(m_pos.x, m_pos.y, m_pos.z);

                pTarget = (CAMERA_ENTITY *)m_api->GetEntity((dword)m_targetId);
                if (pTarget)
                {
                    faceDot = pTarget->matrix.m00 * m_matrix.m[8]
                              + (pTarget->matrix.m01 * m_matrix.m[9] + (pTarget->matrix.m02 * m_matrix.m[10]));
                    m_viewDistance = (m_distanceBias + 2.0f - (float)fabs(faceDot)) * pTarget->radius;
                    m_renderService->UpdateEntityTransform(m_id);
                    m_pos.x = pTarget->matrix.m30 - m_viewDistance * m_matrix.m[8];
                    m_pos.y = pTarget->matrix.m31 - m_matrix.m[9] * m_viewDistance;
                    m_pos.z = pTarget->matrix.m32 - m_viewDistance * (m_matrix.m[10]);

                    seaIface = (SEA *)m_api->GetEntity((dword)m_api->FindEntityByName(g_strSea_2, 0));
                    if (seaIface)
                    {
                        height = seaIface->WaveHeight(m_pos.x, m_pos.z);
                        if (m_pos.y < height + 0.1f)
                            m_pos.y = height + 0.1f;
                    }
                }

                view = (CAMERA_VIEW *)m_api->GetCamera(0);
                if (!view)
                    break;
                view->pos.x = m_pos.x;
                view->pos.y = m_pos.y;
                view->pos.z = m_pos.z;

                if (pTarget)
                {
                    dir = !(CVECTOR(pTarget->matrix.m30, view->pos.y, pTarget->matrix.m32) - view->pos);
                    if (dir.x >= 0.0f)
                        m_dir.y = (float)acos(dir.z);
                    else
                        m_dir.y = -(float)acos(dir.z);

                    cameraDir = !(CVECTOR(pTarget->matrix.m30, pTarget->matrix.m31, pTarget->matrix.m32) - view->pos);
                    m_dir.x = (float)acos(dir | cameraDir);
                }
                view->pitch = m_dir.x;
                view->yaw = m_dir.y;
                view->roll = m_dir.z;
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
