#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Boarding.h"

// ---------------------------------------------------------------------------
// CBoarding construction / destruction
// ---------------------------------------------------------------------------

CBoarding::CBoarding()
    : m_camera(&m_values.m_orbit)
{
    m_texBlood = (dword)-1;
    m_modelId = -1;
    m_modelLeft = -1;
    m_modelRight = -1;
    m_light1 = -1;
    m_light2 = -1;
    m_texLight = (dword)-1;
    m_texShader = (dword)-1;

    m_started = 0;
    m_api = 0;
    m_actorLeft = 0;
    m_actorRight = 0;
    m_hookLeft = 0;
    m_hookRight = 0;
    m_lightObj = 0;
    m_battleOn = 0;
    m_rival = 0;
    m_ended = 0;
    m_viewFlag = 0;
    m_introTimer = 0;
    m_fort = 0;
    m_lightTimer = 0;
    m_movieStarted = 0;
    m_movieAction[0] = 0;
    m_endAction[0] = 0;
    m_hitActor = 0;
    m_totalTime = 0.0f;
    m_hitTimer = 0;

    m_startTimer = 3000;
    g_boarding = this;
    m_timeLeft = 1;
    m_hitEnabled = 1;
}

CBoarding::~CBoarding()
{
    Release();
}

// ---------------------------------------------------------------------------
// CBoarding_BASE overrides
// ---------------------------------------------------------------------------

dword CBoarding::Init(void * api)
{
    try
    {
        m_api = (VAPI *)api;
        if (!api)
            return 0;
        g_logObject = (LOG *)m_api->v12();
        m_service2 = (BRD_SERVICE *)m_api->v59(m_api->v50(), 2);
        if (!m_service2)
            return 0;
        m_service3 = (BRD_SERVICE *)m_api->v59(m_api->v50(), 3);
        m_flags = 0x11;
        srand(timeGetTime() ^ ((dword)this - 4));
        for (int i = timeGetTime() % 0xE7; i > 0; --i)
            rand();
        void * dispatch = m_api->v60(-1);
        m_keyTable = (CBOARDING_KEY_TABLE *)(VAPI_EVENT_OF(dispatch))(
            dispatch, 0xBD4, 5, 0, (char *)0);
        return 1;
    }
    catch (int e)
    {
        g_logObject->v01(&e);
        g_logObject->v01((void *)"CBoarding::Init(void * _api)");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((void *)"CBoarding::Init(void * _api)");
        throw;
    }
}

dword CBoarding::ProcessMessage(MESSAGE * message)
{
    try
    {
        if (message->head.type != 0x7D1)
            return 0;
        if (message->reserved == (dword)m_50)
            return 0;
        dword result = InitPlayers((PLAYER *)m_50, (PLAYER *)message->reserved);
        if (!result)
            Release();
        return result;
    }
    catch (int e)
    {
        g_logObject->v01(&e);
        g_logObject->v01((void *)"CBoarding::ProcessMessage(LPBYTE data)");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((void *)"CBoarding::ProcessMessage(LPBYTE data)");
        throw;
    }
}

dword CBoarding::f5(dword msg, dword wParam, dword lParam)
{
    try
    {
        switch (msg)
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
                if ((wParam == 0x20 || wParam == 0x0D) && m_time2 <= 0)
                    m_timeLeft = 0;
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
                m_api->v78(&pt);
                int v10 = (int)(lParam >> 16) - pt.y;
                float v7 = (float)v10;
                int v9 = (int)(unsigned short)lParam - pt.x;
                float v6 = (float)v9;
                m_camera.AddDelta(v6, v7);
            }
            break;
        }
        return 0;
    }
    catch (int e)
    {
        g_logObject->v01(&e);
        g_logObject->v01((void *)"CBoarding::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((void *)"CBoarding::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)");
        throw;
    }
}

dword CBoarding::f4(dword delta, dword code)
{
    try
    {
        if (m_introTimer < 0 && m_battleOn && m_actorLeft && m_actorRight)
        {
            m_hudLeft.Draw();
            m_hudRight.Draw();
        }
        return 0;
    }
    catch (int e)
    {
        g_logObject->v01(&e);
        g_logObject->v01((void *)"CBoarding::Realize(DWORD DeltaTime,long viewport_code)");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((void *)"CBoarding::Realize(DWORD DeltaTime,long viewport_code)");
        throw;
    }
}

dword CBoarding::Realize(dword delta)
{
    try
    {
        float rawDelta = (float)delta;
        float seconds = (float)delta * 0.001f;
        m_totalTime = seconds + m_totalTime;

        if (m_introTimer >= 0)
        {
            int timer = m_introTimer + (int)delta;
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
                    if (m_time2 > 0)
                        m_time2 -= (int)delta;
                    if (m_angleVal >= 1.0f)
                    {
                        m_angleVal = 1.0f;
                    }
                    else
                    {
                        if (m_angleDir)
                            m_angleVal = rawDelta * 0.001f + m_angleVal;
                        else
                            m_angleVal = rawDelta * 0.000099999997f + m_angleVal;
                    }

                    float speed = m_angleDir ? 3.0f : 1.0f;
                    float v57 = rawDelta * speed * m_angleVal;
                    float dx = m_angleFlag ? v57 * -0.2f : v57 * 0.2f;
                    float dy = v57 * 0.0099999998f;
                    m_camera.AddDelta(dx, dy);
                    m_timeLeft -= (int)delta;
                    if (m_timeLeft < 0)
                        EndBoarding();

                    if (m_lightObj)
                    {
                        m_lightTimer += (int)delta;
                        if (m_lightTimer > 50)
                        {
                            m_lightObj->unk_18 = 0x3F800000;
                            m_lightObj->unk_18 = 0;
                            int r = rand();
                            float off = (float)r * m_lightScale * 0.000030518509f;
                            off = off - m_lightObj->intensity;
                            float lim = (float)m_lightTimer * m_lightScale * 0.001f;
                            if (off > lim)
                                off = lim;
                            if (off < -lim)
                                off = -lim;
                            m_lightObj->intensity = off + m_lightObj->intensity;
                            m_lightTimer = 0;
                        }
                    }

                    if (m_startTimer >= 0)
                    {
                        m_startTimer -= (int)delta;
                    }
                    else if (!m_started)
                    {
                        if (m_actorLeft->m_40 > 0.0f)
                            m_actorLeft->m_5C = 0;
                        if (m_actorRight->m_40 > 0.0f)
                            m_actorRight->m_5C = 0;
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
                                m_hitTimer -= (int)delta;
                            }
                            else
                            {
                                m_hitTimer += 500;
                                float rightDmg = m_actorRight->CalcDamage();
                                float leftPower = m_actorLeft->m_40;
                                if (leftPower <= 0.5f)
                                {
                                    if (m_actorRight->m_40 > 0.5f)
                                    {
                                        float leftDmg = m_actorLeft->CalcDamage();
                                        float rightPower = m_actorRight->m_40;
                                        if (rightPower < 0.25f &&
                                            leftDmg * 10.0f > rightPower &&
                                            m_actorRight->m_44 < 0.40000001f &&
                                            HitCheck(leftPower, leftDmg, rightPower))
                                        {
                                            m_hitActor = m_actorRight;
                                            m_actorRight->m_50 = 10.0f;
                                            m_hitEnabled = 0;
                                        }
                                    }
                                }
                                else
                                {
                                    float leftVal = m_actorLeft->m_40;
                                    if (leftVal < 0.25f &&
                                        rightDmg * 10.0f > leftVal &&
                                        m_actorLeft->m_44 < 0.40000001f &&
                                        HitCheck(leftPower, rightDmg, leftVal))
                                    {
                                        m_hitActor = m_actorLeft;
                                        m_actorLeft->m_50 = 10.0f;
                                        m_hitEnabled = 0;
                                    }
                                }
                            }
                        }
                    }

                    if (m_hitActor)
                    {
                        float stay = 3.0f - m_hitActor->m_48;
                        if (stay < 1.0f)
                            stay = 1.0f;
                        float value = m_hitActor->m_50 - stay * seconds * 0.1f;
                        m_hitActor->m_50 = value;
                        if (value < 0.5f)
                            m_hitActor->m_50 = 0.5f;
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
        g_logObject->v01(&e);
        g_logObject->v01((void *)"CBoarding::Execute(DWORD DeltaTime)");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((void *)"CBoarding::Execute(DWORD DeltaTime)");
        throw;
    }
}

// ---------------------------------------------------------------------------
// CBoarding_IFACE overrides
// ---------------------------------------------------------------------------

void CBoarding::OnActorEvent(CBOARDING_ACTOR * actor)
{
    if (m_actorLeft == actor)
    {
        (VAPI_EVENT_OF(m_api))(m_api, 0x1000, m_texBlood, m_modelRight, (char *)0);
    }
    if (m_actorRight == actor)
    {
        (VAPI_EVENT_OF(m_api))(m_api, 0x1000, m_texBlood, m_modelLeft, (char *)0);
    }
}

void CBoarding::OnActorSide(int side, CBOARDING_ACTOR * actor)
{
    OnInvoke(side ? (void *)aSwout : (void *)aSwin);
    if (m_actorLeft == actor)
        m_hookLeft->ToggleSwords(side);
    if (m_actorRight == actor)
        m_hookRight->ToggleSwords(side);
}

void CBoarding::OnActorHit(CBOARDING_ACTOR * actor)
{
    if (m_battleOn)
        return;
    m_time2 = 1000;
    m_texShader = m_api->v35(aShader, 0x200, 0);
    m_battleOn = 1;
    if (actor == m_actorLeft)
    {
        m_angleDir = 0;
        m_timeLeft = 2500;
        (VAPI_EVENT_OF(m_api))(m_api, 13, m_texShader, 0, aLll, -1, 1, 4000);
    }
    else
    {
        m_angleDir = 1;
        m_timeLeft = 1800;
        (VAPI_EVENT_OF(m_api))(m_api, 13, m_texShader, 0, aLll, -1, 1, 3000);
    }

    float angle = m_values.m_orbit.angle2;
    float scaled = angle * 0.15915494f;
    int rounded;
    if (scaled >= 0.0f)
        rounded = (int)(scaled + 0.5f);
    else
        rounded = (int)(scaled - 0.5f);
    float remainder = angle - (float)rounded * 6.2831855f;
    if (remainder < 0.0f)
    {
        m_angleFlag = 0;
        m_angleVal = 0.0f;
    }
    else
    {
        m_angleVal = 0.0f;
        m_angleFlag = 1;
    }
}

void CBoarding::OnInvoke(void * arg)
{
    if (m_service3 && arg)
        m_service3->s01(arg, 0, 0);
}

byte CBoarding::IsFort()
{
    return m_fort;
}

// ---------------------------------------------------------------------------
// Loading / initialization
// ---------------------------------------------------------------------------

byte CBoarding::InitPlayers(PLAYER * real, PLAYER * rival)
{
    try
    {
        m_rival = rival;
        if (!real || !rival)
        {
            m_rival = 0;
            m_introTimer = 2000;
            return 1;
        }
        if (!rival->m_ship.m_crewCur || !real->m_ship.m_crewCur)
        {
            m_angleDir = real->m_ship.m_crewCur != 0;
            m_introTimer = 2000;
            return 1;
        }

        m_api->v54(m_api->v50(), 1);
        if (!m_api)
            return 0;

        BRD_PREDEF_MANS_POSITION pos;
        if (!LoadDecoration(real, rival, &pos))
            return 0;

        BRD_ENTITY * ent = (BRD_ENTITY *)m_api->v40(m_modelId);
        if (ent)
            ent->m_0C |= 0x400;

        char leftName[MAX_PATH];
        m_modelLeft = LoadMan(real, leftName);
        if (m_modelLeft < 0)
            return 0;
        char rightName[MAX_PATH];
        m_modelRight = LoadMan(rival, rightName);
        if (m_modelRight < 0)
            return 0;

        m_api->v29(&m_screenW);

        BRD_VIEW_DESC desc;
        memset(&desc, 0, sizeof(desc));
        desc.m_00 = 5;
        desc.m_08 = (dword)m_id;
        desc.m_38 = (dword)m_screenW;
        desc.m_3C = (dword)m_screenH;
        m_viewId = (int)m_api->v68(&desc);
        m_api->v77(2, 0);
        m_api->v62(1, m_id, 0);
        m_camera.SetAngles(0.7f, 2.97f);

        BRD_ENTITY * leftEnt = (BRD_ENTITY *)m_api->v40(m_modelLeft);
        if (!leftEnt)
            return 0;
        leftEnt->m_0C |= 0x800;
        m_hookLeft = new CBOARDING_HOOK(leftEnt, m_api, m_service2);

        BRD_ENTITY * rightEnt = (BRD_ENTITY *)m_api->v40(m_modelRight);
        if (!rightEnt)
            return 0;
        rightEnt->m_0C |= 0x800;
        m_hookRight = new CBOARDING_HOOK(rightEnt, m_api, m_service2);

        if (!m_hookLeft || !m_hookRight)
            return 0;

        m_hookLeft->v1(pos.m_left1[0], pos.m_left1[1], pos.m_left1[2]);
        m_hookLeft->v2(pos.m_left2[0], pos.m_left2[1], pos.m_left2[2]);
        m_hookRight->v1(pos.m_right1[0], pos.m_right1[1], pos.m_right1[2]);
        m_hookRight->v2(pos.m_right2[0], pos.m_right2[1], pos.m_right2[2]);

        m_texShadow1 = m_api->v35(aShadow, 0, 0);
        (VAPI_EVENT_OF(m_api))(m_api, 14, m_texShadow1, 0, aL, m_modelLeft);
        m_texShadow2 = m_api->v35(aShadow, 0, 0);
        (VAPI_EVENT_OF(m_api))(m_api, 14, m_texShadow2, 0, aL, m_modelRight);

        float leftX = 10.0f;
        float top = (float)(m_screenH - 10) - 64.0f;
        m_hudLeft.Setup(m_api, m_service2, real, leftX, top, 1);
        m_hudLeft.SetPosition(10.0f, 10.0f);

        float rightX = (float)m_screenW - 256.0f - 10.0f;
        m_hudRight.Setup(m_api, m_service2, rival, rightX, top, 0);
        m_hudRight.SetPosition((float)m_screenW - 64.0f - 10.0f, 10.0f);

        m_actorLeft = new CBOARDING_PLAYER(m_hookLeft, real, &m_hudLeft);
        m_actorRight = new CBOARDING_FIGHTER(m_hookRight, rival, &m_hudRight);

        float realHp = (float)real->m_ship.m_crewCur;
        float rivalHp = (float)rival->m_ship.m_crewCur;
        float minReal = realHp;
        float minRival = realHp;
        if (realHp > rivalHp)
            minReal = rivalHp;
        if (minRival > rivalHp)
            minRival = rivalHp;

        LoadActions(leftName, m_actorLeft);
        LoadActions(rightName, m_actorRight);

        if (m_actorLeft->m_40 > 0.0f)
            m_actorLeft->m_5C = 0;
        if (m_actorRight->m_40 > 0.0f)
            m_actorRight->m_5C = 1;

        m_actorLeft->SetOpponent(m_actorRight);
        m_actorRight->SetOpponent(m_actorLeft);
        m_hookLeft->ToggleSwords(0);
        m_hookRight->ToggleSwords(0);

        float rivalPower = (float)(rival->GetStat(6) + 1) * rivalHp;
        float realPower = (float)(real->GetStat(6) + 1) * realHp;
        if (rivalPower < 1.0f)
            rivalPower = 1.0f;
        if (realPower < 1.0f)
            realPower = 1.0f;
        m_ratio = (int)((float)rival->m_ship.m_hullMax * rivalPower / realPower);

        m_texBlood = (dword)m_api->v35(aBlood, 16, 0);

        BRD_VIEW_STATE * view = (BRD_VIEW_STATE *)m_service2->s29();
        if (view)
        {
            memcpy(&m_viewSave, view, 0x20);
            byte savedFlag = m_fort;
            view->m_00 = 0;
            if (savedFlag)
            {
                view->m_0C = 0x3F800000;
                view->m_10 = 0x3E4CCCCD;
                view->m_14 = 0x3E4CCCCD;
                view->m_18 = 0x3E4CCCCD;
                if (view->m_04)
                    m_viewChar = *view->m_04;
            }
            else
            {
                view->m_08 = 0;
                view->m_0C = 0x3F800000;
                view->m_10 = 0x3E4CCCCD;
                view->m_14 = 0x3E4CCCCD;
                view->m_18 = 0x3E4CCCCD;
                if (view->m_04)
                    m_viewChar = *view->m_04;
            }
        }

        int shipClass = real->m_date.m_hour;
        if (m_fort)
        {
            if (shipClass > 0x15 || shipClass < 5)
            {
                if (view)
                {
                    view->m_10 = 0x3E4CCCCD;
                    view->m_14 = 0x3E4CCCCD;
                    view->m_18 = 0x3E99999A;
                }
                m_texLight = (dword)m_api->v35(aMakeLight, 10, 0);
                BRD_ENTITY * lightEnt = (BRD_ENTITY *)m_api->v40(m_modelId);
                if (lightEnt && lightEnt->m_10 >= 0)
                    (VAPI_EVENT_OF(m_api))(m_api, 14, m_texLight, 0, aL_1, lightEnt->m_10);

                CVECTOR pos1(0.0f, 5.0f, -4.2f);
                CVECTOR col1(0.25f, 0.25f, 1.0f);
                m_light1 = CreateLight(pos1, col1, 2, 2.5f, 1.0f);
                CVECTOR col2(1.0f, 0.4f, 0.1f);
                CVECTOR pos2(0.4f, 1.0f, 0.4f);
                m_light2 = CreateLight(pos2, col2, 2, 0.3f, 0.0f);
                m_lightObj = (BRD_LIGHT *)m_service2->s40(m_light2);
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
            m_lightObj = (BRD_LIGHT *)m_service2->s40(m_light2);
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

        m_service2->s30();
        m_introTimer = -1;
        m_ended = 0;
        m_api->v44(m_id, 1);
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
        g_logObject->v01(&e);
        g_logObject->v01((void *)"CBoarding::Init(PLAYER * RealPlayer, PLAYER * RivalPlayer)");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((void *)"CBoarding::Init(PLAYER * RealPlayer, PLAYER * RivalPlayer)");
        throw;
    }
}

void CBoarding::Release()
{
    try
    {
        if (m_api)
        {
            m_api->v62(0, m_id, 0);
            m_api->v37(m_modelId);
            m_api->v37(m_modelLeft);
            m_api->v37(m_modelRight);
            m_api->v37(m_texBlood);
            m_api->v37(m_texLight);
            m_api->v37(m_texShader);
            if (m_light1 >= 0)
                m_service2->s39(m_light1);
            if (m_light2 >= 0)
                m_service2->s39(m_light2);
            if (m_viewFlag)
            {
                BRD_VIEW_STATE * view = (BRD_VIEW_STATE *)m_service2->s29();
                if (view)
                {
                    memcpy(view, &m_viewSave, 0x20);
                    if (view->m_04)
                        *view->m_04 = m_viewChar;
                }
                m_service2->s30();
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
    catch (int e)
    {
        g_logObject->v01(&e);
        g_logObject->v01((void *)"CBoarding::Release()");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((void *)"CBoarding::Release()");
        throw;
    }
}

int CBoarding::CreateLight(CVECTOR & pos, CVECTOR & spect, long flags,
                           float intensity, float attenuation)
{
    try
    {
        int id = m_service2->s38();
        if (id < 0)
            return -1;
        BRD_LIGHT * light = (BRD_LIGHT *)m_service2->s40(id);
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
        g_logObject->v01(&e);
        g_logObject->v01((void *)"CBoarding::CreateLight(CVECTOR & pos, CVECTOR & spect, long flags, float intensity, float attenuation)");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((void *)"CBoarding::CreateLight(CVECTOR & pos, CVECTOR & spect, long flags, float intensity, float attenuation)");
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
        void * dispatch = m_api->v60(-1);
        if (!dispatch)
            return;
        if ((PLAYER *)m_50 && m_rival)
        {
            if (m_angleDir)
            {
                ((PLAYER *)m_50)->UpdateExperience(m_ratio);
                ((PLAYER *)m_50)->m_ship.m_crewRatio =
                    (float)((PLAYER *)m_50)->m_ship.m_crewCur /
                    (float)((PLAYER *)m_50)->m_ship.m_crewMax;
                PlayMovie(m_endAction);
                m_endAction[0] = 0;
                if (m_fort)
                {
                    strcat(((PLAYER *)m_50)->m_profile.m_location.m_name, "_");
                    ((PLAYER *)m_50)->m_profile.m_location.m_type = 2;
                    (VAPI_EVENT_OF(dispatch))(dispatch, 0x1F40, 5, 0,
                        aS_0, 0x48, ((PLAYER *)m_50)->m_profile.m_location.m_name);
                    (VAPI_EVENT_OF(dispatch))(dispatch, 0xBC2, 5, 0, (char *)0);
                    m_ended = 1;
                    return;
                }
                (VAPI_EVENT_OF(dispatch))(dispatch, 21, 5, 0, aLl, 2018, m_rival);
                (VAPI_EVENT_OF(dispatch))(dispatch, 0xBB9, 5, 0, aSs,
                    strlen(aRansack) + 1, aRansack,
                    strlen(aRansack) + 1, aRansack);
                m_ended = 1;
                return;
            }
            (VAPI_EVENT_OF(dispatch))(dispatch, 21, 5, 0, aLl_0, 2018,
                (PLAYER *)m_50);
            m_ended = 1;
            return;
        }
        if ((PLAYER *)m_50 && ((PLAYER *)m_50)->m_ship.m_crewCur)
        {
            if (((PLAYER *)m_50)->m_profile.m_location.m_type == 8)
            {
                strcat(((PLAYER *)m_50)->m_profile.m_location.m_name, "_");
                ((PLAYER *)m_50)->m_profile.m_location.m_type = 2;
                (VAPI_EVENT_OF(dispatch))(dispatch, 0x1F40, 5, 0,
                    aS_1, 0x48, ((PLAYER *)m_50)->m_profile.m_location.m_name);
                (VAPI_EVENT_OF(dispatch))(dispatch, 0xBC2, 5, 0, (char *)0);
                m_ended = 1;
                return;
            }
            (VAPI_EVENT_OF(dispatch))(dispatch, 21, 5, 0, aLl_1, 2018, m_rival);
            (VAPI_EVENT_OF(dispatch))(dispatch, 0xBB9, 5, 0, aSs_0,
                strlen(aRansack_0) + 1, aRansack_0,
                strlen(aRansack_0) + 1, aRansack_0);
            m_ended = 1;
            return;
        }
        (VAPI_EVENT_OF(dispatch))(dispatch, 21, 5, 0, aLl_2, 2018,
            (PLAYER *)m_50);
        m_ended = 1;
    }
    catch (int e)
    {
        g_logObject->v01(&e);
        g_logObject->v01((void *)"CBoarding::EndBoarding()");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((void *)"CBoarding::EndBoarding()");
        throw;
    }
}

void CBoarding::PlayMovie(char * actionName)
{
    try
    {
        if (actionName && actionName[0])
        {
            void * dispatch = m_api->v60(-1);
            (VAPI_EVENT_OF(dispatch))(dispatch, 0x323, 0, 0, aS,
                strlen(actionName) + 1, actionName);
        }
    }
    catch (int e)
    {
        g_logObject->v01(&e);
        g_logObject->v01((void *)"CBoarding::PlayMovie(char * actionName)");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((void *)"CBoarding::PlayMovie(char * actionName)");
        throw;
    }
}

byte CBoarding::HitCheck(float a, float b, float c)
{
    if (m_totalTime < 5.0f)
        return 0;
    float value = a - 0.45f;
    if (c != 0.0f)
        value = (b / c) * value;
    if (value > 5.0f)
        value = 5.0f;
    value = value * m_totalTime * 0.00133333332f;
    if (value > 0.300000012f)
        value = 0.300000012f;
    int r = rand();
    float chance = (float)r * 0.000030518509f;
    if (chance > 0.100000001f && chance < value + 0.100000001f)
        return 1;
    return 0;
}

// ---------------------------------------------------------------------------
// Entity factory
// ---------------------------------------------------------------------------

__declspec(dllexport) Entity * CreateEntity()
{
    CBoarding * obj = new CBoarding();
    if (obj)
        return static_cast<Entity *>(obj);
    return 0;
}
