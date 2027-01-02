#include "test_framework.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "idf_test_writer.h"
#include "ACTION_EDITOR.h"
#include "message_cursor.h"

extern char g_fileName[MAX_PATH];

class Group6ActionVapi : public FakeVapi
{
public:
    Group6ActionVapi()
    {
        m_stringCount = 0;
        m_commandCount = 0;
        memset(m_lastStrings, 0, sizeof(m_lastStrings));
    }

    virtual long GetLayerId() { return 0; }
    virtual long CreateEntityDefault(const char *, long, long) { return 1; }
    virtual dword DeleteEntity(dword) { return 0; }
    virtual dword GetEntity(dword) { return 0; }
    virtual void *GetCoreInterface(long) { return this; }

    virtual dword __cdecl Send_Command(long, long, long, char *, ...)
    {
        ++m_commandCount;
        return 0;
    }

    virtual long __cdecl Send_Message(long message, long, long, char *fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        if (message == MSG_XWINDOWS_SET_STRING && fmt && fmt[0] == 's' && fmt[1] == 0)
        {
            va_arg(args, dword);
            const char *text = va_arg(args, const char *);
            if (text && m_stringCount < 32)
            {
                strncpy(m_lastStrings[m_stringCount], text, 255);
                m_lastStrings[m_stringCount][255] = 0;
                ++m_stringCount;
            }
        }
        va_end(args);
        return 1;
    }

    int m_stringCount;
    int m_commandCount;
    char m_lastStrings[32][256];
};

typedef BOOL(__stdcall *Group6ActionGetProcessHandleCountFn)(HANDLE, PDWORD);

static DWORD group6ActionHandleCount()
{
    Group6ActionGetProcessHandleCountFn getHandleCount =
        (Group6ActionGetProcessHandleCountFn)GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount");
    DWORD count = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &count);
    return count;
}

static void group6WriteActionQuestFile(const char *path)
{
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return;
    int header[3] = {0, 1, 0};
    DWORD written = 0;
    WriteFile(file, header, sizeof(header), &written, 0);
    QUEST_RECORD record;
    memset(&record, 0, sizeof(record));
    record.size = 4;
    strcpy(record.name, "actionquest");
    WriteFile(file, &record, sizeof(record), &written, 0);
    WriteFile(file, "ABCD", 4, &written, 0);
    CloseHandle(file);
}

static void group6WriteActionFile(const char *path, const char *recordData, int recordLength)
{
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return;
    DWORD written = 0;
    WriteFile(file, &recordLength, sizeof(recordLength), &written, 0);
    if (recordLength > 0)
        WriteFile(file, recordData, (DWORD)recordLength, &written, 0);
    CloseHandle(file);
}

SD1_TEST(action_building_initialized_and_self_copy_removed)
{
    ACTION_EDITOR *editor = new ACTION_EDITOR;
    SD1_CHECK_INT(editor->m_building, 0);
    SD1_CHECK_INT(editor->m_used, 0);
    delete editor;
}

SD1_TEST(action_message_name_and_path_are_bounded)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group6_action_dir";
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\ACTIONS", 0);

    Group6ActionVapi api;
    ACTION_EDITOR *editor = new ACTION_EDITOR;
    editor->m_api = &api;
    editor->m_eventApi = &api;
    editor->m_building = 0;
    editor->m_nameEdit = 5;
    editor->m_actionList = 0;
    editor->m_contentList = 0;
    editor->m_actionListRect.left = 123.0f;
    memset(editor->m_buffer, 0, sizeof(editor->m_buffer));
    char message[700];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_XWINDOWS_EDIT_SUBMIT;
    cursor->head.command = 5;
    char *text = (char *)&cursor->payload.word.firstWord;
    text += sizeof(dword);
    for (int i = 0; i < 600; ++i)
        text[i] = 'A';
    text[600] = 0;
    editor->ProcessMessage((LPBYTE)message);
    SD1_CHECK_INT(editor->m_name[MAX_PATH - 1], 0);
    SD1_CHECK_INT((int)strlen(editor->m_name), MAX_PATH - 1);
    SD1_CHECK(strcmp(editor->m_name + strlen(editor->m_name) - 4, ".act") == 0);
    SD1_CHECK(editor->m_actionListRect.left == 123.0f);
    SD1_CHECK_INT(g_fileName[MAX_PATH - 1], 0);
    delete editor;
    SetCurrentDirectoryA(originalDirectory);
}

SD1_TEST(action_record_reads_validate_lengths_and_preserve_valid_file)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group6_action_read_dir";
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\ACTIONS", 0);

    unsigned char validRecord[10];
    validRecord[0] = 0;
    validRecord[1] = 0;
    dword textLength = 4;
    memcpy(validRecord + 2, &textLength, sizeof(textLength));
    memcpy(validRecord + 6, "abcd", 4);
    group6WriteActionFile("RESOURCE\\ACTIONS\\good.act", (const char *)validRecord, sizeof(validRecord));

    Group6ActionVapi api;
    ACTION_EDITOR *editor = new ACTION_EDITOR;
    editor->m_api = &api;
    editor->m_building = 0;
    editor->m_contentList = 0;
    editor->m_rightList = 0;
    editor->m_wizardEdit = 0;
    editor->m_actionList = 0;
    editor->m_used = 0;
    editor->LoadActionRecord((char *)"good", 0);
    SD1_CHECK_INT(editor->m_used, sizeof(validRecord));
    SD1_CHECK(memcmp(editor->m_buffer, validRecord, sizeof(validRecord)) == 0);
    editor->BuildActionContent((char *)"good");
    editor->LoadActionRecord((char *)"good", 4);
    SD1_CHECK_INT(editor->m_used, 0);

    const char *badPath = "RESOURCE\\ACTIONS\\bad.act";
    HANDLE badFile = CreateFileA(badPath, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (badFile != INVALID_HANDLE_VALUE)
    {
        DWORD written = 0;
        dword badLength = 0x7FFFFFFF;
        WriteFile(badFile, &badLength, sizeof(badLength), &written, 0);
        WriteFile(badFile, "XYZ", 3, &written, 0);
        CloseHandle(badFile);
    }
    editor->LoadActionRecord((char *)"bad", 0);
    SD1_CHECK_INT(editor->m_used, 0);
    delete editor;
    DeleteFileA("RESOURCE\\ACTIONS\\good.act");
    DeleteFileA(badPath);
    SetCurrentDirectoryA(originalDirectory);
}

SD1_TEST(action_delete_record_validates_lengths_and_removes_matching_record)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group6_action_delete_dir";
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\ACTIONS", 0);

    const char *path = "RESOURCE\\ACTIONS\\del.act";
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    DWORD written = 0;
    dword firstLength = 5;
    dword secondLength = 6;
    WriteFile(file, &firstLength, sizeof(firstLength), &written, 0);
    WriteFile(file, "FIRST", 5, &written, 0);
    WriteFile(file, &secondLength, sizeof(secondLength), &written, 0);
    WriteFile(file, "SECOND", 6, &written, 0);
    CloseHandle(file);

    Group6ActionVapi api;
    ACTION_EDITOR *editor = new ACTION_EDITOR;
    editor->m_api = &api;
    editor->m_building = 0;
    editor->m_contentList = 0;
    editor->m_rightList = 0;
    editor->m_wizardEdit = 0;
    editor->m_actionList = 0;
    strcpy(editor->m_name, "del");
    editor->DeleteActionRecord(0);
    HANDLE check = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    SD1_CHECK(check != INVALID_HANDLE_VALUE);
    if (check != INVALID_HANDLE_VALUE)
    {
        char contents[64];
        DWORD read = 0;
        ReadFile(check, contents, sizeof(contents), &read, 0);
        CloseHandle(check);
        SD1_CHECK(read == sizeof(dword) + 6);
        SD1_CHECK(memcmp(contents + sizeof(dword), "SECOND", 6) == 0);
    }
    delete editor;
    DeleteFileA(path);

    const char *truncatedPath = "RESOURCE\\ACTIONS\\truncated.act";
    HANDLE truncated = CreateFileA(truncatedPath, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (truncated != INVALID_HANDLE_VALUE)
    {
        dword oversizedLength = 100;
        WriteFile(truncated, &oversizedLength, sizeof(oversizedLength), &written, 0);
        WriteFile(truncated, "ABC", 3, &written, 0);
        CloseHandle(truncated);
    }
    ACTION_EDITOR *truncatedEditor = new ACTION_EDITOR;
    truncatedEditor->m_api = &api;
    truncatedEditor->m_building = 0;
    truncatedEditor->m_contentList = 0;
    truncatedEditor->m_rightList = 0;
    truncatedEditor->m_wizardEdit = 0;
    truncatedEditor->m_actionList = 0;
    strcpy(truncatedEditor->m_name, "truncated");
    DWORD handlesBefore = group6ActionHandleCount();
    for (int repeat = 0; repeat < 10; ++repeat)
        truncatedEditor->DeleteActionRecord(0);
    DWORD handlesAfter = group6ActionHandleCount();
    if (GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount"))
        SD1_CHECK(handlesAfter - handlesBefore < 5);
    HANDLE checkTruncated =
        CreateFileA(truncatedPath, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    SD1_CHECK(checkTruncated != INVALID_HANDLE_VALUE);
    if (checkTruncated != INVALID_HANDLE_VALUE)
    {
        SD1_CHECK_INT(GetFileSize(checkTruncated, 0), 0);
        CloseHandle(checkTruncated);
    }
    delete truncatedEditor;
    DeleteFileA(truncatedPath);
    SetCurrentDirectoryA(originalDirectory);
}

SD1_TEST(action_quest_file_load_record_closes_handle_when_index_missing)
{
    const char *path = "sd1_source\\BUILD\\behavior\\group6_action_missing.ql";
    DeleteFileA(path);
    group6WriteActionQuestFile(path);
    QUEST_FILE file;
    SD1_CHECK_INT(file.SetDirectory((char *)"sd1_source\\BUILD\\behavior"), 1);
    SD1_CHECK_INT(file.Open((char *)"group6_action_missing.ql"), 1);
    DWORD before = group6ActionHandleCount();
    for (int i = 0; i < 20; ++i)
        SD1_CHECK_INT(file.LoadRecord(3), 0);
    DWORD after = group6ActionHandleCount();
    if (GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount"))
        SD1_CHECK(after - before < 5);
    DeleteFileA(path);
}

SD1_TEST(action_quest_file_path_fields_are_bounded)
{
    QUEST_FILE file;
    char longDir[600];
    char longName[600];
    for (int i = 0; i < 580; ++i)
    {
        longDir[i] = 'D';
        longName[i] = 'N';
    }
    longDir[580] = 0;
    longName[580] = 0;
    SD1_CHECK_INT(file.SetDirectory(longDir), 1);
    SD1_CHECK_INT(file.m_dir[MAX_PATH - 1], 0);
    SD1_CHECK_INT((int)strlen(file.m_dir), MAX_PATH - 1);
    SD1_CHECK_INT(file.Open(longName), 0);
    SD1_CHECK_INT(file.m_file[MAX_PATH - 1], 0);
    SD1_CHECK_INT(file.m_path[MAX_PATH - 1], 0);
    SD1_CHECK_INT((int)strlen(file.m_file), MAX_PATH - 1);
    SD1_CHECK(strlen(file.m_path) <= MAX_PATH - 1);
}

SD1_TEST(action_idf_checks_record_index_and_cache_current_record)
{
    const char *path = "sd1_source\\BUILD\\behavior\\group6_action_test.idf";
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "name";
    records[0].values[0] = "first";
    records[1].fieldCount = 1;
    records[1].names[0] = "name";
    records[1].values[0] = "second";
    SD1_CHECK_INT(Sd1WriteIdfFile(path, records, 2), 1);
    IDF idf;
    SD1_CHECK_INT(idf.Open("sd1_source\\BUILD\\behavior\\missing_action.idf"), 0);
    SD1_CHECK(idf.m_hFile == 0);
    SD1_CHECK_INT(idf.Open(path), 1);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    idf.Close();
    DeleteFileA(path);
}

SD1_TEST(action_format_action_and_find_field_offset_reject_malformed_data)
{
    ACTION_EDITOR *editor = new ACTION_EDITOR;
    memset(editor->m_buffer, 0xFF, sizeof(editor->m_buffer));
    editor->m_used = 100;
    char *formatted = editor->FormatAction();
    SD1_CHECK_STR(formatted, "No commands");

    memset(editor->m_buffer, 0, sizeof(editor->m_buffer));
    editor->m_used = 40;
    editor->m_buffer[0] = 0;
    editor->m_buffer[1] = 0;
    dword badLength = 100000;
    memcpy(editor->m_buffer + 2, &badLength, sizeof(badLength));
    formatted = editor->FormatAction();
    SD1_CHECK_INT(g_fileName[MAX_PATH - 1], 0);
    SD1_CHECK(strlen(formatted) <= MAX_PATH - 1);

    dword highBitLengths[3] = {0xC0000000u, 0xFFFFFFFFu, 0x80000000u};
    for (int lengthIndex = 0; lengthIndex < 3; ++lengthIndex)
    {
        memset(editor->m_buffer, 0, sizeof(editor->m_buffer));
        editor->m_used = 40;
        editor->m_buffer[0] = 0;
        editor->m_buffer[1] = 0;
        memcpy(editor->m_buffer + 2, &highBitLengths[lengthIndex], sizeof(dword));
        formatted = editor->FormatAction();
        SD1_CHECK_INT(g_fileName[MAX_PATH - 1], 0);
        SD1_CHECK(strlen(formatted) <= MAX_PATH - 1);
    }

    memset(editor->m_buffer, 0, sizeof(editor->m_buffer));
    editor->m_buffer[1] = 99;
    SD1_CHECK_INT(editor->FindFieldOffset(editor->m_buffer, 20, 13), -1);
    editor->m_buffer[1] = 0;
    memcpy(editor->m_buffer + 2, &badLength, sizeof(badLength));
    SD1_CHECK_INT(editor->FindFieldOffset(editor->m_buffer, 40, 13), -1);

    memset(editor->m_buffer, 0, sizeof(editor->m_buffer));
    editor->m_used = 0;
    char large[EDITOR_FILE_BUFFER_CAPACITY + 32];
    memset(large, 'X', sizeof(large));
    editor->AppendBytes(large, sizeof(large));
    SD1_CHECK_INT(editor->m_used, 0);
    editor->AppendDword(7);
    SD1_CHECK_INT(editor->m_used, sizeof(dword));
    delete editor;
}

SD1_TEST(action_dialog_and_quest_builders_are_bounded)
{
    Group6ActionVapi api;
    ACTION_EDITOR *editor = new ACTION_EDITOR;
    editor->m_api = &api;
    editor->m_building = 0;
    editor->m_rightList = 0;
    editor->m_contentList = 0;
    editor->m_used = 0;
    memset(editor->m_buffer, 0, sizeof(editor->m_buffer));
    editor->m_buffer[0] = 0;
    editor->m_buffer[1] = 0;
    dword firstLength = 4;
    memcpy(editor->m_buffer + 2, &firstLength, sizeof(firstLength));
    memcpy(editor->m_buffer + 6, "dir1", 4);
    int offset = 10;
    editor->m_buffer[offset] = 13;
    dword secondLength = 4;
    memcpy(editor->m_buffer + offset + 1, &secondLength, sizeof(secondLength));
    memcpy(editor->m_buffer + offset + 5, "dlg1", 4);
    offset += 9;
    editor->m_buffer[offset] = 21;
    dword thirdLength = 300;
    memcpy(editor->m_buffer + offset + 1, &thirdLength, sizeof(thirdLength));
    int linkStart = offset + 5;
    int linkAvailable = (int)sizeof(editor->m_buffer) - linkStart;
    if (linkAvailable > 299)
        linkAvailable = 299;
    memset(editor->m_buffer + linkStart, 'L', linkAvailable);
    editor->m_buffer[linkStart + linkAvailable] = 0;
    editor->m_used = linkStart + linkAvailable + 1;

    editor->BuildDialogs();
    editor->BuildDialogNodes();
    editor->BuildDialogLinks();
    editor->BuildQuests();
    SD1_CHECK(editor->m_api == &api);
    delete editor;
}
