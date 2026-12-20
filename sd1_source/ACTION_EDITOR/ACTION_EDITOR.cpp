#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "ACTION_EDITOR.h"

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
    long size[2];

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_0C = 1;
    m_api->v30(2);

    m_extra = (void *)m_api->v60(-1);
    if (!m_extra)
        return 0;

    m_selectedType = (dword)-1;
    m_hmenu = -1;
    m_nameEdit = -1;
    m_wizardEdit = -1;

    g_widget = (WIDGET_OBJECT *)m_api->v13(0);
    if (!g_widget)
        return 0;

    m_fontHeight = g_widget->fontHeight;
    m_api->v29(size);
    m_lineHeight = ((float)m_fontHeight * 2.0f) / size[1];
    strcpy(m_name, aNone);
    BuildMenu();

    m_rect0.left = 0.0f;
    m_rect0.right = 0.25f;
    m_rect0.bottom = 1.0 - m_lineHeight * 2.0;
    m_rect0.top = m_lineHeight;
    m_628 = 0;
    m_actionList = -1;
    m_actionList = BuildActionList(m_actionList, m_rect0, aResourceAction, aAct);

    m_rect1 = m_rect0;
    m_rect1.left = m_rect0.right;
    m_rect1.right = 0.75f;
    m_contentList = -1;
    m_contentList = BuildActionContent(NULL);

    m_rect2 = m_rect0;
    m_rect2.left = m_rect1.right;
    m_rect2.right = 1.0f;

    m_rect3 = m_rect1;
    m_rect3.left = 0.0f;
    m_rect3.right = 1.0f;
    m_rect3.bottom = 1.0f;
    m_rect3.top = 1.0 - m_lineHeight * 2.0;

    m_rightList = -1;
    memset(m_buffer, 0, sizeof(m_buffer));
    m_used = 0;
    BuildCommands();
    return 1;
}

dword ACTION_EDITOR::Realize(dword delta)
{
    m_building = 0;
    return 0;
}

dword ACTION_EDITOR::f5(dword msg, dword wparam, dword lparam)
{
    if (msg == 0x100 && wparam == 0x1B)
        (VAPI_EVENT_OF(m_extra))(m_extra, 0x391, 3, m_04, 0);
    return 0;
}

dword ACTION_EDITOR::ProcessMessage(MESSAGE *message)
{
    if (m_building || !message)
        return 0;

    MESSAGE_HEAD head = message->head;
    ACTION_EDITOR_MESSAGE_CURSOR cursor;
    cursor.words = &message->reserved;

    switch ((int)head.type)
    {
        case 0x38D:
        {
            int reserved = *cursor.ints;
            cursor.bytes += 8;
            (VAPI_EVENT_OF(m_extra))(m_extra, 0x20, 2, m_04, 0);
            (VAPI_EVENT_OF(m_api))(m_api, 0x20, 0, m_04, 0);

            if (head.command == (dword)m_actionList)
            {
                strcpy(m_name, cursor.text + 4);
                BuildMenu();
                BuildActionContent(m_name);
                return 0;
            }

            if (head.command == (dword)m_contentList)
            {
                LoadActionRecord(m_name, (int)reserved);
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
                        m_buffer[m_used++] = (byte)reserved;
                        BuildWizard();
                        break;

                    case 1:
                        m_fieldIndex = 0;
                        if (reserved >= 26)
                        {
                            SaveAction();
                            return 0;
                        }
                        m_selectedType = reserved;
                        m_buffer[m_used++] = (byte)reserved;
                        BuildWizard();
                        m_building = 1;
                        switch (reserved)
                        {
                            case 22:
                                m_mode = 3;
                                BuildStates();
                                break;
                            case 8:
                            case 12:
                            case 20:
                                m_mode = 4;
                                m_rightList = CreateEdit(m_rightList, m_rect2);
                                break;
                            case 1:
                            case 16:
                            case 18:
                                m_mode = 6;
                                m_rightList = CreateEdit(m_rightList, m_rect2);
                                break;
                            case 7:
                                m_mode = 5;
                                if (m_rightList > 0)
                                    VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);
                                m_rightList = m_api->v35(aAddressMaker, 0x200, 0);
                                (VAPI_EVENT_OF(m_api))(m_api, 0x0E, m_rightList, m_04, g_fmtL_062c, m_04);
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
                                m_rightList = BuildActionList(m_rightList, m_rect2, g_resources[reserved].dir,
                                                              g_resources[reserved].filter);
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
                        memcpy(m_buffer + m_used, &reserved, sizeof(reserved));
                        m_used += 4;
                        BuildWizard();
                        {
                            char *format = g_types[m_selectedType].format;
                            if (++m_fieldIndex >= (int)strlen(format))
                                BuildObjects();
                        }
                        break;

                    case 2:
                    {
                        dword len = *cursor.words;
                        memcpy(m_buffer + m_used, &len, sizeof(len));
                        m_used += 4;
                        memcpy(m_buffer + m_used, cursor.bytes + 4, len);
                        m_used += len;
                        BuildWizard();
                        char *format = g_types[m_selectedType].format;
                        if (++m_fieldIndex >= (int)strlen(format))
                            BuildObjects();
                        else if (format[m_fieldIndex] == 'l')
                        {
                            m_mode = 4;
                            m_rightList = CreateEdit(m_rightList, m_rect2);
                        }
                        break;
                    }
                }
            }

            if (head.command == (dword)m_hmenu)
            {
                if (reserved == 3)
                {
                    BuildEdit();
                    return 0;
                }
                if (reserved == 4)
                {
                    (VAPI_EVENT_OF(m_extra))(m_extra, 0x391, 3, m_04, 0);
                    return 0;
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
                char FileName[260];
                wsprintfA(FileName, aResourceAction_1, m_name);
                HANDLE h = CreateFileA(FileName, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS,
                                       FILE_ATTRIBUTE_NORMAL, NULL);
                if (h != INVALID_HANDLE_VALUE)
                {
                    CloseHandle(h);
                    strcpy(m_name, m_name);
                    BuildMenu();
                }
                BuildActionContent(m_name);
                BuildMenu();
                m_actionList = BuildActionList(m_actionList, m_rect0, aResourceAction_2, aAct_0);
                VAPI_CMD_OF(m_api)(m_api, 12, 0, m_nameEdit, 0);
            }

            if (head.command == (dword)m_rightList)
            {
                switch (m_mode)
                {
                    case 4:
                    {
                        cursor.bytes += 4;
                        int value = atol(cursor.text);
                        memcpy(m_buffer + m_used, &value, sizeof(value));
                        m_used += 4;
                        break;
                    }
                    case 6:
                    {
                        dword len = *cursor.words;
                        memcpy(m_buffer + m_used, &len, sizeof(len));
                        m_used += 4;
                        memcpy(m_buffer + m_used, cursor.bytes + 4, len);
                        m_used += len;
                        BuildWizard();
                        int formatLen = (int)strlen(g_types[m_selectedType].format);
                        int fieldIdx = ++m_fieldIndex;
                        if (fieldIdx >= formatLen)
                            BuildObjects();
                        return 0;
                    }
                    default:
                        return 0;
                }
                break;
            }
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
            if (head.command == (dword)m_contentList)
                DeleteActionRecord((int)*cursor.words);
            return 0;

        case 0x1F40:
            memcpy(m_buffer + m_used, cursor.words, sizeof(dword));
            m_used += 4;
            memcpy(m_buffer + m_used, cursor.bytes + 4, 0x48);
            m_used += 0x48;
            break;
    }

    BuildWizard();
    char *format = g_types[m_selectedType].format;
    if (++m_fieldIndex >= (int)strlen(format))
        BuildObjects();
    return 0;
}

dword ACTION_EDITOR::f4(dword a, dword b)
{
    return 0;
}

// ---------------------------------------------------------------------------
// UI builders
// ---------------------------------------------------------------------------

int ACTION_EDITOR::BuildMenu()
{
    if (m_hmenu > 0)
        m_api->v37(m_hmenu);

    RECT_F rect;
    rect.left = 0.0f;
    rect.right = 1.0f;
    rect.top = 0.0f;
    rect.bottom = 0.025f;

    m_hmenu = m_api->v35(aWsHmenu, 0x41, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_hmenu, (dword)-1, g_fmtL_063c, 0x83);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_hmenu, (dword)-1, aS, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_hmenu, (dword)-1, aLl, m_04, m_api);

    wsprintfA(g_fileName, aS_0, m_name);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_hmenu, (dword)-1, aS_1, strlen(g_fileName) + 1, g_fileName);

    for (int i = 0; i < 4; ++i)
    {
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_hmenu, (dword)-1, aS_2, strlen(g_menuStrings[i]) + 1, g_menuStrings[i]);
    }
    return 1;
}

long ACTION_EDITOR::BuildActionList(long old, RECT_F rect, char *dir, char *filter)
{
    if (old > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, old, 0);

    RECT_F local = rect;
    long list = m_api->v35(aWsList, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, list, m_04, g_fmtL_0664, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, list, m_04, aS_3, 0x10, &local);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, list, m_04, aS_4, strlen(dir) + 1, dir);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, list, m_04, aLl_0, m_04, m_api);

    int trim = strlen(filter) - 1;
    char FileName[256];
    wsprintfA(FileName, aSS, dir, filter);

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(FileName, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
        return (long)hFind;

    strcpy(FileName, findData.cFileName);
    FileName[strlen(FileName) - trim] = 0;
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, list, m_04, aS_5, strlen(FileName) + 1, FileName);

    while (FindNextFileA(hFind, &findData))
    {
        strcpy(FileName, findData.cFileName);
        FileName[strlen(FileName) - trim] = 0;
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, list, m_04, aS_6, strlen(FileName) + 1, FileName);
    }
    FindClose(hFind);
    return list;
}

int ACTION_EDITOR::BuildEdit()
{
    m_624 = 0;
    RECT_F rect = m_rect0;
    m_nameEdit = m_api->v35(aWsEditstring, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_nameEdit, m_04, g_fmtL_0694, 2179);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_nameEdit, m_04, aS_17, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38C, m_nameEdit, m_04, g_fmtL_069c, 1);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_nameEdit, m_04, aLl_3, m_04, m_api);
    return 1;
}

long ACTION_EDITOR::BuildActionContent(char *name)
{
    char FileName[256];
    RECT_F rect;
    HANDLE hFile;
    int fileSize;
    DWORD bytesRead;
    dword *used = &m_used;

    if (m_contentList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_contentList, 0);

    rect = m_rect1;
    m_contentList = m_api->v35(aWsList_0, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_contentList, m_04, g_fmtL_06c0, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_contentList, m_04, aS_7, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_contentList, m_04, aS_8, strlen(aActionFileCont) + 1, aActionFileCont_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_contentList, m_04, aLl_1, m_04, m_api);

    if (name)
    {
        wsprintfA(FileName, aResourceAction_0, name);
        strcat(FileName, ".act");
        hFile = CreateFileA(FileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
            return m_contentList;
        fileSize = (int)GetFileSize(hFile, NULL);
        if (fileSize != -1)
        {
            if (fileSize > 0)
            {
                do
                {
                    ReadFile(hFile, used, 4, &bytesRead, NULL);
                    ReadFile(hFile, m_buffer, *used, &bytesRead, NULL);
                    fileSize += -4 - (int)*used;
                    char *text = FormatAction();
                    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, g_fmtS_contentItem, strlen(text) + 1,
                                           text);
                } while (fileSize > 0);
            }
            m_used = 0;
        }
        CloseHandle(hFile);
    }
    return m_contentList;
}

void ACTION_EDITOR::LoadActionRecord(char *name, int index)
{
    char FileName[256];
    HANDLE hFile;
    DWORD bytesRead;
    int size;
    int current = 0;
    dword *used = &m_used;

    if (name)
    {
        wsprintfA(FileName, aResourceAction_3, name);
        strcat(FileName, ".act");
        hFile = CreateFileA(FileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile != INVALID_HANDLE_VALUE)
        {
            size = (int)GetFileSize(hFile, NULL);
            if (size != -1)
            {
                if (size > 0)
                {
                    while (1)
                    {
                        ReadFile(hFile, used, 4, &bytesRead, NULL);
                        ReadFile(hFile, m_buffer, *used, &bytesRead, NULL);
                        size += -4 - (int)*used;
                        if (current == index)
                            break;
                        ++current;
                        if (size <= 0)
                        {
                            m_used = 0;
                            break;
                        }
                    }
                }
                else
                {
                    m_used = 0;
                }
            }
            CloseHandle(hFile);
        }
    }
}

int ACTION_EDITOR::BuildWizard()
{
    if (m_wizardEdit > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_wizardEdit, 0);

    RECT_F rect = m_rect3;
    m_mode = 1;
    m_wizardEdit = m_api->v35(aWsEditstring_0, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_wizardEdit, m_04, g_fmtL_07e8, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_wizardEdit, m_04, aS_22, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_wizardEdit, m_04, aS_23, strlen(aActionWizard) + 1, aActionWizard_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_wizardEdit, m_04, aLl_5, m_04, m_api);
    char *text = FormatAction();
    return (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_wizardEdit, m_04, aS_24, strlen(text) + 1, text);
}

int ACTION_EDITOR::BuildCommands()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect2;
    m_mode = 0;
    m_rightList = m_api->v35(aWsList_1, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_fmtL_073c, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_9, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_10, strlen(aCommands) + 1, aCommands_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_2, m_04, m_api);

    dword result = 0;
    for (int i = 0; i < 13; ++i)
    {
        result =
            (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_11, strlen(g_commands[i]) + 1, g_commands[i]);
    }
    return (int)result;
}

int ACTION_EDITOR::BuildObjects()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect2;
    m_mode = 1;
    m_rightList = m_api->v35(aWsList_2, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_fmtL_0770, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_18, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_19, strlen(aObject) + 1, aObject_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_4, m_04, m_api);

    for (int i = 0; i < 26; ++i)
    {
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_20, strlen(g_types[i].name) + 1, g_types[i].name);
    }
    char text[256];
    wsprintfA(text, aActionIsReady);
    return (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_21, strlen(text) + 1, text);
}

int ACTION_EDITOR::BuildStates()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect2;
    m_mode = 3;
    m_rightList = m_api->v35(aWsList_3, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_fmtL_0824, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_25, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_26, strlen(aStates) + 1, aStates_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_6, m_04, m_api);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_47, strlen(aNo_0) + 1, aNo);
    return (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_48, strlen(aYes_0) + 1, aYes);
}

void ACTION_EDITOR::BuildItems()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect2;
    m_mode = 2;
    m_rightList = m_api->v35(aWsList_4, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_fmtL_0864, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_27, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_28, strlen(aItems) + 1, aItems_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_7, m_04, m_api);

    ACTION_IDF idf;
    if (idf.Open(aResourceWorlds))
    {
        for (int i = 0; i < idf.m_recordCount; ++i)
        {
            const char *value = idf.GetField(i, String1);
            if (value)
            {
                (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_29, strlen(value) + 1, value);
            }
        }
        idf.Close();
    }
}

void ACTION_EDITOR::BuildDialogs()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect2;
    m_mode = 2;
    m_rightList = m_api->v35(aWsList_5, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_fmtL_08b4, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_30, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_31, strlen(aDialogs) + 1, aDialogs_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_8, m_04, m_api);

    int offset = FindFieldOffset(m_buffer, (int)m_used, 0);
    if (offset >= 0)
    {
        char folder[256];
        strcpy(folder, m_buffer + offset + 5);
        int trim = strlen(aDlg_0) - 1;
        char FileName[256];
        wsprintfA(FileName, aResourceDialog, folder, aDlg);
        WIN32_FIND_DATAA findData;
        HANDLE hFind = FindFirstFileA(FileName, &findData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            strcpy(FileName, findData.cFileName);
            FileName[strlen(FileName) - trim] = 0;
            (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_32, strlen(FileName) + 1, FileName);
            while (FindNextFileA(hFind, &findData))
            {
                strcpy(FileName, findData.cFileName);
                FileName[strlen(FileName) - trim] = 0;
                (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_33, strlen(FileName) + 1, FileName);
            }
            FindClose(hFind);
        }
    }
}

void ACTION_EDITOR::BuildQuests()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect2;
    m_mode = 2;
    m_rightList = m_api->v35(aWsList_6, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_fmtL_090c, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_34, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_35, strlen(aQuests) + 1, aQuests_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_9, m_04, m_api);

    if ((int)m_used >= 3 && (byte)m_buffer[1] == 0x0F)
    {
        char name[256];
        strcpy(name, m_buffer + 6);
        strcat(name, ".ql");
        m_quest.SetDirectory(aResourceQuests);
        m_quest.Open(name);
        int count = m_quest.ReadHeader();
        for (int i = 0; i < count; ++i)
        {
            const char *recordName = m_quest.GetRecordName(i);
            if (recordName)
                (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_36, strlen(recordName) + 1, recordName);
        }
    }
}

void ACTION_EDITOR::BuildDialogNodes()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect2;
    m_mode = 2;
    m_rightList = m_api->v35(aWsList_7, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_fmtL_094c, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_37, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_38, strlen(aDialogNodes) + 1, aDialogNodes_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_10, m_04, m_api);

    int offset = FindFieldOffset(m_buffer, (int)m_used, 0);
    if (offset >= 0)
    {
        char folder[256];
        strcpy(folder, m_buffer + offset + 5);
        int offset2 = FindFieldOffset(m_buffer, (int)m_used, 13);
        if (offset2 >= 0)
        {
            char dialogFile[256];
            strcpy(dialogFile, m_buffer + offset2 + 5);
            strcat(dialogFile, ".dlg");
            wsprintfA(g_fileName, aResourceDialog_0, folder, dialogFile);
            HANDLE h = CreateFileA(g_fileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                   FILE_ATTRIBUTE_NORMAL, NULL);
            if (h != INVALID_HANDLE_VALUE)
            {
                int header[66];
                DWORD bytesRead;
                ReadFile(h, header, 0x108, &bytesRead, NULL);
                for (int i = 0; i < header[0]; ++i)
                {
                    char record[0x894];
                    ReadFile(h, record, 0x894, &bytesRead, NULL);
                    char *nodeName = record + 4;
                    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_39, strlen(nodeName) + 1, nodeName);
                }
                CloseHandle(h);
            }
        }
    }
}

void ACTION_EDITOR::BuildDialogLinks()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect2;
    m_mode = 2;
    m_rightList = m_api->v35(aWsList_8, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_fmtL_09a8, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_40, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_41, strlen(aDialogLinks) + 1, aDialogLinks_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_11, m_04, m_api);

    int offset = FindFieldOffset(m_buffer, (int)m_used, 0);
    if (offset >= 0)
    {
        char folder[256];
        strcpy(folder, m_buffer + offset + 5);
        int offset2 = FindFieldOffset(m_buffer, (int)m_used, 13);
        if (offset2 >= 0)
        {
            char dialogFile[256];
            strcpy(dialogFile, m_buffer + offset2 + 5);
            strcat(dialogFile, ".dlg");
            int offset3 = FindFieldOffset(m_buffer, (int)m_used, 21);
            if (offset3 >= 0)
            {
                char linkName[256];
                strcpy(linkName, m_buffer + offset3 + 5);
                wsprintfA(g_fileName, aResourceDialog_1, folder, dialogFile);
                HANDLE h = CreateFileA(g_fileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                                       FILE_ATTRIBUTE_NORMAL, NULL);
                if (h != INVALID_HANDLE_VALUE)
                {
                    int header[66];
                    DWORD bytesRead;
                    ReadFile(h, header, 0x108, &bytesRead, NULL);
                    for (int i = 0; i < header[0]; ++i)
                    {
                        char record[0x894];
                        ReadFile(h, record, 0x894, &bytesRead, NULL);
                        if (strcmp(record + 4, linkName) == 0)
                        {
                            dword entryCount;
                            memcpy(&entryCount, record, sizeof(entryCount));
                            for (int j = 0; j < (int)entryCount; ++j)
                            {
                                char *entry = record + 0x50 + j * 108;
                                (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_42, strlen(entry) + 1,
                                                       entry);
                            }
                        }
                    }
                    CloseHandle(h);
                }
            }
        }
    }
}

void ACTION_EDITOR::BuildGoods()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect2;
    m_mode = 2;
    m_rightList = m_api->v35(aWsList_9, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_fmtL_0a04, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_43, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_44, strlen(aGoods) + 1, aGoods_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_12, m_04, m_api);

    ACTION_IDF idf;
    if (idf.Open(aResourceWorlds_0))
    {
        for (int i = 0; i < idf.m_recordCount; ++i)
        {
            const char *value = idf.GetField(i, aName_0);
            if (value)
            {
                (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_45, strlen(value) + 1, value);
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
    int used;
    int pos;
    int type;
    int fieldIndex;
    dword len;
    ACTION_AREA_INFO info;
    char buf[256];

    wsprintfA(g_fileName, aNoCommands);
    used = (int)m_used;
    pos = 0;

    if (used > 0)
    {
        wsprintfA(g_fileName, aS_12, g_commands[(byte)m_buffer[0]]);
        --used;
        pos = 1;
        if (used > 0)
        {
            wsprintfA(buf, aS_13, g_types[(byte)m_buffer[1]].name);
            pos = 2;
            strcat(g_fileName, buf);
            --used;
        }
    }

    type = (byte)m_buffer[1];
    if (used > 0)
    {
        do
        {
            fieldIndex = 0;
            while (g_types[type].format[fieldIndex])
            {
                switch (g_types[type].format[fieldIndex])
                {
                    case 'a':
                        pos += 4;
                        memcpy(&info, m_buffer + pos, sizeof(info));
                        used -= 76;
                        pos += 72;
                        wsprintfA(buf, aADOnS, info.value, info.name);
                        strcat(g_fileName, buf);
                        break;
                    case 'l':
                    {
                        dword value;
                        memcpy(&value, m_buffer + pos, sizeof(value));
                        wsprintfA(buf, aD, value);
                        strcat(g_fileName, buf);
                        used -= 4;
                        pos += 4;
                        break;
                    }
                    case 's':
                        if ((int)m_used > 7)
                        {
                            memcpy(&len, m_buffer + pos, sizeof(len));
                            pos += 4;
                            wsprintfA(buf, aS_14, m_buffer + pos);
                            strcat(g_fileName, buf);
                            used += -4 - (int)len;
                            pos += len;
                        }
                        break;
                }
                ++fieldIndex;
            }
            if (used <= 0)
                break;
            type = (byte)m_buffer[pos];
            wsprintfA(buf, aS_15, g_types[type].name);
            strcat(g_fileName, buf);
            --used;
            ++pos;
        } while (used > 0);
    }
    return g_fileName;
}

int ACTION_EDITOR::SaveAction()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);
    m_rightList = -1;
    if (m_wizardEdit > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_wizardEdit, 0);
    m_wizardEdit = -1;

    char FileName[260];
    wsprintfA(FileName, aResourceAction_4, m_name);
    strcat(FileName, ".act");
    HANDLE h = CreateFileA(FileName, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE)
        return 0;

    DWORD written;
    SetFilePointer(h, 0, NULL, FILE_END);
    WriteFile(h, &m_used, 4, &written, NULL);
    WriteFile(h, m_buffer, m_used, &written, NULL);
    CloseHandle(h);

    if (m_contentList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_contentList, 0);
    m_contentList = BuildActionContent(m_name);
    return (int)m_contentList;
}

int ACTION_EDITOR::DeleteActionRecord(int index)
{
    char FileName[260];
    wsprintfA(FileName, aResourceAction_5, m_name);
    strcat(FileName, ".act");
    HANDLE h = CreateFileA(FileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE)
        return 0;

    DWORD size = GetFileSize(h, NULL);
    if (size == (DWORD)-1)
    {
        CloseHandle(h);
        return 0;
    }
    char *data = (char *)malloc(size);
    if (!data)
    {
        CloseHandle(h);
        return 0;
    }
    DWORD bytesRead;
    ReadFile(h, data, size, &bytesRead, NULL);
    CloseHandle(h);
    DeleteFileA(FileName);

    HANDLE out =
        CreateFileA(FileName, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (out == INVALID_HANDLE_VALUE)
    {
        free(data);
        return 0;
    }

    int current = 0;
    while ((int)size > 0)
    {
        dword len;
        memcpy(&len, data, sizeof(len));
        if (current != index)
            WriteFile(out, data, 4, &bytesRead, NULL);
        char *body = data + 4;
        if (current != index)
            WriteFile(out, body, len, &bytesRead, NULL);
        data = body + len;
        size = (DWORD)((int)size + -4 - (int)len);
        ++current;
    }
    CloseHandle(out);

    if (m_contentList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_contentList, 0);
    m_contentList = BuildActionContent(m_name);
    return (int)m_contentList;
}

long ACTION_EDITOR::CreateEdit(long old, RECT_F rect)
{
    if (old > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, old, 0);
    long edit = m_api->v35(aWsEditstring_1, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, edit, m_04, g_fmtL_0a94, 2179);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, edit, m_04, aS_46, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38C, edit, m_04, g_fmtL_0a9c, 1);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, edit, m_04, aLl_13, m_04, m_api);
    return edit;
}
