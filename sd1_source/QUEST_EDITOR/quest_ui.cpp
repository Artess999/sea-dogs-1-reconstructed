#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "QUEST_EDITOR.h"

int QUEST_EDITOR::BuildMenu()
{
    if (m_hmenu > 0)
        m_api->v37(m_hmenu);

    RECT_F rect;
    rect.left = 0.0f;
    rect.right = 1.0f;
    rect.top = 0.0f;
    rect.bottom = 0.025f;

    m_hmenu = m_api->v35(aWsHmenu, 0x41, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_hmenu, (dword)-1, g_s_b73c, 0x83);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_hmenu, (dword)-1, aS, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_hmenu, (dword)-1, aLl, m_04, m_api);

    wsprintfA(g_textBuffer, aS_0, m_name);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_hmenu, (dword)-1, aS_1,
                           strlen(g_textBuffer) + 1, g_textBuffer);

    for (int i = 0; i < 4; ++i)
    {
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_hmenu, (dword)-1, aS_2,
                               strlen(g_menuStrings[i]) + 1,
                               g_menuStrings[i]);
    }
    return 1;
}

long QUEST_EDITOR::BuildList(long old, RECT_F rect, char * dir, char * filter)
{
    if (old > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, old, 0);

    RECT_F local = rect;
    long list = m_api->v35(aWsList, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, list, m_04, g_s_b764, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, list, m_04, aS_3, 0x10, &local);

    char path[260];
    wsprintfA(path, aSS, dir, filter);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, list, m_04, aS_4,
                           strlen(path) + 1, path);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, list, m_04, aLl_0, m_04, m_api);

    int trim = strlen(filter) - 1;
    char FileName[256];
    wsprintfA(FileName, aSS_0, dir, filter);

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(FileName, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
        return (long)hFind;

    strcpy(FileName, findData.cFileName);
    FileName[strlen(FileName) - trim] = 0;
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, list, m_04, aS_5,
                           strlen(FileName) + 1, FileName);

    while (FindNextFileA(hFind, &findData))
    {
        strcpy(FileName, findData.cFileName);
        FileName[strlen(FileName) - trim] = 0;
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, list, m_04, aS_6,
                               strlen(FileName) + 1, FileName);
    }
    FindClose(hFind);
    return list;
}

int QUEST_EDITOR::BuildEdit()
{
    m_42A0 = 0;
    RECT_F rect = m_rect0;
    m_nameEdit = m_api->v35(aWsEditstring, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_nameEdit, m_04, g_s_b79c, 0x883);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_nameEdit, m_04, aS_23, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38C, m_nameEdit, m_04, g_s_b7a4, 1);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_nameEdit, m_04, aLl_3, m_04, m_api);
    return 1;
}

long QUEST_EDITOR::BuildContent()
{
    if (m_contentList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_contentList, 0);

    RECT_F rect = m_rect3;
    m_contentList = m_api->v35(aWsList_0, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_contentList, m_04, g_s_b7b4, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_contentList, m_04, aS_7, 0x10,
                           &rect);

    char text[256];
    wsprintfA(text, aQuestContentS, g_record.name);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_contentList, m_04, aS_8,
                           strlen(text) + 1, text);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_contentList, m_04, aLl_1, m_04,
                           m_api);

    wsprintfA(text, aQuestNameS, g_record.name);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, aS_9,
                           strlen(text) + 1, text);

    char * formatted = FormatContent();
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, aS_10,
                           strlen(formatted) + 1, formatted);

    wsprintfA(text, aBeginS, g_record.begin);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, aS_11,
                           strlen(text) + 1, text);

    wsprintfA(text, aCompleteS, g_record.complete);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, aS_12,
                           strlen(text) + 1, text);

    wsprintfA(text, aWriteNewQuest);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, aS_13,
                           strlen(text) + 1, text);

    wsprintfA(text, aUpdateSelected);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, aS_14,
                           strlen(text) + 1, text);
    return m_contentList;
}

long QUEST_EDITOR::LoadContent(int index)
{
    if (m_contentList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_contentList, 0);

    RECT_F rect = m_rect3;
    m_contentList = m_api->v35(aWsList_2, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_contentList, m_04, g_s_b854, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_contentList, m_04, aS_24, 0x10,
                           &rect);

    char text[256];
    wsprintfA(text, aQuestContentS_0, g_questFile.GetRecordName(index));
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_contentList, m_04, aS_25,
                           strlen(text) + 1, text);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_contentList, m_04, aLl_4, m_04,
                           m_api);

    g_questFile.LoadRecord(g_questFile.GetIndex());
    g_record = g_questFile.m_record;
    m_used = g_questFile.m_record.size;
    memcpy(m_buffer, g_questFile.m_data, m_used);

    wsprintfA(text, aQuestNameS_0, g_record.name);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, aS_26,
                           strlen(text) + 1, text);

    char * formatted = FormatContent();
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, aS_27,
                           strlen(formatted) + 1, formatted);

    wsprintfA(text, aBeginS_0, g_record.begin);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, aS_28,
                           strlen(text) + 1, text);

    wsprintfA(text, aCompleteS_0, g_record.complete);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, aS_29,
                           strlen(text) + 1, text);

    wsprintfA(text, aWriteNewQuest_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, aS_30,
                           strlen(text) + 1, text);

    wsprintfA(text, aUpdateSelected_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_contentList, m_04, aS_31,
                           strlen(text) + 1, text);
    return m_contentList;
}

int QUEST_EDITOR::BuildQuestTypes()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect1;
    m_rightMode = 0;
    m_rightList = m_api->v35(aWsList_1, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_s_b910, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_15, 0x10,
                           &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_16,
                           strlen(aQuestType) + 1, aQuestType_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_2, m_04,
                           m_api);

    dword result = 0;
    for (int i = 0; i < 5; ++i)
    {
        result = (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                                        aS_17, strlen(g_questTypes[i]) + 1,
                                        g_questTypes[i]);
    }
    return (int)result;
}

int QUEST_EDITOR::BuildObjects()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect1;
    m_rightMode = 1;
    m_rightList = m_api->v35(aWsList_3, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_s_b944, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_32, 0x10,
                           &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_33,
                           strlen(aObject) + 1, aObject_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_5, m_04,
                           m_api);

    for (int i = 0; i < 26; ++i)
    {
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_34,
                               strlen(g_types[i].name) + 1, g_types[i].name);
    }
    char text[256];
    wsprintfA(text, aQuestCondition);
    return (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_35,
                                  strlen(text) + 1, text);
}

char * QUEST_EDITOR::FormatContent()
{
    int used;
    int pos;
    int type;
    int fieldIndex;
    dword len;
    QUEST_AREA_INFO info;
    char buf[256];

    wsprintfA(g_textBuffer, aNoCommands);
    used = (int)m_used;
    pos = 0;

    if (used > 0)
    {
        wsprintfA(g_textBuffer, aS_18, g_questTypes[m_buffer[0]]);
        --used;
        pos = 1;
        if (used > 0)
        {
            wsprintfA(buf, aS_19, g_types[m_buffer[1]].name);
            pos = 2;
            strcat(g_textBuffer, buf);
            --used;
        }
    }

    if (used > 0)
    {
        type = m_buffer[1];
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
                    strcat(g_textBuffer, buf);
                    break;
                case 'l':
                    wsprintfA(buf, aD, *(dword *)(m_buffer + pos));
                    strcat(g_textBuffer, buf);
                    pos += 4;
                    used -= 4;
                    break;
                case 's':
                    if ((int)m_used > 7)
                    {
                        len = *(dword *)(m_buffer + pos);
                        pos += 4;
                        wsprintfA(buf, aS_20, (char *)(m_buffer + pos));
                        strcat(g_textBuffer, buf);
                        pos += len;
                        used += -4 - (int)len;
                    }
                    break;
                }
                ++fieldIndex;
            }
            if (used <= 0)
                break;
            type = m_buffer[pos];
            wsprintfA(buf, aS_21, g_types[type].name);
            strcat(g_textBuffer, buf);
            ++pos;
            --used;
        }
        while (used > 0);
    }
    return g_textBuffer;
}

int QUEST_EDITOR::BuildWizard()
{
    if (m_wizardEdit > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_wizardEdit, 0);

    RECT_F rect = m_rect2;
    m_rightMode = 1;
    m_wizardEdit = m_api->v35(aWsEditstring_0, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_wizardEdit, m_04, g_s_b9c4, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_wizardEdit, m_04, aS_36, 0x10,
                           &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_wizardEdit, m_04, aS_37,
                           strlen(aQuestWizard) + 1, aQuestWizard_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_wizardEdit, m_04, aLl_6, m_04,
                           m_api);
    char * text = FormatContent();
    return (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_wizardEdit, m_04, aS_38,
                                  strlen(text) + 1, text);
}

void QUEST_EDITOR::BuildItems()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect1;
    m_rightMode = 2;
    m_rightList = m_api->v35(aWsList_4, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_s_ba00, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_39, 0x10,
                           &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_40,
                           strlen(aItems) + 1, aItems_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_7, m_04,
                           m_api);

    QUEST_IDF idf;
    if (idf.Open(FileName))
    {
        for (int i = 0; i < idf.m_recordCount; ++i)
        {
            const char * value = idf.GetField(i, String1);
            if (value)
            {
                (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                                       aS_41, strlen(value) + 1, value);
            }
        }
        idf.Close();
    }
}

void QUEST_EDITOR::BuildDialogs()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect1;
    m_rightMode = 2;
    m_rightList = m_api->v35(aWsList_5, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_s_ba50, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_42, 0x10,
                           &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_43,
                           strlen(aDialogs) + 1, aDialogs_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_8, m_04,
                           m_api);

    if ((int)m_used >= 3 && m_buffer[1] == 0)
    {
        char folder[256];
        strcpy(folder, (char *)(m_buffer + 6));
        int trim = strlen(aDlg) - 1;
        char FileName[256];
        wsprintfA(FileName, aResourceDialog, folder, aD_0);
        WIN32_FIND_DATAA findData;
        HANDLE hFind = FindFirstFileA(FileName, &findData);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            strcpy(FileName, findData.cFileName);
            FileName[strlen(FileName) - trim] = 0;
            (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_44,
                                   strlen(FileName) + 1, FileName);
            while (FindNextFileA(hFind, &findData))
            {
                strcpy(FileName, findData.cFileName);
                FileName[strlen(FileName) - trim] = 0;
                (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                                       aS_45, strlen(FileName) + 1,
                                       FileName);
            }
            FindClose(hFind);
        }
    }
}

void QUEST_EDITOR::BuildGoods()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect1;
    m_rightMode = 2;
    m_rightList = m_api->v35(aWsList_6, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_s_baa4, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_46, 0x10,
                           &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_47,
                           strlen(aGoods) + 1, aGoods_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_9, m_04,
                           m_api);

    QUEST_IDF idf;
    if (idf.Open(aResourceWorlds_0))
    {
        for (int i = 0; i < idf.m_recordCount; ++i)
        {
            const char * value = idf.GetField(i, aName_0);
            if (value)
            {
                (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                                       aS_48, strlen(value) + 1, value);
            }
        }
        idf.Close();
    }
}

long QUEST_EDITOR::CreateEdit(long old, RECT_F rect)
{
    if (old > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, old, 0);

    long edit = m_api->v35(aWsEditstring_1, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, edit, m_04, g_s_bafc, 0x883);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, edit, m_04, aS_49, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38C, edit, m_04, g_s_bb04, 1);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, edit, m_04, aLl_10, m_04, m_api);
    return edit;
}

void QUEST_EDITOR::BuildQuests()
{
    if (m_recordList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_recordList, 0);

    RECT_F rect = m_rect5;
    m_rightMode = 0;
    m_recordList = m_api->v35(aWsList_7, 0x200, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_recordList, m_04, g_s_bb14, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_recordList, m_04, aS_50, 0x10,
                           &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_recordList, m_04, aS_51,
                           strlen(aQuests) + 1, aQuests_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_recordList, m_04, aLl_11, m_04,
                           m_api);

    for (int i = 0; i < g_questFile.ReadHeader(); ++i)
    {
        const char * recordName = g_questFile.GetRecordName(i);
        if (recordName)
            (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_recordList, m_04,
                                   aS_52, strlen(recordName) + 1,
                                   recordName);
        else
            (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_recordList, m_04,
                                   aS_53, strlen(aQuestReadError) + 1,
                                   aQuestReadError_0);
    }
}

int QUEST_EDITOR::BuildRanks()
{
    if (m_rightList > 0)
        VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);

    RECT_F rect = m_rect1;
    m_rightMode = 3;
    m_rightList = m_api->v35(aWsList_8, 0x41, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04, g_s_bb6c, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04, aS_54, 0x10,
                           &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04, aS_55,
                           strlen(aRanks) + 1, aRanks_0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04, aLl_12, m_04,
                           m_api);

    char text[256];
    for (int i = 0; i < 7; ++i)
    {
        wsprintfA(text, aS_56, g_ranks[i]);
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04, aS_57,
                               strlen(text) + 1, text);
    }
    return 1;
}
