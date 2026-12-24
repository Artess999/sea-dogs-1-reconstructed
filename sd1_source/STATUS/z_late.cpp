#include <windows.h>
#include <string.h>
#include "STATUS.h"
#include "s_stuff.h"

// 0x1000ECC0
CControl::CControl()
{
    m_dragAccum = 0;
    m_flags = 0;
    m_state = 0;
    m_id = -1;
    m_userData = 0;
    m_type = -1;
    m_enabled = 1;
    m_inputActive = 1;
    m_stepSize = 80;
    m_color = 0xCEFFFF;
    memset(m_title, 0, sizeof(m_title));
}

// 0x10001DB0
void CLogBook::SetCurrentQuest(long q)
{
    try
    {
        m_currentQuest = (int)q;
        NewPage(0);
    }
    catch (int errorCode)
    {
        g_log->AppendTrace((void *)errorCode);
        g_log->AppendTrace(g_strLogCLogBookSetCurrentQuest);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_strLogCLogBookSetCurrentQuest);
        throw;
    }
}

// 0x1000CC70
void __stdcall CSStuff::GetSkills(long code, long *our_points, long *officer_points)
{
    if ((int)code < 0 || code >= 9)
        return;
    if (our_points)
        *our_points = g_player->m_stats[code];
    if (officer_points)
    {
        *officer_points = 0;
        for (int i = 0; i < 6; ++i)
        {
            if (g_player->m_slots[i])
                *officer_points += g_player->m_slots[i]->m_stats[code];
        }
    }
}

// 0x1000D080
void CSStuff::AddOneSkillPoint()
{
    STUFF_PLAYER_VIEW *player = (STUFF_PLAYER_VIEW *)g_player;
    if (player->m_freeSkillPoints <= 0)
        return;
    int skill = m_selectedSkill;
    if (skill < 0)
        return;
    if (g_player->m_stats[skill] == 9)
        return;
    --player->m_freeSkillPoints;
    m_rebuild = 1;
    ++g_player->m_stats[skill];
}

// 0x1000D0D0
void CSStuff::DelOneSkillPoint()
{
    STUFF_PLAYER_VIEW *player = (STUFF_PLAYER_VIEW *)g_player;
    if (player->m_freeSkillPoints <= 0)
        return;
    int skill = m_selectedSkill;
    if (skill < 0)
        return;
    if (g_player->m_stats[skill] <= 0)
        return;
    ++player->m_freeSkillPoints;
    m_rebuild = 1;
    --g_player->m_stats[skill];
}

// 0x1000D120
void CSStuff::ProcessOfficersOrder()
{
    int count = 0;
    int *dst = &m_officerOrder[0];
    int i;
    for (i = 0; i < 6; ++i)
    {
        if (g_player->m_slots[i])
        {
            *dst = i;
            ++count;
            ++dst;
        }
    }
    dst = &m_officerOrder[count];
    int j;
    for (j = 0; j < 6; ++j)
    {
        if (!g_player->m_slots[j])
            *dst++ = j;
    }
}

// 0x10001640
dword UI_PANEL::Stop()
{
    m_stopRequested = 1;
    return 1;
}

// 0x10001660
void UI_PANEL::v8(dword)
{
}

// 0x10001650
dword UI_PANEL::Ready()
{
    return 1;
}

// 0x10002360
dword UI_PANEL::ProcessMessage(LPBYTE pMData)
{
    return pMData != 0;
}

// 0x10012EE0 -- split token before first delimiter char; returns pointer after it
char *__fastcall STATUS_CutToken(const char *src, char *dst, const char *delims)
{
    if (!src || !dst || !delims)
        return 0;
    unsigned int len = (unsigned int)strlen(src) + 1;
    int remaining = (int)len - 2;
    const char *cursor = src;
    char *out = dst;
    if (len != 1)
    {
        char delim = delims[0];
        do
        {
            if (*cursor == delim)
                break;
            *out++ = *cursor++;
        } while (remaining--);
    }
    *out = 0;
    char *result = const_cast<char *>(cursor + 1);
    if (remaining <= 0)
        return const_cast<char *>(cursor);
    return result;
}

// 0x10001270
void STATUS_IDF::Close()
{
    if (m_hFile)
        CloseHandle(m_hFile);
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

// 0x10001580
const char *STATUS_IDF::FindField(int record, const char *fieldName)
{
    if (record >= m_recordCount)
        return 0;
    if (record < 0)
        return 0;

    LoadRecord(record);
    for (dword i = 0; i < m_fieldCount; ++i)
    {
        if (_strcmpi(fieldName, m_fields[i].name) == 0)
        {
            m_lastFieldIndex = (int)i;
            return m_fields[i].value;
        }
    }
    return 0;
}

// 0x10001060
STATUS_IDF::STATUS_IDF()
{
    m_recordCount = 0;
    m_hFile = 0;
    m_header2 = 0;
    m_offsets = 0;
    m_keys = 0;
    m_currentRecord = 0xFFFFFFFF;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

// 0x10002B60
STATUS_DATA::~STATUS_DATA()
{
}
