#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "coordinator/coordinator.h"

class Group9CoordService : public FakeService
{
public:
    int m_removeCount;
    dword m_lastRemoved;

    Group9CoordService() : m_removeCount(0), m_lastRemoved(0) {}

    virtual long AddLight() { return 3; }
    virtual void RemoveLight(dword slot)
    {
        ++m_removeCount;
        m_lastRemoved = slot;
    }
};

class Group9CoordApi : public FakeVapi
{
public:
    SERVICE *m_service;
    int m_watcherCount;

    Group9CoordApi() : m_service(0), m_watcherCount(0) {}

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return m_service;
        return 0;
    }
    virtual void *GetCoreInterface(long) { return this; }
    virtual long SetWatcher(long, long, long)
    {
        ++m_watcherCount;
        return 0;
    }
};

SD1_TEST(group9_coordinator_destructor_survives_failed_init)
{
    COORDINATOR *coordinator = new COORDINATOR;
    SD1_CHECK_INT(coordinator->Init(0), 0);
    delete coordinator;

    Group9CoordApi api;
    coordinator = new COORDINATOR;
    SD1_CHECK_INT(coordinator->Init(&api), 0);
    delete coordinator;
}

SD1_TEST(group9_coordinator_destructor_releases_light)
{
    Group9CoordService service;
    Group9CoordApi api;
    api.m_service = &service;
    COORDINATOR *coordinator = new COORDINATOR;
    SD1_CHECK_INT(coordinator->Init(&api), 1);
    SD1_CHECK_INT(service.m_removeCount, 0);
    delete coordinator;
    SD1_CHECK_INT(service.m_removeCount, 1);
    SD1_CHECK_INT(service.m_lastRemoved, 3);
    SD1_CHECK(api.m_watcherCount >= 2);
}
