#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "Fakel2/FAKEL2.h"

class Group4Fakel2Service : public FakeService
{
public:
    Group4Fakel2Service()
        : m_frameCount(0), m_track(0), m_nextLight(10), m_getLightResult(0), m_removeCount(0), m_removedHandle(-1)
    {
    }

    virtual long GetFrameCount(dword)
    {
        return m_frameCount;
    }

    virtual long GetTrack(dword, dword, dword, dword)
    {
        return (long)m_track;
    }

    virtual long AddLight()
    {
        long handle = m_nextLight;
        ++m_nextLight;
        return handle;
    }

    virtual long GetLight(dword)
    {
        return (long)m_getLightResult;
    }

    virtual void RemoveLight(dword slot)
    {
        ++m_removeCount;
        m_removedHandle = (long)slot;
    }

    long m_frameCount;
    GeometryGroup *m_track;
    long m_nextLight;
    void *m_getLightResult;
    int m_removeCount;
    long m_removedHandle;
};

class Group4Fakel2Sound : public SOUND_API
{
public:
    Group4Fakel2Sound() : m_playCount(0), m_x(0.0f), m_y(0.0f), m_z(0.0f)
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
        return 8;
    }

    int m_playCount;
    float m_x;
    float m_y;
    float m_z;
};

class Group4Fakel2Api : public FakeVapi
{
public:
    Group4Fakel2Api() : m_target(0)
    {
    }

    virtual dword GetEntity(dword)
    {
        return (dword)m_target;
    }

    GAME_ENTITY *m_target;
};

struct Group4Fakel2Message
{
    MESSAGE_HEAD head;
    dword words[8];
};

SD1_TEST(fakel2_failed_init_destructor_is_safe)
{
    FAKEL2 *fakel = new FAKEL2;
    SD1_CHECK_INT(fakel->Init(0), 0);
    SD1_CHECK_INT(fakel->m_spawnHandle, -1);
    SD1_CHECK_INT(fakel->m_fireHandle, -1);
    SD1_CHECK_INT(fakel->m_node == 0, 1);
    delete fakel;
}

SD1_TEST(fakel2_non_set_data_message_uses_initialized_sound_position)
{
    FAKEL2 fakel;
    Group4Fakel2Sound sound;
    Group4Fakel2Message message;
    memset(&message, 0, sizeof(message));
    fakel.m_effectService = &sound;
    fakel.m_pos.x = 4.0f;
    fakel.m_pos.y = 5.0f;
    fakel.m_pos.z = 6.0f;
    message.head.type = 123;

    SD1_CHECK_INT(fakel.ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(sound.m_playCount, 1);
    SD1_CHECK_NEAR(sound.m_x, 4.0f, 0.001f);
    SD1_CHECK_NEAR(sound.m_y, 5.0f, 0.001f);
    SD1_CHECK_NEAR(sound.m_z, 6.0f, 0.001f);
}

SD1_TEST(fakel2_missing_target_null_track_and_null_light_are_safe)
{
    FAKEL2 fakel;
    Group4Fakel2Api api;
    Group4Fakel2Service service;
    Group4Fakel2Sound sound;
    Group4Fakel2Message message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_SET_DATA;
    message.words[0] = 55;
    fakel.m_api = &api;
    fakel.m_renderService = &service;
    fakel.m_effectService = &sound;

    api.m_target = 0;
    SD1_CHECK_INT(fakel.ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK(fakel.m_target == 0);

    GAME_ENTITY target;
    target.m_handle = 3;
    api.m_target = &target;
    service.m_frameCount = 1;
    service.m_track = 0;
    SD1_CHECK_INT(fakel.ProcessMessage((LPBYTE)&message), 1);

    GeometryGroup group;
    memset(&group, 0, sizeof(group));
    strcpy(group.m_name, "fkl");
    service.m_track = &group;
    service.m_getLightResult = 0;
    SD1_CHECK_INT(fakel.ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(fakel.m_spawnHandle, 10);
    SD1_CHECK(fakel.m_node == 0);
}

SD1_TEST(fakel2_repeated_set_data_removes_previous_light)
{
    FAKEL2 fakel;
    Group4Fakel2Api api;
    Group4Fakel2Service service;
    Group4Fakel2Sound sound;
    Group4Fakel2Message message;
    GAME_ENTITY target;
    GeometryGroup group;
    RENDER_NODE node;
    memset(&message, 0, sizeof(message));
    memset(&group, 0, sizeof(group));
    memset(&node, 0, sizeof(node));
    message.head.type = MSG_ENGINE_SET_DATA;
    message.words[0] = 55;
    target.m_handle = 3;
    strcpy(group.m_name, "fkl");
    api.m_target = &target;
    service.m_frameCount = 1;
    service.m_track = &group;
    service.m_getLightResult = &node;
    fakel.m_api = &api;
    fakel.m_renderService = &service;
    fakel.m_effectService = &sound;

    SD1_CHECK_INT(fakel.ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(fakel.m_spawnHandle, 10);
    SD1_CHECK_INT(service.m_removeCount, 0);
    SD1_CHECK_INT(fakel.ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(fakel.m_spawnHandle, 11);
    SD1_CHECK_INT(service.m_removeCount, 1);
    SD1_CHECK_INT(service.m_removedHandle, 10);
    SD1_CHECK(fakel.m_node == &node);
}
