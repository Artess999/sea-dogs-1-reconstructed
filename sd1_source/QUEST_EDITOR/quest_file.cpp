#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "QUEST_EDITOR.h"

char g_questPathFormatCreate[] = "%s\\%s";
char g_questPathFormatOpen[] = "%s\\%s";
char g_questPathFormatHeaderRead[] = "%s\\%s";
char g_questPathFormatHeaderWrite[] = "%s\\%s";

static __inline void QuestReadRecordHeader(byte *&cursor, QUEST_RECORD *record)
{
    memcpy(record, cursor, sizeof(QUEST_RECORD));
    record->data = cursor + sizeof(QUEST_RECORD);
    cursor += sizeof(QUEST_RECORD);
}

static __inline void QuestSkipRecordData(byte *&cursor, const QUEST_RECORD *record)
{
    cursor += record->size;
}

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

int QUEST_FILE::Create(char *fileName)
{
    DWORD bytesRead;
    HANDLE hFile;

    _snprintf(m_path, sizeof(m_path), g_questPathFormatCreate, m_dir, fileName);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    memset(m_header, 0, sizeof(m_header));
    if (!WriteFile(hFile, m_header, sizeof(m_header), &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);

    Open(fileName);
    return 1;
}

int QUEST_FILE::Open(char *fileName)
{
    strncpy(m_file, fileName, sizeof(m_file) - 1);
    m_file[sizeof(m_file) - 1] = 0;
    _snprintf(m_path, sizeof(m_path), g_questPathFormatOpen, m_dir, m_file);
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

int QUEST_FILE::SaveRecord(QUEST_RECORD *record)
{
    dword fileHeader[3];
    DWORD bytesWritten;
    DWORD bytesRead;
    HANDLE hFile;

    if (!m_opened)
        return 0;
    if (!record)
        return 0;
    if (!record->data)
        return 0;
    if (!fileHeader)
        goto fail;

    _snprintf(m_path, sizeof(m_path), g_questPathFormatHeaderRead, m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        goto fail;

    if (!ReadFile(hFile, fileHeader, sizeof(fileHeader), &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);

    _snprintf(m_path, sizeof(m_path), "%s\\%s", m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                        FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    SetFilePointer(hFile, 0, NULL, FILE_END);
    WriteFile(hFile, record, sizeof(QUEST_RECORD), &bytesWritten, NULL);
    WriteFile(hFile, record->data, record->size, &bytesWritten, NULL);
    CloseHandle(hFile);

    ++fileHeader[1];
    if (!m_opened)
        goto fail;

    _snprintf(m_path, sizeof(m_path), g_questPathFormatHeaderWrite, m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        goto fail;

    {
        DWORD headerWritten;
        if (!WriteFile(hFile, fileHeader, sizeof(fileHeader), &headerWritten, NULL))
        {
            CloseHandle(hFile);
            return 0;
        }
    }
    CloseHandle(hFile);

    m_header[0] = fileHeader[0];
    m_header[1] = fileHeader[1];
    m_header[2] = fileHeader[2];
    return 1;
fail:
    return 0;
}

int QUEST_FILE::DeleteRecord(int recordIndex)
{
    dword fileHeader[3];
    DWORD bytesReadFile;
    DWORD fileSize;
    byte *dataBuffer;
    QUEST_RECORD recordData;
    HANDLE hFile;

    if (!m_opened)
        return 0;
    if (!fileHeader)
        goto fail;

    _snprintf(m_path, sizeof(m_path), g_questPathFormatHeaderRead, m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        goto fail;

    {
        DWORD bytesRead;
        if (!ReadFile(hFile, fileHeader, sizeof(fileHeader), &bytesRead, NULL))
        {
            CloseHandle(hFile);
            return 0;
        }
    }
    CloseHandle(hFile);
    if ((int)fileHeader[1] <= 0)
        return 0;

    _snprintf(m_path, sizeof(m_path), "%s\\%s", m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    fileSize = GetFileSize(hFile, NULL);
    if (fileSize == INVALID_FILE_SIZE)
    {
        CloseHandle(hFile);
        return 0;
    }
    dataBuffer = (byte *)malloc(fileSize);
    if (!dataBuffer)
    {
        CloseHandle(hFile);
        return 0;
    }
    if (!ReadFile(hFile, dataBuffer, fileSize, &bytesReadFile, NULL))
    {
        free(dataBuffer);
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    DeleteFileA(m_path);

    _snprintf(m_path, sizeof(m_path), g_questPathFormatCreate, m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        goto failFree;

    memset(m_header, 0, sizeof(m_header));
    {
        DWORD headerWritten;
        if (!WriteFile(hFile, m_header, sizeof(m_header), &headerWritten, NULL))
        {
            CloseHandle(hFile);
            goto failFree;
        }
    }
    CloseHandle(hFile);

    Open(m_file);

    {
        byte *scanCursor = dataBuffer + sizeof(fileHeader);
        for (int currentRecordIndex = 0; currentRecordIndex < (int)fileHeader[1]; ++currentRecordIndex)
        {
            memcpy(&recordData, scanCursor, sizeof(recordData));
            scanCursor += sizeof(recordData);
            recordData.data = scanCursor;
            if (currentRecordIndex != recordIndex)
                SaveRecord(&recordData);
            scanCursor += recordData.size;
        }
    }
    --fileHeader[1];
    free(dataBuffer);

    if (!m_opened)
        goto fail;

    _snprintf(m_path, sizeof(m_path), g_questPathFormatHeaderWrite, m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        goto fail;

    {
        DWORD headerWritten;
        if (!WriteFile(hFile, fileHeader, sizeof(fileHeader), &headerWritten, NULL))
        {
            CloseHandle(hFile);
            return 0;
        }
    }
    CloseHandle(hFile);

    m_header[0] = fileHeader[0];
    m_header[1] = fileHeader[1];
    m_header[2] = fileHeader[2];
    return 1;
failFree:
    free(dataBuffer);
fail:
    return 0;
}

int QUEST_FILE::ReplaceRecord(int recordIndex, QUEST_RECORD *newRecord)
{
    dword fileHeader[3];
    DWORD bytesRead;
    DWORD bytesReadFile;
    byte *dataBuffer;
    QUEST_RECORD recordData;
    HANDLE hFile;
    byte *scanCursor;

    if (!m_opened)
        return 0;
    if (!fileHeader)
        goto fail;

    _snprintf(m_path, sizeof(m_path), g_questPathFormatHeaderRead, m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        goto fail;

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

    bytesRead = GetFileSize(hFile, NULL);
    if (bytesRead == INVALID_FILE_SIZE)
    {
        CloseHandle(hFile);
        return 0;
    }
    dataBuffer = (byte *)malloc(bytesRead);
    if (!dataBuffer)
    {
        CloseHandle(hFile);
        return 0;
    }
    if (!ReadFile(hFile, dataBuffer, bytesRead, &bytesReadFile, NULL))
    {
        free(dataBuffer);
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);
    DeleteFileA(m_path);

    _snprintf(m_path, sizeof(m_path), g_questPathFormatCreate, m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        free(dataBuffer);
        return 0;
    }

    memset(m_header, 0, sizeof(m_header));
    if (!WriteFile(hFile, m_header, sizeof(m_header), &bytesRead, NULL))
    {
        CloseHandle(hFile);
        free(dataBuffer);
        return 0;
    }
    CloseHandle(hFile);

    Open(m_file);

    {
        scanCursor = dataBuffer + sizeof(fileHeader);
        bytesRead = 0;
        if ((int)fileHeader[1] > 0)
        {
            do
            {
                QuestReadRecordHeader(scanCursor, &recordData);
                if ((int)bytesRead == recordIndex)
                    SaveRecord(newRecord);
                else
                    SaveRecord(&recordData);
                ++bytesRead;
                QuestSkipRecordData(scanCursor, &recordData);
            } while ((int)bytesRead < (int)fileHeader[1]);
        }
    }
    free(dataBuffer);

    if (!m_opened)
        goto fail;

    _snprintf(m_path, sizeof(m_path), g_questPathFormatHeaderWrite, m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        goto fail;

    if (!WriteFile(hFile, fileHeader, sizeof(fileHeader), &bytesRead, NULL))
    {
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);

    m_header[0] = fileHeader[0];
    m_header[1] = fileHeader[1];
    m_header[2] = fileHeader[2];
    return 1;
fail:
    return 0;
}

int QUEST_FILE::LoadRecord(int recordIndex)
{
    dword fileHeader[3];
    QUEST_RECORD recordData;
    DWORD bytesRead;
    DWORD bytesReadHeader;
    HANDLE hFile;

    if (!m_opened)
        return 0;
    if (!fileHeader)
        return 0;

    _snprintf(m_path, sizeof(m_path), g_questPathFormatHeaderRead, m_dir, m_file);
    m_path[sizeof(m_path) - 1] = 0;
    hFile = CreateFileA(m_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    if (!ReadFile(hFile, fileHeader, sizeof(fileHeader), &bytesReadHeader, NULL))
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

    SetFilePointer(hFile, sizeof(fileHeader), NULL, FILE_BEGIN);
    for (int currentRecordIndex = 0; currentRecordIndex < (int)fileHeader[1]; ++currentRecordIndex)
    {
        if (!ReadFile(hFile, &recordData, sizeof(recordData), &bytesRead, NULL))
        {
            CloseHandle(hFile);
            return 0;
        }
        if (currentRecordIndex == recordIndex)
        {
            m_record = recordData;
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
            m_index = recordIndex;
            CloseHandle(hFile);
            return 1;
        }
        SetFilePointer(hFile, recordData.size, NULL, FILE_CURRENT);
    }
    CloseHandle(hFile);
    return 0;
}

int QUEST_FILE::GetIndex()
{
    return m_index;
}

BOOL QUEST_FILE::Load(int recordIndex)
{
    return LoadRecord(recordIndex) != 0;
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
    _snprintf(m_path, sizeof(m_path), g_questPathFormatHeaderRead, m_dir, m_file);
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
    _snprintf(m_path, sizeof(m_path), g_questPathFormatHeaderRead, m_dir, m_file);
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
