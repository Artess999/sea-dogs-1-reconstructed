#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "engine_views.h"
#include "Fakels_Group.h"
#include "message_cursor.h"

class FakelsTestService : public FakeService
{
public:
    FakelsTestService()
    {
        frameCount = 1;
        track = 0;
        light = 0;
        vertexData[0] = 1.0f;
        vertexData[1] = 1.0f;
        vertexData[2] = 1.0f;
        lastTextureName[0] = 0;
        removeCount = 0;
        trackCalls = 0;
        getLightCalls = 0;
    }

    virtual long LoadTextureResource(dword fileName)
    {
        strncpy(lastTextureName, (const char *)fileName, sizeof(lastTextureName) - 1);
        lastTextureName[sizeof(lastTextureName) - 1] = 0;
        return 3;
    }
    virtual long GetFrameCount(dword) { return frameCount; }
    virtual long GetTrack(dword outVertices, dword outTriangles, dword, dword)
    {
        ++trackCalls;
        *(float **)outVertices = vertexData;
        *(void **)outTriangles = 0;
        return (long)track;
    }
    virtual long AddLight() { return 5; }
    virtual long GetLight(dword slot)
    {
        ++getLightCalls;
        return slot == 5 ? (long)light : 0;
    }
    virtual void RemoveLight(dword) { ++removeCount; }

    long frameCount;
    GeometryGroup *track;
    RENDER_NODE *light;
    float vertexData[3];
    char lastTextureName[64];
    int removeCount;
    int trackCalls;
    int getLightCalls;
};

class FakelsTestApi : public FakeVapi
{
public:
    FakelsTestApi() { service = 0; }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return service;
        return 0;
    }
    FakelsTestService *service;
};

static int buildFakelsMessage(byte *buffer, const char *name, int nameLength, dword model, float verticalOffset)
{
    memset(buffer, 0, 256);
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)buffer;
    cursor->head.type = MSG_ENGINE_SET_DATA;
    byte *base = (byte *)&cursor->payload.word.secondWord;
    base[0] = 'L';
    base[1] = 'S';
    base[2] = '1';
    memcpy(base + 3, &nameLength, sizeof(nameLength));
    memcpy(base + 7, name, (size_t)nameLength);
    byte *writePos = base + 7 + nameLength;
    float value = 2.0f;
    memcpy(writePos, &value, sizeof(value));
    writePos += sizeof(value);
    value = 0.5f;
    memcpy(writePos, &value, sizeof(value));
    writePos += sizeof(value);
    float colour[3] = {1.0f, 0.5f, 0.25f};
    memcpy(writePos, colour, sizeof(colour));
    writePos += sizeof(colour);
    memcpy(writePos, &model, sizeof(model));
    writePos += sizeof(model);
    memcpy(writePos, &verticalOffset, sizeof(verticalOffset));
    writePos += sizeof(verticalOffset);
    cursor->head.id = (dword)(writePos - buffer);
    return (int)(writePos - buffer);
}

SD1_TEST(fakels_group_init_and_constructor_guard_state)
{
    FAKELS_GROUP *group = new FAKELS_GROUP;
    SD1_CHECK(group->m_renderer == 0);
    SD1_CHECK_INT(group->m_handles[0], -1);
    SD1_CHECK_INT(group->m_pointFrames[0], FAKELS_GROUP_NO_FRAME);
    delete group;

    FAKELS_GROUP *fresh = new FAKELS_GROUP;
    SD1_CHECK_INT(fresh->Init(0), 0);
    FakelsTestApi api;
    api.service = 0;
    SD1_CHECK_INT(fresh->Init(&api), 0);
    delete fresh;
}

SD1_TEST(fakels_group_long_name_is_truncated_and_parsing_stays_aligned)
{
    FakelsTestApi api;
    FakelsTestService service;
    api.service = &service;
    FAKELS_GROUP group;
    SD1_CHECK_INT(group.Init(&api), 1);

    char longName[100];
    for (int index = 0; index < 80; ++index)
        longName[index] = 'a' + (index % 26);
    longName[80] = 0;
    byte message[256];
    buildFakelsMessage(message, longName, 80, 7, 0.25f);
    service.frameCount = 0;
    SD1_CHECK_INT(group.ProcessMessage(message), 1);
    SD1_CHECK_INT((int)strlen(service.lastTextureName), 63);
    SD1_CHECK_STR(service.lastTextureName, "abcdefghijklmnopqrstuvwxyzabcdefghijklmnopqrstuvwxyzabcdefghijk");
    SD1_CHECK_INT(group.m_model, 7);
    SD1_CHECK_NEAR(group.m_verticalOffset, 0.25f, 0.0001f);
}

SD1_TEST(fakels_group_execute_updates_frame_zero_and_guards_null_results)
{
    FakelsTestApi api;
    FakelsTestService service;
    api.service = &service;
    FAKELS_GROUP group;
    SD1_CHECK_INT(group.Init(&api), 1);

    GeometryGroup geometry;
    memset(&geometry, 0, sizeof(geometry));
    geometry.m_count = 1;
    geometry.m_matrix.m[0] = 1.0f;
    geometry.m_matrix.m[5] = 1.0f;
    geometry.m_matrix.m[10] = 1.0f;
    geometry.m_matrix.m[12] = 3.0f;
    geometry.m_matrix.m[13] = 2.0f;
    geometry.m_matrix.m[14] = 1.0f;
    RENDER_NODE node;
    memset(&node, 0, sizeof(node));
    service.track = &geometry;
    service.light = &node;

    group.m_model = 9;
    group.m_renderer = &service;
    group.m_animated = 1;
    group.m_alive = 1;
    group.m_pointCount = 1;
    group.m_pointFrames[0] = 0;
    group.m_handles[0] = 5;
    group.m_verticalOffset = 0.2f;
    group.m_points[0].x = 0.0f;
    group.m_points[0].y = 0.0f;
    group.m_points[0].z = 0.0f;
    service.trackCalls = 0;
    SD1_CHECK_INT(group.Execute(16), 1);
    SD1_CHECK_INT(service.trackCalls, 1);
    SD1_CHECK_NEAR(group.m_points[0].x, 4.0f, 0.0001f);
    SD1_CHECK_NEAR(group.m_points[0].z, 2.0f, 0.0001f);
    SD1_CHECK_NEAR(node.pos.x, 4.0f, 0.0001f);

    service.track = 0;
    service.light = 0;
    group.m_pointFrames[0] = 0;
    SD1_CHECK_INT(group.Execute(16), 1);
    group.m_pointFrames[0] = 5;
    service.track = &geometry;
    group.m_alive = 1;
    SD1_CHECK_INT(group.Execute(16), 1);
    SD1_CHECK_INT(group.ProcessMessage(0), -1);
}
