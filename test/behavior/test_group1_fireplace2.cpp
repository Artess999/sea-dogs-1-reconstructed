#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "layer_data.h"
#include "FirePlace2/FIREPLACE2.h"

class FireplaceSound : public SOUND_API
{
public:
    virtual ~FireplaceSound() {}
    virtual long PlaySoundByName(const char *, dword, dword) { return 0; }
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

class FireplaceService : public FakeService
{
public:
    FireplaceService()
        : m_lightReturn(0), m_nextLight(1), m_removeCount(0), m_resetCount(0), m_addCount(0)
    {
        memset(&m_layer, 0, sizeof(m_layer));
        memset(&m_node, 0, sizeof(m_node));
        memset(m_removed, 0, sizeof(m_removed));
    }

    RENDER_NODE m_node;
    RENDER_NODE *m_lightReturn;
    long m_nextLight;
    int m_removeCount;
    int m_resetCount;
    int m_addCount;
    dword m_removed[16];
    LAYER_DATA m_layer;

    virtual void *GetLayerData() { return &m_layer; }
    virtual void ResetLayerLights() { ++m_resetCount; }
    virtual long AddLight() { ++m_addCount; return m_nextLight++; }
    virtual void RemoveLight(dword slot)
    {
        if (m_removeCount < 16)
            m_removed[m_removeCount] = slot;
        ++m_removeCount;
    }
    virtual long GetLight(dword) { return (long)m_lightReturn; }
    virtual long LoadTextureResource(dword) { return 1; }
};

class FireplaceVapi : public FakeVapi
{
public:
    FireplaceVapi() : m_renderer(0), m_sound(0), m_returnRender(true), m_returnSound(true) {}

    FireplaceService *m_renderer;
    FireplaceSound *m_sound;
    bool m_returnRender;
    bool m_returnSound;

    virtual void *GetService(long, long type)
    {
        if (type == 2)
            return m_returnRender ? m_renderer : 0;
        if (type == 3)
            return m_returnSound ? m_sound : 0;
        return 0;
    }

    virtual long GetLayerId() { return 0; }
};

SD1_TEST(fireplace_destructor_handles_fresh_and_failed_init_objects)
{
    FIREPLACE2 *fresh = new FIREPLACE2;
    delete fresh;

    FireplaceVapi api;
    api.m_returnRender = false;
    FIREPLACE2 *failed = new FIREPLACE2;
    SD1_CHECK_INT(failed->Init(&api), 0);
    delete failed;

    FireplaceSound sound;
    FireplaceService service;
    api.m_renderer = &service;
    api.m_sound = &sound;
    api.m_returnRender = true;
    FIREPLACE2 *init = new FIREPLACE2;
    SD1_CHECK_INT(init->Init(&api), 1);
    delete init;
}

SD1_TEST(fireplace_execute_tolerates_missing_node)
{
    FIREPLACE2 *fire = new FIREPLACE2;
    struct
    {
        MESSAGE_HEAD head;
        dword payload[3];
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_SET_PARAMETER;
    float remainingX = 1.0f;
    float remainingZ = 1.0f;
    memcpy(&message.payload[0], &remainingX, sizeof(remainingX));
    memcpy(&message.payload[1], &remainingZ, sizeof(remainingZ));
    message.payload[2] = 4;
    SD1_CHECK_INT(fire->ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(fire->m_ready, 1);
    SD1_CHECK(fire->m_node == 0);
    SD1_CHECK_INT(fire->Execute(16), 0);
    SD1_CHECK_INT(fire->Execute(16), 1);
    delete fire;
}

SD1_TEST(fireplace_repeated_set_data_releases_previous_light)
{
    FIREPLACE2 *fire = new FIREPLACE2;
    FireplaceService service;
    service.m_lightReturn = &service.m_node;
    fire->m_renderer = &service;

    struct
    {
        MESSAGE_HEAD head;
        float payload[6];
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_SET_DATA;
    message.payload[0] = 1.0f;
    message.payload[1] = 2.0f;
    message.payload[2] = 3.0f;
    message.payload[3] = 0.5f;
    message.payload[4] = 1.5f;
    message.payload[5] = 2.5f;

    SD1_CHECK_INT(fire->ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(fire->m_secondNodeHandle, 1);
    SD1_CHECK_INT(service.m_removeCount, 0);
    SD1_CHECK_INT(fire->ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(fire->m_secondNodeHandle, 2);
    SD1_CHECK(service.m_removeCount >= 1);
    SD1_CHECK_INT(service.m_removed[0], 1);
    fire->m_secondNodeHandle = -1;
    delete fire;
}

SD1_TEST(fireplace_process_message_tolerates_missing_light)
{
    FIREPLACE2 *fire = new FIREPLACE2;
    FireplaceService service;
    service.m_lightReturn = 0;
    fire->m_renderer = &service;

    struct
    {
        MESSAGE_HEAD head;
        float payload[6];
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_SET_DATA;
    message.payload[0] = 1.0f;
    message.payload[1] = 2.0f;
    message.payload[2] = 3.0f;
    message.payload[3] = 0.5f;
    message.payload[4] = 1.5f;
    message.payload[5] = 2.5f;
    SD1_CHECK_INT(fire->ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK(fire->m_node == 0);
    SD1_CHECK_INT(fire->m_ready, 1);
    fire->m_fadeFrames = 200;
    SD1_CHECK_INT(fire->Execute(16), 0);
    SD1_CHECK_INT(fire->Execute(16), 1);
    fire->m_secondNodeHandle = -1;
    delete fire;
}
