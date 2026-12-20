#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "QUEST_EDITOR.h"

int QUEST_EDITOR::BuildMenu()
{
    if (m_hmenu > 0)
        m_api->DeleteEntity(m_hmenu);

    RECT_F menuRect;
    menuRect.left = 0.0f;
    menuRect.right = 1.0f;
    menuRect.top = 0.0f;
    menuRect.bottom = 0.025f;

    m_hmenu = m_api->CreateEntityDefault(g_menuWidgetType, 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_hmenu, (dword)-1, g_menuFlagsFormat, 0x83);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_hmenu, (dword)-1, g_menuRectFormat, 0x10, &menuRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_hmenu, (dword)-1, g_menuCallbackFormat, m_id, m_api);

    wsprintfA(g_textBuffer, g_statusFormat, m_name);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_hmenu, (dword)-1, g_statusStringFormat, strlen(g_textBuffer) + 1,
                                  g_textBuffer);

    for (int menuIndex = 0; menuIndex < 4; ++menuIndex)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_hmenu, (dword)-1, g_menuStringFormat,
                                      strlen(g_menuStrings[menuIndex]) + 1, g_menuStrings[menuIndex]);
    }
    return 1;
}

long QUEST_EDITOR::BuildList(long oldHandle, RECT_F listRect, char *directory, char *fileFilter)
{
    if (oldHandle > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, oldHandle, 0);

    RECT_F localRect = listRect;
    long listHandle = m_api->CreateEntityDefault(g_fileListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, listHandle, m_id, g_fileListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, listHandle, m_id, g_fileListRectFormat, 0x10, &localRect);

    char path[260];
    wsprintfA(path, g_searchPathFormat, directory, fileFilter);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, listHandle, m_id, g_fileListDirFormat, strlen(path) + 1, path);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, listHandle, m_id, g_fileListCallbackFormat, m_id, m_api);

    int extensionLength = strlen(fileFilter) - 1;
    char fileName[256];
    wsprintfA(fileName, g_searchFilePatternFormat, directory, fileFilter);

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(fileName, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
        return (long)hFind;

    strcpy(fileName, findData.cFileName);
    fileName[strlen(fileName) - extensionLength] = 0;
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, listHandle, m_id, g_fileListItemFormat, strlen(fileName) + 1, fileName);

    while (FindNextFileA(hFind, &findData))
    {
        strcpy(fileName, findData.cFileName);
        fileName[strlen(fileName) - extensionLength] = 0;
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, listHandle, m_id, g_fileListItemNextFormat, strlen(fileName) + 1,
                                      fileName);
    }
    FindClose(hFind);
    return listHandle;
}

int QUEST_EDITOR::BuildEdit()
{
    unk_42A0 = 0;
    RECT_F editRect = m_leftPaneRect;
    m_nameEdit = m_api->CreateEntityDefault(g_nameEditWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_nameEdit, m_id, g_nameEditFlagsFormat, 0x883);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_nameEdit, m_id, g_nameEditRectFormat, 0x10, &editRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38C, m_nameEdit, m_id, g_nameEditEnabledFormat, 1);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_nameEdit, m_id, g_nameEditCallbackFormat, m_id, m_api);
    return 1;
}

long QUEST_EDITOR::BuildContent()
{
    if (m_contentList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_contentList, 0);

    RECT_F contentRect = m_contentListRect;
    m_contentList = m_api->CreateEntityDefault(g_contentListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_contentList, m_id, g_contentListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_contentList, m_id, g_contentListRectFormat, 0x10, &contentRect);

    char itemText[256];
    wsprintfA(itemText, g_questContentFormat, g_record.name);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_contentList, m_id, g_contentListTitleFormat, strlen(itemText) + 1,
                                  itemText);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_contentList, m_id, g_contentListCallbackFormat, m_id, m_api);

    wsprintfA(itemText, g_questNameFormat, g_record.name);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_questNameItemFormat, strlen(itemText) + 1,
                                  itemText);

    char *formattedContent = FormatContent();
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_contentFormattedItemFormat,
                                  strlen(formattedContent) + 1, formattedContent);

    wsprintfA(itemText, g_questBeginFormat, g_record.begin);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_questBeginItemFormat, strlen(itemText) + 1,
                                  itemText);

    wsprintfA(itemText, g_questCompleteFormat, g_record.complete);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_questCompleteItemFormat, strlen(itemText) + 1,
                                  itemText);

    wsprintfA(itemText, g_writeNewQuestText);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_writeNewQuestItemFormat, strlen(itemText) + 1,
                                  itemText);

    wsprintfA(itemText, g_updateSelectedQuestText);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_updateSelectedQuestItemFormat,
                                  strlen(itemText) + 1, itemText);
    return m_contentList;
}

long QUEST_EDITOR::LoadContent(int recordIndex)
{
    if (m_contentList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_contentList, 0);

    RECT_F contentRect = m_contentListRect;
    m_contentList = m_api->CreateEntityDefault(g_loadedContentListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_contentList, m_id, g_loadedContentListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_contentList, m_id, g_loadedContentListRectFormat, 0x10, &contentRect);

    char itemText[256];
    wsprintfA(itemText, g_loadedQuestContentFormat, g_questFile.GetRecordName(recordIndex));
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_contentList, m_id, g_loadedContentListTitleFormat,
                                  strlen(itemText) + 1, itemText);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_contentList, m_id, g_loadedContentListCallbackFormat, m_id, m_api);

    g_questFile.LoadRecord(g_questFile.GetIndex());
    g_record = g_questFile.m_record;
    m_used = g_questFile.m_record.size;
    memcpy(m_buffer, g_questFile.m_data, m_used);

    wsprintfA(itemText, g_loadedQuestNameFormat, g_record.name);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_loadedQuestNameItemFormat, strlen(itemText) + 1,
                                  itemText);

    char *formattedContent = FormatContent();
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_loadedContentItemFormat,
                                  strlen(formattedContent) + 1, formattedContent);

    wsprintfA(itemText, g_loadedQuestBeginFormat, g_record.begin);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_loadedQuestBeginItemFormat, strlen(itemText) + 1,
                                  itemText);

    wsprintfA(itemText, g_loadedQuestCompleteFormat, g_record.complete);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_loadedQuestCompleteItemFormat,
                                  strlen(itemText) + 1, itemText);

    wsprintfA(itemText, g_loadedWriteNewQuestText);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_loadedWriteNewQuestItemFormat,
                                  strlen(itemText) + 1, itemText);

    wsprintfA(itemText, g_loadedUpdateSelectedQuestText);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_contentList, m_id, g_loadedUpdateSelectedQuestItemFormat,
                                  strlen(itemText) + 1, itemText);
    return m_contentList;
}

int QUEST_EDITOR::BuildQuestTypes()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F typesRect = m_rightPaneRect;
    m_rightMode = 0;
    m_rightList = m_api->CreateEntityDefault(g_questTypesListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_questTypesListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_questTypesListRectFormat, 0x10, &typesRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_questTypesListTitleFormat,
                                  strlen(g_questTypesListTitle) + 1, g_questTypesListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_questTypesListCallbackFormat, m_id, m_api);

    dword addResult = 0;
    for (int typeIndex = 0; typeIndex < 5; ++typeIndex)
    {
        addResult = (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_questTypesListItemFormat,
                                                  strlen(g_questTypes[typeIndex]) + 1, g_questTypes[typeIndex]);
    }
    return (int)addResult;
}

int QUEST_EDITOR::BuildObjects()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F objectsRect = m_rightPaneRect;
    m_rightMode = 1;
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
    char conditionText[256];
    wsprintfA(conditionText, g_questConditionReadyText);
    return (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_objectsReadyItemFormat,
                                         strlen(conditionText) + 1, conditionText);
}

char *QUEST_EDITOR::FormatContent()
{
    int remainingSize;
    int offset;
    int typeIndex;
    int formatIndex;
    dword textLength;
    QUEST_AREA_INFO areaInfo;
    char formatBuffer[256];

    wsprintfA(g_textBuffer, g_noCommandsText);
    remainingSize = (int)m_used;
    offset = 0;

    if (remainingSize > 0)
    {
        wsprintfA(g_textBuffer, g_questTypeNameFormat, g_questTypes[(byte)m_buffer[0]]);
        --remainingSize;
        offset = 1;
        if (remainingSize > 0)
        {
            wsprintfA(formatBuffer, g_fieldTypeNameFormat, g_types[(byte)m_buffer[1]].name);
            offset = 2;
            strcat(g_textBuffer, formatBuffer);
            --remainingSize;
        }
    }

    if (remainingSize > 0)
    {
        typeIndex = (byte)m_buffer[1];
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
                        strcat(g_textBuffer, formatBuffer);
                        break;
                    case 'l':
                        wsprintfA(formatBuffer, g_integerFormat, ReadDword(offset));
                        strcat(g_textBuffer, formatBuffer);
                        offset += 4;
                        remainingSize -= 4;
                        break;
                    case 's':
                        if ((int)m_used > 7)
                        {
                            textLength = ReadDword(offset);
                            offset += 4;
                            wsprintfA(formatBuffer, g_quotedStringFormat, m_buffer + offset);
                            strcat(g_textBuffer, formatBuffer);
                            offset += textLength;
                            remainingSize += -4 - (int)textLength;
                        }
                        break;
                }
                ++formatIndex;
            }
            if (remainingSize <= 0)
                break;
            typeIndex = (byte)m_buffer[offset];
            wsprintfA(formatBuffer, g_nextTypeFormat, g_types[typeIndex].name);
            strcat(g_textBuffer, formatBuffer);
            ++offset;
            --remainingSize;
        } while (remainingSize > 0);
    }
    return g_textBuffer;
}

int QUEST_EDITOR::BuildWizard()
{
    if (m_wizardEdit > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_wizardEdit, 0);

    RECT_F wizardRect = m_wizardRect;
    m_rightMode = 1;
    m_wizardEdit = m_api->CreateEntityDefault(g_wizardEditWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_wizardEdit, m_id, g_wizardEditFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_wizardEdit, m_id, g_wizardEditRectFormat, 0x10, &wizardRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_wizardEdit, m_id, g_wizardTitleFormat, strlen(g_wizardTitle) + 1,
                                  g_wizardTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_wizardEdit, m_id, g_wizardCallbackFormat, m_id, m_api);
    char *formattedContent = FormatContent();
    return (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_wizardEdit, m_id, g_wizardTextFormat,
                                         strlen(formattedContent) + 1, formattedContent);
}

void QUEST_EDITOR::BuildItems()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F itemsRect = m_rightPaneRect;
    m_rightMode = 2;
    m_rightList = m_api->CreateEntityDefault(g_itemsListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_itemsListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_itemsListRectFormat, 0x10, &itemsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_itemsListTitleFormat, strlen(g_itemsListTitle) + 1,
                                  g_itemsListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_itemsListCallbackFormat, m_id, m_api);

    QUEST_IDF idf;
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

void QUEST_EDITOR::BuildDialogs()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F dialogsRect = m_rightPaneRect;
    m_rightMode = 2;
    m_rightList = m_api->CreateEntityDefault(g_dialogsListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_dialogsListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_dialogsListRectFormat, 0x10, &dialogsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_dialogsListTitleFormat,
                                  strlen(g_dialogsListTitle) + 1, g_dialogsListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_dialogsListCallbackFormat, m_id, m_api);

    if ((int)m_used >= 3 && m_buffer[1] == 0)
    {
        char folderName[256];
        strcpy(folderName, m_buffer + 6);
        int extensionLength = strlen(g_dialogFilter) - 1;
        char fileName[256];
        wsprintfA(fileName, g_dialogPathFormat, folderName, g_dialogFileFilterArg);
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

void QUEST_EDITOR::BuildGoods()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F goodsRect = m_rightPaneRect;
    m_rightMode = 2;
    m_rightList = m_api->CreateEntityDefault(g_goodsListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_goodsListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_goodsListRectFormat, 0x10, &goodsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_goodsListTitleFormat, strlen(g_goodsListTitle) + 1,
                                  g_goodsListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_goodsListCallbackFormat, m_id, m_api);

    QUEST_IDF idf;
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

long QUEST_EDITOR::CreateEdit(long oldHandle, RECT_F editRect)
{
    if (oldHandle > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, oldHandle, 0);

    long editHandle = m_api->CreateEntityDefault(g_fieldEditWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, editHandle, m_id, g_fieldEditFlagsFormat, 0x883);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, editHandle, m_id, g_fieldEditRectFormat, 0x10, &editRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38C, editHandle, m_id, g_fieldEditEnabledFormat, 1);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, editHandle, m_id, g_fieldEditCallbackFormat, m_id, m_api);
    return editHandle;
}

void QUEST_EDITOR::BuildQuests()
{
    if (m_recordList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_recordList, 0);

    RECT_F questsRect = m_recordListRect;
    m_rightMode = 0;
    m_recordList = m_api->CreateEntityDefault(g_recordsListWidgetType, 0x200, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_recordList, m_id, g_recordsListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_recordList, m_id, g_recordsListRectFormat, 0x10, &questsRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_recordList, m_id, g_recordsListTitleFormat,
                                  strlen(g_recordsListTitle) + 1, g_recordsListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_recordList, m_id, g_recordsListCallbackFormat, m_id, m_api);

    for (int recordIndex = 0; recordIndex < g_questFile.ReadHeader(); ++recordIndex)
    {
        const char *recordName = g_questFile.GetRecordName(recordIndex);
        if (recordName)
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_recordList, m_id, g_recordsListItemFormat,
                                          strlen(recordName) + 1, recordName);
        else
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_recordList, m_id, g_questReadErrorItemFormat,
                                          strlen(g_questReadError) + 1, g_questReadErrorArg);
    }
}

int QUEST_EDITOR::BuildRanks()
{
    if (m_rightList > 0)
        VAPI_SEND_COMMAND_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F ranksRect = m_rightPaneRect;
    m_rightMode = 3;
    m_rightList = m_api->CreateEntityDefault(g_ranksListWidgetType, 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x385, m_rightList, m_id, g_ranksListFlagsFormat, 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x387, m_rightList, m_id, g_ranksListRectFormat, 0x10, &ranksRect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x388, m_rightList, m_id, g_ranksListTitleFormat, strlen(g_ranksListTitle) + 1,
                                  g_ranksListTitleArg);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38A, m_rightList, m_id, g_ranksListCallbackFormat, m_id, m_api);

    char rankText[256];
    for (int rankIndex = 0; rankIndex < 7; ++rankIndex)
    {
        wsprintfA(rankText, g_rankTextFormat, g_ranks[rankIndex]);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x38B, m_rightList, m_id, g_ranksListItemFormat, strlen(rankText) + 1,
                                      rankText);
    }
    return 1;
}
