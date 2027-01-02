#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "game_codes.h"
#include "message_cursor.h"
#include "TOUCH/TOUCH.h"

class TouchVapi : public FakeVapi
{
public:
    TouchVapi() : m_nextId(100) {}

    dword m_nextId;
    FakeService m_service;

    virtual void *GetService(long, long)
    {
        return &m_service;
    }

    virtual long GetLayerId()
    {
        return 0;
    }

    virtual dword GetEntity(dword)
    {
        return ++m_nextId;
    }
};

SD1_TEST(touch_process_message_bounds_created_entities)
{
    TOUCH *touch = new TOUCH;
    TouchVapi api;
    SD1_CHECK_INT(touch->Init(&api), 1);
    struct
    {
        MESSAGE_HEAD head;
        dword payload[2];
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_EVENT;
    message.head.command = ENGINE_EVENT_ENTITY_CREATED;
    message.payload[1] = 7;
    for (int i = 0; i < TOUCH_ITEM_COUNT + 40; ++i)
    {
        SD1_CHECK_INT(touch->ProcessMessage((LPBYTE)&message), 1);
        message.payload[1]++;
    }
    SD1_CHECK_INT(touch->ProcessMessage((LPBYTE)&message), 1);
    delete touch;
}
