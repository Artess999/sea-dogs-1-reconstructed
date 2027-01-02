#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "fake_api.h"
#include "ISLAND/ISLAND.h"
#include "idf_test_writer.h"

static void islandMakeDirectories(const char *directory)
{
    char partial[MAX_PATH];
    int length = (int)strlen(directory);
    for (int i = 1; i <= length; ++i)
    {
        if (directory[i - 1] == '\\' || i == length)
        {
            memcpy(partial, directory, i);
            partial[i] = 0;
            CreateDirectoryA(partial, 0);
        }
    }
}

static int writeDefFile(const char *path, int modelCount, ISLAND_DEF_RECORD *records, int recordCount)
{
    FILE *stream = fopen(path, "wb");
    if (!stream)
        return 0;
    fwrite(&modelCount, sizeof(modelCount), 1, stream);
    if (records && recordCount > 0)
        fwrite(records, sizeof(ISLAND_DEF_RECORD), recordCount, stream);
    fclose(stream);
    return 1;
}

SD1_TEST(island_idf_open_failure_cache_and_negative_records)
{
    const char *validPath = "sd1_source\\BUILD\\behavior\\group4_island_idf.idf";
    const char *shortPath = "sd1_source\\BUILD\\behavior\\group4_island_short.idf";
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 2;
    records[0].names[0] = "name";
    records[0].values[0] = "first";
    records[0].names[1] = "value";
    records[0].values[1] = "one";
    records[1].fieldCount = 2;
    records[1].names[0] = "name";
    records[1].values[0] = "second";
    records[1].names[1] = "value";
    records[1].values[1] = "two";
    SD1_CHECK_INT(Sd1WriteIdfFile(validPath, records, 2), 1);
    FILE *shortFile = fopen(shortPath, "wb");
    SD1_CHECK(shortFile != 0);
    if (shortFile)
    {
        dword partial = 1;
        fwrite(&partial, sizeof(partial), 1, shortFile);
        fclose(shortFile);
    }

    IDF idf;
    SD1_CHECK_INT(idf.Open("sd1_source\\BUILD\\behavior\\group4_missing_island.idf"), 0);
    SD1_CHECK_INT(idf.m_hFile, 0);
    idf.Close();
    SD1_CHECK_INT(idf.Open(shortPath), 0);
    SD1_CHECK_INT(idf.m_hFile, 0);
    idf.Close();

    SD1_CHECK_INT(idf.Open(validPath), 1);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    SD1_CHECK(idf.FindField(-1, "name") == 0);
    SD1_CHECK(idf.FindField(2, "name") == 0);
    idf.Close();

    DeleteFileA(validPath);
    DeleteFileA(shortPath);
}

SD1_TEST(island_load_models_validates_parents_and_cycle)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group4_island_tmp";
    islandMakeDirectories("sd1_source\\BUILD\\behavior\\group4_island_tmp\\RESOURCE\\DESC");
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));

    ISLAND_DEF_RECORD records[2];
    memset(records, 0, sizeof(records));
    records[0].parent = 5;
    records[0].type = 999;
    SD1_CHECK_INT(writeDefFile("RESOURCE\\DESC\\badparent.def", 1, records, 1), 1);

    FakeVapi api;
    ISLAND island;
    island.m_api = &api;
    strcpy(island.m_modelsID, "badparent");
    SD1_CHECK_INT(island.LoadModels(), 1);
    SD1_CHECK_INT(island.m_modelCount, 1);
    SD1_CHECK_INT(island.m_models[0].parentIndex, 5);
    SD1_CHECK_INT(island.m_models[0].depth, 0);

    memset(records, 0, sizeof(records));
    records[0].parent = 1;
    records[0].type = 999;
    records[1].parent = 0;
    records[1].type = 999;
    SD1_CHECK_INT(writeDefFile("RESOURCE\\DESC\\cycle.def", 2, records, 2), 1);
    strcpy(island.m_modelsID, "cycle");
    SD1_CHECK_INT(island.LoadModels(), 1);
    SD1_CHECK_INT(island.m_modelCount, 2);
    SD1_CHECK_INT(island.m_models[0].depth, 0);
    SD1_CHECK_INT(island.m_models[1].depth, 0);

    DeleteFileA("RESOURCE\\DESC\\badparent.def");
    DeleteFileA("RESOURCE\\DESC\\cycle.def");
    SetCurrentDirectoryA(originalDirectory);
}

SD1_TEST(island_load_models_closes_handle_on_failures)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group4_island_leak_tmp";
    islandMakeDirectories("sd1_source\\BUILD\\behavior\\group4_island_leak_tmp\\RESOURCE\\DESC");
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));

    ISLAND_DEF_RECORD record;
    memset(&record, 0, sizeof(record));
    record.type = 999;
    SD1_CHECK_INT(writeDefFile("RESOURCE\\DESC\\truncated.def", 2, &record, 1), 1);
    FILE *headerFile = fopen("RESOURCE\\DESC\\shortheader.def", "wb");
    SD1_CHECK(headerFile != 0);
    if (headerFile)
    {
        unsigned short shortValue = 1;
        fwrite(&shortValue, sizeof(shortValue), 1, headerFile);
        fclose(headerFile);
    }

    ISLAND island;
    FakeVapi api;
    island.m_api = &api;
    strcpy(island.m_modelsID, "shortheader");
    island.m_modelCount = 77;
    SD1_CHECK_INT(island.LoadModels(), 0);
    SD1_CHECK_INT(island.m_modelCount, 0);

    typedef BOOL(WINAPI * GetProcessHandleCountFn)(HANDLE, PDWORD);
    HMODULE kernel = GetModuleHandleA("kernel32.dll");
    GetProcessHandleCountFn getHandleCount =
        kernel ? (GetProcessHandleCountFn)GetProcAddress(kernel, "GetProcessHandleCount") : 0;
    DWORD handlesBefore = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &handlesBefore);
    strcpy(island.m_modelsID, "truncated");
    for (int attempt = 0; attempt < 200; ++attempt)
        SD1_CHECK_INT(island.LoadModels(), 0);
    if (getHandleCount)
    {
        DWORD handlesAfter = 0;
        getHandleCount(GetCurrentProcess(), &handlesAfter);
        SD1_CHECK(handlesAfter <= handlesBefore + 4);
    }

    DeleteFileA("RESOURCE\\DESC\\truncated.def");
    DeleteFileA("RESOURCE\\DESC\\shortheader.def");
    SetCurrentDirectoryA(originalDirectory);
}
