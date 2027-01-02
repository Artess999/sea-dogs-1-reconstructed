#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "MAN.h"
#include "message_cursor.h"

MAN::MAN()
{
    m_api = 0;
    m_meshService = 0;
    m_soundService = 0;
    m_extra = 0;
    m_gameInfo = 0;
    m_controls = 0;
    m_model = 0;
    m_actionNotifyTargetId = 0;
    m_actionEventParam = 0;
    m_actionEventFlag = 0;
    m_sab1Count = 0;
    m_sab2Count = 0;
    m_actionRingIndex = 0;
    m_modelReady = 0;
    m_visible = 0;
    m_modelFileName[0] = 0;
    m_soundName[0] = 0;
    m_soundFileName[0] = 0;
    m_actionsPath[0] = 0;
    memset(m_actions, 0, sizeof(m_actions));
    memset(m_sndNames, 0, sizeof(m_sndNames));
    memset(m_actionRing, 0, sizeof(m_actionRing));
}

dword MAN::f2(dword delta)
{
    return 1;
}

BOOL MAN::Init(void *api)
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

    m_extra = (VAPI *)m_api->GetCoreInterface(-1);
    if (!m_extra)
        return 0;

    m_controls = (KEY_TABLE *)m_extra->Send_Message(MSG_CORE_GET_CONTROLS, 5, 0, 0);
    if (!m_controls)
    {
        return 0;
    }

    m_gameInfo = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (!m_gameInfo)
        return 0;

    m_flags = 27;
    m_categoryFlags = 4;
    m_api->GetScreenSize(&m_screenWidth);
    m_api->SetWatcher(1, m_id, 2);

    m_stepPeriod = 30;
    m_visible = 0;
    unk_22C18 = 0;
    unk_22434 = 0;
    unk_2247C = 0;
    unk_22430 = 0;
    unk_22480 = 0;
    memset(m_actions, 0, sizeof(m_actions));
    int actionIndex = MAN_ACTION_STAND_ATTACK;
    m_actionId = (dword)m_actions[actionIndex].start_action;
    m_actionEnd = (dword)m_actions[actionIndex].end_action;
    m_accumulatedTime = 0;
    unk_22470 = 1;
    unk_22C1C = 0;
    m_turnRight = 0;
    m_turnLeft = 0;
    unk_22C28 = 0;
    unk_22C2C = 0;
    unk_22C30 = 0;
    unk_22C34 = 0;
    unk_22C38 = 0;
    unk_22C3C = 0;
    unk_22C40 = 0;
    m_visible = 0;
    unk_22C44 = 0;
    unk_22C14 = 0;
    m_runEnabled = 0;
    m_collisionBlocked = 0;
    m_walkBackLatched = 0;
    m_stepDelay = 0;
    m_angleOffset = 0.0f;
    unk_22E54 = 0.0f;
    unk_22E58 = 0.0f;
    m_stepRemainder = 0;
    unk_22CA4 = 0;
    m_forwardKeyDown = 0;
    m_lastLookDelta = 0;
    m_toolbarId = m_api->FindEntityByName("toolbarB", 0);

    for (int ringIndex = 0; ringIndex < (int)(MAN_ACTION_RING_CAPACITY); ++ringIndex)
        m_actionRing[ringIndex] = MAN_ACTION_STAND_CALM;

    m_actionEventFlag = 1;
    m_actionRingIndex = 0;
    unk_224DC = -1;
    unk_22C84 = 0;
    unk_22C1C = 0;
    unk_22C98 = 0;
    unk_22C9E = 0;
    m_walkForward = 0;
    unk_22CA0 = 0;
    m_walkBack = 0;
    unk_22CA2 = 0;
    unk_22CA3 = 0;
    unk_22D84 = 0;
    unk_22C9C = 0;
    m_remainingActions = 0;
    m_modelReady = 0;
    unk_22CB0 = 0;
    unk_22D80 = 0;
    m_updateTime = 0;
    unk_22D9C = (dword)-2;
    unk_22DA0 = (dword)-2;
    m_accumulatedTime = 0;
    m_controlsLocked = 0;
    m_scriptedRotation = 0;
    m_rotateLeftKey = 0;
    m_rotateRightKey = 0;
    m_autoTurnLeft = 0;
    m_isFakel2 = 0;
    m_idleTime = 0;
    return 1;
}

long MAN::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD messageHead = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR payloadCursor;
    payloadCursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
    int messageType = (int)messageHead.type;

    switch (messageType)
    {
        case MSG_NAVIGATOR_NO_PATH:
            return 1;
        case MSG_ENGINE_DEACTIVATE_INTERFACE:
            if (m_model)
            {
                m_model->m_dir.y = m_model->m_dir.y + 3.1415927f;
            }
            return 1;
        case MSG_MAN_SET_VISIBLE:
            m_visible = payloadCursor.PeekWord(0);
            return 1;
        case MSG_CHARACTER_CONFIGURE:
        {
            dword payloadLength = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            m_isFakel2 = 0;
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
            size_t actionsPathLength = strlen(m_actionsPath);
            if (actionsPathLength >= 4)
            {
                m_actionsPath[actionsPathLength - 4] = 0;
            }
            strncat(m_actionsPath, ".idf", sizeof(m_actionsPath) - strlen(m_actionsPath) - 1);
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
            LoadSnd(m_soundFileName);

            m_modelId = m_api->CreateEntityDefault("model", 2, 0);
            m_model = (GAME_ENTITY *)m_api->GetEntity(m_modelId);
            if (m_model)
            {
                m_api->ReleaseGeometryRecord(m_model->m_handle);
                m_modelHandle = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, m_modelFileName);
                m_model->m_handle = m_modelHandle;
                m_model->m_flags |= 0x802;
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
            if (modelFileNameLength >= 7 && _strcmpi(m_modelFileName + modelFileNameLength - 7, "_fk.cff") == 0)
            {
                m_isFakel2 = 1;
                dword fakel2Id = m_api->CreateEntityDefault("fakel2", 5, 0);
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
                m_currentSegment = segment;
                memcpy(m_modelFileName, segment->m_name, sizeof(segment->m_name));
                m_modelFileName[4] = 0;
                if (strcmp(m_modelFileName, "sab1") == 0 && m_sab1Count < MAN_SABER_GROUP_CAPACITY)
                {
                    m_sab1[m_sab1Count++] = segment;
                }
                if (strcmp(m_modelFileName, "sab2") == 0 && m_sab2Count < MAN_SABER_GROUP_CAPACITY)
                {
                    m_sab2[m_sab2Count++] = m_currentSegment;
                }
            }

            m_animationHandle = m_modelHandle;
            m_meshService->ComputeAnimation(m_modelHandle, 0.0f);

            m_collisionTargetId = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            m_payloadValue.dwordValue = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            m_model->m_pos.x = m_payloadValue.floatValue;
            m_payloadValue.dwordValue = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            m_model->m_pos.y = m_payloadValue.floatValue;
            m_payloadValue.dwordValue = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            m_model->m_pos.z = m_payloadValue.floatValue;
            m_payloadValue.dwordValue = payloadCursor.PeekWord(0);
            payloadCursor.SkipWords(1);
            dword payloadParam = payloadCursor.PeekWord(0);
            m_scriptMode = payloadParam;
            unk_7C = payloadParam;
            m_model->m_dir.y = m_payloadValue.floatValue;
            m_value[4] = m_model->m_dir.y;
            m_value[0] = m_model->m_pos.x;
            m_value[1] = m_model->m_pos.y;
            m_value[2] = m_model->m_pos.z;

            m_meshService->ComputeAnimation(m_modelHandle, 1.0f);

            m_actionRing[(m_actionRingIndex + 1) % 15] = MAN_ACTION_HI_1;
            m_actionId = 0;
            m_actionEnd = 0;
            m_modelReady = 1;

            int repeatCount = 30;
            do
            {
                m_api->Send_Message(MSG_CAM_TWN_SET_MAN_POSITION, m_api->FindEntityByName("cam_city", 0), 0, "ff",
                                    m_model->m_pos.x, m_model->m_pos.z);
            } while (--repeatCount);

            m_api->Send_Message(MSG_ENGINE_SET_DATA, m_api->CreateEntityDefault("shadow", 4, 0), m_id, "ll", m_modelId,
                                m_collisionTargetId);

            return 1;
        }
        case MSG_ENGINE_REFRESH_ENTITY:
            if (m_model)
            {
                m_model->m_pos.x = m_cachedX;
                m_model->m_pos.z = m_cachedZ;
                m_model->m_dir.y = m_cachedAngle;
            }
            return 1;
        case MSG_MAN_STOP:
            m_runEnabled = 0;
            m_walkForward = 0;
            return 1;
        case MSG_MAN_ROTATE_TO_ANGLE:
            m_rotationTarget = payloadCursor.PeekWord(0);
            m_rotationStep = 0.0f;
            if (m_model)
            {
                m_rotationStartAngle = m_model->m_dir.y;
            }
            m_controlsLocked = 1;
            m_scriptedRotation = 1;
            return 1;
        case MSG_CHARACTER_START_TALK:
            m_angleOffset = 0.0f;
            m_controlsLocked = 1;
            m_turnRight = 0;
            m_turnLeft = 0;
            m_forwardKeyDown = 0;
            break;
        case MSG_CHARACTER_STOP_TALK:
            m_angleOffset = 0.0f;
            m_controlsLocked = 0;
            return 1;
        default:
            break;
    }
    return 1;
}

long MAN::ProcessMessage(dword msg, dword wParam, dword lParam)
{
    float fade;
    m_api->GetSetTimeScale(-1.0f, &fade);
    if (fade == 0.0)
        return 0;

    switch (msg)
    {
        case WM_KEYDOWN:
        {
            if (!m_controls)
            {
                break;
            }
            switch (m_controls->Find(MAN_CONTROL_GROUP_MAN, (int)wParam))
            {
                case MAN_CONTROL_SLOT_ACTION:
                    m_api->Send_Message(MSG_LAND_SECTOR_INTERACT, m_api->FindEntityByName("land_sector", 0), 0, 0, 0);
                    break;
                case MAN_CONTROL_SLOT_RUN:
                    m_idleTime = 0;
                    m_runEnabled = 1;
                    break;
                case MAN_CONTROL_SLOT_TURN_LEFT:
                    if (m_model)
                    {
                        m_model->m_dir.y -= 0.062831856f;
                    }
                    m_idleTime = 0;
                    m_rotateRightKey = 0;
                    m_rotateLeftKey = 1;
                    break;
                case MAN_CONTROL_SLOT_TURN_RIGHT:
                    if (m_model)
                    {
                        m_model->m_dir.y += 0.062831856f;
                    }
                    m_idleTime = 0;
                    m_rotateLeftKey = 0;
                    m_rotateRightKey = 1;
                    break;
                case MAN_CONTROL_SLOT_FORWARD:
                    m_idleTime = 0;
                    if (!m_controlsLocked)
                        m_walkForward = 1;
                    m_forwardKeyDown = 1;
                    break;
                case MAN_CONTROL_SLOT_BACK:
                    m_idleTime = 0;
                    if (!m_controlsLocked)
                    {
                        m_walkBack = 1;
                        m_walkBackLatched = 1;
                    }
                    break;
            }
            break;
        }
        case WM_KEYUP:
        {
            if (!m_controls)
            {
                break;
            }
            switch (m_controls->Find(MAN_CONTROL_GROUP_MAN, (int)wParam))
            {
                case MAN_CONTROL_SLOT_FORWARD:
                    m_walkForward = 0;
                    m_forwardKeyDown = 0;
                    break;
                case MAN_CONTROL_SLOT_BACK:
                    m_walkBack = 0;
                    m_walkBackLatched = 0;
                    break;
                case MAN_CONTROL_SLOT_RUN:
                    m_stepDelay = 0;
                    m_runEnabled = 0;
                    break;
            }
            break;
        }
        case WM_MOUSEMOVE:
        {
            if (!m_controlsLocked)
            {
                int mouseX = (int)(lParam & 0xFFFF);
                int mouseY = (int)(lParam >> 16);
                m_mouseX = (float)mouseX;
                m_mouseY = (float)mouseY;

                int cursorPoint[2];
                m_api->GetCursorState(cursorPoint);
                m_cursorX = (float)cursorPoint[0];
                m_cursorY = (float)cursorPoint[1];
                m_lookDeltaX = (m_mouseX - m_cursorX) * 0.0015f;
                m_lookDeltaY = (m_mouseY - m_cursorY) * 0.0015f;

                if (m_gameInfo)
                {
                    if (m_gameInfo->languageMask & 1)
                    {
                        m_lookDeltaX = -m_lookDeltaX;
                    }
                    if (m_gameInfo->languageMask & 2)
                    {
                        m_lookDeltaY = -m_lookDeltaY;
                    }
                }

                m_lastLookDelta = m_lookDeltaX;
                if (m_model)
                {
                    m_model->m_dir.y += m_lookDeltaX;
                }
            }

            m_rotateLeftKey = 0;
            m_rotateRightKey = 0;
            if (m_lookDeltaX != 0.0f && m_lookDeltaY != 0.0f)
                m_idleTime = 0;
            if (m_lookDeltaX > 0.1f)
                m_rotateLeftKey = 1;
            if (m_lookDeltaX < -0.1f)
                m_rotateRightKey = 1;
            break;
        }
    }
    return 1;
}
