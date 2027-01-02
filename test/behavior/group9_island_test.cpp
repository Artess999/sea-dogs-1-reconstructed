#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "message_cursor.h"
#include "ISLAND/ISLAND.h"

SD1_TEST(group9_island_process_message_clamps_models_id)
{
    FakeVapi api;
    ISLAND *island = new ISLAND;
    island->m_api = &api;
    island->m_worldFort = 0;
    island->m_notifyOnLoad = 0;
    island->m_models = 0;
    island->m_modelsID[0] = 0;
    unsigned char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    MESSAGE_CURSOR *message = (MESSAGE_CURSOR *)buffer;
    message->head.type = MSG_ENGINE_SET_DATA;
    message->head.id = sizeof(MESSAGE_HEAD) + sizeof(dword) + 600;
    dword *lengthWord = &message->payload.word.firstWord;
    lengthWord[0] = 600;
    memset((byte *)&message->payload.word.secondWord, 'A', 600);
    SD1_CHECK_INT(island->ProcessMessage(buffer), -1);
    SD1_CHECK_INT(strlen(island->m_modelsID), MAX_PATH - 1);
    SD1_CHECK_INT(island->m_modelsID[MAX_PATH - 1], 0);

    memset(buffer, 0, sizeof(buffer));
    message->head.type = MSG_ENGINE_SET_DATA;
    message->head.id = sizeof(MESSAGE_HEAD) + sizeof(dword) + 5;
    message->payload.word.firstWord = 600;
    memset((byte *)&message->payload.word.secondWord, 'B', 600);
    SD1_CHECK_INT(island->ProcessMessage(buffer), -1);
    SD1_CHECK_INT(strlen(island->m_modelsID), 5);
    SD1_CHECK_STR(island->m_modelsID, "BBBBB");
    delete island;
}
