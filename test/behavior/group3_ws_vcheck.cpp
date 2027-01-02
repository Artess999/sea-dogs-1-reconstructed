#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "group3_mocks.h"
#include "WS_VCHECK.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"

Entity *CreateEntity(char *name);

static Group3Service g_service;
static Group3Vapi g_api;
static ENGINE_FONT_DATA g_font;

static void setupInputs()
{
    g_service.m_texture = 1000;
    g_service.m_loadTextureCount = 0;
    g_api.m_services[2] = &g_service;
    memset(&g_font, 0, sizeof(g_font));
    g_font.m_fontHeight = 14;
    g_api.m_font = &g_font;
    g_api.m_screen[0] = 1024;
    g_api.m_screen[1] = 768;
    g_api.m_defaultEntityHandle = 100;
    g_api.ResetMessages();
}

static void sendMessage(WS_VCHECK *widget, dword type, dword word0, const char *text, int copyBytes)
{
    static unsigned char buffer[512];
    memset(buffer, 0, sizeof(buffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)buffer;
    cursor->head.type = type;
    cursor->payload.word.firstWord = word0;
    if (copyBytes > 0 && text)
        memcpy(&cursor->payload.word.secondWord, text, (size_t)copyBytes);
    widget->ProcessMessage((LPBYTE)buffer);
}

SD1_TEST(group3_ws_vcheck_fields_texture_and_geometry_are_initialized)
{
    setupInputs();
    WS_VCHECK *widget = (WS_VCHECK *)CreateEntity("test");
    SD1_CHECK(widget != 0);
    SD1_CHECK_INT(widget->m_flags, 0);
    SD1_CHECK_INT(widget->m_current, 0);
    SD1_CHECK_INT(widget->m_lastWidth == 0.0f, 1);
    SD1_CHECK_INT(widget->m_area.left == 0.0f && widget->m_area.bottom == 0.0f, 1);
    SD1_CHECK_INT(widget->Init(0), 0);
    delete widget;

    setupInputs();
    widget = (WS_VCHECK *)CreateEntity("test");
    SD1_CHECK_INT(widget->Init(&g_api), 1);
    SD1_CHECK_INT(widget->m_flags, 0);
    SD1_CHECK_INT(widget->m_lastWidth == 0.0f, 1);
    SD1_CHECK_INT(widget->m_area.left == 0.0f && widget->m_area.top == 0.0f, 1);
    SD1_CHECK_INT(g_service.m_loadTextureCount, 1);
    SD1_CHECK_STR(g_service.m_lastTextureName, "sline.tf");
    SD1_CHECK_INT(widget->m_texture, 1000);

    sendMessage(widget, MSG_XWINDOWS_SET_STRING, 5, "hello", 5);
    SD1_CHECK_INT(widget->m_count, 1);
    SD1_CHECK_STR((const char *)widget->m_data[0], "hello");
    delete widget;
}

SD1_TEST(group3_ws_vcheck_width_resize_and_text_lengths)
{
    setupInputs();
    WS_VCHECK *widget = (WS_VCHECK *)CreateEntity("test");
    SD1_CHECK_INT(widget->Init(&g_api), 1);
    sendMessage(widget, MSG_XWINDOWS_SET_FLAGS, 0x100, 0, 0);
    sendMessage(widget, MSG_XWINDOWS_SET_STRING, 5, "hello", 5);
    SD1_CHECK_INT(widget->m_count, 1);
    SD1_CHECK_NEAR(widget->m_lastWidth, 35.0f, 0.0001f);
    SD1_CHECK_NEAR(widget->m_area.right, 55.0f, 0.0001f);

    sendMessage(widget, MSG_XWINDOWS_SET_STRING, (dword)-1, "abc", 3);
    SD1_CHECK_INT(widget->m_count, 2);
    SD1_CHECK_INT(widget->m_data[1][0], 0);

    g_api.ResetMessages();
    sendMessage(widget, MSG_XWINDOWS_SET_TEXT, (dword)-1, "xyz", 3);
    SD1_CHECK_INT(g_api.m_lastMessage, MSG_XWINDOWS_SET_TEXT);
    SD1_CHECK_INT(g_api.m_lastBytesLength, 1);
    SD1_CHECK_INT(g_api.m_lastText[0], 0);
    delete widget;
}

SD1_TEST(group3_ws_vcheck_notify_state_is_bounded)
{
    setupInputs();
    WS_VCHECK *widget = (WS_VCHECK *)CreateEntity("test");
    SD1_CHECK_INT(widget->Init(&g_api), 1);
    memset(widget->m_checked, 0, sizeof(widget->m_checked));
    widget->m_area.left = 123.0f;
    widget->m_area.top = 45.0f;

    static unsigned char messageBuffer[512];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)messageBuffer;
    cursor->head.type = MSG_XWINDOWS_NOTIFY_STATE;
    dword *words = &cursor->payload.word.firstWord;
    words[0] = 100;
    for (int index = 0; index < 64; ++index)
        words[2 + index] = 1;
    SD1_CHECK_INT(widget->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_NEAR(widget->m_area.left, 123.0f, 0.0001f);
    SD1_CHECK_NEAR(widget->m_area.top, 45.0f, 0.0001f);
    SD1_CHECK_INT(widget->m_checked[0], 1);
    SD1_CHECK_INT(widget->m_checked[63], 1);
    delete widget;
}
