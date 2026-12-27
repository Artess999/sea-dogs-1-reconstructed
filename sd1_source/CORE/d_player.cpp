#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"

// ---------------------------------------------------------------------------
// 0x1000DF10 . 0x1000E8E0: player records.
// ---------------------------------------------------------------------------

CORE_PLAYER::CORE_PLAYER()
{
    memset(&m_profile, 0, 0x338);
    memset(&m_ship, 0, 0x2F0);
    memset(&m_shipSkills, 0, 0x24);
    memset(&m_rig, 0, 0x50);
    memset(&m_block, 0, 0x200);
    m_goodsNames = 0;
    m_itemNames = 0;
    memset(m_children, 0, 0x20);
    memset(&unk_08C, 0, 0x20);
    m_parent = 0;
    m_levelUpPending = 0;
    memset(&m_slot, 0, 0x1C);
    m_nextRank = 3000;
    m_profile.rankNum = 1;
    m_slot = -1;
}

void CORE_PLAYER::SetNameTables(char *goodsNames, char *itemNames)
{
    m_goodsNames = goodsNames;
    m_itemNames = itemNames;
}

int CORE_PLAYER::GetGoods(const char *name)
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
                return m_ship.goods[index];
            }
        }
    }
    return 0;
}

int CORE_PLAYER::AddGoods(const char *name, int amount)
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
                m_ship.goods[index] += amount;
                if (m_profile.items[index] < 0)
                    m_profile.items[index] = 0;
                return amount;
            }
        }
    }
    return 0;
}

int CORE_PLAYER::GetItem(const char *name)
{
    if (m_itemNames)
    {
        int index = 0;
        for (int offset = 0; offset < 4096; offset += 32, ++index)
        {
            if (!(m_itemNames + offset))
                return 0;
            if (!_strcmpi(name, m_itemNames + offset))
            {
                if (index < 0 || index >= 0x80)
                    return 0;
                return m_profile.items[index];
            }
        }
    }
    return 0;
}

int CORE_PLAYER::AddItem(const char *name, int amount)
{
    if (m_itemNames)
    {
        int index = 0;
        for (int offset = 0; offset < 4096; offset += 32, ++index)
        {
            if (!(m_itemNames + offset))
                return 0;
            if (!_strcmpi(name, m_itemNames + offset))
            {
                if (index < 0 || index >= 0x80)
                    return 0;
                m_profile.items[index] += amount;
                if (m_profile.items[index] < 0)
                    m_profile.items[index] = 0;
                return amount;
            }
        }
    }
    return 0;
}

int CORE_PLAYER::TakeItem(const char *name, int amount)
{
    if (m_itemNames)
    {
        int index = 0;
        for (int offset = 0; offset < 4096; offset += 32, ++index)
        {
            if (!(m_itemNames + offset))
                return 0;
            if (!_strcmpi(name, m_itemNames + offset))
            {
                if (index < 0 || index >= 0x80)
                    return 0;
                int result = m_profile.items[index];
                if (result >= amount)
                {
                    m_profile.items[index] = result - amount;
                    return amount;
                }
                m_profile.items[index] = 0;
                return result;
            }
        }
    }
    return 0;
}

int CORE_PLAYER::FindChild(CORE_PLAYER *child)
{
    int result = 0;
    CORE_PLAYER **p = m_children;
    do
    {
        if (!*p && result)
            break;
        if (child == *p)
            return result;
        ++result;
        ++p;
    } while (result < 8);
    return -1;
}

int CORE_PLAYER::AddChild(CORE_PLAYER *child)
{
    if (!child)
        return 3;
    int slot = 1;
    while (slot < 8)
    {
        if (!m_children[slot])
        {
            CORE_PLAYER *oldParent = child->m_parent;
            m_children[slot] = child;
            if (oldParent)
                oldParent->RemoveChild(child);
            child->m_parent = m_children[0];
            return 0;
        }
        ++slot;
    }
    return 2;
}

int CORE_PLAYER::RemoveChild(CORE_PLAYER *child)
{
    int idx = 1;
    while (idx < 8)
    {
        if (m_children[idx] == child)
        {
            for (; idx < 7; ++idx)
                m_children[idx] = m_children[idx + 1];
            m_children[7] = 0;
            return 0;
        }
        ++idx;
    }
    return 1;
}

CORE_PLAYER_SAVE *CORE_PLAYER::SaveToBuffer(dword *size)
{
    return SaveRecord(size);
}

int CORE_PLAYER::LoadFromBuffer(CORE_PLAYER_SAVE *buffer)
{
    return LoadRecord(buffer);
}

CORE_PLAYER_SAVE *CORE_PLAYER::SaveRecord(dword *size)
{
    if (!size)
        return 0;
    dword *cursor = (dword *)malloc(sizeof(CORE_PLAYER_SAVE));
    if (!cursor)
        return 0;
    void *record = cursor;
    *cursor++ = 0x950;
    *cursor++ = m_state;
    *cursor++ = (dword)m_parent;
    memcpy(cursor, m_children, sizeof(m_children));
    cursor += 8;
    memcpy(cursor, unk_14C, sizeof(unk_14C));
    cursor += 8;
    memcpy(cursor, unk_16C, sizeof(unk_16C));
    cursor += 3;
    memcpy(cursor, &m_profile, sizeof(m_profile));
    cursor += sizeof(m_profile) / sizeof(dword);
    memcpy(cursor, &m_shipSkills, sizeof(m_shipSkills));
    cursor += 9;
    memcpy(cursor, &m_ship, sizeof(m_ship));
    cursor += sizeof(m_ship) / sizeof(dword);
    memcpy(cursor, m_borts, sizeof(m_borts));
    cursor += 10;
    memcpy(cursor, &m_rig, sizeof(m_rig));
    cursor += sizeof(m_rig) / sizeof(dword);
    memcpy(cursor, &m_date.m_unk_34, 6 * sizeof(dword));
    cursor += 6;
    memcpy(cursor, &m_block, sizeof(m_block));
    cursor += sizeof(m_block) / sizeof(dword);
    memcpy(cursor, &m_slot, sizeof(m_slot) + sizeof(m_slots));
    cursor += 7;
    *size = 0x950;
    return (CORE_PLAYER_SAVE *)record;
}

int CORE_PLAYER::LoadRecord(CORE_PLAYER_SAVE *saveData)
{
    if (!saveData)
        return -1;

    dword *cursor = (dword *)saveData;
    dword tag = *cursor++;
    if (tag != 0x950)
        return -1;

    m_state = *cursor++;
    m_parent = (CORE_PLAYER *)*cursor++;
    memcpy(m_children, cursor, sizeof(m_children));
    cursor += 8;
    memcpy(unk_14C, cursor, sizeof(unk_14C));
    cursor += 8;
    memcpy(unk_16C, cursor, sizeof(unk_16C));
    cursor += 3;
    memcpy(&m_profile, cursor, sizeof(m_profile));
    cursor += sizeof(m_profile) / sizeof(dword);
    memcpy(&m_shipSkills, cursor, sizeof(m_shipSkills));
    cursor += 9;
    memcpy(&m_ship, cursor, sizeof(m_ship));
    cursor += sizeof(m_ship) / sizeof(dword);
    memcpy(m_borts, cursor, sizeof(m_borts));
    cursor += 10;
    memcpy(&m_rig, cursor, sizeof(m_rig));
    cursor += sizeof(m_rig) / sizeof(dword);
    memcpy(&m_date.m_unk_34, cursor, 6 * sizeof(dword));
    cursor += 6;
    memcpy(&m_block, cursor, sizeof(m_block));
    cursor += sizeof(m_block) / sizeof(dword);
    memcpy(&m_slot, cursor, sizeof(m_slot) + sizeof(m_slots));
    cursor += 7;

    int nextRank = 3000;
    int rankXp;
    for (int i = 0; i < m_profile.rankNum + 1; ++i)
    {
        if (i == 0)
            rankXp = 0;
        else if (i == 1)
            rankXp = 3000;
        else
        {
            nextRank = (int)(nextRank * 1.92f);
            rankXp += nextRank;
        }
    }
    m_nextRank = rankXp;
    return 0;
}

int CORE_PLAYER::UpdateExperience(int delta)
{
    CORE_PLAYER *cur = this;
    for (;;)
    {
        cur->m_profile.experience += delta;
        int remainingXp = cur->m_profile.experience;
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
        int oldRankNum = cur->m_profile.rankNum;
        int ranksGained = computedRank - oldRankNum;
        if (computedRank > oldRankNum)
        {
            cur->m_profile.rankNum = computedRank;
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
            int blockFlags = cur->m_block.flags;
            cur->m_nextRank = nextRankXp;
            if (blockFlags & 4)
            {
                cur->m_profile.freeSkillPoints = 5 * ranksGained + cur->m_profile.freeSkillPoints;
            }
            else if (blockFlags & 8)
            {
                cur->m_profile.freeSkillPoints += 4 * ranksGained;
            }
            else
            {
                cur->m_profile.freeSkillPoints = 3 * ranksGained + cur->m_profile.freeSkillPoints;
            }
        }
        int half = (cur->m_profile.rankNum - 1) / 2;
        int result = 6 - half - cur->m_ship.shipClass;
        cur->m_block.level = result;
        if (result < 0)
            cur->m_block.level = 0;
        if (cur->m_profile.isPlayer == 1)
            return result;
        cur = cur->m_parent;
        if (!cur)
            return result;
        delta /= 2;
    }
}

int CORE_PLAYER::SetChildSlot(CORE_PLAYER *other)
{
    if (!other)
        return 3;
    int slotIndex = other->m_slot;
    if (slotIndex < 0 || slotIndex >= 6)
        return -1;
    CORE_PLAYER *oldChild = m_slots[slotIndex];
    if (oldChild)
    {
        int oldIndex = FindChildSlot(oldChild);
        if (oldIndex >= 0)
            m_slots[oldIndex] = 0;
    }
    m_slots[slotIndex] = other;
    other->m_profile.location.type = 0;
    return 0;
}

int CORE_PLAYER::RemoveChildSlot(CORE_PLAYER *other)
{
    if (!other)
        return 3;
    int idx = FindChildSlot(other);
    if (idx < 0)
        return -1;
    m_slots[idx] = 0;
    return 0;
}

int CORE_PLAYER::FindChildSlot(CORE_PLAYER *other)
{
    for (int idx = 0; idx < 6; ++idx)
    {
        if (m_slots[idx] == other)
            return idx;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// 0x1000E900 . 0x1000ECB0: quest script record file.
// ---------------------------------------------------------------------------

CORE_SCRIPT::CORE_SCRIPT()
{
    memset(&unk_00, 0, 12);
    memset(&unk_rec0, 0, 0x10C);
    memset(m_basePath, 0, sizeof(m_basePath));
    memset(m_fileName, 0, sizeof(m_fileName));
    m_buffer = 0;
    m_bufferCap = 0;
    m_isOpen = 0;
    m_currentRecord = -1;
}

void CORE_SCRIPT::FreeBuffer()
{
    if (m_buffer)
        free(m_buffer);
    m_buffer = 0;
}

int CORE_SCRIPT::SetBasePath(const char *path)
{
    if (!path)
        return 0;
    strcpy(m_basePath, path);
    return 1;
}

int CORE_SCRIPT::Open(const char *fileName)
{
    strcpy(m_fileName, fileName);
    wsprintfA(m_fullPath, g_scriptOpenPathFormat, m_basePath, m_fileName);
    HANDLE h = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    DWORD read;
    if (!ReadFile(h, &unk_00, 0x0Cu, &read, 0))
    {
        CloseHandle(h);
        return 0;
    }
    CloseHandle(h);
    m_isOpen = 1;
    return 1;
}

BOOL CORE_SCRIPT::LoadRecordAt(int index)
{
    if (!m_isOpen)
        return 0;
    int header[3];
    if (!header)
        return 0;
    DWORD read;
    HANDLE h;
    wsprintfA(m_fullPath, g_scriptRecordPathFormat, m_basePath, m_fileName);
    h = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    DWORD bytesRead;
    if (!ReadFile(h, header, 0x0Cu, &bytesRead, 0))
    {
        CloseHandle(h);
        return 0;
    }
    CloseHandle(h);
    if (header[1] > 0)
    {
        wsprintfA(m_fullPath, g_pathJoinFormatAlt2, m_basePath, m_fileName);
        HANDLE f = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        if (f == (HANDLE)-1)
            return 0;
        SetFilePointer(f, 12, 0, 0);
        dword saveData[67];
        for (int current = 0; current < header[1]; ++current)
        {
            if (!ReadFile(f, saveData, 0x10Cu, &read, 0))
            {
                CloseHandle(f);
                return 0;
            }
            if (current == index)
            {
                memcpy(&unk_rec0, saveData, 0x10C);
                if (m_recLength > m_bufferCap)
                {
                    if (m_buffer)
                        free(m_buffer);
                    m_buffer = 0;
                    m_bufferCap = m_recLength;
                    m_buffer = malloc(m_recLength);
                    if (!m_buffer)
                    {
                        CloseHandle(f);
                        return 0;
                    }
                }
                if (!ReadFile(f, m_buffer, m_recLength, &read, 0))
                {
                    CloseHandle(f);
                    return 0;
                }
                m_recData = m_buffer;
                m_currentRecord = index;
                CloseHandle(f);
                return 1;
            }
            SetFilePointer(f, saveData[1], 0, 1);
        }
    }
    return 0;
}

int CORE_SCRIPT::LoadRecord(int index)
{
    return LoadRecordAt(index) ? 1 : 0;
}

int CORE_SCRIPT::GetCurrentRecord()
{
    return m_currentRecord;
}

int CORE_SCRIPT::LoadRecordByName(char *name)
{
    int saved = m_currentRecord;
    int count;
    dword header[3];
    DWORD read;
    HANDLE h;
    int i;
    if (!m_isOpen)
    {
        count = 0;
        goto check;
    }
    if (!header)
        goto fail;
    wsprintfA(m_fullPath, g_scriptRecordPathFormat, m_basePath, m_fileName);
    h = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == (HANDLE)-1)
        goto fail;
    if (!ReadFile(h, header, 0x0Cu, &read, 0))
    {
        CloseHandle(h);
        count = 0;
        goto check;
    }
    CloseHandle(h);
    memcpy(this, header, 0x0C);
    count = m_recordCount;
check:
    for (i = 0; i < count; i++)
    {
        if (LoadRecordAt(i) && !_strcmpi(m_recName, name))
            return 1;
    }
    LoadRecordAt(saved);
    return 0;
fail:
    count = 0;
    goto check;
}
