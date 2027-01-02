#include "test_framework.h"
#include <windows.h>
#include <stdarg.h>
#include <string.h>
#include "fake_api.h"
#include "DIALOG_EDITOR.h"
#include "message_cursor.h"

class Group6DialogEditorVapi : public FakeVapi
{
public:
    Group6DialogEditorVapi()
    {
        m_createCount = 0;
        m_messageCount = 0;
    }
    virtual long GetLayerId() { return 0; }
    virtual long CreateEntityDefault(const char *, long, long)
    {
        ++m_createCount;
        return 1;
    }
    virtual dword GetEntity(dword) { return 0; }
    virtual long __cdecl Send_Message(long, long, long, char *, ...)
    {
        ++m_messageCount;
        return 1;
    }
    int m_createCount;
    int m_messageCount;
};

SD1_TEST(dialog_editor_file_and_status_formatting_is_bounded)
{
    Group6DialogEditorVapi api;
    DIALOG_EDITOR *editor = new DIALOG_EDITOR;
    editor->m_api = &api;
    editor->m_hmenu = -1;
    editor->m_list = 5;
    editor->m_terminal = 1;
    char message[700];
    memset(message, 0, sizeof(message));
    MESSAGE_HEAD *head = (MESSAGE_HEAD *)message;
    head->type = MSG_XWINDOWS_NOTIFY_ACTION;
    head->command = 5;
    char *text = message + sizeof(MESSAGE_HEAD) + sizeof(MESSAGE) - sizeof(MESSAGE_HEAD);
    for (int i = 0; i < 600; ++i)
        text[i] = 'D';
    text[600] = 0;
    editor->ProcessMessage((LPBYTE)message);
    SD1_CHECK_INT(editor->m_file[sizeof(editor->m_file) - 1], 0);
    SD1_CHECK_INT((int)strlen(editor->m_file), (int)sizeof(editor->m_file) - 1);
    SD1_CHECK(api.m_messageCount > 0);
    delete editor;
}
