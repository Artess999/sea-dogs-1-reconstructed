#include <windows.h>
#include <string.h>
#include "XWINDOWS.h"
#include "message_cursor.h"

#define XWINDOWS_WINDOW_NAME_CAPACITY 260

static char *g_widgetNames[] = {"ws_background", "ws_list"};

char g_windowName[XWINDOWS_WINDOW_NAME_CAPACITY];

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    XWINDOWS *item = new XWINDOWS;

    if (!item)
        return 0;

    item->unk_88C = -1;

    return item;
}

BOOL XWINDOWS::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_visible = 1;
    m_api->SetWatcher(1, m_id, 0);

    for (int i = 0; i < (int)(XWINDOWS_ITEM_CAPACITY); ++i)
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

long XWINDOWS::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    for (int i = 0; i < m_count; ++i)
        m_items[i]->ProcessMessage(iMsg, wParam, lParam);

    return 0;
}

long XWINDOWS::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch (head.type)
    {
        case MSG_XWINDOWS_REMOVE_ITEM:
            RemoveItem((long)cursor.PeekWord());
            return 0;

        case MSG_XWINDOWS_MOVE_ITEM:
            MoveItem((long)cursor.PeekWord());
            return 0;

        case MSG_XWINDOWS_CREATE_WIDGET:
        {
            cursor.SkipWords(1);

            strncpy(g_windowName, cursor.PeekText(), sizeof(g_windowName) - 1);
            g_windowName[sizeof(g_windowName) - 1] = 0;

            XW_WIDGET *item = CreateWidget(cursor.PeekText());

            if (!item)
                return -1;

            int slot = 0;
            long newItemIndex = m_count;

            if (newItemIndex >= (int)(XWINDOWS_ITEM_CAPACITY))
            {
                delete item;
                return -1;
            }

            while (slot < (int)(XWINDOWS_MAP_CELL_CAPACITY))
            {
                if (m_map[slot] == -1)
                    goto found;

                ++slot;
            }

            delete item;
            return -1;

found:
            if (slot < 0)
            {
                delete item;
                return -1;
            }

            m_map[slot] = (int)newItemIndex;
            item->m_id = (dword)slot;
            m_items[newItemIndex] = item;
            ++m_count;

            return (dword)newItemIndex;
        }

        default:
            if (m_count > 0 && (long)head.command >= 0 && (long)head.command < (int)(XWINDOWS_MAP_CELL_CAPACITY))
            {
                int index = m_map[head.command];

                if (index >= 0 && index < (int)(XWINDOWS_ITEM_CAPACITY))
                {
                    XW_WIDGET *item = m_items[index];

                    if (item)
                        return item->ProcessMessage(pData);
                }
            }
            return 0;
    }
}

long XWINDOWS::Realize(dword deltaTime, long viewportCode)
{
    for (int i = 0; i < m_count; ++i)
        m_items[i]->Realize(deltaTime, viewportCode);

    return 0;
}

dword XWINDOWS::RemoveItem(long id)
{
    if (m_count <= 0)
        return 0;

    if (id < 0 || id >= (int)(XWINDOWS_MAP_CELL_CAPACITY))
        return 0;

    int index = m_map[id];

    if (index < 0 || index >= (int)(XWINDOWS_ITEM_CAPACITY))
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

    if (m_count > 0 && id >= 0 && id < (int)(XWINDOWS_MAP_CELL_CAPACITY))
    {
        index = m_map[id];
        valid = index >= 0 && index < (int)(XWINDOWS_ITEM_CAPACITY);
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
    m_map[item->m_id] = m_count - 1;

    return 1;
}

XW_WIDGET *XWINDOWS::CreateWidget(const char *name)
{
    int found = -1;

    for (int i = 0; i < XWINDOWS_WIDGET_TYPE_COUNT; ++i)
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

    if (!item->Init(m_api))
    {
        delete item;
        return 0;
    }

    return item;
}
