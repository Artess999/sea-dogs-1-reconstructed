#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "FIRE2/FIRE2.h"
#include "message_cursor.h"
#include "fake_api.h"

class Fire2TestVapi : public FakeVapi
{
public:
    Fire2TestVapi()
    {
        loadResult = -1;
        service = 0;
    }

    virtual long GetLayerId()
    {
        return 7;
    }

    virtual void *GetService(long, long)
    {
        return service;
    }

    virtual long LoadResourceByName(long, const char *)
    {
        return loadResult;
    }

    long loadResult;
    SERVICE *service;
};

class Fire2TestService : public FakeService
{
public:
    Fire2TestService()
    {
        frameCount = 1;
        trackResult = 0;
    }

    virtual long GetFrameCount(dword)
    {
        return frameCount;
    }

    virtual long GetTrack(dword, dword, dword, dword)
    {
        return (long)trackResult;
    }

    long frameCount;
    GeometryGroup *trackResult;
};

SD1_TEST(fire2_init_fails_when_geometry_load_fails)
{
    Fire2TestVapi api;
    Fire2TestService service;
    api.service = &service;
    api.loadResult = -1;

    FIRE2 fire;
    SD1_CHECK_INT(fire.Init(&api), 0);
    SD1_CHECK_INT(fire.m_handle, -1);
}

SD1_TEST(fire2_process_message_skips_null_track)
{
    Fire2TestService service;
    service.frameCount = 1;
    service.trackResult = 0;

    FIRE2 fire;
    fire.m_service = &service;
    fire.m_handle = 0;
    fire.m_ready = 0;
    fire.m_height = 0.07f;

    MESSAGE_CURSOR message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_SET_DATA;
    SD1_CHECK_INT(fire.ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(fire.m_ready, 1);
    SD1_CHECK_NEAR(fire.m_height, 0.07f, 0.00001f);
}
