#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define CVECTOR_FLOAT_REVERSE
#include "SHIP.h"

const char *__fastcall SHIP_FindDelimiter(const char *text, const char *delim)
{
    const char *cursor = text;
    const char *delimStart;
    int textLen;
    int delimLen;
    int scanPos;
    int spilledLength = 0;
    if (!text || !delim)
        goto fail;
    delimStart = delim;
    if (!strlen(text))
        goto fail;
    textLen = (int)strlen(text);
    delimLen = (int)strlen(delim);
    scanPos = 0;
    if (textLen > 0)
    {
        spilledLength = textLen;
        do
        {
            const char *matchStart = cursor;
            if (*cursor == *delim)
            {
                int matchIndex = 0;
                if (delimLen <= 0)
                    goto found;
                while (1)
                {
                    if (*cursor++ != *delim++)
                        break;
                    if (++matchIndex >= delimLen)
                        goto found;
                }
                delim = delimStart;
                cursor = matchStart;
            }
            ++cursor;
            ++scanPos;
        } while (scanPos < textLen);
        goto fail;
    }
    if (spilledLength == 0)
        goto fail;
found:
    while (*cursor == ' ')
        ++cursor;
    return cursor;
fail:
    return 0;
}

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *sub, const char *logic, const char *lang)
{
    GetCurrentDirectoryA(sizeof(m_dir) - 1, m_dir);
    strcat(m_dir, "\\");
    if (logic)
        strcat(m_dir, logic);
    if (sub)
        strcat(m_dir, sub);
    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);
    m_ini[0] = 0;
    if (lang)
        sprintf(m_ini, "RESOURCE\\TEXTS\\%s\\INI\\interface.ini", lang);
}

static __inline const char *ExtractIniToken(const char *source, char *out, const char *delim)
{
    if (!source || !out || !delim)
        return 0;
    char *dst = out;
    int remaining = (int)strlen(source);
    while (remaining-- != 0)
    {
        if (*source == *delim)
            break;
        *dst++ = *source++;
    }
    *dst = 0;
    return remaining > 0 ? source + 1 : source;
}

void LOCALIZED_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returnedString[1024];
    memset(destination, 0, sizeof(destination));
    const char *cursor = source;
    const char *marker = SHIP_FindDelimiter(source, "#");
    if (marker)
    {
        do
        {
            strncat(destination, cursor, (size_t)(marker - cursor - 1));
            const char *next = ExtractIniToken(marker, keyName, g_iniHashDelimiter);
            cursor = next;
            returnedString[0] = 0;
            GetPrivateProfileStringA("main", keyName, g_strIniDefaultValue, returnedString, sizeof(returnedString),
                                     m_ini);
            strcat(destination, returnedString);
            marker = SHIP_FindDelimiter(cursor, "#");
        } while (marker);
        if (cursor)
            strcat(destination, cursor);
        strcpy(source, destination);
    }
}

void LOCALIZED_PATH::ResolveKey(char *buffer, const char *key)
{
    if (buffer && key)
    {
        sprintf(buffer, "#%s#", key);
        ResolveIni(buffer);
    }
}

int IDF::Open(const char *fileName)
{
    HANDLE fileHandle = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    m_hFile = fileHandle;
    if (fileHandle == INVALID_HANDLE_VALUE)
    {
        m_hFile = 0;
        return 0;
    }
    if (!fileHandle)
        goto fail;
    SetFilePointer(fileHandle, 0, 0, 0);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_header0, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), &bytesRead, 0))
        goto fail;
    if (!LoadIndex())
    {
        Close();
        return 0;
    }
    strncpy(m_filename, fileName, sizeof(m_filename) - 1);
    m_filename[sizeof(m_filename) - 1] = 0;
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
fail:
    Close();
    return 0;
}

void IDF::Close()
{
    if (m_hFile && m_hFile != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_hFile);
    }
    if (m_offsets)
        free(m_offsets);
    if (m_keys)
        free(m_keys);
    m_offsets = 0;
    m_keys = 0;
    m_hFile = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

int IDF::LoadIndex()
{
    if (m_offsets)
    {
        free(m_offsets);
        m_offsets = 0;
    }
    if (m_keys)
    {
        free(m_keys);
        m_keys = 0;
    }
    m_offsets = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_offsets)
        return 0;
    m_keys = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_keys)
    {
        free(m_offsets);
        m_offsets = 0;
        return 0;
    }

    SetFilePointer(m_hFile, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), 0, 0);
    int offset = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);
    for (int recordIndex = 0; recordIndex < (int)m_recordCount; ++recordIndex)
    {
        m_offsets[recordIndex] = offset;
        LoadRecord(recordIndex);
        dword fieldCount = m_fieldCount;
        m_keys[recordIndex] = m_fields[0].id;
        offset += sizeof(IDF_FIELD) * fieldCount + sizeof(dword);
        SetFilePointer(m_hFile, offset, 0, 0);
    }
    return 1;
}

int IDF::LoadRecord(int recordIndex)
{
    if (!m_hFile)
        return 0;
    if (recordIndex >= (int)m_recordCount || recordIndex < 0)
    {
        return 0;
    }
    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        int cachedCount = m_cacheCount;
        for (int cacheIndex = 0; cacheIndex < cachedCount; ++cacheIndex)
        {
            if (m_cacheIds[cacheIndex] == recordIndex)
            {
                dword fieldCount = m_cache[cacheIndex].fieldCount;
                m_fieldCount = fieldCount;
                memcpy(m_fields, m_cache[cacheIndex].fields, sizeof(IDF_FIELD) * fieldCount);
                m_currentRecord = recordIndex;
                return 1;
            }
        }
    }

    SetFilePointer(m_hFile, m_offsets[recordIndex], 0, 0);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, sizeof(m_fieldCount), &bytesRead, 0))
        return 0;
    if (m_fieldCount > (int)(IDF_FIELD_COUNT))
        m_fieldCount = (int)(IDF_FIELD_COUNT);
    if (!ReadFile(m_hFile, m_fields, sizeof(IDF_FIELD) * m_fieldCount, &bytesRead, 0))
        return 0;

    m_currentRecord = recordIndex;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, sizeof(IDF_FIELD) * m_fieldCount);
        m_cacheIds[m_cacheNext] = recordIndex;
        if (m_cacheCount < (int)(IDF_CACHE_ENTRY_COUNT))
            ++m_cacheCount;
        int nextCacheSlot = ++m_cacheNext;
        if (nextCacheSlot >= (int)(IDF_CACHE_ENTRY_COUNT))
            m_cacheNext = 0;
    }
    return 1;
}

int IDF::FindRecord(const char *fieldName, const char *fieldValue)
{
    m_lastFindRecord = 0;
    for (unsigned int recordIndex = 0; recordIndex < m_recordCount; ++recordIndex)
    {
        LoadRecord(recordIndex);
        for (unsigned int fieldIndex = 0; fieldIndex < m_fieldCount; ++fieldIndex)
        {
            if (!_strcmpi(fieldName, m_fields[fieldIndex].name) && !_strcmpi(m_fields[fieldIndex].value, fieldValue))
            {
                m_lastFindRecord = recordIndex;
                return recordIndex;
            }
        }
    }
    return IDF_INVALID_RECORD;
}

const char *IDF::FindField(int recordIndex, const char *fieldName)
{
    if (recordIndex >= (int)m_recordCount)
        return 0;
    if (recordIndex < 0)
        return 0;
    LoadRecord(recordIndex);
    unsigned int fieldIndex;
    for (fieldIndex = 0; fieldIndex < m_fieldCount; ++fieldIndex)
    {
        if (!_strcmpi(fieldName, m_fields[fieldIndex].name))
        {
            m_lastFieldIndex = fieldIndex;
            return m_fields[fieldIndex].value;
        }
    }
    return 0;
}

int PLAYER::TakeGoods(const char *name, int goodsCount)
{
    if (m_goodsNames)
    {
        int index = 0;
        for (; index < PLAYER_GOODS_CAPACITY; ++index)
        {
            if (!(m_goodsNames[index]))
                return 0;
            if (!_strcmpi(name, m_goodsNames[index]))
            {
                if (index < 0 || index >= PLAYER_GOODS_CAPACITY)
                    return 0;
                int have = m_ship.m_goods[index];
                if (have >= goodsCount)
                {
                    m_ship.m_goods[index] = have - goodsCount;
                    return goodsCount;
                }
                m_ship.m_goods[index] = 0;
                return have;
            }
        }
    }
    return 0;
}

int PLAYER::UpdateExperience(int delta)
{
    PLAYER *cur = this;
    for (;;)
    {
        cur->m_profile.m_experience += delta;
        int remainingXp = cur->m_profile.m_experience;
        int computedRank = 1;
        int rankStep = 3000;
        while (1)
        {
            remainingXp -= rankStep;
            rankStep = (int)((float)rankStep * 1.92f);
            if (remainingXp <= 0)
                break;
            ++computedRank;
        }
        int oldRankNum = cur->m_profile.m_rankNum;
        int ranksGained = computedRank - oldRankNum;
        if (computedRank > oldRankNum)
        {
            cur->m_profile.m_rankNum = computedRank;
            int rankIndex = 0;
            int rankCount = computedRank + 1;
            cur->m_levelUpPending = 1;
            int rankStepTotal = 3000;
            int nextRankXp;
            if (rankCount > 0)
            {
                do
                {
                    if (rankIndex == 0)
                    {
                        nextRankXp = 0;
                    }
                    else if (rankIndex == 1)
                    {
                        nextRankXp = 3000;
                    }
                    else
                    {
                        rankStepTotal = (int)((float)rankStepTotal * 1.92f);
                        nextRankXp += rankStepTotal;
                    }
                    ++rankIndex;
                } while (rankIndex < rankCount);
            }
            int blockFlags = cur->m_block.m_flags;
            cur->m_nextRank = nextRankXp;
            if (blockFlags & 4)
            {
                cur->m_profile.m_freeSkillPoints = 5 * ranksGained + cur->m_profile.m_freeSkillPoints;
            }
            else if (blockFlags & 8)
            {
                cur->m_profile.m_freeSkillPoints += 4 * ranksGained;
            }
            else
            {
                cur->m_profile.m_freeSkillPoints = 3 * ranksGained + cur->m_profile.m_freeSkillPoints;
            }
        }
        int half = (cur->m_profile.m_rankNum - 1) / 2;
        int blockLevel = 6 - half - cur->m_ship.m_shipClass;
        cur->m_block.m_level = blockLevel;
        if (blockLevel < 0)
            cur->m_block.m_level = 0;
        if (cur->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
            return blockLevel;
        cur = cur->m_parent;
        if (!cur)
            return blockLevel;
        delta /= 2;
    }
}

void PLAYER::ApplyDamage(int amount, int type)
{
    switch (type)
    {
        case SHIP_DAMAGE_CREW:
        {
            m_ship.m_crewCur -= amount;
            if (m_ship.m_crewCur < 0)
                m_ship.m_crewCur = 0;
            int maxCrew = m_ship.m_crewMax;
            if (maxCrew)
                m_ship.m_crewRatio = (float)m_ship.m_crewCur / (float)maxCrew;
            break;
        }
        case SHIP_DAMAGE_HULL:
        {
            m_ship.m_hullCur -= amount;
            if (m_ship.m_hullCur < 0)
                m_ship.m_hullCur = 0;
            int maxHull = m_ship.m_hullMax;
            if (maxHull)
                m_ship.m_hullRatio = (float)m_ship.m_hullCur / (float)maxHull;
            break;
        }
    }
}

int PLAYER::UpdateExperienceFor(int delta, PLAYER *other, int extra)
{
    if (!other)
        return UpdateExperience(delta);
    int result = 0;
    PLAYER **childSlot = m_children;
    for (; result < PLAYER_CHILD_CAPACITY; ++result, ++childSlot)
    {
        if (!*childSlot && result)
            break;
        if (other == *childSlot)
        {
            if (result >= 0)
                return result;
            break;
        }
    }
    int classDifference = other->m_ship.m_shipClass - m_ship.m_shipClass;
    if (classDifference <= 0)
        classDifference = 1;
    return UpdateExperience(delta * classDifference);
}

int PLAYER::GetStat(int statIndex)
{
    if (statIndex == 9)
        return m_block.m_level;
    if (statIndex < 0 || statIndex >= PLAYER_STATS_COUNT)
        return 1;
    int statValue = m_block.m_stats[statIndex];
    for (int slotIndex = 0; slotIndex < (int)(PLAYER_SLOT_CAPACITY); ++slotIndex)
    {
        if (m_slotBlock.m_slots[slotIndex])
            statValue += m_slotBlock.m_slots[slotIndex]->m_block.m_stats[statIndex];
    }
    statValue -= m_block.m_level;
    if (statValue < 0)
        statValue = 0;
    return statValue;
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new SHIP();
}

SHIP::SHIP() : m_idf()
{
    m_entries = 0;
    m_alphablenderHandle = -1;
    m_smokeHandle = -1;
    m_damageHandle = -1;
    m_watertrailHandle = -1;
    m_state.m_sailLevel = SHIP_SAIL_LEVEL_FURLED;
    m_stormRemaining = 0;
    m_stormStrength = 0;
    m_soundHandle = -1;
    m_sinkSoundHandle = -1;
    m_rotateSoundHandle = -1;
    m_mainPlayer = 0;
    m_lastDate = 0.0;
    m_state.m_hullRepairFraction = 0.0;
    m_state.m_plankCredit = 0.0;
    m_damageTimer = 0;
    for (int i = 0; i < (int)(SHIP_TAIL_ITEM_COUNT); ++i)
        m_tailIds[i] = -1;
    m_state.m_sinkAngVel = CVECTOR(0.0f);
    unk_48C0 = 0;
    strcpy(m_state.m_enemyName, g_defaultEnemyName);
    strcpy(m_state.m_entityName, g_defaultEntityName);
    m_steerLeft = 0;
    m_steerRight = 0;
    m_path = 0;
    m_waypoints = 0;
}

SHIP::~SHIP()
{
    if (m_entries)
        free(m_entries);
    m_entries = 0;

    if (m_watertrailHandle != -1)
        m_api->DeleteEntity((dword)m_watertrailHandle);

    if (m_alphablenderHandle >= 0)
        m_api->Send_Message(MSG_ALPHABLENDER_DELETE_ITEM_BY_ID, (dword)m_alphablenderHandle, m_id, "l",
                            m_alphablenderData);

    if (m_damageHandle != -1)
        m_api->DeleteEntity((dword)m_damageHandle);

    if (m_smokeHandle != -1)
        m_api->DeleteEntity((dword)m_smokeHandle);

    if (m_soundHandle >= 0)
        m_soundService->ControlSound((dword)m_soundHandle, 0);

    if (m_sinkSoundHandle >= 0)
        m_soundService->ControlSound((dword)m_sinkSoundHandle, 0);

    if (m_path)
        delete m_path;

    if (m_waypoints)
        operator delete(m_waypoints);
}
