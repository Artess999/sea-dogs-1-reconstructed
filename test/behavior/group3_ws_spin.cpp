#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include <math.h>
#include "group3_mocks.h"
#include "WS_SPIN.h"

Entity *CreateEntity(char *name);

static Group3Service g_service;
static Group3Vapi g_api;
static int g_createCall;
static long g_createResults[4];

static long CreateDefaultHook(const char *name, long type, long initArg)
{
    long result = 0;
    if (g_createCall < 4)
        result = g_createResults[g_createCall];
    ++g_createCall;
    return result;
}

static void setupInputs(long first, long second)
{
    g_createCall = 0;
    g_createResults[0] = first;
    g_createResults[1] = second;
    g_api.m_services[2] = &g_service;
    g_api.m_createDefaultHook = CreateDefaultHook;
    g_api.m_screen[0] = 1024;
    g_api.m_screen[1] = 768;
    g_api.ResetMessages();
}

SD1_TEST(group3_ws_spin_initializes_fields_and_checks_child_creation)
{
    setupInputs(100, 101);
    WS_SPIN *spin = (WS_SPIN *)CreateEntity("test");
    SD1_CHECK(spin != 0);
    SD1_CHECK_INT(spin->m_unusedChild, 0);
    SD1_CHECK_INT(spin->m_btnLeft, 0);
    SD1_CHECK_INT(spin->m_btnRight, 0);
    SD1_CHECK_INT(spin->m_edit, -1);
    SD1_CHECK_INT(spin->Init(0), 0);
    delete spin;

    setupInputs(100, 101);
    spin = (WS_SPIN *)CreateEntity("test");
    SD1_CHECK_INT(spin->Init(&g_api), 1);
    SD1_CHECK_INT(spin->m_btnLeft, 100);
    SD1_CHECK_INT(spin->m_btnRight, 101);
    SD1_CHECK_INT(g_api.m_messageLogCount, 2);
    SD1_CHECK_INT(g_api.m_messages[0].m_message, MSG_XWINDOWS_SET_NOTIFY_TARGET);
    SD1_CHECK_INT(g_api.m_messages[0].m_destination, 100);
    SD1_CHECK_INT(g_api.m_messages[1].m_message, MSG_XWINDOWS_SET_NOTIFY_TARGET);
    SD1_CHECK_INT(g_api.m_messages[1].m_destination, 101);
    delete spin;

    setupInputs(100, 0);
    spin = (WS_SPIN *)CreateEntity("test");
    SD1_CHECK_INT(spin->Init(&g_api), 0);
    SD1_CHECK_INT(spin->m_btnLeft, 0);
    SD1_CHECK_INT(spin->m_btnRight, 0);
    SD1_CHECK_INT(g_api.m_commandCount, 1);
    SD1_CHECK_INT(g_api.m_lastMessage, MSG_ENGINE_DELETE_ENTITY);
    SD1_CHECK_INT(g_api.m_lastSource, 100);
    delete spin;
}

SD1_TEST(group3_ws_spin_layout_labels_right_button_and_geometry)
{
    setupInputs(100, 101);
    WS_SPIN *spin = (WS_SPIN *)CreateEntity("test");
    SD1_CHECK_INT(spin->Init(&g_api), 1);
    spin->m_edit = 102;
    spin->m_rect.left = 10.0f;
    spin->m_rect.top = 20.0f;
    spin->m_rect.right = 110.0f;
    spin->m_rect.bottom = 60.0f;
    spin->m_flags = 0x400;
    g_api.ResetMessages();
    spin->Layout();

    int ampersandIndex = -1;
    int caretIndex = -1;
    int editRectIndex = -1;
    for (int index = 0; index < g_api.m_messageLogCount; ++index)
    {
        GROUP3_MESSAGE_LOG *entry = &g_api.m_messages[index];
        if (entry->m_message == MSG_XWINDOWS_SET_STRING && strcmp(entry->m_text, "&") == 0)
            ampersandIndex = index;
        if (entry->m_message == MSG_XWINDOWS_SET_STRING && strcmp(entry->m_text, "^") == 0)
            caretIndex = index;
        if (entry->m_message == MSG_XWINDOWS_SET_RECT && entry->m_destination == 102)
            editRectIndex = index;
    }
    SD1_CHECK(caretIndex >= 0);
    SD1_CHECK(ampersandIndex >= 0);
    if (caretIndex >= 0)
        SD1_CHECK_INT(g_api.m_messages[caretIndex].m_destination, 100);
    if (ampersandIndex >= 0)
        SD1_CHECK_INT(g_api.m_messages[ampersandIndex].m_destination, 101);
    SD1_CHECK(editRectIndex >= 0);
    if (editRectIndex >= 0)
    {
        RECT_F editRect;
        memcpy(&editRect, g_api.m_messages[editRectIndex].m_bytes, sizeof(editRect));
        float expectedBottom = -40.0f - 0.00125f;
        SD1_CHECK_NEAR(editRect.top, 120.00125f, 0.001f);
        SD1_CHECK_NEAR(editRect.bottom, expectedBottom, 0.001f);
    }
    delete spin;
}

SD1_TEST(group3_ws_spin_forwards_clamped_string_length)
{
    setupInputs(100, 101);
    WS_SPIN *spin = (WS_SPIN *)CreateEntity("test");
    SD1_CHECK_INT(spin->Init(&g_api), 1);
    spin->m_edit = 102;
    spin->m_notifyOwner = &g_api;

    static unsigned char messageBuffer[64];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)messageBuffer;
    cursor->head.type = MSG_XWINDOWS_SET_STRING;
    cursor->payload.word.firstWord = (dword)-1;
    memcpy(&cursor->payload.word.secondWord, "abc", 3);
    g_api.ResetMessages();
    SD1_CHECK_INT(spin->ProcessMessage((LPBYTE)messageBuffer), 0);
    int forwardedIndex = -1;
    for (int logIndex = 0; logIndex < g_api.m_messageLogCount; ++logIndex)
    {
        if (g_api.m_messages[logIndex].m_message == MSG_XWINDOWS_SET_STRING
            && g_api.m_messages[logIndex].m_destination == 102)
            forwardedIndex = logIndex;
    }
    SD1_CHECK(forwardedIndex >= 0);
    if (forwardedIndex >= 0)
        SD1_CHECK_INT(g_api.m_messages[forwardedIndex].m_bytesLength, 0);

    memset(messageBuffer, 0, sizeof(messageBuffer));
    cursor->head.type = MSG_XWINDOWS_SET_STRING;
    cursor->payload.word.firstWord = 2;
    memcpy(&cursor->payload.word.secondWord, "hi", 2);
    g_api.ResetMessages();
    SD1_CHECK_INT(spin->ProcessMessage((LPBYTE)messageBuffer), 0);
    forwardedIndex = -1;
    for (int logIndex2 = 0; logIndex2 < g_api.m_messageLogCount; ++logIndex2)
    {
        if (g_api.m_messages[logIndex2].m_message == MSG_XWINDOWS_SET_STRING
            && g_api.m_messages[logIndex2].m_destination == 102)
            forwardedIndex = logIndex2;
    }
    SD1_CHECK(forwardedIndex >= 0);
    if (forwardedIndex >= 0)
    {
        SD1_CHECK_INT(g_api.m_messages[forwardedIndex].m_bytesLength, 2);
        SD1_CHECK_STR(g_api.m_messages[forwardedIndex].m_text, "hi");
    }
    delete spin;
}
