#include "test_framework.h"
#include <windows.h>
#include <float.h>
#include <string.h>
#include "fake_api.h"
#include "log.h"
#include "sound_api.h"
#include "layer_data.h"
#include "camera.h"
#include "DAMAGE.h"

extern Entity *CreateEntity(char *name);

class Group5DamageService : public FakeService
{
public:
    Group5DamageService()
    {
        layerData = 0;
        memset(&group, 0, sizeof(group));
        triangleCount = 0;
        vertices = 0;
        indices = 0;
    }

    virtual void *GetLayerData() { return layerData; }
    virtual long GetTrack(dword outVertices, dword outTriangles, dword, dword)
    {
        if (!vertices || !indices)
            return 0;
        *(Vertex3DF **)outVertices = vertices;
        *(word **)outTriangles = indices;
        group.m_triangleCount = triangleCount;
        return (long)&group;
    }

    LAYER_DATA *layerData;
    GeometryGroup group;
    int triangleCount;
    Vertex3DF *vertices;
    word *indices;
};

class Group5DamageApi : public FakeVapi
{
public:
    Group5DamageApi()
    {
        service = 0;
        sound = 0;
        camera = 0;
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
    virtual long GetCameraSlotByIndex(long) { return 0; }
    virtual void *GetCamera(dword) { return camera; }
    virtual dword GetEntity(dword) { return 0; }
    virtual long FindRoot(long) { return 0; }

    Group5DamageService *service;
    SOUND_API *sound;
    ENGINE_CAMERA_RECORD *camera;
    LOG log;
};

static int damageFloatValid(float value)
{
    return value == value && value >= -FLT_MAX && value <= FLT_MAX;
}

SD1_TEST(damage_init_rejects_missing_layer_data)
{
    Group5DamageService service;
    SOUND_API sound;
    Group5DamageApi api;
    api.service = &service;
    api.sound = &sound;
    service.layerData = 0;
    DAMAGE *damage = (DAMAGE *)CreateEntity(0);
    SD1_CHECK_INT(damage->Init(&api), 0);
    delete damage;
}

SD1_TEST(damage_realize_rejects_missing_camera)
{
    Group5DamageService service;
    SOUND_API sound;
    Group5DamageApi api;
    api.service = &service;
    api.sound = &sound;
    service.layerData = 0;
    api.camera = 0;
    DAMAGE *damage = (DAMAGE *)CreateEntity(0);
    damage->m_api = &api;
    damage->m_service = &service;
    damage->m_render.m_stainCount = 1;
    GAME_ENTITY entity;
    memset(&entity, 0, sizeof(entity));
    damage->m_entity = &entity;
    SD1_CHECK_INT(damage->Realize(0, 0), 0);
    delete damage;
}

SD1_TEST(damage_move_by_normal_degenerate_triangle_stays_finite)
{
    DAMAGE *damage = (DAMAGE *)CreateEntity(0);
    for (int vertexIndex = 0; vertexIndex < 3; ++vertexIndex)
    {
        damage->m_vertices[vertexIndex].x = 2.0f;
        damage->m_vertices[vertexIndex].y = 3.0f;
        damage->m_vertices[vertexIndex].z = 4.0f;
    }
    damage->MoveByNormal(0);
    for (int checkIndex = 0; checkIndex < 3; ++checkIndex)
    {
        SD1_CHECK_NEAR(damage->m_vertices[checkIndex].x, 2.0f, 0.0001f);
        SD1_CHECK_NEAR(damage->m_vertices[checkIndex].y, 3.0f, 0.0001f);
        SD1_CHECK_NEAR(damage->m_vertices[checkIndex].z, 4.0f, 0.0001f);
    }
    delete damage;
}

SD1_TEST(damage_restore_stain_zero_ty_stays_finite)
{
    Group5DamageService service;
    Vertex3DF vertices[3];
    memset(vertices, 0, sizeof(vertices));
    vertices[0].x = 0.0f;
    vertices[0].y = 0.0f;
    vertices[0].z = 0.0f;
    vertices[1].x = 1.0f;
    vertices[1].y = 0.0f;
    vertices[1].z = 0.0f;
    vertices[2].x = 1.0f;
    vertices[2].y = 1.0f;
    vertices[2].z = 0.0f;
    word indices[3] = {0, 1, 2};
    service.vertices = vertices;
    service.indices = indices;
    service.triangleCount = 1;

    DAMAGE *damage = (DAMAGE *)CreateEntity(0);
    damage->m_service = &service;
    damage->m_sets[0].m_vertex0 = 0;
    damage->m_render.m_stainCount = 0;
    damage->m_render.m_vertexCount = 0;
    dword state = 0x80000000u | 64u;
    damage->RestoreStain(1, state);
    for (int restoredIndex = 0; restoredIndex < 3; ++restoredIndex)
    {
        SD1_CHECK(damageFloatValid(damage->m_vertices[restoredIndex].u));
        SD1_CHECK(damageFloatValid(damage->m_vertices[restoredIndex].v));
        SD1_CHECK(damageFloatValid(damage->m_vertices[restoredIndex].x));
        SD1_CHECK(damageFloatValid(damage->m_vertices[restoredIndex].y));
        SD1_CHECK(damageFloatValid(damage->m_vertices[restoredIndex].z));
    }
    delete damage;
}
