#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "game_entity.h"
#include "message_cursor.h"
#define private public
#include "BLOOD.cpp"
#undef private

class BloodTestService : public FakeService
{
public:
    BloodTestService()
    {
        frameCount = 1;
        trackGroup = 0;
        vertexData[0] = 1.0f;
        vertexData[1] = 1.0f;
        vertexData[2] = 1.0f;
        textureLoads = 0;
    }

    virtual long LoadTextureResource(dword)
    {
        ++textureLoads;
        return 1;
    }

    virtual long GetFrameCount(dword) { return frameCount; }

    virtual long GetTrack(dword outVertices, dword outTriangles, dword, dword)
    {
        *(float **)outVertices = vertexData;
        *(void **)outTriangles = 0;
        return (long)trackGroup;
    }

    long frameCount;
    GeometryGroup *trackGroup;
    float vertexData[3];
    int textureLoads;
};

class BloodTestApi : public FakeVapi
{
public:
    BloodTestApi()
    {
        entity = 0;
        service = 0;
    }

    virtual dword GetEntity(dword) { return (dword)entity; }

    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return service;
        return 0;
    }

    GAME_ENTITY *entity;
    BloodTestService *service;
};

static void makeSpawnMessage(char *buffer, dword type, dword command)
{
    memset(buffer, 0, 64);
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)buffer;
    cursor->head.type = type;
    cursor->head.command = command;
}

SD1_TEST(blood_spawn_returns_zero_on_failure_paths)
{
    BloodTestApi api;
    BloodTestService service;
    BLOOD blood;
    blood.m_api = &api;
    blood.m_service = &service;
    SD1_CHECK_INT(blood.Spawn(0, 42), 0);

    char entityStorage[sizeof(GAME_ENTITY)];
    memset(entityStorage, 0, sizeof(entityStorage));
    GAME_ENTITY *entity = (GAME_ENTITY *)entityStorage;
    entity->m_handle = -1;
    api.entity = entity;
    SD1_CHECK_INT(blood.Spawn(0, 42), 0);
}

SD1_TEST(blood_spawn_matches_four_byte_tag)
{
    BloodTestApi api;
    BloodTestService service;
    GeometryGroup group;
    memset(&group, 0, sizeof(group));
    memset(&group.m_material, 0x7F, sizeof(group.m_material));
    group.m_name[0] = 's';
    group.m_name[1] = 'a';
    group.m_name[2] = 'b';
    group.m_name[3] = '2';
    group.m_matrix.m[0] = 1.0f;
    group.m_matrix.m[5] = 1.0f;
    group.m_matrix.m[10] = 1.0f;
    group.m_matrix.m[15] = 1.0f;
    service.trackGroup = &group;

    char entityStorage[sizeof(GAME_ENTITY)];
    memset(entityStorage, 0, sizeof(entityStorage));
    GAME_ENTITY *entity = (GAME_ENTITY *)entityStorage;
    entity->m_handle = 5;
    api.entity = entity;
    api.service = &service;

    BLOOD blood;
    blood.m_api = &api;
    blood.m_service = &service;
    blood.m_items = new BLOOD_ITEM *[1];
    blood.m_items[0] = new BLOOD_ITEM;
    blood.m_count = 1;
    SD1_CHECK_INT(blood.m_items[0]->m_free, 1);
    SD1_CHECK_INT(blood.Spawn(0, 42), 1);
    SD1_CHECK_INT(blood.m_items[0]->m_free, 0);

    delete blood.m_items[0];
    operator delete(blood.m_items);
    blood.m_items = 0;
    blood.m_count = 0;
}

SD1_TEST(blood_process_message_allocates_item_and_guards_null)
{
    BloodTestApi api;
    BloodTestService service;
    BLOOD blood;
    blood.m_api = &api;
    blood.m_service = &service;
    SD1_CHECK_INT(blood.ProcessMessage(0), 0);

    char message[64];
    makeSpawnMessage(message, MSG_BLOOD_SPAWN, 77);
    SD1_CHECK_INT(blood.ProcessMessage((LPBYTE)message), 1);
    SD1_CHECK_INT(blood.m_count, 1);
    SD1_CHECK(blood.m_items != 0);
    SD1_CHECK(blood.m_items[0] != 0);
}

SD1_TEST(blood_item_frees_slot_after_all_vertices_fall)
{
    BloodTestService service;
    BLOOD_ITEM item;
    memset(item.m_vel, 0, sizeof(item.m_vel));
    for (int vertexIndex = 0; vertexIndex < (int)(BLOOD_TRAIL_VERTEX_COUNT); ++vertexIndex)
    {
        item.m_vertex[vertexIndex].x = 0.0f;
        item.m_vertex[vertexIndex].y = -1.0f;
        item.m_vertex[vertexIndex].z = 0.0f;
    }
    item.m_free = 0;
    item.Update(&service, 10);
    SD1_CHECK_INT(item.m_free, 1);

    BLOOD_ITEM activeItem;
    memset(activeItem.m_vel, 0, sizeof(activeItem.m_vel));
    for (int activeIndex = 0; activeIndex < (int)(BLOOD_TRAIL_VERTEX_COUNT); ++activeIndex)
    {
        activeItem.m_vertex[activeIndex].x = 0.0f;
        activeItem.m_vertex[activeIndex].y = -1.0f;
        activeItem.m_vertex[activeIndex].z = 0.0f;
    }
    activeItem.m_vertex[0].y = 1.0f;
    activeItem.m_free = 0;
    activeItem.Update(&service, 1);
    SD1_CHECK_INT(activeItem.m_free, 0);
}
