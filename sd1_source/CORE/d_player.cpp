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
    memset(unk_4B0, 0, 0x24);
    memset(unk_7EC, 0, 0x50);
    memset(&m_block, 0, 0x200);
    m_goodsNames = 0;
    m_itemNames = 0;
    memset(m_children, 0, 0x20);
    memset(&unk_08C, 0, 0x20);
    m_parent = 0;
    m_levelUpPending = 0;
    memset(&m_slot, 0, 0x1C);
    m_elapsedTime = 3000;
    m_profile.monthCount = 1;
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
            const char *entry = m_goodsNames + offset;
            if (!entry)
                return 0;
            if (!_strcmpi(name, entry))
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
            const char *entry = m_goodsNames + offset;
            if (!entry)
                return 0;
            if (!_strcmpi(name, entry))
            {
                if (index < 0 || index >= 0x80)
                    return 0;
                int result = amount;
                m_ship.goods[index] += amount;
                if (m_profile.items[index] < 0)
                    m_profile.items[index] = 0;
                return result;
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
            const char *entry = m_itemNames + offset;
            if (!entry)
                return 0;
            if (!_strcmpi(name, entry))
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
            const char *entry = m_itemNames + offset;
            if (!entry)
                return 0;
            if (!_strcmpi(name, entry))
            {
                if (index < 0 || index >= 0x80)
                    return 0;
                int result = amount;
                int newValue = m_profile.items[index] + amount;
                m_profile.items[index] = newValue;
                if (newValue < 0)
                    m_profile.items[index] = 0;
                return result;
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
            const char *entry = m_itemNames + offset;
            if (!entry)
                return 0;
            if (!_strcmpi(name, entry))
            {
                if (index < 0 || index >= 0x80)
                    return 0;
                int result = m_profile.items[index];
                if (result < amount)
                {
                    m_profile.items[index] = 0;
                }
                else
                {
                    m_profile.items[index] = result - amount;
                    return amount;
                }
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
    while (slot < 8 && m_children[slot])
        ++slot;
    if (slot >= 8)
        return 2;
    CORE_PLAYER *oldParent = child->m_parent;
    m_children[slot] = child;
    if (oldParent)
    {
        int idx = 1;
        while (idx < 8 && oldParent->m_children[idx] != child)
            ++idx;
        if (idx >= 8)
        {
            child->m_parent = m_children[0];
            return 0;
        }
        for (; idx < 7; ++idx)
            oldParent->m_children[idx] = oldParent->m_children[idx + 1];
        oldParent->m_children[7] = 0;
    }
    child->m_parent = m_children[0];
    return 0;
}

int CORE_PLAYER::RemoveChild(CORE_PLAYER *child)
{
    int idx = 1;
    while (idx < 8 && m_children[idx] != child)
        ++idx;
    if (idx >= 8)
        return 1;
    for (; idx < 7; ++idx)
        m_children[idx] = m_children[idx + 1];
    m_children[7] = 0;
    return 0;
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
    CORE_PLAYER_SAVE *saveData = (CORE_PLAYER_SAVE *)malloc(sizeof(CORE_PLAYER_SAVE));
    if (!saveData)
        return 0;
    saveData->size = 2384;
    saveData->state = m_state;
    saveData->parent = m_parent;
    *size = 2384;
    memcpy(saveData->children, m_children, sizeof(saveData->children));
    memcpy(saveData->unk_14C, unk_14C, 0x2C);
    memcpy(&saveData->profile, &m_profile, sizeof(saveData->profile));
    memcpy(saveData->unk_4B0, unk_4B0, sizeof(saveData->unk_4B0));
    memcpy(&saveData->ship, &m_ship, sizeof(saveData->ship));
    memcpy(saveData->unk_7C4, unk_7C4, sizeof(saveData->unk_7C4));
    memcpy(saveData->unk_7EC, unk_7EC, sizeof(saveData->unk_7EC));
    memcpy(saveData->date, &m_date.unk_34, sizeof(saveData->date));
    memcpy(&saveData->block, &m_block, sizeof(saveData->block));
    saveData->slot = m_slot;
    memcpy(saveData->slots, m_slots, sizeof(m_slots));
    return saveData;
}

int CORE_PLAYER::LoadRecord(CORE_PLAYER_SAVE *saveData)
{
    if (!saveData)
        return -1;
    if (saveData->size != 2384)
        return -1;
    m_state = saveData->state;
    memcpy(m_children, saveData->children, sizeof(m_children));
    m_parent = saveData->parent;
    memcpy(unk_14C, saveData->unk_14C, 0x24);
    unk_14C[9] = saveData->unk_14C[9];
    unk_14C[10] = saveData->unk_14C[10];
    memcpy(&m_profile, &saveData->profile, sizeof(m_profile));
    memcpy(unk_4B0, saveData->unk_4B0, sizeof(unk_4B0));
    memcpy(&m_ship, &saveData->ship, sizeof(m_ship));
    memcpy(unk_7C4, saveData->unk_7C4, sizeof(unk_7C4));
    memcpy(unk_7EC, saveData->unk_7EC, sizeof(unk_7EC));
    memcpy(&m_date.unk_34, saveData->date, sizeof(saveData->date));
    memcpy(&m_block, &saveData->block, sizeof(m_block));
    m_slot = saveData->slot;
    memcpy(m_slots, saveData->slots, sizeof(m_slots));

    int monthDurationSeed = 3000;
    int elapsedTime = 3000;
    int count = m_profile.monthCount;
    for (int i = 0; i < count + 1; ++i)
    {
        if (i)
        {
            if (i == 1)
            {
                elapsedTime = 3000;
            }
            else
            {
                monthDurationSeed = (int)((float)monthDurationSeed * 1.92f);
                elapsedTime += monthDurationSeed;
            }
        }
        else
        {
            elapsedTime = 0;
        }
    }
    m_elapsedTime = elapsedTime;
    return 0;
}

int CORE_PLAYER::AdvanceTime(int delta)
{
    CORE_PLAYER *cur = this;
    for (;;)
    {
        int accumulatedTime = delta + cur->m_profile.timeAccum;
        cur->m_profile.timeAccum = accumulatedTime;
        int remainingTime = accumulatedTime;
        int computedMonths = 1;
        int monthDuration = 3000;
        int currentMonthDuration = 3000;
        for (;;)
        {
            remainingTime -= currentMonthDuration;
            currentMonthDuration = (int)((float)monthDuration * 1.92f);
            monthDuration = currentMonthDuration;
            if (remainingTime <= 0)
                break;
            ++computedMonths;
        }
        int oldMonthCount = cur->m_profile.monthCount;
        int monthsAdvanced = computedMonths - oldMonthCount;
        if (computedMonths > oldMonthCount)
        {
            cur->m_profile.monthCount = computedMonths;
            int monthIndex = 0;
            int countPlusOne = computedMonths + 1;
            cur->m_levelUpPending = 1;
            int totalDuration = 3000;
            int elapsedTime;
            if (countPlusOne > 0)
            {
                do
                {
                    if (monthIndex)
                    {
                        if (monthIndex == 1)
                        {
                            elapsedTime = 3000;
                        }
                        else
                        {
                            totalDuration = (int)((float)totalDuration * 1.92f);
                            elapsedTime += totalDuration;
                        }
                    }
                    else
                    {
                        elapsedTime = 0;
                    }
                    ++monthIndex;
                } while (monthIndex < countPlusOne);
            }
            int blockFlags = cur->m_block.flags;
            cur->m_elapsedTime = elapsedTime;
            if (blockFlags & 4)
            {
                cur->m_profile.freeSkillPoints = 5 * monthsAdvanced + cur->m_profile.freeSkillPoints;
            }
            else if (blockFlags & 8)
            {
                cur->m_profile.freeSkillPoints += 4 * monthsAdvanced;
            }
            else
            {
                cur->m_profile.freeSkillPoints = 3 * monthsAdvanced + cur->m_profile.freeSkillPoints;
            }
        }
        int half = (cur->m_profile.monthCount - 1) / 2;
        int result = 6 - half - cur->m_ship.unk_2EC;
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
        int oldIndex = 0;
        CORE_PLAYER **scan = m_slots;
        while (oldIndex < 6 && *scan != oldChild)
        {
            ++scan;
            ++oldIndex;
        }
        if (oldIndex < 6)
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
    int idx = 0;
    while (idx < 6 && m_slots[idx] != other)
        ++idx;
    if (idx >= 6)
        return -1;
    m_slots[idx] = 0;
    return 0;
}

int CORE_PLAYER::FindChildSlot(CORE_PLAYER *other)
{
    int idx = 0;
    while (idx < 6 && m_slots[idx] != other)
        ++idx;
    if (idx >= 6)
        return -1;
    return idx;
}

// ---------------------------------------------------------------------------
// 0x1000E900 . 0x1000ECB0: quest script record file.
// ---------------------------------------------------------------------------

CORE_SCRIPT::CORE_SCRIPT()
{
    unk_00 = 0;
    m_recordCount = 0;
    unk_08 = 0;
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
    wsprintfA(m_fullPath, g_scriptRecordPathFormat, m_basePath, m_fileName);
    HANDLE h = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    dword header[3];
    DWORD read;
    if (!ReadFile(h, header, 0x0Cu, &read, 0))
    {
        CloseHandle(h);
        return 0;
    }
    CloseHandle(h);
    int count = header[1];
    if (count <= 0)
        return 0;

    wsprintfA(m_fullPath, g_scriptRecordPathFormat, m_basePath, m_fileName);
    HANDLE f = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (f == (HANDLE)-1)
        return 0;
    SetFilePointer(f, 12, 0, 0);
    {
        dword saveData[67];
        DWORD got;
        int current = 0;
        while (ReadFile(f, saveData, 0x10Cu, &got, 0))
        {
            if (current == index)
            {
                memcpy(&unk_rec0, saveData, 0x10C);
                if (m_recLength > m_bufferCap)
                {
                    if (m_buffer)
                        free(m_buffer);
                    dword cap = m_recLength;
                    m_buffer = 0;
                    m_bufferCap = cap;
                    m_buffer = malloc(cap);
                    if (!m_buffer)
                        break;
                }
                if (!ReadFile(f, m_buffer, m_recLength, &got, 0))
                    break;
                m_recData = m_buffer;
                m_currentRecord = index;
                CloseHandle(f);
                return 1;
            }
            SetFilePointer(f, saveData[1], 0, 1);
            if (++current >= count)
                break;
        }
    }
    CloseHandle(f);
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
    if (!m_isOpen)
        return 0;
    wsprintfA(m_fullPath, g_scriptRecordPathFormat, m_basePath, m_fileName);
    HANDLE h = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    dword header[3];
    DWORD read;
    if (ReadFile(h, header, 0x0Cu, &read, 0))
    {
        CloseHandle(h);
        unk_00 = header[0];
        m_recordCount = header[1];
        unk_08 = header[2];
        int count = header[1];
        if (count > 0)
        {
            for (int i = 0; i < count; ++i)
            {
                if (LoadRecordAt(i) && !_strcmpi(m_recName, name))
                    return 1;
            }
        }
    }
    else
    {
        CloseHandle(h);
    }
    LoadRecordAt(saved);
    return 0;
}
