#include <windows.h>
#include "engine_views.h"
#include "vec3.h"
#include <stdlib.h>
#include <string.h>
#include "CANNON.h"

// Key table lookup (96 entries of 0x14 bytes at +0x104).
dword KEY_TABLE::Find(dword type, dword code)
{
    for (int i = 0; i < 96; ++i)
    {
        if (m_entries[i].m_type == type && (m_entries[i].code1 == code || m_entries[i].code2 == code))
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

int CANNON_IDF::Open(const char *filename)
{
    HANDLE fileHandle =
        CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    m_hFile = fileHandle;
    if (fileHandle == INVALID_HANDLE_VALUE)
        return 0;
    if (!fileHandle)
        goto fail;
    SetFilePointer(fileHandle, 0, 0, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_header0, 12, &bytesRead, 0))
        goto fail;
    if (!LoadIndex())
        return 0;
    strcpy(m_filename, filename);
    m_currentRecord = (dword)-1;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;

fail:
    return 0;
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
    LONG fileOffset = 12;
    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = (dword)fileOffset;
        LoadRecord(i);
        m_keys[i] = m_fields[0].id;
        fileOffset += 132 * m_fieldCount + 4;
        SetFilePointer(m_hFile, fileOffset, 0, FILE_BEGIN);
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
    if (m_cacheEnabled)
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
    DWORD bytesRead;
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

int CANNON_IDF::FindRecord(const char *field, const char *value)
{
    m_queryRecord = 0;
    for (dword i = 0; i < (dword)m_recordCount; ++i)
    {
        LoadRecord((int)i);
        for (dword fieldIndex = 0; fieldIndex < m_fieldCount; ++fieldIndex)
        {
            if (!_strcmpi(field, m_fields[fieldIndex].name) && !_strcmpi(m_fields[fieldIndex].value, value))
            {
                m_queryRecord = i;
                return (int)i;
            }
        }
    }
    return -1;
}

const char *CANNON_IDF::GetField(int index, const char *field)
{
    if (index >= m_recordCount)
        return 0;
    if (index < 0)
        return 0;
    LoadRecord(index);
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
        m_service->RemoveLight((dword)m_handle);
}

void CANNON_LIGHT::Launch(float x, float y, float z, float vx, float vy, float vz)
{
    if (m_handle == -1)
    {
        m_handle = m_service->AddLight();
        if (m_handle < 0)
            return;
        RENDER_NODE *node = (RENDER_NODE *)m_service->GetLight((dword)m_handle);
        node->kind = 2;
        m_velocity.x = vx * 0.001f;
        VEC3 color;
        color.x = 1.0f;
        color.y = 0.7f;
        color.z = 0.5f;
        m_node = node;
        node->color = color;
        m_velocity.y = vy * 0.001f;
        node->m_scale = 0.1f;
        node->m_exponent = 2.0f;
        VEC3 position;
        position.x = x;
        position.y = y;
        position.z = z;
        node->pos = position;
        m_velocity.z = vz * 0.001f;
    }
    m_timer = 500;
}

RENDER_NODE *CANNON_LIGHT::Update(dword delta)
{
    m_timer -= (int)delta;
    int timer = m_timer;
    if (timer < 0 && m_handle >= 0)
    {
        m_timer = 0;
        m_service->RemoveLight((dword)m_handle);
        m_handle = -1;
        m_node = 0;
        return 0;
    }
    RENDER_NODE *node = m_node;
    if (node)
    {
        VEC3 velocity = m_velocity;
        float step = (float)delta;
        velocity.x = velocity.x * step;
        velocity.y = velocity.y * step;
        velocity.z = velocity.z * step;
        node->pos.x = node->pos.x + velocity.x;
        node->pos.y = node->pos.y + velocity.y;
        node->pos.z = node->pos.z + velocity.z;
        node->m_scale = (float)timer * 0.00020000000949949026f;
    }
    return node;
}

int CANNON_SHIP::AddItem(int index, int amount)
{
    if (index < 0 || index >= 128)
        return 0;
    m_itemCounts[index] += amount;
    if (m_specialItems[index] < 0)
        m_specialItems[index] = 0;
    return amount;
}

int CANNON_SHIP::FindItemIndex(const char *name)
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

dword CANNON_SHIP::GetItemCount(const char *name)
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

int CANNON_SHIP::ConsumeItem(const char *name, int count)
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
    memset(m_axes, 0, sizeof(m_axes));
    memset(m_value, 0, sizeof(m_value));
    unk_18 = 1;
    m_handle = -1;
}

dword CANNON_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword CANNON_BASE::Execute(dword delta)
{
    return 0;
}

long CANNON_BASE::Realize(dword, long)
{
    return 1;
}

dword CANNON_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword CANNON_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword CANNON_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}
