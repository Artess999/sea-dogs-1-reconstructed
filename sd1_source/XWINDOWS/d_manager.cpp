#include <windows.h>
#include <string.h>
#include "XWINDOWS.h"
#include "message_cursor.h"

// Both widget names stay GLOBAL arrays: CreateWidget compares the table end
// with g_wsBackground and g_widgetNames[1] points at g_wsList in the
// reference data layout.
extern char g_wsBackground[];
extern char g_wsList[];
static char *g_widgetNames[] = {g_wsBackground, g_wsList};
char g_wsBackground[] = "ws_background";
char g_wsList[] = "ws_list";

char g_windowName[260];

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    XWINDOWS *item = new XWINDOWS;

    if (!item)
        return 0;

    item->m_unknown88C = -1;

    return item;
}

BOOL XWINDOWS::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_visible = 1;
    m_api->SetWatcher(1, m_id, 0);

    for (int i = 0; i < 0x100; ++i)
    {
        m_map[i] = -1;
        m_items[i] = 0;
    }

    m_count = 0;

    return 1;
}

long XWINDOWS::Execute(dword delta)
{
    return 0;
}

long XWINDOWS::ProcessMessage(dword a, dword b, dword c)
{
    for (int i = 0; i < m_count; ++i)
        m_items[i]->ProcessMessage(a, b, c);

    return 0;
}

long XWINDOWS::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_CURSOR_PTR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

    switch (head.type)
    {
        case 0x0C:
            RemoveItem((long)*cursor.words);
            return 0;

        case 0x13:
            MoveItem((long)*cursor.words);
            return 0;

        case 0x21:
        {
            ++cursor.words;

            strcpy(g_windowName, cursor.text);

            XW_WIDGET *item = CreateWidget(cursor.text);

            if (!item)
                return -1;

            int slot = 0;
            long result = m_count;

            if (result >= 0x100)
                return -1;

            while (slot < 0x100)
            {
                if (m_map[slot] == -1)
                    goto found;

                ++slot;
            }

            return -1;

found:
            if (slot < 0)
                return -1;

            m_map[slot] = (int)result;
            item->m_id = (dword)slot;
            m_items[result] = item;
            ++m_count;

            return (dword)result;
        }

        default:
            if (m_count > 0 && (long)head.command >= 0 && (long)head.command < 0x100)
            {
                int index = m_map[head.command];

                if (index >= 0 && index < 0x100)
                {
                    XW_WIDGET *item = m_items[index];

                    if (item)
                        return item->ProcessMessage(pData);
                }
            }
            return 0;
    }
}

long XWINDOWS::Realize(dword a, long b)
{
    for (int i = 0; i < m_count; ++i)
        m_items[i]->Realize(a, b);

    return 0;
}

dword XWINDOWS::RemoveItem(long id)
{
    if (m_count <= 0)
        return 0;

    if (id < 0 || id >= 0x100)
        return 0;

    int index = m_map[id];

    if (index < 0 || index >= 0x100)
        return 0;

    XW_WIDGET *item = m_items[index];

    if (!item)
        return 0;

    delete item;

    m_items[index] = 0;
    m_map[id] = -1;

    for (int i = index; i < m_count - 1; ++i)
    {
        m_items[i] = m_items[i + 1];
        m_map[m_items[i]->m_id] = i;
    }

    --m_count;

    return 1;
}

dword XWINDOWS::MoveItem(long id)
{
    if (m_count <= 1)
        return 1;

    int index = 0;
    bool valid = false;

    if (m_count > 0 && id >= 0 && id < 0x100)
    {
        index = m_map[id];
        valid = index >= 0 && index < 0x100;
    }

    if (!valid)
        return 0;

    XW_WIDGET *item = m_items[index];

    if (index < m_count - 1)
    {
        for (int i = index; i < m_count - 1; ++i)
        {
            m_items[i] = m_items[i + 1];
            m_map[m_items[i]->m_id] = i;
        }
    }

    m_items[m_count - 1] = item;
    m_map[m_items[index]->m_id] = m_count - 1;

    return 1;
}

XW_WIDGET *XWINDOWS::CreateWidget(const char *name)
{
    int found = -1;

    for (int i = 0; i < 2; ++i)
    {
        if (strcmp(name, g_widgetNames[i]) == 0)
            found = i;
    }

    XW_WIDGET *item;

    switch (found)
    {
        case 0:
            item = new WS_BACKGROUND;
            break;
        case 1:
            item = new WS_LIST;
            break;
        default:
            return 0;
    }

    if (!item)
        return 0;

    item->Init(m_api);

    return item;
}
