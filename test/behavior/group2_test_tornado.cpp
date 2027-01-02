#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "TORNADO.h"
#include "message_cursor.h"

static int g_allocations = 0;

void *__cdecl operator new(size_t size)
{
    ++g_allocations;
    return malloc(size ? size : 1);
}

void __cdecl operator delete(void *memory)
{
    if (memory)
        --g_allocations;
    free(memory);
}

SD1_TEST(tornado_destructor_frees_smoke)
{
    int before = g_allocations;
    TORNADO *tornado = new TORNADO;
    tornado->m_smoke = new TORNADO_SMOKE(1);
    SD1_CHECK(tornado->m_smoke != 0);
    delete tornado;
    SD1_CHECK_INT(g_allocations, before);
}

SD1_TEST(tornado_guards_uninitialized_state)
{
    TORNADO *tornado = new TORNADO;
    SD1_CHECK_INT(tornado->ProcessMessage(0), 0);
    char message[32];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_ENGINE_SET_DATA;
    SD1_CHECK_INT(tornado->ProcessMessage((LPBYTE)message), 0);
    SD1_CHECK_INT(tornado->Execute(16), 0);
    SD1_CHECK_INT(tornado->Realize(16, 0), 0);
    delete tornado;
}
