#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "group3_mocks.h"
#include "WS_LIST.h"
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

static WS_LIST *createList()
{
    return (WS_LIST *)CreateEntity("test");
}

static void setRowRect(WS_LIST *list, int index, float left, float top, float right, float bottom)
{
    list->m_rowRects[index].left = left;
    list->m_rowRects[index].top = top;
    list->m_rowRects[index].right = right;
    list->m_rowRects[index].bottom = bottom;
}

SD1_TEST(group3_ws_list_fields_initialized_before_messages)
{
    setupInputs();
    WS_LIST *list = createList();
    SD1_CHECK(list != 0);
    SD1_CHECK_INT(list->m_flags, 0);
    SD1_CHECK_INT(list->m_hover, -1);
    SD1_CHECK_INT(list->m_visibleRows, 0);
    SD1_CHECK_INT(list->m_selected, -1);
    SD1_CHECK_INT(list->m_rect.left == 0.0f && list->m_rect.right == 0.0f, 1);
    SD1_CHECK_INT(list->m_upRect.left == 0.0f && list->m_downRect.right == 0.0f, 1);
    SD1_CHECK_INT(list->Init(&g_api), 1);
    SD1_CHECK_INT(list->m_flags, 0);
    SD1_CHECK_INT(list->m_hover, -1);
    SD1_CHECK_INT(list->m_visibleRows, 0);
    SD1_CHECK_INT(list->Realize(0, 0), 0);
    SD1_CHECK_INT(list->ProcessMessage(WM_LBUTTONDOWN, 0, 0), 0);
    SD1_CHECK_INT(list->ProcessMessage(WM_MOUSEMOVE, 0, 0), 0);
    delete list;
}

SD1_TEST(group3_ws_list_mouse_scan_is_bounded_by_visible_rows)
{
    setupInputs();
    WS_LIST *list = createList();
    SD1_CHECK_INT(list->Init(&g_api), 1);
    list->m_enabled = 1;
    list->m_count = 5;
    list->m_visibleRows = 2;
    list->m_first = 0;
    list->m_selected = -1;
    list->m_owner = 0;
    for (int index = 0; index < 5; ++index)
        setRowRect(list, index, 200.0f, 200.0f, 210.0f, 210.0f);
    setRowRect(list, 2, 0.0f, 0.0f, 100.0f, 100.0f);
    dword clickPoint = (10u << 16) | 10u;
    SD1_CHECK_INT(list->ProcessMessage(WM_LBUTTONUP, 0, clickPoint), 0);
    SD1_CHECK_INT(list->m_hover, -1);
    SD1_CHECK_INT(list->m_selected, -1);

    SD1_CHECK_INT(list->ProcessMessage(WM_MOUSEMOVE, 0, clickPoint), 0);
    SD1_CHECK_INT(list->m_hover, -1);

    setRowRect(list, 1, 0.0f, 0.0f, 100.0f, 100.0f);
    SD1_CHECK_INT(list->ProcessMessage(WM_MOUSEMOVE, 0, clickPoint), 0);
    SD1_CHECK_INT(list->m_hover, 1);
    delete list;
}

SD1_TEST(group3_ws_list_set_string_uses_relative_hover)
{
    setupInputs();
    WS_LIST *list = createList();
    SD1_CHECK_INT(list->Init(&g_api), 1);
    list->m_count = 0;
    list->m_first = 3;
    list->m_visibleRows = 2;
    list->m_hover = 3;
    memset(list->m_faceNormal, 0, sizeof(list->m_faceNormal));
    setRowRect(list, 0, 11.0f, 22.0f, 44.0f, 33.0f);
    setRowRect(list, 1, 55.0f, 66.0f, 77.0f, 88.0f);

    unsigned char messageBuffer[64];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)messageBuffer;
    cursor->head.type = MSG_XWINDOWS_SET_STRING;
    cursor->payload.word.firstWord = 1;
    char *text = reinterpret_cast<char *>(&cursor->payload.word.secondWord);
    text[0] = 'x';
    SD1_CHECK_INT(list->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(list->m_count, 1);
    SD1_CHECK_NEAR(list->m_faceNormal[0].x, 11.0f, 0.0001f);
    SD1_CHECK_NEAR(list->m_faceNormal[0].y, 20.0f, 0.0001f);
    delete list;
}

SD1_TEST(group3_ws_list_notify_action_is_bounded_and_text_is_clamped)
{
    setupInputs();
    WS_LIST *list = createList();
    SD1_CHECK_INT(list->Init(&g_api), 1);
    list->m_owner = &g_api;
    list->m_hover = 0;
    list->m_count = 1;
    strcpy(list->m_items[0], "row");
    g_api.ResetMessages();

    unsigned char messageBuffer[128];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)messageBuffer;
    cursor->head.type = MSG_XWINDOWS_NOTIFY_ACTION;
    cursor->payload.word.firstWord = 100;
    SD1_CHECK_INT(list->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(g_api.m_messageCount, 0);

    memset(messageBuffer, 0, sizeof(messageBuffer));
    cursor->head.type = MSG_XWINDOWS_NOTIFY_ACTION;
    cursor->payload.word.firstWord = 0;
    SD1_CHECK_INT(list->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(g_api.m_messageCount, 1);
    SD1_CHECK_INT(g_api.m_lastMessage, MSG_XWINDOWS_NOTIFY_ACTION);
    SD1_CHECK_STR(g_api.m_lastText, "row");

    memset(messageBuffer, 0, sizeof(messageBuffer));
    cursor->head.type = MSG_XWINDOWS_SET_STRING;
    cursor->payload.word.firstWord = (dword)-1;
    SD1_CHECK_INT(list->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(list->m_items[1][0], 0);

    g_api.ResetMessages();
    memset(messageBuffer, 0, sizeof(messageBuffer));
    cursor->head.type = MSG_XWINDOWS_SET_TEXT;
    cursor->payload.word.firstWord = (dword)-1;
    memcpy(&cursor->payload.word.secondWord, "abc", 3);
    SD1_CHECK_INT(list->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(g_api.m_lastMessage, MSG_XWINDOWS_SET_TEXT);
    SD1_CHECK_INT(g_api.m_lastBytesLength, 1);
    SD1_CHECK_INT(g_api.m_lastText[0], 0);
    delete list;
}
