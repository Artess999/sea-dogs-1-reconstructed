#include <windows.h>
#include "engine_views.h"
#include "cvector.h"
#include <stdlib.h>
#include <string.h>
#include "CANNON.h"

dword KEY_TABLE::Find(dword type, dword code)
{
    for (int i = 0; i < (int)(KEY_TABLE_ENTRY_CAPACITY); ++i)
    {
        if (m_entries[i].m_type == type && (m_entries[i].m_primaryKey == code || m_entries[i].m_secondaryKey == code))
            return (dword)i;
    }
    return -1;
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

IDF::~IDF()
{
    Close();
}

int IDF::Open(const char *filename)
{
    Close();
    HANDLE fileHandle =
        CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (fileHandle == INVALID_HANDLE_VALUE || fileHandle == 0)
    {
        m_hFile = 0;
        return 0;
    }
    m_hFile = fileHandle;
    SetFilePointer(fileHandle, 0, 0, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_header0, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), &bytesRead, 0))
    {
        Close();
        return 0;
    }
    if (!LoadIndex())
    {
        Close();
        return 0;
    }
    strncpy(m_filename, filename, sizeof(m_filename) - 1);
    m_filename[sizeof(m_filename) - 1] = 0;
    m_currentRecord = IDF_INVALID_RECORD;
    m_cacheCount = 0;
    m_cacheNext = 0;
    return 1;
}

void IDF::Close()
{
    if (m_hFile && m_hFile != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_hFile);
    }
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

int IDF::LoadIndex()
{
    if (m_offsets)
    {
        free(m_offsets);
        m_offsets = 0;
    }
    if (m_keys)
    {
        free(m_keys);
        m_keys = 0;
    }
    m_offsets = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_offsets)
        return 0;
    m_keys = (dword *)malloc(sizeof(dword) * m_recordCount);
    if (!m_keys)
    {
        free(m_offsets);
        m_offsets = 0;
        return 0;
    }
    SetFilePointer(m_hFile, sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2), 0, FILE_BEGIN);
    LONG fileOffset = sizeof(m_header0) + sizeof(m_recordCount) + sizeof(m_header2);
    for (int i = 0; i < m_recordCount; ++i)
    {
        m_offsets[i] = (dword)fileOffset;
        if (!LoadRecord(i))
        {
            free(m_offsets);
            m_offsets = 0;
            free(m_keys);
            m_keys = 0;
            return 0;
        }
        m_keys[i] = m_fields[0].id;
        fileOffset += sizeof(IDF_FIELD) * m_fieldCount + sizeof(dword);
        SetFilePointer(m_hFile, fileOffset, 0, FILE_BEGIN);
    }
    return 1;
}

int IDF::LoadRecord(int recordIndex)
{
    if (!m_hFile)
        return 0;
    if (recordIndex < 0 || recordIndex >= m_recordCount)
    {
        return 0;
    }
    if (!m_offsets)
        return 0;
    if (m_cacheEnabled)
    {
        for (int i = 0; i < m_cacheCount; ++i)
        {
            if (m_cacheIds[i] == recordIndex)
            {
                m_fieldCount = m_cache[i].fieldCount;
                memcpy(m_fields, m_cache[i].fields, sizeof(IDF_FIELD) * m_fieldCount);
                m_currentRecord = recordIndex;
                return 1;
            }
        }
    }
    SetFilePointer(m_hFile, m_offsets[recordIndex], 0, FILE_BEGIN);
    DWORD bytesRead;
    if (!ReadFile(m_hFile, &m_fieldCount, sizeof(m_fieldCount), &bytesRead, 0))
        return 0;
    if (m_fieldCount > (int)(IDF_FIELD_COUNT))
        m_fieldCount = (int)(IDF_FIELD_COUNT);
    if (!ReadFile(m_hFile, m_fields, sizeof(IDF_FIELD) * m_fieldCount, &bytesRead, 0))
        return 0;
    m_currentRecord = recordIndex;
    if (m_cacheEnabled)
    {
        m_cache[m_cacheNext].fieldCount = m_fieldCount;
        memcpy(m_cache[m_cacheNext].fields, m_fields, sizeof(IDF_FIELD) * m_fieldCount);
        m_cacheIds[m_cacheNext] = recordIndex;
        if (m_cacheCount < (int)(IDF_CACHE_ENTRY_COUNT))
            ++m_cacheCount;
        if (++m_cacheNext >= (int)(IDF_CACHE_ENTRY_COUNT))
            m_cacheNext = 0;
    }
    return 1;
}

int IDF::FindRecord(const char *field, const char *fieldValue)
{
    m_lastFindRecord = 0;
    for (dword i = 0; i < (dword)m_recordCount; ++i)
    {
        LoadRecord((int)i);
        for (dword fieldIndex = 0; fieldIndex < m_fieldCount; ++fieldIndex)
        {
            if (!_strcmpi(field, m_fields[fieldIndex].name) && !_strcmpi(m_fields[fieldIndex].value, fieldValue))
            {
                m_lastFindRecord = i;
                return (int)i;
            }
        }
    }
    return IDF_INVALID_RECORD;
}

const char *IDF::FindField(int recordIndex, const char *field)
{
    if (recordIndex >= m_recordCount)
        return 0;
    if (recordIndex < 0)
        return 0;
    LoadRecord(recordIndex);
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
        m_node = (RENDER_NODE *)m_service->GetLight((dword)m_handle);
        m_node->kind = 2;
        m_velocity.x = vx * 0.001f;
        CVECTOR color;
        color.x = 1.0f;
        color.y = 0.7f;
        color.z = 0.5f;
        m_node->color = color;
        m_velocity.y = vy * 0.001f;
        m_node->m_scale = 0.1f;
        m_node->m_exponent = 2.0f;
        CVECTOR pos;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        m_node->pos = pos;
        m_velocity.z = vz * 0.001f;
    }
    m_timer = 500;
}

void CANNON_LIGHT::Update(dword delta)
{
    m_timer -= delta;
    if (m_timer < 0 && m_handle >= 0)
    {
        m_timer = 0;
        m_service->RemoveLight((dword)m_handle);
        m_handle = -1;
        m_node = 0;
        return;
    }
    RENDER_NODE *node = m_node;
    if (node)
    {
        CVECTOR velocity = m_velocity;
        float step = (float)delta;
        velocity.x = velocity.x * step;
        velocity.y = velocity.y * step;
        velocity.z = velocity.z * step;
        node->pos.x = node->pos.x + velocity.x;
        node->pos.y = node->pos.y + velocity.y;
        node->pos.z = node->pos.z + velocity.z;
        node->m_scale = (float)m_timer * 0.00020000000949949026f;
    }
}

int PLAYER::AddItem(int index, int amount)
{
    if (index < 0 || index >= PLAYER_GOODS_CAPACITY)
        return 0;
    m_ship.m_goods[index] += amount;
    if (m_profile.m_items[index] < 0)
        m_profile.m_items[index] = 0;
    return amount;
}

int PLAYER::FindItemIndex(const char *name)
{
    if (m_goodsNames)
    {
        int index = 0;
        while (index < PLAYER_GOODS_CAPACITY)
        {
            if (!(m_goodsNames[index]))
                return -1;
            if (!_strcmpi(name, m_goodsNames[index]))
                return index;
            ++index;
        }
    }
    return -1;
}

int PLAYER::GetItemCount(const char *name)
{
    if (m_goodsNames)
    {
        int index = 0;
        while (index < PLAYER_GOODS_CAPACITY)
        {
            if (!(m_goodsNames[index]))
                return 0;
            if (!_strcmpi(name, m_goodsNames[index]))
            {
                if (index < 0 || index >= PLAYER_GOODS_CAPACITY)
                    return 0;
                return (dword)m_ship.m_goods[index];
            }
            ++index;
        }
    }
    return 0;
}

int PLAYER::ConsumeItem(const char *name, int itemCount)
{
    if (m_goodsNames)
    {
        int index = 0;
        while (index < PLAYER_GOODS_CAPACITY)
        {
            if (!(m_goodsNames[index]))
                return 0;
            if (!_strcmpi(name, m_goodsNames[index]))
            {
                if (index < 0 || index >= PLAYER_GOODS_CAPACITY)
                    return 0;
                int current = m_ship.m_goods[index];
                if (current >= itemCount)
                {
                    m_ship.m_goods[index] = current - itemCount;
                    return itemCount;
                }
                m_ship.m_goods[index] = 0;
                return current;
            }
            ++index;
        }
    }
    return 0;
}

int PLAYER::GetSkill(int skillIndex)
{
    if (skillIndex == 9)
        return m_block.m_level;
    if (skillIndex < 0 || skillIndex >= PLAYER_STATS_COUNT)
        return 1;
    int skillValue = m_block.m_stats[skillIndex];
    for (int i = 0; i < PLAYER_SLOT_CAPACITY; ++i)
    {
        PLAYER *officer = m_slotBlock.m_slots[i];
        if (officer)
            skillValue += officer->m_block.m_stats[skillIndex];
    }
    skillValue -= m_block.m_level;
    if (skillValue < 0)
        skillValue = 0;
    return skillValue;
}

GAME_ENTITY::GAME_ENTITY()
{
    memset(&m_matrix, 0, sizeof(m_matrix));
    memset(m_angles.v, 0, sizeof(m_angles.v));
    memset(m_value, 0, sizeof(m_value));
    m_active = 1;
    m_handle = -1;
}

BOOL GAME_ENTITY::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

long GAME_ENTITY::Execute(dword delta)
{
    return 0;
}

long GAME_ENTITY::Realize(dword, long)
{
    return 1;
}

long GAME_ENTITY::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword GAME_ENTITY::SetValue(dword componentIndex, float componentValue)
{
    if (componentIndex >= GAME_ENTITY_VALUE_COUNT)
    {
        return 0;
    }
    m_value[componentIndex] = componentValue;
    return 1;
}

dword GAME_ENTITY::SetAllValues(float posX, float posY, float posZ, float dirX, float dirY, float dirZ)
{
    m_value[0] = posX;
    m_value[1] = posY;
    m_value[2] = posZ;
    m_value[3] = dirX;
    m_value[4] = dirY;
    m_value[5] = dirZ;
    return 1;
}
