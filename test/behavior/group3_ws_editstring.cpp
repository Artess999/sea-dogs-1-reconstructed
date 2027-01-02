#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "group3_mocks.h"
#include "WS_EDITSTRING.h"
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

static WS_EDITSTRING *createEditString()
{
    return (WS_EDITSTRING *)CreateEntity("test");
}

static void sendStringMessage(WS_EDITSTRING *control, dword type, const char *text, long length, int copyBytes)
{
    static unsigned char buffer[6000];
    memset(buffer, 0, sizeof(buffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)buffer;
    cursor->head.type = type;
    cursor->payload.word.firstWord = (dword)length;
    if (copyBytes > 0 && text)
        memcpy(&cursor->payload.word.secondWord, text, (size_t)copyBytes);
    control->ProcessMessage((LPBYTE)buffer);
}

SD1_TEST(group3_ws_editstring_failed_init_destructor_is_safe)
{
    setupInputs();
    WS_EDITSTRING *control = createEditString();
    SD1_CHECK(control != 0);
    SD1_CHECK_INT(control->m_bg, -1);
    SD1_CHECK(control->m_api == 0);
    SD1_CHECK_INT(control->Init(0), 0);
    delete control;

    WS_EDITSTRING *serviceFailure = createEditString();
    g_api.m_services[2] = 0;
    SD1_CHECK_INT(serviceFailure->Init(&g_api), 0);
    delete serviceFailure;
}

SD1_TEST(group3_ws_editstring_init_and_layout_fields_are_initialized)
{
    setupInputs();
    g_api.m_font = 0;
    WS_EDITSTRING *control = createEditString();
    SD1_CHECK_INT(control->Init(&g_api), 1);
    SD1_CHECK_INT(control->m_rect.left == 0.0f && control->m_rect.right == 0.0f, 1);
    SD1_CHECK_INT(control->m_clip.left == 0.0f && control->m_clip.right == 0.0f, 1);
    SD1_CHECK_INT(control->m_caretOn, 0);
    control->m_flags = 0x84;
    control->Layout();
    SD1_CHECK_INT(control->m_rect.bottom == 0.0f || control->m_rect.bottom == 0, 1);
    delete control;
}

SD1_TEST(group3_ws_editstring_scroll_copy_is_clamped)
{
    setupInputs();
    WS_EDITSTRING *control = createEditString();
    SD1_CHECK_INT(control->Init(&g_api), 1);
    memset(control->m_text, 'A', 600);
    control->m_text[600] = 0;
    control->m_cursor = 600;
    control->m_scroll = 0;
    control->m_rect.left = 0.0f;
    control->m_rect.right = 10.0f;
    control->m_scale = 0.0027f;
    control->AdjustScroll();
    SD1_CHECK_INT(control->m_scroll, 600);

    control->m_cursor = 600;
    control->m_scroll = 0;
    control->m_ready = 1;
    control->m_enabled = 1;
    control->m_editActive = 1;
    control->m_inside = 1;
    control->m_caretOn = 1;
    control->m_flags = 0;
    SD1_CHECK_INT(control->Realize(0, 0), 0);
    delete control;
}

SD1_TEST(group3_ws_editstring_set_string_and_text_lengths_are_clamped)
{
    setupInputs();
    WS_EDITSTRING *control = createEditString();
    SD1_CHECK_INT(control->Init(&g_api), 1);

    static char longText[5000];
    memset(longText, 'A', sizeof(longText));
    sendStringMessage(control, MSG_XWINDOWS_SET_STRING, longText, 5000, 5000);
    SD1_CHECK_INT(strlen(control->m_text), WS_EDITSTRING_TEXT_CAPACITY - 1);
    SD1_CHECK_INT(control->m_text[WS_EDITSTRING_TEXT_CAPACITY - 1], 0);

    sendStringMessage(control, MSG_XWINDOWS_SET_STRING, "abc", -1, 3);
    SD1_CHECK_INT(control->m_text[0], 0);

    g_api.ResetMessages();
    sendStringMessage(control, MSG_XWINDOWS_SET_TEXT, "xyz", -1, 3);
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
    delete control;
}

SD1_TEST(group3_ws_editstring_limit_and_insert_do_not_exceed_text_capacity)
{
    setupInputs();
    WS_EDITSTRING *control = createEditString();
    SD1_CHECK_INT(control->Init(&g_api), 1);

    unsigned char messageBuffer[sizeof(MESSAGE_CURSOR)];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)messageBuffer;
    cursor->head.type = MSG_ENGINE_SET_PARAMETER;
    cursor->payload.word.firstWord = 0x1001;
    SD1_CHECK_INT(control->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(control->m_limit, WS_EDITSTRING_TEXT_CAPACITY);

    static char text[WS_EDITSTRING_TEXT_CAPACITY];
    memset(text, 'A', WS_EDITSTRING_TEXT_CAPACITY - 1);
    text[WS_EDITSTRING_TEXT_CAPACITY - 1] = 0;
    sendStringMessage(control, MSG_XWINDOWS_SET_STRING, text, WS_EDITSTRING_TEXT_CAPACITY - 1,
                      WS_EDITSTRING_TEXT_CAPACITY - 1);
    control->m_cursor = WS_EDITSTRING_TEXT_CAPACITY - 1;
    control->m_scroll = 77;
    control->InsertChar('B');
    SD1_CHECK_INT(control->m_text[WS_EDITSTRING_TEXT_CAPACITY - 2], 'A');
    SD1_CHECK_INT(control->m_text[WS_EDITSTRING_TEXT_CAPACITY - 1], 0);
    SD1_CHECK_INT(control->m_scroll, 77);
    delete control;
}
