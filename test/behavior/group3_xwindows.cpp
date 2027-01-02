#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "group3_mocks.h"
#include "XWINDOWS.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"

Entity *CreateEntity(char *name);
extern char g_windowName[260];

static int g_allocFailOnCall = -1;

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
    return malloc(size ? size : 1);
}

void *operator new[](size_t size)
{
    return operator new(size);
}

void operator delete(void *pointer)
{
    free(pointer);
}

void operator delete[](void *pointer)
{
    free(pointer);
}

class DummyWidget : public XW_WIDGET
{
public:
    virtual ~DummyWidget()
    {
    }
};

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
    g_api.ResetMessages();
}

SD1_TEST(group3_xwindows_move_item_updates_map)
{
    setupInputs();
    XWINDOWS *manager = (XWINDOWS *)CreateEntity("test");
    SD1_CHECK(manager != 0);
    SD1_CHECK_INT(manager->Init(&g_api), 1);
    DummyWidget *first = new DummyWidget;
    DummyWidget *second = new DummyWidget;
    DummyWidget *third = new DummyWidget;
    first->m_id = 0;
    second->m_id = 1;
    third->m_id = 2;
    manager->m_items[0] = first;
    manager->m_items[1] = second;
    manager->m_items[2] = third;
    manager->m_count = 3;
    manager->m_map[0] = 0;
    manager->m_map[1] = 1;
    manager->m_map[2] = 2;

    SD1_CHECK_INT(manager->MoveItem(0), 1);
    SD1_CHECK(manager->m_items[0] == second);
    SD1_CHECK(manager->m_items[1] == third);
    SD1_CHECK(manager->m_items[2] == first);
    SD1_CHECK_INT(manager->m_map[0], 2);
    SD1_CHECK_INT(manager->m_map[1], 0);
    SD1_CHECK_INT(manager->m_map[2], 1);
    manager->m_count = 0;
    delete first;
    delete second;
    delete third;
    delete manager;
}

SD1_TEST(group3_xwindows_window_name_is_bounded)
{
    setupInputs();
    static unsigned char messageBuffer[512];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)messageBuffer;
    cursor->head.type = MSG_XWINDOWS_CREATE_WIDGET;
    cursor->payload.word.firstWord = 0;
    memset(&cursor->payload.word.secondWord, 'A', 400);
    XWINDOWS *manager = (XWINDOWS *)CreateEntity("test");
    SD1_CHECK_INT(manager->Init(&g_api), 1);
    SD1_CHECK_INT(manager->ProcessMessage((LPBYTE)messageBuffer), -1);
    SD1_CHECK_INT(strlen(g_windowName), 259);
    SD1_CHECK_INT(g_windowName[259], 0);
    delete manager;
}

SD1_TEST(group3_xwindows_local_widget_fields_and_init_checks)
{
    setupInputs();
    WS_BACKGROUND *background = new WS_BACKGROUND;
    SD1_CHECK_INT(background->m_flags, 0);
    SD1_CHECK_INT(background->m_level, -1);
    SD1_CHECK_INT(background->m_texture0, INVALID_TEXTURE);
    SD1_CHECK_INT(background->m_current, -1);
    SD1_CHECK_INT(background->m_enabled, 1);
    delete background;

    WS_LIST *list = new WS_LIST;
    SD1_CHECK_INT(list->m_flags, 0);
    SD1_CHECK_INT(list->m_hover, -1);
    SD1_CHECK_INT(list->m_visibleRows, 0);
    SD1_CHECK_INT(list->m_selected, -1);
    SD1_CHECK_INT(list->m_rect.left == 0.0f && list->m_rect.right == 0.0f, 1);
    SD1_CHECK_INT(list->m_bgChild == 0, 1);
    delete list;

    XWINDOWS *manager = (XWINDOWS *)CreateEntity("test");
    SD1_CHECK_INT(manager->Init(&g_api), 1);
    g_api.m_font = 0;
    SD1_CHECK(manager->CreateWidget("ws_background") == 0);
    g_api.m_font = &g_font;
    XW_WIDGET *created = manager->CreateWidget("ws_background");
    SD1_CHECK(created != 0);
    delete created;
    WS_LIST *listInitFailure = new WS_LIST;
    g_allocFailOnCall = 0;
    SD1_CHECK_INT(listInitFailure->Init(&g_api), 0);
    SD1_CHECK_INT(listInitFailure->m_bgChild == 0, 1);
    delete listInitFailure;
    delete manager;
}

SD1_TEST(group3_xwindows_local_list_notify_and_text_bounds)
{
    setupInputs();
    WS_LIST *list = new WS_LIST;
    list->m_api = &g_api;
    list->m_owner = &g_api;
    list->m_id = 7;
    list->m_notifyId = 5;
    list->m_count = 1;
    list->m_hover = 0;
    list->m_enabled = 1;
    strcpy(list->m_items[0], "row");

    unsigned char messageBuffer[128];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)messageBuffer;
    cursor->head.type = MSG_XWINDOWS_NOTIFY_ACTION;
    cursor->payload.word.firstWord = 100;
    g_api.ResetMessages();
    SD1_CHECK_INT(list->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(g_api.m_messageCount, 0);

    memset(messageBuffer, 0, sizeof(messageBuffer));
    cursor->head.type = MSG_XWINDOWS_NOTIFY_ACTION;
    cursor->payload.word.firstWord = 0;
    g_api.ResetMessages();
    SD1_CHECK_INT(list->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(g_api.m_messageCount, 1);
    SD1_CHECK_INT(g_api.m_lastMessage, MSG_XWINDOWS_NOTIFY_ACTION);
    SD1_CHECK_INT(g_api.m_lastDestination, 5);
    SD1_CHECK_INT(g_api.m_lastSource, 7);
    SD1_CHECK_STR(g_api.m_lastText, "row");

    memset(messageBuffer, 0, sizeof(messageBuffer));
    cursor->head.type = MSG_XWINDOWS_SET_STRING;
    cursor->payload.word.firstWord = (dword)-1;
    SD1_CHECK_INT(list->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(list->m_items[1][0], 0);
    delete list;

    WS_BACKGROUND *background = new WS_BACKGROUND;
    background->m_api = &g_api;
    memset(messageBuffer, 0, sizeof(messageBuffer));
    cursor->head.type = MSG_XWINDOWS_SET_TEXT;
    cursor->payload.word.firstWord = (dword)-1;
    memcpy(&cursor->payload.word.secondWord, "abc", 3);
    SD1_CHECK_INT(background->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(background->m_textOn, 1);
    SD1_CHECK_INT(background->m_text[0], 0);
    delete background;
}
