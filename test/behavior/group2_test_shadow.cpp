#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "camera.h"
#include "layer_data.h"
#include "Shadow.h"

class ShadowTestService : public FakeService
{
public:
    ShadowTestService()
    {
        layerData = 0;
        texture = 1;
    }

    virtual long LoadTextureResource(dword) { return texture; }
    virtual void *GetLayerData() { return layerData; }

    LAYER_DATA *layerData;
    long texture;
};

class ShadowTestApi : public FakeVapi
{
public:
    ShadowTestApi()
    {
        service = 0;
        entity = 0;
        camera = 0;
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return service;
        return 0;
    }
    virtual dword GetEntity(dword) { return (dword)entity; }
    virtual long FindEntityByName(const char *, const char *) { return -1; }
    virtual void *GetCamera(dword) { return camera; }
    virtual long GetCameraSlotByIndex(long) { return 0; }

    ShadowTestService *service;
    GAME_ENTITY *entity;
    ENGINE_CAMERA_RECORD *camera;
};

SD1_TEST(shadow_realize_guards_failed_init_and_null_results)
{
    SHADOW shadow;
    SD1_CHECK_INT(shadow.Init(0), 0);
    SD1_CHECK_INT(shadow.Realize(0, 0), 0);

    ShadowTestApi api;
    ShadowTestService service;
    api.service = &service;
    SD1_CHECK_INT(shadow.Init(&api), 1);
    SD1_CHECK_INT(shadow.Realize(0, 0), 0);

    LAYER_DATA layerData;
    memset(&layerData, 0, sizeof(layerData));
    unsigned char paletteByte = 0;
    layerData.m_alphaRamp = &paletteByte;
    service.layerData = &layerData;
    char entityStorage[sizeof(GAME_ENTITY)];
    memset(entityStorage, 0, sizeof(entityStorage));
    api.entity = (GAME_ENTITY *)entityStorage;
    shadow.m_target = 1;
    SD1_CHECK_INT(shadow.Realize(0, 0), 0);
}

SD1_TEST(shadow_process_message_guards_null_data)
{
    SHADOW shadow;
    SD1_CHECK_INT(shadow.ProcessMessage(0), 0);
}
