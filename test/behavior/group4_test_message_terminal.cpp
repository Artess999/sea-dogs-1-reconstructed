#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "MESSAGE_TERMINAL/MESSAGE_TERMINAL.h"

SD1_TEST(message_terminal_process_message_truncates_long_lines)
{
    MESSAGE_TERMINAL terminal;
    FakeVapi api;
    terminal.m_api = &api;
    char buffer[700];
    memset(buffer, 0, sizeof(buffer));
    MESSAGE_HEAD *head = (MESSAGE_HEAD *)buffer;
    head->type = MSG_ENGINE_SET_DATA;
    dword *lengthField = (dword *)(buffer + sizeof(MESSAGE_HEAD));
    char *text = buffer + sizeof(MESSAGE_HEAD) + sizeof(dword);
    memset(text, 'A', 300);
    *lengthField = 301;

    SD1_CHECK_INT(terminal.ProcessMessage((LPBYTE)buffer), 0);
    SD1_CHECK_INT(terminal.m_lineCount, 1);
    SD1_CHECK_INT(strlen(terminal.m_textLines[0]), MESSAGE_TERMINAL_TEXT_CAPACITY - 1);
    SD1_CHECK_INT(terminal.m_textLines[1][0], 0);
    SD1_CHECK_INT(terminal.m_textLines[2][0], 0);

    terminal.m_lineCount = 3;
    strcpy(terminal.m_textLines[0], "first");
    strcpy(terminal.m_textLines[1], "second");
    strcpy(terminal.m_textLines[2], "third");
    memset(text, 'B', 400);
    *lengthField = 401;
    SD1_CHECK_INT(terminal.ProcessMessage((LPBYTE)buffer), 0);
    SD1_CHECK_STR(terminal.m_textLines[0], "second");
    SD1_CHECK_STR(terminal.m_textLines[1], "third");
    SD1_CHECK_INT(strlen(terminal.m_textLines[2]), MESSAGE_TERMINAL_TEXT_CAPACITY - 1);
    SD1_CHECK_INT(terminal.m_lineCount, 3);

    terminal.m_lineCount = 0;
    memset(buffer, 0, sizeof(buffer));
    head->type = MSG_ENGINE_SET_DATA;
    head->id = sizeof(MESSAGE_HEAD);
    SD1_CHECK_INT(terminal.ProcessMessage((LPBYTE)buffer), 0);
    SD1_CHECK_INT(terminal.m_lineCount, 0);
}

SD1_TEST(message_terminal_failed_init_destructor_is_safe)
{
    MESSAGE_TERMINAL *terminal = new MESSAGE_TERMINAL;
    SD1_CHECK_INT(terminal->Init(0), 0);
    SD1_CHECK_INT(terminal->m_font, INVALID_FONT);
    SD1_CHECK(terminal->m_api == 0);
    delete terminal;
}

SD1_TEST(message_terminal_missing_keytable_is_safe)
{
    MESSAGE_TERMINAL terminal;
    SD1_CHECK_INT(terminal.ProcessMessage(WM_KEYDOWN, 'A', 0), 0);
    SD1_CHECK_INT(terminal.ProcessMessage(WM_KEYUP, 'A', 0), 0);
    SD1_CHECK_INT(terminal.m_keyDown, 0);
}
