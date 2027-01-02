#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "Make_Light.h"
#include "message_cursor.h"

class Group6LightService : public FakeService
{
public:
    Group6LightService()
    {
        m_group = 0;
        m_frameCount = 0;
        m_removeLightCalls = 0;
        m_addLightCalls = 0;
        m_getLightResult = 0;
    }
    virtual long GetFrameCount(dword) { return m_frameCount; }
    virtual long GetTrack(dword, dword, dword, dword) { return (long)m_group; }
    virtual long AddLight()
    {
        ++m_addLightCalls;
        return 5;
    }
    virtual void RemoveLight(dword) { ++m_removeLightCalls; }
    virtual long GetLight(dword) { return (long)m_getLightResult; }

    GeometryGroup *m_group;
    long m_frameCount;
    int m_removeLightCalls;
    int m_addLightCalls;
    void *m_getLightResult;
};

class Group6LightVapi : public FakeVapi
{
public:
    Group6LightVapi()
    {
        m_service = 0;
        m_sound = 0;
        m_createCount = 0;
    }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return m_service;
        if (interfaceType == 3)
            return m_sound;
        return 0;
    }
    virtual long CreateEntityDefault(const char *, long, long)
    {
        ++m_createCount;
        return 11;
    }
    virtual long __cdecl Send_Message(long, long, long, char *, ...) { return 1; }

    Group6LightService *m_service;
    SOUND_API *m_sound;
    int m_createCount;
};

SD1_TEST(make_light_constructor_initializes_entries_and_failed_init_destructor_is_safe)
{
    MAKE_LIGHT *light = new MAKE_LIGHT;
    for (int i = 0; i < MAKE_LIGHT_ENTRY_CAPACITY; ++i)
    {
        SD1_CHECK(light->m_entries[i].light == -1);
        SD1_CHECK(light->m_entries[i].effect == -1);
    }
    delete light;

    Group6LightVapi api;
    light = new MAKE_LIGHT;
    SD1_CHECK_INT(light->Init(0), 0);
    delete light;
    light = new MAKE_LIGHT;
    SD1_CHECK_INT(light->Init(&api), 0);
    delete light;
}

SD1_TEST(make_light_handles_missing_track_and_light)
{
    Group6LightVapi api;
    Group6LightService service;
    SOUND_API sound;
    api.m_service = &service;
    api.m_sound = &sound;
    MAKE_LIGHT *light = new MAKE_LIGHT;
    SD1_CHECK_INT(light->Init(&api), 1);

    service.m_frameCount = 1;
    service.m_group = 0;
    char message[64];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_ENGINE_SET_DATA;
    cursor->payload.word.firstWord = 1;
    SD1_CHECK_INT(light->ProcessMessage((LPBYTE)message), 1);

    GeometryGroup *group = (GeometryGroup *)calloc(1, sizeof(GeometryGroup));
    group->m_flags = 0;
    group->m_name[0] = 'l';
    group->m_name[1] = 'm';
    group->m_name[2] = 'l';
    group->m_name[3] = 0;
    service.m_group = group;
    service.m_getLightResult = 0;
    SD1_CHECK_INT(light->ProcessMessage((LPBYTE)message), 1);
    SD1_CHECK_INT(service.m_addLightCalls, 1);
    free(group);
    delete light;
}
