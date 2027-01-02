#include "QUEST_EDITOR.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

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

__declspec(dllexport) Entity *CreateEntity(char *)
{
    return new QUEST_EDITOR;
}

BOOL QUEST_EDITOR::Init(void *api)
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

    m_editMode = -1;
    m_contentList = -1;
    m_rightList = -1;
    m_questList = -1;
    m_selectedType = -1;
    m_hmenu = -1;
    m_nameEdit = -1;
    m_wizardEdit = -1;
    m_recordList = -1;

    g_widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);
    if (!g_widget)
        return 0;

    m_fontHeight = g_widget->m_fontHeight;
    m_api->GetScreenSize(screenSize);
    m_lineHeight = ((float)m_fontHeight * 2.0f) / screenSize[1];
    strcpy(m_name, "none");
    BuildMenu();

    float middleBottom;
    float lineHeight = m_lineHeight;
    m_leftPaneRect.top = m_lineHeight;
    m_leftPaneRect.left = 0.0f;
    m_leftPaneRect.right = 0.25f;
    m_leftPaneRect.bottom = 1.0f;

    m_rightPaneRect = m_leftPaneRect;
    m_rightPaneRect.left = 0.75f;
    m_rightPaneRect.right = 1.0f;

    middleBottom = 1.0 - lineHeight * 2.0;
    m_wizardRect.left = 0.25f;
    m_wizardRect.right = 0.75f;
    m_wizardRect.bottom = 1.0f;
    m_wizardRect.top = middleBottom;

    m_contentListRect = m_wizardRect;
    m_contentListRect.top = lineHeight;
    m_contentListRect.bottom = middleBottom;

    m_questListRect = m_leftPaneRect;
    m_questList = -1;
    m_questListRect.bottom = 0.5f;

    m_recordListRect = m_leftPaneRect;
    m_recordListRect.top = 0.5f;

    m_questList = BuildList(m_questList, m_questListRect, "RESOURCE\\QUESTS", "*.ql");

    memset(m_buffer, 0, sizeof(m_buffer));
    m_used = 0;
    memset(&g_record, 0, sizeof(g_record));
    BuildContent();
    BuildQuestTypes();
    g_questFile.SetDirectory("resource\\quests");
    return 1;
}

long QUEST_EDITOR::Execute(dword)
{
    m_building = 0;
    return 0;
}

long QUEST_EDITOR::Realize(dword delta, long viewportCode)
{
    return 0;
}

long QUEST_EDITOR::ProcessMessage(dword msg, dword wparam, dword)
{
    if (msg == WM_KEYDOWN && wparam == VK_ESCAPE)
        (VAPI_SEND_MESSAGE_OF(m_eventApi))(m_eventApi, MSG_TOOLS_RETURN_TO_MENU, 3, m_id, 0);
    return 0;
}

long QUEST_EDITOR::ProcessMessage(LPBYTE pData)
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
            dword selectedIndex = cursor.PeekWord();
            cursor.SkipWords(2);

            (VAPI_SEND_MESSAGE_OF(m_eventApi))(m_eventApi, MSG_ENGINE_CLEAR_EVENTS, 2, m_id, 0);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_STOP_LAYER, 0, m_id, 0);

            if (head.command == (dword)m_contentList)
            {
                switch (selectedIndex)
                {
                    case 0:
                        m_editMode = 0;
                        m_rightMode = -1;
                        m_rightList = CreateEdit(m_rightList, m_rightPaneRect);
                        break;
                    case 1:
                        m_editMode = 1;
                        m_used = 0;
                        BuildWizard();
                        BuildQuestTypes();
                        break;
                    case 2:
                        m_editMode = 2;
                        m_rightList = BuildList(m_rightList, m_rightPaneRect, "RESOURCE\\ACTIONS", "*.a");
                        break;
                    case 3:
                        m_editMode = 3;
                        m_rightList = BuildList(m_rightList, m_rightPaneRect, "RESOURCE\\ACTIONS", "*.a");
                        break;
                    case 4:
                        m_editMode = -1;
                        g_record.data = m_buffer;
                        g_record.size = m_used;
                        g_questFile.SaveRecord(&g_record);
                        BuildQuests();
                        break;
                    case 5:
                        m_editMode = -1;
                        g_record.data = m_buffer;
                        g_record.size = m_used;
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
                int recordIndex = (int)selectedIndex;
                g_questFile.Load(recordIndex);
                LoadContent(recordIndex);
                return 0;
            }

            if (head.command == (dword)m_questList)
            {
                CopyBoundedText(m_name, sizeof(m_name), MessagePayloadView<QUEST_MESSAGE_LIST_TAIL>(cursor)->text);
                BuildMenu();
                _snprintf(g_textBuffer, sizeof(g_textBuffer), "%s.ql", m_name);
                g_textBuffer[sizeof(g_textBuffer) - 1] = 0;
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
                            CopyBoundedText(
                                g_record.begin,
                                sizeof(g_record.begin),
                                MessagePayloadView<QUEST_MESSAGE_LIST_TAIL>(cursor)->text);
                            BuildContent();
                            return 0;
                        case 3:
                            cursor.SkipBytes(4);
                            CopyBoundedText(g_record.complete, sizeof(g_record.complete), cursor.PeekText());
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
                        if (m_used < (int)sizeof(m_buffer))
                        {
                            m_buffer[m_used] = (char)selectedIndex;
                            ++m_used;
                        }
                        BuildWizard();
                        break;
                    case 1:
                        m_fieldIndex = 0;
                        if ((int)selectedIndex >= 26)
                        {
                            if (m_editMode == 1)
                            {
                                g_record.size = m_used;
                                g_record.data = m_buffer;
                            }
                            BuildContent();
                            return 0;
                        }
                        m_selectedType = selectedIndex;
                        if (m_used < (int)sizeof(m_buffer))
                        {
                            m_buffer[m_used] = (char)selectedIndex;
                            ++m_used;
                        }
                        BuildWizard();
                        m_building = 1;
                        switch (selectedIndex)
                        {
                            case 16:
                            case 18:
                                m_rightMode = 6;
                                m_rightList = CreateEdit(m_rightList, m_rightPaneRect);
                                break;
                            case 8:
                            case 12:
                            case 20:
                                m_rightMode = 4;
                                m_rightList = CreateEdit(m_rightList, m_rightPaneRect);
                                break;
                            case 7:
                                m_rightMode = 5;
                                if (m_rightList > 0)
                                    VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);
                                m_rightList = m_api->CreateEntityDefault("address_maker", 0x200, 0);
                                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_rightList, m_id, "l", m_id);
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
                                m_rightList = BuildList(m_rightList, m_rightPaneRect, g_resources[selectedIndex].dir,
                                                        g_resources[selectedIndex].filter);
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
                        AppendDword(selectedIndex);
                        BuildWizard();
                        int formatLength = (int)strlen(g_types[m_selectedType].format);
                        ++m_fieldIndex;
                        if (m_fieldIndex >= formatLength)
                            BuildObjects();
                        break;
                    }
                    case 2:
                    {
                        dword textLength = MessagePayloadView<QUEST_MESSAGE_LIST_TAIL>(cursor)->length;
                        AppendDword(textLength);
                        AppendBytes(MessagePayloadView<QUEST_MESSAGE_LIST_TAIL>(cursor)->text, textLength);
                        BuildWizard();
                        int formatLength = (int)strlen(g_types[m_selectedType].format);
                        ++m_fieldIndex;
                        if (m_fieldIndex >= formatLength)
                            BuildObjects();
                        else if (g_types[m_selectedType].format[m_fieldIndex] == 'l')
                        {
                            m_rightMode = 4;
                            m_rightList = CreateEdit(m_rightList, m_rightPaneRect);
                        }
                        break;
                    }
                    default:
                        break;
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
        {
            if (m_editMode == 0 && head.command == (dword)m_rightList && m_rightMode == -1)
            {
                CopyBoundedText(
                    g_record.name,
                    sizeof(g_record.name),
                    MessagePayloadView<QUEST_MESSAGE_EDIT>(cursor)->text);
                BuildContent();
                VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_rightList, 0);
                return 0;
            }

            if (head.command == (dword)m_nameEdit)
            {
                cursor.SkipWords(1);
                CopyBoundedText(m_name, sizeof(m_name) - strlen(".ql"), cursor.PeekText());
                AppendBoundedText(m_name, sizeof(m_name), ".ql");
                g_questFile.Create(m_name);
                BuildMenu();
                _snprintf(g_textBuffer, sizeof(g_textBuffer), "%s.ql", m_name);
                g_textBuffer[sizeof(g_textBuffer) - 1] = 0;
                g_questFile.Open(g_textBuffer);
                BuildQuests();
                BuildMenu();
                m_questList = BuildList(m_questList, m_questListRect, "RESOURCE\\QUESTS", "*.ql");
                VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_nameEdit, 0);
            }

            if (head.command == (dword)m_rightList)
            {
                switch (m_rightMode)
                {
                    case 4:
                    {
                        AppendDword((dword)atol(MessagePayloadView<QUEST_MESSAGE_EDIT>(cursor)->text));
                        break;
                    }
                    case 6:
                    {
                        dword textLength = MessagePayloadView<QUEST_MESSAGE_EDIT>(cursor)->value;
                        AppendDword(textLength);
                        AppendBytes(MessagePayloadView<QUEST_MESSAGE_EDIT>(cursor)->text, textLength);
                        BuildWizard();
                        int formatLength = (int)strlen(g_types[m_selectedType].format);
                        ++m_fieldIndex;
                        if (m_fieldIndex >= formatLength)
                            BuildObjects();
                        return 0;
                    }
                    default:
                        return 0;
                }
                break;
            }
            return 0;
        }

        case MSG_XWINDOWS_LIST_CONTEXT:
            return 0;

        case MSG_XWINDOWS_LIST_ACTIVATE:
        {
            dword selectedIndex = cursor.PeekWord();
            if (head.command == (dword)m_recordList)
            {
                g_questFile.DeleteRecord((int)selectedIndex);
                BuildQuests();
                return 0;
            }
            if (head.command == (dword)m_contentList)
            {
                switch (selectedIndex)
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

        case MSG_ADDRESS_MAKER_ADDRESS_RESULT:
        {
            AppendDword(MessagePayloadView<QUEST_MESSAGE_AREA>(cursor)->value);
            AppendBytes(&MessagePayloadView<QUEST_MESSAGE_AREA>(cursor)->info, sizeof(AREA_INFO));
            break;
        }

        default:
            return 0;
    }

    BuildWizard();
    int formatLength = (int)strlen(g_types[m_selectedType].format);
    ++m_fieldIndex;
    if (m_fieldIndex >= formatLength)
        BuildObjects();
    return 0;
}
