#include "MENU_idf.h"

// ref 0x100017D0
MenuIdf::MenuIdf()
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

// ref 0x10001820 (slot 0 scalar deleting destructor)
// ref 0x100018A0 (destructor body)
MenuIdf::~MenuIdf()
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

// ref 0x10001910 (slot 1)
int MenuIdf::Open(const char * filename)
{
    HANDLE h = CreateFileA(filename, GENERIC_READ, FILE_SHARE_READ, 0,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    m_hFile = h;
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    if (!h)
        return 0;

    SetFilePointer(h, 0, 0, FILE_BEGIN);
    DWORD bytesRead;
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

// ref 0x100019E0
void MenuIdf::Close()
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

// ref 0x10001A40
int MenuIdf::LoadIndex()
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
        offset += 132 * (int)m_fieldCount + 4;
        SetFilePointer(m_hFile, offset, 0, FILE_BEGIN);
    }
    return 1;
}

// ref 0x10001B10
int MenuIdf::LoadRecord(int index)
{
    HANDLE hFile = m_hFile;
    if (!hFile)
        return 0;
    if (index >= m_recordCount)
        return 0;
    if (!m_offsets)
        return 0;

    if (m_cacheEnabled)
    {
        int count = m_cacheCount;
        if (count > 0)
        {
            for (int i = 0; i < count; ++i)
            {
                if (m_cacheIds[i] == (dword)index)
                {
                    m_fieldCount = m_cache[i].fieldCount;
                    memcpy(m_fields, m_cache[i].fields,
                           132 * m_fieldCount);
                    return 1;
                }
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
        int slot = m_cacheNext;
        m_cache[slot].fieldCount = m_fieldCount;
        memcpy(m_cache[slot].fields, m_fields, 132 * m_fieldCount);
        m_cacheIds[slot] = (dword)index;
        if (m_cacheCount < 32)
            ++m_cacheCount;
        if (++m_cacheNext >= 32)
            m_cacheNext = 0;
    }
    return 1;
}

// ref 0x10001CF0
const char * MenuIdf::GetField(int index, const char * field)
{
    if (index < m_recordCount && index >= 0)
    {
        LoadRecord(index);
        int i = 0;
        while ((dword)i < m_fieldCount)
        {
            if (_strcmpi(field, m_fields[i].name) == 0)
            {
                m_lastFieldIndex = i;
                return m_fields[i].value;
            }
            ++i;
        }
    }
    return 0;
}
