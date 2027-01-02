#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "idf_test_writer.h"
#include <new.h>
#include "DIALOG_TERMINAL.h"
#include "message_cursor.h"

class Group6DtVapi : public FakeVapi
{
public:
    Group6DtVapi()
    {
        m_camera = 0;
        m_fontReleases = 0;
        m_cursorSetups = 0;
        m_watcherLimitSet = 0;
        m_core = 0;
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return &m_service;
        return 0;
    }
    virtual void *GetCamera(dword) { return m_camera; }
    virtual void GetScreenSize(void *size)
    {
        int *values = (int *)size;
        values[0] = 800;
        values[1] = 600;
    }
    virtual void *GetCoreInterface(long) { return m_core; }
    virtual void ReleaseFontPage(long) { ++m_fontReleases; }
    virtual void SetupCursor(long, void *) { ++m_cursorSetups; }
    virtual void SetWatcherLimit(dword) { ++m_watcherLimitSet; }

    FakeService m_service;
    void *m_camera;
    void *m_core;
    int m_fontReleases;
    int m_cursorSetups;
    int m_watcherLimitSet;
};

SD1_TEST(dt_destructor_safe_after_early_init_failure)
{
    DIALOG_TERMINAL *entity = new DIALOG_TERMINAL;
    SD1_CHECK_INT(entity->Init(0), 0);
    delete entity;

    Group6DtVapi api;
    entity = new DIALOG_TERMINAL;
    SD1_CHECK_INT(entity->Init(&api), 0);
    SD1_CHECK_INT(api.m_fontReleases, 0);
    delete entity;
}

SD1_TEST(dt_update_slide_handles_missing_camera)
{
    Group6DtVapi api;
    api.m_camera = 0;
    DIALOG_TERMINAL *entity = new DIALOG_TERMINAL;
    entity->m_api = &api;
    entity->m_screenW = 800;
    entity->m_screenH = 600;
    entity->m_slide = 10.0f;
    entity->m_slideState = 1;
    entity->m_slideDuration = 500;
    entity->m_textAreaRect.left = 0.0f;
    entity->m_textAreaRect.right = 100.0f;
    entity->m_textAreaRect.top = 0.0f;
    entity->m_textAreaRect.bottom = 100.0f;
    entity->UpdateSlide(10);
    SD1_CHECK(entity->m_slide >= 0.0f);
    delete entity;
}

SD1_TEST(dt_wrap_text_handles_empty_and_long_text_without_overflow)
{
    DIALOG_TERMINAL *entity = new DIALOG_TERMINAL;
    memset(entity->m_charWidths, 0, sizeof(entity->m_charWidths));
    entity->m_textRect.left = 0;
    entity->m_textRect.right = 20;
    entity->m_lineHeight = 10;
    SD1_CHECK_INT(entity->WrapText("", 0) >= 1, 1);
    SD1_CHECK_INT(entity->WrapText("hello", 0) >= 1, 1);
    char longText[9000];
    for (int i = 0; i < 8999; ++i)
        longText[i] = 'x';
    longText[8999] = 0;
    SD1_CHECK_INT(entity->WrapText(longText, 15) >= 1, 1);
    SD1_CHECK_INT(entity->WrapText(longText, DIALOG_TERMINAL_LINE_RECORD_COUNT), 0);
    SD1_CHECK(entity->m_lines[15].lineCount <= DIALOG_TERMINAL_LINE_COUNT);
    delete entity;
}

SD1_TEST(dt_text_find_tag_and_get_link_are_bounded)
{
    char raw[256];
    char textData[256];
    memset(raw, 'A', sizeof(raw));
    memset(textData, 0, sizeof(textData));
    raw[0] = '<';
    raw[1] = 'N';
    raw[2] = 'x';
    raw[3] = 'y';
    raw[4] = ' ';
    raw[255] = 0;
    DT_TEXT text;
    text.m_rawData = raw;
    text.m_textData = textData;
    text.m_fileSize = 200;
    text.m_linkCount = 0;
    char *out = 0;
    SD1_CHECK_INT(text.FindTag(0, 'N', &out), -1);
    char *tagged = 0;
    SD1_CHECK_INT(text.FindTag(150, 'N', &tagged), -1);
    const char *linkOut = "sentinel";
    SD1_CHECK_INT(text.GetLink(0, &linkOut), 0);
    SD1_CHECK(linkOut == 0);
    SD1_CHECK_INT(text.GetLink(-1, &linkOut), 0);
    text.m_rawData = 0;
    text.m_textData = 0;
}

SD1_TEST(dt_text_tag_and_link_stay_inside_file_boundary)
{
    char *rawPages = (char *)VirtualAlloc(0, 8192, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    SD1_CHECK(rawPages != 0);
    if (!rawPages)
        return;
    DWORD oldProtect = 0;
    VirtualProtect(rawPages + 4096, 4096, PAGE_NOACCESS, &oldProtect);
    char *raw = rawPages + 4096 - 64;
    memset(raw, ' ', 64);
    raw[0] = '<';
    raw[1] = 'N';
    char textData[64];
    memset(textData, 0, sizeof(textData));
    DT_TEXT text;
    text.m_rawData = raw;
    text.m_textData = textData;
    text.m_fileSize = 64;
    char *out = 0;
    SD1_CHECK_INT(text.FindTag(0, 'N', &out), -1);
    text.m_rawData = 0;
    text.m_textData = 0;
    VirtualFree(rawPages, 0, MEM_RELEASE);

    char *textPages = (char *)VirtualAlloc(0, 8192, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    SD1_CHECK(textPages != 0);
    if (!textPages)
        return;
    VirtualProtect(textPages + 4096, 4096, PAGE_NOACCESS, &oldProtect);
    char *linkRaw = (char *)malloc(64);
    memset(linkRaw, 'A', 64);
    memcpy(linkRaw, "<L,1,1,1", 8);
    DT_TEXT linkText;
    linkText.m_rawData = linkRaw;
    linkText.m_textData = textPages + 4096 - 64;
    memset(linkText.m_textData, 'B', 64);
    linkText.m_fileSize = 64;
    linkText.m_linkCount = 1;
    linkText.m_links[0].m_tag = 0;
    const char *linkOut = 0;
    SD1_CHECK_INT(linkText.GetLink(0, &linkOut), 1);
    SD1_CHECK(linkOut == 0);
    linkText.m_rawData = 0;
    linkText.m_textData = 0;
    free(linkRaw);
    VirtualFree(textPages, 0, MEM_RELEASE);
}

SD1_TEST(dt_select_record_caps_link_count)
{
    char *rawPages = (char *)VirtualAlloc(0, 16384, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    SD1_CHECK(rawPages != 0);
    if (!rawPages)
        return;
    DWORD oldProtect = 0;
    VirtualProtect(rawPages + 12288, 4096, PAGE_NOACCESS, &oldProtect);
    DT_TEXT *text = new (rawPages + 12288 - sizeof(DT_TEXT)) DT_TEXT;
    int rawSize = 5 + 300 * 7 + 1;
    char *raw = (char *)malloc(rawSize);
    char *textData = (char *)calloc(1, rawSize);
    int offset = 0;
    memcpy(raw + offset, "<N R>", 5);
    offset += 5;
    for (int linkIndex = 0; linkIndex < 300; ++linkIndex)
    {
        memcpy(raw + offset, "<L,1,1>", 7);
        offset += 7;
    }
    raw[offset] = 0;
    memcpy(textData, raw, rawSize);
    text->m_rawData = raw;
    text->m_textData = textData;
    text->m_fileSize = (dword)offset;
    text->m_linkCount = 0;
    SD1_CHECK_INT(text->SelectRecord((char *)"R"), 1);
    SD1_CHECK_INT(text->m_linkCount, DIALOG_TERMINAL_NODE_COUNT);
    text->~DT_TEXT();
    VirtualFree(rawPages, 0, MEM_RELEASE);
}

SD1_TEST(dt_process_message_set_text_is_bounded)
{
    DIALOG_TERMINAL *entity = new DIALOG_TERMINAL;
    char message[700];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_DIALOG_TERMINAL_SET_TEXT;
    MESSAGE_PAYLOAD_STRING *payload =
        reinterpret_cast<MESSAGE_PAYLOAD_STRING *>(&cursor->payload.word.firstWord);
    for (int i = 0; i < 600; ++i)
        payload->text[i] = 'T';
    payload->text[600] = 0;
    entity->m_nodeCount = 7;
    entity->ProcessMessage((LPBYTE)message);
    SD1_CHECK_INT(entity->m_messageText[DIALOG_TERMINAL_MESSAGE_TEXT_CAPACITY - 1], 0);
    SD1_CHECK_INT((int)strlen(entity->m_messageText), DIALOG_TERMINAL_MESSAGE_TEXT_CAPACITY - 1);
    SD1_CHECK_INT(entity->m_nodeCount, 7);
    delete entity;
}

SD1_TEST(dt_idf_rejects_negative_index_sets_current_record_on_cache_hit_and_closes_cleanly)
{
    const char *path = "sd1_source\\BUILD\\behavior\\group6_dt_test.idf";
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
    SD1_CHECK_INT(idf.Open("sd1_source\\BUILD\\behavior\\missing_dt.idf"), 0);
    SD1_CHECK(idf.m_hFile == 0);
    SD1_CHECK_INT(idf.Open(path), 1);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    idf.Close();
    SD1_CHECK(idf.m_hFile == 0);
    DeleteFileA(path);
}
