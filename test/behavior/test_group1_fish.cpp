#include "test_framework.h"
#include <windows.h>
#include <new.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "FISH/FISH.h"

class FishService : public FakeService
{
public:
    FishService() : m_transformCount(0), m_animateCount(0) {}

    int m_transformCount;
    int m_animateCount;

    virtual void ApplyTransform(dword)
    {
        ++m_transformCount;
    }

    virtual void AnimateInstance(dword)
    {
        ++m_animateCount;
    }
};

class FishVapi : public FakeVapi
{
public:
    FishVapi()
        : m_service(0), m_camera(0), m_resourceHandle(5), m_islandId(-1), m_coordinatorId(-1), m_seaId(-1),
          m_entity(0)
    {
    }

    FishService *m_service;
    ENGINE_CAMERA_RECORD *m_camera;
    long m_resourceHandle;
    long m_islandId;
    long m_coordinatorId;
    long m_seaId;
    dword m_entity;

    virtual void *GetService(long, long)
    {
        return m_service;
    }

    virtual long GetLayerId()
    {
        return 0;
    }

    virtual long LoadResourceByName(long, const char *)
    {
        return m_resourceHandle;
    }

    virtual void *GetCamera(dword)
    {
        return m_camera;
    }

    virtual long FindEntityByName(const char *name, const char *)
    {
        if (strcmp(name, "island") == 0)
            return m_islandId;
        if (strcmp(name, "coordinator") == 0)
            return m_coordinatorId;
        if (strcmp(name, "sea") == 0)
            return m_seaId;
        return -1;
    }

    virtual dword GetEntity(dword)
    {
        return m_entity;
    }
};

SD1_TEST(fish_init_initializes_flags_before_setting_bit)
{
    void *memory = malloc(sizeof(FISH));
    memset(memory, 0xFF, sizeof(FISH));
    FISH *fish = new (memory) FISH;
    SD1_CHECK_INT(fish->m_flags, 0);
    FishService service;
    FishVapi api;
    api.m_service = &service;
    SD1_CHECK_INT(fish->Init(&api), 1);
    SD1_CHECK_INT(fish->m_flags, 1);
    free(memory);
}

SD1_TEST(fish_spawn_timer_rearms_after_failed_attempt)
{
    void *memory = malloc(sizeof(FISH));
    FISH *fish = new (memory) FISH;
    FishService service;
    FishVapi api;
    api.m_service = &service;
    api.m_islandId = 10;
    SD1_CHECK_INT(fish->Init(&api), 1);
    fish->m_spawnTimer = 1;
    fish->Execute(16);
    SD1_CHECK_INT(fish->m_spawnTimer, 20);
    SD1_CHECK_INT(fish->m_schoolActive, 0);
    fish->m_spawnTimer = 1;
    fish->Execute(16);
    SD1_CHECK_INT(fish->m_spawnTimer, 20);
    fish->m_api->ReleaseGeometryRecord(fish->m_handle);
    free(memory);
}

SD1_TEST(fish_group_init_uses_position_arguments)
{
    FISH_GROUP group;
    FISH_UNIT unit;
    group.Add(&unit);
    int seed = 1234;
    srand(seed);
    group.Init(100.0f, 200.0f);
    SD1_CHECK(group.m_x > 80.0f && group.m_x < 120.0f);
    SD1_CHECK(group.m_z > 180.0f && group.m_z < 220.0f);
    SD1_CHECK(unit.m_x > 80.0f && unit.m_x < 130.0f);
    SD1_CHECK(unit.m_z > 180.0f && unit.m_z < 230.0f);
}

SD1_TEST(fish_visibility_flag_controls_realize)
{
    void *memory = malloc(sizeof(FISH));
    FISH *fish = new (memory) FISH;
    FishService service;
    fish->m_renderer = &service;
    fish->m_sea = 0;
    fish->m_handle = 5;
    fish->m_schoolActive = 1;
    fish->m_unitCount = 2;
    fish->m_units[0].m_visible = false;
    fish->m_units[1].m_visible = false;
    SD1_CHECK_INT(fish->Realize(16, 0), 0);
    SD1_CHECK_INT(service.m_transformCount, 0);
    SD1_CHECK_INT(service.m_animateCount, 0);

    fish->m_units[0].m_visible = true;
    fish->m_units[0].Update(0.016f);
    SD1_CHECK(fish->m_units[0].m_visible);
    free(memory);
}
