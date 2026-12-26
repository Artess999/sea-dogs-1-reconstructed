#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "ACTION_EDITOR.h"
#include "message_cursor.h"

WIDGET_OBJECT *g_widget = 0;
char g_fileName[260] = "";

// ---------------------------------------------------------------------------
// ACTION_EDITOR::CreateEntity and entity methods
// ---------------------------------------------------------------------------

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new ACTION_EDITOR;
}

dword ACTION_EDITOR::Init(void *api)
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

    m_selectedType = 0xFFFFFFFF;
    m_hmenu = -1;
    m_nameEdit = -1;
    m_wizardEdit = -1;

    g_widget = (WIDGET_OBJECT *)m_api->GetFont(0);
    if (!g_widget)
        return 0;

    m_fontHeight = g_widget->fontHeight;
    m_api->GetScreenSize(screenSize);
    m_lineHeight = ((float)m_fontHeight * 2.0f) / screenSize[1];
    strcpy(m_name, g_defaultActionName);
    BuildMenu();

    m_actionListRect.left = 0.0f;
    m_actionListRect.right = 0.25f;
    m_actionListRect.bottom = 1.0 - m_lineHeight * 2.0;
    m_actionListRect.top = m_lineHeight;
    unk_628 = 0;
    m_actionList = -1;
    m_actionList = BuildActionList(m_actionList, m_actionListRect, g_actionDirInitial, g_actionFilterInitial);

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

dword ACTION_EDITOR::Execute(dword delta)
{
    m_building = 0;
    return 0;
}

dword ACTION_EDITOR::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    if (msg == WM_KEYDOWN && wparam == VK_ESCAPE)
        (VAPI_SEND_MESSAGE_OF(m_eventApi))(m_eventApi, 0x391, 3, m_id, 0);
    return 0;
}

dword ACTION_EDITOR::ProcessMessage(LPBYTE pData)
{
    if (m_building || !pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    ACTION_EDITOR_MESSAGE_CURSOR cursor;
    cursor.words = &((MESSAGE_CURSOR *)pData)->payload.word.word0;

    switch ((int)head.type)
    {
        case 0x38D:
        {
            int selectedIndex = *cursor.ints;
            cursor.bytes += 8;
            (VAPI_SEND_MESSAGE_OF(m_eventApi))(m_eventApi, 0x20, 2, m_id, 0);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x20, 0, m_id, 0);

            if (head.command == (dword)m_actionList)
            {
                strcpy(m_name, cursor.text + 4);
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
                                    VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);
                                m_rightList = m_api->CreateEntityDefault(g_addressMakerType, 0x200, 0);
                                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x0E, m_rightList, m_id, g_addressMakerEventFormat,
                                                              m_id);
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
                        m_used += 4;
                        BuildWizard();
                        int formatLength = (int)strlen(g_types[m_selectedType].format);
                        int fieldIndex = ++m_fieldIndex;
                        if (fieldIndex >= formatLength)
                            BuildObjects();
                        break;
                    }

                    case 2:
                    {
                        dword textLength = *cursor.words;
                        memcpy(m_buffer + m_used, &textLength, sizeof(textLength));
                        m_used += 4;
                        memcpy(m_buffer + m_used, cursor.bytes + 4, textLength);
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
                        (VAPI_SEND_MESSAGE_OF(m_eventApi))(m_eventApi, 0x391, 3, m_id, 0);
                        return 0;
                    default:
                        break;
                }
            }
            return 0;
        }

        case 0x393:
            if (head.command == (dword)m_nameEdit)
            {
                cursor.bytes += 4;
                strcpy(m_name, cursor.text);
                strcat(m_name, ".act");
                char filePath[260];
                wsprintfA(filePath, g_actionPathFormatCreate, m_name);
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
                m_actionList = BuildActionList(m_actionList, m_actionListRect, g_actionDirReload, g_actionFilterReload);
                VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_nameEdit, 0);
            }

            if (head.command != (dword)m_rightList)
                return 0;
            switch (m_mode)
            {
                case 4:
                {
                    cursor.bytes += 4;
                    int numericValue = atol(cursor.text);
                    memcpy(m_buffer + m_used, &numericValue, sizeof(numericValue));
                    m_used += 4;
                    break;
                }
                case 6:
                {
                    dword textLength = *cursor.words;
                    memcpy(m_buffer + m_used, &textLength, sizeof(textLength));
                    m_used += 4;
                    memcpy(m_buffer + m_used, cursor.bytes + 4, textLength);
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

        case 0x394:
            if (head.command == (dword)m_contentList)
            {
                m_used = 0;
                BuildWizard();
                BuildCommands();
            }
            return 0;

        case 0x396:
        {
            int recordIndex;
            memcpy(&recordIndex, cursor.ints, sizeof(recordIndex));
            if (head.command != (dword)m_contentList)
                return 0;
            DeleteActionRecord(recordIndex);
            return 0;
        }

        case 0x1F40:
        {
            memcpy(m_buffer + m_used, cursor.words, sizeof(dword));
            m_used += 4;
            memcpy(m_buffer + m_used, cursor.bytes + 4, 0x48);
            m_used += 0x48;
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

// ---------------------------------------------------------------------------
// UI builders
// ---------------------------------------------------------------------------

int ACTION_EDITOR::BuildMenu()
{
    if (m_hmenu > 0)
        m_api->DeleteEntity(m_hmenu);

    RECT_F menuRect;
    menuRect.left = 0.0f;
    menuRect.right = 1.0f;
    menuRect.top = 0.0f;
    menuRect.bottom = 0.025f;

    m_hmenu = m_api->CreateEntityDefault(g_menuWidgetType, 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_hmenu, 0xFFFFFFFF, g_menuFlagsFormat, 0x83);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_hmenu, 0xFFFFFFFF, g_menuRectFormat, 0x10, &menuRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_hmenu, 0xFFFFFFFF, g_menuCallbackFormat, m_id, m_api);

    wsprintfA(g_fileName, g_statusFormat, m_name);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_hmenu, 0xFFFFFFFF, g_statusStringFormat, strlen(g_fileName) + 1,
                                  g_fileName);

    for (int menuIndex = 0; menuIndex < 4; ++menuIndex)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_hmenu, 0xFFFFFFFF, g_menuStringFormat,
                                      strlen(g_menuStrings[menuIndex]) + 1, g_menuStrings[menuIndex]);
    }
    return 1;
}

long ACTION_EDITOR::BuildActionList(long oldHandle, RECT_F listRect, char *directory, char *fileFilter)
{
    if (oldHandle > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, oldHandle, 0);

    RECT_F localRect = listRect;
    long listHandle = m_api->CreateEntityDefault(g_actionListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, listHandle, m_id, g_actionListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, listHandle, m_id, g_actionListRectFormat, 0x10, &localRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, listHandle, m_id, g_actionListDirFormat, strlen(directory) + 1,
                                  directory);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, listHandle, m_id, g_actionListCallbackFormat, m_id, m_api);

    int extensionLength = strlen(fileFilter) - 1;
    char fileName[256];
    wsprintfA(fileName, g_searchPathFormat, directory, fileFilter);

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(fileName, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
        return (long)hFind;

    strcpy(fileName, findData.cFileName);
    fileName[strlen(fileName) - extensionLength] = 0;
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, listHandle, m_id, g_actionListItemFormat, strlen(fileName) + 1,
                                  fileName);

    while (FindNextFileA(hFind, &findData))
    {
        strcpy(fileName, findData.cFileName);
        fileName[strlen(fileName) - extensionLength] = 0;
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, listHandle, m_id, g_actionListItemNextFormat, strlen(fileName) + 1,
                                      fileName);
    }
    FindClose(hFind);
    return listHandle;
}

int ACTION_EDITOR::BuildEdit()
{
    unk_624 = 0;
    RECT_F editRect = m_actionListRect;
    m_nameEdit = m_api->CreateEntityDefault(g_nameEditWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_nameEdit, m_id, g_nameEditFlagsFormat, 2179);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_nameEdit, m_id, g_nameEditRectFormat, 0x10, &editRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38C, m_nameEdit, m_id, g_nameEditEnabledFormat, 1);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_nameEdit, m_id, g_nameEditCallbackFormat, m_id, m_api);
    return 1;
}

long ACTION_EDITOR::BuildActionContent(char *name)
{
    char fileName[256];
    RECT_F contentRect;
    HANDLE hFile;
    int fileSize;
    DWORD bytesRead;
    dword *usedSizePtr = &m_used;

    if (m_contentList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_contentList, 0);

    contentRect = m_contentListRect;
    m_contentList = m_api->CreateEntityDefault(g_contentListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_contentList, m_id, g_contentListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_contentList, m_id, g_contentListRectFormat, 0x10, &contentRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_contentList, m_id, g_contentListLabelFormat,
                                  strlen(g_contentListLabel) + 1, g_contentListLabelArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_contentList, m_id, g_contentListCallbackFormat, m_id, m_api);

    if (name)
    {
        wsprintfA(fileName, g_actionPathFormatRead, name);
        strcat(fileName, ".act");
        hFile = CreateFileA(fileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
            return m_contentList;
        fileSize = (int)GetFileSize(hFile, NULL);
        if (fileSize != -1)
        {
            if (fileSize > 0)
            {
                do
                {
                    ReadFile(hFile, usedSizePtr, 4, &bytesRead, NULL);
                    ReadFile(hFile, m_buffer, *usedSizePtr, &bytesRead, NULL);
                    fileSize += -4 - (int)*usedSizePtr;
                    char *formattedText = FormatAction();
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_contentItemFormat,
                                                  strlen(formattedText) + 1, formattedText);
                } while (fileSize > 0);
            }
            m_used = 0;
        }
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
        wsprintfA(fileName, g_actionPathFormatLoad, name);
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
                    ReadFile(hFile, &m_used, 4, &bytesRead, NULL);
                    ReadFile(hFile, m_buffer, m_used, &bytesRead, NULL);
                    remainingSize += -4 - (int)m_used;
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
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_wizardEdit, 0);

    RECT_F wizardRect = m_wizardRect;
    m_mode = 1;
    m_wizardEdit = m_api->CreateEntityDefault(g_wizardEditWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_wizardEdit, m_id, g_wizardEditFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_wizardEdit, m_id, g_wizardEditRectFormat, 0x10, &wizardRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_wizardEdit, m_id, g_wizardTitleFormat, strlen(g_wizardTitle) + 1,
                                  g_wizardTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_wizardEdit, m_id, g_wizardCallbackFormat, m_id, m_api);
    char *formattedText = FormatAction();
    return (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_wizardEdit, m_id, g_wizardTextFormat,
                                         strlen(formattedText) + 1, formattedText);
}

int ACTION_EDITOR::BuildCommands()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F commandsRect = m_rightListRect;
    m_mode = 0;
    m_rightList = m_api->CreateEntityDefault(g_commandsListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_commandsListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_commandsListRectFormat, 0x10, &commandsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_commandsListTitleFormat,
                                  strlen(g_commandsListTitle) + 1, g_commandsListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_commandsListCallbackFormat, m_id, m_api);

    dword addResult = 0;
    for (int commandIndex = 0; commandIndex < 13; ++commandIndex)
    {
        addResult = (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_commandsListItemFormat,
                                                  strlen(g_commands[commandIndex]) + 1, g_commands[commandIndex]);
    }
    return (int)addResult;
}

int ACTION_EDITOR::BuildObjects()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F objectsRect = m_rightListRect;
    m_mode = 1;
    m_rightList = m_api->CreateEntityDefault(g_objectsListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_objectsListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_objectsListRectFormat, 0x10, &objectsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_objectsListTitleFormat,
                                  strlen(g_objectsListTitle) + 1, g_objectsListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_objectsListCallbackFormat, m_id, m_api);

    for (int typeIndex = 0; typeIndex < 26; ++typeIndex)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_objectsListItemFormat,
                                      strlen(g_types[typeIndex].name) + 1, g_types[typeIndex].name);
    }
    char readyText[256];
    wsprintfA(readyText, g_actionReadyText);
    return (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_objectsReadyItemFormat,
                                         strlen(readyText) + 1, readyText);
}

int ACTION_EDITOR::BuildStates()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F statesRect = m_rightListRect;
    m_mode = 3;
    m_rightList = m_api->CreateEntityDefault(g_statesListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_statesListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_statesListRectFormat, 0x10, &statesRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_statesListTitleFormat,
                                  strlen(g_statesListTitle) + 1, g_statesListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_statesListCallbackFormat, m_id, m_api);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_statesNoItemFormat, strlen(g_statesNoLabel) + 1,
                                  g_statesNoLabelArg);
    return (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_statesYesItemFormat,
                                         strlen(g_statesYesLabel) + 1, g_statesYesLabelArg);
}

void ACTION_EDITOR::BuildItems()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F itemsRect = m_rightListRect;
    m_mode = 2;
    m_rightList = m_api->CreateEntityDefault(g_itemsListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_itemsListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_itemsListRectFormat, 0x10, &itemsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_itemsListTitleFormat, strlen(g_itemsListTitle) + 1,
                                  g_itemsListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_itemsListCallbackFormat, m_id, m_api);

    ACTION_IDF idf;
    if (idf.Open(g_itemsIdfPath))
    {
        for (int recordIndex = 0; recordIndex < idf.m_recordCount; ++recordIndex)
        {
            const char *fieldValue = idf.GetField(recordIndex, g_itemNameKey);
            if (fieldValue)
            {
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_itemsListItemFormat,
                                              strlen(fieldValue) + 1, fieldValue);
            }
        }
        idf.Close();
    }
}

void ACTION_EDITOR::BuildDialogs()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F dialogsRect = m_rightListRect;
    m_mode = 2;
    m_rightList = m_api->CreateEntityDefault(g_dialogsListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_dialogsListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_dialogsListRectFormat, 0x10, &dialogsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_dialogsListTitleFormat,
                                  strlen(g_dialogsListTitle) + 1, g_dialogsListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_dialogsListCallbackFormat, m_id, m_api);

    int folderOffset = FindFieldOffset(m_buffer, (int)m_used, 0);
    if (folderOffset >= 0)
    {
        char folderName[256];
        strcpy(folderName, m_buffer + folderOffset + 5);
        int extensionLength = strlen(g_dialogFilter) - 1;
        char fileName[256];
        wsprintfA(fileName, g_dialogPathFormat, folderName, g_dialogFilterArg);
        WIN32_FIND_DATAA findData;
        HANDLE hFind = FindFirstFileA(fileName, &findData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            strcpy(fileName, findData.cFileName);
            fileName[strlen(fileName) - extensionLength] = 0;
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_dialogsListItemFormat,
                                          strlen(fileName) + 1, fileName);
            while (FindNextFileA(hFind, &findData))
            {
                strcpy(fileName, findData.cFileName);
                fileName[strlen(fileName) - extensionLength] = 0;
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_dialogsListItemNextFormat,
                                              strlen(fileName) + 1, fileName);
            }
            FindClose(hFind);
        }
    }
}

void ACTION_EDITOR::BuildQuests()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F questsRect = m_rightListRect;
    m_mode = 2;
    m_rightList = m_api->CreateEntityDefault(g_questsListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_questsListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_questsListRectFormat, 0x10, &questsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_questsListTitleFormat,
                                  strlen(g_questsListTitle) + 1, g_questsListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_questsListCallbackFormat, m_id, m_api);

    if ((int)m_used >= 3 && (byte)m_buffer[1] == 0x0F)
    {
        int recordIndex = 0;
        char questFileName[256];
        strcpy(questFileName, m_buffer + 6);
        strcat(questFileName, ".ql");
        m_quest.SetDirectory(g_questsDir);
        m_quest.Open(questFileName);
        int recordCount = m_quest.ReadHeader();
        for (recordIndex = 0; recordIndex < recordCount; ++recordIndex)
        {
            const char *recordName = m_quest.GetRecordName(recordIndex);
            if (recordName)
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_questsListItemFormat,
                                              strlen(recordName) + 1, recordName);
        }
    }
}

void ACTION_EDITOR::BuildDialogNodes()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F nodesRect = m_rightListRect;
    m_mode = 2;
    m_rightList = m_api->CreateEntityDefault(g_dialogNodesListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_dialogNodesListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_dialogNodesListRectFormat, 0x10, &nodesRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_dialogNodesListTitleFormat,
                                  strlen(g_dialogNodesListTitle) + 1, g_dialogNodesListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_dialogNodesListCallbackFormat, m_id, m_api);

    int folderOffset = FindFieldOffset(m_buffer, (int)m_used, 0);
    if (folderOffset >= 0)
    {
        char folderName[256];
        strcpy(folderName, m_buffer + folderOffset + 5);
        int dialogFileOffset = FindFieldOffset(m_buffer, (int)m_used, 13);
        if (dialogFileOffset >= 0)
        {
            char dialogFile[256];
            strcpy(dialogFile, m_buffer + dialogFileOffset + 5);
            strcat(dialogFile, ".dlg");
            wsprintfA(g_fileName, g_dialogNodesPathFormat, folderName, dialogFile);
            HANDLE file = CreateFileA(g_fileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                      FILE_ATTRIBUTE_NORMAL, NULL);
            if (file != INVALID_HANDLE_VALUE)
            {
                int headerData[66];
                DWORD bytesRead;
                ReadFile(file, headerData, 0x108, &bytesRead, NULL);
                for (int nodeIndex = 0; nodeIndex < headerData[0]; ++nodeIndex)
                {
                    char recordData[0x894];
                    ReadFile(file, recordData, 0x894, &bytesRead, NULL);
                    char *nodeName = recordData + 4;
                    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_dialogNodesListItemFormat,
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
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F linksRect = m_rightListRect;
    m_mode = 2;
    m_rightList = m_api->CreateEntityDefault(g_dialogLinksListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_dialogLinksListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_dialogLinksListRectFormat, 0x10, &linksRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_dialogLinksListTitleFormat,
                                  strlen(g_dialogLinksListTitle) + 1, g_dialogLinksListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_dialogLinksListCallbackFormat, m_id, m_api);

    int folderOffset = FindFieldOffset(m_buffer, (int)m_used, 0);
    if (folderOffset >= 0)
    {
        char folderName[256];
        strcpy(folderName, m_buffer + folderOffset + 5);
        int dialogFileOffset = FindFieldOffset(m_buffer, (int)m_used, 13);
        if (dialogFileOffset >= 0)
        {
            char dialogFile[256];
            strcpy(dialogFile, m_buffer + dialogFileOffset + 5);
            strcat(dialogFile, ".dlg");
            int linkNameOffset = FindFieldOffset(m_buffer, (int)m_used, 21);
            if (linkNameOffset >= 0)
            {
                char linkName[256];
                strcpy(linkName, m_buffer + linkNameOffset + 5);
                wsprintfA(g_fileName, g_dialogLinksPathFormat, folderName, dialogFile);
                HANDLE file = CreateFileA(g_fileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                          FILE_ATTRIBUTE_NORMAL, NULL);
                if (file != INVALID_HANDLE_VALUE)
                {
                    int headerData[66];
                    DWORD bytesRead;
                    ReadFile(file, headerData, 0x108, &bytesRead, NULL);
                    for (int recordIndex = 0; recordIndex < headerData[0]; ++recordIndex)
                    {
                        char recordData[0x894];
                        ReadFile(file, recordData, 0x894, &bytesRead, NULL);
                        if (strcmp(recordData + 4, linkName) == 0)
                        {
                            for (int entryIndex = 0; entryIndex < (int)*(dword *)recordData; ++entryIndex)
                            {
                                char *entry = recordData + 0x50 + entryIndex * 108;
                                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id,
                                                              g_dialogLinksListItemFormat, strlen(entry) + 1, entry);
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
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F goodsRect = m_rightListRect;
    m_mode = 2;
    m_rightList = m_api->CreateEntityDefault(g_goodsListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_goodsListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_goodsListRectFormat, 0x10, &goodsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_goodsListTitleFormat, strlen(g_goodsListTitle) + 1,
                                  g_goodsListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_goodsListCallbackFormat, m_id, m_api);

    ACTION_IDF idf;
    if (idf.Open(g_goodsIdfPath))
    {
        for (int recordIndex = 0; recordIndex < idf.m_recordCount; ++recordIndex)
        {
            const char *fieldValue = idf.GetField(recordIndex, g_goodsNameKey);
            if (fieldValue)
            {
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_goodsListItemFormat,
                                              strlen(fieldValue) + 1, fieldValue);
            }
        }
        idf.Close();
    }
}

// ---------------------------------------------------------------------------
// Action file editing
// ---------------------------------------------------------------------------

char *ACTION_EDITOR::FormatAction()
{
    int remainingSize;
    int offset;
    int typeIndex;
    int formatIndex;
    dword textLength;
    ACTION_AREA_INFO areaInfo;
    char formatBuffer[256];

    wsprintfA(g_fileName, g_noCommandsText);
    remainingSize = (int)m_used;
    offset = 0;

    if (remainingSize > 0)
    {
        wsprintfA(g_fileName, g_commandNameFormat, g_commands[(byte)m_buffer[0]]);
        --remainingSize;
        offset = 1;
        if (remainingSize > 0)
        {
            wsprintfA(formatBuffer, g_actionTypeNameFormat, g_types[(byte)m_buffer[1]].name);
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
                        offset += 4;
                        memcpy(&areaInfo, m_buffer + offset, sizeof(areaInfo));
                        remainingSize -= 76;
                        offset += 72;
                        wsprintfA(formatBuffer, g_areaTextFormat, areaInfo.value, areaInfo.name);
                        strcat(g_fileName, formatBuffer);
                        break;
                    case 'l':
                    {
                        dword integerValue;
                        memcpy(&integerValue, m_buffer + offset, sizeof(integerValue));
                        wsprintfA(formatBuffer, g_integerFormat, integerValue);
                        strcat(g_fileName, formatBuffer);
                        remainingSize -= 4;
                        offset += 4;
                        break;
                    }
                    case 's':
                        if ((int)m_used > 7)
                        {
                            memcpy(&textLength, m_buffer + offset, sizeof(textLength));
                            offset += 4;
                            wsprintfA(formatBuffer, g_quotedStringFormat, m_buffer + offset);
                            strcat(g_fileName, formatBuffer);
                            remainingSize += -4 - (int)textLength;
                            offset += textLength;
                        }
                        break;
                }
                ++formatIndex;
            }
            if (remainingSize <= 0)
                break;
            typeIndex = (byte)m_buffer[offset];
            wsprintfA(formatBuffer, g_nextActionTypeFormat, g_types[typeIndex].name);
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
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);
    m_rightList = -1;
    if (m_wizardEdit > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_wizardEdit, 0);
    m_wizardEdit = -1;

    char fileName[260];
    wsprintfA(fileName, g_actionPathFormatSave, m_name);
    strcat(fileName, ".act");
    HANDLE file =
        CreateFileA(fileName, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return 0;

    DWORD written;
    SetFilePointer(file, 0, NULL, FILE_END);
    WriteFile(file, &m_used, 4, &written, NULL);
    WriteFile(file, m_buffer, m_used, &written, NULL);
    CloseHandle(file);

    if (m_contentList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_contentList, 0);
    m_contentList = BuildActionContent(m_name);
    return (int)m_contentList;
}

int ACTION_EDITOR::DeleteActionRecord(int recordIndex)
{
    char fileName[260];
    wsprintfA(fileName, g_actionPathFormatDelete, m_name);
    strcat(fileName, ".act");
    HANDLE file =
        CreateFileA(fileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return 0;

    DWORD fileSize = GetFileSize(file, NULL);
    if (fileSize == 0xFFFFFFFF)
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
    while ((int)fileSize > 0)
    {
        dword recordLength;
        memcpy(&recordLength, dataBuffer, sizeof(recordLength));
        if (currentIndex != recordIndex)
            WriteFile(outFile, dataBuffer, 4, &bytesRead, NULL);
        char *recordBody = dataBuffer + 4;
        if (currentIndex != recordIndex)
            WriteFile(outFile, recordBody, recordLength, &bytesRead, NULL);
        dataBuffer = recordBody + recordLength;
        fileSize = (DWORD)((int)fileSize + -4 - (int)recordLength);
        ++currentIndex;
    }
    CloseHandle(outFile);

    if (m_contentList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_contentList, 0);
    m_contentList = BuildActionContent(m_name);
    return (int)m_contentList;
}

long ACTION_EDITOR::CreateEdit(long oldHandle, RECT_F editRect)
{
    if (oldHandle > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, oldHandle, 0);
    long editHandle = m_api->CreateEntityDefault(g_fieldEditWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, editHandle, m_id, g_fieldEditFlagsFormat, 2179);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, editHandle, m_id, g_fieldEditRectFormat, 0x10, &editRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38C, editHandle, m_id, g_fieldEditEnabledFormat, 1);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, editHandle, m_id, g_fieldEditCallbackFormat, m_id, m_api);
    return editHandle;
}
