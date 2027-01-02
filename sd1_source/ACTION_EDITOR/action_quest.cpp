#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "ACTION_EDITOR.h"

char g_questPathFormatHeader[] = "%s\\%s";

QUEST_FILE::QUEST_FILE()
{
    memset(m_header, 0, sizeof(m_header));
    memset(&m_record, 0, sizeof(m_record));
    memset(m_dir, 0, sizeof(m_dir));
    memset(m_file, 0, sizeof(m_file));
    m_data = 0;
    m_dataSize = 0;
    m_opened = 0;
    m_index = -1;
}

QUEST_FILE::~QUEST_FILE()
{
    if (m_data)
        free(m_data);
    m_data = 0;
}

int QUEST_FILE::SetDirectory(char *directory)
{
    if (!directory)
        return 0;
    strncpy(m_dir, directory, sizeof(m_dir) - 1);
    m_dir[sizeof(m_dir) - 1] = 0;
    return 1;
}

int QUEST_FILE::Open(char *fileName)
{
    if (!fileName)
    {
        return 0;
    }
    strncpy(m_file, fileName, sizeof(m_file) - 1);
    m_file[sizeof(m_file) - 1] = 0;
    _snprintf(m_path, sizeof(m_path), "%s\\%s", m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    HANDLE hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    DWORD bytesRead;
    if (!ReadFile(hFile, m_header, sizeof(m_header), &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    m_opened = 1;
    return 1;
}

int QUEST_FILE::LoadRecord(int recordIndex)
{
    dword fileHeader[3];
    QUEST_RECORD recordHeader;
    DWORD bytesRead;
    DWORD recordRead;
    HANDLE hFile;

    if (!m_opened)
        return 0;
    if (!fileHeader)
        return 0;

    _snprintf(m_path, sizeof(m_path), g_questPathFormatHeader, m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!ReadFile(hFile, fileHeader, sizeof(fileHeader), &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    if ((int)fileHeader[1] <= 0)
        return 0;

    _snprintf(m_path, sizeof(m_path), "%s\\%s", m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    SetFilePointer(hFile, 12, NULL, FILE_BEGIN);
    for (int entryIndex = 0; entryIndex < (int)fileHeader[1]; ++entryIndex)
    {
        if (!ReadFile(hFile, &recordHeader, sizeof(recordHeader), &recordRead, NULL))
        {
            CloseHandle(hFile);
            return 0;
        }
        if (entryIndex == recordIndex)
        {
            m_record = recordHeader;
            if (m_record.size > m_dataSize)
            {
                if (m_data)
                    free(m_data);
                m_data = 0;
                m_dataSize = m_record.size;
                m_data = malloc(m_dataSize);
                if (!m_data)
                {
                    CloseHandle(hFile);
                    return 0;
                }
            }
            if (!ReadFile(hFile, m_data, m_record.size, &recordRead, NULL))
            {
                CloseHandle(hFile);
                return 0;
            }
            m_record.data = m_data;
            m_index = recordIndex;
            CloseHandle(hFile);
            return 1;
        }
        SetFilePointer(hFile, recordHeader.size, NULL, FILE_CURRENT);
    }
    CloseHandle(hFile);
    return 0;
}

int QUEST_FILE::ReadHeader()
{
    dword headerBuffer[3];
    DWORD bytesRead;
    HANDLE hFile;

    if (!m_opened)
        return 0;
    if (!headerBuffer)
        goto fail;
    _snprintf(m_path, sizeof(m_path), g_questPathFormatHeader, m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        goto fail;
    if (!ReadFile(hFile, headerBuffer, sizeof(headerBuffer), &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    memcpy(m_header, headerBuffer, sizeof(m_header));
    return (int)m_header[1];
fail:
    return 0;
}

const char *QUEST_FILE::GetRecordName(int recordIndex)
{
    dword headerBuffer[3];
    DWORD bytesRead;
    HANDLE hFile;

    if (!m_opened)
        return 0;
    if (!headerBuffer)
        goto fail;
    _snprintf(m_path, sizeof(m_path), g_questPathFormatHeader, m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        goto fail;
    if (!ReadFile(hFile, headerBuffer, sizeof(headerBuffer), &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    if (!LoadRecord(recordIndex))
        goto fail;
    return m_record.name;
fail:
    return 0;
}
