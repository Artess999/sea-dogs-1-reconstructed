#include "test_framework.h"
#include <windows.h>
#include <new.h>
#include <string.h>
#include "fake_api.h"
#include "MODEL.h"

class Group5ModelService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 7; }
};

class Group5ModelApi : public FakeVapi
{
public:
    Group5ModelApi() { service = 0; }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType) { return interfaceType == 2 ? service : 0; }
    Group5ModelService *service;
};

SD1_TEST(model_constructor_initializes_flags)
{
    char storage[sizeof(MODEL)];
    memset(storage, 0xFF, sizeof(storage));
    MODEL *model = new (storage) MODEL;
    SD1_CHECK_INT(model->m_flags, 0);

    Group5ModelService service;
    Group5ModelApi api;
    api.service = &service;
    SD1_CHECK_INT(model->Init(&api), 1);
    SD1_CHECK_INT(model->m_flags, 0x18);
}
