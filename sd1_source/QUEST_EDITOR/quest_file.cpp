#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "QUEST_EDITOR.h"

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

int QUEST_FILE::SetDirectory(char * dir)
{
    if (!dir)
        return 0;
    strcpy(m_dir, dir);
    return 1;
}

int QUEST_FILE::Create(char * filename)
{
    DWORD bytesRead;
    HANDLE hFile;

    wsprintfA(m_path, aSS_1, m_dir, filename);
    hFile = CreateFileA(m_path, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                        CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    m_header[0] = 0;
    m_header[1] = 0;
    m_header[2] = 0;
    if (!WriteFile(hFile, m_header, 12, &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);

    Open(filename);
    return 1;
}

int QUEST_FILE::Open(char * filename)
{
    strcpy(m_file, filename);
    wsprintfA(m_path, aSS_2, m_dir, m_file);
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

int QUEST_FILE::SaveRecord(QUEST_RECORD * record)
{
    dword header[3];
    DWORD bytesWritten;
    DWORD bytesRead;
    HANDLE hFile;

    if (!m_opened)
        return 0;
    if (!record)
        return 0;
    if (!record->data)
        return 0;
    if (!header)
        return 0;

    wsprintfA(m_path, aSS_3, m_dir, m_file);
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

    wsprintfA(m_path, aSS_4, m_dir, m_file);
    hFile = CreateFileA(m_path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ,
                        NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    SetFilePointer(hFile, 0, NULL, FILE_END);
    WriteFile(hFile, record, 0x10C, &bytesWritten, NULL);
    WriteFile(hFile, record->data, record->size, &bytesWritten, NULL);
    CloseHandle(hFile);

    ++header[1];
    if (!m_opened)
        return 0;

    wsprintfA(m_path, aSS_5, m_dir, m_file);
    hFile = CreateFileA(m_path, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    if (!WriteFile(hFile, header, 12, &bytesWritten, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);

    m_header[0] = header[0];
    m_header[1] = header[1];
    m_header[2] = header[2];
    return 1;
}

int QUEST_FILE::DeleteRecord(int index)
{
    dword header[3];
    DWORD bytesRead;
    DWORD bytesFile;
    DWORD fileSize;
    void * data;
    QUEST_RECORD record;
    HANDLE hFile;
    byte * cursor;

    if (!m_opened)
        return 0;
    if (!header)
        return 0;

    wsprintfA(m_path, aSS_3, m_dir, m_file);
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

    wsprintfA(m_path, aSS_6, m_dir, m_file);
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL,
                        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    fileSize = GetFileSize(hFile, NULL);
    if (fileSize == INVALID_FILE_SIZE)
    {
        CloseHandle(hFile);
        return 0;
    }
    data = malloc(fileSize);
    if (!data)
    {
        CloseHandle(hFile);
        return 0;
    }
    if (!ReadFile(hFile, data, fileSize, &bytesFile, NULL))
    {
        free(data);
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    DeleteFileA(m_path);

    wsprintfA(m_path, aSS_1, m_dir, m_file);
    hFile = CreateFileA(m_path, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                        CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        free(data);
        return 0;
    }

    m_header[0] = 0;
    m_header[1] = 0;
    m_header[2] = 0;
    if (!WriteFile(hFile, m_header, 12, &bytesRead, NULL))
    {
        CloseHandle(hFile);
        free(data);
        return 0;
    }
    CloseHandle(hFile);

    Open(m_file);

    cursor = (byte *)data + 12;
    for (int i = 0; i < (int)header[1]; ++i)
    {
        memcpy(&record, cursor, sizeof(record));
        byte * next = cursor + sizeof(record);
        record.data = next;
        if (i != index)
            SaveRecord(&record);
        cursor = next + record.size;
    }
    --header[1];
    free(data);

    if (!m_opened)
        return 0;

    wsprintfA(m_path, aSS_5, m_dir, m_file);
    hFile = CreateFileA(m_path, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    if (!WriteFile(hFile, header, 12, &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);

    m_header[0] = header[0];
    m_header[1] = header[1];
    m_header[2] = header[2];
    return 1;
}

int QUEST_FILE::ReplaceRecord(int index, QUEST_RECORD * newRecord)
{
    dword header[3];
    DWORD bytesRead;
    DWORD bytesFile;
    DWORD fileSize;
    void * data;
    QUEST_RECORD record;
    HANDLE hFile;
    byte * cursor;

    if (!m_opened)
        return 0;
    if (!header)
        return 0;

    wsprintfA(m_path, aSS_3, m_dir, m_file);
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

    wsprintfA(m_path, aSS_7, m_dir, m_file);
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL,
                        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    fileSize = GetFileSize(hFile, NULL);
    if (fileSize == INVALID_FILE_SIZE)
    {
        CloseHandle(hFile);
        return 0;
    }
    data = malloc(fileSize);
    if (!data)
    {
        CloseHandle(hFile);
        return 0;
    }
    if (!ReadFile(hFile, data, fileSize, &bytesFile, NULL))
    {
        free(data);
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    DeleteFileA(m_path);

    wsprintfA(m_path, aSS_1, m_dir, m_file);
    hFile = CreateFileA(m_path, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                        CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        free(data);
        return 0;
    }

    m_header[0] = 0;
    m_header[1] = 0;
    m_header[2] = 0;
    if (!WriteFile(hFile, m_header, 12, &bytesRead, NULL))
    {
        CloseHandle(hFile);
        free(data);
        return 0;
    }
    CloseHandle(hFile);

    Open(m_file);

    cursor = (byte *)data + 12;
    int i = 0;
    if ((int)header[1] > 0)
    {
        do
        {
            memcpy(&record, cursor, sizeof(record));
            byte * next = cursor + sizeof(record);
            record.data = next;
            if (i == index)
                SaveRecord(newRecord);
            else
                SaveRecord(&record);
            ++i;
            if (i >= (int)header[1])
                break;
            cursor = next + record.size;
        }
        while (1);
    }
    free(data);

    if (!m_opened)
        return 0;

    wsprintfA(m_path, aSS_5, m_dir, m_file);
    hFile = CreateFileA(m_path, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    if (!WriteFile(hFile, header, 12, &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);

    m_header[0] = header[0];
    m_header[1] = header[1];
    m_header[2] = header[2];
    return 1;
}

int QUEST_FILE::LoadRecord(int index)
{
    dword header[3];
    QUEST_RECORD record;
    DWORD bytesRead;
    DWORD bytesReadHeader;
    HANDLE hFile;

    if (!m_opened)
        return 0;
    if (!header)
        return 0;

    wsprintfA(m_path, aSS_3, m_dir, m_file);
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL,
                        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!ReadFile(hFile, header, 12, &bytesReadHeader, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    if ((int)header[1] <= 0)
        return 0;

    wsprintfA(m_path, aSS_8, m_dir, m_file);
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
            if ((int)m_record.size > (int)m_dataSize)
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

int QUEST_FILE::GetIndex()
{
    return m_index;
}

BOOL QUEST_FILE::Load(int index)
{
    return LoadRecord(index) != 0;
}

int QUEST_FILE::ReadHeader()
{
    dword Buffer[3];
    DWORD bytesRead;

    if (!m_opened)
        return 0;
    if (!Buffer)
        return 0;
    wsprintfA(m_path, aSS_3, m_dir, m_file);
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

const char * QUEST_FILE::GetRecordName(int index)
{
    dword Buffer[3];
    DWORD bytesRead;

    if (!m_opened)
        return 0;
    if (!Buffer)
        return 0;
    wsprintfA(m_path, aSS_3, m_dir, m_file);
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
