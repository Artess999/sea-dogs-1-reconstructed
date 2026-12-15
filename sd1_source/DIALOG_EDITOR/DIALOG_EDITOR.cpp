#include <windows.h>
#include <string.h>
#include "DIALOG_EDITOR.h"

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format; it is reached through the interface's own table.
typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);

#define API_EVENT_OF(iface) (((API_EVENT *)*(void **)(iface))[0xB8 / 4])

static WIDGET_OBJECT * g_widget = 0;
static char * g_exit = " Exit ";
static char g_status[0x104];

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new DIALOG_EDITOR;
}

dword DIALOG_EDITOR::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_0C = 1;
    m_api->v30(2);

    m_extra = (void *)m_api->v60((void *)-1);

    if (!m_extra)
        return 0;

    strcpy(m_name1, "Capitan Jack");
    strcpy(m_name2, "Overlord");
    m_name2[0] = 0;

    m_hmenu = -1;
    m_list = -1;
    m_94 = -1;
    m_98 = -1;
    m_9C = -1;
    m_A8 = -1;
    m_terminal = -1;
    m_A4 = -1;
    m_5DC = 0;
    m_5E0 = 0;
    m_5E4 = 0;
    m_rebuild = 0;

    g_widget = (WIDGET_OBJECT *)m_api->v13(0);

    if (!g_widget)
        return 0;

    m_fontHeight = g_widget->fontHeight;

    long size[2];
    m_api->v29(size);

    float lineH = (float)m_fontHeight * 2.0 / size[1];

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

    m_638 = 0;

    m_list = BuildList(m_list, m_rect[0], "DIALOGS", "*.d");

    float mid = (0.76 - lineH) * 0.5 + lineH;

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

    m_5D4 = -1;

    return 1;
}

dword DIALOG_EDITOR::Realize(dword delta)
{
    (void)delta;

    if (m_rebuild)
    {
        m_list = BuildList(m_list, m_rect[0], "DIALOGS", "*.d");
        m_rebuild = 0;
    }

    return 0;
}

dword DIALOG_EDITOR::f5(dword msg, dword wparam, dword lparam)
{
    (void)lparam;

    if (msg == 0x100 && wparam == 0x1B)
        (API_EVENT_OF(m_extra))(m_extra, 0x391, 3, m_04, 0);

    return 0;
}

dword DIALOG_EDITOR::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    switch (head.type)
    {
    case 0x38D:
    {
        long list = m_list;
        dword reserved = message->reserved;

        if (head.command == (dword)list)
        {
            char path[260];

            wsprintfA(m_file, "%s.d", ((MESSAGE_STRING_1C *)message)->text);

            if (!m_api->v40(m_terminal))
                m_terminal = m_api->v35("dialog_terminal", 0x80, 0);

            wsprintfA(path, "resource\\ini\\dialogs\\%s", m_file);

            (API_EVENT_OF(m_api))(m_api, 8, m_terminal, m_04, "s",
                                  strlen(path) + 1, path);

            BuildMenu();
            return 0;
        }

        if (head.command == (dword)m_hmenu && reserved == 1)
            (API_EVENT_OF(m_extra))(m_extra, 0x391, 3, m_04, 0);
        return 0;
    }

    case 0x394:
        m_rebuild = 1;
        return 0;
    }

    return 0;
}

dword DIALOG_EDITOR::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 0;
}

int DIALOG_EDITOR::BuildMenu()
{
    if (m_hmenu > 0)
        m_api->v37(m_hmenu);

    float rect[4];
    rect[0] = 0.0f;
    rect[1] = 1.0f;
    rect[2] = 0.025f;
    rect[3] = 0.0f;

    m_hmenu = m_api->v35("ws_hmenu", 0x41, 0);

    (API_EVENT_OF(m_api))(m_api, 0x385, m_hmenu, (dword)-1, "l", 0x83);
    (API_EVENT_OF(m_api))(m_api, 0x387, m_hmenu, (dword)-1, "s", 0x10, rect);
    (API_EVENT_OF(m_api))(m_api, 0x38A, m_hmenu, (dword)-1, "ll", m_04, m_api);

    wsprintfA(g_status, " [ %s ] ", m_file);

    (API_EVENT_OF(m_api))(m_api, 0x38B, m_hmenu, (dword)-1, "s",
                          strlen(g_status) + 1, g_status);
    (API_EVENT_OF(m_api))(m_api, 0x38B, m_hmenu, (dword)-1, "s",
                          strlen(g_exit) + 1, g_exit);

    return 1;
}

long DIALOG_EDITOR::BuildList(long old, RECT_F rect, char * group, char * filter)
{
    char FileName[256];
    WIN32_FIND_DATAA findData;
    char path[260];

    if (old > 0)
        m_api->v37(old);

    RECT_F local = rect;

    long list = m_api->v35("ws_list", 0x80, 0);

    (API_EVENT_OF(m_api))(m_api, 0x385, list, m_04, "l", 7);
    (API_EVENT_OF(m_api))(m_api, 0x387, list, m_04, "s", 0x10, &local);

    wsprintfA(path, "%s\\%s", group, filter);

    (API_EVENT_OF(m_api))(m_api, 0x388, list, m_04, "s", strlen(path) + 1,
                          path);
    (API_EVENT_OF(m_api))(m_api, 0x38A, list, m_04, "ll", m_04, m_api);

    long trim = strlen(filter) - 1;
    wsprintfA(FileName, "RESOURCE\\ini\\%s\\%s", group, filter);
    HANDLE hFind = FindFirstFileA(FileName, &findData);

    if (hFind != INVALID_HANDLE_VALUE)
    {
        strcpy(FileName, findData.cFileName);
        FileName[strlen(FileName) - trim] = 0;

        (API_EVENT_OF(m_api))(m_api, 0x38B, list, m_04, "s",
                              strlen(FileName) + 1, FileName);

        while (FindNextFileA(hFind, &findData))
        {
            strcpy(FileName, findData.cFileName);
            FileName[strlen(FileName) - trim] = 0;

            (API_EVENT_OF(m_api))(m_api, 0x38B, list, m_04, "s",
                                  strlen(FileName) + 1, FileName);
        }

        FindClose(hFind);
    }

    return list;
}
