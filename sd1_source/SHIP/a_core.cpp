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
    if (!text)
        return 0;
    if (!delim)
        return 0;
    const char *cursor = text;
    const char *delimStart = delim;
    if (!strlen(text))
        return 0;
    int textLen = (int)strlen(text);
    int delimLen = (int)strlen(delim);
    int scanPos = 0;
    if (textLen > 0)
    {
        do
        {
            const char *matchStart = cursor;
            if (*cursor == *delim)
            {
                int matchIndex = 0;
                if (delimLen <= 0)
                    break;
                while (1)
                {
                    char expected = *delim;
                    char actual = *cursor;
                    ++delim;
                    ++cursor;
                    if (actual != expected)
                        break;
                    ++matchIndex;
                    if (matchIndex >= delimLen)
                    {
                        if (*cursor == ' ')
                        {
                            do
                            {
                                ++cursor;
                            } while (*cursor == ' ');
                        }
                        return cursor;
                    }
                }
                delim = delimStart;
                cursor = matchStart;
            }
            ++cursor;
            ++scanPos;
        } while (scanPos < textLen);
        return 0;
    }
    if (textLen == 0)
        return 0;
    if (*cursor == ' ')
    {
        do
        {
            ++cursor;
        } while (*cursor == ' ');
    }
    return cursor;
}

SHIP_PATH::~SHIP_PATH()
{
}

SHIP_PATH::SHIP_PATH(const char *sub, const char *logic, const char *lang)
{
    GetCurrentDirectoryA(0xFFu, m_path);
    int pathLen = (int)strlen(m_path);
    m_path[pathLen] = '\\';
    m_path[pathLen + 1] = '\0';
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

const char *SHIP_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returnedString[1024];
    memset(destination, 0, sizeof(destination));
    const char *cursor = source;
    const char *nextDelimiter = SHIP_FindDelimiter(source, "#");
    if (nextDelimiter)
    {
        do
        {
            strncat(destination, cursor, nextDelimiter - cursor - 1);
            cursor = nextDelimiter;
            if (nextDelimiter)
            {
                int segmentLength = (int)strlen(nextDelimiter) + 1;
                char *keyCursor = keyName;
                int keyRemaining = segmentLength - 2;
                if (segmentLength != 1)
                {
                    char delimiterChar = '#';
                    do
                    {
                        if (*cursor == delimiterChar)
                            break;
                        *keyCursor++ = *cursor++;
                    } while (keyRemaining--);
                }
                *keyCursor = 0;
                if (keyRemaining > 0)
                    ++cursor;
            }
            else
            {
                cursor = 0;
            }
            returnedString[0] = 0;
            GetPrivateProfileStringA(g_strIniSectionMain, keyName, g_strIniDefaultValue, returnedString, 0x400u,
                                     m_iniFile);
            strcat(destination, returnedString);
            nextDelimiter = SHIP_FindDelimiter(cursor, "#");
        } while (nextDelimiter);
        if (cursor)
            strcat(destination, cursor);
        int copiedLength = (int)strlen(destination) + 1;
        memcpy(source, destination, copiedLength);
        return (const char *)copiedLength;
    }
    return 0;
}

const char *SHIP_PATH::ResolveText(char *buffer, const char *key)
{
    if (buffer)
    {
        if (key)
        {
            sprintf(buffer, g_strIniKeyFormat_0, key);
            return ResolveIni(buffer);
        }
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
        return 0;
    SetFilePointer(fileHandle, 0, 0, 0);
    DWORD bytesRead;
    if (!ReadFile(m_file, &unk_header04, 0x0Cu, &bytesRead, 0))
        return 0;
    if (!LoadIndex())
        return 0;
    strcpy(m_fileName, fileName);
    m_cachedRecord = -1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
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
        for (int goodsIndex = 0; goodsIndex < 0x80; ++goodsIndex)
        {
            const char *entry = m_goodsNames + goodsIndex * 32;
            if (!entry)
                return 0;
            if (!_strcmpi(name, entry))
            {
                if (goodsIndex < 0 || goodsIndex >= 0x80)
                    return 0;
                int have = m_ship.m_goods[goodsIndex];
                if (have >= count)
                {
                    m_ship.m_goods[goodsIndex] = have - count;
                    return count;
                }
                m_ship.m_goods[goodsIndex] = 0;
                return have;
            }
        }
    }
    return 0;
}

int PLAYER::AdvanceTime(int delta)
{
    PLAYER *cur = this;
    for (;;)
    {
        int accumulatedTime = delta + cur->m_profile.m_timeAccum;
        cur->m_profile.m_timeAccum = accumulatedTime;
        int remainingTime = accumulatedTime;
        int monthCount = 1;
        int monthSpan = 3000;
        for (;;)
        {
            remainingTime -= monthSpan;
            monthSpan = (int)((float)monthSpan * 1.92f);
            if (remainingTime <= 0)
                break;
            ++monthCount;
        }
        int oldMonthCount = cur->m_profile.m_monthCount;
        int newMonths = monthCount - oldMonthCount;
        if (monthCount > oldMonthCount)
        {
            cur->m_profile.m_monthCount = monthCount;
            int monthIndex = 0;
            int monthLimit = monthCount + 1;
            cur->m_levelUpPending = 1;
            int monthDuration = 3000;
            int timeAtMonthStart = 0;
            if (monthLimit > 0)
            {
                do
                {
                    if (monthIndex)
                    {
                        if (monthIndex == 1)
                            timeAtMonthStart = 3000;
                        else
                        {
                            monthDuration = (int)((float)monthDuration * 1.92f);
                            timeAtMonthStart += monthDuration;
                        }
                    }
                    else
                    {
                        timeAtMonthStart = 0;
                    }
                    ++monthIndex;
                } while (monthIndex < monthLimit);
            }
            int blockFlags = cur->m_block.m_flags;
            cur->m_time = timeAtMonthStart;
            if (blockFlags & 4)
            {
                cur->m_profile.m_freeSkillPoints = 5 * newMonths + cur->m_profile.m_freeSkillPoints;
            }
            else
            {
                if (blockFlags & 8)
                {
                    cur->m_profile.m_freeSkillPoints += 4 * newMonths;
                }
                else
                {
                    cur->m_profile.m_freeSkillPoints = 3 * newMonths + cur->m_profile.m_freeSkillPoints;
                }
            }
        }
        int half = (cur->m_profile.m_monthCount - 1) / 2;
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

int PLAYER::ApplyDamage(int amount, int type)
{
    if (type)
    {
        if (type == 2)
        {
            int remainingCrew = m_ship.m_crewCur - amount;
            m_ship.m_crewCur = remainingCrew;
            if (remainingCrew < 0)
                m_ship.m_crewCur = 0;
            int maxCrew = m_ship.m_crewMax;
            if (maxCrew)
                m_ship.m_crewRatio = (float)m_ship.m_crewCur / (float)maxCrew;
            return maxCrew;
        }
        return type - 2;
    }
    int remainingHull = m_ship.m_hullCur - amount;
    m_ship.m_hullCur = remainingHull;
    if (remainingHull < 0)
        m_ship.m_hullCur = 0;
    int maxHull = m_ship.m_hullMax;
    if (maxHull)
        m_ship.m_hullRatio = (float)m_ship.m_hullCur / (float)maxHull;
    return maxHull;
}

int PLAYER::AdvanceTimeFor(int delta, PLAYER *other, int extra)
{
    if (!other)
        return AdvanceTime(delta);
    int result = 0;
    PLAYER **childSlot = m_children;
    while (*childSlot || !result)
    {
        if (other == *childSlot)
        {
            if (result >= 0)
                return result;
            break;
        }
        ++result;
        ++childSlot;
        if (result >= 8)
            break;
    }
    int classDifference = other->m_ship.m_shipClass - m_ship.m_shipClass;
    if (classDifference <= 0)
        classDifference = 1;
    return AdvanceTime(delta * classDifference);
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
//    new(0x26EA0), the SHIP_BASE/Entity base constructor (sub_10001000), the
//    member SHIP_IDF constructor (sub_10002F80), and the inlined SHIP()
//    initializer from SHIP.h. The inline SHIP() constructor in SHIP.h already
//    sets every field the reference sets in the factory:
//      m_entries=0; m_lastDate=0.0; m_state.m_hullRepairFraction=0.0;
//      m_state.m_plankCredit=0.0;
//      m_alphablenderHandle/m_smokeHandle/m_damageHandle/m_watertrailHandle=-1;
//      m_state.m_sailLevel=0; m_stormRemaining=m_stormStrength=0;
//      m_sinkSoundHandle=m_rotateSoundHandle=-1; m_mainPlayer=0; m_damageTimer=0;
//      m_tailIds[32]=0xFFFFFFFF; m_state.m_sinkAngVelX/Y/Z=0;
//      unk_48C0=0; strcpy(m_state.m_enemyName, g_defaultEnemyName);
//      strcpy(m_state.m_entityName, g_defaultEntityName); m_steerLeft=m_steerRight=0;
//      m_path=0; m_waypoints=0.
//  - No new fields, interfaces or strings are required. Keep `name` unused.

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new SHIP();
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
