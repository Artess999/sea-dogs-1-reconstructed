#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "SHIP.h"

// ---------------------------------------------------------------------------
// Geometry helpers.
// ---------------------------------------------------------------------------

// Geometry helpers live in z_vec.cpp so VC6 keeps their COMDAT bodies out of
// line at the call sites, as in the reference.

// ---------------------------------------------------------------------------
// Path / interface.ini helpers (same helper family as SAIL/CORE).
// ---------------------------------------------------------------------------

const char *__fastcall SHIP_FindDelimiter(const char *text, const char *delim)
{
    const char *cursor = text;
    const char *delimStart;
    int textLen;
    int delimLen;
    int scanPos;
    /*
     * Mirrors the reference's spilled-length tail test: spilledLength is
     * assigned the same non-empty length inside the loop guard and is only
     * read on the unreachable textLen <= 0 path (the earlier strlen guard
     * already rejected empty strings). VC6 emits C4700 for that dead path, but
     * this is the exact source shape that produces the reference 177-byte code.
     */
    int spilledLength;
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

SHIP_PATH::~SHIP_PATH()
{
}

SHIP_PATH::SHIP_PATH(const char *sub, const char *logic, const char *lang)
{
    GetCurrentDirectoryA(0xFFu, m_path);
    strcat(m_path, "\\");
    if (logic)
        strcat(m_path, logic);
    if (sub)
        strcat(m_path, sub);
    m_lang[0] = 0;
    if (lang)
        strcpy(m_lang, lang);
    m_iniFile[0] = 0;
    if (lang)
        sprintf(m_iniFile, g_strInterfaceIniPathFormat, lang);
}

void SHIP_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returnedString[1024];
    memset(destination, 0, sizeof(destination));
    const char *marker = SHIP_FindDelimiter(source, g_iniHashDelimiter1);
    if (!marker)
        return;
    const char *cursor = source;
    do
    {
        strncat(destination, cursor, marker - cursor - 1);
        cursor = marker;
        if (cursor && keyName && g_iniHashDelimiter2)
        {
            int remaining = (int)strlen(cursor);
            char *dst = keyName;
            if (remaining-- != 0)
            {
                char delim = g_iniHashDelimiter2[0];
                while (1)
                {
                    if (*cursor == delim)
                        break;
                    *dst++ = *cursor++;
                    if (!remaining--)
                        break;
                }
            }
            *dst = 0;
            if (remaining > 0)
                ++cursor;
        }
        else
        {
            cursor = 0;
        }
        returnedString[0] = 0;
        GetPrivateProfileStringA(g_strIniSectionMain, keyName, g_strIniDefaultValue, returnedString, 0x400u, m_iniFile);
        strcat(destination, returnedString);
        marker = SHIP_FindDelimiter(cursor, g_iniHashDelimiter3);
    } while (marker);
    if (cursor)
        strcat(destination, cursor);
    strcpy(source, destination);
}

void SHIP_PATH::ResolveText(char *buffer, const char *key)
{
    if (buffer && key)
    {
        sprintf(buffer, g_strIniKeyFormat_0, key);
        ResolveIni(buffer);
    }
}

// ---------------------------------------------------------------------------
// IDF reader.
// ---------------------------------------------------------------------------

SHIP_IDF::SHIP_IDF()
{
    m_recordCount = 0;
    m_file = 0;
    unk_header0C = 0;
    m_recordOffsets = 0;
    m_recordKeys = 0;
    m_cachedRecord = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

int SHIP_IDF::Open(const char *fileName)
{
    HANDLE fileHandle = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    m_file = fileHandle;
    if (fileHandle == (HANDLE)-1)
        return 0;
    if (!fileHandle)
        goto fail;
    SetFilePointer(fileHandle, 0, 0, 0);
    DWORD bytesRead;
    if (!ReadFile(m_file, &unk_header04, 0x0Cu, &bytesRead, 0))
        goto fail;
    if (!LoadIndex())
        return 0;
    strcpy(m_fileName, fileName);
    m_cachedRecord = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
fail:
    return 0;
}

void SHIP_IDF::Close()
{
    if (m_file)
        CloseHandle(m_file);
    if (m_recordOffsets)
        free(m_recordOffsets);
    if (m_recordKeys)
        free(m_recordKeys);
    m_recordOffsets = 0;
    m_recordKeys = 0;
    m_file = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

int SHIP_IDF::LoadIndex()
{
    if (m_recordOffsets)
        free(m_recordOffsets);
    if (m_recordKeys)
        free(m_recordKeys);
    m_recordOffsets = (dword *)malloc(4 * m_recordCount);
    if (!m_recordOffsets)
        return 0;
    m_recordKeys = (dword *)malloc(4 * m_recordCount);
    if (!m_recordKeys)
        return 0;

    SetFilePointer(m_file, 12, 0, 0);
    int offset = 12;
    for (int recordIndex = 0; recordIndex < (int)m_recordCount; ++recordIndex)
    {
        m_recordOffsets[recordIndex] = offset;
        LoadRecord(recordIndex);
        dword fieldCount = m_fieldCount;
        m_recordKeys[recordIndex] = m_fields[0].id;
        offset += 132 * fieldCount + 4;
        SetFilePointer(m_file, offset, 0, 0);
    }
    return 1;
}

int SHIP_IDF::LoadRecord(int index)
{
    if (!m_file)
        return 0;
    if (index >= (int)m_recordCount)
        return 0;
    if (!m_recordOffsets)
        return 0;

    if (m_cacheEnabled)
    {
        int cachedCount = m_cacheCount;
        for (int cacheIndex = 0; cacheIndex < cachedCount; ++cacheIndex)
        {
            if (m_cacheIndices[cacheIndex] == (dword)index)
            {
                dword fieldCount = m_cache[cacheIndex].fieldCount;
                m_fieldCount = fieldCount;
                memcpy(m_fields, m_cache[cacheIndex].fields, 132 * fieldCount);
                return 1;
            }
        }
    }

    SetFilePointer(m_file, m_recordOffsets[index], 0, 0);
    DWORD bytesRead;
    if (!ReadFile(m_file, &m_fieldCount, 4u, &bytesRead, 0))
        return 0;
    if (m_fieldCount > 0x20u)
        m_fieldCount = 32;
    if (!ReadFile(m_file, m_fields, 132 * m_fieldCount, &bytesRead, 0))
        return 0;

    m_cachedRecord = index;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, 132 * m_fieldCount);
        m_cacheIndices[m_cacheNext] = (dword)index;
        if (m_cacheCount < 32)
            ++m_cacheCount;
        int nextCacheSlot = ++m_cacheNext;
        if (nextCacheSlot >= 32)
            m_cacheNext = 0;
    }
    return 1;
}

int SHIP_IDF::FindRecord(const char *fieldName, const char *fieldValue)
{
    m_queryRecord = 0;
    for (unsigned int recordIndex = 0; recordIndex < m_recordCount; ++recordIndex)
    {
        LoadRecord(recordIndex);
        for (unsigned int fieldIndex = 0; fieldIndex < m_fieldCount; ++fieldIndex)
        {
            if (!_strcmpi(fieldName, m_fields[fieldIndex].name) && !_strcmpi(m_fields[fieldIndex].value, fieldValue))
            {
                m_queryRecord = recordIndex;
                return recordIndex;
            }
        }
    }
    return -1;
}

const char *SHIP_IDF::GetField(int recordIndex, const char *fieldName)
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
            m_queryField = fieldIndex;
            return m_fields[fieldIndex].value;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// PLAYER helpers.
// ---------------------------------------------------------------------------

int PLAYER::TakeGoods(const char *name, int count)
{
    if (m_goodsNames)
    {
        int index = 0;
        for (int offset = 0; offset < 4096; offset += 32, ++index)
        {
            if (!(m_goodsNames + offset))
                return 0;
            if (!_strcmpi(name, m_goodsNames + offset))
            {
                if (index < 0 || index >= 0x80)
                    return 0;
                int have = m_ship.m_goods[index];
                if (have >= count)
                {
                    m_ship.m_goods[index] = have - count;
                    return count;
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
        int result = 6 - half - cur->m_ship.m_shipClass;
        cur->m_block.m_level = result;
        if (result < 0)
            cur->m_block.m_level = 0;
        if (cur->m_profile.m_isPlayer == 1)
            return result;
        cur = cur->m_parent;
        if (!cur)
            return result;
        delta /= 2;
    }
}

void PLAYER::ApplyDamage(int amount, int type)
{
    switch (type)
    {
        case 2:
        {
            m_ship.m_crewCur -= amount;
            if (m_ship.m_crewCur < 0)
                m_ship.m_crewCur = 0;
            int maxCrew = m_ship.m_crewMax;
            if (maxCrew)
                m_ship.m_crewRatio = (float)m_ship.m_crewCur / (float)maxCrew;
            break;
        }
        case 0:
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
    for (; result < 8; ++result, ++childSlot)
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

int PLAYER::GetStat(int index)
{
    if (index == 9)
        return m_block.m_level;
    if (index < 0 || index >= 9)
        return 1;
    int result = m_block.m_stats[index];
    for (int slotIndex = 0; slotIndex < 6; ++slotIndex)
    {
        if (m_slots[slotIndex])
            result += m_slots[slotIndex]->m_block.m_stats[index];
    }
    result -= m_block.m_level;
    if (result < 0)
        result = 0;
    return result;
}

// __declspec(dllexport) Entity * CreateEntity(char * name)
// reference 0x100038e0 (355 bytes)
// Notes:
//  - The reference is the normal factory expansion of `new SHIP()`: operator
//    new(0x26EA0), then a tail jump to the out-of-line SHIP::SHIP() constructor
//    at 0x10003900. The constructor sets every field the reference sets:
//      m_entries=0; m_lastDate=0.0; m_state.m_hullRepairFraction=0.0;
//      m_state.m_plankCredit=0.0;
//      m_alphablenderHandle/m_smokeHandle/m_damageHandle/m_watertrailHandle=-1;
//      m_state.m_sailLevel=0; m_stormRemaining=m_stormStrength=0;
//      m_sinkSoundHandle=m_rotateSoundHandle=-1; m_mainPlayer=0; m_damageTimer=0;
//      m_tailIds[32]=0xFFFFFFFF; m_state.m_sinkAngVel=CVECTOR(0.0f);
//      unk_48C0=0; strcpy(m_state.m_enemyName, g_defaultEnemyName);
//      strcpy(m_state.m_entityName, g_defaultEntityName); m_steerLeft=m_steerRight=0;
//      m_path=0; m_waypoints=0.
//  - No new fields, interfaces or strings are required. Keep `name` unused.
//  - The constructor is out-of-line (non-inline) in the reference, so CreateEntity
//    ends with `jmp ??0SHIP@@QAE@XZ`; its body at 0x10003900 is marked separately.

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new SHIP();
}

// SHIP::SHIP() -- reference 0x10003900 (323 bytes, reached by CreateEntity)
SHIP::SHIP() : m_idf()
{
    m_entries = 0;
    m_alphablenderHandle = -1;
    m_smokeHandle = -1;
    m_damageHandle = -1;
    m_watertrailHandle = -1;
    m_state.m_sailLevel = 0;
    m_stormRemaining = 0;
    m_stormStrength = 0;
    m_sinkSoundHandle = -1;
    m_rotateSoundHandle = -1;
    m_mainPlayer = 0;
    m_lastDate = 0.0;
    m_state.m_hullRepairFraction = 0.0;
    m_state.m_plankCredit = 0.0;
    m_damageTimer = 0;
    for (int i = 0; i < 32; ++i)
        m_tailIds[i] = 0xFFFFFFFF;
    m_state.m_sinkAngVel = CVECTOR(0.0f);
    unk_48C0 = 0;
    strcpy(m_state.m_enemyName, g_defaultEnemyName);
    strcpy(m_state.m_entityName, g_defaultEntityName);
    m_steerLeft = 0;
    m_steerRight = 0;
    m_path = 0;
    m_waypoints = 0;
}

// SHIP::~SHIP() -- reference 0x10003aa0 (280 bytes)
// Notes:
//  - All SHIP/VAPI/SOUND_API fields and methods used below already
//    exist in SHIP.h.
//  - The reference starts by setting the SHIP vtable (compiler emits that
//    for the virtual destructor), frees m_entries, releases the watertrail /
//    tracking handles through UpdateEntityTransform, releases the event
//    handle, destroys the two sound handles through ControlSound, deletes m_path, deletes m_waypoints,
//    then runs the member SHIP_IDF destructor (sub_10003050) and the base
//    destructor (vtable off_1001B10C); the member/base destruction is emitted
//    automatically by C++ at the end of ~SHIP.
//  - No new fields, interfaces or strings are required.

SHIP::~SHIP()
{
    if (m_entries)
        free(m_entries);
    m_entries = 0;

    if (m_watertrailHandle != -1)
        m_api->DeleteEntity((dword)m_watertrailHandle);

    if (m_alphablenderHandle >= 0)
        m_api->Send_Message(0x10004, (dword)m_alphablenderHandle, m_id, g_alphablenderFormat, m_alphablenderData);

    if (m_damageHandle != -1)
        m_api->DeleteEntity((dword)m_damageHandle);

    if (m_smokeHandle != -1)
        m_api->DeleteEntity((dword)m_smokeHandle);

    if (unk_47C0 >= 0)
        m_soundService->ControlSound((dword)unk_47C0, 0);

    if (m_sinkSoundHandle >= 0)
        m_soundService->ControlSound((dword)m_sinkSoundHandle, 0);

    if (m_path)
        delete m_path;

    if (m_waypoints)
        operator delete(m_waypoints);
}

SHIP_IDF::~SHIP_IDF()
{
    if (m_file)
        CloseHandle(m_file);
    if (m_recordOffsets)
        free(m_recordOffsets);
    if (m_recordKeys)
        free(m_recordKeys);
    m_recordOffsets = 0;
    m_recordKeys = 0;
    m_file = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}
