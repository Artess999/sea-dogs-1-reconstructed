#include "DIALOG_EDITOR.h"
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

static ENGINE_FONT_DATA *g_widget = 0;
static char *g_exit = " Exit ";
static char g_status[DIALOG_EDITOR_TEXT_CAPACITY];

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new DIALOG_EDITOR;
}

BOOL DIALOG_EDITOR::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_flags = 1;
    m_api->SetFrameFlags(2);

    m_eventApi = (void *)m_api->GetCoreInterface(-1);

    if (!m_eventApi)
        return 0;

    strcpy(m_captainName, "Capitan Jack");
    strcpy(m_overlordName, "Overlord");
    m_overlordName[0] = 0;

    m_hmenu = -1;
    m_list = -1;
    unk_94 = -1;
    unk_98 = -1;
    unk_9C = -1;
    unk_A8 = -1;
    m_terminal = -1;
    unk_A4 = -1;
    unk_5DC = 0;
    unk_5E0 = 0;
    unk_5E4 = 0;
    m_rebuild = 0;

    g_widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);

    if (!g_widget)
        return 0;

    m_fontHeight = g_widget->m_fontHeight;

    long screenSize[2];
    m_api->GetScreenSize(screenSize);

    float lineH = ((float)m_fontHeight * 2.0f) / screenSize[1];

    strcpy(m_file, "none");
    BuildMenu();

    m_rect[0].left = 0.0f;
    m_rect[0].right = 1.0f;
    m_rect[0].bottom = 0.76f;
    m_rect[0].top = lineH;

    m_rect[4].left = 0.0f;
    m_rect[4].right = 1.0f;
    m_rect[4].bottom = 1.0f;
    m_rect[4].top = 0.76f;

    unk_638 = 0;

    m_list = BuildList(m_list, m_rect[0], "DIALOGS", "*.d");

    float mid = (0.76 - lineH) * 0.5 + lineH;

    unk_5D4 = -1;

    m_rect[1].left = 0.25f;
    m_rect[1].right = 0.625f;
    m_rect[1].bottom = 0.76f;
    m_rect[1].top = lineH;

    m_rect[2].left = 0.625f;
    m_rect[2].right = 1.0f;
    m_rect[2].bottom = mid;
    m_rect[2].top = lineH;

    m_rect[3].left = 0.625f;
    m_rect[3].right = 1.0f;
    m_rect[3].bottom = 0.76f;
    m_rect[3].top = mid;

    return 1;
}

long DIALOG_EDITOR::Execute(dword delta)
{

    if (m_rebuild)
    {
        m_list = BuildList(m_list, m_rect[0], "DIALOGS", "*.d");
        m_rebuild = 0;
    }

    return 0;
}

long DIALOG_EDITOR::ProcessMessage(dword msg, dword wparam, dword lparam)
{

    if (msg == WM_KEYDOWN && wparam == VK_ESCAPE)
        (VAPI_SEND_MESSAGE_OF(m_eventApi))(m_eventApi, MSG_TOOLS_RETURN_TO_MENU, 3, m_id, 0);

    return 0;
}

long DIALOG_EDITOR::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    switch (head.type)
    {
        case MSG_XWINDOWS_NOTIFY_ACTION:
        {
            long list = m_list;
            dword reserved = ((MESSAGE_CURSOR *)pData)->payload.word.firstWord;

            if (head.command == (dword)list)
            {
                char path[MAX_PATH];

                _snprintf(m_file, sizeof(m_file), "%s.d", ((MESSAGE_STRING_PACKET *)pData)->text);
                m_file[sizeof(m_file) - 1] = 0;

                if (!m_api->GetEntity(m_terminal))
                    m_terminal = m_api->CreateEntityDefault("dialog_terminal", 0x80, 0);

                _snprintf(path, sizeof(path), "resource\\ini\\dialogs\\%s", m_file);
                path[sizeof(path) - 1] = 0;

                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_DIALOG_TERMINAL_LOAD_FILE, m_terminal, m_id, "s",
                                              strlen(path) + 1, path);

                BuildMenu();
                return 0;
            }

            if (head.command == (dword)m_hmenu)
            {
                switch (reserved)
                {
                    case 1:
                        (VAPI_SEND_MESSAGE_OF(m_eventApi))(m_eventApi, MSG_TOOLS_RETURN_TO_MENU, 3, m_id, 0);
                        break;
                }
            }
            return 0;
        }

        case MSG_XWINDOWS_LIST_CONTEXT:
            m_rebuild = 1;
            return 0;
    }

    return 0;
}

long DIALOG_EDITOR::Realize(dword, long)
{
    return 0;
}

int DIALOG_EDITOR::BuildMenu()
{
    if (m_hmenu > 0)
        m_api->DeleteEntity(m_hmenu);

    RECT_F rect;
    rect.left = 0.0f;
    rect.right = 1.0f;
    rect.top = 0.0f;
    rect.bottom = 0.025f;

    m_hmenu = m_api->CreateEntityDefault("ws_hmenu", 0x41, 0);

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_hmenu, -1, "l", 0x83);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_hmenu, -1, "s", sizeof(RECT_F), &rect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_hmenu, -1, "ll", m_id, m_api);

    _snprintf(g_status, sizeof(g_status), " [ %s ] ", m_file);
    g_status[sizeof(g_status) - 1] = 0;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_hmenu, -1, "s", strlen(g_status) + 1, g_status);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_hmenu, -1, "s", strlen(g_exit) + 1, g_exit);

    return 1;
}

long DIALOG_EDITOR::BuildList(long old, RECT_F rect, char *group, char *filter)
{
    char fileName[256];
    WIN32_FIND_DATAA findData;
    char path[MAX_PATH];

    if (old > 0)
        m_api->DeleteEntity(old);

    RECT_F local = rect;

    long list = m_api->CreateEntityDefault("ws_list", 0x80, 0);

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, list, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, list, m_id, "s", sizeof(RECT_F), &local);

    wsprintfA(path, "%s\\%s", group, filter);

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, list, m_id, "s", strlen(path) + 1, path);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, list, m_id, "ll", m_id, m_api);

    long trim = strlen(filter) - 1;
    wsprintfA(fileName, "RESOURCE\\ini\\%s\\%s", group, filter);
    HANDLE hFind = FindFirstFileA(fileName, &findData);

    if (hFind != INVALID_HANDLE_VALUE)
    {
        strcpy(fileName, findData.cFileName);
        fileName[strlen(fileName) - trim] = 0;

        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, list, m_id, "s", strlen(fileName) + 1, fileName);

        while (FindNextFileA(hFind, &findData))
        {
            strcpy(fileName, findData.cFileName);
            fileName[strlen(fileName) - trim] = 0;

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, list, m_id, "s", strlen(fileName) + 1,
                                          fileName);
        }

        FindClose(hFind);
    }

    return list;
}
