#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "CHARACTER_EDITOR.h"

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new CHARACTER_EDITOR;
}

dword CHARACTER_EDITOR::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_world = (SERVICE *)m_api->v59(m_api->v50(2));
    if (!m_world)
        return 0;

    m_0C = 1;
    m_api->v30(2);

    m_extra = (void *)m_api->v60((void *)-1);
    if (!m_extra)
        return 0;

    m_addressHandle = -1;
    m_charList = -1;
    m_hmenu = -1;
    m_model = -1;
    m_bg = -1;
    m_page = -1;
    m_timer = 5000;
    long i;
    for (i = 0; i < 21; ++i)
        m_labelHandles[i] = -1;
    for (i = 0; i < 21; ++i)
        m_valueHandles[i] = -1;
    for (i = 0; i < 21; ++i)
        m_buttonHandles[i] = -1;
    memset(m_values, 0, sizeof(m_values));
    strcpy(m_name, g_strNone);

    WIDGET_OBJECT * widget = (WIDGET_OBJECT *)m_api->v13(0);
    if (!widget)
        return 0;

    long fontHeight = widget->fontHeight;
    long size[2];
    m_api->v29(size);
    float lineH = ((float)fontHeight * 2.0f) / size[1];

    m_rectList.left = 0.0f;
    m_rectList.right = 0.25f;
    m_rectList.bottom = 1.0f;
    m_rectList.top = lineH;

    m_rectBg = m_rectList;
    m_rectBg.left = 0.25f;
    m_rectBg.right = 0.75f;

    m_rectRight = m_rectList;
    m_rectRight.left = 0.75f;
    m_rectRight.right = 1.0f;

    memset(&m_islandInfo, 0, sizeof(m_islandInfo));

    BuildMenu();
    BuildCharacterList();
    ShowRelations();
    return 1;
}

dword CHARACTER_EDITOR::Realize(dword delta)
{
    if (m_timer > 0)
        m_timer -= delta;

    if (m_timer > 0)
    {
        m_angle = 0.0f;
        return 0;
    }

    if (m_model > 0)
    {
        CHARACTER_MODEL * model = (CHARACTER_MODEL *)m_api->v40(m_model);
        if (model)
        {
            double step = (double)delta * 0.001;
            model->m_150 = model->m_150 + step;
            m_angle = m_angle + step;
        }
    }
    if (m_angle > 6.283185307179586)
        m_timer = 5000;
    return 0;
}

dword CHARACTER_EDITOR::f5(dword msg, dword wparam, dword lparam)
{
    (void)lparam;
    if (msg == 0x100 && wparam == 0x1B)
        (VAPI_EVENT_OF(m_extra))(m_extra, 913, 3, m_04, 0);
    return 0;
}

dword CHARACTER_EDITOR::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    CHARACTER_MESSAGE_CURSOR cursor = { &message->reserved };

    switch (head.type)
    {
    case 0x38D:
    {
        dword reserved = *cursor.words;
        cursor.words += 2;

        if (head.command == (dword)m_charList)
        {
            cursor.words += 1;
            strcpy(m_name, cursor.text);
            BuildMenu();
            LoadCharacter(m_name);
            return 0;
        }

        if (head.command == (dword)m_hmenu)
        {
            switch (reserved)
            {
            case 2:
                SaveCharacter();
                BuildCharacterList();
                BuildMenu();
                break;
            case 3:
                (VAPI_EVENT_OF(m_extra))(m_extra, 913, 3, m_04, 0);
                break;
            }
        }

        if (head.command == (dword)m_buttonHandles[3])
        {
            ShowRelations();
            m_page = 3;
        }
        if (head.command == (dword)m_buttonHandles[2])
        {
            ShowNations();
            m_page = 2;
        }
        if (head.command == (dword)m_buttonHandles[6])
        {
            BuildDialogList(g_titleDialogs, g_filterDialogExt);
            m_page = 6;
        }
        if (head.command == (dword)m_buttonHandles[5])
        {
            BuildResourceList(g_groupCharacters, g_filterCff);
            m_page = 5;
        }
        if (head.command == (dword)m_buttonHandles[7])
        {
            BuildResourceList(g_titleShips, g_filterShp);
            m_page = 7;
        }
        if (head.command == (dword)m_buttonHandles[8])
        {
            BuildResourceList(g_titleSpeech, g_filterAll);
            m_page = 8;
        }
        if (head.command == (dword)m_buttonHandles[9])
        {
            if (m_addressHandle > 0)
                (VAPI_CMD_OF(m_api))(m_api, 12, 0, m_addressHandle, 0);
            m_addressHandle = m_api->v35(g_strAddressMaker, 0x200, 0);
            (VAPI_EVENT_OF(m_api))(m_api, 0x0E, m_addressHandle, m_04,
                                   g_fmtL_addressEvent, m_04);
        }
        if (head.command == (dword)m_buttonHandles[10])
        {
            ShowTypes();
            m_page = 10;
        }
        if (head.command == (dword)m_buttonHandles[11])
        {
            ShowRanks();
            m_page = 11;
        }
        if (head.command == (dword)m_rightList)
        {
            cursor.words += 1;
            strcpy(m_values[m_page], cursor.text);
            if (m_page == 5)
            {
                wsprintfA(g_textBuffer, g_fmtCharacters, m_values[m_page]);
                strcpy(m_values[5], g_textBuffer);
            }
            BuildFields(0);
        }
        return 0;
    }

    case 0x1F40:
        memcpy(&m_islandInfo, cursor.words + 1, sizeof(m_islandInfo));
        BuildFields(0);
        return 0;
    }

    return 0;
}

dword CHARACTER_EDITOR::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 0;
}

int CHARACTER_EDITOR::BuildMenu()
{
    if (m_hmenu > 0)
        m_api->v37(m_hmenu);

    RECT_F rect;
    rect.left = 0.0f;
    rect.right = 1.0f;
    rect.top = 0.0f;
    rect.bottom = 0.025f;

    m_hmenu = m_api->v35(g_wsHmenu, 0x41, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_hmenu, (dword)-1,
                           g_fmtL_menuList, 0x83);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_hmenu, (dword)-1,
                           g_fmtS_menuRect, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_hmenu, (dword)-1,
                           g_fmtLL_menu, m_04, m_api);

    wsprintfA(g_textBuffer, g_formatMenuTitle, m_name);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_hmenu, (dword)-1,
                           g_fmtS_menuTitle, strlen(g_textBuffer) + 1,
                           g_textBuffer);

    for (int i = 0; i < 3; ++i)
    {
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_hmenu, (dword)-1,
                               g_fmtS_menuItem, strlen(g_menuStrings[i]) + 1,
                               g_menuStrings[i]);
    }

    BuildFields(0);
    return 1;
}

int CHARACTER_EDITOR::BuildCharacterList()
{
    if (m_charList > 0)
        m_api->v37(m_charList);

    RECT_F rect = m_rectList;
    m_charList = m_api->v35(g_wsList_characters, 0x41, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_charList, m_04,
                           g_fmtL_listFlags, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_charList, m_04,
                           g_fmtS_listRect, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_charList, m_04,
                           g_fmtS_listTitle, strlen(g_titleCharactersLen) + 1,
                           g_titleCharactersData);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_charList, m_04,
                           g_fmtLL_list, m_04, m_api);

    char FileName[256];
    wsprintfA(FileName, g_patternCharactersMtx);

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(FileName, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
        return 0;

    strcpy(FileName, findData.cFileName);
    FileName[strlen(FileName) - 4] = 0;
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_charList, m_04,
                           g_fmtS_listItemAdd, strlen(FileName) + 1, FileName);

    while (FindNextFileA(hFind, &findData))
    {
        strcpy(FileName, findData.cFileName);
        FileName[strlen(FileName) - 4] = 0;
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_charList, m_04,
                               g_fmtS_listItemNext, strlen(FileName) + 1,
                               FileName);
    }
    FindClose(hFind);
    return 1;
}

int CHARACTER_EDITOR::BuildFields(int update)
{
    (void)update;

    m_timer = 5000;
    m_angle = 0.0f;
    if (m_bg > 0)
        m_api->v37(m_bg);

    RECT_F rect = m_rectBg;
    m_bg = m_api->v35(g_wsBackground, 2, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_bg, m_04, g_fmtL_bg, 3);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_bg, m_04, g_fmtS_bgRect, 0x10,
                           &rect);

    char buf[260];
    if (m_values[5][0])
    {
        wsprintfA(buf, g_fmtString, m_values[5]);
        if (m_model > 0)
            m_api->v37(m_model);
        m_model = m_api->v35(g_strModel, 2, 0);
        CHARACTER_MODEL * model = (CHARACTER_MODEL *)m_api->v40(m_model);
        if (model)
        {
            dword anim = m_api->v06(1, buf);
            model->flags |= 0x212;
            model->m_010 = anim;
            model->m_140 = 0.3f;
            model->m_144 = -0.8f;
            model->m_148 = 2.0f;
            model->m_14C = 0.0f;
            model->m_150 = 3.1415927f;
            model->m_154 = 0.0f;
            model->m_134 = (float)m_world->v19(anim, model->m_11C,
                                               model->m_110);
            memset(model->m_128, 0, sizeof(model->m_128));
        }
    }

    for (int i = 0; i < 21; ++i)
    {
        if (m_labelHandles[i] > 0)
            m_api->v37(m_labelHandles[i]);

        float row = (float)i * 0.041f;
        float rowY = row + 0.08;

        memset(&rect, 0, sizeof(rect));
        rect.right = 0.2f;
        rect.bottom = 0.05f;
        rect.Offset(0.32f, rowY);

        m_labelHandles[i] = m_api->v35(g_wsEditstringLabel, 0x41, 0);
        (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_labelHandles[i], m_04,
                               g_fmtL_label, 0x180);
        (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_labelHandles[i], m_04,
                               g_fmtS_labelRect, 0x10, &rect);
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_labelHandles[i], m_04,
                               g_fmtS_labelText,
                               strlen(g_fieldLabels[i]) + 1, g_fieldLabels[i]);
        (VAPI_EVENT_OF(m_api))(m_api, 0x38C, m_labelHandles[i], m_04,
                               g_fmtL_labelFlags, 1);

        if (m_valueHandles[i] > 0)
        {
            if (!g_fieldFlags[i])
            {
                const char * text =
                    (const char *)(VAPI_EVENT_OF(m_api))(m_api, 0x390,
                                                         m_valueHandles[i],
                                                         m_04, 0);
                if (text)
                    strcpy(m_values[i], text);
            }
            m_api->v37(m_valueHandles[i]);
        }

        memset(&rect, 0, sizeof(rect));
        rect.right = 0.29f;
        rect.bottom = 0.05f;

        int valueFlags;
        if (!g_fieldFlags[i])
        {
            valueFlags = 2178;
            float valueY = row + 0.07;
            rect.Offset(0.45f, valueY);
        }
        else
        {
            valueFlags = 128;
            rect.Offset(0.45f, rowY);
        }

        m_valueHandles[i] = m_api->v35(g_wsEditstringValue, 0x41, 0);
        (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_valueHandles[i], m_04,
                               g_fmtL_value, valueFlags);
        (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_valueHandles[i], m_04,
                               g_fmtS_valueRect, 0x10, &rect);

        if (i == 9)
        {
            wsprintfA(buf, g_formatAddress, m_islandInfo.m_value,
                      m_islandInfo.m_name);
            (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_valueHandles[i], m_04,
                                   g_fmtS_valueText, strlen(buf) + 1, buf);
        }
        else
        {
            (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_valueHandles[i], m_04,
                                   g_fmtS_valueMenu,
                                   strlen(m_values[i]) + 1, m_values[i]);
        }
        (VAPI_EVENT_OF(m_api))(m_api, 0x38C, m_valueHandles[i], m_04,
                               g_fmtL_valueFlags, 1);

        if (g_fieldFlags[i] == 1)
        {
            if (m_buttonHandles[i] > 0)
                m_api->v37(m_buttonHandles[i]);

            memset(&rect, 0, sizeof(rect));
            rect.right = 0.05f;
            rect.bottom = 0.05f;
            float buttonY = row + 0.07;
            rect.Offset(0.27f, buttonY);

            m_buttonHandles[i] = m_api->v35(g_wsButton, 0x41, 0);
            (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_buttonHandles[i], m_04,
                                   g_fmtL_button, 130);
            (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_buttonHandles[i], m_04,
                                   g_fmtS_buttonRect, 0x10, &rect);
            (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_buttonHandles[i], m_04,
                                   g_fmtS_buttonText,
                                   strlen(g_strSetLen) + 1, g_strSetData);
            (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_buttonHandles[i], m_04,
                                   g_fmtLL_button, m_04, m_api);
        }
    }
    return 1;
}

dword CHARACTER_EDITOR::DestroyControls()
{
    if (m_bg > 0)
        m_api->v37(m_bg);
    long oldModel = m_model;
    m_bg = -1;
    if (oldModel > 0)
        m_api->v37(oldModel);
    m_model = -1;

    for (int i = 0; i < 21; ++i)
    {
        if (m_labelHandles[i] > 0)
            m_api->v37(m_labelHandles[i]);
        m_labelHandles[i] = -1;
        if (m_valueHandles[i] > 0)
            m_api->v37(m_valueHandles[i]);
        m_valueHandles[i] = -1;
        if (m_buttonHandles[i] > 0)
            m_api->v37(m_buttonHandles[i]);
        m_buttonHandles[i] = -1;
    }
    return 1;
}

int CHARACTER_EDITOR::BuildResourceList(const char * group,
                                        const char * filter)
{
    if (m_rightList > 0)
        m_api->v37(m_rightList);

    RECT_F rect = m_rectRight;
    m_rightList = m_api->v35(g_wsList_resource, 0x41, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04,
                           g_fmtL_res, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04,
                           g_fmtS_resRect, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04,
                           g_fmtS_resTitle, strlen(group) + 1, group);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04,
                           g_fmtLL_res, m_04, m_api);

    char FileName[256];
    wsprintfA(FileName, g_formatResourcePath, group, filter);

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(FileName, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
        return 0;

    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                           g_fmtS_resItem, strlen(findData.cFileName) + 1,
                           findData.cFileName);
    while (FindNextFileA(hFind, &findData))
    {
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                               g_fmtS_resNext, strlen(findData.cFileName) + 1,
                               findData.cFileName);
    }
    FindClose(hFind);
    return 1;
}

int CHARACTER_EDITOR::BuildDialogList(const char * group, const char * filter)
{
    if (m_rightList > 0)
        m_api->v37(m_rightList);

    RECT_F rect = m_rectRight;
    m_rightList = m_api->v35(g_wsList_dialogs, 0x41, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04,
                           g_fmtL_dlg, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04,
                           g_fmtS_dlgRect, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04,
                           g_fmtS_dlgTitle, strlen(group) + 1, group);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04,
                           g_fmtLL_dlg, m_04, m_api);

    char FileName[256];
    int len = strlen(m_values[1]);
    wsprintfA(FileName, g_patternDialog, m_values[1]);
    char suffix[260];
    char * p = suffix + len + 1;

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(FileName, &findData);
    HANDLE hFindFile = hFind;
    if (hFind == INVALID_HANDLE_VALUE)
        return 0;

    wsprintfA(suffix, g_fmtSlgFirst, findData.cFileName);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                           g_fmtS_dlgItem1, strlen(p) + 1, p);

    if (FindNextFileA(hFindFile, &findData))
    {
        do
        {
            wsprintfA(suffix, g_fmtSlgNext, findData.cFileName);
            (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                                   g_fmtS_dlgItem2, strlen(p) + 1, p);
        }
        while (FindNextFileA(hFindFile, &findData));
    }
    FindClose(hFindFile);
    return 1;
}

int CHARACTER_EDITOR::ShowNations()
{
    if (m_rightList > 0)
        m_api->v37(m_rightList);

    RECT_F rect;
    memset(&rect, 0, sizeof(rect));
    rect.left = 0.75f;
    rect.right = 1.0f;
    rect.bottom = 1.0f;
    rect.top = 0.04f;

    m_rightList = m_api->v35(g_wsList_nations, 0x41, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04,
                           g_fmtL_nations, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04,
                           g_fmtS_nationsRect, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04,
                           g_fmtS_nationsTitle,
                           strlen(g_titleNationsLen) + 1, g_titleNationsData);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04,
                           g_fmtLL_nations, m_04, m_api);

    CHARACTER_IDF idf;
    if (idf.Open(g_pathNationsShow))
    {
        for (int i = 0; i < idf.m_recordCount; ++i)
        {
            const char * name = idf.GetField(i, g_fieldNameNationsShow);
            if (name)
            {
                (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                                       g_fmtS_nationsItem, strlen(name) + 1,
                                       name);
            }
        }
        idf.Close();
    }
    return 1;
}

int CHARACTER_EDITOR::ShowRelations()
{
    if (m_rightList > 0)
        m_api->v37(m_rightList);

    RECT_F rect = m_rectRight;
    m_rightList = m_api->v35(g_wsList_relations, 0x41, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04,
                           g_fmtL_relations, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04,
                           g_fmtS_relationsRect, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04,
                           g_fmtS_relationsTitle,
                           strlen(g_titleRelationsLen) + 1,
                           g_titleRelationsData);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04,
                           g_fmtLL_relations, m_04, m_api);

    CHARACTER_IDF idf;
    if (idf.Open(g_pathRelationsShow))
    {
        for (int i = 0; i < idf.m_recordCount; ++i)
        {
            const char * name = idf.GetField(i, g_fieldNameRelationsShow);
            if (name)
            {
                (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                                       g_fmtS_relationsItem, strlen(name) + 1,
                                       name);
            }
        }
        idf.Close();
    }
    return 1;
}

dword CHARACTER_EDITOR::SaveCharacter()
{
    CHARACTER_IDF idf;

    char * value = m_values[0];
    long * handle = m_valueHandles;
    int count = 21;
    do
    {
        if (*handle > 0)
        {
            const char * text =
                (const char *)(VAPI_EVENT_OF(m_api))(m_api, 912, *handle,
                                                     m_04, 0);
            if (text)
                strcpy(value, text);
        }
        ++handle;
        value += sizeof(m_values[0]);
        --count;
    }
    while (count);

    strcpy(g_characterData.m_body.m_name, m_values[0]);
    strcpy(g_characterData.m_body.m_file, m_values[1]);
    strcpy(g_characterData.m_body.m_model, m_values[5]);
    strcpy(g_characterData.m_body.m_ship, m_values[7]);
    strcpy(g_characterData.m_body.m_speech, m_values[8]);
    strcpy(g_characterData.m_body.m_dialog, m_values[6]);

    if (idf.Open(g_pathNationsSave))
    {
        g_characterData.m_body.m_nation =
            idf.FindRecord(g_nameSaveNation, m_values[2]);
        idf.Close();
    }
    if (idf.Open(g_pathRelationsSave))
    {
        g_characterData.m_body.m_relation =
            idf.FindRecord(g_nameSaveRelation, m_values[3]);
        idf.Close();
    }

    g_characterData.m_block7EC.m_7F8 = 1.0f;
    g_characterData.m_state.m_520 = 1.0f;
    g_characterData.m_body.m_1D4 = 1000;
    g_characterData.m_body.m_class = atol(m_values[4]);
    g_characterData.m_body.m_exp =
        g_characterData.CalcExperience(g_characterData.m_body.m_class);
    memcpy(&g_characterData.m_body.m_island, &m_islandInfo,
           sizeof(m_islandInfo));

    for (int j = 0; j < 9; ++j)
        g_characterData.m_skills.m_values[j] = atol(m_values[12 + j]);

    int npcCmp = memcmp(m_values[10], g_strNpcSave, sizeof(g_strNpcSave));
    if (npcCmp == 0)
    {
        g_characterData.m_body.m_type = 0;
        g_characterData.m_body.m_flags &= ~1;
    }
    else
    {
        int undeadCmp = memcmp(m_values[10], g_strUndeadNpcSave,
                               sizeof(g_strUndeadNpcSave));
        if (undeadCmp != 0)
        {
            g_characterData.m_body.m_type = 1;
            g_characterData.m_body.m_flags &= ~1;
        }
        else
        {
            g_characterData.m_body.m_type = 0;
            g_characterData.m_body.m_flags |= 1;
        }
    }

    for (int k = 0; k < 7; ++k)
    {
        if (strcmp(g_ranks[k], m_values[11]) == 0)
        {
            g_characterData.m_tail.m_rank = k - 1;
            break;
        }
    }

    char FileName[256];
    wsprintfA(FileName, g_formatSaveCharacter, g_characterData.m_body.m_file);

    DWORD writeInfo[2];
    void * data = g_characterData.Serialize((int *)writeInfo);
    if (data)
    {
        HANDLE hFile = CreateFileA(FileName, GENERIC_WRITE, FILE_SHARE_READ,
                                   NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL,
                                   NULL);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            free(data);
            return 0;
        }
        WriteFile(hFile, data, writeInfo[0], &writeInfo[1], NULL);
        CloseHandle(hFile);
        free(data);
    }

    strcpy(m_name, g_characterData.m_body.m_name);
    return 1;
}

dword CHARACTER_EDITOR::LoadCharacter(const char * name)
{
    CHARACTER_IDF idf;
    char FileName[256];
    wsprintfA(FileName, g_formatLoadCharacter, name);

    HANDLE hFile = CreateFileA(FileName, GENERIC_READ, FILE_SHARE_READ, NULL,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    DWORD size = GetFileSize(hFile, NULL);
    void * data = malloc(size);
    if (!data)
        return 0;

    DWORD read;
    ReadFile(hFile, data, size, &read, NULL);
    CloseHandle(hFile);
    g_characterData.Deserialize(data);
    free(data);

    DestroyControls();

    int len = strlen(name) + 1;
    if (len > 32)
        len = 32;
    memcpy(g_characterData.m_body.m_file, name, len);
    g_characterData.m_body.m_file[31] = 0;

    strcpy(m_values[0], g_characterData.m_body.m_name);
    strcpy(m_values[1], g_characterData.m_body.m_file);
    strcpy(m_values[5], g_characterData.m_body.m_model);
    strcpy(m_values[7], g_characterData.m_body.m_ship);
    strcpy(m_values[8], g_characterData.m_body.m_speech);
    strcpy(m_values[6], g_characterData.m_body.m_dialog);

    if (idf.Open(g_pathNationsLoad))
    {
        const char * nation =
            idf.GetField(g_characterData.m_body.m_nation, g_nameLoadNation);
        if (nation)
            strcpy(m_values[2], nation);
        idf.Close();
    }
    if (idf.Open(g_pathRelationsLoad))
    {
        const char * relation =
            idf.GetField(g_characterData.m_body.m_relation,
                         g_nameLoadRelation);
        if (relation)
            strcpy(m_values[3], relation);
        idf.Close();
    }

    wsprintfA(m_values[4], g_intFormatClass, g_characterData.m_body.m_class);
    for (int i = 0; i < 9; ++i)
    {
        wsprintfA(m_values[12 + i], g_intFormatSkill,
                  g_characterData.m_skills.m_values[i]);
    }

    char buf[256];
    wsprintfA(buf, g_formatAddressLoad, m_islandInfo.m_value,
              m_islandInfo.m_name);
    strcpy(m_values[9], buf);

    dword type = g_characterData.m_body.m_type;
    memcpy(&m_islandInfo, &g_characterData.m_body.m_island,
           sizeof(m_islandInfo));
    if (!type)
    {
        if (g_characterData.m_body.m_flags & 1)
            strcpy(m_values[10], g_strUndeadNpcLoad);
        else
            strcpy(m_values[10], g_strNpcLoad);
    }
    else
    {
        strcpy(m_values[10], g_strRealPlayerLoad);
    }

    strcpy(m_values[11], g_ranks[g_characterData.m_tail.m_rank + 1]);

    BuildFields(0);
    return 1;
}

int CHARACTER_EDITOR::ShowTypes()
{
    if (m_rightList > 0)
        m_api->v37(m_rightList);

    RECT_F rect = m_rectRight;
    m_rightList = m_api->v35(g_wsList_types, 0x41, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04,
                           g_fmtL_types, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04,
                           g_fmtS_typesRect, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04,
                           g_fmtS_typesTitle, strlen(g_titleTypesLen) + 1,
                           g_titleTypesData);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04,
                           g_fmtLL_types, m_04, m_api);

    char buf[256];
    wsprintfA(buf, g_fmtStrNpc, g_strNpcType);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                           g_fmtS_typeItem1, strlen(buf) + 1, buf);
    wsprintfA(buf, g_fmtStrRealPlayer, g_strRealPlayerType);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                           g_fmtS_typeItem2, strlen(buf) + 1, buf);
    wsprintfA(buf, g_fmtStrUndead, g_strUndeadType);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                           g_fmtS_typeItem3, strlen(buf) + 1, buf);
    return 1;
}

int CHARACTER_EDITOR::ShowRanks()
{
    if (m_rightList > 0)
        m_api->v37(m_rightList);

    RECT_F rect = m_rectRight;
    m_rightList = m_api->v35(g_wsList_ranks, 0x41, 0);
    (VAPI_EVENT_OF(m_api))(m_api, 0x385, m_rightList, m_04,
                           g_fmtL_ranks, 7);
    (VAPI_EVENT_OF(m_api))(m_api, 0x387, m_rightList, m_04,
                           g_fmtS_ranksRect, 0x10, &rect);
    (VAPI_EVENT_OF(m_api))(m_api, 0x388, m_rightList, m_04,
                           g_fmtS_ranksTitle, strlen(g_titleRanksLen) + 1,
                           g_titleRanksData);
    (VAPI_EVENT_OF(m_api))(m_api, 0x38A, m_rightList, m_04,
                           g_fmtLL_ranks, m_04, m_api);

    char buf[256];
    for (int i = 0; i < 7; ++i)
    {
        wsprintfA(buf, g_fmtStrRank, g_ranks[i]);
        (VAPI_EVENT_OF(m_api))(m_api, 0x38B, m_rightList, m_04,
                               g_fmtS_rankItem, strlen(buf) + 1, buf);
    }
    return 1;
}
