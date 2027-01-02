#include "test_framework.h"
#include <windows.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "SHELF.h"

static size_t g_shelfFailAllocSize = 0;

void *operator new(size_t size)
{
    if (g_shelfFailAllocSize != 0 && size == g_shelfFailAllocSize)
    {
        g_shelfFailAllocSize = 0;
        return 0;
    }
    return malloc(size ? size : 1);
}

void *operator new[](size_t size)
{
    return operator new(size);
}

void operator delete(void *pointer)
{
    free(pointer);
}

void operator delete[](void *pointer)
{
    free(pointer);
}

class Group5ShelfService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 1; }
};

class Group5ShelfApi : public FakeVapi
{
public:
    Group5ShelfApi()
    {
        camera = 0;
        island = 0;
        islandHandle = -1;
    }

    virtual long FindEntityByName(const char *moduleName, const char *)
    {
        return strcmp(moduleName, "ISLAND") == 0 ? islandHandle : -1;
    }
    virtual dword GetEntity(dword) { return (dword)island; }
    virtual void *GetCamera(dword) { return camera; }

    ENGINE_CAMERA_RECORD *camera;
    GAME_ENTITY *island;
    long islandHandle;
};

static int shelfFloatValid(float value)
{
    return value == value && value >= -FLT_MAX && value <= FLT_MAX;
}

SD1_TEST(shelf_shared_heightmap_lifetime)
{
    SHELF *first = new SHELF;
    byte *height = g_height;
    SD1_CHECK(height != 0);
    SHELF *second = new SHELF;
    SD1_CHECK(g_height == height);
    delete first;
    SD1_CHECK(g_height == height);
    SD1_CHECK(height != 0);
    delete second;
    SD1_CHECK(g_height == 0);
}

SD1_TEST(shelf_first_heightmap_oom_preserves_second_lifetime)
{
    g_shelfFailAllocSize = SHELF_HEIGHTMAP_BYTES;
    SHELF *first = new SHELF;
    g_shelfFailAllocSize = 0;
    SD1_CHECK(g_height == 0);

    SHELF *second = new SHELF;
    byte *height = g_height;
    SD1_CHECK(height != 0);

    delete first;
    SD1_CHECK(g_height == height);

    delete second;
    SD1_CHECK(g_height == 0);
}

SD1_TEST(shelf_realize_missing_camera_returns)
{
    Group5ShelfService service;
    Group5ShelfApi api;
    api.camera = 0;
    SHELF shelf;
    shelf.m_api = &api;
    shelf.m_service = &service;
    SD1_CHECK_INT(shelf.SHELF::Realize(0, 0), 0);
}

SD1_TEST(shelf_realize_aligned_camera_produces_finite_vertices)
{
    Group5ShelfService service;
    Group5ShelfApi api;
    ENGINE_CAMERA_RECORD camera;
    memset(&camera, 0, sizeof(camera));
    api.camera = &camera;

    dword islandStorage[(sizeof(GAME_ENTITY) + sizeof(dword) - 1) / sizeof(dword)];
    memset(islandStorage, 0, sizeof(islandStorage));
    GAME_ENTITY *island = (GAME_ENTITY *)islandStorage;
    island->m_boundsA.x = 0.0f;
    island->m_boundsA.z = 0.0f;
    island->m_boundsB.x = 10.0f;
    island->m_boundsB.z = 10.0f;
    api.island = island;
    api.islandHandle = 5;

    SHELF shelf;
    shelf.m_api = &api;
    shelf.m_service = &service;
    shelf.m_texture = 1;

    int startX = (int)(0.0f / shelf.m_cellSize) - (shelf.m_gridCells >> 1);
    int startZ = startX;
    int height = g_height[((startZ & 0xFF) << 8) + (startX & 0xFF)];
    float vertexY = -(height * 0.005f + 0.2f);
    camera.m_vecA.x = (float)startX * shelf.m_cellSize;
    camera.m_vecA.y = vertexY;
    camera.m_vecA.z = (float)startZ * shelf.m_cellSize;

    SD1_CHECK_INT(shelf.SHELF::Realize(0, 0), 1);
    for (int vertexIndex = 0; vertexIndex < shelf.m_mesh.vertexCount; ++vertexIndex)
    {
        SHELF_VERTEX &vertex = shelf.m_mesh.vertices[vertexIndex];
        SD1_CHECK(shelfFloatValid(vertex.pos.x));
        SD1_CHECK(shelfFloatValid(vertex.pos.y));
        SD1_CHECK(shelfFloatValid(vertex.pos.z));
    }
}
