#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "ACTION_EDITOR.h"

ACTION_QUEST_FILE::ACTION_QUEST_FILE()
{
    m_data = 0;
    m_dataSize = 0;
    m_opened = 0;
    m_index = -1;
    m_header[0] = 0;
    m_header[1] = 0;
    m_header[2] = 0;
    memset(&m_record, 0, sizeof(m_record));
    memset(m_dir, 0, sizeof(m_dir));
    memset(m_file, 0, sizeof(m_file));
}

ACTION_QUEST_FILE::~ACTION_QUEST_FILE()
{
    if (m_data)
        free(m_data);
    m_data = 0;
}

int ACTION_QUEST_FILE::SetDirectory(char * dir)
{
    if (!dir)
        return 0;
    strcpy(m_dir, dir);
    return 1;
}

int ACTION_QUEST_FILE::Open(char * filename)
{
    strcpy(m_file, filename);
    wsprintfA(m_path, aSS_0, m_dir, m_file);
    HANDLE hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    DWORD bytesRead;
    if (!ReadFile(hFile, m_header, 12, &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    m_opened = 1;
    return 1;
}

int ACTION_QUEST_FILE::LoadRecord(int index)
{
    dword header[3];
    ACTION_QUEST_RECORD record;
    DWORD bytesRead;
    HANDLE hFile;

    if (!m_opened)
        return 0;
    if (!header)
        return 0;

    wsprintfA(m_path, aSS_1, m_dir, m_file);
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL,
                        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!ReadFile(hFile, header, 12, &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    if ((int)header[1] <= 0)
        return 0;

    wsprintfA(m_path, aSS_2, m_dir, m_file);
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL,
                        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    SetFilePointer(hFile, 12, NULL, FILE_BEGIN);
    for (int i = 0; i < (int)header[1]; ++i)
    {
        if (!ReadFile(hFile, &record, 0x10C, &bytesRead, NULL))
        {
            CloseHandle(hFile);
            return 0;
        }
        if (i == index)
        {
            m_record = record;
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
            if (!ReadFile(hFile, m_data, m_record.size, &bytesRead, NULL))
            {
                CloseHandle(hFile);
                return 0;
            }
            m_record.data = m_data;
            m_index = index;
            CloseHandle(hFile);
            return 1;
        }
        SetFilePointer(hFile, record.size, NULL, FILE_CURRENT);
    }
    return 0;
}

int ACTION_QUEST_FILE::ReadHeader()
{
    dword Buffer[3];
    DWORD bytesRead;

    if (!m_opened)
        return 0;
    if (!Buffer)
        return 0;
    wsprintfA(m_path, aSS_1, m_dir, m_file);
    HANDLE hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!ReadFile(hFile, Buffer, 12, &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    m_header[0] = Buffer[0];
    m_header[1] = Buffer[1];
    m_header[2] = Buffer[2];
    return (int)m_header[1];
}

const char * ACTION_QUEST_FILE::GetRecordName(int index)
{
    dword Buffer[3];
    DWORD bytesRead;

    if (!m_opened)
        return 0;
    if (!Buffer)
        return 0;
    wsprintfA(m_path, aSS_1, m_dir, m_file);
    HANDLE hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!ReadFile(hFile, Buffer, 12, &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    if (!LoadRecord(index))
        return 0;
    return m_record.name;
}
