#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "message_cursor.h"
#include "CANCLOUDS/CANCLOUDS.h"

class CanCloudsVapi : public FakeVapi
{
public:
    CanCloudsVapi() : m_serviceReturn(true) {}

    bool m_serviceReturn;
    FakeService m_service;

    virtual void *GetService(long, long)
    {
        return m_serviceReturn ? &m_service : 0;
    }

    virtual long GetLayerId()
    {
        return 0;
    }

    virtual long FindEntityByName(const char *, const char *)
    {
        return -1;
    }

    virtual dword GetEntity(dword)
    {
        return 0;
    }
};

SD1_TEST(canclouds_init_without_coordinator_initializes_node_and_wind)
{
    CANCLOUDS *clouds = new CANCLOUDS;
    CanCloudsVapi api;
    SD1_CHECK_INT(clouds->Init(&api), 1);
    SD1_CHECK(clouds->m_node == 0);
    SD1_CHECK_NEAR(clouds->m_windX, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(clouds->m_windZ, 0.0f, 0.0001f);

    struct
    {
        MESSAGE_HEAD head;
        float payload[5];
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_SET_DATA;
    message.payload[0] = 1.0f;
    message.payload[1] = 2.0f;
    message.payload[2] = 3.0f;
    message.payload[3] = 0.5f;
    message.payload[4] = 1.0f;
    SD1_CHECK_INT(clouds->ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK(clouds->m_node == 0);
    SD1_CHECK_NEAR(clouds->m_windX, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(clouds->m_windZ, 0.0f, 0.0001f);
    clouds->Execute(16);
    delete clouds;
}
