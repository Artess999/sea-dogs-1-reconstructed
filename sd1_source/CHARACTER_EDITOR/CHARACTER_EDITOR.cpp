#include "CHARACTER_EDITOR.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "message_cursor.h"

static void CopyTextBounded(char *destination, int capacity, const char *source)
{
    if (capacity <= 0)
    {
        return;
    }
    if (!source)
    {
        source = "";
    }
    strncpy(destination, source, capacity - 1);
    destination[capacity - 1] = 0;
}

static void CopyFixedText(char *destination, int destinationCapacity, const char *source, int sourceCapacity)
{
    if (destinationCapacity <= 0)
    {
        return;
    }
    if (!source || sourceCapacity <= 0)
    {
        destination[0] = 0;
        return;
    }
    int copyLength = sourceCapacity;
    if (copyLength > destinationCapacity - 1)
    {
        copyLength = destinationCapacity - 1;
    }
    int length = 0;
    while (length < copyLength && source[length] != 0)
    {
        ++length;
    }
    memcpy(destination, source, length);
    destination[length] = 0;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new CHARACTER_EDITOR;
}

BOOL CHARACTER_EDITOR::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_world = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_world)
        return 0;

    m_flags = 1;
    m_api->SetFrameFlags(2);

    m_extra = (void *)m_api->GetCoreInterface(-1);
    if (!m_extra)
        return 0;

    m_addressHandle = -1;
    m_charList = -1;
    m_rightList = -1;
    m_hmenu = -1;
    m_model = -1;
    m_bg = -1;
    m_page = -1;
    m_timer = 5000;
    long i;
    for (i = 0; i < CHARACTER_EDITOR_FIELD_COUNT; ++i)
        m_labelHandles[i] = -1;
    for (i = 0; i < CHARACTER_EDITOR_FIELD_COUNT; ++i)
        m_valueHandles[i] = -1;
    for (i = 0; i < CHARACTER_EDITOR_FIELD_COUNT; ++i)
        m_buttonHandles[i] = -1;
    memset(m_values, 0, sizeof(m_values));
    strcpy(m_name, "none");

    ENGINE_FONT_DATA *widget = (ENGINE_FONT_DATA *)m_api->GetFont(0);
    if (!widget)
        return 0;

    long fontHeight = widget->m_fontHeight;
    long size[2];
    m_api->GetScreenSize(size);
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

long CHARACTER_EDITOR::Execute(dword delta)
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
        GAME_ENTITY *model = (GAME_ENTITY *)m_api->GetEntity(m_model);
        if (model)
        {
            double step = (double)delta * 0.001;
            model->m_dir.y = model->m_dir.y + step;
            m_angle = m_angle + step;
        }
    }
    if (m_angle > 6.283185307179586)
        m_timer = 5000;
    return 0;
}

long CHARACTER_EDITOR::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    if (msg == WM_KEYDOWN && wparam == VK_ESCAPE)
        (VAPI_SEND_MESSAGE_OF(m_extra))(m_extra, MSG_TOOLS_RETURN_TO_MENU, 3, m_id, 0);
    return 0;
}

long CHARACTER_EDITOR::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch (head.type)
    {
        case MSG_XWINDOWS_NOTIFY_ACTION:
        {
            dword menuItem = cursor.PeekWord();
            cursor.SkipWords(2);

            if (head.command == (dword)m_charList)
            {
                cursor.SkipWords(1);
                CopyTextBounded(m_name, sizeof(m_name), cursor.PeekText());
                BuildMenu();
                LoadCharacter(m_name);
                return 0;
            }

            if (head.command == (dword)m_hmenu)
            {
                switch (menuItem)
                {
                    case 2:
                        SaveCharacter();
                        BuildCharacterList();
                        BuildMenu();
                        break;
                    case 3:
                        (VAPI_SEND_MESSAGE_OF(m_extra))(m_extra, MSG_TOOLS_RETURN_TO_MENU, 3, m_id, 0);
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
                BuildDialogList("dialogs", "*.d");
                m_page = 6;
            }
            if (head.command == (dword)m_buttonHandles[5])
            {
                BuildResourceList("MODELS\\CHARACTERS", "*.cff");
                m_page = 5;
            }
            if (head.command == (dword)m_buttonHandles[7])
            {
                BuildResourceList("Ships", "*.shp");
                m_page = 7;
            }
            if (head.command == (dword)m_buttonHandles[8])
            {
                BuildResourceList("Speech", "*.*");
                m_page = 8;
            }
            if (head.command == (dword)m_buttonHandles[9])
            {
                if (m_addressHandle > 0)
                    (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, m_addressHandle, 0);
                m_addressHandle = m_api->CreateEntityDefault("address_maker", 0x200, 0);
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_ENGINE_SET_DATA, m_addressHandle, m_id, "l", m_id);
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
                cursor.SkipWords(1);
                if (m_page >= 0 && m_page < CHARACTER_EDITOR_FIELD_COUNT)
                {
                    CopyTextBounded(m_values[m_page], CHARACTER_EDITOR_FIELD_TEXT_CAPACITY, cursor.PeekText());
                    if (m_page == 5)
                    {
                        _snprintf(g_textBuffer, sizeof(g_textBuffer), "CHARACTERS\\%s", m_values[m_page]);
                        g_textBuffer[sizeof(g_textBuffer) - 1] = 0;
                        CopyTextBounded(m_values[5], CHARACTER_EDITOR_FIELD_TEXT_CAPACITY, g_textBuffer);
                    }
                }
                BuildFields(0);
            }
            return 0;
        }

        case MSG_ADDRESS_MAKER_ADDRESS_RESULT:
            memcpy(&m_islandInfo, cursor.PeekBytes(sizeof(dword)), sizeof(m_islandInfo));
            BuildFields(0);
            return 0;
    }

    return 0;
}

long CHARACTER_EDITOR::Realize(dword delta, long viewportCode)
{
    return 0;
}

int CHARACTER_EDITOR::BuildMenu()
{
    if (m_hmenu > 0)
        m_api->DeleteEntity(m_hmenu);

    RECT_F rect;
    rect.left = 0.0f;
    rect.right = 1.0f;
    rect.top = 0.0f;
    rect.bottom = 0.025f;

    m_hmenu = m_api->CreateEntityDefault("ws_hmenu", 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_hmenu, -1, "l", 0x83);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_hmenu, -1, "s", sizeof(RECT_F), &rect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_hmenu, -1, "ll", m_id, m_api);

    wsprintfA(g_textBuffer, " [ %s ] ", m_name);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_hmenu, -1, "s", strlen(g_textBuffer) + 1,
                                  g_textBuffer);

    for (int i = 0; i < CHARACTER_EDITOR_MENU_COUNT; ++i)
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_hmenu, -1, "s", strlen(g_menuStrings[i]) + 1,
                                      g_menuStrings[i]);
    }

    BuildFields(0);
    return 1;
}

int CHARACTER_EDITOR::BuildCharacterList()
{
    if (m_charList > 0)
        m_api->DeleteEntity(m_charList);

    RECT_F rect = m_rectList;
    m_charList = m_api->CreateEntityDefault("ws_list", 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_charList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_charList, m_id, "s", sizeof(RECT_F), &rect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_charList, m_id, "s", strlen("Characters list") + 1,
                                  "Characters list");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_charList, m_id, "ll", m_id, m_api);

    char FileName[256];
    wsprintfA(FileName, "RESOURCE\\CHARACTERS\\*.mtx");

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(FileName, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
        return 0;

    strcpy(FileName, findData.cFileName);
    FileName[strlen(FileName) - 4] = 0;
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_charList, m_id, "s", strlen(FileName) + 1,
                                  FileName);

    while (FindNextFileA(hFind, &findData))
    {
        strcpy(FileName, findData.cFileName);
        FileName[strlen(FileName) - 4] = 0;
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_charList, m_id, "s", strlen(FileName) + 1,
                                      FileName);
    }
    FindClose(hFind);
    return 1;
}

int CHARACTER_EDITOR::BuildFields(int update)
{

    m_timer = 5000;
    m_angle = 0.0f;
    if (m_bg > 0)
        m_api->DeleteEntity(m_bg);

    RECT_F rect = m_rectBg;
    m_bg = m_api->CreateEntityDefault("ws_background", 2, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_bg, m_id, "l", 3);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_bg, m_id, "s", sizeof(RECT_F), &rect);

    char modelPath[MAX_PATH];
    if (m_values[5][0])
    {
        wsprintfA(modelPath, "%s", m_values[5]);
        if (m_model > 0)
            m_api->DeleteEntity(m_model);
        m_model = m_api->CreateEntityDefault("model", 2, 0);
        GAME_ENTITY *model = (GAME_ENTITY *)m_api->GetEntity(m_model);
        if (model)
        {
            dword anim = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, modelPath);
            model->m_flags |= 0x212;
            model->m_handle = anim;
            model->m_pos.x = 0.3f;
            model->m_pos.y = -0.8f;
            model->m_pos.z = 2.0f;
            model->m_dir.x = 0.0f;
            model->m_dir.y = 3.1415927f;
            model->m_dir.z = 0.0f;
            model->m_radius = m_world->GetBounds(anim, model->m_boundsB.v, model->m_boundsA.v);
            memset(&model->unk_128, 0, sizeof(model->unk_128));
        }
    }

    for (int i = 0; i < CHARACTER_EDITOR_FIELD_COUNT; ++i)
    {
        if (m_labelHandles[i] > 0)
            m_api->DeleteEntity(m_labelHandles[i]);

        float row = (float)i * 0.041f;
        float rowY = row + 0.08;

        memset(&rect, 0, sizeof(rect));
        rect.right = 0.2f;
        rect.bottom = 0.05f;
        rect.Offset(0.32f, rowY);

        m_labelHandles[i] = m_api->CreateEntityDefault("ws_editstring", 0x41, 0);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_labelHandles[i], m_id, "l", 0x180);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_labelHandles[i], m_id, "s", sizeof(RECT_F),
                                      &rect);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_labelHandles[i], m_id, "s",
                                      strlen(g_fieldLabels[i]) + 1, g_fieldLabels[i]);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FONT, m_labelHandles[i], m_id, "l", 1);

        if (m_valueHandles[i] > 0)
        {
            if (!g_fieldFlags[i])
            {
                const char *text = (const char *)(VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_GET_TEXT,
                                                                               m_valueHandles[i], m_id, 0);
                if (text)
                    strcpy(m_values[i], text);
            }
            m_api->DeleteEntity(m_valueHandles[i]);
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

        m_valueHandles[i] = m_api->CreateEntityDefault("ws_editstring", 0x41, 0);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_valueHandles[i], m_id, "l", valueFlags);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_valueHandles[i], m_id, "s", sizeof(RECT_F),
                                      &rect);

        if (i == 9)
        {
            wsprintfA(modelPath, "A:%d on island: %s", m_islandInfo.value, m_islandInfo.name);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_valueHandles[i], m_id, "s",
                                          strlen(modelPath) + 1, modelPath);
        }
        else
        {
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_valueHandles[i], m_id, "s",
                                          strlen(m_values[i]) + 1, m_values[i]);
        }
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FONT, m_valueHandles[i], m_id, "l", 1);

        if (g_fieldFlags[i] == 1)
        {
            if (m_buttonHandles[i] > 0)
                m_api->DeleteEntity(m_buttonHandles[i]);

            memset(&rect, 0, sizeof(rect));
            rect.right = 0.05f;
            rect.bottom = 0.05f;
            float buttonY = row + 0.07;
            rect.Offset(0.27f, buttonY);

            m_buttonHandles[i] = m_api->CreateEntityDefault("ws_button", 0x41, 0);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_buttonHandles[i], m_id, "l", 130);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_buttonHandles[i], m_id, "s", sizeof(RECT_F),
                                          &rect);
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_buttonHandles[i], m_id, "s",
                                          strlen("Set") + 1, "Set");
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_buttonHandles[i], m_id, "ll", m_id,
                                          m_api);
        }
    }
    return 1;
}

dword CHARACTER_EDITOR::DestroyControls()
{
    if (m_bg > 0)
        m_api->DeleteEntity(m_bg);
    long oldModel = m_model;
    m_bg = -1;
    if (oldModel > 0)
        m_api->DeleteEntity(oldModel);
    m_model = -1;

    for (int i = 0; i < CHARACTER_EDITOR_FIELD_COUNT; ++i)
    {
        if (m_labelHandles[i] > 0)
            m_api->DeleteEntity(m_labelHandles[i]);
        m_labelHandles[i] = -1;
        if (m_valueHandles[i] > 0)
            m_api->DeleteEntity(m_valueHandles[i]);
        m_valueHandles[i] = -1;
        if (m_buttonHandles[i] > 0)
            m_api->DeleteEntity(m_buttonHandles[i]);
        m_buttonHandles[i] = -1;
    }
    return 1;
}

int CHARACTER_EDITOR::BuildResourceList(const char *group, const char *filter)
{
    if (m_rightList > 0)
        m_api->DeleteEntity(m_rightList);

    RECT_F rect = m_rectRight;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &rect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen(group) + 1, group);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    char FileName[256];
    wsprintfA(FileName, "RESOURCE\\%s\\%s", group, filter);

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(FileName, &findData);
    if (hFind == INVALID_HANDLE_VALUE)
        return 0;

    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                  strlen(findData.cFileName) + 1, findData.cFileName);
    while (FindNextFileA(hFind, &findData))
    {
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s",
                                      strlen(findData.cFileName) + 1, findData.cFileName);
    }
    FindClose(hFind);
    return 1;
}

int CHARACTER_EDITOR::BuildDialogList(const char *group, const char *filter)
{
    if (m_rightList > 0)
        m_api->DeleteEntity(m_rightList);

    RECT_F rect = m_rectRight;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &rect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen(group) + 1, group);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    char FileName[256];
    int nameLength = strlen(m_values[1]);
    _snprintf(FileName, sizeof(FileName), "RESOURCE\\DIALOGS\\%s_*.d", m_values[1]);
    FileName[sizeof(FileName) - 1] = 0;
    char suffix[MAX_PATH];
    int itemOffset = nameLength + 1;
    if (itemOffset >= (int)sizeof(suffix))
    {
        itemOffset = (int)sizeof(suffix) - 1;
    }
    char *itemText = suffix + itemOffset;

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(FileName, &findData);
    HANDLE hFindFile = hFind;
    if (hFind == INVALID_HANDLE_VALUE)
        return 0;

    _snprintf(suffix, sizeof(suffix), "%slg", findData.cFileName);
    suffix[sizeof(suffix) - 1] = 0;
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen(itemText) + 1,
                                  itemText);

    if (FindNextFileA(hFindFile, &findData))
    {
        do
        {
            _snprintf(suffix, sizeof(suffix), "%slg", findData.cFileName);
            suffix[sizeof(suffix) - 1] = 0;
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen(itemText) + 1,
                                          itemText);
        } while (FindNextFileA(hFindFile, &findData));
    }
    FindClose(hFindFile);
    return 1;
}

int CHARACTER_EDITOR::ShowNations()
{
    if (m_rightList > 0)
        m_api->DeleteEntity(m_rightList);

    RECT_F rect;
    memset(&rect, 0, sizeof(rect));
    rect.left = 0.75f;
    rect.right = 1.0f;
    rect.bottom = 1.0f;
    rect.top = 0.04f;

    m_rightList = m_api->CreateEntityDefault("ws_list", 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &rect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("Nations") + 1,
                                  "Nations");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    IDF idf;
    if (idf.Open("resource\\worlds\\nations.idf"))
    {
        for (int i = 0; i < idf.m_recordCount; ++i)
        {
            const char *name = idf.FindField(i, "name");
            if (name)
            {
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen(name) + 1,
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
        m_api->DeleteEntity(m_rightList);

    RECT_F rect = m_rectRight;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &rect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("Relations") + 1,
                                  "Relations");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    IDF idf;
    if (idf.Open("resource\\worlds\\relations.idf"))
    {
        for (int i = 0; i < idf.m_recordCount; ++i)
        {
            const char *name = idf.FindField(i, "name");
            if (name)
            {
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen(name) + 1,
                                              name);
            }
        }
        idf.Close();
    }
    return 1;
}

dword CHARACTER_EDITOR::SaveCharacter()
{
    IDF idf;

    for (int i = 0; i < CHARACTER_EDITOR_FIELD_COUNT; ++i)
    {
        if (m_valueHandles[i] > 0)
        {
            const char *text =
                (const char *)(VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_GET_TEXT, m_valueHandles[i], m_id, 0);
            if (text)
                CopyTextBounded(m_values[i], CHARACTER_EDITOR_FIELD_TEXT_CAPACITY, text);
        }
    }

    CopyTextBounded(g_characterData.m_profile.m_title, PLAYER_PROFILE_TITLE_CAPACITY, m_values[0]);
    CopyTextBounded(g_characterData.m_profile.m_name, PLAYER_PROFILE_NAME_CAPACITY, m_values[1]);
    CopyTextBounded(g_characterData.m_profile.m_model, PLAYER_PROFILE_MODEL_CAPACITY, m_values[5]);
    CopyTextBounded(g_characterData.m_profile.m_shipName, PLAYER_PROFILE_SHIP_NAME_CAPACITY, m_values[7]);
    CopyTextBounded(g_characterData.m_profile.m_speech, PLAYER_PROFILE_SPEECH_CAPACITY, m_values[8]);
    CopyTextBounded(g_characterData.m_profile.m_dialogFile, PLAYER_PROFILE_DIALOG_FILE_CAPACITY, m_values[6]);

    if (idf.Open("resource\\worlds\\nations.idf"))
    {
        g_characterData.m_profile.m_nation = idf.FindRecord("name", m_values[2]);
        idf.Close();
    }
    if (idf.Open("resource\\worlds\\relations.idf"))
    {
        g_characterData.m_profile.m_relation = idf.FindRecord("name", m_values[3]);
        idf.Close();
    }

    g_characterData.m_rig.m_rigRatio = 1.0f;
    g_characterData.m_ship.m_hullRatio = 1.0f;
    g_characterData.m_profile.m_items[0] = 1000;
    g_characterData.m_profile.m_rankNum = atol(m_values[4]);
    g_characterData.m_profile.m_experience = g_characterData.CalcExperience(g_characterData.m_profile.m_rankNum);
    memcpy(&g_characterData.m_profile.m_location, &m_islandInfo, sizeof(m_islandInfo));

    for (int j = 0; j < (int)(PLAYER_STATS_COUNT); ++j)
        g_characterData.m_block.m_stats[j] = atol(m_values[12 + j]);

    if (strcmp(m_values[10], "NPC") == 0)
    {
        g_characterData.m_profile.m_isPlayer = PLAYER_KIND_NPC;
        g_characterData.m_profile.m_flags &= ~1;
    }
    else if (strcmp(m_values[10], "Undead NPC") == 0)
    {
        g_characterData.m_profile.m_isPlayer = PLAYER_KIND_NPC;
        g_characterData.m_profile.m_flags |= 1;
    }
    else
    {
        g_characterData.m_profile.m_isPlayer = PLAYER_KIND_HUMAN;
        g_characterData.m_profile.m_flags &= ~1;
    }

    for (int k = 0; k < (int)(CHARACTER_EDITOR_RANK_COUNT); ++k)
    {
        if (strcmp(g_ranks[k], m_values[11]) == 0)
        {
            g_characterData.m_slotBlock.m_slot = k - 1;
            break;
        }
    }

    char FileName[256];
    wsprintfA(FileName, "resource\\characters\\%s.mtx", g_characterData.m_profile.m_name);

    DWORD writeInfo[2];
    void *serializedData = g_characterData.Serialize((int *)writeInfo);
    if (serializedData)
    {
        HANDLE hFile =
            CreateFileA(FileName, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            free(serializedData);
            return 0;
        }
        WriteFile(hFile, serializedData, writeInfo[0], &writeInfo[1], NULL);
        CloseHandle(hFile);
        free(serializedData);
    }

    CopyTextBounded(m_name, sizeof(m_name), g_characterData.m_profile.m_title);
    return 1;
}

dword CHARACTER_EDITOR::LoadCharacter(const char *name)
{
    IDF idf;
    char FileName[256];
    wsprintfA(FileName, "resource\\characters\\%s.mtx", name);

    HANDLE hFile =
        CreateFileA(FileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    DWORD fileSize = GetFileSize(hFile, NULL);
    if (fileSize == INVALID_FILE_SIZE || fileSize < sizeof(PLAYER_RECORD))
    {
        CloseHandle(hFile);
        return 0;
    }
    void *serializedData = malloc(fileSize);
    if (!serializedData)
    {
        CloseHandle(hFile);
        return 0;
    }

    DWORD bytesRead;
    BOOL readResult = ReadFile(hFile, serializedData, fileSize, &bytesRead, NULL);
    CloseHandle(hFile);
    if (!readResult || bytesRead != fileSize)
    {
        free(serializedData);
        return 0;
    }
    if (g_characterData.Deserialize(serializedData) != 0)
    {
        free(serializedData);
        return 0;
    }
    free(serializedData);

    DestroyControls();

    int nameLength = strlen(name) + 1;
    if (nameLength > PLAYER_PROFILE_NAME_CAPACITY)
        nameLength = PLAYER_PROFILE_NAME_CAPACITY;
    memcpy(g_characterData.m_profile.m_name, name, nameLength);
    g_characterData.m_profile.m_name[PLAYER_PROFILE_NAME_CAPACITY - 1] = 0;

    CopyFixedText(
        m_values[0],
        CHARACTER_EDITOR_FIELD_TEXT_CAPACITY,
        g_characterData.m_profile.m_title,
        PLAYER_PROFILE_TITLE_CAPACITY);
    CopyFixedText(
        m_values[1],
        CHARACTER_EDITOR_FIELD_TEXT_CAPACITY,
        g_characterData.m_profile.m_name,
        PLAYER_PROFILE_NAME_CAPACITY);
    CopyFixedText(
        m_values[5],
        CHARACTER_EDITOR_FIELD_TEXT_CAPACITY,
        g_characterData.m_profile.m_model,
        PLAYER_PROFILE_MODEL_CAPACITY);
    CopyFixedText(
        m_values[7],
        CHARACTER_EDITOR_FIELD_TEXT_CAPACITY,
        g_characterData.m_profile.m_shipName,
        PLAYER_PROFILE_SHIP_NAME_CAPACITY);
    CopyFixedText(
        m_values[8],
        CHARACTER_EDITOR_FIELD_TEXT_CAPACITY,
        g_characterData.m_profile.m_speech,
        PLAYER_PROFILE_SPEECH_CAPACITY);
    CopyFixedText(
        m_values[6],
        CHARACTER_EDITOR_FIELD_TEXT_CAPACITY,
        g_characterData.m_profile.m_dialogFile,
        PLAYER_PROFILE_DIALOG_FILE_CAPACITY);

    if (idf.Open("resource\\worlds\\nations.idf"))
    {
        const char *nation = idf.FindField(g_characterData.m_profile.m_nation, "name");
        if (nation)
            strcpy(m_values[2], nation);
        idf.Close();
    }
    if (idf.Open("resource\\worlds\\relations.idf"))
    {
        const char *relation = idf.FindField(g_characterData.m_profile.m_relation, "name");
        if (relation)
            strcpy(m_values[3], relation);
        idf.Close();
    }

    wsprintfA(m_values[4], "%d", g_characterData.m_profile.m_rankNum);
    for (int i = 0; i < (int)(PLAYER_STATS_COUNT); ++i)
    {
        wsprintfA(m_values[12 + i], "%d", g_characterData.m_block.m_stats[i]);
    }

    char islandStatusText[256];
    wsprintfA(islandStatusText, "A:%d on island: %s", m_islandInfo.value, m_islandInfo.name);
    strcpy(m_values[9], islandStatusText);

    dword type = g_characterData.m_profile.m_isPlayer;
    memcpy(&m_islandInfo, &g_characterData.m_profile.m_location, sizeof(m_islandInfo));
    if (!type)
    {
        if (g_characterData.m_profile.m_flags & 1)
            strcpy(m_values[10], "Undead NPC");
        else
            strcpy(m_values[10], "NPC");
    }
    else
    {
        strcpy(m_values[10], "Real Palyer");
    }

    int rankIndex = g_characterData.m_slotBlock.m_slot + 1;
    if (rankIndex >= 0 && rankIndex < CHARACTER_EDITOR_RANK_COUNT)
    {
        CopyTextBounded(m_values[11], CHARACTER_EDITOR_FIELD_TEXT_CAPACITY, g_ranks[rankIndex]);
    }
    else
    {
        m_values[11][0] = 0;
        g_characterData.m_slotBlock.m_slot = -1;
    }

    BuildFields(0);
    return 1;
}

int CHARACTER_EDITOR::ShowTypes()
{
    if (m_rightList > 0)
        m_api->DeleteEntity(m_rightList);

    RECT_F rect = m_rectRight;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &rect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("Types") + 1, "Types");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    char typeText[256];
    wsprintfA(typeText, "%s", "NPC");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen(typeText) + 1,
                                  typeText);
    wsprintfA(typeText, "%s", "Real player");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen(typeText) + 1,
                                  typeText);
    wsprintfA(typeText, "%s", "Undead NPC");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen(typeText) + 1,
                                  typeText);
    return 1;
}

int CHARACTER_EDITOR::ShowRanks()
{
    if (m_rightList > 0)
        m_api->DeleteEntity(m_rightList);

    RECT_F rect = m_rectRight;
    m_rightList = m_api->CreateEntityDefault("ws_list", 0x41, 0);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_FLAGS, m_rightList, m_id, "l", 7);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_RECT, m_rightList, m_id, "s", sizeof(RECT_F), &rect);
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_TEXT, m_rightList, m_id, "s", strlen("Ranks") + 1, "Ranks");
    (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_NOTIFY_TARGET, m_rightList, m_id, "ll", m_id, m_api);

    char rankText[256];
    for (int i = 0; i < (int)(CHARACTER_EDITOR_RANK_COUNT); ++i)
    {
        wsprintfA(rankText, "%s", g_ranks[i]);
        (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_SET_STRING, m_rightList, m_id, "s", strlen(rankText) + 1,
                                      rankText);
    }
    return 1;
}
