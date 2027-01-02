#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "SHADER.h"
#include "message_cursor.h"

class Group6ShaderSound : public SOUND_API
{
public:
    Group6ShaderSound()
    {
        m_calls = 0;
        m_lastVolume = -1.0f;
    }
    virtual ~Group6ShaderSound() {}
    virtual long PlaySoundByName(const char *, dword, dword) { return 0; }
    virtual long SetSoundParam(dword, dword, dword) { return 0; }
    virtual void ControlSound(dword, void *) {}
    virtual void PlayMusic(char *, dword) {}
    virtual void SetSoundParams(CVECTOR, CVECTOR) {}
    virtual void ControlMusic(dword) {}
    virtual float GetMusicProgress(dword) { return 0.0f; }
    virtual void ReleaseSound(dword) {}
    virtual void SetMasterVolume(float volume)
    {
        ++m_calls;
        m_lastVolume = volume;
    }
    virtual dword IsMusicEnabled() { return 0; }
    virtual dword IsSoundEnabled() { return 0; }
    virtual dword IsSoundPlayingById(dword) { return 0; }
    virtual dword IsSoundPlaying(char *) { return 0; }

    int m_calls;
    float m_lastVolume;
};

class Group6ShaderService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 1; }
};

class Group6ShaderVapi : public FakeVapi
{
public:
    Group6ShaderVapi()
    {
        m_service = 0;
        m_sound = 0;
        m_config = 0;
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
    virtual void GetScreenSize(void *size)
    {
        long *values = (long *)size;
        values[0] = 800;
        values[1] = 600;
    }
    virtual void *GetGameConfig() { return m_config; }

    Group6ShaderService *m_service;
    Group6ShaderSound *m_sound;
    void *m_config;
};

SD1_TEST(shader_init_rejects_missing_services_and_destructor_is_safe)
{
    Group6ShaderVapi api;
    Group6ShaderService service;
    Group6ShaderSound sound;
    api.m_service = &service;
    api.m_sound = 0;
    SHADER *shader = new SHADER;
    SD1_CHECK_INT(shader->Init(&api), 0);
    delete shader;

    api.m_service = 0;
    api.m_sound = &sound;
    shader = new SHADER;
    SD1_CHECK_INT(shader->Init(&api), 0);
    SD1_CHECK_INT(sound.m_calls, 0);
    delete shader;
}

SD1_TEST(shader_init_initializes_fade_fields_and_handles_null_config)
{
    Group6ShaderVapi api;
    Group6ShaderService service;
    Group6ShaderSound sound;
    api.m_service = &service;
    api.m_sound = &sound;
    api.m_config = 0;
    SHADER *shader = new SHADER;
    SD1_CHECK_INT(shader->Init(&api), 1);
    SD1_CHECK(shader->m_levelRatio == 1.0f);
    SD1_CHECK(shader->m_levelBase == 1.0f);
    SD1_CHECK(shader->m_levelScale == 0.0f);
    SD1_CHECK(shader->m_alpha == 1.0f);
    SD1_CHECK(shader->m_alphaBase == 1.0f);
    SD1_CHECK(shader->m_alphaScale == 0.0f);
    SD1_CHECK(shader->m_currentFrame == 0);
    SD1_CHECK(shader->m_endFrame == 0);
    SD1_CHECK(shader->m_applyAlpha == 0);
    SD1_CHECK(shader->m_target == 0);

    char message[64];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_ENGINE_SET_PARAMETER;
    dword *words = &cursor->payload.word.firstWord;
    words[0] = 0;
    words[1] = 1;
    words[2] = 100;
    shader->ProcessMessage((LPBYTE)message);
    SD1_CHECK(shader->m_levelScale == 0.0f);
    SD1_CHECK(shader->m_alphaScale == 0.0f);
    SD1_CHECK(shader->m_target == 0);
    SD1_CHECK(shader->m_applyAlpha == 1);
    SD1_CHECK(shader->m_endFrame == 100);
    delete shader;
    SD1_CHECK_INT(sound.m_calls, 1);
    SD1_CHECK(sound.m_lastVolume == 1.0f);
}
