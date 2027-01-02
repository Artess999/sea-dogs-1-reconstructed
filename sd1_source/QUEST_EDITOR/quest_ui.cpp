#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "QUEST_EDITOR.h"

static void CopyBoundedText(char *destination, size_t capacity, const char *source)
{
    if (!destination || capacity == 0)
    {
        return;
    }
    if (!source)
    {
        destination[0] = 0;
        return;
    }
    size_t length = strlen(source);
    if (length >= capacity)
    {
        length = capacity - 1;
    }
    memcpy(destination, source, length);
    destination[length] = 0;
}

static void CopyBufferText(char *destination, size_t capacity, const char *source, int available)
{
    if (!destination || capacity == 0)
    {
        return;
    }
    if (!source || available <= 0)
    {
        destination[0] = 0;
        return;
    }
    size_t maxLength = (size_t)available;
    if (maxLength >= capacity)
    {
        maxLength = capacity - 1;
    }
    size_t length = 0;
    while (length < maxLength && source[length])
    {
        ++length;
    }
    memcpy(destination, source, length);
    destination[length] = 0;
}

static void AppendBoundedText(char *destination, size_t capacity, const char *source)
{
    if (!destination || capacity == 0 || !source)
    {
        return;
    }
    size_t used = strlen(destination);
    if (used >= capacity - 1)
    {
        return;
    }
    size_t available = capacity - 1 - used;
    size_t length = strlen(source);
    if (length > available)
    {
        length = available;
    }
    memcpy(destination + used, source, length);
    destination[used + length] = 0;
}

int QUEST_EDITOR::BuildMenu()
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

    _snprintf(g_textBuffer, sizeof(g_textBuffer), " [ %s ] ", m_name);
    g_textBuffer[sizeof(g_textBuffer) - 1] = 0;
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_hmenu, -1, "s", strlen(g_textBuffer) + 1,
                                  g_textBuffer);

    for (int menuIndex = 0; menuIndex < QUEST_EDITOR_MENU_COUNT; ++menuIndex)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_hmenu, -1, "s",
                                      strlen(g_menuStrings[menuIndex]) + 1, g_menuStrings[menuIndex]);
    }
    return 1;
}

long QUEST_EDITOR::BuildList(long oldHandle, RECT_F listRect, char *directory, char *fileFilter)
{
    if (oldHandle > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, oldHandle, 0);

    RECT_F localRect = listRect;
    long listHandle = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, listHandle, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, listHandle, m_id, "s", sizeof(RECT_F), &localRect);

    char path[MAX_PATH];
    wsprintfA(path, "%s\\%s", directory, fileFilter);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, listHandle, m_id, "s", strlen(path) + 1, path);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, listHandle, m_id, "ll", m_id, m_api);

    int extensionLength = strlen(fileFilter) - 1;
    char fileName[256];
    wsprintfA(fileName, "%s\\%s", directory, fileFilter);

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(fileName, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
        return (long)hFind;

    CopyBoundedText(fileName, sizeof(fileName), findData.cFileName);
    if ((int)strlen(fileName) >= extensionLength)
    {
        fileName[strlen(fileName) - extensionLength] = 0;
    }
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, listHandle, m_id, "s", strlen(fileName) + 1,
                                  fileName);

    while (FindNextFileA(hFind, &findData))
    {
        CopyBoundedText(fileName, sizeof(fileName), findData.cFileName);
        if ((int)strlen(fileName) >= extensionLength)
        {
            fileName[strlen(fileName) - extensionLength] = 0;
        }
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, listHandle, m_id, "s", strlen(fileName) + 1,
                                      fileName);
    }
    FindClose(hFind);
    return listHandle;
}

int QUEST_EDITOR::BuildEdit()
{
    unk_42A0 = 0;
    RECT_F editRect = m_leftPaneRect;
    m_nameEdit = m_api->CreateEntityDefault("ws_editstring", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_nameEdit, m_id, "l", 0x883);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_nameEdit, m_id, "s", sizeof(RECT_F), &editRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FONT, m_nameEdit, m_id, "l", 1);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_nameEdit, m_id, "ll", m_id, m_api);
    return 1;
}

long QUEST_EDITOR::BuildContent()
{
    if (m_contentList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_contentList, 0);

    RECT_F contentRect = m_contentListRect;
    m_contentList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_contentList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_contentList, m_id, "s", sizeof(RECT_F), &contentRect);

    char itemText[256];
    wsprintfA(itemText, "Quest Content: %s", g_record.name);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_contentList, m_id, "s", strlen(itemText) + 1,
                                  itemText);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_contentList, m_id, "ll", m_id, m_api);

    wsprintfA(itemText, "Quest Name: %s", g_record.name);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s", strlen(itemText) + 1,
                                  itemText);

    char *formattedContent = FormatContent();
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s",
                                  strlen(formattedContent) + 1, formattedContent);

    wsprintfA(itemText, "BEGIN: %s", g_record.begin);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s", strlen(itemText) + 1,
                                  itemText);

    wsprintfA(itemText, "COMPLETE: %s", g_record.complete);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s", strlen(itemText) + 1,
                                  itemText);

    wsprintfA(itemText, "< WRITE NEW QUEST >");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s", strlen(itemText) + 1,
                                  itemText);

    wsprintfA(itemText, "< UPDATE SELECTED QUEST >");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s", strlen(itemText) + 1,
                                  itemText);
    return m_contentList;
}

long QUEST_EDITOR::LoadContent(int recordIndex)
{
    if (m_contentList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_contentList, 0);

    RECT_F contentRect = m_contentListRect;
    m_contentList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_contentList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_contentList, m_id, "s", sizeof(RECT_F), &contentRect);

    char itemText[256];
    const char *recordName = g_questFile.GetRecordName(recordIndex);
    _snprintf(itemText, sizeof(itemText), "Quest Content: %s", recordName ? recordName : "");
    itemText[sizeof(itemText) - 1] = 0;
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_contentList, m_id, "s", strlen(itemText) + 1,
                                  itemText);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_contentList, m_id, "ll", m_id, m_api);

    int loaded = g_questFile.LoadRecord(g_questFile.GetIndex());
    g_record = g_questFile.m_record;
    if (loaded && g_questFile.m_data)
    {
        int recordSize = g_record.size;
        if (recordSize < 0)
        {
            recordSize = 0;
        }
        if (recordSize > (int)sizeof(m_buffer))
        {
            recordSize = (int)sizeof(m_buffer);
        }
        m_used = recordSize;
        if (m_used > 0)
        {
            memcpy(m_buffer, g_questFile.m_data, (size_t)m_used);
        }
        g_record.data = m_buffer;
    }
    else
    {
        m_used = 0;
    }

    wsprintfA(itemText, "Quest Name: %s", g_record.name);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s", strlen(itemText) + 1,
                                  itemText);

    char *formattedContent = FormatContent();
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s",
                                  strlen(formattedContent) + 1, formattedContent);

    wsprintfA(itemText, "BEGIN: %s", g_record.begin);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s", strlen(itemText) + 1,
                                  itemText);

    wsprintfA(itemText, "COMPLETE: %s", g_record.complete);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s", strlen(itemText) + 1,
                                  itemText);

    wsprintfA(itemText, "< WRITE NEW QUEST >");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s", strlen(itemText) + 1,
                                  itemText);

    wsprintfA(itemText, "< UPDATE SELECTED QUEST >");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_contentList, m_id, "s", strlen(itemText) + 1,
                                  itemText);
    return m_contentList;
}

int QUEST_EDITOR::BuildQuestTypes()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F typesRect = m_rightPaneRect;
    m_rightMode = 0;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &typesRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("Quest Type") + 1,
                                  "Quest Type");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    dword addResult = 0;
    for (int typeIndex = 0; typeIndex < (int)(QUEST_EDITOR_CONDITION_COUNT); ++typeIndex)
    {
        addResult = (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                                  strlen(g_questTypes[typeIndex]) + 1, g_questTypes[typeIndex]);
    }
    return (int)addResult;
}

int QUEST_EDITOR::BuildObjects()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F objectsRect = m_rightPaneRect;
    m_rightMode = 1;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &objectsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("Object") + 1, "Object");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    for (int typeIndex = 0; typeIndex < (int)(QUEST_EDITOR_QUEST_TYPE_COUNT); ++typeIndex)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                      strlen(g_types[typeIndex].name) + 1, g_types[typeIndex].name);
    }
    char conditionText[256];
    wsprintfA(conditionText, "Quest condition ready");
    return (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                         strlen(conditionText) + 1, conditionText);
}

char *QUEST_EDITOR::FormatContent()
{
    int remainingSize;
    int offset;
    int typeIndex;
    int formatIndex;
    dword textLength;
    AREA_INFO areaInfo;
    char formatBuffer[256];
    char fieldText[256];
    char areaName[AREA_INFO_NAME_CAPACITY + 1];

    wsprintfA(g_textBuffer, "No commands");
    int bufferSize = m_used;
    if (bufferSize < 0)
    {
        bufferSize = 0;
    }
    if (bufferSize > (int)sizeof(m_buffer))
    {
        bufferSize = (int)sizeof(m_buffer);
    }
    remainingSize = bufferSize;
    offset = 0;

    if (remainingSize > 0)
    {
        int commandIndex = (byte)m_buffer[0];
        if (commandIndex >= QUEST_EDITOR_CONDITION_COUNT)
        {
            return g_textBuffer;
        }
        wsprintfA(g_textBuffer, "%s ", g_questTypes[commandIndex]);
        --remainingSize;
        offset = 1;
        if (remainingSize > 0)
        {
            int typeTableIndex = (byte)m_buffer[1];
            if (typeTableIndex >= QUEST_EDITOR_QUEST_TYPE_COUNT)
            {
                return g_textBuffer;
            }
            wsprintfA(formatBuffer, "%s ", g_types[typeTableIndex].name);
            offset = 2;
            AppendBoundedText(g_textBuffer, sizeof(g_textBuffer), formatBuffer);
            --remainingSize;
        }
    }

    if (remainingSize <= 0 || offset > bufferSize)
    {
        return g_textBuffer;
    }
    typeIndex = (byte)m_buffer[1];
    if (typeIndex >= QUEST_EDITOR_QUEST_TYPE_COUNT)
    {
        return g_textBuffer;
    }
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
                        if (remainingSize < (int)(sizeof(dword) + sizeof(AREA_INFO))
                            || offset + (int)(sizeof(dword) + sizeof(AREA_INFO)) > bufferSize)
                        {
                            return g_textBuffer;
                        }
                        offset += sizeof(dword);
                        memcpy(&areaInfo, m_buffer + offset, sizeof(areaInfo));
                        remainingSize -= sizeof(dword) + sizeof(AREA_INFO);
                        offset += sizeof(areaInfo);
                        CopyBufferText(areaName, sizeof(areaName), areaInfo.name, (int)sizeof(areaInfo.name));
                        wsprintfA(formatBuffer, "A%d on %s", areaInfo.value, areaName);
                        AppendBoundedText(g_textBuffer, sizeof(g_textBuffer), formatBuffer);
                        break;
                    case 'l':
                        if (remainingSize < (int)sizeof(dword) || offset + (int)sizeof(dword) > bufferSize)
                        {
                            return g_textBuffer;
                        }
                        wsprintfA(formatBuffer, "%d ", ReadDword(offset));
                        AppendBoundedText(g_textBuffer, sizeof(g_textBuffer), formatBuffer);
                        remainingSize -= sizeof(dword);
                        offset += sizeof(dword);
                        break;
                    case 's':
                        if (remainingSize < (int)sizeof(dword) || offset + (int)sizeof(dword) > bufferSize)
                        {
                            return g_textBuffer;
                        }
                        textLength = ReadDword(offset);
                        offset += sizeof(dword);
                        if (textLength > (dword)(remainingSize - (int)sizeof(dword))
                            || textLength > (dword)(bufferSize - offset))
                        {
                            return g_textBuffer;
                        }
                        CopyBufferText(fieldText, sizeof(fieldText), m_buffer + offset, (int)textLength);
                        _snprintf(formatBuffer, sizeof(formatBuffer), "'%s' ", fieldText);
                        formatBuffer[sizeof(formatBuffer) - 1] = 0;
                        AppendBoundedText(g_textBuffer, sizeof(g_textBuffer), formatBuffer);
                        remainingSize -= (int)sizeof(dword) + (int)textLength;
                        offset += (int)textLength;
                        break;
                }
                ++formatIndex;
            }
            if (remainingSize <= 0 || offset >= bufferSize)
            {
                break;
            }
            typeIndex = (byte)m_buffer[offset];
            if (typeIndex >= QUEST_EDITOR_QUEST_TYPE_COUNT)
            {
                break;
            }
            wsprintfA(formatBuffer, "%s ", g_types[typeIndex].name);
            AppendBoundedText(g_textBuffer, sizeof(g_textBuffer), formatBuffer);
            --remainingSize;
            ++offset;
        } while (remainingSize > 0);
    }
    return g_textBuffer;
}

int QUEST_EDITOR::BuildWizard()
{
    if (m_wizardEdit > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_wizardEdit, 0);

    RECT_F wizardRect = m_wizardRect;
    m_rightMode = 1;
    m_wizardEdit = m_api->CreateEntityDefault("ws_editstring", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_wizardEdit, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_wizardEdit, m_id, "s", sizeof(RECT_F), &wizardRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_wizardEdit, m_id, "s", strlen("Quest Wizard") + 1,
                                  "Quest Wizard");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_wizardEdit, m_id, "ll", m_id, m_api);
    char *formattedContent = FormatContent();
    return (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_wizardEdit, m_id, "s",
                                         strlen(formattedContent) + 1, formattedContent);
}

void QUEST_EDITOR::BuildItems()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F itemsRect = m_rightPaneRect;
    m_rightMode = 2;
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

void QUEST_EDITOR::BuildDialogs()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F dialogsRect = m_rightPaneRect;
    m_rightMode = 2;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &dialogsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("DIALOGS") + 1,
                                  "DIALOGS");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    if (m_used >= 3 && m_buffer[1] == 0)
    {
        char folderName[256];
        int folderAvailable = m_used - 6;
        if (folderAvailable > (int)sizeof(m_buffer) - 6)
        {
            folderAvailable = (int)sizeof(m_buffer) - 6;
        }
        CopyBufferText(folderName, sizeof(folderName), m_buffer + 6, folderAvailable);
        int extensionLength = strlen("*.d") - 1;
        char fileName[256];
        wsprintfA(fileName, "RESOURCE\\DIALOGS\\%s_%s", folderName, "*.d");
        WIN32_FIND_DATAA findData;
        HANDLE hFind = FindFirstFileA(fileName, &findData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            CopyBoundedText(fileName, sizeof(fileName), findData.cFileName);
            if ((int)strlen(fileName) >= extensionLength)
            {
                fileName[strlen(fileName) - extensionLength] = 0;
            }
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen(fileName) + 1,
                                          fileName);
            while (FindNextFileA(hFind, &findData))
            {
                CopyBoundedText(fileName, sizeof(fileName), findData.cFileName);
                if ((int)strlen(fileName) >= extensionLength)
                {
                    fileName[strlen(fileName) - extensionLength] = 0;
                }
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                              strlen(fileName) + 1, fileName);
            }
            FindClose(hFind);
        }
    }
}

void QUEST_EDITOR::BuildGoods()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F goodsRect = m_rightPaneRect;
    m_rightMode = 2;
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

long QUEST_EDITOR::CreateEdit(long oldHandle, RECT_F editRect)
{
    if (oldHandle > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, oldHandle, 0);

    long editHandle = m_api->CreateEntityDefault("ws_editstring", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, editHandle, m_id, "l", 0x883);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, editHandle, m_id, "s", sizeof(RECT_F), &editRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FONT, editHandle, m_id, "l", 1);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, editHandle, m_id, "ll", m_id, m_api);
    return editHandle;
}

void QUEST_EDITOR::BuildQuests()
{
    if (m_recordList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_recordList, 0);

    RECT_F questsRect = m_recordListRect;
    m_rightMode = 0;
    m_recordList = m_api->CreateEntityDefault("ws_list", 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_recordList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_recordList, m_id, "s", sizeof(RECT_F), &questsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_recordList, m_id, "s", strlen("Quests") + 1,
                                  "Quests");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_recordList, m_id, "ll", m_id, m_api);

    for (int recordIndex = 0; recordIndex < g_questFile.ReadHeader(); ++recordIndex)
    {
        const char *recordName = g_questFile.GetRecordName(recordIndex);
        if (recordName)
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_recordList, m_id, "s",
                                          strlen(recordName) + 1, recordName);
        else
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_recordList, m_id, "s",
                                          strlen("quest_read_error") + 1, "quest_read_error");
    }
}

int QUEST_EDITOR::BuildRanks()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);

    RECT_F ranksRect = m_rightPaneRect;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &ranksRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("Ranks") + 1, "Ranks");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    char rankText[256];
    for (int rankIndex = 0; rankIndex < (int)(QUEST_EDITOR_RANK_COUNT); ++rankIndex)
    {
        wsprintfA(rankText, "%s", g_ranks[rankIndex]);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen(rankText) + 1,
                                      rankText);
    }
    return 1;
}
