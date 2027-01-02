#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "group3_mocks.h"
#include "WS_HMENU.h"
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

static WS_HMENU *createMenu()
{
    return (WS_HMENU *)CreateEntity("test");
}

static void sendStringMessage(WS_HMENU *menu, dword type, const char *text, long length, int copyBytes)
{
    static unsigned char buffer[512];
    memset(buffer, 0, sizeof(buffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)buffer;
    cursor->head.type = type;
    cursor->payload.word.firstWord = (dword)length;
    if (copyBytes > 0 && text)
        memcpy(&cursor->payload.word.secondWord, text, (size_t)copyBytes);
    menu->ProcessMessage((LPBYTE)buffer);
}

SD1_TEST(group3_ws_hmenu_failed_init_destructor_and_geometry_are_safe)
{
    setupInputs();
    WS_HMENU *menu = createMenu();
    SD1_CHECK(menu != 0);
    SD1_CHECK_INT(menu->m_bg, -1);
    SD1_CHECK_INT(menu->m_current, -1);
    SD1_CHECK_INT(menu->m_rect.left == 0.0f && menu->m_rect.right == 0.0f, 1);
    SD1_CHECK_INT(menu->Init(0), 0);
    delete menu;

    WS_HMENU *serviceFailure = createMenu();
    g_api.m_services[2] = 0;
    SD1_CHECK_INT(serviceFailure->Init(&g_api), 0);
    delete serviceFailure;

    setupInputs();
    WS_HMENU *layoutBeforeRect = createMenu();
    SD1_CHECK_INT(layoutBeforeRect->Init(&g_api), 1);
    sendStringMessage(layoutBeforeRect, MSG_XWINDOWS_SET_STRING, "hello", 5, 5);
    sendStringMessage(layoutBeforeRect, MSG_XWINDOWS_SET_FLAGS, 0, 0, 0);
    SD1_CHECK_INT(layoutBeforeRect->m_count, 1);
    SD1_CHECK_STR(layoutBeforeRect->m_rows[0].text, "hello");
    delete layoutBeforeRect;
}

SD1_TEST(group3_ws_hmenu_accepts_full_row_capacity_and_clamps_text)
{
    setupInputs();
    WS_HMENU *menu = createMenu();
    SD1_CHECK_INT(menu->Init(&g_api), 1);
    char label[32];
    for (int index = 0; index < 33; ++index)
    {
        sprintf(label, "row%d", index);
        sendStringMessage(menu, MSG_XWINDOWS_SET_STRING, label, (long)strlen(label), (int)strlen(label));
    }
    SD1_CHECK_INT(menu->m_count, WS_HMENU_ROW_COUNT);
    SD1_CHECK_STR(menu->m_rows[WS_HMENU_ROW_COUNT - 1].text, "row31");

    WS_HMENU *clamped = createMenu();
    SD1_CHECK_INT(clamped->Init(&g_api), 1);
    sendStringMessage(clamped, MSG_XWINDOWS_SET_STRING, "abc", -1, 3);
    SD1_CHECK_INT(clamped->m_rows[0].text[0], 0);
    static char longText[320];
    memset(longText, 'A', sizeof(longText));
    sendStringMessage(clamped, MSG_XWINDOWS_SET_STRING, longText, 300, 300);
    SD1_CHECK_INT(strlen(clamped->m_rows[1].text), WS_HMENU_ROW_TEXT_CAPACITY - 1);
    SD1_CHECK_INT(clamped->m_rows[1].text[WS_HMENU_ROW_TEXT_CAPACITY - 1], 0);

    g_api.ResetMessages();
    sendStringMessage(clamped, MSG_XWINDOWS_SET_TEXT, "xyz", -1, 3);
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
    delete menu;
    delete clamped;
}
