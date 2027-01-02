#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "group3_mocks.h"
#include "WS_VMENU.h"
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

static void sendMessage(WS_VMENU *menu, dword type, dword word0, const char *text, int copyBytes)
{
    static unsigned char buffer[512];
    memset(buffer, 0, sizeof(buffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)buffer;
    cursor->head.type = type;
    cursor->payload.word.firstWord = word0;
    if (copyBytes > 0 && text)
        memcpy(&cursor->payload.word.secondWord, text, (size_t)copyBytes);
    menu->ProcessMessage((LPBYTE)buffer);
}

SD1_TEST(group3_ws_vmenu_fields_initialized_and_geometry_safe)
{
    setupInputs();
    WS_VMENU *menu = (WS_VMENU *)CreateEntity("test");
    SD1_CHECK(menu != 0);
    SD1_CHECK_INT(menu->m_current, -1);
    SD1_CHECK_INT(menu->m_flags, 0);
    SD1_CHECK_INT(menu->m_lastWidth == 0.0f, 1);
    SD1_CHECK_INT(menu->m_area.left == 0.0f && menu->m_area.right == 0.0f, 1);
    SD1_CHECK_INT(menu->Init(0), 0);
    SD1_CHECK_INT(menu->m_current, -1);
    SD1_CHECK_INT(menu->m_flags, 0);
    SD1_CHECK_INT(menu->m_area.bottom == 0.0f, 1);
    delete menu;

    setupInputs();
    menu = (WS_VMENU *)CreateEntity("test");
    SD1_CHECK_INT(menu->Init(&g_api), 1);
    SD1_CHECK_INT(menu->m_current, -1);
    SD1_CHECK_INT(menu->m_flags, 0);
    SD1_CHECK_INT(menu->m_lastWidth == 0.0f, 1);
    SD1_CHECK_INT(menu->m_area.left == 0.0f && menu->m_area.top == 0.0f, 1);
    sendMessage(menu, MSG_XWINDOWS_SET_STRING, 5, "hello", 5);
    SD1_CHECK_INT(menu->m_count, 1);
    SD1_CHECK_STR((const char *)menu->m_data[0], "hello");
    delete menu;
}

SD1_TEST(group3_ws_vmenu_width_resize_and_text_lengths)
{
    setupInputs();
    WS_VMENU *menu = (WS_VMENU *)CreateEntity("test");
    SD1_CHECK_INT(menu->Init(&g_api), 1);
    sendMessage(menu, MSG_XWINDOWS_SET_FLAGS, 0x100, 0, 0);
    sendMessage(menu, MSG_XWINDOWS_SET_STRING, 5, "hello", 5);
    SD1_CHECK_INT(menu->m_count, 1);
    SD1_CHECK_NEAR(menu->m_lastWidth, 35.0f, 0.0001f);
    SD1_CHECK_NEAR(menu->m_area.right, 55.0f, 0.0001f);

    sendMessage(menu, MSG_XWINDOWS_SET_STRING, (dword)-1, "abc", 3);
    SD1_CHECK_INT(menu->m_count, 2);
    SD1_CHECK_INT(menu->m_data[1][0], 0);

    char longText[100];
    memset(longText, 'B', sizeof(longText));
    sendMessage(menu, MSG_XWINDOWS_SET_STRING, 100, longText, 100);
    SD1_CHECK_INT(menu->m_count, 3);
    SD1_CHECK_INT(strlen((const char *)menu->m_data[2]), WS_SELECTION_TEXT_CAPACITY - 1);
    SD1_CHECK_INT(menu->m_data[2][WS_SELECTION_TEXT_CAPACITY - 1], 0);

    g_api.ResetMessages();
    sendMessage(menu, MSG_XWINDOWS_SET_TEXT, (dword)-1, "xyz", 3);
    SD1_CHECK_INT(g_api.m_lastMessage, MSG_XWINDOWS_SET_TEXT);
    SD1_CHECK_INT(g_api.m_lastBytesLength, 1);
    SD1_CHECK_INT(g_api.m_lastText[0], 0);

    char longMessage[300];
    memset(longMessage, 'C', sizeof(longMessage));
    sendMessage(menu, MSG_XWINDOWS_SET_TEXT, 300, longMessage, 300);
    SD1_CHECK_INT(g_api.m_lastBytesLength, UI_WIDGET_TEXT_CAPACITY);
    SD1_CHECK_INT(strlen(g_api.m_lastText), UI_WIDGET_TEXT_CAPACITY - 1);
    delete menu;
}
