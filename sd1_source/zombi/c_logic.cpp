#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ZOMBI.h"

ZOMBI::ZOMBI()
{
    m_api = 0;
    m_meshService = 0;
    m_soundService = 0;
    m_model = 0;
    m_actionNotifyTargetId = 0;
    m_avoidDirection = 0;
    m_sab1Count = 0;
    m_sab2Count = 0;
    m_actionRingIndex = 0;
    m_modelReady = 0;
    m_modelFileName[0] = 0;
    m_soundName[0] = 0;
    m_soundFileName[0] = 0;
    m_actionsPath[0] = 0;
    memset(m_actions, 0, sizeof(m_actions));
    memset(m_sndNames, 0, sizeof(m_sndNames));
    memset(m_actionRing, 0, sizeof(m_actionRing));
}

ZOMBI::~ZOMBI()
{
}

BOOL ZOMBI::Init(void *api)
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
    m_categoryFlags = 4;
    m_api->GetScreenSize(&m_screenWidth);
    m_api->SetWatcher(1, m_id, 2);

    memset(m_actions, 0, sizeof(m_actions));
    m_avoidDirection = 0;
    unk_22CE8 = 0;
    m_pathPointIndex = 0;
    unk_2246C = 0;
    m_pointCount = 0;
    unk_22470 = 0;
    m_frame = m_actions[MAN_ACTION_STAND_ATTACK].start_action;
    dword actionEnd = (dword)m_actions[MAN_ACTION_STAND_ATTACK].end_action;
    m_accumulatedTime = 0;
    m_actionEnd = actionEnd;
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

    for (int ringIndex = 0; ringIndex < (int)(ZOMBI_ACTION_RING_CAPACITY); ++ringIndex)
        m_actionRing[ringIndex] = MAN_ACTION_STAND_CALM;

    m_actionRingIndex = 0;
    unk_224BC = -1;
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
    m_actionRequestPending = 0;
    m_actionState = 0;
    m_attackPending = 0;
    unk_23880 = 0;
    unk_2388C = 0;
    m_stepPeriodOffset = 1;
    m_noIdleSound = 0;
    return 1;
}

#include "message_cursor.h"

long ZOMBI::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR payloadCursor;
    payloadCursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch ((int)messageHead.type)
    {
        case MSG_ZOMBI_ALERT:
        {
            int zombieId = (int)m_api->FindEntityByName("zombi", 0);
            while (zombieId >= 0)
            {
                if (zombieId != (int)m_id)
                {
                    GAME_ENTITY *zombie = (GAME_ENTITY *)m_api->GetEntity(zombieId);
                    if (zombie && CalcDistance(m_value[0], m_value[2], zombie->m_pos.x, zombie->m_pos.z) < 1.7f)
                    {
                        m_api->Send_Message(MSG_ZOMBI_NOTIFY, zombieId, 0, 0);
                    }
                }
                zombieId = (int)m_api->SelectNextEntity();
            }
            break;
        }

        case MSG_CHARACTER_START_TALK:
        {
            if (m_entityMode == 0x0B)
                break;
            m_eventEntityId = payloadCursor.PeekWord(0);
            if (m_eventEntityId != m_api->FindEntityByName("man", 0))
            {
                if (m_talking)
                {
                    if (m_eventEntityId != m_api->FindEntityByName("man", 0))
                        m_api->Send_Message(MSG_ZOMBI_NOTIFY, m_eventEntityId, 0, "l", 0);
                }
            }
            if (!m_model)
            {
                break;
            }
            m_targetX = (float)(sin(m_model->m_dir.y) * 0.5) + m_model->m_pos.x;
            m_trackingEntity = 1;
            m_talking = 1;
            m_targetEntityId = m_eventEntityId;
            m_targetZ = (float)(cos(m_model->m_dir.y) * 0.5) + m_model->m_pos.z;
            break;
        }

        case MSG_CHARACTER_CONFIGURE:
        {
            m_stepPeriodOffset = (dword)(rand() % 5 - 5);
            dword payloadLength = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            dword modelNameLength = payloadLength;
            if (modelNameLength >= sizeof(m_modelFileName))
            {
                modelNameLength = sizeof(m_modelFileName) - 1;
            }
            memcpy(m_modelFileName, payloadCursor.PeekBytes(), modelNameLength);
            m_modelFileName[modelNameLength] = 0;
            payloadCursor.SkipBytes(payloadLength);

            _snprintf(m_actionsPath, sizeof(m_actionsPath), "RESOURCE\\WORLDS\\%s", m_modelFileName);
            m_actionsPath[sizeof(m_actionsPath) - 1] = 0;
            LoadActions(m_actionsPath);

            payloadLength = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            dword soundNameLength = payloadLength;
            if (soundNameLength >= sizeof(m_soundName))
            {
                soundNameLength = sizeof(m_soundName) - 1;
            }
            memcpy(m_soundName, payloadCursor.PeekBytes(), soundNameLength);
            m_soundName[soundNameLength] = 0;
            payloadCursor.SkipBytes(payloadLength);
            strncpy(m_soundFileName, m_soundName, sizeof(m_soundFileName) - 1);
            m_soundFileName[sizeof(m_soundFileName) - 1] = 0;
            LoadSounds(m_soundFileName);

            int separatorIndex = (int)strlen(m_actionsPath) + 1;
            int currentIndex;
            do
            {
                currentIndex = separatorIndex - 1;
                separatorIndex = currentIndex;
            } while (currentIndex >= 0 && m_actionsPath[currentIndex] != '\\');
            ++separatorIndex;
            m_voiceType = -1;
            char *fileName = &m_actionsPath[separatorIndex];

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
            m_model = (GAME_ENTITY *)m_api->GetEntity(m_modelId);
            if (m_model)
            {
                m_api->ReleaseGeometryRecord(m_model->m_handle);
                m_modelHandle = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, m_modelFileName);
                m_model->m_handle = m_modelHandle;
                m_model->m_flags = 0x813;
                m_model->m_radius =
                    m_meshService->GetBounds(m_model->m_handle, m_model->m_boundsB.v, m_model->m_boundsA.v);
                memset(&m_model->unk_128, 0, sizeof(m_model->unk_128));
                m_model->m_pos.x = 0.0f;
                m_model->m_pos.y = 0.0f;
                m_model->m_pos.z = 4.0f;
            }

            if (!m_model)
            {
                break;
            }

            size_t modelFileNameLength = strlen(m_modelFileName);
            if (modelFileNameLength >= 7 && !_strcmpi(m_modelFileName + modelFileNameLength - 7, "_fk.cff"))
            {
                dword fakel2Id = m_api->CreateEntityDefault("fakel2", 2, 0);
                if ((int)fakel2Id >= 0)
                    m_api->Send_Message(MSG_ENGINE_SET_DATA, fakel2Id, -1, "l", m_modelId);
            }

            dword segmentCount = (dword)m_meshService->GetFrameCount(m_model->m_handle);
            m_sab1Count = 0;
            m_sab2Count = 0;
            for (int segmentIndex = 0; segmentIndex < (int)segmentCount; ++segmentIndex)
            {
                GeometryGroup *segment = (GeometryGroup *)m_meshService->GetTrack(
                    (dword)&m_vertexData, (dword)&m_triangleData, m_model->m_handle, (dword)segmentIndex);
                if (!segment)
                {
                    continue;
                }
                memcpy(m_modelFileName, segment->m_name, sizeof(segment->m_name));
                m_segmentPtr = (dword)segment;
                m_modelFileName[4] = 0;
                if (strcmp(m_modelFileName, "sab1") == 0 && m_sab1Count < ZOMBI_SABER_GROUP_CAPACITY)
                {
                    m_sab1[m_sab1Count++] = segment;
                }
                if (strcmp(m_modelFileName, "sab2") == 0 && m_sab2Count < ZOMBI_SABER_GROUP_CAPACITY)
                {
                    m_sab2[m_sab2Count++] = (GeometryGroup *)m_segmentPtr;
                }
            }

            m_animationHandle = m_modelHandle;
            m_meshService->ComputeAnimation(m_modelHandle, 0.0f);

            m_collisionTargetId = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            m_payloadWord = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            m_model->m_pos.x = m_payloadFloat;
            m_payloadWord = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            m_model->m_pos.y = m_payloadFloat;
            m_payloadWord = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            m_model->m_pos.z = m_payloadFloat;
            m_payloadWord = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            m_model->m_dir.y = m_payloadFloat;
            m_value[4] = m_model->m_dir.y;
            m_scriptMode = payloadCursor.PeekWord(0);
            unk_7C = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            m_entityMode = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);

            m_value[0] = m_model->m_pos.x;
            m_value[1] = m_model->m_pos.y;
            m_value[2] = m_model->m_pos.z;

            m_canMove = 0;
            do
            {
                m_points[(signed char)m_canMove].x = m_value[0];
                m_points[(signed char)m_canMove].z = m_value[2];
                ++m_canMove;
            } while ((signed char)m_canMove < 15);

            m_meshService->ComputeAnimation(m_modelHandle, 1.0f);
            SetRingActions(MAN_ACTION_STAND_CALM, -1, -1, -1);

            m_canMove = 1;
            m_modelReady = 1;
            m_frame = 0.0f;
            m_actionEnd = 0;

            m_api->Send_Message(MSG_ENGINE_SET_DATA, m_api->CreateEntityDefault("shadow", 4, 0), m_id, "ll", m_modelId,
                                m_collisionTargetId);
            m_accumulatedTime = 0;
            break;
        }

        case MSG_ENGINE_REFRESH_ENTITY:
            if (m_model)
            {
                m_model->m_pos.x = m_cachedX;
                m_model->m_pos.z = m_cachedZ;
                m_model->m_dir.y = m_cachedAngle;
            }
            m_pathPointIndex = m_cachedPathPoint;
            break;

        case MSG_CHARACTER_ADD_WAYPOINT:
        {
            ZOMBI_VALUE pointXValue;
            ZOMBI_VALUE pointZValue;
            pointXValue.dwordValue = payloadCursor.PeekWord(0);
            pointZValue.dwordValue = payloadCursor.PeekWord(1);
            AddTrajectoryPoint(pointXValue.floatValue, pointZValue.floatValue);
            break;
        }

        case MSG_ZOMBI_NOTIFY:
            unk_23880 = 1;
            break;

        case MSG_CHARACTER_STOP_TALK:
            if (m_entityMode == 0x0B)
                break;
            if (m_scriptMode == 0)
            {
                m_hasPointTarget = 1;
                m_talking = 0;
            }
            m_talking = 0;
            unk_23880 = 1;
            break;

        case MSG_NAVIGATOR_NO_PATH:
            goto done;

        default:
            break;
    }
done:
    return 1;
}

long ZOMBI::ProcessMessage(dword msg, dword wParam, dword lParam)
{
    return 1;
}
