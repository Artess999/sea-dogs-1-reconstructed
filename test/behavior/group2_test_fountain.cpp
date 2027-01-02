#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "FOUNTAIN.h"

class FountainTestService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 1; }
};

class FountainTestApi : public FakeVapi
{
public:
    FountainTestApi()
    {
        camera = 0;
        layerId = 0;
    }
    virtual long GetLayerId() { return layerId; }
    virtual void *GetCamera(dword) { return camera; }
    virtual long GetCameraSlotByIndex(long) { return 0; }
    void *camera;
    long layerId;
};

SD1_TEST(fountain_process_message_guards_null_data)
{
    FOUNTAIN fountain;
    SD1_CHECK_INT(fountain.ProcessMessage(0), 0);
}

SD1_TEST(fountain_spawn_extends_particle_storage)
{
    FOUNTAIN fountain;
    for (int particleIndex = 0; particleIndex < fountain.m_count; ++particleIndex)
        fountain.m_particles[particleIndex].active = 1;
    int oldCount = fountain.m_count;
    fountain.Spawn(2.0f, 3.0f);
    SD1_CHECK_INT(fountain.m_count, oldCount + FOUNTAIN_SPAWN_CHUNK);
    SD1_CHECK_INT(fountain.m_particles[oldCount].active, 1);
    SD1_CHECK_NEAR(fountain.m_particles[oldCount].x, 2.0f, 0.0001f);
    SD1_CHECK_NEAR(fountain.m_particles[oldCount].z, 3.0f, 0.0001f);
}

SD1_TEST(fountain_realize_guards_missing_camera)
{
    FOUNTAIN fountain;
    FountainTestApi api;
    FountainTestService service;
    fountain.m_api = &api;
    fountain.m_renderer = &service;
    SD1_CHECK_INT(fountain.Realize(16, 0), 0);
}
