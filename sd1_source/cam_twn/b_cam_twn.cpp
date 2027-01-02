#include <windows.h>
#include "log.h"
#include <math.h>
#include "CAM_TWN.h"

#define CAM_TWN_PROBE_ANGLE_COUNT 6
#define CAM_TWN_MESSAGE_HEAD_WORD_COUNT 4

static const char g_funcInitName[] = "BOOL CAM_TWN::Init(void * _API)";
static const char g_funcCheckName[] = "int CAM_TWN::CheckZombi()";
static const char g_funcExecuteName[] = "long CAM_TWN::Execute(DWORD time)";
static const char g_funcXyzName[] =
    "void CAM_TWN::xyztoaxay(float x,float y,float z,float x1,float y1,float z1,float* ax,float* ay)";
extern const char g_funcSetVertName[] =
    "void CAM_TWN::SetVertByaXaY(CVECTOR *a,float ax,float ay,float _rad,float _ht,float dx,float dz)";
static const char g_funcProcessName[] = "long CAM_TWN::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)";
extern const char g_funcCheckPosName[] = "float CAM_TWN::check_pozition(float angle)";

static const char g_funcFreePosName[] = "float CAM_TWN::chaek_free_pos(int id1,int id2)";
static const char g_funcProcessDataName[] = "long CAM_TWN::ProcessMessage(BYTE* pData)";
LOG *g_log = 0;
KEY_TABLE *g_controls = 0;

union CAM_TWN_WORD
{
    dword dwordValue;
    float floatValue;
};

struct CAM_TWN_DATA
{
    MESSAGE_HEAD head;
    CAM_TWN_WORD params[1];
};

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new CAM_TWN;
}

BOOL CAM_TWN::Init(void *_API)
{
    try
    {
        m_api = (VAPI *)_API;
        if (!m_api)
            return 0;
        g_log = (LOG *)m_api->GetLog();

        m_flags = 0x15;
        m_categoryFlags = 5;

        m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        if (!m_renderService || !m_soundService)
        {
            return 0;
        }

        VAPI *systemApi = (VAPI *)m_api->GetCoreInterface(-1);
        if (!systemApi)
            return 0;

        g_controls = (KEY_TABLE *)systemApi->Send_Message(MSG_CORE_GET_CONTROLS, 3, 0, 0);
        if (!g_controls)
            return 0;

        unk_334 = 0;
        unk_344 = -1;
        unk_348 = -1;
        unk_34C = -1;
        m_useFixedMan = 0;
        m_freePosActive = 0;
        m_cursorX = 0xA0;
        m_cursorY = 0x64;
        m_api->SetupCursor(2, 0);
        m_api->GetCursorState(&m_cursorX);
        unk_338 = 1;
        unk_2B8 = 0;
        unk_2CC = 0;
        unk_2D0 = 0;
        unk_2DC = 0;
        m_active = 0;
        m_lastCursorX = m_cursorX;
        m_lastCursorY = m_cursorY;
        m_freeCursor = 0;
        unk_374 = 0;
        unk_37C = 0;
        unk_370 = 3.5f;
        unk_378 = 1.5f;
        m_mouseDeltaY = m_value[3];
        m_mouseDeltaX = m_value[4];
        unk_35C = -1;
        unk_360 = -1;
        unk_384 = 0;
        m_cameraLocked = 0;
        unk_3AC = 0;
        m_yawOffset = 0.0f;
        unk_3A0 = 5.0f;
        unk_3A4 = 2.0f;
        unk_3A8 = 3.0f;
        m_freePosAngle = 0.0f;
        m_value[0] = 0.0f;
        m_value[2] = 0.0f;
        m_value[1] = 0.7f;
        unk_404 = 0;
        m_mouseDeltaY = 0.0f;
        m_mouseDeltaX = 0.0f;
        m_mouseDeltaY = m_value[3];
        m_mouseDeltaX = m_value[4];
        m_manAngle = 0.0f;
        m_mouseSensitivity = 0.002f;
        m_man = 0;
        unk_3E7 = 0;
        m_positionInitialized = 0;
        m_cameraHeight = 1.65f;
        unk_3F8 = 0;
        unk_3FC = 0;
        unk_3F0 = 0;
        m_cameraLockChanged = 0;
        unk_4FC = 0;
        unk_500 = 0;
        unk_504 = 0;

        m_api->SetWatcher(1, m_id, 2);
        return 1;
    }
    catch (char *errorText)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorText);
        ((LOG *)g_log)->AppendTrace((void *)g_funcInitName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcInitName);
        throw;
    }
}

int CAM_TWN::CheckZombi()
{
    try
    {
        int entityId;
        GAME_ENTITY *entity;

        entityId = (int)m_api->FindEntityByName("zombi", 0);
        while (1)
        {
            if (entityId <= 0)
                break;
            entity = (GAME_ENTITY *)m_api->GetEntity((dword)entityId);
            if (!entity)
            {
                entityId = (int)m_api->SelectNextEntity();
                continue;
            }

            if ((m_value[2] - entity->m_pos.z) * (m_value[2] - entity->m_pos.z)
                    + (m_value[0] - entity->m_pos.x) * (m_value[0] - entity->m_pos.x)
                < 0.5)
                return 1;

            entityId = (int)m_api->SelectNextEntity();
        }

        entityId = (int)m_api->FindEntityByName("drunkard", 0);
        while (1)
        {
            if (entityId <= 0)
                break;
            entity = (GAME_ENTITY *)m_api->GetEntity((dword)entityId);
            if (!entity)
            {
                entityId = (int)m_api->SelectNextEntity();
                continue;
            }

            if ((m_value[2] - entity->m_pos.z) * (m_value[2] - entity->m_pos.z)
                    + (m_value[0] - entity->m_pos.x) * (m_value[0] - entity->m_pos.x)
                < 0.5)
                return 1;

            entityId = (int)m_api->SelectNextEntity();
        }

        return 0;
    }
    catch (char *errorText)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorText);
        ((LOG *)g_log)->AppendTrace((void *)g_funcCheckName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcCheckName);
        throw;
    }
}

long CAM_TWN::Execute(dword time)
{

    try
    {
        dword context[2];
        int manId;
        float result;
        CVECTOR rayStart;
        CVECTOR rayEnd;
        CVECTOR worldAngles;
        float rayHit;
        CVECTOR traceUpper;
        CVECTOR outVec;
        CVECTOR coords;
        float cameraDist;
        CVECTOR manPos;
        float distZ;
        float dx;

        context[0] = m_contextId;
        context[1] = -1;

        if (m_active)
        {
            if (!m_useFixedMan)
                manId = (int)m_api->FindEntityByName("man", 0);
            else
                manId = (int)m_fixedManId;
            if (manId > 0)
            {
                m_man = (GAME_ENTITY *)m_api->GetEntity((dword)manId);
                if (m_man)
                {
                    if (!m_positionInitialized)
                    {
                        m_value[0] = (float)(sin(m_man->m_dir.y + 3.141592653589793) * 0.1f + m_man->m_pos.x);
                        m_value[2] = (float)(cos(m_man->m_dir.y + 3.141592653589793) * 0.1f + m_man->m_pos.z);
                        m_positionInitialized = 1;
                    }

                    if (m_cameraLocked)
                    {
                        m_value[0] = m_value[0] - (m_value[0] - m_man->m_pos.x);
                        m_value[2] = m_value[2] - (m_value[2] - m_man->m_pos.z);
                        m_value[1] = m_value[1] - (m_value[1] - 0.7) * 0.1;
                        m_value[4] = m_man->m_dir.y;
                        m_value[3] += m_mouseDeltaY;
                        if (m_value[3] < -3.141592653589793 / 2.0)
                        {
                            m_value[3] = -1.5707964f;
                        }
                        if (m_value[3] > 3.141592653589793 / 4.0)
                        {
                            m_value[3] = 0.7853982f;
                        }

                        coords.x = m_value[0];
                        coords.y = m_value[1];
                        coords.z = m_value[2];
                        worldAngles.x = m_value[3];
                        worldAngles.y = m_value[4];
                        worldAngles.z = m_value[5];
                        m_soundService->SetSoundParams(coords, worldAngles);
                        return 1;
                    }
                    else
                    {
                        if (m_freePosActive == 0)
                        {
                            m_cameraHeight += m_mouseDeltaY;
                            if (CheckZombi())
                            {
                                m_cameraHeight = 2.0f;
                            }
                            if (m_cameraHeight < 0.6f)
                            {
                                m_cameraHeight = 0.6f;
                            }
                            if (m_cameraHeight > 0.9f)
                            {
                                m_cameraHeight = 0.9f;
                            }

                            cameraDist = 2.0f;
                            rayStart.x = m_man->m_pos.x;
                            rayStart.y = 0.6f;
                            rayStart.z = m_man->m_pos.z;
                            rayEnd.x = (float)(sin(m_manAngle + 3.141592653589793) * 2.0 + m_man->m_pos.x);
                            rayEnd.y = 0.6f;
                            rayEnd.z = (float)(cos(m_manAngle + 3.141592653589793) * 2.0 + m_man->m_pos.z);

                            rayHit = m_renderService->TraceModel(
                                (dword)&rayStart,
                                (dword)&rayEnd,
                                (dword)&result,
                                (dword)&result,
                                (dword)&result,
                                (dword)&outVec,
                                1,
                                (dword)context);
                            if (rayHit <= 1.0f)
                            {
                                cameraDist = (rayHit - 0.15f) * 2.0f;
                            }
                            else
                            {
                                cameraDist = 2.0f;
                            }
                            if (cameraDist < 0.27)
                            {
                                cameraDist = 0.27f;
                            }

                            m_manAngle = m_man->m_dir.y;
                            m_cameraTargetX =
                                (float)(sin(m_manAngle + 3.141592653589793) * cameraDist + m_man->m_pos.x);
                            m_freePosHeight = 0.0f;
                            m_cameraTargetZ =
                                (float)(cos(m_manAngle + 3.141592653589793) * cameraDist + m_man->m_pos.z);
                            m_lookAtX = m_man->m_pos.x;
                            m_lookAtY = 0.7f;
                            m_lookAtZ = m_man->m_pos.z;
                        }
                        else
                        {
                            m_cameraTargetX = m_savedFreeX;
                            m_cameraTargetZ = m_savedFreeZ;
                            m_freePosHeight = 1.1f;
                            m_cameraHeight = 0.0f;
                        }

                        dx = (m_cameraTargetX - m_value[0]) * 0.1f;
                        distZ = (m_cameraTargetZ - m_value[2]) * 0.1f;
                        m_value[0] = m_value[0] + dx;
                        m_value[2] = m_value[2] + distZ;
                        m_value[1] = (m_cameraHeight + m_freePosHeight - m_value[1]) * 0.14285715f + m_value[1];

                        rayStart.x = m_value[0];
                        rayStart.y = m_value[1] - 0.2f;
                        rayStart.z = m_value[2];
                        traceUpper.x = rayStart.x;
                        traceUpper.z = m_value[2];
                        traceUpper.y = m_value[1] + 0.25f;

                        rayHit = m_renderService->TraceModel(
                            (dword)&rayStart,
                            (dword)&traceUpper,
                            (dword)&result,
                            (dword)&result,
                            (dword)&result,
                            (dword)&outVec,
                            1,
                            (dword)context);
                        if (rayHit <= 1.0f)
                        {
                            m_value[1] = m_value[1] - (traceUpper.y - rayStart.y) * (1.0f - rayHit) * 0.14285715f;
                        }

                        xyztoaxay(
                            m_value[0],
                            m_value[1],
                            m_value[2],
                            m_lookAtX,
                            m_lookAtY,
                            m_lookAtZ,
                            &m_value[3],
                            &m_value[4]);

                        manPos.x = m_man->m_pos.x;
                        manPos.y = m_man->m_pos.y;
                        manPos.z = m_man->m_pos.z;
                        coords.x = m_value[0];
                        coords.y = m_value[1];
                        coords.z = m_value[2];
                        worldAngles.x = m_value[3];
                        worldAngles.y = m_value[4];
                        worldAngles.z = m_value[5];

                        cameraDist = (float)sqrt(
                            (coords.z - manPos.z) * (coords.z - manPos.z)
                            + (coords.x - manPos.x) * (coords.x - manPos.x));
                        if (cameraDist < 0.27f)
                        {
                            m_value[0] =
                                (float)(sin(m_value[4] + 3.141592653589793) * (0.27f - cameraDist) + m_value[0]);
                            m_value[2] =
                                (float)(cos(m_value[4] + 3.141592653589793) * (0.27f - cameraDist) + m_value[2]);
                        }
                    }

                    m_soundService->SetSoundParams(coords, worldAngles);
                }
            }
        }

        return 1;
    }
    catch (char *errorText)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorText);
        ((LOG *)g_log)->AppendTrace((void *)g_funcExecuteName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcExecuteName);
        throw;
    }
}

void CAM_TWN::xyztoaxay(float x, float y, float z, float x1, float y1, float z1, float *ax, float *ay)
{
    CVECTOR heading;
    float angle;

    try
    {
        heading.x = x - x1;
        heading.z = z - z1;
        heading.y = 0.0f;
        heading = !heading;
        angle = (float)(atan2(heading.x, heading.z) + 3.141592653589793);
        *ay = angle;

        heading.x = y - y1;
        heading.z = (float)sqrt((z1 - z) * (z1 - z) + (x1 - x) * (x1 - x));
        heading.y = 0.0f;
        heading = !heading;
        angle = (float)atan2(heading.x, heading.z);
        *ax = angle;
        return;
    }
    catch (char *errorText)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorText);
        ((LOG *)g_log)->AppendTrace((void *)g_funcXyzName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcXyzName);
        throw;
    }
}

long CAM_TWN::ProcessMessage(dword Msg, dword wParam, dword lParam)
{
    try
    {
        float timeScale;
        dword cursorPos[2];
        m_api->GetSetTimeScale(-1.0f, &timeScale);
        if (timeScale != 0.0)
        {
            switch (Msg)
            {
                case WM_KEYDOWN:
                    switch (wParam)
                    {
                        case 0x115:
                            m_freeCursor = (m_freeCursor == 0);
                            if (m_freeCursor == 0)
                                m_api->SetupCursor(2, 0);
                            else
                                m_api->SetupCursor(1, 0);
                            break;

                        case 0x116:
                            m_freeCursor = 0;
                            m_api->SetupCursor(2, 0);
                            break;
                    }
                    return 0;

                case WM_KEYUP:
                    if (g_controls->Find(1, (int)wParam) != 0x29)
                    {
                        if (wParam == 'S')
                            m_yawOffset -= 0.7853981633974483;
                    }
                    else
                    {
                        m_cameraLocked = (m_cameraLocked == 0);
                        m_cameraLockChanged = 1;
                        if (m_cameraLocked)
                        {
                            m_api->Send_Message(MSG_MAN_SET_VISIBLE, m_api->FindEntityByName("man", 0), 0, "l", 1);
                        }
                        else
                        {
                            m_api->Send_Message(MSG_MAN_SET_VISIBLE, m_api->FindEntityByName("man", 0), 0, "l", 0);
                        }
                    }
                    return 0;

                case WM_MOUSEMOVE:
                {
                    dword mouseX = lParam & 0xFFFF;
                    dword mouseY = lParam >> 16;
                    m_api->GetCursorState(cursorPos);
                    m_lastCursorX = cursorPos[0];
                    m_lastCursorY = cursorPos[1];
                    m_mouseDeltaX = (float)((long)mouseX - (long)cursorPos[0]) * 0.002f;
                    m_mouseDeltaY = (float)((long)mouseY - (long)cursorPos[1]) * 0.002f;
                    return 0;
                }
            }
        }
        return 0;
    }
    catch (char *errorText)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorText);
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcessName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcessName);
        throw;
    }
}

float CAM_TWN::chaek_free_pos(int id1, int id2)
{
    try
    {
        CVECTOR scanPoint;
        dword traceContext[2];
        float hitScalar;
        traceContext[0] = m_contextId;
        traceContext[1] = -1;

        float probeAngles[CAM_TWN_PROBE_ANGLE_COUNT] = {-1.5707964f, 1.5707964f,  -0.7853982f,
                                                        0.7853982f,  -2.3561945f, 2.3561945f};

        CVECTOR secondPos;
        CVECTOR endpoint;
        CVECTOR hitPoint;
        GAME_ENTITY *endEntity;
        int sampleIndex;
        GAME_ENTITY *targetActor;
        float middleHit;
        float scanRange;
        CVECTOR4 midpoint;
        float baseRotation;
        float entity1Hit;
        float point2Hit;

        targetActor = (GAME_ENTITY *)m_api->GetEntity((dword)id1);
        endEntity = (GAME_ENTITY *)m_api->GetEntity((dword)id2);
        if (!targetActor || !endEntity)
        {
            m_freePosActive = 0;
            return 0.0f;
        }

        endpoint.x = endEntity->m_pos.x - targetActor->m_pos.x;
        endpoint.z = endEntity->m_pos.z - targetActor->m_pos.z;
        endpoint.y = 0.0f;
        endpoint = !endpoint;
        baseRotation = (float)atan2(endpoint.x, endpoint.z);

        endpoint.x = targetActor->m_pos.x;
        endpoint.z = targetActor->m_pos.z;
        endpoint.y = 0.7f;
        secondPos.x = endEntity->m_pos.x;
        secondPos.z = endEntity->m_pos.z;
        secondPos.y = 0.7f;
        scanRange = 1.1f;

        midpoint.x = endEntity->m_pos.x - (endEntity->m_pos.x - targetActor->m_pos.x) * 0.5f;
        midpoint.z = endEntity->m_pos.z - (endEntity->m_pos.z - targetActor->m_pos.z) * 0.5f;
        midpoint.y = 0.94f;

        m_lookAtX = midpoint.x;
        m_lookAtY = 0.7f;
        m_lookAtZ = midpoint.z;

        for (sampleIndex = 0; sampleIndex < (int)(CAM_TWN_PROBE_ANGLE_COUNT); ++sampleIndex)
        {
            scanPoint.x = (float)(sin(baseRotation + probeAngles[sampleIndex]) * scanRange + midpoint.x);
            scanPoint.z = (float)(cos(baseRotation + probeAngles[sampleIndex]) * scanRange + midpoint.z);
            scanPoint.y = midpoint.y;

            middleHit =
                m_renderService->TraceModel((dword)&scanPoint, (dword)&midpoint, (dword)&hitScalar, (dword)&hitScalar,
                                            (dword)&hitScalar, (dword)&hitPoint, 1, (dword)traceContext);
            entity1Hit =
                m_renderService->TraceModel((dword)&scanPoint, (dword)&endpoint, (dword)&hitScalar, (dword)&hitScalar,
                                            (dword)&hitScalar, (dword)&hitPoint, 1, (dword)traceContext);
            point2Hit =
                m_renderService->TraceModel((dword)&scanPoint, (dword)&secondPos, (dword)&hitScalar, (dword)&hitScalar,
                                            (dword)&hitScalar, (dword)&hitPoint, 1, (dword)traceContext);
            if (middleHit > 0.8f)
                middleHit = 999.0f;
            if (entity1Hit > 0.8f)
                entity1Hit = 999.0f;
            if (point2Hit > 0.8f)
                point2Hit = 999.0f;
            if (middleHit > 1.0f && entity1Hit > 1.0f && point2Hit > 1.0f)
                break;
        }

        if (sampleIndex >= CAM_TWN_PROBE_ANGLE_COUNT)
            m_freePosActive = 0;
        m_savedFreeX = scanPoint.x;
        m_savedFreeZ = scanPoint.z;
        float freeAngle = (sampleIndex < CAM_TWN_PROBE_ANGLE_COUNT) ? probeAngles[sampleIndex] : secondPos.x;
        return freeAngle + 3.141592653589793;
    }
    catch (char *errorText)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorText);
        ((LOG *)g_log)->AppendTrace((void *)g_funcFreePosName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcFreePosName);
        throw;
    }
}

long CAM_TWN::ProcessMessage(BYTE *pData)
{
    try
    {
        if (!pData)
            return 0;

        MESSAGE_HEAD messageHead = ((CAM_TWN_DATA *)pData)->head;
        CAM_TWN_WORD *messageWords = (CAM_TWN_WORD *)pData;
        messageWords += CAM_TWN_MESSAGE_HEAD_WORD_COUNT;

        switch ((int)messageHead.type)
        {
            case MSG_CAMERA_SET_SENSITIVITY:
                m_mouseSensitivity = messageWords[0].floatValue;
                break;

            case MSG_ENGINE_DEACTIVATE_INTERFACE:
                unk_338 = 1;
                m_api->SetupCursor(2, 0);
                break;

            case MSG_CAM_TWN_SET_TARGET:
                unk_344 = messageWords[0].dwordValue;
                ++messageWords;
                unk_3E0 = messageWords[0].dwordValue;
                ++messageWords;
                break;

            case MSG_CAM_TWN_SET_FOLLOW_ENTITY:
                m_entityId = messageWords[0].dwordValue;
                ++messageWords;
                m_entity = (GAME_ENTITY *)m_api->GetEntity(m_entityId);
                unk_344 = m_entityId;
                m_active = 1;
                break;

            case MSG_CAM_TWN_SET_CONTEXT:
                m_contextId = messageWords[0].dwordValue;
                ++messageWords;
                m_active = 1;
                break;

            case MSG_CAM_TWN_SET_VIEW:
                unk_35C = messageWords[0].dwordValue;
                ++messageWords;
                unk_3E0 = unk_35C;
                break;

            case MSG_CAM_TWN_SET_FREE_POS_ANGLE:
                m_freePosAngle = messageWords[0].floatValue;
                ++messageWords;
                break;

            case MSG_CAM_TWN_FOLLOW_TARGET:
            {
                dword targetId = messageWords[0].dwordValue;
                ++messageWords;
                GAME_ENTITY *targetEntity = (GAME_ENTITY *)m_api->GetEntity(targetId);
                dword manEntityId = m_api->FindEntityByName("man", 0);
                GAME_ENTITY *manEntity = (GAME_ENTITY *)m_api->GetEntity(manEntityId);
                m_freePosActive = 1;
                m_freePosAngle = chaek_free_pos((int)targetId, (int)manEntityId);
                break;
            }

            case MSG_CHARACTER_STOP_TALK:
                m_freePosActive = 0;
                if (m_cameraLocked)
                {
                    m_cameraLocked = 0;
                    m_api->Send_Message(MSG_MAN_SET_VISIBLE, m_api->FindEntityByName("man", 0), 0, 0, 0);
                }
                break;
        }

        return 1;
    }
    catch (char *errorText)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorText);
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcessDataName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcessDataName);
        throw;
    }
}
