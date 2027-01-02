#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include <math.h>
#include "group3_mocks.h"
#include "sky.h"

Entity *CreateEntity();

static Group3Service g_service;
static Group3Vapi g_api;

SD1_TEST(group3_sky_realize_handles_missing_camera)
{
    g_service.m_setRenderStateCount = 0;
    g_api.m_services[2] = &g_service;
    g_api.m_camera = 0;
    SKY *sky = (SKY *)CreateEntity();
    SD1_CHECK(sky != 0);
    SD1_CHECK_INT(sky->Init(&g_api), 1);
    sky->m_texture = 1000;
    SD1_CHECK_INT(sky->Realize(0, 0), 1);
    SD1_CHECK_INT(g_service.m_setRenderStateCount >= 2, 1);
    delete sky;
}

SD1_TEST(group3_sky_process_message_handles_zero_light_vector)
{
    SKY *sky = (SKY *)CreateEntity();
    SD1_CHECK(sky != 0);

    static unsigned char messageBuffer[128];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)messageBuffer;
    cursor->head.type = MSG_ENGINE_SET_DATA;
    dword *words = &cursor->payload.word.firstWord;
    words[0] = 0x3A83126F;
    words[1] = 0x3A83126F;
    words[2] = 0xFF000000;
    words[3] = 0x00FFFFFF;
    words[4] = 0xFF000000;
    words[5] = 0x00000001;
    words[6] = 0;
    words[7] = 0;
    words[8] = 0;
    words[9] = 0x3F800000;
    SD1_CHECK_INT(sky->ProcessMessage((LPBYTE)messageBuffer), 1);
    SD1_CHECK_INT(sky->m_light.x == 0.0f, 1);
    SD1_CHECK_INT(sky->m_light.y == 0.0f, 1);
    SD1_CHECK_INT(sky->m_light.z == 0.0f, 1);
    SD1_CHECK(!(sky->m_light.x != sky->m_light.x));
    SD1_CHECK(!(sky->m_light.y != sky->m_light.y));
    SD1_CHECK(!(sky->m_light.z != sky->m_light.z));

    float *floats = reinterpret_cast<float *>(&words[6]);
    floats[0] = 3.0f;
    floats[1] = 4.0f;
    floats[2] = 0.0f;
    SD1_CHECK_INT(sky->ProcessMessage((LPBYTE)messageBuffer), 1);
    SD1_CHECK_NEAR(sky->m_light.x, 0.6f, 0.001f);
    SD1_CHECK_NEAR(sky->m_light.y, 0.8f, 0.001f);
    SD1_CHECK_NEAR(sky->m_light.z, 0.0f, 0.001f);
    delete sky;
}
