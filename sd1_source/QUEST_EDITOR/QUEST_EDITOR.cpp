#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "QUEST_EDITOR.h"

__declspec(dllexport) Entity *CreateEntity(char *)
{
    return new QUEST_EDITOR;
}

dword QUEST_EDITOR::Init(void *api)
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

    m_editMode = -1;
    m_contentList = -1;
    m_rightList = -1;
    m_questList = -1;
    m_selectedType = -1;
    m_hmenu = -1;
    m_nameEdit = -1;
    m_wizardEdit = -1;
    m_recordList = -1;

    g_widget = (WIDGET_OBJECT *)m_api->v13(0);
    if (!g_widget)
        return 0;

    m_fontHeight = g_widget->fontHeight;
    m_api->v29(size);
    m_lineHeight = ((float)m_fontHeight * 2.0f) / size[1];
    strcpy(m_name, aNone);
    BuildMenu();

    float lineHeight = m_lineHeight;
    m_rect0.top = lineHeight;
    m_rect0.left = 0.0f;
    m_rect0.right = 0.25f;
    m_rect0.bottom = 1.0f;

    m_rect1 = m_rect0;
    m_rect1.left = 0.75f;
    m_rect1.right = 1.0f;

    float middleBottom = 1.0 - (lineHeight + lineHeight);
    m_rect2.left = 0.25f;
    m_rect2.right = 0.75f;
    m_rect2.bottom = 1.0f;
    m_rect2.top = middleBottom;

    m_rect3 = m_rect2;
    m_rect3.bottom = middleBottom;
    m_rect3.top = lineHeight;

    m_rect4 = m_rect0;
    m_rect4.bottom = 0.5f;

    m_rect5 = m_rect0;
    m_rect5.top = 0.5f;

    m_questList = -1;
    m_questList = BuildList(m_questList, m_rect4, aResourceQuests, aQl);

    memset(m_buffer, 0, sizeof(m_buffer));
    m_used = 0;
    memset(&g_record, 0, sizeof(g_record));
    BuildContent();
    BuildQuestTypes();
    g_questFile.SetDirectory(aResourceQuests_0);
    return 1;
}

dword QUEST_EDITOR::Realize(dword)
{
    m_building = 0;
    return 0;
}

dword QUEST_EDITOR::f4(dword, dword)
{
    return 0;
}

dword QUEST_EDITOR::f5(dword msg, dword wparam, dword)
{
    if (msg == 0x100 && wparam == 0x1B)
        (VAPI_EVENT_OF(m_extra))(m_extra, 0x391, 3, m_04, 0);
    return 0;
}

dword QUEST_EDITOR::ProcessMessage(MESSAGE *message)
{
    if (m_building || !message)
        return 0;

    MESSAGE_HEAD head = message->head;
    QUEST_MESSAGE_CURSOR cursor = {&message->reserved};

    switch ((int)head.type)
    {
        case 0x38D:
        {
            dword reserved = *cursor.words;
            cursor.words += 2;

            (VAPI_EVENT_OF(m_extra))(m_extra, 0x20, 2, m_04, 0);
            (VAPI_EVENT_OF(m_api))(m_api, 0x20, 0, m_04, 0);

            if (head.command == (dword)m_contentList)
            {
                switch (reserved)
                {
                    case 0:
                        m_editMode = 0;
                        m_rightMode = -1;
                        m_rightList = CreateEdit(m_rightList, m_rect1);
                        break;
                    case 1:
                        m_editMode = 1;
                        m_used = 0;
                        BuildWizard();
                        BuildQuestTypes();
                        break;
                    case 2:
                        m_editMode = 2;
                        m_rightList = BuildList(m_rightList, m_rect1, aResourceAction, aA);
                        break;
                    case 3:
                        m_editMode = 3;
                        m_rightList = BuildList(m_rightList, m_rect1, aResourceAction_0, aA_0);
                        break;
                    case 4:
                        g_record.size = m_used;
                        g_record.data = m_buffer;
                        m_editMode = -1;
                        g_questFile.SaveRecord(&g_record);
                        BuildQuests();
                        break;
                    case 5:
                        g_record.size = m_used;
                        g_record.data = m_buffer;
                        m_editMode = -1;
                        g_questFile.ReplaceRecord(g_questFile.GetIndex(), &g_record);
                        BuildQuests();
                        break;
                    default:
                        break;
                }
                return 0;
            }

            if (head.command == (dword)m_recordList)
            {
                int index = (int)reserved;
                g_questFile.Load(index);
                LoadContent(index);
                return 0;
            }

            if (head.command == (dword)m_questList)
            {
                strcpy(m_name, cursor.list->text);
                BuildMenu();
                wsprintfA(g_textBuffer, aSQl, m_name);
                g_questFile.Open(g_textBuffer);
                BuildQuests();
                return 0;
            }

            if (head.command == (dword)m_rightList)
            {
                if (m_editMode >= 0)
                {
                    switch (m_editMode)
                    {
                        case 2:
                            strcpy(g_record.begin, cursor.list->text);
                            BuildContent();
                            return 0;
                        case 3:
                            strcpy(g_record.complete, cursor.list->text);
                            BuildContent();
                            break;
                        default:
                            break;
                    }
                }

                switch (m_rightMode)
                {
                    case 0:
                        BuildObjects();
                        m_used = 0;
                        m_fieldIndex = 0;
                        m_buffer[m_used] = (char)reserved;
                        ++m_used;
                        BuildWizard();
                        break;
                    case 1:
                        m_fieldIndex = 0;
                        if ((int)reserved >= 26)
                        {
                            if (m_editMode == 1)
                            {
                                g_record.size = m_used;
                                g_record.data = m_buffer;
                            }
                            BuildContent();
                            return 0;
                        }
                        m_selectedType = reserved;
                        m_buffer[m_used] = (char)reserved;
                        ++m_used;
                        BuildWizard();
                        m_building = 1;
                        switch (reserved)
                        {
                            case 16:
                            case 18:
                                m_rightMode = 6;
                                m_rightList = CreateEdit(m_rightList, m_rect1);
                                break;
                            case 8:
                            case 12:
                            case 20:
                                m_rightMode = 4;
                                m_rightList = CreateEdit(m_rightList, m_rect1);
                                break;
                            case 7:
                                m_rightMode = 5;
                                if (m_rightList > 0)
                                    VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);
                                m_rightList = m_api->v35(aAddressMaker, 0x200, 0);
                                (VAPI_EVENT_OF(m_api))(m_api, 0x0E, m_rightList, m_04, g_s_b72c, m_04);
                                break;
                            case 13:
                                m_rightMode = 2;
                                BuildDialogs();
                                break;
                            case 0:
                            case 2:
                            case 5:
                            case 6:
                            case 9:
                            case 14:
                            case 23:
                                m_rightMode = 2;
                                m_rightList = BuildList(m_rightList, m_rect1, g_resources[reserved].dir,
                                                        g_resources[reserved].filter);
                                break;
                            case 3:
                                m_rightMode = 2;
                                BuildItems();
                                break;
                            case 4:
                                m_rightMode = 2;
                                BuildGoods();
                                break;
                            case 24:
                                m_rightMode = 3;
                                BuildRanks();
                                break;
                            default:
                                break;
                        }
                        break;
                    case 3:
                    {
                        AppendDword(reserved);
                        BuildWizard();
                        if (++m_fieldIndex >= (int)strlen(g_types[m_selectedType].format))
                            BuildObjects();
                        break;
                    }
                    case 2:
                    {
                        dword len = cursor.list->length;
                        AppendDword(len);
                        AppendBytes(cursor.list->text, len);
                        BuildWizard();
                        if (++m_fieldIndex >= (int)strlen(g_types[m_selectedType].format))
                            BuildObjects();
                        else if (g_types[m_selectedType].format[m_fieldIndex] == 'l')
                        {
                            m_rightMode = 4;
                            m_rightList = CreateEdit(m_rightList, m_rect1);
                        }
                        break;
                    }
                    default:
                        break;
                }
            }

            if (head.command == (dword)m_hmenu)
            {
                switch (reserved)
                {
                    case 3:
                        BuildEdit();
                        return 0;
                    case 4:
                        (VAPI_EVENT_OF(m_extra))(m_extra, 0x391, 3, m_04, 0);
                        return 0;
                    default:
                        break;
                }
            }
            return 0;
        }

        case 0x393:
        {
            if (m_editMode == 0 && head.command == (dword)m_rightList && m_rightMode == -1)
            {
                strcpy(g_record.name, cursor.edit->text);
                BuildContent();
                VAPI_CMD_OF(m_api)(m_api, 12, 0, m_rightList, 0);
                return 0;
            }

            if (head.command == (dword)m_nameEdit)
            {
                cursor.words += 1;
                strcpy(m_name, cursor.text);
                strcat(m_name, ".ql");
                g_questFile.Create(m_name);
                // The reference copies m_name onto itself here (original no-op).
                strcpy(m_name, m_name);
                BuildMenu();
                wsprintfA(g_textBuffer, aSQl, m_name);
                g_questFile.Open(g_textBuffer);
                BuildQuests();
                BuildMenu();
                m_questList = BuildList(m_questList, m_rect4, aResourceQuests_1, aQl_0);
                VAPI_CMD_OF(m_api)(m_api, 12, 0, m_nameEdit, 0);
            }

            if (head.command == (dword)m_rightList)
            {
                switch (m_rightMode)
                {
                    case 4:
                    {
                        dword val = (dword)atol(cursor.edit->text);
                        AppendDword(val);
                        break;
                    }
                    case 6:
                    {
                        dword len = cursor.edit->value;
                        AppendDword(len);
                        AppendBytes(cursor.edit->text, len);
                        break;
                    }
                    default:
                        return 0;
                }
                break;
            }
            return 0;
        }

        case 0x394:
            return 0;

        case 0x396:
        {
            dword reserved = *cursor.words;
            if (head.command == (dword)m_recordList)
            {
                g_questFile.DeleteRecord((int)reserved);
                BuildQuests();
                return 0;
            }
            if (head.command == (dword)m_contentList)
            {
                switch (reserved)
                {
                    case 2:
                        g_record.begin[0] = 0;
                        BuildContent();
                        break;
                    case 3:
                        g_record.complete[0] = 0;
                        BuildContent();
                        return 0;
                    default:
                        break;
                }
            }
            return 0;
        }

        case 0x1F40:
        {
            AppendDword(cursor.area->value);
            AppendBytes(&cursor.area->info, sizeof(QUEST_AREA_INFO));
            break;
        }

        default:
            return 0;
    }

    BuildWizard();
    if (++m_fieldIndex >= (int)strlen(g_types[m_selectedType].format))
        BuildObjects();
    return 0;
}
