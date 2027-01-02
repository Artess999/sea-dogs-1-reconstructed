#include "Boarding.h"

static const char g_traceBoardingInitPlayers[] = "CBoarding::Init(PLAYER * RealPlayer, PLAYER * RivalPlayer)";

static inline void InitActorState(CActorController *actor, byte stopped)
{
    if (actor->m_health > 0.0f)
        actor->m_stopped = stopped;
}

byte CBoarding::Init(PLAYER *RealPlayer, PLAYER *RivalPlayer)
{
    try
    {
        BRD_PREDEF_MANS_POSITION mansPos;
        char leftName[MAX_PATH];
        GAME_ENTITY *currentNode;
        ENGINE_CAMERA_RECORD cameraDesc;
        GAME_ENTITY *lightEnt;
        float highestCrew;
        float rivalPower;
        char rightName[MAX_PATH];
        float realPower;
        float minCrew;
        LAYER_DATA *layerPtr;

        m_rival = RivalPlayer;
        if (!RealPlayer || !RivalPlayer)
        {
            m_rival = 0;
            m_introTimer = 2000;
            return 1;
        }
        if (!RivalPlayer->m_ship.m_crewCur || !RealPlayer->m_ship.m_crewCur)
        {
            m_playerWon = RealPlayer->m_ship.m_crewCur != 0;
            m_introTimer = 2000;
            return 1;
        }

        m_api->SetLayerFlags(m_api->GetLayerId(), 1);
        if (m_api)
        {
            if (!LoadDecoration(RealPlayer, RivalPlayer, &mansPos))
                return 0;
        }
        else
            return 0;

        currentNode = (GAME_ENTITY *)m_api->GetEntity(m_modelId);
        if (currentNode)
            currentNode->m_flags |= 0x400;

        m_modelLeft = LoadMan(RealPlayer, leftName);
        if (m_modelLeft < 0)
            return 0;
        m_modelRight = LoadMan(RivalPlayer, rightName);
        if (m_modelRight < 0)
            return 0;

        m_api->GetScreenSize(&m_screenW);

        memset(&cameraDesc, 0, sizeof(cameraDesc));
        cameraDesc.m_flags = 5;
        cameraDesc.m_rect.left = 0;
        cameraDesc.m_rect.top = 0;
        cameraDesc.m_rect.right = (dword)m_screenW;
        cameraDesc.m_rect.bottom = (dword)m_screenH;
        cameraDesc.m_entityA = (dword)m_id;
        cameraDesc.m_entityB = -1;
        m_viewId = m_api->AddCamera(&cameraDesc);
        m_api->SetupCursor(2, 0);
        m_api->SetWatcher(1, m_id, 0);
        m_camera.SetAngles(0.7f, 2.97f);

        currentNode = (GAME_ENTITY *)m_api->GetEntity(m_modelLeft);
        if (!currentNode)
            return 0;
        currentNode->m_flags |= 0x800;
        m_hookLeft = new CBOARDING_HOOK(currentNode, m_api, m_renderService);

        currentNode = (GAME_ENTITY *)m_api->GetEntity(m_modelRight);
        if (!currentNode)
            return 0;
        currentNode->m_flags |= 0x800;
        m_hookRight = new CBOARDING_HOOK(currentNode, m_api, m_renderService);

        if (!m_hookLeft || !m_hookRight)
            return 0;

        m_hookLeft->SetPosition(mansPos.m_leftPos.x, mansPos.m_leftPos.y, mansPos.m_leftPos.z);
        m_hookLeft->SetRotation(mansPos.m_leftRot.x, mansPos.m_leftRot.y, mansPos.m_leftRot.z);
        m_hookRight->SetPosition(mansPos.m_rightPos.x, mansPos.m_rightPos.y, mansPos.m_rightPos.z);
        m_hookRight->SetRotation(mansPos.m_rightRot.x, mansPos.m_rightRot.y, mansPos.m_rightRot.z);

        m_texShadow1 = m_api->CreateEntityDefault("shadow", 0, 0);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_texShadow1, 0, "l", m_modelLeft);
        m_texShadow2 = m_api->CreateEntityDefault("shadow", 0, 0);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_texShadow2, 0, "l", m_modelRight);

        m_hudLeft.Setup(m_api, m_renderService, RealPlayer, 10.0f, (float)(m_screenH - 10) - 64.0f, 1);
        m_hudLeft.SetPosition(10.0f, 10.0f);
        m_hudRight.Setup(m_api, m_renderService, RivalPlayer, (float)m_screenW - 256.0f - 10.0f,
                         (float)(m_screenH - 10) - 64.0f, 0);
        m_hudRight.SetPosition((float)m_screenW - 64.0f - 10.0f, 10.0f);

        m_actorLeft = new CBOARDING_PLAYER(m_hookLeft, RealPlayer, &m_hudLeft);
        m_actorRight = new CBOARDING_FIGHTER(m_hookRight, RivalPlayer, &m_hudRight);

        highestCrew = (float)RealPlayer->m_ship.m_crewCur;
        minCrew = (float)RealPlayer->m_ship.m_crewCur;
        if (highestCrew < (float)RivalPlayer->m_ship.m_crewCur)
            highestCrew = (float)RivalPlayer->m_ship.m_crewCur;
        if (minCrew > (float)RivalPlayer->m_ship.m_crewCur)
            minCrew = (float)RivalPlayer->m_ship.m_crewCur;

        LoadActions(leftName, m_actorLeft);
        LoadActions(rightName, m_actorRight);

        InitActorState(m_actorLeft, 0);
        InitActorState(m_actorRight, 1);

        m_actorLeft->SetOpponent(m_actorRight);
        m_actorRight->SetOpponent(m_actorLeft);
        m_hookLeft->ToggleSwords(0);
        m_hookRight->ToggleSwords(0);

        rivalPower = (float)(RivalPlayer->GetStat(6) + 1) * (float)RivalPlayer->m_ship.m_crewCur;
        realPower = (float)(RealPlayer->GetStat(6) + 1) * (float)RealPlayer->m_ship.m_crewCur;
        if (rivalPower < 1.0f)
            rivalPower = 1.0f;
        if (realPower < 1.0f)
            realPower = 1.0f;
        m_ratio = (int)((float)RivalPlayer->m_ship.m_hullMax * rivalPower / realPower);

        m_texBlood = m_api->CreateEntityDefault("blood", 16, 0);

        layerPtr = (LAYER_DATA *)m_renderService->GetLayerData();
        if (layerPtr)
        {
            memcpy(&m_viewSave, layerPtr, sizeof(m_viewSave));
            if (!m_fort)
            {
                layerPtr->m_unk_00 = 0;
                layerPtr->m_depthAlphaScale = 0.0f;
                layerPtr->m_lightScale = 1.0f;
                layerPtr->m_lightColor.x = 0.6f;
                layerPtr->m_lightColor.y = 0.6f;
                layerPtr->m_lightColor.z = 0.6f;
                if (layerPtr->m_alphaRamp)
                    m_savedViewChar = *layerPtr->m_alphaRamp;
            }
            else
            {
                layerPtr->m_unk_00 = 0;
                layerPtr->m_lightScale = 1.0f;
                layerPtr->m_lightColor.x = 0.6f;
                layerPtr->m_lightColor.y = 0.6f;
                layerPtr->m_lightColor.z = 0.6f;
                if (layerPtr->m_alphaRamp)
                    m_savedViewChar = *layerPtr->m_alphaRamp;
            }
        }

        if (m_fort)
        {
            if (RealPlayer->m_date.m_time.m_hour > 0x15 || RealPlayer->m_date.m_time.m_hour < 5)
            {
                if (layerPtr)
                {
                    layerPtr->m_lightColor.x = 0.2f;
                    layerPtr->m_lightColor.y = 0.2f;
                    layerPtr->m_lightColor.z = 0.3f;
                    m_texLight = m_api->CreateEntityDefault("make_light", 10, 0);
                    lightEnt = (GAME_ENTITY *)m_api->GetEntity(m_modelId);
                    if (lightEnt && lightEnt->m_handle >= 0)
                        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_texLight, 0, "l",
                                                      lightEnt->m_handle);
                }
                m_light1 = CreateLight(CVECTOR(0.0f, 5.0f, -4.2f), CVECTOR(0.25f, 0.25f, 1.0f), 2, 2.5f, 1.0f);
                m_light2 = CreateLight(CVECTOR(0.4f, 1.0f, 0.4f), CVECTOR(1.0f, 0.4f, 0.1f), 2, 0.3f, 0.0f);
                m_lightObj = (BRD_LIGHT *)m_renderService->GetLight((dword)m_light2);
                m_lightScale = 0.08f;
            }
            else
            {
                m_light1 = CreateLight(CVECTOR(0.0f, 5.0f, -4.2f), CVECTOR(1.0f, 1.0f, 0.4f), 2, 4.0f, 2.0f);
                m_light2 = CreateLight(CVECTOR(1.0f, 1.0f, 1.0f), CVECTOR(0.7f, 0.9f, 1.0f), 2, 2.0f, 1.0f);
            }
        }
        else if (RealPlayer->m_date.m_time.m_hour > 0x15 || RealPlayer->m_date.m_time.m_hour < 5)
        {
            m_light1 = CreateLight(CVECTOR(0.0f, 0.8f, -1.2f), CVECTOR(1.0f, 0.9f, 0.4f), 2, 0.8f, 1.0f);
            m_light2 = CreateLight(CVECTOR(0.4f, 0.7f, -1.0f), CVECTOR(1.0f, 0.7f, 0.1f), 2, 0.0f, 3.0f);
            m_lightScale = 0.1f;
            m_lightObj = (BRD_LIGHT *)m_renderService->GetLight((dword)m_light2);
        }
        else
        {
            m_light1 = CreateLight(CVECTOR(0.0f, 0.7f, -1.3f), CVECTOR(0.8f, 1.0f, 1.0f), 2, 0.8f, 1.0f);
            m_light2 = CreateLight(CVECTOR(0.0f, 0.9f, -3.0f), CVECTOR(1.0f, 1.0f, 0.9f), 2, 0.3f, 1.0f);
        }

        m_renderService->ResetLayerLights();
        m_introTimer = -1;
        m_ended = 0;
        m_api->MoveEntityToEdge(m_id, 1);
        m_actorLeft->StartAction(BRD_ACTION_PAUSE_1, 0.0f, 0.4f, 0);
        m_actorRight->StartAction(BRD_ACTION_PAUSE_1, 0.0f, 0.4f, 0);
        m_hookLeft->ToggleSwords(1);
        m_hookRight->ToggleSwords(1);
        m_actorLeft->Advance(0.0099999998f);
        m_actorRight->Advance(0.0099999998f);
        m_actorLeft->PlayHook();
        m_actorRight->PlayHook();
        return 1;
    }
    catch (int exceptionCode)
    {
        g_logObject->AppendTrace((void *)exceptionCode);
        g_logObject->AppendTrace((void *)g_traceBoardingInitPlayers);
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)g_traceBoardingInitPlayers);
        throw;
    }
}
