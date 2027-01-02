#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "CORE.h"
#include "byte_ops.h"

enum
{
    CORE_ACTION_CRLF_LENGTH = 2
};

CORE_ACTION::CORE_ACTION()
{
    m_api = 0;
    m_dispatch = 0;
    m_interfaceValue = 0;
    m_window = -1;
    m_logEnabled = 0;
    m_msgTerminal = -1;
}

int CORE_ACTION::SetData(PLAYER *current, PLAYER **players, int playerCount, int audioService)
{
    m_currentPlayer = current;
    m_players = players;
    m_playerCount = playerCount;
    m_audioService = audioService;
    return 1;
}

void CORE_ACTION::LogMessage(int, const char *text)
{
    int handle = m_api->FindEntityByName("message_terminal", 0);
    m_msgTerminal = handle;
    if (handle < 0)
        m_msgTerminal = m_api->CreateEntityDefault("message_terminal", 510, 0);
    VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_DATA, m_msgTerminal, 0, "s", (dword)strlen(text) + 1, text);
}

void CORE_ACTION::LogActionMessage(const char *text)
{
    int handle = m_api->FindEntityByName(g_actionLogTerminalLookup, 0);
    m_msgTerminal = handle;
    if (handle < 0)
        m_msgTerminal = m_api->CreateEntityDefault(g_actionLogTerminalCreate, 510, 0);
    VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_DATA, m_msgTerminal, 0, g_actionLogArgType,
                                (dword)strlen(text) + 1, text);
}

void CORE_ACTION::SetInterface(VAPI *api, int interfaceValue)
{
    m_interfaceValue = interfaceValue;
    m_api = api;
    if (api)
    {
        VAPI_SEND_MESSAGE_OF(api)(api, MSG_WSPOPUP_SET_COUNTDOWN, m_window, 0, "l", interfaceValue);
    }
}

int CORE_ACTION::LoadAction(VAPI *api, const char *name)
{
    if (!name)
        return 0;
    if (!*name)
        return 0;
    if (!api)
        return 0;
    m_api = api;
    m_dispatch = (VAPI *)m_api->GetCoreInterface(-1);
    if (!m_dispatch)
        return 0;

    RECT_F rect;
    rect.left = 0.5f;
    rect.right = 1.0f;
    rect.bottom = rect.top = 0.0f;
    int window = m_api->CreateEntity("wspopup2", "wspopup", 0, -1, 512, 0);
    m_window = window;

    VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_DATA, window, 0, "ss", sizeof(rect), &rect,
                                (dword)strlen("gorod_cff1") + 1, "gorod_cff1");
    VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_WSPOPUP_SET_COUNTDOWN, m_window, 0, "l", 5000);

    wsprintfA(m_text, "Action: %s.a", name);
    if (m_logEnabled)
    {
        int handle = m_api->FindEntityByName(g_actionLogTerminalLookup, 0);
        m_msgTerminal = handle;
        if (handle < 0)
            m_msgTerminal = m_api->CreateEntityDefault(g_actionLogTerminalCreate, 510, 0);
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_DATA, m_msgTerminal, 0, g_actionLogArgType,
                                    (dword)strlen(m_text) + 1, m_text);
    }

    wsprintfA(m_text, "RESOURCE\\ACTIONS\\%s.a", name);
    HANDLE fileHandle = CreateFileA(m_text, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
    {
        wsprintfA(m_text, "Missing action file: %s", name);
        return 0;
    }
    int size = (int)GetFileSize(fileHandle, 0);
    if (size == -1)
    {
        wsprintfA(m_text, "Invalid action file: %s", name);
        int handle = m_api->FindEntityByName(g_actionLogTerminalLookup, 0);
        m_msgTerminal = handle;
        if (handle < 0)
            m_msgTerminal = m_api->CreateEntityDefault(g_actionLogTerminalCreate, 510, 0);
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_ENGINE_SET_DATA, m_msgTerminal, 0, g_actionLogArgType,
                                    (dword)strlen(m_text) + 1, m_text);
        CloseHandle(fileHandle);
        return 0;
    }
    char *fileData = (char *)malloc(size);
    if (!fileData)
        return 0;
    DWORD read;
    ReadFile(fileHandle, fileData, size, &read, 0);
    CloseHandle(fileHandle);
    if (read != (DWORD)size)
    {
        free(fileData);
        return 0;
    }
    byte rotate = 0;
    for (int i = 0; i < size; ++i)
    {
        fileData[i] = (char)RotateRightByte((byte)fileData[i], rotate);
        ++rotate;
        if (rotate == 8)
        {
            rotate = 0;
        }
    }
    int lineStart = 0;
    int pos = 0;
    int inLine = 0;
    while (pos < size)
    {
        if (inLine)
        {
            char ch = fileData[pos];
            if (ch != '\n' && ch != '\r')
            {
                inLine = 0;
                lineStart = pos;
            }
            else
            {
                ++pos;
                continue;
            }
        }
        char ch = fileData[pos];
        if (ch == '\n' || ch == '\r')
        {
            fileData[pos] = 0;
            char *line = &fileData[lineStart];
            if (line[0] != '/')
                RunAction(line);
            inLine = 1;
        }
        ++pos;
    }
    free(fileData);
    return 1;
}

void CORE_ACTION::GetGoodsText(char *name, const char *key, char *out)
{
    IDF idf;
    if (!out)
        return;
    if (!key)
        return;
    if (!name)
        return;
    strcpy(out, key);
    ENGINE_CONFIG *env = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (!env)
        return;

    char fileName[MAX_PATH];
    if (_strcmpi(name, "items") == 0)
    {
        wsprintfA(fileName, "resource\\worlds\\%s.idf", name);
        if (!idf.Open(fileName))
            return;
        int recordIndex = idf.FindKey(key);
        const char *desc = idf.FindField(recordIndex, "Description");
        if (!desc)
            return;
        wsprintfA(fileName, "resource\\texts\\%s\\goods\\%s\\%s.nme", env->language, name, desc);
    }
    else
    {
        wsprintfA(fileName, "resource\\texts\\%s\\goods\\%s\\%s.nme", env->language, name, key);
    }
    HANDLE fileHandle = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (fileHandle != INVALID_HANDLE_VALUE)
    {
        int size = (int)GetFileSize(fileHandle, 0);
        if (size != -1)
        {
            if (size >= 260)
                size = 259;
            DWORD got;
            ReadFile(fileHandle, fileName, size, &got, 0);
            fileName[size] = 0;
            strcpy(out, fileName);
        }
        CloseHandle(fileHandle);
    }
}

#include "b_run_internal.h"

int CORE_ACTION::RunAction(char *text)
{
    IDF idf;
    char firstArg[260];
    PLAYER_LOCATION loc;
    char secondArg[260];
    char goodsText[260];
    char dialogName[260];
    char nodeName[260];
    char linkName[260];
    int amount;
    DWORD got;
    int length = 0;
    while (text[length])
        ++length;
    dword pos;
    int slot = 0;
    int cmd = FindCommand(text, &pos);
    int remain = length - (int)pos;
    if (cmd < 0)
        return 0;
    char *cur = &text[pos];
    if (remain > 0)
    {
        for (;;)
        {
            int moved;
            do
            {
                moved = 0;
                for (int i = 0; i < (int)(CORE_TOKEN_DELIMITER_COUNT); ++i)
                {
                    if (*cur == g_tokenDelimiters[i])
                    {
                        ++cur;
                        --remain;
                        moved = 1;
                    }
                }
            } while (moved);
            if (remain <= 0)
                break;

            int desc = FindArgDesc(cur, &pos);
            g_scriptArgs[slot].type = desc;
            cur += pos + 1;
            int rem = -1 - (int)pos + remain;
            if (desc < 0)
                return 0;
            if (!ParseQuotedValue(&cur, &rem, g_scriptArgs[slot].text, CORE_SCRIPT_ARG_TEXT_CAPACITY))
            {
                return 0;
            }
            ++slot;
            if (slot >= CORE_SCRIPT_ARG_COUNT)
                return 0;
            int curType = g_scriptArgs[slot - 1].type;
            if (curType == CORE_ACTION_ARG_ITEM || curType == CORE_ACTION_ARG_GOODS)
            {
                g_scriptArgs[slot].type = CORE_ACTION_ARG_QUANTITY;
                if (!ParseQuotedValue(&cur, &rem, g_scriptArgs[slot].text, CORE_SCRIPT_ARG_TEXT_CAPACITY))
                {
                    return 0;
                }
                ++slot;
                if (slot >= CORE_SCRIPT_ARG_COUNT)
                    return 0;
            }
            if (rem <= 0)
                break;
            remain = rem;
        }
    }

    switch (cmd)
    {
        case CORE_ACTION_CMD_CLOSE:
            switch (g_scriptArgs[0].type)
            {
                case CORE_ACTION_ARG_GAME:
                {
                    VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_CORE_PLAY_CINEMA, 5, -1, "s",
                                                     (dword)strlen(g_scriptArgs[0].text) + 1, g_scriptArgs[0].text);
                    break;
                }
                default:
                    break;
            }
            break;

        case CORE_ACTION_CMD_ADD:
            switch (g_scriptArgs[0].type)
            {
                case CORE_ACTION_ARG_PERSON:
                {
                    int playerIndex = FindPlayerByName(this, g_scriptArgs[0].text);
                    if (playerIndex >= 0)
                    {
                        m_currentPlayer->AddChild(m_players[playerIndex]);
                        PLAYER *player = m_players[playerIndex];
                        int saved = m_currentPlayer->m_profile.m_nation;
                        player->m_profile.m_originalNation = player->m_profile.m_nation;
                        player->m_profile.m_nation = saved;
                        wsprintfA(firstArg, g_eventText[15], player->m_profile.m_title);
                        LogActionMessage(firstArg);
                        VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_ENGINE_EVENT, 5, -1, "l",
                                                         ENGINE_EVENT_OFFICER_JOINED);
                    }
                    break;
                }
                case CORE_ACTION_ARG_OFFICER:
                {
                    int playerIndex = FindPlayerByName(this, g_scriptArgs[0].text);
                    if (playerIndex >= 0)
                    {
                        int slotIdx = m_players[playerIndex]->m_slotBlock.m_slot;
                        if (slotIdx >= 0 && slotIdx < PLAYER_SLOT_CAPACITY)
                        {
                            PLAYER *old = m_currentPlayer->m_slotBlock.m_slots[slotIdx];
                            if (old)
                            {
                                VAPI_SEND_COMMAND_OF(m_dispatch)(m_dispatch, MSG_CORE_LOAD_ACTION, 5, -1, "s",
                                                                 (dword)strlen(old->m_profile.m_name) + 1,
                                                                 old->m_profile.m_name);
                                m_currentPlayer->RemoveChildSlot(m_currentPlayer->m_slotBlock.m_slots[slotIdx]);
                            }
                        }
                        m_currentPlayer->SetChildSlot(m_players[playerIndex]);
                        wsprintfA(firstArg, g_eventText[13], m_players[playerIndex]->m_profile.m_title);
                        LogActionMessage(firstArg);
                    }
                    break;
                }
                case CORE_ACTION_ARG_ITEM:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    amount = atol(g_scriptArgs[1].text);
                    if (_strcmpi(firstArg, "money") == 0)
                    {
                        wsprintfA(m_text, g_eventText[8], amount);
                    }
                    else
                    {
                        GetGoodsText("items", firstArg, goodsText);
                        wsprintfA(m_text, g_eventText[6], goodsText);
                    }
                    LogActionMessage(m_text);
                    m_currentPlayer->AddItem(firstArg, amount);
                    VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_ENGINE_EVENT, 5, -1, "l",
                                                     ENGINE_EVENT_ITEM_CHANGED);
                    break;
                }
                case CORE_ACTION_ARG_GOODS:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    amount = atol(g_scriptArgs[1].text);
                    GetGoodsText("goods", firstArg, goodsText);
                    wsprintfA(m_text, g_eventText[10], amount, goodsText);
                    LogActionMessage(m_text);
                    m_currentPlayer->AddGoods(firstArg, amount);
                    VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_ENGINE_EVENT, 5, -1, "l",
                                                     ENGINE_EVENT_GOODS_CHANGED);
                    break;
                }
                case CORE_ACTION_ARG_RECORD:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    char marker[4] = {13, 10, 13, 10};
                    wsprintfA(m_text, "RESOURCE\\TEXTS\\RECORDS\\%s.rcd", firstArg);
                    HANDLE fileHandle = CreateFileA(m_text, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
                    if (fileHandle == INVALID_HANDLE_VALUE)
                    {
                        wsprintfA(m_text, "Missing record file: %s", firstArg);
                        LogActionMessage(m_text);
                    }
                    else
                    {
                        DWORD size = GetFileSize(fileHandle, 0);
                        if (size == INVALID_FILE_SIZE)
                        {
                            wsprintfA(m_text, "Invalid record file: %s", firstArg);
                            LogActionMessage(m_text);
                        }
                        else
                        {
                            char *fileData = (char *)malloc(size + sizeof(char));
                            if (!fileData)
                            {
                                CloseHandle(fileHandle);
                                wsprintfA(m_text, "AP Error on file: %s", firstArg);
                                LogActionMessage(m_text);
                                return 1;
                            }
                            DWORD got;
                            ReadFile(fileHandle, fileData, size, &got, 0);
                            fileData[size] = 0;
                            CloseHandle(fileHandle);
                            wsprintfA(m_text, "RESOURCE\\QUESTS\\english.qst");
                            HANDLE out = CreateFileA(m_text, 0x40000000u, 1u, 0, 4u, 0x80u, 0);
                            if (out == INVALID_HANDLE_VALUE)
                            {
                                free(fileData);
                                wsprintfA(m_text, "Missing quest file");
                                LogActionMessage(m_text);
                                return 1;
                            }
                            SetFilePointer(out, 0, 0, 2);
                            if (m_currentPlayer)
                                m_currentPlayer->m_date.Format(m_text);
                            else
                                wsprintfA(m_text, "Missing player pointer in module CORE");
                            DWORD written;
                            WriteFile(out, m_text, (dword)strlen(m_text), &written, 0);
                            WriteFile(out, marker, sizeof(marker[0]) * CORE_ACTION_CRLF_LENGTH, &written, 0);
                            WriteFile(out, fileData, size, &written, 0);
                            WriteFile(out, marker, sizeof(marker), &written, 0);
                            CloseHandle(out);
                            free(fileData);
                            wsprintfA(m_text, g_eventText[5]);
                            LogActionMessage(m_text);
                        }
                    }
                    return 1;
                }
                case CORE_ACTION_ARG_EXPERIENCE:
                {
                    amount = atol(g_scriptArgs[0].text);
                    wsprintfA(m_text, g_eventText[4], amount);
                    LogActionMessage(m_text);
                    m_currentPlayer->UpdateExperience(amount);
                    break;
                }
                case CORE_ACTION_ARG_REPUTATION:
                {
                    amount = atol(g_scriptArgs[0].text);
                    wsprintfA(m_text, g_eventText[17], amount);
                    LogActionMessage(m_text);
                    m_currentPlayer->m_profile.m_reputation += amount;
                    break;
                }
                case CORE_ACTION_ARG_HULL_HP:
                {
                    amount = atol(g_scriptArgs[0].text);
                    wsprintfA(m_text, "%d hull points repaired", amount);
                    LogActionMessage(m_text);
                    PLAYER *player = m_currentPlayer;
                    player->m_ship.m_hullCur += amount;
                    if (player->m_ship.m_hullCur > player->m_ship.m_hullMax)
                        player->m_ship.m_hullCur = player->m_ship.m_hullMax;
                    if (player->m_ship.m_hullMax)
                        player->m_ship.m_hullRatio = (float)player->m_ship.m_hullCur / (float)player->m_ship.m_hullMax;
                    break;
                }
                case CORE_ACTION_ARG_TEAM_HP:
                {
                    amount = atol(g_scriptArgs[0].text);
                    wsprintfA(m_text, "+ %d team members", amount);
                    LogActionMessage(m_text);
                    PLAYER *player = m_currentPlayer;
                    player->m_ship.m_crewCur += amount;
                    if (player->m_ship.m_crewCur > player->m_ship.m_crewMax)
                        player->m_ship.m_crewCur = player->m_ship.m_crewMax;
                    if (player->m_ship.m_crewMax)
                        player->m_ship.m_crewRatio = (float)player->m_ship.m_crewCur / (float)player->m_ship.m_crewMax;
                    break;
                }
                default:
                    break;
            }
            break;

        case CORE_ACTION_CMD_DELETE:
            switch (g_scriptArgs[0].type)
            {
                case CORE_ACTION_ARG_PERSON:
                {
                    strcpy(m_text, g_scriptArgs[0].text);
                    int playerIndex = FindPlayerByName(this, m_text);
                    if (playerIndex >= 0)
                    {
                        m_currentPlayer->RemoveChild(m_players[playerIndex]);
                        PLAYER *player = m_players[playerIndex];
                        player->m_profile.m_nation = player->m_profile.m_originalNation;
                        wsprintfA(firstArg, g_eventText[16], player->m_profile.m_title);
                        LogActionMessage(firstArg);
                        if (m_api)
                        {
                            int squadControlHandle = m_api->FindEntityByName("squad_control", 0);
                            VAPI_SEND_COMMAND_OF(m_api)(m_api, MSG_ENGINE_SET_DATA, squadControlHandle, 0, 0);
                        }
                    }
                    break;
                }
                case CORE_ACTION_ARG_OFFICER:
                {
                    strcpy(m_text, g_scriptArgs[0].text);
                    int playerIndex = FindPlayerByName(this, m_text);
                    if (playerIndex >= 0)
                    {
                        m_currentPlayer->RemoveChildSlot(m_players[playerIndex]);
                        wsprintfA(firstArg, g_eventText[14], m_players[playerIndex]->m_profile.m_title);
                        LogActionMessage(firstArg);
                    }
                    break;
                }
                case CORE_ACTION_ARG_ITEM:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    amount = atol(g_scriptArgs[1].text);
                    if (_strcmpi(firstArg, "money") == 0)
                    {
                        wsprintfA(m_text, g_eventText[9], amount);
                    }
                    else
                    {
                        GetGoodsText("items", firstArg, goodsText);
                        wsprintfA(m_text, g_eventText[7], goodsText);
                    }
                    LogActionMessage(m_text);
                    m_currentPlayer->AddItem(firstArg, -amount);
                    VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_ENGINE_EVENT, 5, -1, "l",
                                                     ENGINE_EVENT_ITEM_CHANGED);
                    break;
                }
                case CORE_ACTION_ARG_GOODS:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    amount = atol(g_scriptArgs[1].text);
                    GetGoodsText("goods", firstArg, goodsText);
                    wsprintfA(m_text, g_eventText[11], amount, goodsText);
                    LogActionMessage(m_text);
                    m_currentPlayer->AddGoods(firstArg, -amount);
                    VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_ENGINE_EVENT, 5, -1, "l",
                                                     ENGINE_EVENT_GOODS_CHANGED);
                    break;
                }
                case CORE_ACTION_ARG_EXPERIENCE:
                {
                    amount = atol(g_scriptArgs[0].text);
                    wsprintfA(m_text, "%d exp points removed", amount);
                    LogActionMessage(m_text);
                    m_currentPlayer->UpdateExperience(-amount);
                    break;
                }
                case CORE_ACTION_ARG_REPUTATION:
                {
                    amount = atol(g_scriptArgs[0].text);
                    wsprintfA(m_text, g_eventText[18], amount);
                    LogActionMessage(m_text);
                    m_currentPlayer->m_profile.m_reputation -= amount;
                    break;
                }
                default:
                    break;
            }
            break;

        case CORE_ACTION_CMD_SET_FOR:
            switch (g_scriptArgs[0].type)
            {
                case CORE_ACTION_ARG_STORY_LINE:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    if (g_scriptArgs[1].type == CORE_ACTION_ARG_QUEST)
                    {
                        strcpy(secondArg, g_scriptArgs[1].text);
                        VAPI_SEND_COMMAND_OF(m_dispatch)(m_dispatch, MSG_CORE_SET_STORYLINE_QUEST, 5, -1, "ss",
                                                         (dword)strlen(firstArg) + 1, firstArg,
                                                         (dword)strlen(secondArg) + 1, secondArg);
                        wsprintfA(m_text, "Quest %s assigned for line %s", secondArg, firstArg);
                        if (m_logEnabled)
                            LogActionMessage(m_text);
                    }
                    break;
                }
                case CORE_ACTION_ARG_LOCATION:
                {
                    ParseLocation(&loc, g_scriptArgs[0].text);
                    if (g_scriptArgs[1].type == CORE_ACTION_ARG_PLAYSIDE)
                    {
                        strcpy(secondArg, g_scriptArgs[1].text);
                        idf.Open("resource\\worlds\\nations.idf");
                        amount = idf.FindRecord("name", secondArg);
                        idf.Close();
                        if (amount >= 0)
                        {
                            VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_CORE_SET_ISLAND_NATION, 5, -1, "sl",
                                                             sizeof(loc), &loc, amount);
                        }
                    }
                    break;
                }
                case CORE_ACTION_ARG_PERSON:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    int playerIndex = FindPlayerByName(this, firstArg);
                    if (playerIndex >= 0)
                    {
                        switch (g_scriptArgs[1].type)
                        {
                            case CORE_ACTION_ARG_ITEM:
                            {
                                strcpy(secondArg, g_scriptArgs[1].text);
                                amount = atol(g_scriptArgs[2].text);
                                m_players[playerIndex]->AddItem(secondArg, amount);
                                wsprintfA(m_text, "Item %s (%d) transfered to %s", secondArg, amount, firstArg);
                                if (m_logEnabled)
                                    LogActionMessage(m_text);
                                break;
                            }
                            case CORE_ACTION_ARG_DIALOG:
                            {
                                strcpy(secondArg, g_scriptArgs[1].text);
                                strcat(secondArg, ".dlg");
                                strcpy(m_players[playerIndex]->m_profile.m_dialogFile, secondArg);
                                wsprintfA(m_text, "Dialog %s assigned for %s", secondArg, firstArg);
                                if (m_logEnabled)
                                    LogActionMessage(m_text);
                                break;
                            }
                            case CORE_ACTION_ARG_LOCATION:
                            {
                                ParseLocation(&loc, g_scriptArgs[1].text);
                                VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_CORE_SET_PLAYER_LOCATION, 5, -1, "ls",
                                                                 playerIndex, sizeof(loc), &loc);
                                wsprintfA(m_text, "%s teleporting to A%d on %s", firstArg, loc.m_type, loc.m_name);
                                if (m_logEnabled)
                                    LogActionMessage(m_text);
                                break;
                            }
                            case CORE_ACTION_ARG_MODEL:
                            {
                                strcpy(secondArg, g_scriptArgs[1].text);
                                wsprintfA(m_text, "characters\\%s.cff", secondArg);
                                strcpy(m_players[playerIndex]->m_profile.m_model, m_text);
                                wsprintfA(m_text, "Model %s assigned for %s", secondArg, firstArg);
                                if (m_logEnabled)
                                    LogActionMessage(m_text);
                                break;
                            }
                            case CORE_ACTION_ARG_PLAYSIDE:
                            {
                                strcpy(secondArg, g_scriptArgs[1].text);
                                idf.Open("resource\\worlds\\nations.idf");
                                amount = idf.FindRecord("name", secondArg);
                                idf.Close();
                                if (amount < 0)
                                    amount = 0;
                                PLAYER *otherPlayer = m_players[playerIndex];
                                int oldNation = otherPlayer->m_profile.m_nation;
                                otherPlayer->m_profile.m_nation = amount;
                                for (int k = 0; k < (int)(PLAYER_CHILD_CAPACITY); ++k)
                                {
                                    if (otherPlayer->m_children[k])
                                        otherPlayer->m_children[k]->m_profile.m_nation = amount;
                                }
                                wsprintfA(m_text, "Nation %s assigned for %s", secondArg, firstArg);
                                if (m_logEnabled)
                                    LogActionMessage(m_text);
                                VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_CORE_UPDATE_NATION_MARQUE, 5, -1, "ll",
                                                                 playerIndex, oldNation);
                                break;
                            }
                            case CORE_ACTION_ARG_SHIP:
                            {
                                strcpy(secondArg, g_scriptArgs[1].text);
                                wsprintfA(m_text, "RESOURCE\\SHIPS\\%s.shp", secondArg);
                                HANDLE fileHandle = CreateFileA(m_text, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
                                if (fileHandle == INVALID_HANDLE_VALUE)
                                    break;
                                ReadFile(fileHandle, &amount, sizeof(amount), &got, 0);
                                ReadFile(fileHandle, &m_players[playerIndex]->m_ship,
                                         sizeof(m_players[playerIndex]->m_ship), &got, 0);
                                ReadFile(fileHandle, &m_players[playerIndex]->m_shipSkills,
                                         sizeof(m_players[playerIndex]->m_shipSkills), &got, 0);
                                CloseHandle(fileHandle);
                                wsprintfA(m_text, g_eventText[19], secondArg);
                                LogActionMessage(m_text);
                                break;
                            }
                        default:
                            break;
                        }
                    }
                    break;
                }
                default:
                    break;
            }
            break;

        case CORE_ACTION_CMD_PLAY:
            if (g_scriptArgs[0].type == CORE_ACTION_ARG_ENGINE_MOVIE)
            {
                strcpy(firstArg, g_scriptArgs[0].text);
                VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_CORE_SHOW_INTERFACE, 5, 0, "ss",
                                                 (dword)strlen("cinema") + 1, "cinema", (dword)strlen(firstArg) + 1,
                                                 firstArg);
            }
            break;

        case CORE_ACTION_CMD_LAUNCH:
            switch (g_scriptArgs[0].type)
            {
                case CORE_ACTION_ARG_STORY_LINE:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    VAPI_SEND_COMMAND_OF(m_dispatch)(m_dispatch, MSG_CORE_LOAD_QUEST, 5, -1, "s",
                                                     (dword)strlen(firstArg) + 1, firstArg);
                    wsprintfA(m_text, "Story line '%s' opened", firstArg);
                    if (m_logEnabled)
                        LogActionMessage(m_text);
                    break;
                }
                case CORE_ACTION_ARG_INTERFACE:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    strcpy(secondArg, g_scriptArgs[1].text);
                    VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_CORE_SHOW_INTERFACE, 5, 0, "ss",
                                                     (dword)strlen(firstArg) + 1, firstArg,
                                                     (dword)strlen(secondArg) + 1, secondArg);
                    break;
                }
                default:
                    break;
            }
            break;

        case CORE_ACTION_CMD_ADVANCE:
            if (g_scriptArgs[0].type == CORE_ACTION_ARG_STORY_LINE)
            {
                strcpy(firstArg, g_scriptArgs[0].text);
                VAPI_SEND_COMMAND_OF(m_dispatch)(m_dispatch, MSG_CORE_ADVANCE_STORY, 5, -1, "s",
                                                 (dword)strlen(firstArg) + 1, firstArg);
                wsprintfA(m_text, "Story line '%s' advanced", firstArg);
                if (m_logEnabled)
                    LogActionMessage(m_text);
            }
            break;

        case CORE_ACTION_CMD_OPEN:
            if (g_scriptArgs[0].type == CORE_ACTION_ARG_LOCATION)
            {
                ParseLocation(&loc, g_scriptArgs[0].text);
                VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, MSG_CORE_SHOW_INTERFACE, 5, 0, "ss",
                                                 (dword)strlen("map") + 1, "map", (dword)strlen(loc.m_name) + 1,
                                                 loc.m_name);
                GetGoodsText("islands", loc.m_name, goodsText);
                wsprintfA(m_text, g_eventText[12], goodsText);
                LogActionMessage(m_text);
            }
            break;

        case CORE_ACTION_CMD_MESSAGE_BOX:
            switch (g_scriptArgs[0].type)
            {
                case CORE_ACTION_ARG_LOCATION:
                {
                    memcpy(&loc, &m_currentPlayer->m_profile.m_location, sizeof(loc));
                    wsprintfA(m_text, "Location: A%d on %s", loc.m_type, loc.m_name);
                    LogActionMessage(m_text);
                    break;
                }
                case CORE_ACTION_ARG_STRING:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    LogActionMessage(firstArg);
                    break;
                }
                default:
                    break;
            }
            break;

        case CORE_ACTION_CMD_SET:
            if (g_scriptArgs[0].type == CORE_ACTION_ARG_STATE)
            {
                int state = atol(g_scriptArgs[0].text);
                if (g_scriptArgs[1].type == CORE_ACTION_ARG_DLINK)
                {
                    char *dialogSpec = g_scriptArgs[1].text;
                    int firstColon = 0;
                    while (dialogSpec[firstColon] && dialogSpec[firstColon] != ':')
                    {
                        ++firstColon;
                    }
                    int secondColon = firstColon + 1;
                    bool validSpec = dialogSpec[firstColon] == ':';
                    if (validSpec)
                    {
                        dialogSpec[firstColon] = 0;
                        strcpy(dialogName, dialogSpec);
                        while (dialogSpec[secondColon] && dialogSpec[secondColon] != ':')
                        {
                            ++secondColon;
                        }
                        validSpec = dialogSpec[secondColon] == ':';
                    }
                    if (validSpec)
                    {
                        dialogSpec[secondColon] = 0;
                        strcpy(nodeName, &dialogSpec[firstColon + 1]);
                        strcpy(linkName, &dialogSpec[secondColon + 1]);
                        wsprintfA(m_text, "resource\\dialogs\\%s.d", dialogName);
                        m_dialog.Load(m_text);
                        m_dialog.SetState(nodeName, linkName, state);
                        wsprintfA(m_text, "Set DL State: %s.d", dialogName);
                        if (m_logEnabled)
                        {
                            LogActionMessage(m_text);
                        }
                        wsprintfA(m_text, "Node:link(state) - %s:%s(%d)", nodeName, linkName, state);
                        if (m_logEnabled)
                        {
                            LogActionMessage(m_text);
                        }
                        amount = m_api->FindEntityByName("dialog_terminal", 0);
                        if (amount > 0)
                        {
                            VAPI_SEND_MESSAGE_OF(m_api)(m_api, MSG_DIALOG_TERMINAL_RELOAD, amount, 0, 0);
                        }
                    }
                }
            }
            break;

        default:
            break;
    }
    return 1;
}

int CORE_ACTION::ParseLocation(PLAYER_LOCATION *out, char *text)
{
    int dot = 0;
    while (text[dot] && text[dot] != '.')
    {
        ++dot;
    }
    bool hasType = text[dot] == '.';
    text[dot] = 0;
    strcpy(out->m_name, text);
    out->m_type = PLAYER_LOCATION_TYPE_VOID;
    if (hasType)
    {
        const char *typeName = &text[dot + 1];
        if (!_strcmpi(typeName, "void"))
        {
            out->m_type = PLAYER_LOCATION_TYPE_VOID;
        }
        if (!_strcmpi(typeName, "ship"))
        {
            out->m_type = PLAYER_LOCATION_TYPE_SHIP;
        }
        if (!_strcmpi(typeName, "street"))
        {
            out->m_type = PLAYER_LOCATION_TYPE_STREET;
        }
        if (!_strcmpi(typeName, "tavern"))
        {
            out->m_type = PLAYER_LOCATION_TYPE_TAVERN;
        }
        if (!_strcmpi(typeName, "store"))
        {
            out->m_type = PLAYER_LOCATION_TYPE_STORE;
        }
        if (!_strcmpi(typeName, "shipyard"))
        {
            out->m_type = PLAYER_LOCATION_TYPE_SHIPYARD;
        }
        if (!_strcmpi(typeName, "townhall"))
        {
            out->m_type = PLAYER_LOCATION_TYPE_TOWNHALL;
        }
        if (!_strcmpi(typeName, "reflection"))
        {
            out->m_type = PLAYER_LOCATION_TYPE_REFLECTION;
        }
        if (!_strcmpi(typeName, "fort"))
        {
            out->m_type = PLAYER_LOCATION_TYPE_FORT;
        }
    }
    return 1;
}

KEY_TABLE::KEY_TABLE()
{
    memset(m_entries, 0xFF, sizeof(m_entries));
    strcpy(m_fileName, "RESOURCE\\INI\\controls.ini");
    Load();
}

int KEY_TABLE::Load()
{
    memset(m_entries, 0xFF, sizeof(m_entries));
    char key[256];
    char iniValue[256];
    for (int i = 0; i < (int)(KEY_TABLE_ENTRY_CAPACITY); ++i)
    {
        sprintf(key, "control%d", i);
        iniValue[0] = 0;
        GetPrivateProfileStringA("Controls", key, g_emptyProfileDefault, iniValue, sizeof(iniValue), m_fileName);
        if (strlen(iniValue))
            sscanf(iniValue, "%d,%d,%d,%d,%d", &m_entries[i].m_type, &m_entries[i].m_defaultKey,
                   &m_entries[i].m_defaultAltKey, &m_entries[i].m_primaryKey, &m_entries[i].m_secondaryKey);
    }
    return 1;
}

dword KEY_TABLE::Find(dword key, dword code)
{
    for (int i = 0; i < (int)(KEY_TABLE_ENTRY_CAPACITY); ++i)
    {
        if (m_entries[i].m_type == key && (m_entries[i].m_primaryKey == code || m_entries[i].m_secondaryKey == code))
            return i;
    }
    return -1;
}
