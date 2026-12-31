#include <windows.h>
#include <string.h>
#include "STATUS.h"
#include "s_stuff.h"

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
        g_log->AppendTrace((void *)g_strLogCLogBookSetCurrentQuest);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_strLogCLogBookSetCurrentQuest);
        throw;
    }
}

void CSStuff::GetSkills(long code, long *our_points, long *officer_points)
{
    if ((int)code < 0 || code >= STATUS_SKILL_COUNT)
        return;
    if (our_points)
        *our_points = g_player->m_block.m_stats[code];
    if (officer_points)
    {
        *officer_points = 0;
        for (int i = 0; i < (int)(sizeof(g_player->m_slotBlock.m_slots) / sizeof(g_player->m_slotBlock.m_slots[0]));
             ++i)
        {
            if (g_player->m_slotBlock.m_slots[i])
                *officer_points += g_player->m_slotBlock.m_slots[i]->m_block.m_stats[code];
        }
    }
}

void CSStuff::AddOneSkillPoint()
{
    if (g_player->m_profile.m_freeSkillPoints <= 0)
        return;
    int skill = m_selectedSkill;
    if (skill < 0)
        return;
    if (g_player->m_block.m_stats[skill] == 9)
        return;
    --g_player->m_profile.m_freeSkillPoints;
    ++g_player->m_block.m_stats[skill];
    m_rebuild = 1;
}

void CSStuff::DelOneSkillPoint()
{
    if (g_player->m_profile.m_freeSkillPoints <= 0)
        return;
    int skill = m_selectedSkill;
    if (skill < 0)
        return;
    if (g_player->m_block.m_stats[skill] <= 0)
        return;
    ++g_player->m_profile.m_freeSkillPoints;
    --g_player->m_block.m_stats[skill];
    m_rebuild = 1;
}

void CSStuff::ProcessOfficersOrder()
{
    int officerCount = 0;
    int i = 0;
    int *dst = &m_officerOrder[0];
    for (; i < (int)(sizeof(g_player->m_slotBlock.m_slots) / sizeof(g_player->m_slotBlock.m_slots[0])); ++i)
    {
        if (g_player->m_slotBlock.m_slots[i])
        {
            *dst = i;
            ++officerCount;
            ++dst;
        }
    }
    dst = &m_officerOrder[officerCount];
    int j;
    for (j = 0; j < (int)(sizeof(g_player->m_slotBlock.m_slots) / sizeof(g_player->m_slotBlock.m_slots[0])); ++j)
    {
        if (!g_player->m_slotBlock.m_slots[j])
            *dst++ = j;
    }
}

BOOL UI_PANEL::Stop()
{
    m_stopRequested = 1;
    return 1;
}

void UI_PANEL::v8(dword)
{
}

BOOL UI_PANEL::Ready()
{
    return 1;
}

BOOL UI_PANEL::ProcessMessage(LPBYTE pMData)
{
    return pMData != 0;
}

char *__fastcall STATUS_CutToken(const char *src, char *dst, const char *delims)
{
    if (!src || !dst || !delims)
        return 0;
    char *out = dst;
    int length = (int)strlen(src);
    while (length--)
    {
        if (*src == *delims)
            break;
        *out++ = *src++;
    }
    *out = 0;
    return length > 0 ? const_cast<char *>(src + 1) : const_cast<char *>(src);
}

void IDF::Close()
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

const char *IDF::FindField(int record, const char *fieldName)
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

IDF::IDF()
{
    m_recordCount = 0;
    m_hFile = 0;
    m_header2 = 0;
    m_offsets = 0;
    m_keys = 0;
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

WORLD_DATA::~WORLD_DATA()
{
}
