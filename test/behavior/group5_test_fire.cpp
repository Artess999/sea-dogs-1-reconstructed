#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "FIRE.h"

class Group5FireService : public FakeService
{
public:
    Group5FireService()
    {
        textureHandle = 7;
        textureName = 0;
    }

    virtual long LoadTextureResource(dword fileName)
    {
        textureName = (const char *)fileName;
        return textureHandle;
    }

    long textureHandle;
    const char *textureName;
};

class Group5FireApi : public FakeVapi
{
public:
    Group5FireApi() { service = 0; }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType) { return interfaceType == 2 ? service : 0; }
    Group5FireService *service;
};

SD1_TEST(fire_init_loads_texture_handle)
{
    Group5FireService service;
    Group5FireApi api;
    api.service = &service;
    FIRE *fire = new FIRE;
    SD1_CHECK_INT(fire->Init(&api), 1);
    SD1_CHECK_INT(fire->m_handle, 7);
    SD1_CHECK_STR(service.textureName, "fire.tf");

    service.textureHandle = -1;
    FIRE *failedFire = new FIRE;
    SD1_CHECK_INT(failedFire->Init(&api), 0);
    delete fire;
    delete failedFire;
}
