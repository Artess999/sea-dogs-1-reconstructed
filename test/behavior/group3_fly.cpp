#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "group3_mocks.h"
#include "Fly.h"

class Group3Sound : public SOUND_API
{
public:
    Group3Sound();
    virtual ~Group3Sound();
    virtual long PlaySoundByName(const char *name, dword position, dword flags);
    virtual void ControlSound(dword id, void *active);

    int m_playCount;
    int m_controlCount;
    float m_lastPosition[3];
};

Group3Sound::Group3Sound()
{
    m_playCount = 0;
    m_controlCount = 0;
    m_lastPosition[0] = 0.0f;
    m_lastPosition[1] = 0.0f;
    m_lastPosition[2] = 0.0f;
}

Group3Sound::~Group3Sound()
{
}

long Group3Sound::PlaySoundByName(const char *name, dword position, dword flags)
{
    ++m_playCount;
    const float *values = reinterpret_cast<const float *>(position);
    if (values)
    {
        m_lastPosition[0] = values[0];
        m_lastPosition[1] = values[1];
        m_lastPosition[2] = values[2];
    }
    return 1;
}

void Group3Sound::ControlSound(dword id, void *active)
{
    ++m_controlCount;
}

static Group3Service g_service;
static Group3Vapi g_api;
static Group3Sound g_sound;
static ENGINE_CAMERA_RECORD g_camera;

static void setupFlyInputs()
{
    g_api.m_services[2] = &g_service;
    g_api.m_services[3] = &g_sound;
    g_api.m_camera = &g_camera;
    g_service.m_texture = 1000;
    memset(&g_camera, 0, sizeof(g_camera));
    g_sound.m_playCount = 0;
    g_sound.m_controlCount = 0;
}

SD1_TEST(group3_fly_failed_init_destructor_is_safe)
{
    setupFlyInputs();
    FLY *fly = new FLY;
    SD1_CHECK_INT(fly->Init(0), 0);
    delete fly;

    g_api.m_camera = 0;
    fly = new FLY;
    SD1_CHECK_INT(fly->Init(&g_api), 0);
    delete fly;
    SD1_CHECK_INT(g_sound.m_controlCount, 0);
}

SD1_TEST(group3_fly_particles_and_sound_use_full_position)
{
    setupFlyInputs();
    FLY *fly = new FLY;
    SD1_CHECK_INT(fly->Init(&g_api), 1);

    unsigned char messageBuffer[sizeof(MESSAGE_CURSOR) + 32];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *message = (MESSAGE_CURSOR *)messageBuffer;
    message->head.type = MSG_ENGINE_SET_DATA;
    float *payload = reinterpret_cast<float *>(&message->payload.word.firstWord);
    payload[0] = 1.5f;
    payload[1] = 2.5f;
    payload[2] = 3.5f;
    SD1_CHECK_INT(fly->ProcessMessage((LPBYTE)messageBuffer), 1);
    SD1_CHECK_NEAR(fly->m_particles[0].x, 1.5f, 0.0001f);
    SD1_CHECK_NEAR(fly->m_particles[0].y, 2.5f, 0.0001f);
    SD1_CHECK_NEAR(fly->m_particles[0].z, 3.5f, 0.0001f);
    SD1_CHECK_INT(fly->m_particles[31].x == 1.5f, 1);
    SD1_CHECK_INT(fly->m_particles[31].y == 2.5f, 1);
    SD1_CHECK_INT(fly->m_particles[31].z == 3.5f, 1);
    SD1_CHECK_INT(g_sound.m_playCount, 1);
    SD1_CHECK_NEAR(g_sound.m_lastPosition[0], 1.5f, 0.0001f);
    SD1_CHECK_NEAR(g_sound.m_lastPosition[1], 2.5f, 0.0001f);
    SD1_CHECK_NEAR(g_sound.m_lastPosition[2], 3.5f, 0.0001f);

    fly->m_count = -1;
    g_camera.m_vecA.x = 1.5f;
    g_camera.m_vecA.y = 2.5f;
    g_camera.m_vecA.z = 3.5f;
    SD1_CHECK_INT(fly->Execute(0), 1);
    SD1_CHECK_INT(g_sound.m_playCount, 2);
    SD1_CHECK_NEAR(g_sound.m_lastPosition[0], 1.5f, 0.0001f);
    SD1_CHECK_NEAR(g_sound.m_lastPosition[1], 2.5f, 0.0001f);
    SD1_CHECK_NEAR(g_sound.m_lastPosition[2], 3.5f, 0.0001f);
    delete fly;
    SD1_CHECK_INT(g_sound.m_controlCount, 1);
}
