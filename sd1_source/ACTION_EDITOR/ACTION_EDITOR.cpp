#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "ACTION_EDITOR.h"
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

enum
{
    ACTION_AREA_FIELD_BYTES = sizeof(dword) + sizeof(AREA_INFO),
    ACTION_RECORD_TYPE_OFFSET = 1,
    ACTION_FIELD_TEXT_OFFSET = 5,
    DIALOG_NODE_NAME_OFFSET = sizeof(dword),
    DIALOG_LINK_ENTRY_OFFSET = 80,
    DIALOG_LINK_ENTRY_BYTES = 108
};

ENGINE_FONT_DATA *g_widget = 0;
char g_fileName[MAX_PATH] = "";

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new ACTION_EDITOR;
}

BOOL ACTION_EDITOR::Init(void *api)
{
    long screenSize[2];

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_flags = 1;
    m_api->SetFrameFlags(2);

    m_eventApi = (void *)m_api->GetCoreInterface(-1);
    if (!m_eventApi)
        return 0;

    m_selectedType = -1;
    m_hmenu = -1;
    m_nameEdit = -1;
    m_wizardEdit = -1;

    g_widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);
    if (!g_widget)
        return 0;

    m_fontHeight = g_widget->m_fontHeight;
    m_api->GetScreenSize(screenSize);
    m_lineHeight = ((float)m_fontHeight * 2.0f) / screenSize[1];
    strcpy(m_name, "none");
    BuildMenu();

    m_actionListRect.left = 0.0f;
    m_actionListRect.right = 0.25f;
    m_actionListRect.bottom = 1.0 - m_lineHeight * 2.0;
    m_actionListRect.top = m_lineHeight;
    unk_628 = 0;
    m_actionList = -1;
    m_actionList = BuildActionList(m_actionList, m_actionListRect, "RESOURCE\\ACTIONS", "*.act");

    m_contentListRect = m_actionListRect;
    m_contentListRect.left = m_actionListRect.right;
    m_contentListRect.right = 0.75f;
    m_contentList = -1;
    m_contentList = BuildActionContent(NULL);

    m_rightListRect = m_actionListRect;
    m_rightListRect.left = m_contentListRect.right;
    m_rightListRect.right = 1.0f;

    m_wizardRect = m_contentListRect;
    m_wizardRect.left = 0.0f;
    m_wizardRect.right = 1.0f;
    m_wizardRect.bottom = 1.0f;
    m_wizardRect.top = 1.0 - m_lineHeight * 2.0;

    m_rightList = -1;
    memset(m_buffer, 0, sizeof(m_buffer));
    m_used = 0;
    BuildCommands();
    return 1;
}

long ACTION_EDITOR::Execute(dword delta)
{
    m_building = 0;
    return 0;
}

long ACTION_EDITOR::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    if (msg == WM_KEYDOWN && wparam == VK_ESCAPE)
        (VAPI_SEND_MESSAGE_OF(m_eventApi))(m_eventApi, MSG_TOOLS_RETURN_TO_MENU, 3, m_id, 0);
    return 0;
}

long ACTION_EDITOR::ProcessMessage(LPBYTE pData)
{
    if (m_building || !pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch ((int)head.type)
    {
        case MSG_XWINDOWS_NOTIFY_ACTION:
        {
            int selectedIndex = cursor.PeekInt();
            cursor.SkipBytes(8);
            (VAPI_SEND_MESSAGE_OF(m_eventApi))(m_eventApi, MSG_ENGINE_CLEAR_EVENTS, 2, m_id, 0);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_STOP_LAYER, 0, m_id, 0);

            if (head.command == (dword)m_actionList)
            {
                strcpy(m_name, cursor.PeekText(4));
                BuildMenu();
                BuildActionContent(m_name);
                return 0;
            }

            if (head.command == (dword)m_contentList)
            {
                LoadActionRecord(m_name, (int)selectedIndex);
                BuildWizard();
                return 0;
            }

            if (head.command == (dword)m_rightList)
            {
                switch (m_mode)
                {
                    case 0:
                        BuildObjects();
                        m_used = 0;
                        m_fieldIndex = 0;
                        m_buffer[m_used++] = (byte)selectedIndex;
                        BuildWizard();
                        break;

                    case 1:
                        m_fieldIndex = 0;
                        if (selectedIndex >= 26)
                        {
                            SaveAction();
                            return 0;
                        }
                        m_selectedType = selectedIndex;
                        m_buffer[m_used++] = (byte)selectedIndex;
                        BuildWizard();
                        m_building = 1;
                        switch (selectedIndex)
                        {
                            case 22:
                                m_mode = 3;
                                BuildStates();
                                break;
                            case 8:
                            case 12:
                            case 20:
                                m_mode = 4;
                                m_rightList = CreateEdit(m_rightList, m_rightListRect);
                                break;
                            case 1:
                            case 16:
                            case 18:
                                m_mode = 6;
                                m_rightList = CreateEdit(m_rightList, m_rightListRect);
                                break;
                            case 7:
                                m_mode = 5;
                                if (m_rightList > 0)
                                    VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);
                                m_rightList = m_api->CreateEntityDefault("address_maker", 0x200, 0);
                                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_rightList, m_id, "l", m_id);
                                break;
                            case 13:
                                m_mode = 2;
                                BuildDialogs();
                                break;
                            case 6:
                                BuildQuests();
                                break;
                            case 14:
                                BuildDialogLinks();
                                break;
                            case 21:
                                BuildDialogNodes();
                                break;
                            case 0:
                            case 2:
                            case 5:
                            case 9:
                            case 15:
                            case 17:
                            case 19:
                            case 23:
                            case 25:
                                m_mode = 2;
                                m_rightList =
                                    BuildActionList(m_rightList, m_rightListRect, g_resources[selectedIndex].dir,
                                                    g_resources[selectedIndex].filter);
                                break;
                            case 3:
                                m_mode = 2;
                                BuildItems();
                                break;
                            case 4:
                                m_mode = 2;
                                BuildGoods();
                                break;
                            default:
                                break;
                        }
                        break;

                    case 3:
                    {
                        memcpy(m_buffer + m_used, &selectedIndex, sizeof(selectedIndex));
                        m_used += sizeof(dword);
                        BuildWizard();
                        int formatLength = (int)strlen(g_types[m_selectedType].format);
                        int fieldIndex = ++m_fieldIndex;
                        if (fieldIndex >= formatLength)
                            BuildObjects();
                        break;
                    }

                    case 2:
                    {
                        dword textLength = cursor.PeekWord();
                        memcpy(m_buffer + m_used, &textLength, sizeof(textLength));
                        m_used += sizeof(dword);
                        memcpy(m_buffer + m_used, cursor.PeekBytes(sizeof(dword)), textLength);
                        m_used += textLength;
                        BuildWizard();
                        char *format = g_types[m_selectedType].format;
                        int formatLength = (int)strlen(g_types[m_selectedType].format);
                        int fieldIndex = ++m_fieldIndex;
                        if (fieldIndex >= formatLength)
                            BuildObjects();
                        else if (format[fieldIndex] == 'l')
                        {
                            m_mode = 4;
                            m_rightList = CreateEdit(m_rightList, m_rightListRect);
                        }
                        break;
                    }
                }
            }

            if (head.command == (dword)m_hmenu)
            {
                switch (selectedIndex)
                {
                    case 3:
                        BuildEdit();
                        return 0;
                    case 4:
                        (VAPI_SEND_MESSAGE_OF(m_eventApi))(m_eventApi, MSG_TOOLS_RETURN_TO_MENU, 3, m_id, 0);
                        return 0;
                    default:
                        break;
                }
            }
            return 0;
        }

        case MSG_XWINDOWS_EDIT_SUBMIT:
            if (head.command == (dword)m_nameEdit)
            {
                cursor.SkipBytes(sizeof(dword));
                strcpy(m_name, cursor.PeekText());
                strcat(m_name, ".act");
                char filePath[MAX_PATH];
                wsprintfA(filePath, "RESOURCE\\ACTIONS\\%s", m_name);
                HANDLE file = CreateFileA(filePath, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS,
                                          FILE_ATTRIBUTE_NORMAL, NULL);
                if (file != INVALID_HANDLE_VALUE)
                {
                    CloseHandle(file);
                    strcpy(m_name, m_name);
                    BuildMenu();
                }
                BuildActionContent(m_name);
                BuildMenu();
                m_actionList = BuildActionList(m_actionList, m_actionListRect, "RESOURCE\\ACTIONS", "*.act");
                VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_nameEdit, 0);
            }

            if (head.command != (dword)m_rightList)
                return 0;
            switch (m_mode)
            {
                case 4:
                {
                    cursor.SkipBytes(sizeof(dword));
                    int numericValue = atol(cursor.PeekText());
                    memcpy(m_buffer + m_used, &numericValue, sizeof(numericValue));
                    m_used += sizeof(dword);
                    break;
                }
                case 6:
                {
                    dword textLength = cursor.PeekWord();
                    memcpy(m_buffer + m_used, &textLength, sizeof(textLength));
                    m_used += sizeof(dword);
                    memcpy(m_buffer + m_used, cursor.PeekBytes(sizeof(dword)), textLength);
                    m_used += textLength;
                    BuildWizard();
                    int formatLength = (int)strlen(g_types[m_selectedType].format);
                    int fieldIndex = ++m_fieldIndex;
                    if (fieldIndex < formatLength)
                        return 0;
                    BuildObjects();
                    return 0;
                }
                default:
                    return 0;
            }
            BuildWizard();
            {
                int formatLength = (int)strlen(g_types[m_selectedType].format);
                int fieldIndex = ++m_fieldIndex;
                if (fieldIndex < formatLength)
                    return 0;
            }
            BuildObjects();
            return 0;

        case MSG_XWINDOWS_LIST_CONTEXT:
            if (head.command == (dword)m_contentList)
            {
                m_used = 0;
                BuildWizard();
                BuildCommands();
            }
            return 0;

        case MSG_XWINDOWS_LIST_ACTIVATE:
        {
            int recordIndex;
            memcpy(&recordIndex, cursor.PeekBytes(), sizeof(recordIndex));
            if (head.command != (dword)m_contentList)
                return 0;
            DeleteActionRecord(recordIndex);
            return 0;
        }

        case MSG_ADDRESS_MAKER_ADDRESS_RESULT:
        {
            memcpy(m_buffer + m_used, cursor.PeekBytes(), sizeof(dword));
            m_used += sizeof(dword);
            memcpy(m_buffer + m_used, cursor.PeekBytes(sizeof(dword)), sizeof(AREA_INFO));
            m_used += sizeof(AREA_INFO);
            BuildWizard();
            int formatLength = (int)strlen(g_types[m_selectedType].format);
            int fieldIndex = ++m_fieldIndex;
            if (fieldIndex < formatLength)
                return 0;
        }
            BuildObjects();
            return 0;

        default:
            return 0;
    }
}

long ACTION_EDITOR::Realize(dword, long)
{
    return 0;
}

int ACTION_EDITOR::BuildMenu()
{
    if (m_hmenu > 0)
        m_api->DeleteEntity(m_hmenu);

    RECT_F menuRect;
    menuRect.left = 0.0f;
    menuRect.right = 1.0f;
    menuRect.top = 0.0f;
    menuRect.bottom = 0.025f;

    m_hmenu = m_api->CreateEntityDefault("ws_hmenu", 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_hmenu, -1, "l", 0x83);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_hmenu, -1, "s", sizeof(RECT_F), &menuRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_hmenu, -1, "ll", m_id, m_api);

    wsprintfA(g_fileName, " [ %s ] ", m_name);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_hmenu, -1, "s", strlen(g_fileName) + 1, g_fileName);

    for (int menuIndex = 0; menuIndex < (int)(ACTION_EDITOR_MENU_COUNT); ++menuIndex)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_hmenu, -1, "s",
                                      strlen(g_menuStrings[menuIndex]) + 1, g_menuStrings[menuIndex]);
    }
    return 1;
}

long ACTION_EDITOR::BuildActionList(long oldHandle, RECT_F listRect, char *directory, char *fileFilter)
{
    if (oldHandle > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, oldHandle, 0);

    RECT_F localRect = listRect;
    long listHandle = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, listHandle, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, listHandle, m_id, "s", sizeof(RECT_F), &localRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, listHandle, m_id, "s", strlen(directory) + 1,
                                  directory);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, listHandle, m_id, "ll", m_id, m_api);

    int extensionLength = strlen(fileFilter) - 1;
    char fileName[256];
    wsprintfA(fileName, "%s\\%s", directory, fileFilter);

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(fileName, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
        return (long)hFind;

    strcpy(fileName, findData.cFileName);
    fileName[strlen(fileName) - extensionLength] = 0;
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, listHandle, m_id, "s", strlen(fileName) + 1,
                                  fileName);

    while (FindNextFileA(hFind, &findData))
    {
        strcpy(fileName, findData.cFileName);
        fileName[strlen(fileName) - extensionLength] = 0;
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, listHandle, m_id, "s", strlen(fileName) + 1,
                                      fileName);
    }
    FindClose(hFind);
    return listHandle;
}

int ACTION_EDITOR::BuildEdit()
{
    unk_624 = 0;
    RECT_F editRect = m_actionListRect;
    m_nameEdit = m_api->CreateEntityDefault("ws_editstring", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_nameEdit, m_id, "l", 2179);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_nameEdit, m_id, "s", sizeof(RECT_F), &editRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FONT, m_nameEdit, m_id, "l", 1);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_nameEdit, m_id, "ll", m_id, m_api);
    return 1;
}

long ACTION_EDITOR::BuildActionContent(char *name)
{
    char fileName[256];
    RECT_F contentRect;
    HANDLE hFile;
    int fileSize;
    DWORD bytesRead;

    if (m_contentList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_contentList, 0);

    contentRect = m_contentListRect;
    m_contentList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_contentList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_contentList, m_id, "s", sizeof(RECT_F), &contentRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_contentList, m_id, "s",
                                  strlen("Action File Content") + 1, "Action File Content");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_contentList, m_id, "ll", m_id, m_api);

    if (name)
    {
        wsprintfA(fileName, "RESOURCE\\ACTIONS\\%s", name);
        strcat(fileName, ".act");
        hFile = CreateFileA(fileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
            return m_contentList;
        fileSize = (int)GetFileSize(hFile, NULL);
        if (fileSize == -1)
        {
            CloseHandle(hFile);
            return m_contentList;
        }
        if (fileSize > 0)
        {
            do
            {
                ReadFile(hFile, &m_used, sizeof(m_used), &bytesRead, NULL);
                ReadFile(hFile, m_buffer, m_used, &bytesRead, NULL);
                fileSize += -4 - m_used;
                char *formattedText = FormatAction();
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s",
                                              strlen(formattedText) + 1, formattedText);
            } while (fileSize > 0);
        }
        m_used = 0;
        CloseHandle(hFile);
    }
    return m_contentList;
}

void ACTION_EDITOR::LoadActionRecord(char *name, int recordIndex)
{
    char fileName[256];
    HANDLE hFile;
    DWORD bytesRead;
    int remainingSize;

    if (name)
    {
        wsprintfA(fileName, "RESOURCE\\ACTIONS\\%s", name);
        strcat(fileName, ".act");
        hFile = CreateFileA(fileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile != INVALID_HANDLE_VALUE)
        {
            remainingSize = (int)GetFileSize(hFile, NULL);
            if (remainingSize != -1)
            {
                int currentIndex = 0;
                while (remainingSize > 0)
                {
                    ReadFile(hFile, &m_used, sizeof(m_used), &bytesRead, NULL);
                    ReadFile(hFile, m_buffer, m_used, &bytesRead, NULL);
                    remainingSize += -4 - m_used;
                    if (currentIndex == recordIndex)
                    {
                        CloseHandle(hFile);
                        return;
                    }
                    ++currentIndex;
                }
                m_used = 0;
            }
            CloseHandle(hFile);
        }
    }
}

int ACTION_EDITOR::BuildWizard()
{
    if (m_wizardEdit > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_wizardEdit, 0);

    RECT_F wizardRect = m_wizardRect;
    m_mode = 1;
    m_wizardEdit = m_api->CreateEntityDefault("ws_editstring", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_wizardEdit, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_wizardEdit, m_id, "s", sizeof(RECT_F), &wizardRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_wizardEdit, m_id, "s", strlen("Action Wizard") + 1,
                                  "Action Wizard");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_wizardEdit, m_id, "ll", m_id, m_api);
    char *formattedText = FormatAction();
    return (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_wizardEdit, m_id, "s",
                                         strlen(formattedText) + 1, formattedText);
}

int ACTION_EDITOR::BuildCommands()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F commandsRect = m_rightListRect;
    m_mode = 0;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &commandsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("Commands") + 1,
                                  "Commands");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    dword addResult = 0;
    for (int commandIndex = 0; commandIndex < (int)(ACTION_EDITOR_COMMAND_COUNT); ++commandIndex)
    {
        addResult = (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                                  strlen(g_commands[commandIndex]) + 1, g_commands[commandIndex]);
    }
    return (int)addResult;
}

int ACTION_EDITOR::BuildObjects()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F objectsRect = m_rightListRect;
    m_mode = 1;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &objectsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("Object") + 1, "Object");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    for (int typeIndex = 0; typeIndex < (int)(ACTION_EDITOR_QUEST_TYPE_COUNT); ++typeIndex)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                      strlen(g_types[typeIndex].name) + 1, g_types[typeIndex].name);
    }
    char readyText[256];
    wsprintfA(readyText, "Action is ready");
    return (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen(readyText) + 1,
                                         readyText);
}

int ACTION_EDITOR::BuildStates()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F statesRect = m_rightListRect;
    m_mode = 3;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &statesRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("States") + 1, "States");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen("No") + 1, "No");
    return (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen("Yes") + 1,
                                         "Yes");
}

void ACTION_EDITOR::BuildItems()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F itemsRect = m_rightListRect;
    m_mode = 2;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &itemsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("Items") + 1, "Items");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    IDF idf;
    if (idf.Open("resource\\worlds\\items.idf"))
    {
        for (int recordIndex = 0; recordIndex < idf.m_recordCount; ++recordIndex)
        {
            const char *fieldValue = idf.FindField(recordIndex, "name");
            if (fieldValue)
            {
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                              strlen(fieldValue) + 1, fieldValue);
            }
        }
        idf.Close();
    }
}

void ACTION_EDITOR::BuildDialogs()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F dialogsRect = m_rightListRect;
    m_mode = 2;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &dialogsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("DIALOGS") + 1,
                                  "DIALOGS");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    int folderOffset = FindFieldOffset(m_buffer, m_used, 0);
    if (folderOffset >= 0)
    {
        char folderName[256];
        strcpy(folderName, &m_buffer[folderOffset + ACTION_FIELD_TEXT_OFFSET]);
        int extensionLength = strlen("*.dlg") - 1;
        char fileName[256];
        wsprintfA(fileName, "RESOURCE\\DIALOGS\\%s\\%s", folderName, "*.dlg");
        WIN32_FIND_DATAA findData;
        HANDLE hFind = FindFirstFileA(fileName, &findData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            strcpy(fileName, findData.cFileName);
            fileName[strlen(fileName) - extensionLength] = 0;
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen(fileName) + 1,
                                          fileName);
            while (FindNextFileA(hFind, &findData))
            {
                strcpy(fileName, findData.cFileName);
                fileName[strlen(fileName) - extensionLength] = 0;
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                              strlen(fileName) + 1, fileName);
            }
            FindClose(hFind);
        }
    }
}

void ACTION_EDITOR::BuildQuests()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F questsRect = m_rightListRect;
    m_mode = 2;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &questsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("QUESTS") + 1, "QUESTS");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    if (m_used >= 3 && (byte)m_buffer[ACTION_RECORD_TYPE_OFFSET] == 0x0F)
    {
        int recordIndex;
        char questFileName[256];
        strcpy(questFileName, &m_buffer[ACTION_RECORD_TYPE_OFFSET + ACTION_FIELD_TEXT_OFFSET]);
        strcat(questFileName, ".ql");
        m_quest.SetDirectory("resource\\quests");
        m_quest.Open(questFileName);
        int recordCount = m_quest.ReadHeader();
        for (recordIndex = 0; recordIndex < recordCount; ++recordIndex)
        {
            const char *recordName = m_quest.GetRecordName(recordIndex);
            if (recordName)
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                              strlen(recordName) + 1, recordName);
        }
    }
}

void ACTION_EDITOR::BuildDialogNodes()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F nodesRect = m_rightListRect;
    m_mode = 2;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &nodesRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("DIALOG NODES") + 1,
                                  "DIALOG NODES");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    int folderOffset = FindFieldOffset(m_buffer, m_used, 0);
    if (folderOffset >= 0)
    {
        char folderName[256];
        strcpy(folderName, &m_buffer[folderOffset + ACTION_FIELD_TEXT_OFFSET]);
        int dialogFileOffset = FindFieldOffset(m_buffer, m_used, 13);
        if (dialogFileOffset >= 0)
        {
            char dialogFile[256];
            strcpy(dialogFile, &m_buffer[dialogFileOffset + ACTION_FIELD_TEXT_OFFSET]);
            strcat(dialogFile, ".dlg");
            wsprintfA(g_fileName, "RESOURCE\\DIALOGS\\%s\\%s", folderName, dialogFile);
            HANDLE file = CreateFileA(g_fileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                      FILE_ATTRIBUTE_NORMAL, NULL);
            if (file != INVALID_HANDLE_VALUE)
            {
                int headerData[66];
                DWORD bytesRead;
                ReadFile(file, headerData, sizeof(headerData), &bytesRead, NULL);
                for (int nodeIndex = 0; nodeIndex < headerData[0]; ++nodeIndex)
                {
                    char recordData[DIALOG_RECORD_BYTES];
                    ReadFile(file, recordData, sizeof(recordData), &bytesRead, NULL);
                    char *nodeName = recordData + DIALOG_NODE_NAME_OFFSET;
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                                  strlen(nodeName) + 1, nodeName);
                }
                CloseHandle(file);
            }
        }
    }
}

void ACTION_EDITOR::BuildDialogLinks()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F linksRect = m_rightListRect;
    m_mode = 2;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &linksRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("DIALOG LINKS") + 1,
                                  "DIALOG LINKS");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    int folderOffset = FindFieldOffset(m_buffer, m_used, 0);
    if (folderOffset >= 0)
    {
        char folderName[256];
        strcpy(folderName, &m_buffer[folderOffset + ACTION_FIELD_TEXT_OFFSET]);
        int dialogFileOffset = FindFieldOffset(m_buffer, m_used, 13);
        if (dialogFileOffset >= 0)
        {
            char dialogFile[256];
            strcpy(dialogFile, &m_buffer[dialogFileOffset + ACTION_FIELD_TEXT_OFFSET]);
            strcat(dialogFile, ".dlg");
            int linkNameOffset = FindFieldOffset(m_buffer, m_used, 21);
            if (linkNameOffset >= 0)
            {
                char linkName[256];
                strcpy(linkName, &m_buffer[linkNameOffset + ACTION_FIELD_TEXT_OFFSET]);
                wsprintfA(g_fileName, "RESOURCE\\DIALOGS\\%s\\%s", folderName, dialogFile);
                HANDLE file = CreateFileA(g_fileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                          FILE_ATTRIBUTE_NORMAL, NULL);
                if (file != INVALID_HANDLE_VALUE)
                {
                    int headerData[66];
                    DWORD bytesRead;
                    ReadFile(file, headerData, sizeof(headerData), &bytesRead, NULL);
                    for (int recordIndex = 0; recordIndex < headerData[0]; ++recordIndex)
                    {
                        char recordData[DIALOG_RECORD_BYTES];
                        ReadFile(file, recordData, sizeof(recordData), &bytesRead, NULL);
                        if (strcmp(recordData + DIALOG_NODE_NAME_OFFSET, linkName) == 0)
                        {
                            for (int entryIndex = 0; entryIndex < (int)*(dword *)recordData; ++entryIndex)
                            {
                                char *entry =
                                    recordData + DIALOG_LINK_ENTRY_OFFSET + entryIndex * DIALOG_LINK_ENTRY_BYTES;
                                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                                              strlen(entry) + 1, entry);
                            }
                        }
                    }
                    CloseHandle(file);
                }
            }
        }
    }
}

void ACTION_EDITOR::BuildGoods()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F goodsRect = m_rightListRect;
    m_mode = 2;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &goodsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("Goods") + 1, "Goods");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    IDF idf;
    if (idf.Open("resource\\worlds\\goods.idf"))
    {
        for (int recordIndex = 0; recordIndex < idf.m_recordCount; ++recordIndex)
        {
            const char *fieldValue = idf.FindField(recordIndex, "name");
            if (fieldValue)
            {
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                              strlen(fieldValue) + 1, fieldValue);
            }
        }
        idf.Close();
    }
}

char *ACTION_EDITOR::FormatAction()
{
    int remainingSize;
    int offset;
    int typeIndex;
    int formatIndex;
    dword textLength;
    AREA_INFO areaInfo;
    char formatBuffer[256];

    wsprintfA(g_fileName, "No commands");
    remainingSize = m_used;
    offset = 0;

    if (remainingSize > 0)
    {
        wsprintfA(g_fileName, "%s ", g_commands[(byte)m_buffer[0]]);
        --remainingSize;
        offset = 1;
        if (remainingSize > 0)
        {
            wsprintfA(formatBuffer, "%s ", g_types[(byte)m_buffer[1]].name);
            offset = 2;
            strcat(g_fileName, formatBuffer);
            --remainingSize;
        }
    }

    typeIndex = (byte)m_buffer[1];
    if (remainingSize > 0)
    {
        do
        {
            formatIndex = 0;
            while (g_types[typeIndex].format[formatIndex])
            {
                switch (g_types[typeIndex].format[formatIndex])
                {
                    case 'a':
                        offset += sizeof(dword);
                        memcpy(&areaInfo, m_buffer + offset, sizeof(areaInfo));
                        remainingSize -= ACTION_AREA_FIELD_BYTES;
                        offset += sizeof(areaInfo);
                        wsprintfA(formatBuffer, "A%d on %s", areaInfo.value, areaInfo.name);
                        strcat(g_fileName, formatBuffer);
                        break;
                    case 'l':
                    {
                        dword integerValue;
                        memcpy(&integerValue, m_buffer + offset, sizeof(integerValue));
                        wsprintfA(formatBuffer, "%d ", integerValue);
                        strcat(g_fileName, formatBuffer);
                        remainingSize -= sizeof(dword);
                        offset += sizeof(dword);
                        break;
                    }
                    case 's':
                        if (m_used > 7)
                        {
                            memcpy(&textLength, m_buffer + offset, sizeof(textLength));
                            offset += sizeof(dword);
                            wsprintfA(formatBuffer, "'%s' ", m_buffer + offset);
                            strcat(g_fileName, formatBuffer);
                            remainingSize += -(int)sizeof(dword) - (int)textLength;
                            offset += textLength;
                        }
                        break;
                }
                ++formatIndex;
            }
            if (remainingSize <= 0)
                break;
            typeIndex = (byte)m_buffer[offset];
            wsprintfA(formatBuffer, "%s ", g_types[typeIndex].name);
            strcat(g_fileName, formatBuffer);
            --remainingSize;
            ++offset;
        } while (remainingSize > 0);
    }
    return g_fileName;
}

int ACTION_EDITOR::SaveAction()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);
    m_rightList = -1;
    if (m_wizardEdit > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_wizardEdit, 0);
    m_wizardEdit = -1;

    char fileName[MAX_PATH];
    wsprintfA(fileName, "RESOURCE\\ACTIONS\\%s", m_name);
    strcat(fileName, ".act");
    HANDLE file =
        CreateFileA(fileName, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return 0;

    DWORD written;
    SetFilePointer(file, 0, NULL, FILE_END);
    WriteFile(file, &m_used, sizeof(m_used), &written, NULL);
    WriteFile(file, m_buffer, m_used, &written, NULL);
    CloseHandle(file);

    if (m_contentList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_contentList, 0);
    m_contentList = BuildActionContent(m_name);
    return (int)m_contentList;
}

int ACTION_EDITOR::DeleteActionRecord(int recordIndex)
{
    char fileName[MAX_PATH];
    wsprintfA(fileName, "RESOURCE\\ACTIONS\\%s", m_name);
    strcat(fileName, ".act");
    HANDLE file =
        CreateFileA(fileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return 0;

    int fileSize = (int)GetFileSize(file, NULL);
    if (fileSize == -1)
    {
        CloseHandle(file);
        return 0;
    }
    char *dataBuffer = (char *)malloc(fileSize);
    if (!dataBuffer)
    {
        CloseHandle(file);
        return 0;
    }
    DWORD bytesRead;
    ReadFile(file, dataBuffer, fileSize, &bytesRead, NULL);
    CloseHandle(file);
    DeleteFileA(fileName);

    HANDLE outFile =
        CreateFileA(fileName, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (outFile == INVALID_HANDLE_VALUE)
    {
        free(dataBuffer);
        return 0;
    }

    int currentIndex = 0;
    while (fileSize > 0)
    {
        dword recordLength;
        memcpy(&recordLength, dataBuffer, sizeof(recordLength));
        if (currentIndex != recordIndex)
            WriteFile(outFile, dataBuffer, sizeof(recordLength), &bytesRead, NULL);
        char *recordBody = dataBuffer + 4;
        if (currentIndex != recordIndex)
            WriteFile(outFile, recordBody, recordLength, &bytesRead, NULL);
        dataBuffer = recordBody + recordLength;
        fileSize += -4 - (int)recordLength;
        ++currentIndex;
    }
    CloseHandle(outFile);

    if (m_contentList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_contentList, 0);
    m_contentList = BuildActionContent(m_name);
    return (int)m_contentList;
}

long ACTION_EDITOR::CreateEdit(long oldHandle, RECT_F editRect)
{
    if (oldHandle > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, oldHandle, 0);
    long editHandle = m_api->CreateEntityDefault("ws_editstring", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, editHandle, m_id, "l", 2179);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, editHandle, m_id, "s", sizeof(RECT_F), &editRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FONT, editHandle, m_id, "l", 1);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, editHandle, m_id, "ll", m_id, m_api);
    return editHandle;
}
