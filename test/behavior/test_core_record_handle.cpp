#include "test_framework.h"
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CORE/CORE.h"

char g_scriptRecordPathFormat[] = "%s\\%s";

GAME_DATE::GAME_DATE()
{
    memset(&m_time, 0, sizeof(m_time));
    memset(m_divisors, 0, sizeof(m_divisors));
    memset(m_resets, 0, sizeof(m_resets));
    m_rate = 1.0f;
    m_watchUnit = -1;
    m_rolloverFlag = 0;
    m_waitForSavedDate = 0;
}

typedef BOOL(__stdcall *GetProcessHandleCountFn)(HANDLE, PDWORD);

static BOOL writeRecordFile(const char *path, int recordCount, dword recordDataLength, const char *recordData)
{
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return 0;

    const int recordHeaderSize = offsetof(CORE_SCRIPT, m_currentRecord) - offsetof(CORE_SCRIPT, unk_rec0);
    int fileHeader[3] = {0, recordCount, 0};
    DWORD written = 0;
    BOOL ok = WriteFile(file, fileHeader, sizeof(fileHeader), &written, 0);

    unsigned char recordHeader[512];
    memset(recordHeader, 0, sizeof(recordHeader));
    const int lengthOffset = offsetof(CORE_SCRIPT, m_recLength) - offsetof(CORE_SCRIPT, unk_rec0);
    memcpy(recordHeader + lengthOffset, &recordDataLength, sizeof(recordDataLength));

    for (int i = 0; ok && i < recordCount; ++i)
    {
        ok = WriteFile(file, recordHeader, recordHeaderSize, &written, 0);
        if (ok && recordDataLength)
            ok = WriteFile(file, recordData, recordDataLength, &written, 0);
    }
    CloseHandle(file);
    return ok;
}

static DWORD currentHandleCount()
{
    GetProcessHandleCountFn getHandleCount =
        (GetProcessHandleCountFn)GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount");
    DWORD count = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &count);
    return count;
}

SD1_TEST(load_record_at_closes_handle_when_index_missing)
{
    const char *directory = "sd1_source\\BUILD\\behavior";
    const char *fileName = "core_record_missing_test.ql";
    const char *path = "sd1_source\\BUILD\\behavior\\core_record_missing_test.ql";
    DeleteFileA(path);
    SD1_CHECK(writeRecordFile(path, 1, 4, "ABCD"));

    CORE_SCRIPT script;
    SD1_CHECK_INT(script.SetBasePath(directory), 1);
    strcpy(script.m_fileName, fileName);
    script.m_isOpen = 1;

    DWORD before = currentHandleCount();
    for (int i = 0; i < 20; ++i)
        SD1_CHECK_INT(script.LoadRecordAt(3), 0);
    DWORD after = currentHandleCount();
    if (GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount"))
        SD1_CHECK(after - before < 5);

    script.FreeBuffer();
    SD1_CHECK(DeleteFileA(path) != 0);
}

SD1_TEST(load_record_at_returns_requested_record_and_closes_handle)
{
    const char *directory = "sd1_source\\BUILD\\behavior";
    const char *fileName = "core_record_found_test.ql";
    const char *path = "sd1_source\\BUILD\\behavior\\core_record_found_test.ql";
    DeleteFileA(path);
    SD1_CHECK(writeRecordFile(path, 2, 4, "WXYZ"));

    CORE_SCRIPT script;
    SD1_CHECK_INT(script.SetBasePath(directory), 1);
    strcpy(script.m_fileName, fileName);
    script.m_isOpen = 1;

    DWORD before = currentHandleCount();
    SD1_CHECK_INT(script.LoadRecordAt(1), 1);
    DWORD after = currentHandleCount();
    if (GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount"))
        SD1_CHECK(after - before < 5);
    SD1_CHECK_INT(script.m_currentRecord, 1);
    SD1_CHECK_INT(script.m_recLength, 4);
    SD1_CHECK(script.m_recData != 0);
    if (script.m_recData)
        SD1_CHECK(memcmp(script.m_recData, "WXYZ", 4) == 0);

    script.FreeBuffer();
    SD1_CHECK(DeleteFileA(path) != 0);
}
