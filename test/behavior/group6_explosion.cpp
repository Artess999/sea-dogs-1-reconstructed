#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "EXPLOSION_X.h"
#include "message_cursor.h"

class Group6ExplosionService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 9; }
    virtual void DrawGridSprite(float, float, float, float, dword, float, dword, dword, dword) {}
    virtual void ApplyTransform(dword) {}
    virtual void SetRenderState(dword, dword) {}
};

class Group6ExplosionVapi : public FakeVapi
{
public:
    Group6ExplosionVapi() { m_service = 0; }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return m_service;
        return 0;
    }
    virtual long LoadResourceByName(long, const char *) { return 1; }
    virtual long FindEntityByName(const char *, const char *) { return 0; }
    virtual void ReleaseGeometryRecord(dword) {}
    Group6ExplosionService *m_service;
};

SD1_TEST(explosion_group_inactive_when_particles_fail_init)
{
    Group6ExplosionVapi api;
    EXPLOSION_X_REGISTRY registry;
    EXPLOSION_X_GROUP *group = new EXPLOSION_X_GROUP;
    CVECTOR origin(0.0f, 0.0f, 0.0f);
    group->Activate(&api, &registry, &origin);
    SD1_CHECK_INT(group->m_active, 0);
    for (int i = 0; i < EXPLOSION_X_PARTICLE_COUNT; ++i)
        SD1_CHECK_INT(group->m_particles[i].m_active, 0);
    group->Update(0.016f);
    group->Draw();
    delete group;
}

SD1_TEST(explosion_manager_rejects_failed_item_init)
{
    g_manager.Add(0, 0);
    int occupied = 0;
    for (int i = 0; i < g_manager.m_capacity; ++i)
    {
        if (g_manager.m_slots[i])
            ++occupied;
    }
    SD1_CHECK_INT(occupied, 0);

    Group6ExplosionVapi api;
    Group6ExplosionService service;
    api.m_service = &service;
    EXPLOSION_X_SPARK_STATE state;
    memset(&state, 0, sizeof(state));
    state.y = 1.0f;
    g_manager.Add(&api, &state);
    int added = 0;
    for (int j = 0; j < g_manager.m_capacity; ++j)
    {
        if (g_manager.m_slots[j])
            ++added;
    }
    SD1_CHECK_INT(added, 1);
    g_manager.RemoveByParent(&state);
    int remaining = 0;
    for (int k = 0; k < g_manager.m_capacity; ++k)
    {
        if (g_manager.m_slots[k])
            ++remaining;
    }
    SD1_CHECK_INT(remaining, 0);
}

SD1_TEST(explosion_item_realize_is_safe_after_constructor)
{
    EXPLOSION_X_ITEM *item = new EXPLOSION_X_ITEM(&g_manager);
    item->Realize(0.0f);
    delete item;
}

SD1_TEST(explosion_destructor_frees_reallocated_groups)
{
    EXPLOSION_X *entity = new EXPLOSION_X;
    entity->m_groupCount = 1;
    entity->m_groups = (EXPLOSION_X_GROUP **)malloc(sizeof(EXPLOSION_X_GROUP *));
    entity->m_groups[0] = new EXPLOSION_X_GROUP;
    delete entity;
}
