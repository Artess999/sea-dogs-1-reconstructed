#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Boarding.h"
#include "message_cursor.h"

// ---------------------------------------------------------------------------
// CBoarding construction / destruction
// ---------------------------------------------------------------------------

CBoarding::CBoarding() : m_camera(&m_values.m_orbit)
{
    m_started = 0;

    m_texBlood = (dword)-1;
    m_modelId = -1;
    m_modelLeft = -1;
    m_modelRight = -1;
    m_light1 = -1;
    m_light2 = -1;
    m_texLight = (dword)-1;
    m_texShader = (dword)-1;

    m_startTimer = 3000;
    g_boarding = this;
    m_battleTimeLeft = 1;

    m_api = 0;
    m_actorLeft = 0;
    m_actorRight = 0;
    m_hookLeft = 0;
    m_hookRight = 0;
    m_lightObj = 0;
    m_battleOn = 0;
    m_rival = 0;
    m_ended = 0;
    m_restoreView = 0;
    m_introTimer = 0;
    m_fort = 0;
    m_lightTimer = 0;
    m_movieStarted = 0;
    m_movieAction[0] = 0;
    m_endAction[0] = 0;
    m_hitActor = 0;
    m_totalTime = 0.0f;
    m_hitTimer = 0;

    m_hitEnabled = 1;
}

CBoarding::~CBoarding()
{
    Release();
}

// ---------------------------------------------------------------------------
// CBoarding_BASE overrides
// ---------------------------------------------------------------------------

dword CBoarding::Init(void *_api)
{
    m_api = (VAPI *)_api;
    if (!_api)
        return 0;
    g_logObject = (LOG *)m_api->GetLog();
    try
    {
        m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (!m_renderService)
            return 0;
        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        m_flags = 0x11;
        srand(timeGetTime() ^ (dword)this);
        for (int i = timeGetTime() % 0xE7; i > 0; --i)
            rand();
        void *dispatch = m_api->GetCoreInterface(-1);
        m_keyTable = (CBOARDING_KEY_TABLE *)(VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, 0xBD4, 5, 0, (char *)0);
        return 1;
    }
    catch (int e)
    {
        g_logObject->AppendTrace((void *)e);
        g_logObject->AppendTrace((void *)"CBoarding::Init(void * _api)");
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::Init(void * _api)");
        throw;
    }
}

dword CBoarding::ProcessMessage(LPBYTE data)
{
    try
    {
        MESSAGE_HEAD *head = (MESSAGE_HEAD *)data;
        data = (LPBYTE) & ((MESSAGE_CURSOR *)data)->payload;
        if (head->type == 0x7D1 && ((MESSAGE_PAYLOAD_WORD *)data)->word0 != (dword)m_realPlayer)
        {
            byte initialized = Init((PLAYER *)m_realPlayer, (PLAYER *)((MESSAGE_PAYLOAD_WORD *)data)->word0);
            if (!initialized)
                Release();
            return initialized;
        }
        return 0;
    }
    catch (int e)
    {
        g_logObject->AppendTrace((void *)e);
        g_logObject->AppendTrace((void *)"CBoarding::ProcessMessage(LPBYTE data)");
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::ProcessMessage(LPBYTE data)");
        throw;
    }
}

dword CBoarding::ProcessMessage(dword Msg, dword wParam, dword lParam)
{
    try
    {
        switch (Msg)
        {
            case 0x100:
                if (!m_battleOn)
                {
                    int key = m_keyTable->Find(2, (int)wParam);
                    m_actorLeft->OnKeyDown(key);
                    m_actorRight->OnKeyDown(key);
                }
                break;
            case 0x101:
                if (m_battleOn)
                {
                    if ((wParam == 0x20 || wParam == 0x0D) && m_endKeyDelay <= 0)
                        m_battleTimeLeft = 0;
                }
                else
                {
                    int key = m_keyTable->Find(2, (int)wParam);
                    m_actorLeft->OnKeyUp(key);
                    m_actorRight->OnKeyUp(key);
                }
                break;
            case 0x200:
                if (!m_battleOn)
                {
                    BRD_POINT pt;
                    m_api->GetCursorState(&pt);
                    int mouseY = (int)(lParam >> 16) - pt.y;
                    float mouseYDelta = (float)mouseY;
                    int mouseX = WordToInt(lParam) - pt.x;
                    float mouseXDelta = (float)mouseX;
                    m_camera.AddDelta(mouseXDelta, mouseYDelta);
                }
                break;
        }
        return 0;
    }
    catch (int e)
    {
        g_logObject->AppendTrace((void *)e);
        g_logObject->AppendTrace((void *)"CBoarding::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)");
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)");
        throw;
    }
}

long CBoarding::Realize(dword DeltaTime, long viewport_code)
{
    try
    {
        if (m_introTimer < 0 && m_battleTimeLeft && m_actorLeft && m_actorRight)
        {
            m_hudLeft.Draw();
            m_hudRight.Draw();
        }
        return 0;
    }
    catch (int e)
    {
        g_logObject->AppendTrace((void *)e);
        g_logObject->AppendTrace((void *)"CBoarding::Realize(DWORD DeltaTime,long viewport_code)");
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::Realize(DWORD DeltaTime,long viewport_code)");
        throw;
    }
}

dword CBoarding::Execute(dword DeltaTime)
{
    try
    {
        float rawDelta = (float)DeltaTime;
        float seconds = (float)DeltaTime * 0.001f;
        m_totalTime = seconds + m_totalTime;

        if (m_introTimer >= 0)
        {
            int timer = m_introTimer + (int)DeltaTime;
            m_introTimer = timer;
            if (timer > 2000)
            {
                m_introTimer = -1;
                EndBoarding();
            }
        }

        if (!m_ended && m_rival)
        {
            if (!m_movieStarted)
            {
                PlayMovie(m_movieAction);
                m_movieAction[0] = 0;
                m_movieStarted = 1;
            }
            else
            {
                if (m_battleOn)
                {
                    if (m_endKeyDelay > 0)
                        m_endKeyDelay -= (int)DeltaTime;
                    if (m_orbitSpeed >= 1.0f)
                    {
                        m_orbitSpeed = 1.0f;
                    }
                    else
                    {
                        if (m_playerWon)
                            m_orbitSpeed = rawDelta * 0.001f + m_orbitSpeed;
                        else
                            m_orbitSpeed = rawDelta * 0.000099999997f + m_orbitSpeed;
                    }

                    float speed = m_playerWon ? 3.0f : 1.0f;
                    float orbitStep = rawDelta * speed * m_orbitSpeed;
                    float dx = m_cameraDirection ? orbitStep * -0.2f : orbitStep * 0.2f;
                    float dy = orbitStep * 0.0099999998f;
                    m_camera.AddDelta(dx, dy);
                    m_battleTimeLeft -= (int)DeltaTime;
                    if (m_battleTimeLeft < 0)
                        EndBoarding();

                    if (m_lightObj)
                    {
                        m_lightTimer += (int)DeltaTime;
                        if (m_lightTimer > 50)
                        {
                            m_lightObj->unk_18 = 0x3F800000;
                            m_lightObj->unk_18 = 0;
                            int randomValue = rand();
                            float lightOffset = (float)randomValue * m_lightScale * 0.000030518509f;
                            lightOffset = lightOffset - m_lightObj->intensity;
                            float lightLimit = (float)m_lightTimer * m_lightScale * 0.001f;
                            if (lightOffset > lightLimit)
                                lightOffset = lightLimit;
                            if (lightOffset < -lightLimit)
                                lightOffset = -lightLimit;
                            m_lightObj->intensity = lightOffset + m_lightObj->intensity;
                            m_lightTimer = 0;
                        }
                    }

                    if (m_startTimer >= 0)
                    {
                        m_startTimer -= (int)DeltaTime;
                    }
                    else if (!m_started)
                    {
                        if (m_actorLeft->m_health > 0.0f)
                            m_actorLeft->m_stopped = 0;
                        if (m_actorRight->m_health > 0.0f)
                            m_actorRight->m_stopped = 0;
                        m_started = 1;
                    }

                    if (m_actorLeft && m_actorRight)
                    {
                        float remaining = seconds;
                        while (remaining > 0.0049999999f)
                        {
                            m_actorRight->Advance(0.0049999999f);
                            m_actorLeft->Advance(0.0049999999f);
                            remaining -= 0.0049999999f;
                        }
                        if (remaining > 0.0f)
                        {
                            m_actorRight->Advance(remaining);
                            m_actorLeft->Advance(remaining);
                        }
                        m_actorRight->PlayHook();
                        m_actorLeft->PlayHook();

                        if (m_hitEnabled)
                        {
                            if (m_hitTimer > 0)
                            {
                                m_hitTimer -= (int)DeltaTime;
                            }
                            else
                            {
                                m_hitTimer += 500;
                                float rightDmg = m_actorRight->CalcDamage();
                                float leftPower = m_actorLeft->m_health;
                                if (leftPower <= 0.5f)
                                {
                                    if (m_actorRight->m_health > 0.5f)
                                    {
                                        float leftDmg = m_actorLeft->CalcDamage();
                                        float rightPower = m_actorRight->m_health;
                                        if (rightPower < 0.25f && leftDmg * 10.0f > rightPower
                                            && m_actorRight->m_lastDamage < 0.40000001f
                                            && HitCheck(leftPower, leftDmg, rightPower))
                                        {
                                            m_hitActor = m_actorRight;
                                            m_actorRight->m_energyLevel = 10.0f;
                                            m_hitEnabled = 0;
                                        }
                                    }
                                }
                                else
                                {
                                    float leftVal = m_actorLeft->m_health;
                                    if (leftVal < 0.25f && rightDmg * 10.0f > leftVal
                                        && m_actorLeft->m_lastDamage < 0.40000001f
                                        && HitCheck(leftPower, rightDmg, leftVal))
                                    {
                                        m_hitActor = m_actorLeft;
                                        m_actorLeft->m_energyLevel = 10.0f;
                                        m_hitEnabled = 0;
                                    }
                                }
                            }
                        }
                    }

                    if (m_hitActor)
                    {
                        float stay = 3.0f - m_hitActor->m_attackSkill;
                        if (stay < 1.0f)
                            stay = 1.0f;
                        float value = m_hitActor->m_energyLevel - stay * seconds * 0.1f;
                        m_hitActor->m_energyLevel = value;
                        if (value < 0.5f)
                            m_hitActor->m_energyLevel = 0.5f;
                    }
                }
            }
        }

        if (seconds < 0.0099999998f)
            seconds = 0.0099999998f;
        m_camera.Update(seconds);
        return 0;
    }
    catch (int e)
    {
        g_logObject->AppendTrace((void *)e);
        g_logObject->AppendTrace((void *)"CBoarding::Execute(DWORD DeltaTime)");
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::Execute(DWORD DeltaTime)");
        throw;
    }
}

// ---------------------------------------------------------------------------
// CBoarding_IFACE overrides
// ---------------------------------------------------------------------------

void CBoarding::OnActorEvent(CBOARDING_ACTOR *actor)
{
    if (m_actorLeft == actor)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x1000, m_texBlood, m_modelRight, (char *)0);
    }
    if (m_actorRight == actor)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x1000, m_texBlood, m_modelLeft, (char *)0);
    }
}

void CBoarding::OnActorSide(char side, CBOARDING_ACTOR *actor)
{
    OnInvoke(side ? (void *)g_strSwout : (void *)g_strSwin);
    if (m_actorLeft == actor)
        m_hookLeft->ToggleSwords(side);
    if (m_actorRight == actor)
        m_hookRight->ToggleSwords(side);
}

void CBoarding::OnActorHit(CBOARDING_ACTOR *actor)
{
    if (m_battleOn)
        return;
    m_endKeyDelay = 1000;
    m_texShader = m_api->CreateEntityDefault(g_strShader, 0x200, 0);
    m_battleOn = 1;
    if (actor == m_actorLeft)
    {
        m_playerWon = 0;
        m_battleTimeLeft = 2500;
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 13, m_texShader, 0, g_strLll, -1, 1, 4000);
    }
    else
    {
        m_playerWon = 1;
        m_battleTimeLeft = 1800;
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 13, m_texShader, 0, g_strLll, -1, 1, 3000);
    }

    float angle = m_values.m_orbit.yaw;
    float scaled = angle * 0.15915494f;
    int rounded;
    if (scaled >= 0.0f)
        rounded = (int)(scaled + 0.5f);
    else
        rounded = (int)(scaled - 0.5f);
    float remainder = angle - (float)rounded * 6.2831855f;
    if (remainder < 0.0f)
    {
        m_cameraDirection = 0;
        m_orbitSpeed = 0.0f;
    }
    else
    {
        m_orbitSpeed = 0.0f;
        m_cameraDirection = 1;
    }
}

void CBoarding::OnInvoke(void *soundName)
{
    if (m_soundService && soundName)
        m_soundService->PlaySoundByName((const char *)soundName, 0, 0);
}

byte CBoarding::IsFort()
{
    return m_fort;
}

// ---------------------------------------------------------------------------
// Loading / initialization
// ---------------------------------------------------------------------------

byte CBoarding::Init(PLAYER *RealPlayer, PLAYER *RivalPlayer)
{
    try
    {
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

        m_api->UnknownStub54(m_api->GetLayerId(), 1);
        if (!m_api)
            return 0;

        BRD_PREDEF_MANS_POSITION pos;
        if (!LoadDecoration(RealPlayer, RivalPlayer, &pos))
            return 0;

        BRD_ENTITY *ent = (BRD_ENTITY *)m_api->GetEntity(m_modelId);
        if (ent)
            ent->m_flags |= 0x400;

        char leftName[MAX_PATH];
        m_modelLeft = LoadMan(RealPlayer, leftName);
        if (m_modelLeft < 0)
            return 0;
        char rightName[MAX_PATH];
        m_modelRight = LoadMan(RivalPlayer, rightName);
        if (m_modelRight < 0)
            return 0;

        m_api->GetScreenSize(&m_screenW);

        BRD_VIEW_DESC desc;
        memset(&desc, 0, sizeof(desc));
        desc.unk_00 = 5;
        desc.entityId = (dword)m_id;
        desc.screenWidth = (dword)m_screenW;
        desc.screenHeight = (dword)m_screenH;
        m_viewId = (int)m_api->AddCamera(&desc);
        m_api->SetupCursor(2, 0);
        m_api->SetWatcher(1, m_id, 0);
        m_camera.SetAngles(0.7f, 2.97f);

        BRD_ENTITY *leftEnt = (BRD_ENTITY *)m_api->GetEntity(m_modelLeft);
        if (!leftEnt)
            return 0;
        leftEnt->m_flags |= 0x800;
        m_hookLeft = new CBOARDING_HOOK(leftEnt, m_api, m_renderService);

        BRD_ENTITY *rightEnt = (BRD_ENTITY *)m_api->GetEntity(m_modelRight);
        if (!rightEnt)
            return 0;
        rightEnt->m_flags |= 0x800;
        m_hookRight = new CBOARDING_HOOK(rightEnt, m_api, m_renderService);

        if (!m_hookLeft || !m_hookRight)
            return 0;

        m_hookLeft->SetPosition(pos.m_leftPos[0], pos.m_leftPos[1], pos.m_leftPos[2]);
        m_hookLeft->SetRotation(pos.m_leftRot[0], pos.m_leftRot[1], pos.m_leftRot[2]);
        m_hookRight->SetPosition(pos.m_rightPos[0], pos.m_rightPos[1], pos.m_rightPos[2]);
        m_hookRight->SetRotation(pos.m_rightRot[0], pos.m_rightRot[1], pos.m_rightRot[2]);

        m_texShadow1 = m_api->CreateEntityDefault(g_strShadow, 0, 0);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, m_texShadow1, 0, g_strL, m_modelLeft);
        m_texShadow2 = m_api->CreateEntityDefault(g_strShadow, 0, 0);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, m_texShadow2, 0, g_strL, m_modelRight);

        float leftX = 10.0f;
        float top = (float)(m_screenH - 10) - 64.0f;
        m_hudLeft.Setup(m_api, m_renderService, RealPlayer, leftX, top, 1);
        m_hudLeft.SetPosition(10.0f, 10.0f);

        float rightX = (float)m_screenW - 256.0f - 10.0f;
        m_hudRight.Setup(m_api, m_renderService, RivalPlayer, rightX, top, 0);
        m_hudRight.SetPosition((float)m_screenW - 64.0f - 10.0f, 10.0f);

        m_actorLeft = new CBOARDING_PLAYER(m_hookLeft, RealPlayer, &m_hudLeft);
        m_actorRight = new CBOARDING_FIGHTER(m_hookRight, RivalPlayer, &m_hudRight);

        float realHp = (float)RealPlayer->m_ship.m_crewCur;
        float rivalHp = (float)RivalPlayer->m_ship.m_crewCur;
        float minReal = realHp;
        float minRival = realHp;
        if (realHp > rivalHp)
            minReal = rivalHp;
        if (minRival > rivalHp)
            minRival = rivalHp;

        LoadActions(leftName, m_actorLeft);
        LoadActions(rightName, m_actorRight);

        if (m_actorLeft->m_health > 0.0f)
            m_actorLeft->m_stopped = 0;
        if (m_actorRight->m_health > 0.0f)
            m_actorRight->m_stopped = 1;

        m_actorLeft->SetOpponent(m_actorRight);
        m_actorRight->SetOpponent(m_actorLeft);
        m_hookLeft->ToggleSwords(0);
        m_hookRight->ToggleSwords(0);

        float rivalPower = (float)(RivalPlayer->GetStat(6) + 1) * rivalHp;
        float realPower = (float)(RealPlayer->GetStat(6) + 1) * realHp;
        if (rivalPower < 1.0f)
            rivalPower = 1.0f;
        if (realPower < 1.0f)
            realPower = 1.0f;
        m_ratio = (int)((float)RivalPlayer->m_ship.m_hullMax * rivalPower / realPower);

        m_texBlood = (dword)m_api->CreateEntityDefault(g_strBlood, 16, 0);

        BRD_VIEW_STATE *view = (BRD_VIEW_STATE *)m_renderService->GetLayerData();
        if (view)
        {
            memcpy(&m_viewSave, view, 0x20);
            byte savedFlag = m_fort;
            view->unk_00 = 0;
            if (savedFlag)
            {
                view->unk_0C = 0x3F800000;
                view->unk_10 = 0x3E4CCCCD;
                view->unk_14 = 0x3E4CCCCD;
                view->unk_18 = 0x3E4CCCCD;
                if (view->unk_04)
                    m_savedViewChar = *view->unk_04;
            }
            else
            {
                view->unk_08 = 0;
                view->unk_0C = 0x3F800000;
                view->unk_10 = 0x3E4CCCCD;
                view->unk_14 = 0x3E4CCCCD;
                view->unk_18 = 0x3E4CCCCD;
                if (view->unk_04)
                    m_savedViewChar = *view->unk_04;
            }
        }

        int shipClass = RealPlayer->m_date.m_hour;
        if (m_fort)
        {
            if (shipClass > 0x15 || shipClass < 5)
            {
                if (view)
                {
                    view->unk_10 = 0x3E4CCCCD;
                    view->unk_14 = 0x3E4CCCCD;
                    view->unk_18 = 0x3E99999A;
                }
                m_texLight = (dword)m_api->CreateEntityDefault(g_strMakeLight, 10, 0);
                BRD_ENTITY *lightEnt = (BRD_ENTITY *)m_api->GetEntity(m_modelId);
                if (lightEnt && lightEnt->m_handle >= 0)
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 14, m_texLight, 0, g_strL_3, lightEnt->m_handle);

                CVECTOR pos1(0.0f, 5.0f, -4.2f);
                CVECTOR col1(0.25f, 0.25f, 1.0f);
                m_light1 = CreateLight(pos1, col1, 2, 2.5f, 1.0f);
                CVECTOR col2(1.0f, 0.4f, 0.1f);
                CVECTOR pos2(0.4f, 1.0f, 0.4f);
                m_light2 = CreateLight(pos2, col2, 2, 0.3f, 0.0f);
                m_lightObj = (BRD_LIGHT *)m_renderService->GetLight((dword)m_light2);
                m_lightScale = 0.08f;
            }
            else
            {
                CVECTOR col1(1.0f, 1.0f, 0.4f);
                CVECTOR pos1(0.0f, 5.0f, -4.2f);
                m_light1 = CreateLight(pos1, col1, 2, 4.0f, 2.0f);
                CVECTOR col2(0.7f, 0.9f, 1.0f);
                CVECTOR pos2(1.0f, 1.0f, 1.0f);
                m_light2 = CreateLight(pos2, col2, 2, 2.0f, 1.0f);
            }
        }
        else if (shipClass > 0x15 || shipClass < 5)
        {
            CVECTOR col1(1.0f, 0.9f, 0.4f);
            CVECTOR pos1(0.0f, 0.8f, -1.2f);
            m_light1 = CreateLight(pos1, col1, 2, 0.8f, 1.0f);
            CVECTOR col2(1.0f, 0.7f, 0.1f);
            CVECTOR pos2(0.4f, 0.7f, -1.0f);
            m_light2 = CreateLight(pos2, col2, 2, 0.0f, 3.0f);
            m_lightScale = 0.1f;
            m_lightObj = (BRD_LIGHT *)m_renderService->GetLight((dword)m_light2);
        }
        else
        {
            CVECTOR col1(0.8f, 1.0f, 1.0f);
            CVECTOR pos1(0.0f, 0.7f, -1.3f);
            m_light1 = CreateLight(pos1, col1, 2, 0.8f, 1.0f);
            CVECTOR col2(1.0f, 1.0f, 0.9f);
            CVECTOR pos2(0.0f, 0.9f, -3.0f);
            m_light2 = CreateLight(pos2, col2, 2, 0.3f, 1.0f);
        }

        m_renderService->ResetLayerLights();
        m_introTimer = -1;
        m_ended = 0;
        m_api->MoveEntityToEdge(m_id, 1);
        m_actorLeft->StartAction(0x3D, 0.0f, 0.4f, 0);
        m_actorRight->StartAction(0x3D, 0.0f, 0.4f, 0);
        m_hookLeft->ToggleSwords(1);
        m_hookRight->ToggleSwords(1);
        m_actorLeft->Advance(0.0099999998f);
        m_actorRight->Advance(0.0099999998f);
        m_actorLeft->PlayHook();
        m_actorRight->PlayHook();
        return 1;
    }
    catch (int e)
    {
        g_logObject->AppendTrace((void *)e);
        g_logObject->AppendTrace((void *)"CBoarding::Init(PLAYER * RealPlayer, PLAYER * RivalPlayer)");
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::Init(PLAYER * RealPlayer, PLAYER * RivalPlayer)");
        throw;
    }
}

void CBoarding::Release()
{
    try
    {
        if (m_api)
        {
            m_api->SetWatcher(0, m_id, 0);
            m_api->DeleteEntity(m_modelId);
            m_api->DeleteEntity(m_modelLeft);
            m_api->DeleteEntity(m_modelRight);
            m_api->DeleteEntity(m_texBlood);
            m_api->DeleteEntity(m_texLight);
            m_api->DeleteEntity(m_texShader);
            if (m_light1 >= 0)
                m_renderService->RemoveLight((dword)m_light1);
            if (m_light2 >= 0)
                m_renderService->RemoveLight((dword)m_light2);
            if (m_restoreView)
            {
                BRD_VIEW_STATE *view = (BRD_VIEW_STATE *)m_renderService->GetLayerData();
                if (view)
                {
                    memcpy(view, &m_viewSave, 0x20);
                    if (view->unk_04)
                        *view->unk_04 = m_savedViewChar;
                }
                m_renderService->ResetLayerLights();
            }
        }
        if (m_actorLeft)
            delete m_actorLeft;
        if (m_actorRight)
            delete m_actorRight;
        if (m_hookLeft)
            delete m_hookLeft;
        if (m_hookRight)
            delete m_hookRight;
    }
    catch (char *e)
    {
        g_logObject->AppendTrace(e);
        g_logObject->AppendTrace((void *)"CBoarding::Release()");
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::Release()");
        throw;
    }
}

int CBoarding::CreateLight(CVECTOR &pos, CVECTOR &spect, long flags, float intensity, float attenuation)
{
    try
    {
        int id = (int)m_renderService->AddLight();
        if (id < 0)
            return -1;
        BRD_LIGHT *light = (BRD_LIGHT *)m_renderService->GetLight((dword)id);
        if (!light)
            return -1;
        light->flags = (dword)flags;
        light->color = spect;
        light->intensity = intensity;
        light->attenuation = attenuation;
        light->pos = pos;
        light->unk_18 = 0;
        light->unk_1C = 0;
        light->unk_20 = 0;
        return id;
    }
    catch (int e)
    {
        g_logObject->AppendTrace((void *)e);
        g_logObject->AppendTrace((
            void
                *)"CBoarding::CreateLight(CVECTOR & pos, CVECTOR & spect, long flags, float intensity, float attenuation)");
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((
            void
                *)"CBoarding::CreateLight(CVECTOR & pos, CVECTOR & spect, long flags, float intensity, float attenuation)");
        throw;
    }
}

void CBoarding::EndBoarding()
{
    try
    {
        m_battleOn = 1;
        if (m_ended)
            return;
        void *dispatch = m_api->GetCoreInterface(-1);
        if (!dispatch)
            return;
        if ((PLAYER *)m_realPlayer && m_rival)
        {
            if (m_playerWon)
            {
                ((PLAYER *)m_realPlayer)->UpdateExperience(m_ratio);
                ((PLAYER *)m_realPlayer)->m_ship.m_crewRatio = (float)((PLAYER *)m_realPlayer)->m_ship.m_crewCur
                                                               / (float)((PLAYER *)m_realPlayer)->m_ship.m_crewMax;
                PlayMovie(m_endAction);
                m_endAction[0] = 0;
                if (m_fort)
                {
                    PLAYER *player = (PLAYER *)m_realPlayer;
                    strcat(player->m_profile.m_location.m_name, "_");
                    player->m_profile.m_location.m_type = 2;
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, 0x1F40, 5, 0, g_strS, 0x48,
                                                     player->m_profile.m_location.m_name);
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, 0xBC2, 5, 0, (char *)0);
                }
                else
                {
                    char *ransack = g_strRansack;
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, 21, 5, 0, g_strLl, 2018, m_rival);
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, 0xBB9, 5, 0, g_strSs, strlen(ransack) + 1, ransack,
                                                     strlen(ransack) + 1, ransack);
                }
            }
            else
            {
                (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, 21, 5, 0, g_strLl_2, 2018, (PLAYER *)m_realPlayer);
            }
        }
        else
        {
            PLAYER *realPlayer = (PLAYER *)m_realPlayer;
            if (realPlayer && realPlayer->m_ship.m_crewCur)
            {
                if (realPlayer->m_profile.m_location.m_type == 8)
                {
                    strcat(realPlayer->m_profile.m_location.m_name, "_");
                    realPlayer->m_profile.m_location.m_type = 2;
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, 0x1F40, 5, 0, g_strS_2, 0x48,
                                                     realPlayer->m_profile.m_location.m_name);
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, 0xBC2, 5, 0, (char *)0);
                }
                else
                {
                    char *ransack = g_strRansack_2;
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, 21, 5, 0, g_strLl_3, 2018, m_rival);
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, 0xBB9, 5, 0, g_strSs_2, strlen(ransack) + 1, ransack,
                                                     strlen(ransack) + 1, ransack);
                }
            }
            else
            {
                (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, 21, 5, 0, g_strLl_4, 2018, (PLAYER *)m_realPlayer);
            }
        }
        m_ended = 1;
    }
    catch (int e)
    {
        g_logObject->AppendTrace((void *)e);
        g_logObject->AppendTrace((void *)"CBoarding::EndBoarding()");
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::EndBoarding()");
        throw;
    }
}

void CBoarding::PlayMovie(char *actionName)
{
    try
    {
        if (!actionName || !actionName[0])
            return;
        void *dispatch = m_api->GetCoreInterface(-1);
        (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, 0x323, 0, 0, g_strS_3, strlen(actionName) + 1, actionName);
    }
    catch (int e)
    {
        g_logObject->AppendTrace((void *)e);
        g_logObject->AppendTrace((void *)"CBoarding::PlayMovie(char * actionName)");
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::PlayMovie(char * actionName)");
        throw;
    }
}

byte CBoarding::HitCheck(float health, float damage, float opponentHealth)
{
    if (m_totalTime < 5.0f)
        return 0;
    float value = health - 0.45f;
    if (opponentHealth != 0.0f)
        value = (damage / opponentHealth) * value;
    if (value > 5.0f)
        value = 5.0f;
    value = value * m_totalTime * 0.00133333332f;
    if (value > 0.300000012f)
        value = 0.300000012f;
    int randomValue = rand();
    float chance = (float)randomValue * 0.000030518509f;
    return chance > 0.100000001f && chance < value + 0.100000001f;
}

// ---------------------------------------------------------------------------
// Entity factory
// ---------------------------------------------------------------------------

__declspec(dllexport) Entity *CreateEntity()
{
    CBoarding *obj = new CBoarding();
    if (obj)
        return static_cast<Entity *>(obj);
    return 0;
}
