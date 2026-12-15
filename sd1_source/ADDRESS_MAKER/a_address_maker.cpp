#include <windows.h>
#include <string.h>
#include "ADDRESS_MAKER.h"

// The nine rows of the first list, in the order Init adds them.
static char * g_addrTypes[] =
{
    "void",
    "On board",
    "Outdoor",
    "Tavern",
    "Store",
    "Shipyard",
    "Townhall",
    "Reflection",
    "Fort"
};

// The engine widget (api slot 0x34) the caption height is read from.
static WIDGET_OBJECT * g_widget = 0;

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;

    ADDRESS_MAKER * item = new ADDRESS_MAKER;

    if (!item)
        return 0;

    item->m_A4 = (dword)-1;
    item->m_AC = -1;

    return item;
}

dword ADDRESS_MAKER::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_extra = (void *)m_api->v60((void *)-1);

    if (!m_extra)
        return 0;

    m_0C = 1;
    m_data.text[0] = 0;
    m_data.index = 0;
    m_data.spare = 0;

    m_api->v16("fonts\\_font12h.tf", "fonts\\_font12.tff");
    m_api->v16("fonts\\_font12.tf", "fonts\\_font12.tff");

    m_B0 = 0;
    g_widget = (WIDGET_OBJECT *)m_api->v13(0);

    if (!g_widget)
        return 0;

    long size[2];
    m_api->v29(size);

    long fontHeight = g_widget->fontHeight;
    long height = 11 * (fontHeight + 4);
    float lineH = (float)height / size[1];

    memset(&m_rect, 0, sizeof(m_rect));
    m_rect.right = 0.4f;
    m_rect.bottom = lineH;
    m_rect.Offset(0.3f, (1.0f - lineH) * 0.5f);

    m_api->v62(1, m_04, 0);
    m_api->v63(1);
    m_api->v77(1, 0);

    m_A0 = -1;
    m_A0 = CreateList("Specify address");

    char ** p = g_addrTypes;

    while ((long)p < (long)(g_addrTypes + 9))
    {
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, (dword)m_AC, (dword)m_A0, "s",
                              strlen(*p) + 1, *p);
        ++p;
    }

    m_9C = 0;
    return 1;
}

dword ADDRESS_MAKER::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword ADDRESS_MAKER::f5(dword msg, dword wparam, dword lparam)
{
    (void)msg;
    (void)wparam;
    (void)lparam;
    return 0;
}

dword ADDRESS_MAKER::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    switch (head.type)
    {
    case 0x0E:
        m_A4 = message->reserved;
        return 0;

    case 0xBC2:
        m_B0 = 1;
        return 0;

    case 0x38D:
    {
        dword index = message->reserved;

        switch (m_9C)
        {
        case 0:
            m_data.index = index;

            if (m_data.index == 0)
            {
                UpdateAddress();
                return 0;
            }

            if ((long)m_A0 >= 0)
                (VAPI_EVENT_OF(m_api))(m_api, 0x0C, (dword)m_AC,
                                      (dword)m_A0, "l", m_A0);

            LoadIslands();
            m_9C = 1;
            break;

        case 1:
            strcpy(m_data.text, ((MESSAGE_STRING_1C *)message)->text);
            UpdateAddress();
            return 0;
        }

        (VAPI_EVENT_OF(m_api))(m_api, 0x20, 0, m_04, 0);
        return 0;
    }
    }

    return 0;
}

void ADDRESS_MAKER::UpdateAddress()
{
    if (m_A4 == 5)
    {
        (VAPI_EVENT_OF(m_extra))(m_extra, 0x1F40, 5, m_04, "s", 0x48,
                                m_data.text);

        if (m_B0)
            (VAPI_EVENT_OF(m_extra))(m_extra, 0xBC2, m_A4, m_04, 0);
    }
    else
    {
        (VAPI_EVENT_OF(m_api))(m_api, 0x1F40, m_A4, m_04, "s", 0x48,
                              m_data.text);

        if (m_B0)
            (VAPI_EVENT_OF(m_api))(m_api, 0xBC2, m_A4, m_04, 0);
    }

    (VAPI_CMD_OF(m_api))(m_api, 0x0C, 0, m_04, 0);
}

dword ADDRESS_MAKER::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 0;
}

long ADDRESS_MAKER::CreateList(char * title)
{
    m_AC = (long)m_api->v42("xwindows", 0);

    if (m_AC < 0)
        m_AC = (long)m_api->v35("xwindows", 0x200, 0);

    if (m_AC < 0)
        return -1;

    long list = (long)(VAPI_EVENT_OF(m_api))(m_api, 0x21, (dword)m_AC, m_04,
                                            "s", strlen("ws_list") + 1,
                                            "ws_list");

    (VAPI_EVENT_OF(m_api))(m_api, 0x385, (dword)m_AC, (dword)list, "l", 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, (dword)m_AC, (dword)list, "s", 0x10,
                          &m_rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, (dword)m_AC, (dword)list, "s",
                          strlen(title) + 1, title);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, (dword)m_AC, (dword)list, "ll", m_04,
                          m_api);

    return list;
}

dword ADDRESS_MAKER::LoadIslands()
{
    m_A0 = CreateList("At Island:");

    IDF_FILE file;

    if (file.Load("resource\\worlds\\islands_x.idf"))
    {
        if (file.m_count <= 0)
        {
            file.Close();
            UpdateAddress();
            return 0;
        }

        for (int i = 0; i < file.m_count; ++i)
        {
            const char * value = file.GetField(i, "name");

            if (value)
                (VAPI_EVENT_OF(m_api))(m_api, 0x38B, (dword)m_AC,
                                      (dword)m_A0, "s", strlen(value) + 1,
                                      (char *)value);
        }

        file.Close();
    }
    else
    {
        UpdateAddress();
    }

    return 1;
}
