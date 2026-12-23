#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"

static byte RotateRight(byte value, int count)
{
    if (!count)
        return value;
    return (byte)((value >> count) | (value << (8 - count)));
}

// ---------------------------------------------------------------------------
// 0x10001000 . 0x10001150, 0x100037B0: action script manager.
// ---------------------------------------------------------------------------

CORE_ACTION::CORE_ACTION()
{
    m_api = 0;
    m_dispatch = 0;
    m_interfaceValue = 0;
    m_window = -1;
    m_logEnabled = 0;
    m_msgTerminal = -1;
}

int CORE_ACTION::SetData(CORE_PLAYER *current, CORE_PLAYER **players, int count, int audioService)
{
    m_currentPlayer = current;
    m_players = players;
    m_playerCount = count;
    m_audioService = audioService;
    return 1;
}

void CORE_ACTION::LogMessage(int, const char *text)
{
    int handle = m_api->FindEntityByName(g_logTerminalLookup, 0);
    m_msgTerminal = handle;
    if (handle < 0)
        m_msgTerminal = m_api->CreateEntityDefault(g_logTerminalCreate, 510, 0);
    VAPI_SEND_MESSAGE_OF(m_api)(m_api, 14, m_msgTerminal, 0, g_logArgType, (dword)strlen(text) + 1, text);
}

void CORE_ACTION::SetInterface(VAPI *api, int interfaceValue)
{
    m_interfaceValue = interfaceValue;
    m_api = api;
    if (api)
    {
        VAPI_SEND_MESSAGE_OF(api)(api, 28, m_window, 0, g_argTypeSetInterface, interfaceValue);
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

    float rect[4];
    rect[0] = 0.5f;
    rect[1] = 1.0f;
    rect[2] = 0.0f;
    rect[3] = 0.0f;
    int window = m_api->CreateEntity(g_actionWindowClassName, g_actionWindowName, 0, -1, 512, 0);
    m_window = window;
    VAPI_SEND_MESSAGE_OF(m_api)(m_api, 14, window, 0, g_actionRectArgType, 16, rect,
                                (dword)strlen(g_actionLayoutName) + 1, g_actionLayoutValue);
    VAPI_SEND_MESSAGE_OF(m_api)(m_api, 28, m_window, 0, g_argTypeActionWindow, 5000);

    wsprintfA(m_text, g_actionLogTitleFormat, name);
    if (m_logEnabled)
    {
        int handle = m_api->FindEntityByName(g_actionLogTerminalLookup, 0);
        m_msgTerminal = handle;
        if (handle < 0)
            m_msgTerminal = m_api->CreateEntityDefault(g_actionLogTerminalCreate, 510, 0);
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, 14, m_msgTerminal, 0, g_actionLogArgType, (dword)strlen(m_text) + 1, m_text);
    }

    wsprintfA(m_text, g_actionFilePathFormat, name);
    HANDLE h = CreateFileA(m_text, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == (HANDLE)-1)
    {
        wsprintfA(m_text, g_missingActionFileFormat, name);
        return 0;
    }
    DWORD size = GetFileSize(h, 0);
    if (size == (DWORD)-1)
    {
        wsprintfA(m_text, g_invalidActionFileFormat, name);
        int handle = m_api->FindEntityByName(g_actionLogTerminalLookup, 0);
        m_msgTerminal = handle;
        if (handle < 0)
            m_msgTerminal = m_api->CreateEntityDefault(g_actionLogTerminalCreate, 510, 0);
        VAPI_SEND_MESSAGE_OF(m_api)(m_api, 14, m_msgTerminal, 0, g_actionLogArgType, (dword)strlen(m_text) + 1, m_text);
        CloseHandle(h);
        return 0;
    }
    char *data = (char *)malloc(size);
    if (!data)
        return 0;
    DWORD read = 0;
    ReadFile(h, data, size, &read, 0);
    CloseHandle(h);
    if (read != size)
    {
        free(data);
        return 0;
    }
    int rotate = 0;
    for (dword i = 0; i < size; ++i)
    {
        data[i] = (char)RotateRight((byte)data[i], rotate);
        ++rotate;
        if (rotate >= 8)
            rotate = 0;
    }

    int pos = 0;
    int lineStart = 0;
    int inLine = 0;
    while (pos < (int)size)
    {
        if (inLine)
        {
            char c = data[pos];
            if (c != '\n' && c != '\r')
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
        char c = data[pos];
        if (c == '\n' || c == '\r')
        {
            data[pos] = 0;
            char *line = &data[lineStart];
            if (line[0] != '/')
                RunAction(line);
            inLine = 1;
        }
        ++pos;
    }
    free(data);
    return 1;
}

void CORE_ACTION::GetGoodsText(char *name, const char *key, char *out)
{
    CORE_IDF idf;
    if (!out)
        return;
    if (!key)
        return;
    if (!name)
        return;
    strcpy(out, key);
    CORE_ENV *env = (CORE_ENV *)m_api->GetGameConfig();
    if (!env)
        return;

    char fileName[260];
    if (_strcmpi(name, g_goodsItems))
    {
        wsprintfA(fileName, g_goodsTextFormatAlt, env->lang, name, key);
    }
    else
    {
        wsprintfA(fileName, g_worldIdfPathFormat, name);
        if (!idf.Open(fileName))
            return;
        int idx = idf.FindKey(key);
        const char *desc = idf.GetField(idx, g_idfDescriptionField);
        if (!desc)
            return;
        wsprintfA(fileName, g_goodsTextFormat, env->lang, name, desc);
    }
    HANDLE h = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h != (HANDLE)-1)
    {
        DWORD size = GetFileSize(h, 0);
        if (size != (DWORD)-1)
        {
            DWORD nread = size;
            if (size >= 260)
                nread = 259;
            DWORD got = 0;
            ReadFile(h, fileName, nread, &got, 0);
            fileName[nread] = 0;
            strcpy(out, fileName);
        }
        CloseHandle(h);
    }
}

#include "b_run_internal.h"

int CORE_ACTION::RunAction(char *text)
{
    CORE_IDF idf;
    char firstArg[260];
    char secondArg[260];
    char goodsText[260];
    char dialogName[260];
    char nodeName[260];
    char linkName[260];
    CORE_LOCATION loc;
    int len = 0;
    if (*text)
    {
        while (text[++len])
            ;
    }
    dword pos = 0;
    int cmd = FindCommand(text, &pos);
    int remain = len - (int)pos;
    char *cur = &text[pos];
    if (cmd < 0)
        return 0;

    int slot = 0;
    if (remain > 0)
    {
        for (;;)
        {
            int moved;
            do
            {
                moved = 0;
                for (int i = 0; i < 5; ++i)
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

            dword argPos = 0;
            int desc = FindArgDesc(cur, &argPos);
            g_scriptArgs[slot].type = desc;
            cur += argPos + 1;
            int rem = -1 - (int)argPos + remain;
            if (desc < 0)
                return 0;
            if (!ParseQuotedValue(&cur, &rem, g_scriptArgs[slot].text))
                return 0;
            ++slot;
            if (slot >= 15)
                return 0;
            int curType = g_scriptArgs[slot - 1].type;
            if (curType == 3 || curType == 4)
            {
                g_scriptArgs[slot].type = 26;
                if (!ParseQuotedValue(&cur, &rem, g_scriptArgs[slot].text))
                    return 0;
                ++slot;
                if (slot >= 15)
                    return 0;
            }
            remain = rem;
            if (remain <= 0)
                break;
        }
    }

    switch (cmd)
    {
        case 0:
            if (g_scriptArgs[0].type == 1)
            {
                VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 3027, 5, -1, g_addCharacterArgType,
                                                 (dword)strlen(g_scriptArgs[0].text) + 1, g_scriptArgs[0].text);
            }
            break;

        case 1:
            switch (g_scriptArgs[0].type)
            {
                case 0:
                {
                    int idx = FindPlayerByName(this, g_scriptArgs[0].text);
                    if (idx >= 0)
                    {
                        CORE_PLAYER *p = m_players[idx];
                        m_currentPlayer->AddChild(p);
                        int saved = m_currentPlayer->m_profile.nation;
                        p->m_profile.originalNation = p->m_profile.nation;
                        p->m_profile.nation = saved;
                        wsprintfA(firstArg, g_eventText[15], p->m_profile.title);
                        LogMessage(0, firstArg);
                        VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 21, 5, -1, g_argTypeAddChild, 2014);
                    }
                    break;
                }
                case 3:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    int amount = atol(g_scriptArgs[1].text);
                    if (_strcmpi(firstArg, g_goodsMoney))
                    {
                        GetGoodsText(g_goodsItems, firstArg, goodsText);
                        wsprintfA(m_text, g_eventText[6], goodsText);
                    }
                    else
                    {
                        wsprintfA(m_text, g_eventText[8], amount);
                    }
                    LogMessage(0, m_text);
                    m_currentPlayer->AddItem(firstArg, amount);
                    VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 21, 5, -1, g_argTypeAddItem, 2012);
                    break;
                }
                case 4:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    int amount = atol(g_scriptArgs[1].text);
                    GetGoodsText(g_goodsGoods, firstArg, goodsText);
                    wsprintfA(m_text, g_eventText[10], amount, goodsText);
                    LogMessage(0, m_text);
                    m_currentPlayer->AddGoods(firstArg, amount);
                    VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 21, 5, -1, g_argTypeAddGoods, 2013);
                    break;
                }
                case 5:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    dword marker = 168626701;
                    wsprintfA(m_text, g_recordFilePathFormat, firstArg);
                    HANDLE h = CreateFileA(m_text, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
                    if (h != (HANDLE)-1)
                    {
                        DWORD size = GetFileSize(h, 0);
                        if (size == (DWORD)-1)
                        {
                            wsprintfA(m_text, g_invalidRecordFileFormat, firstArg);
                            LogMessage(0, m_text);
                        }
                        else
                        {
                            char *data = (char *)malloc(size + 1);
                            if (!data)
                            {
                                wsprintfA(m_text, g_apErrorOnFileFormat, firstArg);
                                LogMessage(0, m_text);
                                return 1;
                            }
                            DWORD got = 0;
                            ReadFile(h, data, size, &got, 0);
                            data[size] = 0;
                            CloseHandle(h);
                            wsprintfA(m_text, g_defaultQuestFilePath);
                            HANDLE out = CreateFileA(m_text, 0x40000000u, 1u, 0, 4u, 0x80u, 0);
                            SetFilePointer(out, 0, 0, 2);
                            if (m_currentPlayer)
                                m_currentPlayer->m_date.Format(m_text);
                            else
                                wsprintfA(m_text, g_missingPlayerMessage);
                            DWORD written = 0;
                            WriteFile(out, m_text, (dword)strlen(m_text), &written, 0);
                            WriteFile(out, &marker, 2u, &written, 0);
                            WriteFile(out, data, size, &written, 0);
                            WriteFile(out, &marker, 4u, &written, 0);
                            CloseHandle(out);
                            free(data);
                            wsprintfA(m_text, g_eventText[5]);
                            LogMessage(0, m_text);
                        }
                    }
                    else
                    {
                        wsprintfA(m_text, g_missingRecordFileFormat, firstArg);
                        LogMessage(0, m_text);
                    }
                    return 1;
                }
                case 8:
                {
                    int amount = atol(g_scriptArgs[0].text);
                    wsprintfA(m_text, g_eventText[4], amount);
                    LogMessage(0, m_text);
                    m_currentPlayer->UpdateExperience(amount);
                    break;
                }
                case 20:
                {
                    int amount = atol(g_scriptArgs[0].text);
                    wsprintfA(m_text, g_eventText[17], amount);
                    LogMessage(0, m_text);
                    m_currentPlayer->m_profile.reputation += amount;
                    break;
                }
                case 23:
                {
                    int idx = FindPlayerByName(this, g_scriptArgs[0].text);
                    if (idx >= 0)
                    {
                        CORE_PLAYER *p = m_players[idx];
                        int slotIdx = p->m_slot;
                        if (slotIdx <= 5)
                        {
                            CORE_PLAYER *old = m_currentPlayer->m_slots[slotIdx];
                            if (old)
                            {
                                VAPI_SEND_COMMAND_OF(m_dispatch)(m_dispatch, 803, 5, -1, g_removeOfficerArgType,
                                                                 (dword)strlen(old->m_profile.name) + 1,
                                                                 old->m_profile.name);
                                m_currentPlayer->RemoveChildSlot(m_currentPlayer->m_slots[slotIdx]);
                            }
                        }
                        m_currentPlayer->SetChildSlot(p);
                        wsprintfA(firstArg, g_eventText[13], p->m_profile.title);
                        LogMessage(0, firstArg);
                    }
                    break;
                }
                case 27:
                {
                    int amount = atol(g_scriptArgs[0].text);
                    wsprintfA(m_text, g_hullRepairedFormat, amount);
                    LogMessage(0, m_text);
                    CORE_PLAYER *p = m_currentPlayer;
                    int newHull = amount + p->m_ship.hullCur;
                    p->m_ship.hullCur = newHull;
                    if (newHull > p->m_ship.hullMax)
                        p->m_ship.hullCur = p->m_ship.hullMax;
                    if (p->m_ship.hullMax)
                        p->m_ship.hullRatio = (float)(p->m_ship.hullCur / p->m_ship.hullMax);
                    break;
                }
                case 28:
                {
                    int amount = atol(g_scriptArgs[0].text);
                    wsprintfA(m_text, g_teamMembersAddedFormat, amount);
                    LogMessage(0, m_text);
                    CORE_PLAYER *p = m_currentPlayer;
                    int newCrew = amount + p->m_ship.crewCur;
                    p->m_ship.crewCur = newCrew;
                    if (newCrew > p->m_ship.crewMax)
                        p->m_ship.crewCur = p->m_ship.crewMax;
                    if (p->m_ship.crewMax)
                        p->m_ship.crewRatio = (float)(p->m_ship.crewCur / p->m_ship.crewMax);
                    break;
                }
                default:
                    break;
            }
            break;

        case 2:
            switch (g_scriptArgs[0].type)
            {
                case 0:
                {
                    strcpy(m_text, g_scriptArgs[0].text);
                    int idx = FindPlayerByName(this, m_text);
                    if (idx >= 0)
                    {
                        CORE_PLAYER *p = m_players[idx];
                        m_currentPlayer->RemoveChild(p);
                        p->m_profile.nation = p->m_profile.originalNation;
                        wsprintfA(firstArg, g_eventText[16], p->m_profile.title);
                        LogMessage(0, firstArg);
                        if (m_api)
                        {
                            int h = m_api->FindEntityByName(g_squadControlWindowName, 0);
                            VAPI_SEND_COMMAND_OF(m_api)(m_api, 14, h, 0, 0);
                        }
                    }
                    break;
                }
                case 3:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    int amount = atol(g_scriptArgs[1].text);
                    if (_strcmpi(firstArg, g_goodsMoneyRemove))
                    {
                        GetGoodsText(g_goodsItemsRemove, firstArg, goodsText);
                        wsprintfA(m_text, g_eventText[7], goodsText);
                    }
                    else
                    {
                        wsprintfA(m_text, g_eventText[9], amount);
                    }
                    LogMessage(0, m_text);
                    m_currentPlayer->AddItem(firstArg, -amount);
                    VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 21, 5, -1, g_argTypeRemoveItem, 2012);
                    break;
                }
                case 4:
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    int amount = atol(g_scriptArgs[1].text);
                    GetGoodsText(g_goodsGoodsRemove, firstArg, goodsText);
                    wsprintfA(m_text, g_eventText[11], amount, goodsText);
                    LogMessage(0, m_text);
                    m_currentPlayer->AddGoods(firstArg, -amount);
                    VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 21, 5, -1, g_argTypeRemoveGoods, 2013);
                    break;
                }
                case 8:
                {
                    int amount = atol(g_scriptArgs[0].text);
                    wsprintfA(m_text, g_expPointsRemovedFormat, amount);
                    LogMessage(0, m_text);
                    m_currentPlayer->UpdateExperience(-amount);
                    break;
                }
                case 20:
                {
                    int amount = atol(g_scriptArgs[0].text);
                    wsprintfA(m_text, g_eventText[18], amount);
                    LogMessage(0, m_text);
                    m_currentPlayer->m_profile.reputation -= amount;
                    break;
                }
                case 23:
                {
                    strcpy(m_text, g_scriptArgs[0].text);
                    int idx = FindPlayerByName(this, m_text);
                    if (idx >= 0)
                    {
                        CORE_PLAYER *p = m_players[idx];
                        m_currentPlayer->RemoveChildSlot(p);
                        wsprintfA(firstArg, g_eventText[14], p->m_profile.title);
                        LogMessage(0, firstArg);
                    }
                    break;
                }
                default:
                    break;
            }
            break;

        case 3:
            if (g_scriptArgs[0].type != 0)
            {
                if (g_scriptArgs[0].type == 7)
                {
                    ParseLocation(&loc, g_scriptArgs[0].text);
                    if (g_scriptArgs[1].type == 18)
                    {
                        strcpy(secondArg, g_scriptArgs[1].text);
                        idf.Open(g_nationsIdfPath);
                        int idx = idf.FindRecord(g_idfNameField, secondArg);
                        idf.Close();
                        if (idx >= 0)
                        {
                            VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 2017, 5, -1, g_teleportTargetArgType, 72, &loc,
                                                             idx);
                        }
                    }
                }
                else if (g_scriptArgs[0].type == 15)
                {
                    strcpy(firstArg, g_scriptArgs[0].text);
                    if (g_scriptArgs[1].type == 6)
                    {
                        strcpy(secondArg, g_scriptArgs[1].text);
                        VAPI_SEND_COMMAND_OF(m_dispatch)(m_dispatch, 9002, 5, -1, g_storyQuestArgTypes,
                                                         (dword)strlen(firstArg) + 1, firstArg,
                                                         (dword)strlen(secondArg) + 1, secondArg);
                        wsprintfA(m_text, g_questAssignedFormat, secondArg, firstArg);
                        if (m_logEnabled)
                            LogMessage(0, m_text);
                    }
                }
            }
            else
            {
                strcpy(firstArg, g_scriptArgs[0].text);
                int idx = FindPlayerByName(this, firstArg);
                if (idx >= 0)
                {
                    CORE_PLAYER *p = m_players[idx];
                    switch (g_scriptArgs[1].type)
                    {
                        case 2:
                        {
                            strcpy(secondArg, g_scriptArgs[1].text);
                            wsprintfA(m_text, g_shipFilePathFormat, secondArg);
                            HANDLE h = CreateFileA(m_text, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
                            if (h == (HANDLE)-1)
                                break;
                            dword shipHeader = 0;
                            DWORD got = 0;
                            ReadFile(h, &shipHeader, 4u, &got, 0);
                            ReadFile(h, &p->m_ship, 0x2F0u, &got, 0);
                            ReadFile(h, p->unk_4B0, 0x24u, &got, 0);
                            CloseHandle(h);
                            wsprintfA(m_text, g_eventText[19], secondArg);
                            LogMessage(0, m_text);
                            break;
                        }
                        case 3:
                        {
                            strcpy(secondArg, g_scriptArgs[1].text);
                            int amount = atol(g_scriptArgs[2].text);
                            m_currentPlayer->AddItem(secondArg, amount);
                            wsprintfA(m_text, g_itemTransferredFormat, secondArg, amount, firstArg);
                            if (m_logEnabled)
                                LogMessage(0, m_text);
                            break;
                        }
                        case 7:
                        {
                            ParseLocation(&loc, g_scriptArgs[1].text);
                            VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 804, 5, -1, g_teleportArgTypes, idx, 72, &loc);
                            wsprintfA(m_text, g_teleportingToFormat, firstArg, loc.type, loc.name);
                            if (m_logEnabled)
                                LogMessage(0, m_text);
                            break;
                        }
                        case 13:
                        {
                            strcpy(secondArg, g_scriptArgs[1].text);
                            strcat(secondArg, g_dialogExtension);
                            strcpy(p->m_profile.dialog, secondArg);
                            wsprintfA(m_text, g_dialogAssignedFormat, secondArg, firstArg);
                            if (m_logEnabled)
                                LogMessage(0, m_text);
                            break;
                        }
                        case 18:
                        {
                            strcpy(secondArg, g_scriptArgs[1].text);
                            idf.Open(g_nationsIdfPathAction);
                            int newNation = idf.FindRecord(g_idfNameFieldNation, secondArg);
                            idf.Close();
                            int oldNation;
                            if (newNation < 0)
                            {
                                newNation = 0;
                                oldNation = 0;
                            }
                            CORE_PLAYER *otherPlayer = m_players[idx];
                            oldNation = otherPlayer->m_profile.nation;
                            otherPlayer->m_profile.nation = newNation;
                            for (int k = 0; k < 8; ++k)
                            {
                                if (otherPlayer->m_children[k])
                                    otherPlayer->m_children[k]->m_profile.nation = newNation;
                            }
                            wsprintfA(m_text, g_nationAssignedFormat, secondArg, firstArg);
                            if (m_logEnabled)
                                LogMessage(0, m_text);
                            VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 805, 5, -1, g_nationChangeArgTypes, idx,
                                                             oldNation);
                            break;
                        }
                        case 19:
                        {
                            strcpy(secondArg, g_scriptArgs[1].text);
                            wsprintfA(m_text, g_characterModelPathFormat, secondArg);
                            strcpy(p->m_profile.model, m_text);
                            wsprintfA(m_text, g_modelAssignedFormat, secondArg, firstArg);
                            if (m_logEnabled)
                                LogMessage(0, m_text);
                            break;
                        }
                        default:
                            break;
                    }
                }
            }
            break;

        case 6:
            if (g_scriptArgs[0].type == 25)
            {
                strcpy(firstArg, g_scriptArgs[0].text);
                VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 3001, 5, 0, g_cinemaArgTypes,
                                                 (dword)strlen(g_cinemaKey) + 1, g_cinemaKeyData,
                                                 (dword)strlen(firstArg) + 1, firstArg);
            }
            break;

        case 7:
            if (g_scriptArgs[0].type == 15)
            {
                strcpy(firstArg, g_scriptArgs[0].text);
                VAPI_SEND_COMMAND_OF(m_dispatch)(m_dispatch, 9003, 5, -1, g_storyLineOpenArgType,
                                                 (dword)strlen(firstArg) + 1, firstArg);
                wsprintfA(m_text, g_storyLineOpenedFormat, firstArg);
                if (m_logEnabled)
                    LogMessage(0, m_text);
            }
            else if (g_scriptArgs[0].type == 17)
            {
                strcpy(firstArg, g_scriptArgs[0].text);
                strcpy(secondArg, g_scriptArgs[1].text);
                VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 3001, 5, 0, g_storyLineArgTypes,
                                                 (dword)strlen(firstArg) + 1, firstArg, (dword)strlen(secondArg) + 1,
                                                 secondArg);
            }
            break;

        case 9:
            if (g_scriptArgs[0].type == 15)
            {
                strcpy(firstArg, g_scriptArgs[0].text);
                VAPI_SEND_COMMAND_OF(m_dispatch)(m_dispatch, 9001, 5, -1, g_storyLineAdvanceArgType,
                                                 (dword)strlen(firstArg) + 1, firstArg);
                wsprintfA(m_text, g_storyLineAdvancedFormat, firstArg);
                if (m_logEnabled)
                    LogMessage(0, m_text);
            }
            break;

        case 10:
            if (g_scriptArgs[0].type == 7)
            {
                ParseLocation(&loc, g_scriptArgs[0].text);
                VAPI_SEND_MESSAGE_OF(m_dispatch)(m_dispatch, 3001, 5, 0, g_mapArgTypes,
                                                 (dword)strlen(g_mapNameData) + 1, g_mapName,
                                                 (dword)strlen(loc.name) + 1, loc.name);
                GetGoodsText(g_goodsIslands, loc.name, goodsText);
                wsprintfA(m_text, g_eventText[12], goodsText);
                LogMessage(0, m_text);
            }
            break;

        case 11:
            if (g_scriptArgs[0].type == 7)
            {
                memcpy(&loc, &m_currentPlayer->m_profile.location, sizeof(loc));
                wsprintfA(m_text, g_locationFormat, loc.type, loc.name);
                LogMessage(0, m_text);
            }
            else if (g_scriptArgs[0].type == 16)
            {
                strcpy(firstArg, g_scriptArgs[0].text);
                LogMessage(0, firstArg);
            }
            break;

        case 12:
            if (g_scriptArgs[0].type == 22)
            {
                int state = atol(g_scriptArgs[0].text);
                if (g_scriptArgs[1].type == 14)
                {
                    char *dialogSpec = g_scriptArgs[1].text;
                    int firstColon = 0;
                    if (dialogSpec[0] != ':')
                    {
                        do
                        {
                            firstColon++;
                        } while (dialogSpec[firstColon] != ':');
                    }
                    dialogSpec[firstColon] = 0;
                    strcpy(dialogName, dialogSpec);
                    int secondColon = firstColon + 1;
                    char *seg = &dialogSpec[secondColon];
                    while (dialogSpec[secondColon] != ':')
                        secondColon++;
                    dialogSpec[secondColon] = 0;
                    strcpy(nodeName, seg);
                    strcpy(linkName, &dialogSpec[secondColon + 1]);
                    wsprintfA(m_text, g_dialogFilePathFormat, dialogName);
                    m_dialog.Load(m_text);
                    m_dialog.SetState(nodeName, linkName, state);
                    wsprintfA(m_text, g_setDialogStateLogFormat, dialogName);
                    if (m_logEnabled)
                        LogMessage(0, m_text);
                    wsprintfA(m_text, g_nodeLinkStateLogFormat, nodeName, linkName, state);
                    if (m_logEnabled)
                        LogMessage(0, m_text);
                    int h = m_api->FindEntityByName(g_dialogTerminalWindowName, 0);
                    if (h > 0)
                        VAPI_SEND_MESSAGE_OF(m_api)(m_api, 9001, h, 0, 0);
                }
            }
            break;

        default:
            break;
    }
    return 1;
}

// ---------------------------------------------------------------------------
// 0x10003580 . 0x10003680: action token parsing.
// ---------------------------------------------------------------------------

int CORE_ACTION::FindCommand(char *text, dword *outPos)
{
    int start = 0;
    for (;;)
    {
        int i;
        for (i = 0; i < 5; ++i)
        {
            if (text[start] == g_tokenDelimiters[i])
                break;
        }
        if (i >= 5)
            break;
        ++start;
    }
    int end = start;
    for (;;)
    {
        int i = 0;
        while (text[end] != g_tokenDelimiters[i])
        {
            if (++i >= 5)
                break;
        }
        if (i < 5)
            break;
        ++end;
    }
    text[end] = 0;
    *outPos = (dword)end;
    for (int c = 0; c < 13; ++c)
    {
        if (!_strcmpi(g_cmdNames[c], &text[start]))
            return c;
    }
    return -1;
}

int CORE_ACTION::FindArgDesc(char *text, dword *outPos)
{
    int start = 0;
    for (;;)
    {
        int i;
        for (i = 0; i < 5; ++i)
        {
            if (text[start] == g_tokenDelimiters[i])
                break;
        }
        if (i >= 5)
            break;
        ++start;
    }
    int end = start;
    for (;;)
    {
        int i = 0;
        while (text[end] != g_tokenDelimiters[i])
        {
            if (++i >= 5)
                break;
        }
        if (i < 5)
            break;
        ++end;
    }
    text[end] = 0;
    *outPos = (dword)end;
    for (int c = 0; c < 29; ++c)
    {
        if (!_strcmpi(g_argDesc[c].name, &text[start]))
            return c;
    }
    return -1;
}

int CORE_ACTION::ParseLocation(CORE_LOCATION *out, char *text)
{
    int dot = 0;
    if (*text != '.')
    {
        do
        {
            dot++;
        } while (text[dot] != '.');
    }
    text[dot] = 0;
    strcpy(out->name, text);
    if (!_strcmpi(&text[dot + 1], g_locationVoid))
        out->type = 0;
    if (!_strcmpi(&text[dot + 1], g_locationShip))
        out->type = 1;
    if (!_strcmpi(&text[dot + 1], g_locationStreet))
        out->type = 2;
    if (!_strcmpi(&text[dot + 1], g_locationTavern))
        out->type = 3;
    if (!_strcmpi(&text[dot + 1], g_locationStore))
        out->type = 4;
    if (!_strcmpi(&text[dot + 1], g_locationShipyard))
        out->type = 5;
    if (!_strcmpi(&text[dot + 1], g_locationTownhall))
        out->type = 6;
    if (!_strcmpi(&text[dot + 1], g_locationReflection))
        out->type = 7;
    if (!_strcmpi(&text[dot + 1], g_locationFort))
        out->type = 8;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x10003970 . 0x10003A70: controls.ini table.
// ---------------------------------------------------------------------------

CORE_CONTROLS::CORE_CONTROLS()
{
    memset(m_controls, 0xFF, sizeof(m_controls));
    strcpy(m_fileName, g_controlsIniPath);
    Load();
}

int CORE_CONTROLS::Load()
{
    memset(m_controls, 0xFF, sizeof(m_controls));
    char key[256];
    char value[256];
    for (int i = 0; i < 96; ++i)
    {
        sprintf(key, g_controlEntryFormat, i);
        value[0] = 0;
        GetPrivateProfileStringA(g_controlsSection, key, g_emptyProfileDefault, value, 0x400u, m_fileName);
        if (strlen(value))
            sscanf(value, g_controlEntryScanFormat, &m_controls[i].key, &m_controls[i].unk_04, &m_controls[i].unk_08,
                   &m_controls[i].code1, &m_controls[i].code2);
    }
    return 1;
}

int CORE_CONTROLS::Find(int key, int code)
{
    for (int i = 0; i < 96; ++i)
    {
        if (m_controls[i].key == key && (m_controls[i].code1 == code || m_controls[i].code2 == code))
            return i;
    }
    return -1;
}
