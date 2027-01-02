#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "idf_reader.h"
#include "idf_test_writer.h"

SD1_TEST(group9_idf_failure_cache_and_reopen_cleanup)
{
    const char *path = "sd1_source\\BUILD\\behavior\\group9_idf.idf";
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 2;
    records[0].names[0] = "name";
    records[0].values[0] = "Alpha";
    records[0].names[1] = "nation";
    records[0].values[1] = "1";
    records[1].fieldCount = 2;
    records[1].names[0] = "name";
    records[1].values[0] = "Beta";
    records[1].names[1] = "nation";
    records[1].values[1] = "2";
    DeleteFileA(path);
    SD1_CHECK_INT(Sd1WriteIdfFile(path, records, 2), 1);

    IDF idf;
    SD1_CHECK_INT(idf.Open("sd1_source\\BUILD\\behavior\\group9_idf_missing.idf"), 0);
    SD1_CHECK(idf.m_hFile == 0);
    idf.Close();
    SD1_CHECK_INT(idf.Open(path), 1);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    SD1_CHECK_INT(idf.LoadRecord(2), 0);
    idf.m_cacheCount = 0;
    idf.m_cacheNext = 0;
    idf.m_cacheEnabled = 0;
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    idf.m_cacheCount = 2;
    idf.m_cacheNext = 0;
    idf.m_cacheEnabled = 1;
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    SD1_CHECK_STR(idf.FindField(0, "name"), "Alpha");
    SD1_CHECK_STR(idf.FindField(1, "name"), "Beta");
    idf.Close();

    typedef BOOL(__stdcall * GetProcessHandleCountFn)(HANDLE, PDWORD);
    GetProcessHandleCountFn getHandleCount =
        (GetProcessHandleCountFn)GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount");
    DWORD before = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &before);
    for (int i = 0; i < 20; ++i)
        SD1_CHECK_INT(idf.Open(path), 1);
    DWORD after = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &after);
    if (getHandleCount)
        SD1_CHECK((int)(after - before) < 5);
    idf.Close();
    SD1_CHECK(idf.m_hFile == 0);
    DeleteFileA(path);
}
