#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "layer_data.h"
#include "FIRE1/FIRE1.h"

class Group4Fire1Service : public FakeService
{
public:
    Group4Fire1Service() : m_addLightResult(-1), m_getLightResult(0), m_addLightCalls(0)
    {
        memset(&m_layerData, 0, sizeof(m_layerData));
    }

    virtual void *GetLayerData()
    {
        return &m_layerData;
    }

    virtual long AddLight()
    {
        ++m_addLightCalls;
        if (m_addLightResult >= 0)
            return m_addLightResult;
        return -1;
    }

    virtual long GetLight(dword)
    {
        return (long)m_getLightResult;
    }

    LAYER_DATA m_layerData;
    long m_addLightResult;
    void *m_getLightResult;
    int m_addLightCalls;
};

class Group4Fire1Sound : public SOUND_API
{
public:
    Group4Fire1Sound() : m_playCount(0), m_x(0.0f), m_y(0.0f), m_z(0.0f)
    {
    }

    virtual long PlaySoundByName(const char *, dword position, dword)
    {
        ++m_playCount;
        const float *coordinates = (const float *)position;
        if (coordinates)
        {
            m_x = coordinates[0];
            m_y = coordinates[1];
            m_z = coordinates[2];
        }
        return 4;
    }

    int m_playCount;
    float m_x;
    float m_y;
    float m_z;
};

struct Group4Fire1Message
{
    MESSAGE_HEAD head;
    dword words[8];
};

SD1_TEST(fire1_failed_init_destructor_is_safe)
{
    FIRE1 *fire = new FIRE1;
    SD1_CHECK_INT(fire->Init(0), 0);
    SD1_CHECK_INT(fire->m_soundHandle, -1);
    SD1_CHECK_INT(fire->m_firstNodeHandle, -1);
    SD1_CHECK_INT(fire->m_secondNodeHandle, -1);
    SD1_CHECK_INT(fire->m_secondNode == 0, 1);
    delete fire;
}

SD1_TEST(fire1_non_set_data_message_uses_initialized_sound_position)
{
    FIRE1 fire;
    Group4Fire1Service service;
    Group4Fire1Sound sound;
    Group4Fire1Message message;
    memset(&message, 0, sizeof(message));
    fire.m_renderer = &service;
    fire.m_soundService = &sound;
    fire.m_pos.x = 1.5f;
    fire.m_pos.y = 2.5f;
    fire.m_pos.z = 3.5f;
    message.head.type = 777;

    SD1_CHECK_INT(fire.ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(sound.m_playCount, 1);
    SD1_CHECK_NEAR(sound.m_x, 1.5f, 0.001f);
    SD1_CHECK_NEAR(sound.m_y, 2.5f, 0.001f);
    SD1_CHECK_NEAR(sound.m_z, 3.5f, 0.001f);
}

SD1_TEST(fire1_null_light_results_and_missing_second_light_are_safe)
{
    FIRE1 fire;
    Group4Fire1Service service;
    Group4Fire1Sound sound;
    Group4Fire1Message message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_SET_DATA;
    float *values = (float *)message.words;
    values[0] = 1.0f;
    values[1] = 2.0f;
    values[2] = 3.0f;
    values[3] = 2.0f;
    values[4] = 1.0f;
    values[5] = 0.5f;
    fire.m_renderer = &service;
    fire.m_soundService = &sound;
    service.m_addLightResult = -1;

    SD1_CHECK_INT(fire.ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(service.m_addLightCalls, 2);
    SD1_CHECK_INT(fire.m_firstNodeHandle, -1);
    SD1_CHECK_INT(fire.m_secondNodeHandle, -1);
    SD1_CHECK_INT(fire.m_secondNode == 0, 1);
    SD1_CHECK_INT(fire.Execute(100000), 1);

    service.m_addLightResult = 5;
    service.m_getLightResult = 0;
    SD1_CHECK_INT(fire.ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(fire.m_firstNodeHandle, 5);
    SD1_CHECK_INT(fire.m_secondNodeHandle, 5);
    SD1_CHECK_INT(fire.m_secondNode == 0, 1);
    SD1_CHECK_INT(fire.Execute(100000), 1);
}
