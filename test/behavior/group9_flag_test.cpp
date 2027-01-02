#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "group3_mocks.h"
#include "FLAG.h"

static Group3Service g_flagService;
static Group3Vapi g_flagApi;

static void SetupFlagApi()
{
    g_flagApi.m_services[2] = &g_flagService;
    g_flagApi.m_findEntityHook = 0;
    g_flagApi.ResetMessages();
}

SD1_TEST(group9_flag_process_message_rejects_short_payloads)
{
    SetupFlagApi();
    FLAG *flag = new FLAG;
    SD1_CHECK_INT(flag->Init(&g_flagApi), 1);
    unsigned char buffer[64];
    memset(buffer, 0, sizeof(buffer));
    MESSAGE_CURSOR *message = (MESSAGE_CURSOR *)buffer;
    message->head.type = MSG_ENGINE_SET_PARAMETER;
    message->head.id = sizeof(MESSAGE_HEAD);
    SD1_CHECK_INT(flag->ProcessMessage(buffer), 0);

    memset(buffer, 0, sizeof(buffer));
    message->head.type = MSG_ENGINE_SET_PARAMETER;
    message->head.id = sizeof(MESSAGE_HEAD) + 1;
    ((byte *)&message->payload)[0] = 'K';
    SD1_CHECK_INT(flag->ProcessMessage(buffer), 0);

    memset(buffer, 0, sizeof(buffer));
    message->head.type = MSG_ENGINE_SET_PARAMETER;
    message->head.id = sizeof(MESSAGE_HEAD) + 3;
    ((byte *)&message->payload)[0] = 'K';
    ((byte *)&message->payload)[1] = 0x34;
    ((byte *)&message->payload)[2] = 0x12;
    SD1_CHECK_INT(flag->ProcessMessage(buffer), 1);
    FLAG_MESH *mesh = (FLAG_MESH *)flag->m_handle;
    SD1_CHECK(mesh != 0);
    if (mesh && mesh->faceCount > 0)
        SD1_CHECK_INT(mesh->faces[0].color, 0x1234);

    memset(buffer, 0, sizeof(buffer));
    message->head.type = MSG_ENGINE_SET_PARAMETER;
    message->head.id = sizeof(MESSAGE_HEAD) + 2;
    ((byte *)&message->payload)[0] = 'L';
    ((byte *)&message->payload)[1] = 0;
    SD1_CHECK_INT(flag->ProcessMessage(buffer), 0);

    memset(buffer, 0, sizeof(buffer));
    message->head.type = MSG_ENGINE_SET_PARAMETER;
    message->head.id = sizeof(MESSAGE_HEAD) + 5;
    ((byte *)&message->payload)[0] = 'L';
    float angle = 0.75f;
    memcpy(&((byte *)&message->payload)[1], &angle, sizeof(angle));
    SD1_CHECK_INT(flag->ProcessMessage(buffer), 1);
    SD1_CHECK_NEAR(flag->m_angleOffset, 0.75f, 0.0001f);
    delete flag;
}
