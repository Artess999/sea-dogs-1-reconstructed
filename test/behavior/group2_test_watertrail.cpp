#include "test_framework.h"
#include <windows.h>
#include <new.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "WaterTrail/WATER_TRAIL.h"
#include "message_cursor.h"

BOOL SEA::Init(void *)
{
    return 0;
}

long SEA::Execute(dword)
{
    return 0;
}

long SEA::Realize(dword, long)
{
    return 0;
}

long SEA::ProcessMessage(LPBYTE)
{
    return 0;
}

float SEA::WaveHeight(float, float)
{
    return 0.0f;
}

dword SEA::SetSaved(dword)
{
    return 0;
}

void SEA::f9(dword, dword, dword, dword, dword)
{
}

dword SEA::GetSaved()
{
    return 0;
}

class WaterTrailTestApi : public FakeVapi
{
public:
    WaterTrailTestApi()
    {
        camera = 0;
        layerId = 0;
    }
    virtual long GetLayerId() { return layerId; }
    virtual void *GetCamera(dword) { return camera; }
    virtual long GetCameraSlotByIndex(long) { return 0; }
    virtual long FindEntityByName(const char *, const char *) { return -1; }
    virtual dword GetEntity(dword) { return 0; }
    virtual long FindRoot(long) { return 0; }
    void *camera;
    long layerId;
};

class WaterTrailTestService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 1; }
};

SD1_TEST(watertrail_constructor_and_reset_guard_state)
{
    void *storage = malloc(sizeof(WATER_TRAIL));
    memset(storage, 0x7F, sizeof(WATER_TRAIL));
    WATER_TRAIL *trail = new (storage) WATER_TRAIL;
    SD1_CHECK(trail->m_coordinator == 0);
    SD1_CHECK(trail->m_api == 0);
    SD1_CHECK(trail->m_renderService == 0);
    trail->ResetTrail();
    SD1_CHECK_INT(trail->ProcessMessage(0), 0);

    char message[64];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_WATER_TRAIL_RESET;
    SD1_CHECK_INT(trail->ProcessMessage((LPBYTE)message), 0);
    trail->~WATER_TRAIL();
    free(storage);
}

SD1_TEST(watertrail_execute_and_realize_guard_mismatched_entities)
{
    WaterTrailTestApi api;
    WaterTrailTestService service;
    WATER_TRAIL trail;
    trail.m_api = &api;
    trail.m_renderService = &service;
    trail.m_refId = (dword)-1;

    TRAIL_WORLD_ENTITY ship;
    memset(&ship, 0, sizeof(ship));
    TRAIL_WORLD_ENTITY emitter;
    memset(&emitter, 0, sizeof(emitter));

    trail.shipEntity = &ship;
    trail.emitterEntity = 0;
    SD1_CHECK_INT(trail.Execute(16), 0);

    trail.shipEntity = 0;
    trail.emitterEntity = &emitter;
    SD1_CHECK_INT(trail.Execute(16), 0);

    trail.shipEntity = &ship;
    trail.emitterEntity = &emitter;
    api.camera = 0;
    SD1_CHECK_INT(trail.Realize(16, 0), 0);

    ENGINE_CAMERA_RECORD camera;
    memset(&camera, 0, sizeof(camera));
    camera.m_width = 1.0f;
    camera.m_tan = 1.0f;
    api.camera = &camera;
    trail.m_coordinator = 0;
    SD1_CHECK_INT(trail.Realize(16, 0), 0);
}
