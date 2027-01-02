#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "cam_twn/CAM_TWN.h"

class Group4CamService : public FakeService
{
public:
    Group4CamService() : m_traceResult(0.5f)
    {
    }

    virtual float TraceModel(dword, dword, dword, dword, dword, dword, dword, dword)
    {
        return m_traceResult;
    }

    float m_traceResult;
};

class Group4CamExtra : public FakeVapi
{
public:
    virtual long __cdecl Send_Message(long, long, long, char *, ...)
    {
        return 0;
    }
};

class Group4CamApi : public FakeVapi
{
public:
    Group4CamApi()
        : m_renderService(0), m_soundService(0), m_core(0), m_zombiId(-1), m_drunkardId(-1), m_entity1(0),
          m_entity2(0), m_nextEntity(-1)
    {
    }

    virtual long GetLayerId()
    {
        return 0;
    }

    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return m_renderService;
        if (interfaceType == 3)
            return m_soundService;
        return 0;
    }

    virtual void *GetCoreInterface(long)
    {
        return m_core;
    }

    virtual void *GetLog()
    {
        return 0;
    }

    virtual long FindEntityByName(const char *name, const char *)
    {
        if (strcmp(name, "zombi") == 0)
            return m_zombiId;
        if (strcmp(name, "drunkard") == 0)
            return m_drunkardId;
        return -1;
    }

    virtual dword GetEntity(dword handle)
    {
        if ((long)handle == 1)
            return (dword)m_entity1;
        if ((long)handle == 2)
            return (dword)m_entity2;
        return 0;
    }

    virtual long SelectNextEntity()
    {
        return m_nextEntity;
    }

    Group4CamService *m_renderService;
    SOUND_API *m_soundService;
    Group4CamExtra *m_core;
    long m_zombiId;
    long m_drunkardId;
    GAME_ENTITY *m_entity1;
    GAME_ENTITY *m_entity2;
    long m_nextEntity;
};

SD1_TEST(cam_twn_init_null_api_and_missing_services_are_safe)
{
    CAM_TWN *camera = new CAM_TWN;
    SD1_CHECK_INT(camera->Init(0), 0);
    delete camera;

    Group4CamApi api;
    Group4CamService service;
    SOUND_API sound;
    api.m_renderService = 0;
    api.m_soundService = 0;
    CAM_TWN noServices;
    SD1_CHECK_INT(noServices.Init(&api), 0);
    api.m_renderService = &service;
    SD1_CHECK_INT(noServices.Init(&api), 0);
    api.m_renderService = 0;
    api.m_soundService = &sound;
    SD1_CHECK_INT(noServices.Init(&api), 0);
}

SD1_TEST(cam_twn_check_zombi_and_execute_handle_missing_entities)
{
    CAM_TWN camera;
    Group4CamApi api;
    Group4CamService service;
    SOUND_API sound;
    camera.m_api = &api;
    camera.m_renderService = &service;
    camera.m_soundService = &sound;
    camera.m_value[0] = 0.0f;
    camera.m_value[2] = 0.0f;
    api.m_zombiId = 5;
    api.m_drunkardId = -1;
    api.m_nextEntity = -1;
    api.m_entity1 = 0;
    api.m_entity2 = 0;
    SD1_CHECK_INT(camera.CheckZombi(), 0);

    camera.m_active = 1;
    camera.m_useFixedMan = 1;
    camera.m_fixedManId = 1;
    camera.m_cameraLocked = 0;
    camera.m_positionInitialized = 0;
    SD1_CHECK_INT(camera.Execute(0), 1);
}

SD1_TEST(cam_twn_free_pos_handles_nulls_and_no_hit_path)
{
    CAM_TWN camera;
    Group4CamApi api;
    Group4CamService service;
    camera.m_api = &api;
    camera.m_renderService = &service;
    camera.m_contextId = 0;
    api.m_entity1 = 0;
    api.m_entity2 = 0;
    SD1_CHECK_NEAR(camera.chaek_free_pos(1, 2), 0.0f, 0.001f);

    GAME_ENTITY targetActor;
    GAME_ENTITY endEntity;
    targetActor.m_pos.x = 0.0f;
    targetActor.m_pos.y = 0.0f;
    targetActor.m_pos.z = 0.0f;
    endEntity.m_pos.x = 1.0f;
    endEntity.m_pos.y = 0.0f;
    endEntity.m_pos.z = 0.0f;
    api.m_entity1 = &targetActor;
    api.m_entity2 = &endEntity;
    camera.m_freePosActive = 1;
    SD1_CHECK_NEAR(camera.chaek_free_pos(1, 2), 1.0f + 3.14159265f, 0.001f);
    SD1_CHECK_INT(camera.m_freePosActive, 0);
}
