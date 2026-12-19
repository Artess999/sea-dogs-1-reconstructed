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
    memset(m_unk_4B0, 0, 0x24);
    memset(m_unk_7EC, 0, 0x50);
    memset(&m_block, 0, 0x200);
    m_goodsNames = 0;
    m_itemNames = 0;
    memset(m_children, 0, 0x20);
    memset(&m_unk_08C, 0, 0x20);
    m_parent = 0;
    m_flag = 0;
    memset(&m_slot, 0, 0x1C);
    m_time = 3000;
    m_profile.monthCount = 1;
    m_slot = -1;
}

void CORE_PLAYER::SetNameTables(char * goodsNames, char * itemNames)
{
    m_goodsNames = goodsNames;
    m_itemNames = itemNames;
}

int CORE_PLAYER::GetGoods(const char * name)
{
    if (m_goodsNames)
    {
        int v3 = 0;
        for (int v4 = 0; v4 < 4096; v4 += 32, ++v3)
        {
            const char * entry = m_goodsNames + v4;
            if (!entry)
                return 0;
            if (!_strcmpi(name, entry))
            {
                if (v3 < 0 || v3 >= 0x80)
                    return 0;
                return m_ship.goods[v3];
            }
        }
    }
    return 0;
}

int CORE_PLAYER::AddGoods(const char * name, int amount)
{
    if (m_goodsNames)
    {
        int v3 = 0;
        for (int v4 = 0; v4 < 4096; v4 += 32, ++v3)
        {
            const char * entry = m_goodsNames + v4;
            if (!entry)
                return 0;
            if (!_strcmpi(name, entry))
            {
                if (v3 < 0 || v3 >= 0x80)
                    return 0;
                int result = amount;
                m_ship.goods[v3] += amount;
                if (m_profile.items[v3] < 0)
                    m_profile.items[v3] = 0;
                return result;
            }
        }
    }
    return 0;
}

int CORE_PLAYER::GetItem(const char * name)
{
    if (m_itemNames)
    {
        int v3 = 0;
        for (int v4 = 0; v4 < 4096; v4 += 32, ++v3)
        {
            const char * entry = m_itemNames + v4;
            if (!entry)
                return 0;
            if (!_strcmpi(name, entry))
            {
                if (v3 < 0 || v3 >= 0x80)
                    return 0;
                return m_profile.items[v3];
            }
        }
    }
    return 0;
}

int CORE_PLAYER::AddItem(const char * name, int amount)
{
    if (m_itemNames)
    {
        int v3 = 0;
        for (int v4 = 0; v4 < 4096; v4 += 32, ++v3)
        {
            const char * entry = m_itemNames + v4;
            if (!entry)
                return 0;
            if (!_strcmpi(name, entry))
            {
                if (v3 < 0 || v3 >= 0x80)
                    return 0;
                int result = amount;
                int newValue = m_profile.items[v3] + amount;
                m_profile.items[v3] = newValue;
                if (newValue < 0)
                    m_profile.items[v3] = 0;
                return result;
            }
        }
    }
    return 0;
}

int CORE_PLAYER::TakeItem(const char * name, int amount)
{
    if (m_itemNames)
    {
        int v3 = 0;
        for (int v4 = 0; v4 < 4096; v4 += 32, ++v3)
        {
            const char * entry = m_itemNames + v4;
            if (!entry)
                return 0;
            if (!_strcmpi(name, entry))
            {
                if (v3 < 0 || v3 >= 0x80)
                    return 0;
                int result = m_profile.items[v3];
                if (result < amount)
                {
                    m_profile.items[v3] = 0;
                }
                else
                {
                    m_profile.items[v3] = result - amount;
                    return amount;
                }
                return result;
            }
        }
    }
    return 0;
}

int CORE_PLAYER::FindChild(CORE_PLAYER * child)
{
    int result = 0;
    CORE_PLAYER ** p = m_children;
    do
    {
        if (!*p && result)
            break;
        if (child == *p)
            return result;
        ++result;
        ++p;
    }
    while (result < 8);
    return -1;
}

int CORE_PLAYER::AddChild(CORE_PLAYER * child)
{
    if (!child)
        return 3;
    int slot = 1;
    while (slot < 8 && m_children[slot])
        ++slot;
    if (slot >= 8)
        return 2;
    CORE_PLAYER * oldParent = child->m_parent;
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

int CORE_PLAYER::RemoveChild(CORE_PLAYER * child)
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

CORE_PLAYER_SAVE * CORE_PLAYER::SaveToBuffer(dword * size)
{
    return SaveRecord(size);
}

int CORE_PLAYER::LoadFromBuffer(CORE_PLAYER_SAVE * buffer)
{
    return LoadRecord(buffer);
}

CORE_PLAYER_SAVE * CORE_PLAYER::SaveRecord(dword * size)
{
    if (!size)
        return 0;
    CORE_PLAYER_SAVE * rec = (CORE_PLAYER_SAVE *)malloc(sizeof(CORE_PLAYER_SAVE));
    if (!rec)
        return 0;
    rec->size = 2384;
    rec->state = m_state;
    rec->parent = m_parent;
    *size = 2384;
    memcpy(rec->children, m_children, sizeof(rec->children));
    memcpy(rec->unk_14C, m_unk_14C, 0x2C);
    memcpy(&rec->profile, &m_profile, sizeof(rec->profile));
    memcpy(rec->unk_4B0, m_unk_4B0, sizeof(rec->unk_4B0));
    memcpy(&rec->ship, &m_ship, sizeof(rec->ship));
    memcpy(rec->unk_7C4, m_unk_7C4, sizeof(rec->unk_7C4));
    memcpy(rec->unk_7EC, m_unk_7EC, sizeof(rec->unk_7EC));
    memcpy(rec->date, &m_date.m_unk_34, sizeof(rec->date));
    memcpy(&rec->block, &m_block, sizeof(rec->block));
    rec->slot = m_slot;
    memcpy(rec->slots, m_slots, sizeof(m_slots));
    return rec;
}

int CORE_PLAYER::LoadRecord(CORE_PLAYER_SAVE * rec)
{
    if (!rec)
        return -1;
    if (rec->size != 2384)
        return -1;
    m_state = rec->state;
    memcpy(m_children, rec->children, sizeof(m_children));
    m_parent = rec->parent;
    memcpy(m_unk_14C, rec->unk_14C, 0x24);
    m_unk_14C[9] = rec->unk_14C[9];
    m_unk_14C[10] = rec->unk_14C[10];
    memcpy(&m_profile, &rec->profile, sizeof(m_profile));
    memcpy(m_unk_4B0, rec->unk_4B0, sizeof(m_unk_4B0));
    memcpy(&m_ship, &rec->ship, sizeof(m_ship));
    memcpy(m_unk_7C4, rec->unk_7C4, sizeof(m_unk_7C4));
    memcpy(m_unk_7EC, rec->unk_7EC, sizeof(m_unk_7EC));
    memcpy(&m_date.m_unk_34, rec->date, sizeof(rec->date));
    memcpy(&m_block, &rec->block, sizeof(m_block));
    m_slot = rec->slot;
    memcpy(m_slots, rec->slots, sizeof(m_slots));

    int v11 = 3000;
    int v7 = 3000;
    int count = m_profile.monthCount;
    for (int i = 0; i < count + 1; ++i)
    {
        if (i)
        {
            if (i == 1)
            {
                v7 = 3000;
            }
            else
            {
                v11 = (int)((float)v11 * 1.92f);
                v7 += v11;
            }
        }
        else
        {
            v7 = 0;
        }
    }
    m_time = v7;
    return 0;
}

int CORE_PLAYER::AdvanceTime(int delta)
{
    CORE_PLAYER * cur = this;
    for (;;)
    {
        int v3 = delta + cur->m_profile.timeAccum;
        cur->m_profile.timeAccum = v3;
        int v5 = v3;
        int v6 = 1;
        int v15 = 3000;
        int v4 = 3000;
        for (;;)
        {
            v5 -= v4;
            v4 = (int)((float)v15 * 1.92f);
            v15 = v4;
            if (v5 <= 0)
                break;
            ++v6;
        }
        int v7 = cur->m_profile.monthCount;
        int v8 = v6 - v7;
        if (v6 > v7)
        {
            cur->m_profile.monthCount = v6;
            int v9 = 0;
            int v10 = v6 + 1;
            cur->m_flag = 1;
            int v16 = 3000;
            int v14;
            if (v10 > 0)
            {
                do
                {
                    if (v9)
                    {
                        if (v9 == 1)
                        {
                            v14 = 3000;
                        }
                        else
                        {
                            v16 = (int)((float)v16 * 1.92f);
                            v14 += v16;
                        }
                    }
                    else
                    {
                        v14 = 0;
                    }
                    ++v9;
                }
                while (v9 < v10);
            }
            int v11 = cur->m_block.flags;
            cur->m_time = v14;
            if (v11 & 4)
            {
                cur->m_profile.reputation = 5 * v8 + cur->m_profile.reputation;
            }
            else if (v11 & 8)
            {
                cur->m_profile.reputation += 4 * v8;
            }
            else
            {
                cur->m_profile.reputation = 3 * v8 + cur->m_profile.reputation;
            }
        }
        int half = (cur->m_profile.monthCount - 1) / 2;
        int result = 6 - half - cur->m_ship.field_2EC;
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

int CORE_PLAYER::SetChildSlot(CORE_PLAYER * other)
{
    if (!other)
        return 3;
    int v3 = other->m_slot;
    if (v3 < 0 || v3 >= 6)
        return -1;
    CORE_PLAYER * v4 = m_slots[v3];
    if (v4)
    {
        int v5 = 0;
        CORE_PLAYER ** v6 = m_slots;
        while (v5 < 6 && *v6 != v4)
        {
            ++v6;
            ++v5;
        }
        if (v5 < 6)
            m_slots[v5] = 0;
    }
    m_slots[v3] = other;
    other->m_profile.location.type = 0;
    return 0;
}

int CORE_PLAYER::RemoveChildSlot(CORE_PLAYER * other)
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

int CORE_PLAYER::FindChildSlot(CORE_PLAYER * other)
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
    m_unk_00 = 0;
    m_recordCount = 0;
    m_unk_08 = 0;
    memset(&m_recUnk0, 0, 0x10C);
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

int CORE_SCRIPT::SetBasePath(const char * path)
{
    if (!path)
        return 0;
    strcpy(m_basePath, path);
    return 1;
}

int CORE_SCRIPT::Open(const char * fileName)
{
    strcpy(m_fileName, fileName);
    wsprintfA(m_fullPath, aSS_0, m_basePath, m_fileName);
    HANDLE h = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    DWORD read;
    if (!ReadFile(h, &m_unk_00, 0x0Cu, &read, 0))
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
    wsprintfA(m_fullPath, aSS_1, m_basePath, m_fileName);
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

    wsprintfA(m_fullPath, aSS_1, m_basePath, m_fileName);
    HANDLE f = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (f == (HANDLE)-1)
        return 0;
    SetFilePointer(f, 12, 0, 0);
    {
        dword rec[67];
        DWORD got;
        int current = 0;
        while (ReadFile(f, rec, 0x10Cu, &got, 0))
        {
            if (current == index)
            {
                memcpy(&m_recUnk0, rec, 0x10C);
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
            SetFilePointer(f, rec[1], 0, 1);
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

int CORE_SCRIPT::LoadRecordByName(char * name)
{
    int saved = m_currentRecord;
    if (!m_isOpen)
        return 0;
    wsprintfA(m_fullPath, aSS_1, m_basePath, m_fileName);
    HANDLE h = CreateFileA(m_fullPath, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    dword header[3];
    DWORD read;
    if (ReadFile(h, header, 0x0Cu, &read, 0))
    {
        CloseHandle(h);
        m_unk_00 = header[0];
        m_recordCount = header[1];
        m_unk_08 = header[2];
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
