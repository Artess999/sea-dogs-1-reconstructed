#include "test_framework.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "idf_test_writer.h"
#include "QUEST_EDITOR.h"
#include "message_cursor.h"

class Group6QuestVapi : public FakeVapi
{
public:
    Group6QuestVapi()
    {
        m_stringCount = 0;
        m_commandCount = 0;
        memset(m_lastStrings, 0, sizeof(m_lastStrings));
    }

    virtual long GetLayerId() { return 0; }
    virtual long CreateEntityDefault(const char *, long, long) { return 1; }
    virtual dword DeleteEntity(dword) { return 0; }
    virtual long CreateCore(const char *) { return 1; }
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

typedef BOOL(__stdcall *Group6GetProcessHandleCountFn)(HANDLE, PDWORD);

static DWORD group6HandleCount()
{
    Group6GetProcessHandleCountFn getHandleCount =
        (Group6GetProcessHandleCountFn)GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount");
    DWORD count = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &count);
    return count;
}

static void group6WriteQuestFile(const char *path, const char *name, int dataSize, char fill)
{
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return;
    int header[3] = {0, 1, 0};
    DWORD written = 0;
    WriteFile(file, header, sizeof(header), &written, 0);
    QUEST_RECORD record;
    memset(&record, 0, sizeof(record));
    record.size = dataSize;
    strncpy(record.name, name, sizeof(record.name) - 1);
    WriteFile(file, &record, sizeof(record), &written, 0);
    char block[512];
    memset(block, fill, sizeof(block));
    int remaining = dataSize;
    while (remaining > 0)
    {
        int chunk = remaining > (int)sizeof(block) ? (int)sizeof(block) : remaining;
        WriteFile(file, block, (DWORD)chunk, &written, 0);
        remaining -= chunk;
    }
    CloseHandle(file);
}

SD1_TEST(quest_name_edit_is_bounded_and_not_self_copied)
{
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group6_quest_dir";
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(testDirectory, 0);
    g_questFile.SetDirectory((char *)testDirectory);
    Group6QuestVapi api;
    QUEST_EDITOR *editor = new QUEST_EDITOR;
    editor->m_api = &api;
    editor->m_building = 0;
    editor->m_nameEdit = 5;
    editor->m_hmenu = -1;
    editor->m_questList = -1;
    editor->m_recordList = -1;
    editor->m_contentList = -1;
    editor->m_rightList = -1;
    editor->m_name[0] = 0;
    memset(&editor->m_questListRect, 0, sizeof(editor->m_questListRect));
    char message[700];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_XWINDOWS_EDIT_SUBMIT;
    cursor->head.command = 5;
    char *text = (char *)&cursor->payload.word.firstWord;
    text += sizeof(dword);
    for (int i = 0; i < 600; ++i)
        text[i] = 'Q';
    text[600] = 0;
    editor->ProcessMessage((LPBYTE)message);
    SD1_CHECK_INT(editor->m_name[MAX_PATH - 1], 0);
    SD1_CHECK_INT((int)strlen(editor->m_name), MAX_PATH - 1);
    SD1_CHECK(strcmp(editor->m_name + strlen(editor->m_name) - 3, ".ql") == 0);
    delete editor;
}

SD1_TEST(quest_record_fields_are_bounded)
{
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group6_quest_dir";
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(testDirectory, 0);
    Group6QuestVapi api;
    QUEST_EDITOR *editor = new QUEST_EDITOR;
    editor->m_api = &api;
    editor->m_eventApi = &api;
    editor->m_building = 0;
    editor->m_editMode = 2;
    editor->m_rightList = 6;
    editor->m_rightMode = 0;
    editor->m_contentList = 0;
    editor->m_used = 0;
    memset(editor->m_buffer, 0, sizeof(editor->m_buffer));
    memset(&g_record, 0, sizeof(g_record));
    strcpy(g_record.complete, "COMPLETE_SENTINEL");
    char message[700];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_XWINDOWS_NOTIFY_ACTION;
    cursor->head.command = 6;
    char *payload = (char *)&cursor->payload.word.firstWord;
    char *beginText = payload + 12;
    for (int i = 0; i < 500; ++i)
        beginText[i] = 'B';
    beginText[500] = 0;
    editor->ProcessMessage((LPBYTE)message);
    SD1_CHECK_INT(g_record.begin[QUEST_RECORD_BEGIN_CAPACITY - 1], 0);
    SD1_CHECK_INT((int)strlen(g_record.begin), QUEST_RECORD_BEGIN_CAPACITY - 1);
    SD1_CHECK_STR(g_record.complete, "COMPLETE_SENTINEL");
    delete editor;
}

SD1_TEST(quest_format_content_bounds_and_valid_formatting)
{
    QUEST_EDITOR *editor = new QUEST_EDITOR;
    memset(editor->m_buffer, 0, sizeof(editor->m_buffer));
    editor->m_used = 10;
    editor->m_buffer[0] = 0;
    editor->m_buffer[1] = 1;
    dword length = 4;
    memcpy(editor->m_buffer + 2, &length, sizeof(length));
    memcpy(editor->m_buffer + 6, "abcd", 4);
    char *formatted = editor->FormatContent();
    SD1_CHECK_STR(formatted, "NO CONDITION Game 'abcd' ");

    memset(editor->m_buffer, 0, sizeof(editor->m_buffer));
    editor->m_buffer[0] = 0;
    editor->m_buffer[1] = 0;
    int offset = 2;
    for (int repeat = 0; repeat < 300; ++repeat)
    {
        if (offset + 5 > (int)sizeof(editor->m_buffer))
            break;
        dword textLength = 4;
        memcpy(editor->m_buffer + offset, &textLength, sizeof(textLength));
        offset += 4;
        memcpy(editor->m_buffer + offset, "wxyz", 4);
        offset += 4;
        if (offset < (int)sizeof(editor->m_buffer))
            editor->m_buffer[offset++] = 0;
    }
    editor->m_used = offset;
    formatted = editor->FormatContent();
    SD1_CHECK(strlen(formatted) <= QUEST_EDITOR_TEXT_CAPACITY - 1);
    SD1_CHECK_INT(g_textBuffer[QUEST_EDITOR_TEXT_CAPACITY - 1], 0);

    dword highBitLengths[3] = {0xFFFFFFFFu, 0xFFFFFC18u, 0x80000000u};
    for (int lengthIndex = 0; lengthIndex < 3; ++lengthIndex)
    {
        memset(editor->m_buffer, 0, sizeof(editor->m_buffer));
        editor->m_used = 12;
        editor->m_buffer[0] = 0;
        editor->m_buffer[1] = 0;
        memcpy(editor->m_buffer + 2, &highBitLengths[lengthIndex], sizeof(dword));
        formatted = editor->FormatContent();
        SD1_CHECK(strstr(formatted, "NO CONDITION") != 0);
        SD1_CHECK(strlen(formatted) <= QUEST_EDITOR_TEXT_CAPACITY - 1);
        SD1_CHECK_INT(g_textBuffer[QUEST_EDITOR_TEXT_CAPACITY - 1], 0);
    }

    memset(editor->m_buffer, 0, sizeof(editor->m_buffer));
    editor->m_used = 3;
    editor->m_buffer[0] = 0;
    editor->m_buffer[1] = 0;
    formatted = editor->FormatContent();
    SD1_CHECK(strstr(formatted, "NO CONDITION") != 0);
    delete editor;
}

SD1_TEST(quest_append_helpers_respect_capacity)
{
    QUEST_EDITOR *editor = new QUEST_EDITOR;
    editor->m_used = 0;
    char large[EDITOR_FILE_BUFFER_CAPACITY + 64];
    memset(large, 'A', sizeof(large));
    editor->AppendBytes(large, sizeof(large));
    SD1_CHECK_INT(editor->m_used, 0);
    editor->AppendBytes("abcd", 4);
    SD1_CHECK_INT(editor->m_used, 4);
    editor->m_used = EDITOR_FILE_BUFFER_CAPACITY - 2;
    editor->AppendDword(0x12345678);
    SD1_CHECK_INT(editor->m_used, EDITOR_FILE_BUFFER_CAPACITY - 2);
    delete editor;
}

SD1_TEST(quest_load_content_clamps_record_size_and_handles_missing_record)
{
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group6_quest_content_dir";
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(testDirectory, 0);
    const char *path = "sd1_source\\BUILD\\behavior\\group6_quest_content_dir\\big.ql";
    DeleteFileA(path);
    group6WriteQuestFile(path, "big", EDITOR_FILE_BUFFER_CAPACITY + 4000, 'C');
    g_questFile.SetDirectory((char *)testDirectory);
    SD1_CHECK_INT(g_questFile.Open("big.ql"), 1);
    Group6QuestVapi api;
    QUEST_EDITOR *editor = new QUEST_EDITOR;
    editor->m_api = &api;
    editor->m_contentList = 0;
    memset(&g_record, 0, sizeof(g_record));
    editor->LoadContent(0);
    SD1_CHECK_INT(editor->m_used, EDITOR_FILE_BUFFER_CAPACITY);
    SD1_CHECK_INT(editor->m_buffer[EDITOR_FILE_BUFFER_CAPACITY - 1], 'C');
    g_questFile.m_index = -1;
    editor->LoadContent(5);
    SD1_CHECK_INT(editor->m_used, 0);
    delete editor;
    DeleteFileA(path);
}

SD1_TEST(quest_file_load_record_closes_handle_when_index_missing)
{
    const char *path = "sd1_source\\BUILD\\behavior\\group6_quest_missing.ql";
    DeleteFileA(path);
    group6WriteQuestFile(path, "missing", 4, 'D');
    QUEST_FILE file;
    SD1_CHECK_INT(file.SetDirectory((char *)"sd1_source\\BUILD\\behavior"), 1);
    SD1_CHECK_INT(file.Open((char *)"group6_quest_missing.ql"), 1);
    DWORD before = group6HandleCount();
    for (int i = 0; i < 20; ++i)
        SD1_CHECK_INT(file.LoadRecord(3), 0);
    DWORD after = group6HandleCount();
    if (GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount"))
        SD1_CHECK(after - before < 5);
    DeleteFileA(path);
}

SD1_TEST(quest_idf_checks_record_index_and_cache_current_record)
{
    const char *path = "sd1_source\\BUILD\\behavior\\group6_quest_test.idf";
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
    SD1_CHECK_INT(idf.Open("sd1_source\\BUILD\\behavior\\missing_quest.idf"), 0);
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

SD1_TEST(quest_build_dialogs_strips_dialog_extension)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group6_quest_dialogs_dir";
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\DIALOGS", 0);
    const char *path = "RESOURCE\\DIALOGS\\folder_name.d";
    DeleteFileA(path);
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    SD1_CHECK(file != INVALID_HANDLE_VALUE);
    if (file != INVALID_HANDLE_VALUE)
        CloseHandle(file);

    Group6QuestVapi api;
    QUEST_EDITOR *editor = new QUEST_EDITOR;
    editor->m_api = &api;
    editor->m_building = 0;
    editor->m_rightList = 0;
    memset(editor->m_buffer, 0, sizeof(editor->m_buffer));
    editor->m_buffer[1] = 0;
    strcpy(editor->m_buffer + 6, "folder");
    editor->m_used = 6 + (int)strlen("folder") + 1;
    editor->BuildDialogs();
    int found = 0;
    for (int i = 0; i < api.m_stringCount; ++i)
    {
        if (strcmp(api.m_lastStrings[i], "folder_name") == 0)
            found = 1;
    }
    SD1_CHECK_INT(found, 1);
    delete editor;
    DeleteFileA(path);
    SetCurrentDirectoryA(originalDirectory);
}
