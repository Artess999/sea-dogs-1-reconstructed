#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ZOMBI.h"
#include "message_cursor.h"

ZOMBI::ZOMBI()
{
}

ZOMBI::~ZOMBI()
{
}

dword ZOMBI::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_meshService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_meshService)
        return 0;

    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    m_flags = 19;
    unk_40 = 4;
    m_api->GetScreenSize(&m_screenWidth);
    m_api->SetWatcher(1, m_id, 2);

    unk_22CE8 = 0;
    m_pathPointIndex = 0;
    unk_2246C = 0;
    m_pointCount = 0;
    unk_22470 = 0;
    m_frame = m_actions[0].start_action;
    m_actionEnd = m_actions[0].end_action;
    m_accumulatedTime = 0;
    unk_22464 = 1;
    m_turnRight = 0;
    m_turnLeft = 0;
    unk_22CF8 = 0;
    unk_22CFC = 0;
    unk_22D00 = 0;
    unk_22D04 = 0;
    unk_22D08 = 0;
    unk_22D0C = 0;
    unk_22D10 = 0;
    unk_22D44 = 0;
    unk_22D14 = 0;
    unk_22CE4 = 0;
    unk_22D74 = 0;
    m_stepRemainder = 0;
    m_collisionTimer = 0;
    m_speechHandle = 0;
    m_entityMode = 0;

    for (int ringIndex = 0; ringIndex < 17; ++ringIndex)
        m_actionRing[ringIndex] = 1;

    m_actionRingIndex = 0;
    unk_224BC = (dword)-1;
    unk_22D54 = 0;
    unk_22CEC = 0;
    unk_22D68 = 0;
    unk_22D6E = 0;
    m_canMove = 0;
    unk_22D6D = 1;
    unk_22D70 = 0;
    unk_22D71 = 0;
    unk_22D72 = 0;
    unk_22D73 = 0;
    m_remainingActions = 0;
    unk_22D6C = 0;
    m_stepTrigger = 1;
    m_modelReady = 0;
    unk_22D80 = 0;
    unk_22E3C = 0;
    m_elapsedTime = 0;
    unk_22E58 = (dword)-2;
    unk_22E5C = (dword)-2;
    m_pointCount = 1;
    m_needPathPoint = 0;
    m_trackingEntity = 0;
    m_hasPointTarget = 0;
    m_talking = 0;
    unk_23864 = 0;
    m_actionState = 0;
    m_attackPending = 0;
    unk_23880 = 0;
    unk_2388C = 0;
    m_noIdleSound = 0;
    m_stepPeriodOffset = 1;
    return 1;
}

union ZOMBI_PAYLOAD_CURSOR
{
    dword *words;
    float *floats;
    char *bytes;
};

dword ZOMBI::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    ZOMBI_PAYLOAD_CURSOR payloadCursor;
    payloadCursor.words = &((MESSAGE_CURSOR *)pData)->payload.word.word0;
    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;

    switch (messageHead.type)
    {
        case 0x2398:
        {
            int zombieId = (int)m_api->FindEntityByName("zombi", 0);
            while (zombieId >= 0)
            {
                if (zombieId != (int)m_id)
                {
                    ZOMBI_ENTITY_OBJ *zombie = (ZOMBI_ENTITY_OBJ *)m_api->GetEntity(zombieId);
                    if (CalcDistance(m_value[0], m_value[2], zombie->x, zombie->z) < 1.7f)
                        m_api->Send_Message(0x2396, zombieId, 0, 0);
                }
                zombieId = (int)m_api->SelectNextEntity();
            }
            return 1;
        }

        case 0x238C:
        {
            if (m_entityMode == 0x0B)
                return 1;
            m_eventEntityId = payloadCursor.words[0];
            if (m_eventEntityId != m_api->FindEntityByName("man", 0))
            {
                if (m_talking)
                {
                    if (m_eventEntityId != m_api->FindEntityByName("man", 0))
                        m_api->Send_Message(0x2396, m_eventEntityId, 0, "l", 0);
                }
            }
            m_trackingEntity = 1;
            m_talking = 1;
            m_targetEntityId = m_eventEntityId;
            m_targetX = (float)(sin(m_model->angle) * 0.5) + m_model->x;
            m_targetZ = (float)(cos(m_model->angle) * 0.5) + m_model->z;
            return 1;
        }

        case 0x7E9:
        {
            m_stepPeriodOffset = (dword)(rand() % 5 - 5);
            dword payloadLength = payloadCursor.words[0];
            payloadCursor.words += 1;
            memcpy(m_modelFileName, payloadCursor.bytes, payloadLength);
            payloadCursor.bytes += payloadLength;

            sprintf(m_actionsPath, "RESOURCE\\WORLDS\\%s", m_modelFileName);
            LoadActions(m_actionsPath);

            payloadLength = payloadCursor.words[0];
            payloadCursor.words += 1;
            memcpy(m_soundName, payloadCursor.bytes, payloadLength);
            payloadCursor.bytes += payloadLength;
            strcpy(m_soundFileName, m_soundName);
            LoadSounds(m_soundFileName);

            int separatorIndex = (int)strlen(m_actionsPath) + 1;
            do
                --separatorIndex;
            while (separatorIndex >= 0 && m_actionsPath[separatorIndex] != '\\');
            char *fileName = &m_actionsPath[separatorIndex + 1];

            m_voiceType = (dword)-1;
            if (!_strcmpi(fileName, "devka1.idf") || !_strcmpi(fileName, "devka2.idf")
                || !_strcmpi(fileName, "devka3.idf"))
                m_voiceType = 1;
            if (!_strcmpi(fileName, "citizen1.idf") || !_strcmpi(fileName, "citizen2.idf")
                || !_strcmpi(fileName, "citizen3.idf") || !_strcmpi(fileName, "citizen4.idf")
                || !_strcmpi(fileName, "doc.idf"))
                m_voiceType = 0;
            if (!_strcmpi(fileName, "chicken.idf"))
                m_voiceType = 3;

            m_modelId = m_api->CreateEntityDefault("model", 2, 0);
            m_model = (ZOMBI_ENTITY_OBJ *)m_api->GetEntity(m_modelId);
            if (m_model)
            {
                m_api->ReleaseGeometryRecord(m_model->m_handle);
                m_modelHandle = m_api->LoadResourceByName(1, m_modelFileName);
                m_model->m_handle = m_modelHandle;
                m_model->m_flags = 0x813;
                m_model->unk_134 = m_meshService->GetBounds(reinterpret_cast<const float &>(m_model->m_handle),
                                                            PointerBitsToFloat(m_model->unk_11C),
                                                            PointerBitsToFloat(m_model->unk_110));
                m_model->unk_128[0] = 0.0f;
                m_model->unk_128[1] = 0.0f;
                m_model->unk_128[2] = 0.0f;
                m_model->x = 0.0f;
                m_model->y = 0.0f;
                m_model->z = 4.0f;
            }

            if (!_strcmpi(m_modelFileName + strlen(m_modelFileName) - 7, "_fk.cff"))
            {
                dword fakel2Id = m_api->CreateEntityDefault("fakel2", 2, 0);
                if ((int)fakel2Id >= 0)
                    m_api->Send_Message(0x0E, fakel2Id, (dword)-1, "l", m_modelId);
            }

            dword segmentCount = (dword)m_meshService->GetFrameCount(m_model->m_handle);
            m_sab1Count = 0;
            m_sab2Count = 0;
            for (int segmentIndex = 0; segmentIndex < (int)segmentCount; ++segmentIndex)
            {
                ZOMBI_SEGMENT *segment = (ZOMBI_SEGMENT *)m_meshService->GetTrack(
                    (dword)&m_segmentPoints, (dword)&m_segmentOther, m_model->m_handle, (dword)segmentIndex);
                memcpy(m_modelFileName, segment->m_name, 4);
                m_segmentPtr = (dword)segment;
                m_modelFileName[4] = 0;
                if (strcmp(m_modelFileName, "sab1") == 0)
                    m_sab1[m_sab1Count++] = segment;
                if (strcmp(m_modelFileName, "sab2") == 0)
                    m_sab2[m_sab2Count++] = (ZOMBI_SEGMENT *)m_segmentPtr;
            }

            m_animationHandle = m_modelHandle;
            m_meshService->ComputeAnimation(m_modelHandle, 0.0f);

            m_collisionTargetId = payloadCursor.words[0];
            payloadCursor.words += 1;
            m_payloadWord = payloadCursor.words[0];
            payloadCursor.words += 1;
            m_model->x = m_payloadFloat;
            m_payloadWord = payloadCursor.words[0];
            payloadCursor.words += 1;
            m_model->y = m_payloadFloat;
            m_payloadWord = payloadCursor.words[0];
            payloadCursor.words += 1;
            m_model->z = m_payloadFloat;
            m_payloadWord = payloadCursor.words[0];
            payloadCursor.words += 1;
            m_model->angle = m_payloadFloat;
            m_value[4] = m_model->angle;
            m_scriptMode = payloadCursor.words[0];
            unk_7C = payloadCursor.words[0];
            payloadCursor.words += 1;
            m_entityMode = payloadCursor.words[0];
            payloadCursor.words += 1;

            m_value[0] = m_model->x;
            m_value[1] = m_model->y;
            m_value[2] = m_model->z;

            m_canMove = 0;
            do
            {
                m_points[(signed char)m_canMove].x = m_value[0];
                m_points[(signed char)m_canMove].z = m_value[2];
                ++m_canMove;
            } while ((signed char)m_canMove < 15);

            m_meshService->ComputeAnimation(m_modelHandle, 1.0f);
            SetRingActions(1, -1, -1, -1);

            m_canMove = 1;
            m_modelReady = 1;
            m_frame = 0.0f;
            m_actionEnd = 0;

            m_api->Send_Message(0x0E, m_api->CreateEntityDefault("shadow", 4, 0), m_id, "ll", m_modelId,
                                m_collisionTargetId);
            m_accumulatedTime = 0;
            return 1;
        }

        case 0x0BD2:
            m_model->x = m_cachedX;
            m_model->z = m_cachedZ;
            m_pathPointIndex = m_cachedPathPoint;
            m_model->angle = m_cachedAngle;
            return 1;

        case 0x2381:
        {
            ZOMBI_VALUE pointXValue;
            ZOMBI_VALUE pointZValue;
            pointXValue.w = ((MESSAGE_CURSOR *)pData)->payload.word.word0;
            pointZValue.w = ((MESSAGE_CURSOR *)pData)->payload.word.word1;
            AddTrajectoryPoint(pointXValue.f, pointZValue.f);
            return 1;
        }

        case 0x2396:
            unk_23880 = 1;
            return 1;

        case 0x2397:
            if (m_entityMode == 0x0B)
                return 1;
            if (m_scriptMode == 0)
            {
                m_hasPointTarget = 1;
                m_talking = 0;
            }
            m_talking = 0;
            unk_23880 = 1;
            return 1;

        case 3:
            return 1;

        default:
            return 1;
    }
}

dword ZOMBI::ProcessMessage(dword msg, dword wParam, dword lParam)
{
    return 1;
}
