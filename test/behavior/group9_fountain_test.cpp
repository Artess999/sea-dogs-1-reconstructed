#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "camera.h"
#include "engine_views.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "FOUNTAIN.h"

class Group9FountainService : public FakeService
{
public:
    int m_alphaArgCalls;
    dword m_stage;
    dword m_stateType;
    dword m_stateValue;
    dword m_lastRenderState;
    dword m_lastRenderValue;

    Group9FountainService()
        : m_alphaArgCalls(0), m_stage(0), m_stateType(0), m_stateValue(0), m_lastRenderState(0), m_lastRenderValue(0)
    {
    }

    virtual void SetTextureStageState(dword stage, dword type, dword value)
    {
        if (stage == 0 && type == TEXTURE_STAGE_ALPHAARG1)
        {
            ++m_alphaArgCalls;
            m_stage = stage;
            m_stateType = type;
            m_stateValue = value;
        }
    }

    virtual void SetRenderState(dword state, dword value)
    {
        m_lastRenderState = state;
        m_lastRenderValue = value;
    }
};

class Group9FountainApi : public FakeVapi
{
public:
    ENGINE_CAMERA_RECORD m_view;

    Group9FountainApi()
    {
        memset(&m_view, 0, sizeof(m_view));
    }

    virtual long GetLayerId() { return 0; }
    virtual long GetCameraSlotByIndex(long) { return 0; }
    virtual void *GetCamera(dword) { return &m_view; }
};

SD1_TEST(group9_fountain_realize_restores_alpha_arg1)
{
    FOUNTAIN fountain;
    Group9FountainApi api;
    Group9FountainService service;
    fountain.m_api = &api;
    fountain.m_renderer = &service;
    for (int i = 0; i < fountain.m_count; ++i)
        fountain.m_particles[i].active = 0;
    SD1_CHECK_INT(fountain.Realize(16, 0), 0);
    SD1_CHECK_INT(service.m_alphaArgCalls, 1);
    SD1_CHECK_INT(service.m_stateValue, RENDER_TA_TEXTURE);
    SD1_CHECK_INT(service.m_lastRenderState, RENDER_STATE_CULLMODE);
    SD1_CHECK_INT(service.m_lastRenderValue, RENDER_CULL_CCW);
}
