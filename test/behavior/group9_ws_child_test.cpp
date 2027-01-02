#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "group3_mocks.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#if defined(GROUP9_WS_VCHECK)
#include "WS_VCHECK.h"
#define GROUP9_WS_TYPE WS_VCHECK
#elif defined(GROUP9_WS_VMENU)
#include "WS_VMENU.h"
#define GROUP9_WS_TYPE WS_VMENU
#else
#include "WS_VRADIO.h"
#define GROUP9_WS_TYPE WS_VRADIO
#endif

Entity *CreateEntity(char *name);

static Group3Service g_service;
static Group3Vapi g_api;
static ENGINE_FONT_DATA g_font;

static void SetupInputs()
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

SD1_TEST(group9_ws_child_destructor_deletes_background)
{
    SetupInputs();
    GROUP9_WS_TYPE *widget = (GROUP9_WS_TYPE *)CreateEntity("test");
    SD1_CHECK_INT(widget->Init(&g_api), 1);
    SD1_CHECK_INT((int)widget->m_bg, 100);
    g_api.ResetMessages();
    delete widget;
    SD1_CHECK_INT(g_api.m_commandCount, 1);
    SD1_CHECK_INT(g_api.m_lastMessage, MSG_ENGINE_DELETE_ENTITY);
    SD1_CHECK_INT(g_api.m_lastSource, 100);

    GROUP9_WS_TYPE *uninitialized = (GROUP9_WS_TYPE *)CreateEntity("test");
    g_api.ResetMessages();
    delete uninitialized;
    SD1_CHECK_INT(g_api.m_commandCount, 0);
}
