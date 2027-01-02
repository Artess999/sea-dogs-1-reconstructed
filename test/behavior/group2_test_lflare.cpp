#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "L_FLARE.h"

class FlareTestService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 1; }
};

class FlareTestApi : public FakeVapi
{
public:
    FlareTestApi() { camera = 0; }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return service;
        return 0;
    }
    virtual void *GetCamera(dword) { return camera; }
    FlareTestService *service;
    void *camera;
};

SD1_TEST(lflare_realize_requires_sun_and_view)
{
    L_FLARE flare;
    SD1_CHECK_NEAR(flare.m_sun.x, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(flare.m_sun.y, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(flare.m_sun.z, 0.0f, 0.0001f);
    SD1_CHECK_INT(flare.m_sunValid, 0);
    SD1_CHECK_INT(flare.Realize(0, 0), 0);
    flare.DrawQuad(0, 0, 10, 0, 0);

    FlareTestApi api;
    FlareTestService service;
    api.service = &service;
    flare.m_api = &api;
    flare.m_renderer = &service;
    flare.m_sunValid = 1;
    flare.m_view = 0;
    SD1_CHECK_INT(flare.Realize(0, 0), 0);

    ENGINE_CAMERA_RECORD camera;
    memset(&camera, 0, sizeof(camera));
    flare.m_view = &camera;
    flare.m_sunValid = 0;
    SD1_CHECK_INT(flare.Realize(0, 0), 0);
}
