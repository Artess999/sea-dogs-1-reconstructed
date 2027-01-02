#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "WS_PROGRESS.h"
#include "message_cursor.h"

class Group6ProgressVapi : public FakeVapi
{
public:
    Group6ProgressVapi() { m_service = 0; m_layerId = 0; }
    Group6ProgressVapi(int layerId) { m_service = 0; m_layerId = layerId; }
    virtual long GetLayerId() { return m_layerId; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return m_service;
        return 0;
    }
    FakeService *m_service;
    long m_layerId;
};

SD1_TEST(ws_progress_constructor_initializes_child_and_destructor_safe)
{
    WS_PROGRESS *progress = new WS_PROGRESS;
    SD1_CHECK_INT(progress->m_child, 0);
    SD1_CHECK(progress->m_api == 0);
    delete progress;

    Group6ProgressVapi api;
    progress = new WS_PROGRESS;
    SD1_CHECK_INT(progress->Init(&api), 0);
    delete progress;
}

SD1_TEST(ws_progress_set_parameter_text_is_bounded)
{
    WS_PROGRESS *progress = new WS_PROGRESS;
    progress->m_child = 0x11223344;
    char message[700];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_ENGINE_SET_PARAMETER;
    char *payload = (char *)&cursor->payload.word.firstWord;
    float value = 0.25f;
    memcpy(payload, &value, sizeof(value));
    char *text = payload + 8;
    for (int i = 0; i < 600; ++i)
        text[i] = 'W';
    text[600] = 0;
    progress->ProcessMessage((LPBYTE)message);
    SD1_CHECK_INT(progress->m_child, 0x11223344);
    SD1_CHECK_INT(progress->m_text[WS_PROGRESS_TEXT_CAPACITY - 1], 0);
    SD1_CHECK_INT((int)strlen(progress->m_text), WS_PROGRESS_TEXT_CAPACITY - 1);
    SD1_CHECK(progress->m_value == 0.25f);
    delete progress;
}
