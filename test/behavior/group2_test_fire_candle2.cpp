#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "message_cursor.h"
#include "Fire_Candle2.h"

class FireCandleTestService : public FakeService
{
public:
    FireCandleTestService()
    {
        frameCount = 0;
        track = 0;
        light = 0;
        removeLightCount = 0;
        fire3 = 1;
        fire4 = 1;
        textureLoads = 0;
    }

    virtual long LoadTextureResource(dword fileName)
    {
        ++textureLoads;
        const char *name = (const char *)fileName;
        if (strcmp(name, "fire3.tf") == 0)
            return fire3;
        if (strcmp(name, "fire4.tf") == 0)
            return fire4;
        return 1;
    }
    virtual long GetFrameCount(dword) { return frameCount; }
    virtual long GetTrack(dword outVertices, dword outTriangles, dword, dword)
    {
        *(void **)outVertices = 0;
        *(void **)outTriangles = 0;
        return (long)track;
    }
    virtual long AddLight() { return 5; }
    virtual long GetLight(dword slot) { return slot == 5 ? (long)light : 0; }
    virtual void RemoveLight(dword) { ++removeLightCount; }

    long frameCount;
    GeometryGroup *track;
    FIRE_CANDLE2_OBJ *light;
    int removeLightCount;
    long fire3;
    long fire4;
    int textureLoads;
};

class FireCandleTestApi : public FakeVapi
{
public:
    FireCandleTestApi() { service = 0; }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return service;
        return 0;
    }
    FireCandleTestService *service;
};

SD1_TEST(fire_candle2_init_failure_leaves_safe_state)
{
    FIRE_CANDLE2 *direct = new FIRE_CANDLE2;
    delete direct;

    FireCandleTestApi api;
    FireCandleTestService service;
    service.fire4 = -1;
    api.service = &service;
    FIRE_CANDLE2 *candle = new FIRE_CANDLE2;
    SD1_CHECK_INT(candle->Init(0), 0);
    SD1_CHECK_INT(candle->Init(&api), 0);
    delete candle;
    SD1_CHECK_INT(service.removeLightCount, 0);
}

SD1_TEST(fire_candle2_process_message_handles_missing_track_and_light)
{
    FireCandleTestApi api;
    FireCandleTestService service;
    api.service = &service;
    FIRE_CANDLE2 candle;
    SD1_CHECK_INT(candle.Init(&api), 1);
    SD1_CHECK_INT(candle.ProcessMessage(0), -1);

    char message[64];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_ENGINE_SET_DATA;
    float *payload = (float *)&cursor->payload;
    payload[0] = 1.0f;
    payload[1] = 2.0f;
    payload[2] = 3.0f;
    cursor->payload.word.thirdWord = 0;
    ((dword *)&cursor->payload)[3] = 9;

    service.frameCount = 1;
    service.track = 0;
    SD1_CHECK_INT(candle.ProcessMessage((LPBYTE)message), 1);
    SD1_CHECK_INT(candle.m_spawnedCount, 0);

    GeometryGroup group;
    memset(&group, 0, sizeof(group));
    group.m_name[0] = 'L';
    group.m_name[1] = 'S';
    service.track = &group;
    service.light = 0;
    SD1_CHECK_INT(candle.ProcessMessage((LPBYTE)message), 1);
    SD1_CHECK_INT(candle.m_spawnedCount, 1);
}
