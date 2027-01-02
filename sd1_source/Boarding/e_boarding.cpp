#include <windows.h>
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Boarding.h"
#include "message_cursor.h"

static const char g_traceBoardingInitApi[] = "CBoarding::Init(void * _api)";
static const char g_traceBoardingProcessMessageData[] = "CBoarding::ProcessMessage(LPBYTE data)";
static const char g_traceBoardingProcessMessageArgs[] =
    "CBoarding::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)";
static const char g_traceBoardingRealize[] = "CBoarding::Realize(DWORD DeltaTime,long viewport_code)";
static const char g_traceBoardingExecute[] = "CBoarding::Execute(DWORD DeltaTime)";
static const char g_traceBoardingRelease[] = "CBoarding::Release()";
static const char g_traceBoardingCreateLight[] =
    "CBoarding::CreateLight(CVECTOR & pos, CVECTOR & spect, long flags, float intensity, float attenuation)";
static const char g_traceBoardingEndBoarding[] = "CBoarding::EndBoarding()";
static const char g_traceBoardingPlayMovie[] = "CBoarding::PlayMovie(char * actionName)";

CBoarding::CBoarding() : m_camera((BRD_ORBIT *)&m_value)
{
    m_started = 0;

    m_texBlood = -1;
    m_modelId = -1;
    m_modelLeft = -1;
    m_modelRight = -1;
    m_light1 = -1;
    m_light2 = -1;
    m_texLight = -1;
    m_texShader = -1;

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

BOOL CBoarding::Init(void *_api)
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
        m_keyTable = (KEY_TABLE *)(VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, MSG_CORE_GET_CONTROLS, 5, 0, (char *)0);
        return 1;
    }
    catch (int exceptionCode)
    {
        g_logObject->AppendTrace((void *)exceptionCode);
        g_logObject->AppendTrace((void *)g_traceBoardingInitApi);
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)g_traceBoardingInitApi);
        throw;
    }
}

long CBoarding::ProcessMessage(LPBYTE data)
{
    if (!data)
    {
        return 0;
    }
    try
    {
        MESSAGE_HEAD *head = (MESSAGE_HEAD *)data;
        data = (LPBYTE) & ((MESSAGE_CURSOR *)data)->payload;
        if (head->type == MSG_CORE_SPAWN_PLAYER_ENTITY && ((MESSAGE_PAYLOAD_WORD *)data)->firstWord != (dword)m_owner)
        {
            byte initialized = Init(m_owner, (PLAYER *)((MESSAGE_PAYLOAD_WORD *)data)->firstWord);
            if (!initialized)
                Release();
            return initialized;
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_logObject->AppendTrace((void *)exceptionCode);
        g_logObject->AppendTrace((void *)g_traceBoardingProcessMessageData);
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)g_traceBoardingProcessMessageData);
        throw;
    }
}

long CBoarding::ProcessMessage(dword Msg, dword wParam, dword lParam)
{
    try
    {
        switch (Msg)
        {
            case WM_KEYDOWN:
                if (!m_battleOn)
                {
                    wParam = m_keyTable->Find(2, (int)wParam);
                    m_actorLeft->OnKeyDown((int)wParam);
                    m_actorRight->OnKeyDown((int)wParam);
                }
                break;
            case WM_KEYUP:
                if (!m_battleOn)
                {
                    wParam = m_keyTable->Find(2, (int)wParam);
                    m_actorLeft->OnKeyUp((int)wParam);
                    m_actorRight->OnKeyUp((int)wParam);
                }
                else
                {
                    if ((wParam == VK_SPACE || wParam == VK_RETURN) && m_endKeyDelay <= 0)
                        m_battleTimeLeft = 0;
                }
                break;
            case WM_MOUSEMOVE:
                if (!m_battleOn)
                {
                    BRD_POINT point;
                    m_api->GetCursorState(&point);
                    m_camera.AddDelta((float)(WordToInt(lParam) - point.x), (float)((int)(lParam >> 16) - point.y));
                }
                break;
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_logObject->AppendTrace((void *)exceptionCode);
        g_logObject->AppendTrace((void *)g_traceBoardingProcessMessageArgs);
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)g_traceBoardingProcessMessageArgs);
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
    catch (int exceptionCode)
    {
        g_logObject->AppendTrace((void *)exceptionCode);
        g_logObject->AppendTrace((void *)g_traceBoardingRealize);
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)g_traceBoardingRealize);
        throw;
    }
}

static inline void ActivateActor(CActorController *actor)
{
    if (actor->m_health > 0.0f)
        actor->m_stopped = 0;
}

long CBoarding::Execute(dword DeltaTime)
{
    try
    {
        float seconds = (float)DeltaTime * 0.001f;
        m_totalTime = seconds + m_totalTime;

        if (m_introTimer >= 0)
        {
            m_introTimer += (int)DeltaTime;
            if (m_introTimer > 2000)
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
                return 0;
            }
            else
            {
                if (m_battleOn)
                {
                    if (m_endKeyDelay > 0)
                        m_endKeyDelay -= (int)DeltaTime;
                    if (m_orbitSpeed < 1.0f)
                    {
                        m_orbitSpeed = (float)DeltaTime * (m_playerWon ? 0.001f : 0.000099999997f) + m_orbitSpeed;
                    }
                    else
                    {
                        m_orbitSpeed = 1.0f;
                    }

                    float orbitStep = (float)DeltaTime * (m_playerWon ? 3.0f : 1.0f) * m_orbitSpeed;
                    m_camera.AddDelta(m_cameraDirection ? orbitStep * -0.2f : orbitStep * 0.2f,
                                      orbitStep * 0.0099999998f);
                    m_battleTimeLeft -= (int)DeltaTime;
                    if (m_battleTimeLeft < 0)
                        EndBoarding();
                }

                if (m_lightObj)
                {
                    m_lightTimer += (int)DeltaTime;
                    if (m_lightTimer > 50)
                    {
                        m_lightObj->unk_18 = 0.0f;
                        float lightOffset = (float)rand() * m_lightScale * 0.000030518509f;
                        lightOffset = lightOffset - m_lightObj->intensity;
                        float maxOffset = (float)m_lightTimer * m_lightScale * 0.001f;
                        if (lightOffset > maxOffset)
                            lightOffset = maxOffset;
                        if (lightOffset < -maxOffset)
                            lightOffset = -maxOffset;
                        m_lightObj->intensity = lightOffset + m_lightObj->intensity;
                        m_lightTimer = 0;
                    }
                }

                if (m_startTimer < 0)
                {
                    if (!m_started)
                    {
                        ActivateActor(m_actorLeft);
                        ActivateActor(m_actorRight);
                        m_started = 1;
                    }
                }
                else
                {
                    m_startTimer -= (int)DeltaTime;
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
                        if (m_hitTimer <= 0)
                        {
                            m_hitTimer += 500;
                            float leftDamage = m_actorLeft->CalcDamage();
                            if (m_actorLeft->m_attackSkill > 0.5f)
                            {
                                if (m_actorLeft->GetHealth() < 0.25f)
                                {
                                    if (leftDamage * 10.0f > m_actorLeft->GetHealth())
                                    {
                                        if (m_actorLeft->GetPower() < 0.40000001f
                                            && HitCheck(m_actorLeft->m_attackSkill, leftDamage,
                                                        m_actorLeft->GetHealth()))
                                        {
                                            m_hitActor = m_actorLeft;
                                            m_actorLeft->m_energyLevel = 10.0f;
                                            m_hitEnabled = 0;
                                        }
                                    }
                                }
                            }
                            else
                            {
                                if (m_actorRight->m_attackSkill > 0.5f)
                                {
                                    float rightDamage = m_actorRight->CalcDamage();
                                    if (m_actorRight->GetHealth() < 0.25f)
                                    {
                                        if (rightDamage * 10.0f > m_actorRight->GetHealth())
                                        {
                                            if (m_actorRight->GetPower() < 0.40000001f
                                                && HitCheck(m_actorRight->m_attackSkill, rightDamage,
                                                            m_actorRight->GetHealth()))
                                            {
                                                m_hitActor = m_actorRight;
                                                m_actorRight->m_energyLevel = 10.0f;
                                                m_hitEnabled = 0;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        else
                        {
                            m_hitTimer -= (int)DeltaTime;
                        }
                    }

                    if (m_hitActor)
                    {
                        float stay = 3.0f - m_hitActor->m_attackSkill;
                        if (stay < 1.0f)
                            stay = 1.0f;
                        m_hitActor->m_energyLevel -= stay * seconds * 0.1f;
                        if (m_hitActor->m_energyLevel < 0.5f)
                            m_hitActor->m_energyLevel = 0.5f;
                    }
                }

                if (seconds < 0.0099999998f)
                    seconds = 0.0099999998f;
                m_camera.Update(seconds);
            }
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_logObject->AppendTrace((void *)exceptionCode);
        g_logObject->AppendTrace((void *)g_traceBoardingExecute);
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)g_traceBoardingExecute);
        throw;
    }
}

void CBoarding::OnActorEvent(CActorController *actor)
{
    if (m_actorLeft == actor)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_BLOOD_SPAWN, m_texBlood, m_modelRight, (char *)0);
    }
    if (m_actorRight == actor)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_BLOOD_SPAWN, m_texBlood, m_modelLeft, (char *)0);
    }
}

void CBoarding::OnActorSide(char side, CActorController *actor)
{
    OnInvoke(side ? (void *)"swout" : (void *)"swin");
    if (m_actorLeft == actor)
        m_hookLeft->ToggleSwords(side);
    if (m_actorRight == actor)
        m_hookRight->ToggleSwords(side);
}

void CBoarding::OnActorHit(CActorController *actor)
{
    if (m_battleOn)
        return;
    m_endKeyDelay = 1000;
    m_texShader = m_api->CreateEntityDefault("shader", 0x200, 0);
    m_battleOn = 1;
    if (actor != m_actorLeft)
    {
        m_playerWon = 1;
        m_battleTimeLeft = 1800;
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_PARAMETER, m_texShader, 0, "lll", -1, 1, 3000);
    }
    else
    {
        m_playerWon = 0;
        m_battleTimeLeft = 2500;
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_PARAMETER, m_texShader, 0, "lll", -1, 1, 4000);
    }

    float angle = m_dir.y;
    float rounded;
    if (angle >= 0.0f)
        rounded = TruncToFloat(angle * 0.15915494f + 0.5f);
    else
        rounded = TruncToFloat(angle * 0.15915494f - 0.5f);
    float remainder = angle;
    remainder = remainder - rounded * 6.2831855f;
    m_cameraDirection = (remainder >= 0.0f);
    m_orbitSpeed = 0.0f;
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
                LAYER_DATA *view = (LAYER_DATA *)m_renderService->GetLayerData();
                if (view)
                {
                    memcpy(view, &m_viewSave, sizeof(m_viewSave));
                    if (view->m_alphaRamp)
                        *view->m_alphaRamp = m_savedViewChar;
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
    catch (char *errorText)
    {
        g_logObject->AppendTrace(errorText);
        g_logObject->AppendTrace((void *)g_traceBoardingRelease);
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)g_traceBoardingRelease);
        throw;
    }
}

int CBoarding::CreateLight(const CVECTOR &pos, const CVECTOR &spect, long flags, float intensity, float attenuation)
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
    catch (int exceptionCode)
    {
        g_logObject->AppendTrace((void *)exceptionCode);
        g_logObject->AppendTrace((void *)g_traceBoardingCreateLight);
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)g_traceBoardingCreateLight);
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
        if (m_owner && m_rival)
        {
            if (m_playerWon)
            {
                m_owner->UpdateExperience(m_ratio);
                m_owner->m_ship.m_crewRatio = (float)m_owner->m_ship.m_crewCur / (float)m_owner->m_ship.m_crewMax;
                PlayMovie(m_endAction);
                m_endAction[0] = 0;
                if (m_fort)
                {
                    PLAYER *player = m_owner;
                    size_t nameLength = strlen(player->m_profile.m_location.m_name);
                    if (nameLength + 1 < sizeof(player->m_profile.m_location.m_name))
                    {
                        player->m_profile.m_location.m_name[nameLength] = '_';
                        player->m_profile.m_location.m_name[nameLength + 1] = 0;
                    }
                    player->m_profile.m_location.m_type = PLAYER_LOCATION_TYPE_STREET;
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, MSG_CORE_SET_LOCATION, 5, 0, "s",
                                                     sizeof(player->m_profile.m_location),
                                                     player->m_profile.m_location.m_name);
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, MSG_CORE_ACTIVATE_INTERFACE, 5, 0, (char *)0);
                }
                else
                {
                    char *ransack = "ransack";
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, MSG_ENGINE_EVENT, 5, 0, "ll",
                                                     ENGINE_EVENT_BOARDING_ENDED, m_rival);
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, MSG_CORE_SHOW_INTERFACE, 5, 0, "ss", strlen(ransack) + 1,
                                                     ransack, strlen(ransack) + 1, ransack);
                }
            }
            else
            {
                (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, MSG_ENGINE_EVENT, 5, 0, "ll", ENGINE_EVENT_BOARDING_ENDED,
                                                 m_owner);
            }
        }
        else
        {
            PLAYER *realPlayer = m_owner;
            if (realPlayer && realPlayer->m_ship.m_crewCur)
            {
                if (realPlayer->m_profile.m_location.m_type == PLAYER_LOCATION_TYPE_FORT)
                {
                    size_t nameLength = strlen(realPlayer->m_profile.m_location.m_name);
                    if (nameLength + 1 < sizeof(realPlayer->m_profile.m_location.m_name))
                    {
                        realPlayer->m_profile.m_location.m_name[nameLength] = '_';
                        realPlayer->m_profile.m_location.m_name[nameLength + 1] = 0;
                    }
                    realPlayer->m_profile.m_location.m_type = PLAYER_LOCATION_TYPE_STREET;
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, MSG_CORE_SET_LOCATION, 5, 0, "s",
                                                     sizeof(realPlayer->m_profile.m_location),
                                                     realPlayer->m_profile.m_location.m_name);
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, MSG_CORE_ACTIVATE_INTERFACE, 5, 0, (char *)0);
                }
                else
                {
                    char *ransack = "ransack";
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, MSG_ENGINE_EVENT, 5, 0, "ll",
                                                     ENGINE_EVENT_BOARDING_ENDED, m_rival);
                    (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, MSG_CORE_SHOW_INTERFACE, 5, 0, "ss", strlen(ransack) + 1,
                                                     ransack, strlen(ransack) + 1, ransack);
                }
            }
            else
            {
                (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, MSG_ENGINE_EVENT, 5, 0, "ll", ENGINE_EVENT_BOARDING_ENDED,
                                                 m_owner);
            }
        }
        m_ended = 1;
    }
    catch (int exceptionCode)
    {
        g_logObject->AppendTrace((void *)exceptionCode);
        g_logObject->AppendTrace((void *)g_traceBoardingEndBoarding);
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)g_traceBoardingEndBoarding);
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
        (VAPI_SEND_MESSAGE_OF(dispatch))(dispatch, MSG_CORE_LOAD_ACTION, 0, 0, "s", strlen(actionName) + 1, actionName);
    }
    catch (int exceptionCode)
    {
        g_logObject->AppendTrace((void *)exceptionCode);
        g_logObject->AppendTrace((void *)g_traceBoardingPlayMovie);
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)g_traceBoardingPlayMovie);
        throw;
    }
}

byte CBoarding::HitCheck(float attackSkill, float damage, float actorHealth)
{
    if (m_totalTime < 5.0f)
        return 0;
    float chanceLimit = attackSkill - 0.45f;
    if (actorHealth != 0.0f)
        chanceLimit = (damage / actorHealth) * chanceLimit;
    if (chanceLimit > 5.0f)
        chanceLimit = 5.0f;
    chanceLimit = chanceLimit * m_totalTime * 0.00133333332f;
    if (chanceLimit > 0.300000012f)
        chanceLimit = 0.300000012f;
    int randomValue = rand();
    float chance = (float)randomValue * 0.000030518509f;
    return chance > 0.100000001f && chance < chanceLimit + 0.100000001f;
}

__declspec(dllexport) Entity *CreateEntity()
{
    CBoarding *obj = new CBoarding();
    if (obj)
        return static_cast<Entity *>(obj);
    return 0;
}
