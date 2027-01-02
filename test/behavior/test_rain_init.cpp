#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "Rain/RAIN.h"

SOUND_API::~SOUND_API()
{
}

long SOUND_API::PlaySoundByName(const char *, dword, dword)
{
    return 0;
}

long SOUND_API::SetSoundParam(dword, dword, dword)
{
    return 0;
}

void SOUND_API::ControlSound(dword, void *)
{
}

void SOUND_API::PlayMusic(char *, dword)
{
}

void SOUND_API::SetSoundParams(CVECTOR, CVECTOR)
{
}

void SOUND_API::ControlMusic(dword)
{
}

float SOUND_API::GetMusicProgress(dword)
{
    return 0.0f;
}

void SOUND_API::ReleaseSound(dword)
{
}

void SOUND_API::SetMasterVolume(float)
{
}

dword SOUND_API::IsMusicEnabled()
{
    return 0;
}

dword SOUND_API::IsSoundEnabled()
{
    return 0;
}

dword SOUND_API::IsSoundPlayingById(dword)
{
    return 0;
}

dword SOUND_API::IsSoundPlaying(char *)
{
    return 0;
}

class RainTestSound : public SOUND_API
{
public:
    virtual ~RainTestSound() {}
    virtual long PlaySoundByName(const char *, dword, dword) { return 7; }
    virtual long SetSoundParam(dword, dword, dword) { return 0; }
    virtual void ControlSound(dword, void *) {}
    virtual void PlayMusic(char *, dword) {}
    virtual void SetSoundParams(CVECTOR, CVECTOR) {}
    virtual void ControlMusic(dword) {}
    virtual float GetMusicProgress(dword) { return 0.0f; }
    virtual void ReleaseSound(dword) {}
    virtual void SetMasterVolume(float) {}
    virtual dword IsMusicEnabled() { return 0; }
    virtual dword IsSoundEnabled() { return 0; }
    virtual dword IsSoundPlayingById(dword) { return 0; }
    virtual dword IsSoundPlaying(char *) { return 0; }
};

class RainTestService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 1; }
};

class RainTestVapi : public FakeVapi
{
public:
    RainTestVapi()
    {
        memset(&m_camera, 0, sizeof(m_camera));
        m_service = 0;
        m_sound = 0;
        m_sea = 0;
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
    virtual void *GetCamera(dword) { return &m_camera; }
    virtual long FindEntityByName(const char *, const char *) { return 5; }
    virtual dword GetEntity(dword) { return (dword)m_sea; }

    RainTestService *m_service;
    RainTestSound *m_sound;
    SEA *m_sea;
    ENGINE_CAMERA_RECORD m_camera;
};

SD1_TEST(rain_init_rejects_missing_sound_service)
{
    RainTestVapi api;
    RainTestService service;
    api.m_service = &service;
    api.m_sound = 0;
    RAIN *rain = new RAIN;
    SD1_CHECK_INT(rain->RAIN::Init(&api), 0);
    SD1_CHECK(rain->m_sound == 0);
    SD1_CHECK_INT(rain->m_dropCount, 0);
    delete rain;
}

SD1_TEST(rain_init_zeroes_initial_drops)
{
    RainTestVapi api;
    RainTestService service;
    RainTestSound sound;
    SEA *sea = (SEA *)calloc(1, sizeof(SEA));
    api.m_service = &service;
    api.m_sound = &sound;
    api.m_sea = sea;
    RAIN *rain = new RAIN;
    SD1_CHECK_INT(rain->RAIN::Init(&api), 1);
    SD1_CHECK_INT(rain->m_dropCount, 100);
    SD1_CHECK_INT(rain->m_handle, 7);
    for (int i = 0; i < 100; ++i)
    {
        SD1_CHECK_INT(rain->m_drops[i].x == 0.0f, 1);
        SD1_CHECK_INT(rain->m_drops[i].y == 0.0f, 1);
        SD1_CHECK_INT(rain->m_drops[i].z == 0.0f, 1);
    }
    delete rain;
    free(sea);
}
