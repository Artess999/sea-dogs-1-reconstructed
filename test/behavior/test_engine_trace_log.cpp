#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "win32_import_hook.h"

void __cdecl WriteTraceLog(const char *format, ...);
extern int g_traceLogFirstWrite;

static char g_longTraceText[1000];
static int g_createFileCalls;
static int g_setFilePointerCalls;
static int g_writeFileCalls;
static int g_closeHandleCalls;

static HANDLE WINAPI Sd1TestCreateFileA(LPCSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE)
{
    ++g_createFileCalls;
    return INVALID_HANDLE_VALUE;
}

static DWORD WINAPI Sd1TestSetFilePointer(HANDLE, LONG, PLONG, DWORD)
{
    ++g_setFilePointerCalls;
    return (DWORD)-1;
}

static BOOL WINAPI Sd1TestWriteFile(HANDLE, LPCVOID, DWORD, LPDWORD, LPOVERLAPPED)
{
    ++g_writeFileCalls;
    return FALSE;
}

static BOOL WINAPI Sd1TestCloseHandle(HANDLE)
{
    ++g_closeHandleCalls;
    return FALSE;
}

SD1_TEST(write_trace_log_truncates_long_message)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\trace_log_test";
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));

    DeleteFileA("trace.log");
    g_traceLogFirstWrite = 1;
    for (int i = 0; i < 999; ++i)
        g_longTraceText[i] = (char)('A' + i % 26);
    g_longTraceText[999] = 0;
    WriteTraceLog("%s", g_longTraceText);

    FILE *stream = fopen("trace.log", "rb");
    SD1_CHECK(stream != 0);
    if (stream)
    {
        char content[512];
        size_t length = fread(content, 1, sizeof(content) - 1, stream);
        content[length] = 0;
        fclose(stream);
        SD1_CHECK(length > 0);
        SD1_CHECK(length <= 255);
        SD1_CHECK(content[length - 1] == '\r');
        SD1_CHECK(strncmp(content, g_longTraceText, 16) == 0);
    }
    remove("trace.log");
    SetCurrentDirectoryA(originalDirectory);
    RemoveDirectoryA(testDirectory);
}

SD1_TEST(write_trace_log_skips_operations_on_invalid_file_handle)
{
    HMODULE module = GetModuleHandleA(0);
    Sd1ImportPatch createPatch;
    Sd1ImportPatch seekPatch;
    Sd1ImportPatch writePatch;
    Sd1ImportPatch closePatch;
    int createHooked = Sd1HookImport(module, "CreateFileA", (void *)Sd1TestCreateFileA, &createPatch);
    int seekHooked = Sd1HookImport(module, "SetFilePointer", (void *)Sd1TestSetFilePointer, &seekPatch);
    int writeHooked = Sd1HookImport(module, "WriteFile", (void *)Sd1TestWriteFile, &writePatch);
    int closeHooked = Sd1HookImport(module, "CloseHandle", (void *)Sd1TestCloseHandle, &closePatch);
    int allHooked = createHooked && seekHooked && writeHooked && closeHooked;
    SD1_CHECK_INT(allHooked, 1);

    g_createFileCalls = 0;
    g_setFilePointerCalls = 0;
    g_writeFileCalls = 0;
    g_closeHandleCalls = 0;
    if (allHooked)
    {
        g_traceLogFirstWrite = 0;
        WriteTraceLog("invalid handle %d", 7);
        g_traceLogFirstWrite = 1;
    }
    Sd1RestoreImport(&createPatch);
    Sd1RestoreImport(&seekPatch);
    Sd1RestoreImport(&writePatch);
    Sd1RestoreImport(&closePatch);

    SD1_CHECK_INT(g_createFileCalls, 1);
    SD1_CHECK_INT(g_setFilePointerCalls, 0);
    SD1_CHECK_INT(g_writeFileCalls, 0);
    SD1_CHECK_INT(g_closeHandleCalls, 0);
}
