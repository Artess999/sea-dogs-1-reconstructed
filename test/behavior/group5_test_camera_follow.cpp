#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "log.h"
#include "sound_api.h"
#include "CAMERA_FOLLOW.h"

static SHORT g_controlKeyState = 0;

extern "C" SHORT __stdcall GetAsyncKeyState(int vKey)
{
    if (vKey == VK_CONTROL)
        return g_controlKeyState;
    return 0;
}

static long __stdcall Group5CoordinatorGetInt(long index)
{
    return index == 13 ? 0x10 : 0;
}

static void initializeFakeCoordinator(void *memory)
{
    static void *vtable[32];
    for (int i = 0; i < 32; ++i)
        vtable[i] = (void *)Group5CoordinatorGetInt;
    memset(memory, 0, 0x200);
    *(void **)memory = vtable;
}

class Group5CameraService : public FakeService
{
public:
    Group5CameraService()
    {
        trackIsNull = true;
        frameCount = 1;
        hitList = 0;
        hitCount = 0;
        collisionCalls = 0;
    }

    virtual long GetTrack(dword outVertices, dword outTriangles, dword, dword)
    {
        if (trackIsNull)
            return 0;
        *(Vertex3DF **)outVertices = 0;
        *(Triangle3DF **)outTriangles = 0;
        return 0;
    }
    virtual long GetFrameCount(dword) { return frameCount; }
    virtual long QueryCollision(dword, dword, dword, dword outCount, dword, dword)
    {
        ++collisionCalls;
        *(int *)outCount = hitCount;
        return (long)hitList;
    }
    virtual long SetAnimIndex(dword, dword) { return 0; }
    virtual void SetGamma(float) {}
    virtual void UpdateCamera(long, const void *) {}
    virtual void UpdateEntityTransform(dword) {}

    bool trackIsNull;
    long frameCount;
    CAMERA_MESH_ENTRY *hitList;
    int hitCount;
    int collisionCalls;
};

class Group5CameraApi : public FakeVapi
{
public:
    Group5CameraApi()
    {
        service = 0;
        sound = 0;
        dispatch = 0;
        lookEntity = 0;
        lookEntityHandle = -1;
        entityHandle = -1;
        entity = 0;
        config = 0;
        shipHandle = -1;
        nextEntityResult = -1;
    }

    virtual void *GetLog() { return &log; }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return service;
        if (interfaceType == 3)
            return sound;
        return 0;
    }
    virtual void *GetCoreInterface(long) { return dispatch; }
    virtual void *GetGameConfig() { return config; }
    virtual dword GetEntity(dword handle)
    {
        if (lookEntity && (long)handle == lookEntityHandle)
            return (dword)lookEntity;
        if (entity && (long)handle == entityHandle)
            return (dword)entity;
        return 0;
    }
    virtual long FindEntityByName(const char *moduleName, const char *)
    {
        if (strcmp(moduleName, "ship") == 0)
            return shipHandle;
        return -1;
    }
    virtual long SelectNextEntity() { return nextEntityResult; }
    virtual long UpdateCamera(long, const void *) { return 0; }
    virtual void SetupCursor(long, void *) {}
    virtual long SetWatcher(long, long, long) { return 0; }
    virtual long GetCursorState(void *) { return 0; }

    Group5CameraService *service;
    SOUND_API *sound;
    VAPI_DISPATCH_OBJECT *dispatch;
    GAME_ENTITY *lookEntity;
    long lookEntityHandle;
    GAME_ENTITY *entity;
    long entityHandle;
    ENGINE_CONFIG *config;
    long shipHandle;
    long nextEntityResult;
    LOG log;
};

static long __cdecl CameraNullControlsDispatch(void *, long, long, long, char *, ...)
{
    return 0;
}

SD1_TEST(camera_init_rejects_null_api)
{
    Camera *camera = new Camera;
    SD1_CHECK(camera->m_api == 0);
    SD1_CHECK_INT(camera->Init(0), 0);
    SD1_CHECK(camera->m_api == 0);
    delete camera;
}

SD1_TEST(camera_init_rejects_missing_controls)
{
    Group5CameraService service;
    SOUND_API sound;
    Group5CameraApi api;
    api.service = &service;
    api.sound = &sound;
    VAPI_DISPATCH_TABLE table;
    memset(&table, 0, sizeof(table));
    table.Send_Message = CameraNullControlsDispatch;
    VAPI_DISPATCH_OBJECT dispatch;
    dispatch.table = &table;
    api.dispatch = &dispatch;

    Camera *camera = new Camera;
    SD1_CHECK_INT(camera->Init(&api), 0);
    delete camera;
}

SD1_TEST(camera_trace_missing_track_returns_far_value)
{
    Group5CameraService service;
    Group5CameraApi api;
    api.service = &service;
    Camera *camera = new Camera;
    camera->m_api = &api;
    camera->m_renderService = &service;
    service.trackIsNull = true;
    Vertex3DF *vertices = 0;
    Triangle3DF *triangles = 0;
    CVECTOR position;
    memset(&position, 0, sizeof(position));
    float distance = camera->trace(5, &vertices, &triangles, &position);
    SD1_CHECK_NEAR(distance, 999.9990234375f, 0.01f);
    delete camera;
}

SD1_TEST(camera_move_ignores_missing_hit_entity)
{
    Group5CameraService service;
    Group5CameraApi api;
    api.service = &service;
    CAMERA_MESH_ENTRY hits[1];
    hits[0].entityId = 99;
    hits[0].packedInfo = 0;
    service.hitList = hits;
    service.hitCount = 1;

    Camera *camera = new Camera;
    camera->m_api = &api;
    camera->m_renderService = &service;
    CVECTOR previous(1.0f, 2.0f, 3.0f);
    CVECTOR target(4.0f, 5.0f, 6.0f);
    CVECTOR result = camera->Move(previous, target);
    SD1_CHECK_NEAR(result.x, previous.x, 0.0001f);
    SD1_CHECK_NEAR(result.y, previous.y, 0.0001f);
    SD1_CHECK_NEAR(result.z, previous.z, 0.0001f);
    delete camera;
}

SD1_TEST(camera_execute_look_mode_missing_track_uses_current_position)
{
    Group5CameraService service;
    SOUND_API sound;
    Group5CameraApi api;
    api.service = &service;
    api.sound = &sound;
    GAME_ENTITY lookEntity;
    memset(&lookEntity, 0, sizeof(lookEntity));
    lookEntity.m_handle = 50;
    api.lookEntity = &lookEntity;
    api.lookEntityHandle = 7;

    Camera *camera = new Camera;
    camera->m_api = &api;
    camera->m_renderService = &service;
    camera->m_soundService = &sound;
    camera->m_lookMode = 1;
    camera->m_controlsEnabled = 1;
    camera->m_lookTargetId = 7;
    camera->m_lastTargetId = -1;
    camera->m_targetId = -1;
    camera->m_viewScale = 1.2f;
    camera->m_currentPos.x = 1.0f;
    camera->m_currentPos.y = 2.0f;
    camera->m_currentPos.z = 3.0f;
    camera->m_pos.x = 9.0f;
    camera->m_pos.y = 9.0f;
    camera->m_pos.z = 9.0f;
    SD1_CHECK_INT(camera->Execute(0), 1);
    SD1_CHECK_NEAR(camera->m_pos.x, 1.0f, 0.0001f);
    SD1_CHECK_NEAR(camera->m_pos.y, 2.0f, 0.0001f);
    SD1_CHECK_NEAR(camera->m_pos.z, 3.0f, 0.0001f);
    delete camera;
}

SD1_TEST(camera_key_look_exit_ignores_missing_attached_entity)
{
    Group5CameraService service;
    SOUND_API sound;
    Group5CameraApi api;
    api.service = &service;
    api.sound = &sound;
    GAME_ENTITY targetEntity;
    memset(&targetEntity, 0, sizeof(targetEntity));
    targetEntity.m_radius = 1.0f;
    api.entity = &targetEntity;
    api.entityHandle = 7;

    KEY_TABLE controls;
    memset(&controls, 0, sizeof(controls));
    controls.m_entries[9].m_type = 0;
    controls.m_entries[9].m_primaryKey = 'A';

    Camera *camera = new Camera;
    camera->m_api = &api;
    camera->m_renderService = &service;
    camera->m_soundService = &sound;
    camera->m_controls = &controls;
    camera->m_lookMode = 1;
    camera->m_refId = 123;
    camera->m_targetId = 7;
    camera->m_targetMarkerId = -1;
    camera->m_currentPos.x = 5.0f;
    camera->m_currentPos.y = 6.0f;
    camera->m_currentPos.z = 7.0f;
    camera->m_pos.x = 4.0f;
    camera->m_pos.y = 5.0f;
    camera->m_pos.z = 6.0f;
    SD1_CHECK_INT(camera->ProcessMessage(WM_KEYDOWN, 'A', 0), 0);
    SD1_CHECK_INT(camera->m_refId, -1);
    SD1_CHECK_NEAR(camera->m_currentPos.x, 5.0f, 0.0001f);
    delete camera;
}

SD1_TEST(camera_process_message_target_missing_track)
{
    Group5CameraService service;
    Group5CameraApi api;
    api.service = &service;
    GAME_ENTITY targetEntity;
    memset(&targetEntity, 0, sizeof(targetEntity));
    api.entity = &targetEntity;
    api.entityHandle = 7;
    service.trackIsNull = true;

    Camera *camera = new Camera;
    camera->m_api = &api;
    camera->m_renderService = &service;
    camera->m_pos.x = 9.0f;
    camera->m_pos.y = 8.0f;
    camera->m_pos.z = 7.0f;

    CAMERA_FOLLOW_MESSAGE message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_CAMERA_FOLLOW_SET_TARGET;
    message.params[0].dwordValue = 1;
    message.params[1].dwordValue = 7;
    SD1_CHECK_INT(camera->ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_NEAR(camera->m_pos.x, 9.0f, 0.0001f);
    SD1_CHECK_NEAR(camera->m_pos.y, 8.0f, 0.0001f);
    SD1_CHECK_NEAR(camera->m_pos.z, 7.0f, 0.0001f);
    delete camera;
}

SD1_TEST(camera_control_l_loop_ignores_missing_entity)
{
    Group5CameraService service;
    SOUND_API sound;
    Group5CameraApi api;
    api.service = &service;
    api.sound = &sound;
    api.shipHandle = 7;
    api.nextEntityResult = -1;

    unsigned char coordinatorMemory[0x200];
    initializeFakeCoordinator(coordinatorMemory);

    KEY_TABLE controls;
    memset(&controls, 0, sizeof(controls));

    Camera *camera = new Camera;
    camera->m_api = &api;
    camera->m_renderService = &service;
    camera->m_soundService = &sound;
    camera->m_controls = &controls;
    camera->m_coordinator = (COORDINATOR *)coordinatorMemory;
    g_controlKeyState = (SHORT)0x8000;
    SD1_CHECK_INT(camera->ProcessMessage(WM_KEYDOWN, 'L', 0), 0);
    g_controlKeyState = 0;
    delete camera;
}

SD1_TEST(camera_key_look_enter_missing_track)
{
    Group5CameraService service;
    SOUND_API sound;
    Group5CameraApi api;
    api.service = &service;
    api.sound = &sound;
    GAME_ENTITY lookEntity;
    memset(&lookEntity, 0, sizeof(lookEntity));
    api.entity = &lookEntity;
    api.entityHandle = 7;
    service.trackIsNull = true;

    KEY_TABLE controls;
    memset(&controls, 0, sizeof(controls));
    controls.m_entries[9].m_type = 0;
    controls.m_entries[9].m_primaryKey = 'A';

    Camera *camera = new Camera;
    camera->m_api = &api;
    camera->m_renderService = &service;
    camera->m_soundService = &sound;
    camera->m_controls = &controls;
    camera->m_lookMode = 0;
    camera->m_lookTargetId = 7;
    camera->m_targetId = -1;
    camera->m_targetMarkerId = -1;
    camera->m_savedLookPos.x = 0.0f;
    camera->m_savedLookPos.y = 0.0f;
    camera->m_savedLookPos.z = 0.0f;
    camera->m_pos.x = 4.0f;
    camera->m_pos.y = 5.0f;
    camera->m_pos.z = 6.0f;
    SD1_CHECK_INT(camera->ProcessMessage(WM_KEYDOWN, 'A', 0), 0);
    SD1_CHECK_NEAR(camera->m_pos.x, 4.0f, 0.0001f);
    SD1_CHECK_NEAR(camera->m_pos.y, 5.0f, 0.0001f);
    SD1_CHECK_NEAR(camera->m_pos.z, 6.0f, 0.0001f);
    delete camera;
}
