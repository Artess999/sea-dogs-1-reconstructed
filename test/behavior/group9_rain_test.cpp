#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "Rain/RAIN.h"

class Group9RainService : public FakeService
{
public:
    virtual long LoadTextureResource(dword)
    {
        return 10;
    }
};

class Group9RainSound : public SOUND_API
{
public:
    virtual long PlaySoundByName(const char *, dword, dword)
    {
        return 20;
    }
};

class Group9RainApi : public FakeVapi
{
public:
    Group9RainService m_service;
    Group9RainSound m_sound;
    ENGINE_CAMERA_RECORD m_view;
    dword m_seaId;
    void *m_seaPtr;

    Group9RainApi()
    {
        memset(&m_view, 0, sizeof(m_view));
        m_seaId = -1;
        m_seaPtr = 0;
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return &m_service;
        if (interfaceType == 3)
            return &m_sound;
        return 0;
    }
    virtual void *GetCamera(dword) { return &m_view; }
    virtual long FindEntityByName(const char *name, const char *)
    {
        if (name && strcmp(name, "sea") == 0)
            return (long)m_seaId;
        return -1;
    }
    virtual dword GetEntity(dword handle)
    {
        if (handle == m_seaId)
            return (dword)m_seaPtr;
        return 0;
    }
};

SD1_TEST(group9_rain_init_rejects_missing_sea_and_execute_is_null_safe)
{
    RAIN *rain = new RAIN;
    Group9RainApi api;
    api.m_seaId = -1;
    SD1_CHECK_INT(rain->Init(&api), 0);
    delete rain;

    api.m_seaId = 5;
    api.m_seaPtr = 0;
    rain = new RAIN;
    SD1_CHECK_INT(rain->Init(&api), 0);
    delete rain;

    rain = new RAIN;
    ENGINE_CAMERA_RECORD view;
    memset(&view, 0, sizeof(view));
    rain->m_api = &api;
    rain->m_service = 0;
    rain->m_sound = 0;
    rain->m_view = &view;
    rain->m_sea = 0;
    rain->m_splashCount = 0;
    rain->m_dropCount = 0;
    SD1_CHECK_INT(rain->Execute(16), 1);
    SD1_CHECK_INT(rain->m_splashCount > 0, 1);
    SD1_CHECK_INT(rain->Realize(16, 0), 0);
    delete rain;
}
