#include <windows.h>
#include "log.h"
#include <math.h>
#include "CAM_TWN.h"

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

static char g_model[] = "model";
static char g_ballCff[] = "ball.cff";
static char g_zombi[] = "zombi";
static char g_drunkard[] = "drunkard";
static char g_manExec[] = "man";
static char g_lOn[] = "l";
static char g_manOn[] = "man";
static char g_lOff[] = "l";
static char g_manOff[] = "man";
static char g_manDead[] = "man";
static char g_manProcA[] = "man";
static char g_manProcB[] = "man";

void *g_log = 0;
CAM_TWN_CONTROLS *g_controls = 0;

union CAM_TWN_WORD
{
    dword d;
    float f;
};

struct CAM_TWN_DATA
{
    MESSAGE_HEAD head;       // +0x00
    CAM_TWN_WORD params[1];  // +0x10
};

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new CAM_TWN;
}

dword CAM_TWN::Init(void *api)
{
    g_log = (void *)((VAPI *)api)->GetLog();

    try
    {
        m_api = (VAPI *)api;
        if (!m_api)
            return 0;

        m_flags = 0x15;
        unk_40 = 5;

        m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);

        VAPI *systemApi = (VAPI *)m_api->GetCoreInterface(-1);
        if (!systemApi)
            return 0;

        g_controls = (CAM_TWN_CONTROLS *)systemApi->Send_Message(0xBD4, 3, 0, 0);
        if (!g_controls)
            return 0;

        unk_334 = 0;
        unk_344 = (dword)-1;
        unk_348 = (dword)-1;
        unk_34C = (dword)-1;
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
        unk_35C = (dword)-1;
        unk_360 = (dword)-1;
        unk_384 = 0;
        m_cameraLocked = 0;
        unk_3AC = 0;
        unk_4F8 = 0.0f;
        unk_3A0 = 5.0f;
        unk_3A4 = 2.0f;
        unk_3A8 = 3.0f;
        unk_3E8 = 0.0f;
        m_value[0] = 0.0f;
        m_value[2] = 0.0f;
        m_value[1] = 0.7f;
        unk_404 = 0;
        m_mouseDeltaY = 0.0f;
        m_mouseDeltaX = 0.0f;
        m_mouseDeltaY = m_value[3];
        m_mouseDeltaX = m_value[4];
        m_manAngle = 0.0f;
        unk_330 = 0.002f;
        m_man = 0;
        unk_3E7 = 0;
        m_positionInitialized = 0;
        m_cameraHeight = 1.65f;
        unk_3F8 = 0;
        unk_3FC = 0;
        unk_3F0 = 0;
        unk_408 = 0;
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
        CAM_TWN_ENTITY *entity;
        int id;

        for (id = (int)m_api->FindEntityByName(g_zombi, 0);; id = (int)m_api->SelectNextEntity())
        {
            entity = (CAM_TWN_ENTITY *)m_api->GetEntity((dword)id);
            if (id <= 0)
                break;

            if ((m_value[2] - entity->z) * (m_value[2] - entity->z)
                    + (m_value[0] - entity->x) * (m_value[0] - entity->x)
                < 0.5)
                return 1;
        }

        for (id = (int)m_api->FindEntityByName(g_drunkard, 0);; id = (int)m_api->SelectNextEntity())
        {
            entity = (CAM_TWN_ENTITY *)m_api->GetEntity((dword)id);
            if (id <= 0)
                break;

            if ((m_value[2] - entity->z) * (m_value[2] - entity->z)
                    + (m_value[0] - entity->x) * (m_value[0] - entity->x)
                < 0.5)
                return 1;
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

dword CAM_TWN::Execute(dword time)
{

    try
    {
        dword context[2];
        context[0] = unk_364;
        context[1] = (dword)-1;

        if (m_active)
        {
            int manId = m_useFixedMan ? (int)m_fixedManId : (int)m_api->FindEntityByName(g_manExec, 0);
            if (manId > 0)
            {
                m_man = (CAM_TWN_ENTITY *)m_api->GetEntity((dword)manId);
                if (!m_positionInitialized)
                {
                    CAM_TWN_ENTITY *man = (CAM_TWN_ENTITY *)m_api->GetEntity((dword)manId);
                    m_man = man;
                    m_value[0] = (float)(sin(man->angle + 3.141592653589793) * 0.1f + man->x);
                    m_value[2] = (float)(cos(man->angle + 3.141592653589793) * 0.1f + man->z);
                    m_positionInitialized = 1;
                }

                CVECTOR pos;
                CVECTOR angles;

                if (m_cameraLocked)
                {
                    CAM_TWN_ENTITY *man = m_man;
                    m_value[0] = m_value[0] - (m_value[0] - man->x);
                    m_value[2] = m_value[2] - (m_value[2] - man->z);
                    m_value[1] = m_value[1] - (m_value[1] - 0.7) * 0.1;
                    m_value[4] = man->angle;
                    m_value[3] += m_mouseDeltaY;
                    if (m_value[3] < -3.141592653589793 / 2.0)
                        m_value[3] = -1.5707964f;
                    if (m_value[3] > 3.141592653589793 / 4.0)
                        m_value[3] = 0.7853982f;

                    pos.x = m_value[0];
                    pos.y = m_value[1];
                    pos.z = m_value[2];
                    angles.x = m_value[3];
                    angles.y = m_value[4];
                    angles.z = m_value[5];
                }
                else
                {
                    if (m_freePosActive == 0)
                    {
                        m_cameraHeight += m_mouseDeltaY;
                        if (CheckZombi())
                            m_cameraHeight = 2.0f;
                        if (m_cameraHeight < 0.6f)
                            m_cameraHeight = 0.6f;
                        if (m_cameraHeight > 0.9f)
                            m_cameraHeight = 0.9f;

                        float dist = 2.0f;
                        CAM_TWN_ENTITY *man = m_man;
                        CVECTOR p1;
                        p1.x = man->x;
                        p1.y = 0.6f;
                        p1.z = man->z;
                        CVECTOR p2;
                        p2.x = (float)(sin(m_manAngle + 3.141592653589793) * 2.0 + man->x);
                        p2.y = 0.6f;
                        p2.z = (float)(cos(m_manAngle + 3.141592653589793) * 2.0 + man->z);

                        CVECTOR outVec;
                        float outScalar;
                        float hit =
                            m_renderService->TraceModel((dword)&p1, (dword)&p2, (dword)&outScalar, (dword)&outScalar,
                                                        (dword)&outScalar, (dword)&outVec, 1, (dword)context);
                        if (hit > 1.0f)
                            dist = 2.0f;
                        else
                            dist = (hit - 0.15f) * 2.0f;
                        if (dist < 0.27)
                            dist = 0.27f;

                        man = m_man;
                        m_manAngle = man->angle;
                        m_cameraTargetX = (float)(sin(m_manAngle + 3.141592653589793) * dist + man->x);
                        m_freePosHeight = 0.0f;
                        m_cameraTargetZ = (float)(cos(m_manAngle + 3.141592653589793) * dist + man->z);
                        m_lookAtX = man->x;
                        m_lookAtY = 0.7f;
                        m_lookAtZ = man->z;
                    }
                    else
                    {
                        m_cameraTargetX = m_savedFreeX;
                        m_cameraTargetZ = m_savedFreeZ;
                        m_freePosHeight = 1.1f;
                        m_cameraHeight = 0.0f;
                    }

                    float dx = (m_cameraTargetX - m_value[0]) * 0.1f;
                    float dz = (m_cameraTargetZ - m_value[2]) * 0.1f;
                    m_value[0] += dx;
                    m_value[2] += dz;
                    float newY = (m_cameraHeight + m_freePosHeight - m_value[1]) * 0.14285715f + m_value[1];
                    m_value[1] = newY;

                    CVECTOR p1;
                    p1.x = m_value[0];
                    p1.y = newY - 0.2f;
                    p1.z = m_value[2];
                    CVECTOR p2;
                    p2.x = m_value[0];
                    p2.y = newY + 0.25f;
                    p2.z = m_value[2];

                    CVECTOR outVec;
                    float outScalar;
                    float hit =
                        m_renderService->TraceModel((dword)&p1, (dword)&p2, (dword)&outScalar, (dword)&outScalar,
                                                    (dword)&outScalar, (dword)&outVec, 1, (dword)context);
                    if (hit <= 1.0f)
                    {
                        m_value[1] = m_value[1] - (p2.y - p1.y) * (1.0f - hit) * 0.14285715f;
                    }

                    xyztoaxay(m_value[0], m_value[1], m_value[2], m_lookAtX, m_lookAtY, m_lookAtZ, &m_value[3],
                              &m_value[4]);

                    CAM_TWN_ENTITY *man = m_man;
                    pos.x = m_value[0];
                    pos.y = m_value[1];
                    pos.z = m_value[2];
                    angles.x = m_value[3];
                    angles.y = m_value[4];
                    angles.z = m_value[5];

                    float ddx = pos.x - man->x;
                    float ddz = pos.z - man->z;
                    float distance = (float)sqrt(ddz * ddz + ddx * ddx);
                    if (distance < 0.27f)
                    {
                        float push = 0.27f - distance;
                        m_value[0] = (float)(sin(m_value[4] + 3.141592653589793) * push + m_value[0]);
                        m_value[2] = (float)(cos(m_value[4] + 3.141592653589793) * push + m_value[2]);
                    }
                }

                m_soundService->SetSoundParams(FloatBitsToDword(pos.x), FloatBitsToDword(pos.y),
                                               FloatBitsToDword(pos.z), FloatBitsToDword(angles.x),
                                               FloatBitsToDword(angles.y), FloatBitsToDword(angles.z));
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

void CAM_TWN::xyztoaxay(float posX, float posY, float posZ, float targetX, float targetY, float targetZ,
                        float *outPitch, float *outYaw)
{
    try
    {
        CVECTOR direction(posX - targetX, 0.0f, posZ - targetZ);
        direction = !direction;
        *outYaw = (float)(atan2(direction.x, direction.z) + 3.141592653589793);

        direction = CVECTOR(posY - targetY, 0.0f,
                            (float)sqrt((targetZ - posZ) * (targetZ - posZ) + (targetX - posX) * (targetX - posX)));
        direction = !direction;
        *outPitch = (float)atan2(direction.x, direction.z);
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

dword CAM_TWN::ProcessMessage(dword Msg, dword wParam, dword lParam)
{
    try
    {
        float timeScale;
        m_api->GetSetTimeScale(-1.0f, &timeScale);
        if (timeScale != 0.0)
        {
            switch (Msg)
            {
                case 256:
                    if (wParam == 0x115)
                    {
                        m_freeCursor = (m_freeCursor == 0);
                        if (m_freeCursor)
                            m_api->SetupCursor(1, 0);
                        else
                            m_api->SetupCursor(2, 0);
                    }
                    else if (wParam == 0x116)
                    {
                        m_freeCursor = 0;
                        m_api->SetupCursor(2, 0);
                    }
                    break;

                case 257:
                    if (g_controls->Find(1, (int)wParam) == 0x29)
                    {
                        m_cameraLocked = (m_cameraLocked == 0);
                        unk_408 = 1;
                        if (m_cameraLocked)
                        {
                            m_api->Send_Message(0x77F, m_api->FindEntityByName(g_manOn, 0), 0, g_lOn, 1);
                        }
                        else
                        {
                            m_api->Send_Message(0x77F, m_api->FindEntityByName(g_manOff, 0), 0, g_lOff, 0);
                        }
                    }
                    else if (wParam == 0x53)
                    {
                        unk_4F8 -= 0.7853981633974483;
                    }
                    break;

                case 512:
                {
                    dword mouseX = lParam & 0xFFFF;
                    dword mouseY = lParam >> 16;
                    dword cursorPos[2];
                    m_api->GetCursorState(cursorPos);
                    m_lastCursorX = cursorPos[0];
                    m_lastCursorY = cursorPos[1];
                    long deltaX = (long)mouseX - (long)cursorPos[0];
                    m_mouseDeltaX = (float)deltaX * 0.002f;
                    long deltaY = (long)mouseY - (long)cursorPos[1];
                    m_mouseDeltaY = (float)deltaY * 0.002f;
                    break;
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

float CAM_TWN::chaek_free_pos(int entityId1, int entityId2)
{
    try
    {
        dword context[2];
        context[0] = unk_364;
        context[1] = (dword)-1;

        float probeAngles[6] = {-1.5707964f, 1.5707964f, -0.7853982f, 0.7853982f, -2.3561945f, 2.3561945f};

        CAM_TWN_ENTITY *entity1 = (CAM_TWN_ENTITY *)m_api->GetEntity((dword)entityId1);
        CAM_TWN_ENTITY *entity2 = (CAM_TWN_ENTITY *)m_api->GetEntity((dword)entityId2);

        CVECTOR direction(entity2->x - entity1->x, 0.0f, entity2->z - entity1->z);
        direction = !direction;
        float baseAngle = (float)atan2(direction.x, direction.z);

        CVECTOR point1;
        point1.x = entity1->x;
        point1.z = entity1->z;
        point1.y = 0.7f;
        CVECTOR point2;
        point2.x = entity2->x;
        point2.z = entity2->z;
        point2.y = 0.7f;
        float radius = 1.1f;

        CVECTOR midPoint;
        midPoint.x = entity2->x - (entity2->x - entity1->x) * 0.5f;
        midPoint.z = entity2->z - (entity2->z - entity1->z) * 0.5f;
        midPoint.y = 0.94f;

        m_lookAtX = midPoint.x;
        m_lookAtY = 0.7f;
        m_lookAtZ = midPoint.z;

        CVECTOR probePoint;
        CVECTOR hitPoint;
        float hitScalar;
        int probeIndex;
        for (probeIndex = 0; probeIndex < 6; ++probeIndex)
        {
            probePoint.x = (float)(sin(baseAngle + probeAngles[probeIndex]) * radius + midPoint.x);
            probePoint.y = midPoint.y;
            probePoint.z = (float)(cos(baseAngle + probeAngles[probeIndex]) * radius + midPoint.z);

            float midHit =
                m_renderService->TraceModel((dword)&probePoint, (dword)&midPoint, (dword)&hitScalar, (dword)&hitScalar,
                                            (dword)&hitScalar, (dword)&hitPoint, 1, (dword)context);
            float point1Hit =
                m_renderService->TraceModel((dword)&probePoint, (dword)&point1, (dword)&hitScalar, (dword)&hitScalar,
                                            (dword)&hitScalar, (dword)&hitPoint, 1, (dword)context);
            float point2Hit =
                m_renderService->TraceModel((dword)&probePoint, (dword)&point2, (dword)&hitScalar, (dword)&hitScalar,
                                            (dword)&hitScalar, (dword)&hitPoint, 1, (dword)context);
            if (midHit > 0.8f)
                midHit = 999.0f;
            if (point1Hit > 0.8f)
                point1Hit = 999.0f;
            if (point2Hit > 0.8f)
                point2Hit = 999.0f;
            if (midHit > 1.0f && point1Hit > 1.0f && point2Hit > 1.0f)
                break;
        }

        if (probeIndex >= 6)
            m_freePosActive = 0;
        m_savedFreeX = probePoint.x;
        m_savedFreeZ = probePoint.z;
        return probeAngles[probeIndex] + 3.141592653589793;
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

dword CAM_TWN::ProcessMessage(BYTE *pData)
{
    try
    {
        if (!pData)
            return 0;

        CAM_TWN_DATA *messageData = (CAM_TWN_DATA *)pData;
        MESSAGE_HEAD messageHead = messageData->head;
        CAM_TWN_WORD *param = &messageData->params[0];
        int messageType = (int)messageHead.type;

        switch (messageType)
        {
            case 20:
                unk_330 = param[0].f;
                break;

            case 23:
                unk_338 = 1;
                m_api->SetupCursor(2, 0);
                break;

            case 2026:
                unk_344 = param[0].d;
                ++param;
                unk_3E0 = param[0].d;
                ++param;
                break;

            case 2434:
                m_entityId = param[0].d;
                ++param;
                m_entity = (CAM_TWN_ENTITY *)m_api->GetEntity(m_entityId);
                unk_344 = m_entityId;
                m_active = 1;
                break;

            case 4554:
                unk_364 = param[0].d;
                ++param;
                m_active = 1;
                break;

            case 4566:
                unk_35C = param[0].d;
                ++param;
                unk_3E0 = unk_35C;
                break;

            case 5434:
                unk_3E8 = param[0].f;
                ++param;
                break;

            case 9100:
            {
                dword targetId = param[0].d;
                ++param;
                m_api->GetEntity(targetId);
                dword manEntityId = m_api->FindEntityByName(g_manProcA, 0);
                m_api->GetEntity(manEntityId);
                m_freePosActive = 1;
                unk_3E8 = chaek_free_pos((int)targetId, (int)manEntityId);
                break;
            }

            case 9111:
                m_freePosActive = 0;
                if (m_cameraLocked)
                {
                    m_cameraLocked = 0;
                    m_api->Send_Message(0x77F, m_api->FindEntityByName(g_manProcB, 0), 0, 0, 0);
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
