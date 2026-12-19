#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "CANNON.h"

// Key table lookup (96 entries of 0x14 bytes at +0x104).
dword CANNON_KEYTABLE::Find(dword a, dword b)
{
    for (int i = 0; i < 96; ++i)
    {
        if (m_entries[i].unk_00 == a &&
            (m_entries[i].key == b || m_entries[i].desc == b))
            return (dword)i;
    }
    return (dword)-1;
}

CANNON_IDF::CANNON_IDF()
{
    m_recordCount = 0;
    m_hFile = 0;
    m_header2 = 0;
    m_offsets = 0;
    m_keys = 0;
    m_currentRecord = (dword)-1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    m_cacheEnabled = 1;
}

CANNON_IDF::~CANNON_IDF()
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

int CANNON_IDF::Open(const char * filename)
{
    HANDLE h = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, 0,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    m_hFile = h;
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    if (!h)
        return 0;
    SetFilePointer(h, 0, 0, FILE_BEGIN);
    DWORD bytesRead = 0;
    if (!ReadFile(m_hFile, &m_header0, 12, &bytesRead, 0))
        return 0;
    if (!LoadIndex())
        return 0;
    strcpy(m_filename, filename);
    m_currentRecord = (dword)-1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
}

void CANNON_IDF::Close()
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

int CANNON_IDF::LoadIndex()
{
    if (m_offsets)
        free(m_offsets);
    if (m_keys)
        free(m_keys);
    m_offsets = (dword *)malloc(4 * m_recordCount);
    if (!m_offsets)
        return 0;
    m_keys = (dword *)malloc(4 * m_recordCount);
    if (!m_keys)
        return 0;
    SetFilePointer(m_hFile, 12, 0, FILE_BEGIN);
    LONG offset = 12;
    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = (dword)offset;
        LoadRecord(i);
        m_keys[i] = m_fields[0].unk_00;
        offset += 132 * m_fieldCount + 4;
        SetFilePointer(m_hFile, offset, 0, FILE_BEGIN);
    }
    return 1;
}

int CANNON_IDF::LoadRecord(int index)
{
    if (!m_hFile)
        return 0;
    if (index >= m_recordCount)
        return 0;
    if (!m_offsets)
        return 0;
    if (m_cacheEnabled && m_cacheCount > 0)
    {
        for (int i = 0; i < m_cacheCount; ++i)
        {
            if (m_cacheIds[i] == (dword)index)
            {
                m_fieldCount = m_cache[i].fieldCount;
                memcpy(m_fields, m_cache[i].fields, 132 * m_fieldCount);
                return 1;
            }
        }
    }
    SetFilePointer(m_hFile, m_offsets[index], 0, FILE_BEGIN);
    DWORD bytesRead = 0;
    if (!ReadFile(m_hFile, &m_fieldCount, 4, &bytesRead, 0))
        return 0;
    if (m_fieldCount > 32)
        m_fieldCount = 32;
    if (!ReadFile(m_hFile, m_fields, 132 * m_fieldCount, &bytesRead, 0))
        return 0;
    m_currentRecord = (dword)index;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, 132 * m_fieldCount);
        m_cacheIds[m_cacheNext] = (dword)index;
        if (m_cacheCount < 32)
            ++m_cacheCount;
        if (++m_cacheNext >= 32)
            m_cacheNext = 0;
    }
    return 1;
}

int CANNON_IDF::FindRecord(const char * field, const char * value)
{
    m_222B8 = 0;
    if (!m_recordCount)
        return -1;
    for (int i = 0; i < m_recordCount; ++i)
    {
        LoadRecord(i);
        if (!m_fieldCount)
            continue;
        for (dword f = 0; f < m_fieldCount; ++f)
        {
            if (!_strcmpi(field, m_fields[f].name) &&
                !_strcmpi(value, m_fields[f].value))
            {
                m_222B8 = (dword)i;
                return i;
            }
        }
    }
    return -1;
}

const char * CANNON_IDF::GetField(int index, const char * field)
{
    if (index >= m_recordCount)
        return 0;
    if (index < 0)
        return 0;
    LoadRecord(index);
    if (!m_fieldCount)
        return 0;
    for (dword i = 0; i < m_fieldCount; ++i)
    {
        if (!_strcmpi(field, m_fields[i].name))
        {
            m_lastFieldIndex = (int)i;
            return m_fields[i].value;
        }
    }
    return 0;
}

CANNON_LIGHT::CANNON_LIGHT()
{
    m_handle = -1;
    m_service = 0;
    m_node = 0;
    m_timer = 0;
}

CANNON_LIGHT::~CANNON_LIGHT()
{
    if (m_handle != -1)
        m_service->v39((dword)m_handle);
}

void CANNON_LIGHT::Launch(float x, float y, float z,
                          float vx, float vy, float vz)
{
    if (m_handle == -1)
    {
        m_handle = m_service->v38();
        if (m_handle < 0)
            return;
        CANNON_NODE *node =
            (CANNON_NODE *)m_service->v40((dword)m_handle);
        node->kind = 2;
        m_velocity.x = vx * 0.001f;
        CANNON_VEC3 color;
        color.x = 1.0f;
        color.y = 0.7f;
        color.z = 0.5f;
        m_node = node;
        node->color = color;
        m_velocity.y = vy * 0.001f;
        node->m_30 = 0.1f;
        node->m_34 = 2.0f;
        CANNON_VEC3 pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        node->pos = pos;
        m_velocity.z = vz * 0.001f;
    }
    m_timer = 500;
}

CANNON_NODE * CANNON_LIGHT::Update(dword delta)
{
    int timer = m_timer - (int)delta;
    m_timer = timer;
    if (timer < 0 && m_handle >= 0)
    {
        m_timer = 0;
        m_service->v39((dword)m_handle);
        m_handle = -1;
        m_node = 0;
        return 0;
    }
    CANNON_NODE *node = m_node;
    if (node)
    {
        CANNON_VEC3 vel = m_velocity;
        float step = (float)delta;
        vel.x = vel.x * step;
        vel.y = vel.y * step;
        vel.z = vel.z * step;
        node->pos.x = node->pos.x + vel.x;
        node->pos.y = node->pos.y + vel.y;
        node->pos.z = node->pos.z + vel.z;
        node->m_30 = (float)timer * 0.00020000000949949026f;
    }
    return node;
}

int CANNON_SHIP::AddItem(int index, int amount)
{
    if (index < 0 || index >= 128)
        return 0;
    m_itemCounts[index] += amount;
    if (m_1D4[index] < 0)
        m_1D4[index] = 0;
    return amount;
}

int CANNON_SHIP::FindItemIndex(const char * name)
{
    if (m_itemNames)
    {
        int index = 0;
        int offset = 0;
        while (offset < 4096)
        {
            if (!(m_itemNames + offset))
                return -1;
            if (!_strcmpi(name, m_itemNames + offset))
                return index;
            offset += 32;
            ++index;
        }
    }
    return -1;
}

dword CANNON_SHIP::GetItemCount(const char * name)
{
    if (m_itemNames)
    {
        int index = 0;
        int offset = 0;
        while (offset < 4096)
        {
            if (!(m_itemNames + offset))
                return 0;
            if (!_strcmpi(name, m_itemNames + offset))
            {
                if (index < 0 || index >= 128)
                    return 0;
                return (dword)m_itemCounts[index];
            }
            offset += 32;
            ++index;
        }
    }
    return 0;
}

int CANNON_SHIP::ConsumeItem(const char * name, int count)
{
    if (m_itemNames)
    {
        int index = 0;
        int offset = 0;
        while (offset < 4096)
        {
            if (!(m_itemNames + offset))
                return 0;
            if (!_strcmpi(name, m_itemNames + offset))
            {
                if (index < 0 || index >= 128)
                    return 0;
                int current = m_itemCounts[index];
                if (current >= count)
                {
                    m_itemCounts[index] = current - count;
                    return count;
                }
                m_itemCounts[index] = 0;
                return current;
            }
            offset += 32;
            ++index;
        }
    }
    return 0;
}

int CANNON_SHIP::GetSkill(int index)
{
    if (index == 9)
        return m_penalty;
    if (index < 0 || index >= 9)
        return 1;
    int value = m_skills[index];
    for (int i = 0; i < 6; ++i)
    {
        CANNON_OFFICER_OBJ *officer = m_officers[i];
        if (officer)
            value += officer->m_stats[index];
    }
    value -= m_penalty;
    if (value < 0)
        value = 0;
    return value;
}

CANNON_BASE::CANNON_BASE()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(m_104, 0, sizeof(m_104));
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_handle = -1;
}

dword CANNON_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword CANNON_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword CANNON_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

dword CANNON_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword CANNON_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword CANNON_BASE::Set6(float v0, float v1, float v2, float v3, float v4,
                        float v5)
{
    m_value[0] = v0;
    m_value[1] = v1;
    m_value[2] = v2;
    m_value[3] = v3;
    m_value[4] = v4;
    m_value[5] = v5;
    return 1;
}
