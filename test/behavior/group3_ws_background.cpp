#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "group3_mocks.h"
#include "WS_BACKGROUND.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"

static Group3Service g_service;
static Group3Vapi g_api;
static ENGINE_FONT_DATA g_font;

Entity *CreateEntity(char *name);

static Entity *createBackground()
{
    return CreateEntity("test");
}

SD1_TEST(group3_ws_background_fields_initialized_before_messages)
{
    g_service.m_texture = 1000;
    g_api.m_services[2] = &g_service;
    memset(&g_font, 0, sizeof(g_font));
    g_font.m_fontHeight = 14;
    g_api.m_font = &g_font;
    g_api.m_screen[0] = 1024;
    g_api.m_screen[1] = 768;

    WS_BACKGROUND *background = (WS_BACKGROUND *)createBackground();
    SD1_CHECK(background != 0);
    SD1_CHECK_INT(background->m_flags, 0);
    SD1_CHECK_INT(background->m_current, -1);
    SD1_CHECK_INT(background->m_enabled, 1);
    SD1_CHECK_INT(background->m_textOn, 0);
    SD1_CHECK_INT(background->m_texture0, INVALID_TEXTURE);
    SD1_CHECK_INT(background->Init(&g_api), 1);
    SD1_CHECK_INT(background->m_flags, 0);
    SD1_CHECK_INT(background->Realize(0, 0), 0);
    delete background;
}

SD1_TEST(group3_ws_background_set_text_rejects_negative_length)
{
    g_service.m_texture = 1000;
    g_api.m_services[2] = &g_service;
    memset(&g_font, 0, sizeof(g_font));
    g_font.m_fontHeight = 14;
    g_api.m_font = &g_font;
    WS_BACKGROUND *background = (WS_BACKGROUND *)createBackground();
    SD1_CHECK_INT(background->Init(&g_api), 1);

    unsigned char messageBuffer[128];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)messageBuffer;
    cursor->head.type = MSG_XWINDOWS_SET_TEXT;
    cursor->payload.word.firstWord = (dword)-1;
    memcpy(&cursor->payload.word.secondWord, "abc", 3);
    SD1_CHECK_INT(background->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(background->m_textOn, 1);
    SD1_CHECK_INT(background->m_text[0], 0);

    memset(messageBuffer, 0, sizeof(messageBuffer));
    cursor->head.type = MSG_XWINDOWS_SET_TEXT;
    cursor->payload.word.firstWord = 3;
    memcpy(&cursor->payload.word.secondWord, "abc", 3);
    SD1_CHECK_INT(background->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_STR(background->m_text, "abc");
    delete background;
}
