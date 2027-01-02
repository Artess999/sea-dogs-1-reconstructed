#include "test_framework.h"
#include <windows.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "ITEM.h"
#include "message_cursor.h"

class Group6ItemVapi : public FakeVapi
{
public:
    Group6ItemVapi()
    {
        m_modelId = 10;
        m_loadName[0] = 0;
        m_loadCount = 0;
        m_sendCount = 0;
        m_node = (GAME_ENTITY *)calloc(1, sizeof(GAME_ENTITY));
    }
    ~Group6ItemVapi() { free(m_node); }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return &m_service;
        return 0;
    }
    virtual long CreateEntityDefault(const char *, long, long) { return m_modelId; }
    virtual dword GetEntity(dword handle) { return handle == (dword)m_modelId ? (dword)m_node : 0; }
    virtual long LoadResourceByName(long, const char *name)
    {
        ++m_loadCount;
        if (name)
            strncpy(m_loadName, name, sizeof(m_loadName) - 1);
        return -1;
    }
    virtual long __cdecl Send_Message(long, long, long, char *, ...)
    {
        ++m_sendCount;
        return 1;
    }

    FakeService m_service;
    GAME_ENTITY *m_node;
    int m_modelId;
    int m_loadCount;
    char m_loadName[128];
    int m_sendCount;
};

static void group6FillItemSetData(char *message, int itemIndex, int itemAmount)
{
    memset(message, 0, 256);
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_ENGINE_SET_DATA;
    dword *words = &cursor->payload.word.firstWord;
    words[0] = (dword)itemIndex;
    words[1] = (dword)itemAmount;
    words[2] = 1;
    words[3] = 2;
    words[4] = 3;
}

SD1_TEST(item_constructor_initializes_fields_and_destructor_handles_missing_api)
{
    ITEM *item = new ITEM;
    SD1_CHECK_INT(item->m_itemIndex, 0);
    SD1_CHECK_INT(item->m_itemAmount, 0);
    SD1_CHECK(item->m_fallHandle == -1);
    SD1_CHECK(item->m_api == 0);
    SD1_CHECK(item->m_service == 0);
    delete item;
}

SD1_TEST(item_event_message_returns_initialized_values)
{
    ITEM *item = new ITEM;
    dword indexOut = 0xFFFFFFFF;
    dword amountOut = 0xFFFFFFFF;
    char message[64];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_ENGINE_EVENT;
    void **pointers = (void **)&cursor->payload.word.firstWord;
    pointers[0] = &indexOut;
    pointers[1] = &amountOut;
    item->ProcessMessage((LPBYTE)message);
    SD1_CHECK_INT(indexOut, 0);
    SD1_CHECK_INT(amountOut, 0);
    delete item;
}

SD1_TEST(item_set_data_rejects_out_of_range_sprite_and_uses_valid_name)
{
    Group6ItemVapi api;
    ITEM *item = new ITEM;
    item->m_api = &api;
    item->m_service = &api.m_service;
    char message[256];
    group6FillItemSetData(message, 100, 1);
    item->ProcessMessage((LPBYTE)message);
    SD1_CHECK_INT(api.m_loadCount, 0);
    SD1_CHECK_INT(item->m_handle, -1);
    SD1_CHECK_INT(item->m_itemIndex, 100);
    SD1_CHECK_INT(item->m_itemAmount, 1);

    group6FillItemSetData(message, 0, 2);
    item->ProcessMessage((LPBYTE)message);
    SD1_CHECK_INT(api.m_loadCount, 1);
    SD1_CHECK_STR(api.m_loadName, "inv_gold.cff");
    delete item;
}
