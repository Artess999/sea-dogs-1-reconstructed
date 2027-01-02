#include "test_framework.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "smoke.h"
#include "message_cursor.h"

class Group6SmokeVapi : public FakeVapi
{
public:
    Group6SmokeVapi()
    {
        m_getLogCalls = 0;
        m_service = 0;
    }
    virtual long GetLayerId() { return 0; }
    virtual void *GetLog()
    {
        ++m_getLogCalls;
        return 0;
    }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return m_service;
        return 0;
    }
    virtual dword GetEntity(dword) { return 0; }
    virtual long FindEntityByName(const char *, const char *) { return 0; }

    int m_getLogCalls;
    FakeService *m_service;
};

SD1_TEST(smoke_container_init_checks_null_api_before_get_log)
{
    Group6SmokeVapi api;
    CSmokeContainer *container = new CSmokeContainer;
    SD1_CHECK_INT(container->Init(0), 0);
    SD1_CHECK_INT(api.m_getLogCalls, 0);
    SD1_CHECK_INT(container->Init(&api), 0);
    SD1_CHECK_INT(api.m_getLogCalls, 1);
    delete container;
}

SD1_TEST(smoke_container_execute_handles_missing_coordinator)
{
    CSmokeContainer *container = new CSmokeContainer;
    container->m_coord = 0;
    SD1_CHECK_INT(container->Execute(16), 0);
    delete container;
}

SD1_TEST(smoke_sound_service_null_is_safe)
{
    g_soundService = 0;
    CFireFort fire;
    fire.Init(1.0f, 1.0f, 2.0f, 0);
    fire.Update(0.0f, 0.0f, 0.0f, 16);
    fire.Reset();
    CSmoke smoke;
    float matrix[16];
    memset(matrix, 0, sizeof(matrix));
    smoke.Init(0.0f, 0.0f, 0.0f, 1000, matrix, 0x100, 0, 1.0f, 1.0f);
    smoke.Update(16, 0.0f, 1.0f);
    SD1_CHECK_INT(smoke.m_active, 1);
}

SD1_TEST(smoke_zero_duration_avoids_division_by_zero)
{
    CSmoke smoke;
    float matrix[16];
    memset(matrix, 0, sizeof(matrix));
    smoke.Init(0.0f, 0.0f, 0.0f, 0, matrix, 0, 0, 0.0f, 0.0f);
    SD1_CHECK(smoke.m_duration == 0.0f);
    SD1_CHECK(smoke.m_invDuration == 0.0f);
    smoke.Update(500, 0.0f, 1.0f);
    SD1_CHECK(smoke.m_fade == smoke.m_fade);
    SD1_CHECK(smoke.m_size == smoke.m_size);
}
