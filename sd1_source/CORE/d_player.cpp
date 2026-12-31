#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "CORE.h"

PLAYER::PLAYER()
{
    memset(&m_profile, 0, sizeof(m_profile));
    memset(&m_ship, 0, sizeof(m_ship));
    memset(&m_shipSkills, 0, sizeof(m_shipSkills));
    memset(&m_rig, 0, sizeof(m_rig));
    memset(&m_block, 0, sizeof(m_block));
    m_goodsNames = 0;
    m_itemNames = 0;
    memset(m_children, 0, sizeof(m_children));
    memset(&m_pointers, 0, sizeof(m_pointers));
    m_parent = 0;
    m_levelUpPending = 0;
    memset(&m_slotBlock, 0, sizeof(m_slotBlock));
    m_nextRank = 3000;
    m_profile.m_rankNum = 1;
    m_slotBlock.m_slot = -1;
}

void PLAYER::SetNameTables(char (*goodsNames)[32], char (*itemNames)[32])
{
    m_goodsNames = goodsNames;
    m_itemNames = itemNames;
}

int PLAYER::GetGoods(const char *name)
{
    if (m_goodsNames)
    {
        int index = 0;
        for (; index < (int)(sizeof(m_ship.m_goods) / sizeof(m_ship.m_goods[0])); ++index)
        {
            if (!(m_goodsNames[index]))
                return 0;
            if (!_strcmpi(name, m_goodsNames[index]))
            {
                if (index < 0 || index >= (int)(sizeof(m_ship.m_goods) / sizeof(m_ship.m_goods[0])))
                    return 0;
                return m_ship.m_goods[index];
            }
        }
    }
    return 0;
}

int PLAYER::AddGoods(const char *name, int amount)
{
    if (m_goodsNames)
    {
        int index = 0;
        for (; index < (int)(sizeof(m_ship.m_goods) / sizeof(m_ship.m_goods[0])); ++index)
        {
            if (!(m_goodsNames[index]))
                return 0;
            if (!_strcmpi(name, m_goodsNames[index]))
            {
                if (index < 0 || index >= (int)(sizeof(m_ship.m_goods) / sizeof(m_ship.m_goods[0])))
                    return 0;
                m_ship.m_goods[index] += amount;
                if (m_profile.m_items[index] < 0)
                    m_profile.m_items[index] = 0;
                return amount;
            }
        }
    }
    return 0;
}

int PLAYER::GetItem(const char *name)
{
    if (m_itemNames)
    {
        int index = 0;
        for (; index < (int)(sizeof(m_profile.m_items) / sizeof(m_profile.m_items[0])); ++index)
        {
            if (!(m_itemNames[index]))
                return 0;
            if (!_strcmpi(name, m_itemNames[index]))
            {
                if (index < 0 || index >= (int)(sizeof(m_profile.m_items) / sizeof(m_profile.m_items[0])))
                    return 0;
                return m_profile.m_items[index];
            }
        }
    }
    return 0;
}

int PLAYER::AddItem(const char *name, int amount)
{
    if (m_itemNames)
    {
        int index = 0;
        for (; index < (int)(sizeof(m_profile.m_items) / sizeof(m_profile.m_items[0])); ++index)
        {
            if (!(m_itemNames[index]))
                return 0;
            if (!_strcmpi(name, m_itemNames[index]))
            {
                if (index < 0 || index >= (int)(sizeof(m_profile.m_items) / sizeof(m_profile.m_items[0])))
                    return 0;
                m_profile.m_items[index] += amount;
                if (m_profile.m_items[index] < 0)
                    m_profile.m_items[index] = 0;
                return amount;
            }
        }
    }
    return 0;
}

int PLAYER::TakeItem(const char *name, int amount)
{
    if (m_itemNames)
    {
        int index = 0;
        for (; index < (int)(sizeof(m_profile.m_items) / sizeof(m_profile.m_items[0])); ++index)
        {
            if (!(m_itemNames[index]))
                return 0;
            if (!_strcmpi(name, m_itemNames[index]))
            {
                if (index < 0 || index >= (int)(sizeof(m_profile.m_items) / sizeof(m_profile.m_items[0])))
                    return 0;
                int result = m_profile.m_items[index];
                if (result >= amount)
                {
                    m_profile.m_items[index] = result - amount;
                    return amount;
                }
                m_profile.m_items[index] = 0;
                return result;
            }
        }
    }
    return 0;
}

int PLAYER::FindChild(PLAYER *child)
{
    int result = 0;
    PLAYER **childSlot = m_children;
    do
    {
        if (!*childSlot && result)
            break;
        if (child == *childSlot)
            return result;
        ++result;
        ++childSlot;
    } while (result < (int)(sizeof(m_children) / sizeof(m_children[0])));
    return -1;
}

int PLAYER::AddChild(PLAYER *child)
{
    if (!child)
        return 3;
    int slot = 1;
    while (slot < (int)(sizeof(m_children) / sizeof(m_children[0])))
    {
        if (!m_children[slot])
        {
            PLAYER *oldParent = child->m_parent;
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

int PLAYER::RemoveChild(PLAYER *child)
{
    int childIndex = 1;
    while (childIndex < (int)(sizeof(m_children) / sizeof(m_children[0])))
    {
        if (m_children[childIndex] == child)
        {
            for (; childIndex < (int)(sizeof(m_children) / sizeof(m_children[0])) - 1; ++childIndex)
                m_children[childIndex] = m_children[childIndex + 1];
            m_children[(int)(sizeof(m_children) / sizeof(m_children[0])) - 1] = 0;
            return 0;
        }
        ++childIndex;
    }
    return 1;
}

PLAYER_SAVE *PLAYER::SaveToBuffer(dword *size)
{
    return SaveRecord(size);
}

int PLAYER::LoadFromBuffer(PLAYER_SAVE *buffer)
{
    return LoadRecord(buffer);
}

PLAYER_SAVE *PLAYER::SaveRecord(dword *size)
{
    if (!size)
        return 0;
    dword *cursor = (dword *)malloc(sizeof(PLAYER_SAVE));
    if (!cursor)
        return 0;
    void *record = cursor;
    *cursor++ = sizeof(PLAYER_SAVE);
    *cursor++ = m_state;
    *cursor++ = (dword)m_parent;
    memcpy(cursor, m_children, sizeof(m_children));
    cursor += sizeof(m_children) / sizeof(dword);
    memcpy(cursor, m_unk_14C, sizeof(m_unk_14C));
    cursor += sizeof(m_unk_14C) / sizeof(dword);
    memcpy(cursor, &m_tail, sizeof(m_tail));
    cursor += sizeof(m_tail) / sizeof(dword);
    memcpy(cursor, &m_profile, sizeof(m_profile));
    cursor += sizeof(m_profile) / sizeof(dword);
    memcpy(cursor, &m_shipSkills, sizeof(m_shipSkills));
    cursor += sizeof(m_shipSkills) / sizeof(dword);
    memcpy(cursor, &m_ship, sizeof(m_ship));
    cursor += sizeof(m_ship) / sizeof(dword);
    memcpy(cursor, m_borts, sizeof(m_borts));
    cursor += sizeof(m_borts) / sizeof(dword);
    memcpy(cursor, &m_rig, sizeof(m_rig));
    cursor += sizeof(m_rig) / sizeof(dword);
    memcpy(cursor, &m_date.m_time.m_milliseconds, sizeof(m_date.m_time));
    cursor += sizeof(m_date.m_time) / sizeof(dword);
    memcpy(cursor, &m_block, sizeof(m_block));
    cursor += sizeof(m_block) / sizeof(dword);
    memcpy(cursor, &m_slotBlock, sizeof(m_slotBlock));
    cursor += sizeof(m_slotBlock) / sizeof(dword);
    *size = sizeof(PLAYER_SAVE);
    return (PLAYER_SAVE *)record;
}

int PLAYER::LoadRecord(PLAYER_SAVE *saveData)
{
    if (!saveData)
        return -1;

    dword *cursor = (dword *)saveData;
    dword tag = *cursor++;
    if (tag != sizeof(PLAYER_SAVE))
        return -1;

    m_state = *cursor++;
    m_parent = (PLAYER *)*cursor++;
    memcpy(m_children, cursor, sizeof(m_children));
    cursor += sizeof(m_children) / sizeof(dword);
    memcpy(m_unk_14C, cursor, sizeof(m_unk_14C));
    cursor += sizeof(m_unk_14C) / sizeof(dword);
    memcpy(&m_tail, cursor, sizeof(m_tail));
    cursor += sizeof(m_tail) / sizeof(dword);
    memcpy(&m_profile, cursor, sizeof(m_profile));
    cursor += sizeof(m_profile) / sizeof(dword);
    memcpy(&m_shipSkills, cursor, sizeof(m_shipSkills));
    cursor += sizeof(m_shipSkills) / sizeof(dword);
    memcpy(&m_ship, cursor, sizeof(m_ship));
    cursor += sizeof(m_ship) / sizeof(dword);
    memcpy(m_borts, cursor, sizeof(m_borts));
    cursor += sizeof(m_borts) / sizeof(dword);
    memcpy(&m_rig, cursor, sizeof(m_rig));
    cursor += sizeof(m_rig) / sizeof(dword);
    memcpy(&m_date.m_time.m_milliseconds, cursor, sizeof(m_date.m_time));
    cursor += sizeof(m_date.m_time) / sizeof(dword);
    memcpy(&m_block, cursor, sizeof(m_block));
    cursor += sizeof(m_block) / sizeof(dword);
    memcpy(&m_slotBlock, cursor, sizeof(m_slotBlock));
    cursor += sizeof(m_slotBlock) / sizeof(dword);

    int nextRank = 3000;
    int rankXp;
    for (int i = 0; i < m_profile.m_rankNum + 1; ++i)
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

int PLAYER::SetChildSlot(PLAYER *other)
{
    if (!other)
        return 3;
    int slotIndex = other->m_slotBlock.m_slot;
    if (slotIndex < 0 || slotIndex >= 6)
        return -1;
    PLAYER *oldChild = m_slotBlock.m_slots[slotIndex];
    if (oldChild)
    {
        int oldIndex = FindChildSlot(oldChild);
        if (oldIndex >= 0)
            m_slotBlock.m_slots[oldIndex] = 0;
    }
    m_slotBlock.m_slots[slotIndex] = other;
    other->m_profile.m_location.m_type = PLAYER_LOCATION_TYPE_VOID;
    return 0;
}

int PLAYER::RemoveChildSlot(PLAYER *other)
{
    if (!other)
        return 3;
    int slotIndex = FindChildSlot(other);
    if (slotIndex < 0)
        return -1;
    m_slotBlock.m_slots[slotIndex] = 0;
    return 0;
}

int PLAYER::FindChildSlot(PLAYER *other)
{
    for (int idx = 0; idx < (int)(sizeof(m_slotBlock.m_slots) / sizeof(m_slotBlock.m_slots[0])); ++idx)
    {
        if (m_slotBlock.m_slots[idx] == other)
            return idx;
    }
    return -1;
}

CORE_SCRIPT::CORE_SCRIPT()
{
    memset(&unk_00, 0, offsetof(CORE_SCRIPT, unk_rec0) - offsetof(CORE_SCRIPT, unk_00));
    memset(&unk_rec0, 0, offsetof(CORE_SCRIPT, m_currentRecord) - offsetof(CORE_SCRIPT, unk_rec0));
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
    wsprintfA(m_fullPath, "%s\\%s", m_basePath, m_fileName);
    HANDLE fileHandle = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return 0;
    DWORD read;
    if (!ReadFile(fileHandle, &unk_00, offsetof(CORE_SCRIPT, unk_rec0) - offsetof(CORE_SCRIPT, unk_00), &read, 0))
    {
        CloseHandle(fileHandle);
        return 0;
    }
    CloseHandle(fileHandle);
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
    HANDLE fileHandle;
    wsprintfA(m_fullPath, g_scriptRecordPathFormat, m_basePath, m_fileName);
    fileHandle = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return 0;
    DWORD bytesRead;
    if (!ReadFile(fileHandle, header, sizeof(header), &bytesRead, 0))
    {
        CloseHandle(fileHandle);
        return 0;
    }
    CloseHandle(fileHandle);
    if (header[1] > 0)
    {
        wsprintfA(m_fullPath, "%s\\%s", m_basePath, m_fileName);
        HANDLE fileHandle = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        if (fileHandle == INVALID_HANDLE_VALUE)
            return 0;
        SetFilePointer(fileHandle, sizeof(header), 0, 0);
        dword saveData[67];
        for (int current = 0; current < header[1]; ++current)
        {
            if (!ReadFile(fileHandle, saveData,
                          offsetof(CORE_SCRIPT, m_currentRecord) - offsetof(CORE_SCRIPT, unk_rec0), &read, 0))
            {
                CloseHandle(fileHandle);
                return 0;
            }
            if (current == index)
            {
                memcpy(&unk_rec0, saveData, offsetof(CORE_SCRIPT, m_currentRecord) - offsetof(CORE_SCRIPT, unk_rec0));
                if (m_recLength > m_bufferCap)
                {
                    if (m_buffer)
                        free(m_buffer);
                    m_buffer = 0;
                    m_bufferCap = m_recLength;
                    m_buffer = malloc(m_recLength);
                    if (!m_buffer)
                    {
                        CloseHandle(fileHandle);
                        return 0;
                    }
                }
                if (!ReadFile(fileHandle, m_buffer, m_recLength, &read, 0))
                {
                    CloseHandle(fileHandle);
                    return 0;
                }
                m_recData = m_buffer;
                m_currentRecord = index;
                CloseHandle(fileHandle);
                return 1;
            }
            SetFilePointer(fileHandle, saveData[1], 0, 1);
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
    HANDLE fileHandle;
    int i;
    if (!m_isOpen)
    {
        count = 0;
        goto check;
    }
    if (!header)
        goto fail;
    wsprintfA(m_fullPath, g_scriptRecordPathFormat, m_basePath, m_fileName);
    fileHandle = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        goto fail;
    if (!ReadFile(fileHandle, header, sizeof(header), &read, 0))
    {
        CloseHandle(fileHandle);
        count = 0;
        goto check;
    }
    CloseHandle(fileHandle);
    memcpy(this, header, sizeof(header));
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
