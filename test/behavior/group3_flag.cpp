#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "group3_mocks.h"
#include "FLAG.h"

static int g_allocFailOnCall = -1;
static int g_outstandingAllocations = 0;

void *operator new(size_t size)
{
    if (g_allocFailOnCall >= 0)
    {
        if (g_allocFailOnCall == 0)
        {
            g_allocFailOnCall = -1;
            return 0;
        }
        --g_allocFailOnCall;
    }
    void *pointer = malloc(size ? size : 1);
    if (pointer)
        ++g_outstandingAllocations;
    return pointer;
}

void *operator new[](size_t size)
{
    return operator new(size);
}

void operator delete(void *pointer)
{
    if (pointer)
    {
        --g_outstandingAllocations;
        free(pointer);
    }
}

void operator delete[](void *pointer)
{
    operator delete(pointer);
}

static Group3Service g_service;
static Group3Vapi g_api;

static void resetAlloc()
{
    g_allocFailOnCall = -1;
    g_outstandingAllocations = 0;
}

SD1_TEST(group3_flag_destructor_handles_uninitialized_handle)
{
    resetAlloc();
    FLAG *flag = new FLAG;
    delete flag;

    resetAlloc();
    flag = new FLAG;
    SD1_CHECK_INT(flag->Init(0), 0);
    delete flag;
}

SD1_TEST(group3_flag_allocations_are_checked_and_freed)
{
    g_api.m_services[2] = &g_service;
    g_api.m_findEntityHook = 0;
    g_api.ResetMessages();

    for (int failCall = 0; failCall < 3; ++failCall)
    {
        resetAlloc();
        FLAG *flag = new FLAG;
        SD1_CHECK_INT(g_outstandingAllocations, 1);
        g_allocFailOnCall = failCall;
        SD1_CHECK_INT(flag->Init(&g_api), 0);
        SD1_CHECK_INT(flag->m_handle, -1);
        SD1_CHECK_INT(g_outstandingAllocations, 1);
        delete flag;
        SD1_CHECK_INT(g_outstandingAllocations, 0);
    }

    resetAlloc();
    FLAG *flag = new FLAG;
    SD1_CHECK_INT(g_outstandingAllocations, 1);
    SD1_CHECK_INT(flag->Init(&g_api), 1);
    SD1_CHECK(flag->m_handle > 0);
    SD1_CHECK_INT(g_outstandingAllocations, 4);

    unsigned char messageBuffer[sizeof(MESSAGE_CURSOR)];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *message = (MESSAGE_CURSOR *)messageBuffer;
    message->head.type = MSG_ENGINE_SET_PARAMETER;
    message->payload.word.firstWord = 'Q';
    SD1_CHECK_INT(flag->ProcessMessage((LPBYTE)messageBuffer), 1);
    SD1_CHECK_INT(g_outstandingAllocations, 4);
    delete flag;
    SD1_CHECK_INT(g_outstandingAllocations, 0);
}
