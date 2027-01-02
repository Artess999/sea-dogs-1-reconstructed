#include <windows.h>
#include <string.h>
#include "ADDRESS_MAKER.h"
#include "player_types.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

static char *g_addrTypes[] = {"void",     "On board", "Outdoor",    "Tavern", "Store",
                              "Shipyard", "Townhall", "Reflection", "Fort"};

static ENGINE_FONT_DATA *g_widget = 0;

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    ADDRESS_MAKER *addressMaker = new ADDRESS_MAKER;

    if (!addressMaker)
        return 0;

    addressMaker->m_api = 0;
    addressMaker->m_specialApi = 0;
    addressMaker->m_listHandle = -1;
    addressMaker->m_addressType = -1;
    addressMaker->m_xwindowsHandle = -1;
    addressMaker->m_echoEnabled = 0;

    return addressMaker;
}

BOOL ADDRESS_MAKER::Init(void *api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_specialApi = (void *)m_api->GetCoreInterface(-1);

    if (!m_specialApi)
        return 0;

    m_flags = 1;
    m_data.name[0] = 0;
    m_data.value = 0;
    m_data.spare = 0;

    m_api->LoadFont("fonts\\_font12h.tf", "fonts\\_font12.tff");
    m_api->LoadFont("fonts\\_font12.tf", "fonts\\_font12.tff");

    m_echoEnabled = 0;
    g_widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);

    if (!g_widget)
        return 0;

    long screenSize[2];
    m_api->GetScreenSize(screenSize);

    long fontHeight = g_widget->m_fontHeight;
    long height = 11 * (fontHeight + 4);
    float lineH = (float)height / screenSize[1];

    memset(&m_rect, 0, sizeof(m_rect));
    m_rect.right = 0.4f;
    m_rect.bottom = lineH;
    m_rect.Offset(0.3f, (1.0f - lineH) * 0.5f);

    m_api->SetWatcher(1, m_id, 0);
    m_api->SetWatcherLimit(1);
    m_api->SetupCursor(1, 0);

    m_listHandle = -1;
    m_listHandle = CreateList("Specify address");

    for (int typeIndex = 0; typeIndex < ADDRESS_MAKER_TYPE_COUNT; ++typeIndex)
    {
        char *typeName = g_addrTypes[typeIndex];
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, (dword)m_xwindowsHandle, (dword)m_listHandle, "s",
                                      strlen(typeName) + 1, typeName);
    }

    m_listState = ADDRESS_MAKER_LIST_ADDRESS_TYPE;
    return 1;
}

long ADDRESS_MAKER::Execute(dword delta)
{
    return 0;
}

long ADDRESS_MAKER::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    return 0;
}

long ADDRESS_MAKER::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

    switch (head.type)
    {
        case MSG_ENGINE_SET_DATA:
            m_addressType = ((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
            return 0;

        case MSG_ADDRESS_MAKER_ENABLE_ECHO:
            m_echoEnabled = 1;
            return 0;

        case MSG_XWINDOWS_NOTIFY_ACTION:
        {
            dword index = ((MESSAGE_CURSOR *)pData)->payload.word.firstWord;

            switch (m_listState)
            {
                case ADDRESS_MAKER_LIST_ADDRESS_TYPE:
                    m_data.value = index;

                    if (m_data.value == 0)
                    {
                        UpdateAddress();
                        return 0;
                    }

                    if ((long)m_listHandle >= 0)
                        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_REMOVE_ITEM, (dword)m_xwindowsHandle,
                                                      (dword)m_listHandle, "l", m_listHandle);

                    LoadIslands();
                    m_listState = ADDRESS_MAKER_LIST_ISLAND;
                    break;

                case ADDRESS_MAKER_LIST_ISLAND:
                    strncpy(m_data.name, ((MESSAGE_STRING_PACKET *)pData)->text, sizeof(m_data.name) - 1);
                    m_data.name[sizeof(m_data.name) - 1] = 0;
                    UpdateAddress();
                    return 0;
            }

            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_STOP_LAYER, 0, m_id, 0);
            return 0;
        }
    }

    return 0;
}

void ADDRESS_MAKER::UpdateAddress()
{
    if (m_addressType == PLAYER_LOCATION_TYPE_SHIPYARD)
    {
        (VAPI_SEND_MESSAGE_OF(m_specialApi))(m_specialApi, MSG_CORE_SET_LOCATION, 5, m_id, "s", sizeof(m_data),
                                             m_data.name);

        if (m_echoEnabled)
            (VAPI_SEND_MESSAGE_OF(m_specialApi))(m_specialApi, MSG_CORE_ACTIVATE_INTERFACE, m_addressType, m_id, 0);
    }
    else
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ADDRESS_MAKER_ADDRESS_RESULT, m_addressType, m_id, "s", sizeof(m_data),
                                      m_data.name);

        if (m_echoEnabled)
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_CORE_ACTIVATE_INTERFACE, m_addressType, m_id, 0);
    }

    (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_id, 0);
}

long ADDRESS_MAKER::Realize(dword, long)
{
    return 0;
}

long ADDRESS_MAKER::CreateList(char *title)
{
    m_xwindowsHandle = (long)m_api->FindEntityByName("xwindows", 0);

    if (m_xwindowsHandle < 0)
        m_xwindowsHandle = (long)m_api->CreateEntityDefault("xwindows", 0x200, 0);

    if (m_xwindowsHandle < 0)
        return -1;

    long listHandle = (long)(VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_CREATE_WIDGET, (dword)m_xwindowsHandle,
                                                          m_id, "s", strlen("ws_list") + 1, "ws_list");

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, (dword)m_xwindowsHandle, (dword)listHandle, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, (dword)m_xwindowsHandle, (dword)listHandle, "s",
                                  sizeof(RECT_F), &m_rect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, (dword)m_xwindowsHandle, (dword)listHandle, "s",
                                  strlen(title) + 1, title);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, (dword)m_xwindowsHandle, (dword)listHandle,
                                  "ll", m_id, m_api);

    return listHandle;
}

dword ADDRESS_MAKER::LoadIslands()
{
    m_listHandle = CreateList("At Island:");

    IDF file;

    if (file.Open("resource\\worlds\\islands_x.idf"))
    {
        if (file.m_recordCount <= 0)
        {
            file.Close();
            UpdateAddress();
            return 0;
        }

        for (int i = 0; i < file.m_recordCount; ++i)
        {
            const char *fieldValue = file.FindField(i, "name");

            if (fieldValue)
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, (dword)m_xwindowsHandle,
                                              (dword)m_listHandle, "s", strlen(fieldValue) + 1, (char *)fieldValue);
        }

        file.Close();
    }
    else
    {
        UpdateAddress();
    }

    return 1;
}
