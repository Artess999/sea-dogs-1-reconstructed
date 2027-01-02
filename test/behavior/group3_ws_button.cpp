#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "group3_mocks.h"
#include "WS_BUTTON.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"

Entity *CreateEntity(char *name);

static Group3Service g_service;
static Group3Vapi g_api;
static ENGINE_FONT_DATA g_font;

static void setupInputs()
{
    g_service.m_texture = 1000;
    g_api.m_services[2] = &g_service;
    memset(&g_font, 0, sizeof(g_font));
    g_font.m_fontHeight = 14;
    g_api.m_font = &g_font;
    g_api.m_screen[0] = 1024;
    g_api.m_screen[1] = 768;
    g_api.m_defaultEntityHandle = 100;
    g_api.ResetMessages();
}

static void sendStringMessage(WS_BUTTON *button, dword type, const char *text, long length, int copyBytes)
{
    static unsigned char buffer[6000];
    memset(buffer, 0, sizeof(buffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)buffer;
    cursor->head.type = type;
    cursor->payload.word.firstWord = (dword)length;
    if (copyBytes > 0 && text)
        memcpy(&cursor->payload.word.secondWord, text, (size_t)copyBytes);
    button->ProcessMessage((LPBYTE)buffer);
}

SD1_TEST(group3_ws_button_failed_init_destructor_is_safe)
{
    setupInputs();
    WS_BUTTON *button = (WS_BUTTON *)CreateEntity("test");
    SD1_CHECK(button != 0);
    SD1_CHECK_INT((long)button->m_bg, -1);
    SD1_CHECK_INT(button->m_ready, 0);
    SD1_CHECK_INT(button->m_repeatStep, 0);
    SD1_CHECK_INT(button->Init(0), 0);
    delete button;

    WS_BUTTON *serviceFailure = (WS_BUTTON *)CreateEntity("test");
    g_api.m_services[2] = 0;
    SD1_CHECK_INT(serviceFailure->Init(&g_api), 0);
    delete serviceFailure;
}

SD1_TEST(group3_ws_button_execute_before_set_rect_is_safe)
{
    setupInputs();
    WS_BUTTON *button = (WS_BUTTON *)CreateEntity("test");
    SD1_CHECK_INT(button->Init(&g_api), 1);
    SD1_CHECK_INT(button->m_rect.left == 0.0f && button->m_rect.right == 0.0f, 1);
    SD1_CHECK_INT(button->Execute(16), 0);
    SD1_CHECK_INT(button->ProcessMessage(WM_LBUTTONDOWN, 0, 0), 0);
    SD1_CHECK_INT(button->m_state, 0);
    delete button;
}

SD1_TEST(group3_ws_button_string_lengths_are_clamped)
{
    setupInputs();
    WS_BUTTON *button = (WS_BUTTON *)CreateEntity("test");
    SD1_CHECK_INT(button->Init(&g_api), 1);

    sendStringMessage(button, MSG_XWINDOWS_SET_STRING, "hello", 5, 5);
    SD1_CHECK_STR(button->m_data, "hello");

    sendStringMessage(button, MSG_XWINDOWS_SET_STRING, "abc", -1, 3);
    SD1_CHECK_INT(button->m_data[0], 0);

    static char longText[5000];
    memset(longText, 'A', sizeof(longText));
    sendStringMessage(button, MSG_XWINDOWS_SET_STRING, longText, 5000, 5000);
    SD1_CHECK_INT(strlen(button->m_data), WS_BUTTON_TEXT_CAPACITY - 1);
    SD1_CHECK_INT(button->m_data[WS_BUTTON_TEXT_CAPACITY - 1], 0);

    g_api.ResetMessages();
    sendStringMessage(button, MSG_XWINDOWS_SET_TEXT, "xyz", -1, 3);
    int textMessageIndex = -1;
    for (int logIndex = 0; logIndex < g_api.m_messageLogCount; ++logIndex)
    {
        if (g_api.m_messages[logIndex].m_message == MSG_XWINDOWS_SET_TEXT)
            textMessageIndex = logIndex;
    }
    SD1_CHECK(textMessageIndex >= 0);
    if (textMessageIndex >= 0)
    {
        SD1_CHECK_INT(g_api.m_messages[textMessageIndex].m_bytesLength, 1);
        SD1_CHECK_INT(g_api.m_messages[textMessageIndex].m_text[0], 0);
    }
    delete button;
}
