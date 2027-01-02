#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include <math.h>
#include "fake_api.h"
#include "message_cursor.h"
#include "BALLISTIC/BALLISTIC.h"

class BallisticVapi : public FakeVapi
{
public:
    BallisticVapi() : m_returnService(false) {}

    bool m_returnService;
    FakeService m_service;

    virtual void *GetService(long, long)
    {
        return m_returnService ? &m_service : 0;
    }

    virtual long GetLayerId()
    {
        return 0;
    }

    virtual long FindEntityByName(const char *, const char *)
    {
        return 0;
    }

    virtual dword GetEntity(dword)
    {
        return 0;
    }
};

SD1_TEST(ballistic_trail_constructor_initializes_state)
{
    BALLISTIC_TRAIL trail;
    SD1_CHECK_INT(trail.m_accum, 0);
    SD1_CHECK_INT(trail.m_total, 0);
    SD1_CHECK_NEAR(trail.m_prevX, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(trail.m_prevY, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(trail.m_prevZ, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(trail.m_dx, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(trail.m_dy, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(trail.m_dz, 0.0f, 0.0001f);
    SD1_CHECK_INT(trail.m_frameParity, 0);
    for (int i = 0; i < BALLISTIC_TRAIL_POINT_COUNT; ++i)
    {
        SD1_CHECK_NEAR(trail.m_points[i].x, 0.0f, 0.0001f);
        SD1_CHECK_NEAR(trail.m_points[i].y, 0.0f, 0.0001f);
        SD1_CHECK_NEAR(trail.m_points[i].z, 0.0f, 0.0001f);
    }
}

SD1_TEST(ballistic_init_rejects_missing_render_service)
{
    BALLISTIC ballistic;
    BallisticVapi *api = new BallisticVapi;
    SD1_CHECK_INT(ballistic.Init(api), 0);
    api->m_returnService = true;
    SD1_CHECK_INT(ballistic.Init(api), 1);
}

SD1_TEST(ballistic_process_message_zero_power_keeps_range_finite)
{
    BALLISTIC ballistic;
    BallisticVapi *api = new BallisticVapi;
    api->m_returnService = true;
    SD1_CHECK_INT(ballistic.Init(api), 1);

    struct
    {
        MESSAGE_HEAD head;
        dword payload[8];
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_SET_DATA;
    message.head.command = 0;
    message.payload[0] = 3;
    float values[5] = {1.0f, 2.0f, 3.0f, 0.3f, 0.2f};
    memcpy(&message.payload[1], values, sizeof(values));
    float power = 0.0f;
    memcpy(&message.payload[6], &power, sizeof(power));
    float damage = 25.0f;
    memcpy(&message.payload[7], &damage, sizeof(damage));

    SD1_CHECK_INT(ballistic.ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_NEAR(ballistic.m_maxRange, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(ballistic.m_horizontalSpeed, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(ballistic.m_verticalSpeed, 0.0f, 0.0001f);
    SD1_CHECK(ballistic.m_maxRange == ballistic.m_maxRange);
}
