#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "fake_api2d.h"
#include "engine_config.h"
#include "idf_test_writer.h"
#ifdef GROUP9_INTRO_NEW
#include "INTRODUCTION_NEW/INTRODUCTION_NEW.h"
#else
#include "INTRODUCTION/INTRODUCTION.h"
#endif

extern char g_cacheNames[UI_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];
extern short g_cacheTag;

class Group9IntroFontApi2D : public FakeApi2D
{
public:
    HDC m_dc;
    int m_createCount;
    int m_releaseCount;
    int m_loadCount;

    Group9IntroFontApi2D()
    {
        m_dc = CreateCompatibleDC(0);
        m_createCount = 0;
        m_releaseCount = 0;
        m_loadCount = 0;
    }

    ~Group9IntroFontApi2D()
    {
        if (m_dc)
            DeleteDC(m_dc);
    }

    virtual dword CreateSprite(RECT *)
    {
        ++m_createCount;
        return 0;
    }

    virtual HDC GetSpriteDC(dword)
    {
        return m_dc;
    }

    virtual dword ReleaseSprite(dword)
    {
        ++m_releaseCount;
        return 0;
    }

    virtual dword LoadSprite(const char *)
    {
        ++m_loadCount;
        return (dword)(200 + m_loadCount);
    }

    virtual dword DrawSpriteBlend(dword, dword, dword, RECT *, RECT *, dword)
    {
        return 42;
    }
};

class Group9IntroService : public FakeService
{
public:
    Group9IntroService() : m_loadedTexture(5) {}
    long m_loadedTexture;

    virtual long LoadTextureResource(dword)
    {
        return m_loadedTexture;
    }
};

class Group9IntroApi : public FakeVapi
{
public:
    ENGINE_CONFIG m_config;
    API2D *m_api2d;
    SERVICE *m_service;
    SOUND_API *m_sound;
    int m_watcherCalls;

    Group9IntroApi()
    {
        memset(&m_config, 0, sizeof(m_config));
        strcpy(m_config.language, "English");
        m_api2d = 0;
        m_service = 0;
        m_sound = 0;
        m_watcherCalls = 0;
    }

    virtual void *GetGameConfig()
    {
        return &m_config;
    }

    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 1)
            return m_api2d;
        if (interfaceType == 2)
            return m_service;
        if (interfaceType == 3)
            return m_sound;
        return 0;
    }

    virtual void *GetCoreInterface(long)
    {
        return this;
    }

    virtual long GetLayerId()
    {
        return 0;
    }

    virtual void GetScreenSize(void *size)
    {
        int *values = (int *)size;
        values[0] = 800;
        values[1] = 600;
    }

    virtual long FindEntityByName(const char *, const char *)
    {
        return -1;
    }

    virtual long SetWatcher(long, long, long)
    {
        ++m_watcherCalls;
        return 0;
    }

    virtual void SetupCursor(long, void *)
    {
    }

    virtual long __cdecl Send_Message(long, long, long, char *, ...)
    {
        return 0;
    }

    virtual dword __cdecl Send_Command(long, long, long, char *, ...)
    {
        return 0;
    }
};

static void Group9IntroWriteFile(const char *path, const void *data, dword size)
{
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    SD1_CHECK(file != INVALID_HANDLE_VALUE);
    if (file == INVALID_HANDLE_VALUE)
        return;
    DWORD written = 0;
    if (size > 0)
        WriteFile(file, data, size, &written, 0);
    CloseHandle(file);
}

static void Group9IntroCreateWorkDir(char *savedDir)
{
    GetCurrentDirectoryA(MAX_PATH, savedDir);
#ifdef GROUP9_INTRO_NEW
    const char *workDir = "sd1_source\\BUILD\\behavior\\group9_intro_new_work";
#else
    const char *workDir = "sd1_source\\BUILD\\behavior\\group9_intro_work";
#endif
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(workDir, 0);
    SetCurrentDirectoryA(workDir);
    CreateDirectoryA("resource", 0);
    CreateDirectoryA("resource\\worlds", 0);
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\TEXTS", 0);
    CreateDirectoryA("RESOURCE\\TEXTS\\English", 0);
}

static void Group9IntroLeaveWorkDir(const char *savedDir)
{
    SetCurrentDirectoryA(savedDir);
}

SD1_TEST(group9_intro_layout_uses_removed_glyph_width)
{
    FONT *font = (FONT *)calloc(1, sizeof(FONT));
    Group9IntroApi api;
    font->m_api = &api;
    font->m_scale = 1.0f;
    font->m_tail.m_fontCount = 1;
    strcpy(font->m_fonts[0].faceName, "x");
    font->m_fonts[0].height = 10;
    font->m_fonts[0].glyphs[(unsigned char)'a'].cx = 8;
    font->m_fonts[0].glyphs[(unsigned char)'b'].cx = 8;
    font->m_fonts[0].glyphs[(unsigned char)'c'].cx = 8;
    font->m_fonts[0].glyphs[(unsigned char)'d'].cx = 8;
    font->m_fonts[0].glyphs[(unsigned char)' '].cx = 2;
    font->m_fonts[0].glyphs[(unsigned char)','].cx = 2;
    CEdit *edit = (CEdit *)calloc(1, sizeof(CEdit));
    edit->m_font = font;
    strcpy(edit->m_fontName, "x");
    edit->m_fontSize = 10;
    edit->m_rect.left = 0;
    edit->m_rect.right = 20;
    edit->m_rect.top = 0;
    edit->m_rect.bottom = 100;
    int lineCount = edit->Layout(21, "ab ,cd", 20);
    SD1_CHECK_INT(lineCount, 2);
    SD1_CHECK_INT(edit->m_lines[0].count, 3);
    SD1_CHECK_INT((int)edit->m_lines[0].width, 18);
    SD1_CHECK_INT(edit->m_lines[1].count, 3);
    SD1_CHECK_INT((int)edit->m_lines[1].width, 18);
    free(edit);
    free(font);
}

SD1_TEST(group9_intro_layout_uses_spill_glyph_width)
{
    FONT *font = (FONT *)calloc(1, sizeof(FONT));
    Group9IntroApi api;
    font->m_api = &api;
    font->m_scale = 1.0f;
    font->m_tail.m_fontCount = 1;
    strcpy(font->m_fonts[0].faceName, "x");
    font->m_fonts[0].height = 10;
    font->SetGlyphWidth(0, (unsigned char)'a', 4);
    font->SetGlyphWidth(0, 0xFF, 8);
    CEdit *edit = (CEdit *)calloc(1, sizeof(CEdit));
    edit->m_font = font;
    strcpy(edit->m_fontName, "x");
    edit->m_fontSize = 10;
    edit->m_rect.left = 0;
    edit->m_rect.right = 16;
    edit->m_rect.top = 0;
    edit->m_rect.bottom = 100;
    int lineCount = edit->Layout(21, "a\xFF", 2);
    SD1_CHECK_INT(lineCount, 1);
    SD1_CHECK_INT(edit->m_lines[0].count, 2);
    SD1_CHECK_INT((int)edit->m_lines[0].width, 12);
    free(edit);
    free(font);
}

SD1_TEST(group9_intro_drawtext_returns_defined_value)
{
    SD1_CHECK_INT(IntroDrawText(0, (char *)"x", 10, -1, 0, 0, 0, 0, 0, "%s", "x"), 0);
    FONT *font = (FONT *)calloc(1, sizeof(FONT));
    Group9IntroApi api;
    font->m_api = &api;
    font->m_scale = 1.0f;
    font->m_tail.m_fontCount = 0;
    SD1_CHECK_INT(IntroDrawText(font, 0, 10, -1, 0, 0, 0, 0, 0, "%s", "x"), 0);
    SD1_CHECK_INT(IntroDrawText(font, (char *)"x", 10, -1, 0, 0, 0, 0, 0, 0), 0);
    char longText[3000];
    memset(longText, 'A', sizeof(longText) - 1);
    longText[sizeof(longText) - 1] = 0;
    SD1_CHECK_INT(IntroDrawText(font, 0, 10, -1, 0, 0, 0, 0, 0, "%s", longText), 0);
    free(font);
}

SD1_TEST(group9_intro_load_text_resource_handles_tabs_and_empty)
{
    char savedDir[MAX_PATH];
    Group9IntroCreateWorkDir(savedDir);
    const char tabData[] = "\t\t\t";
    const char pairData[] = "A\r\nB";
    const char crData[] = "X\r";
    Group9IntroWriteFile("RESOURCE\\TEXTS\\English\\group9tabs", tabData, 3);
    Group9IntroWriteFile("RESOURCE\\TEXTS\\English\\group9pair", pairData, 4);
    Group9IntroWriteFile("RESOURCE\\TEXTS\\English\\group9cr", crData, 2);
    Group9IntroWriteFile("RESOURCE\\TEXTS\\English\\group9empty", 0, 0);
    Group9IntroApi api;
    Group9IntroFontApi2D api2d;
    api.m_api2d = &api2d;
    INTRODUCTION *intro = new INTRODUCTION;
    intro->m_api = &api;
    intro->m_api2d = &api2d;
    char *out = intro->LoadTextResource("group9tabs");
    SD1_CHECK(out != 0);
    if (out)
    {
        SD1_CHECK_INT(strlen(out), 12);
        for (int i = 0; i < 12; ++i)
            SD1_CHECK_INT(out[i], ' ');
        free(out);
    }
    out = intro->LoadTextResource("group9pair");
    SD1_CHECK(out != 0);
    if (out)
    {
        SD1_CHECK_INT(strlen(out), 3);
        SD1_CHECK_INT((unsigned char)out[0], 'A');
        SD1_CHECK_INT((unsigned char)out[1], 13);
        SD1_CHECK_INT((unsigned char)out[2], 'B');
        free(out);
    }
    out = intro->LoadTextResource("group9cr");
    SD1_CHECK(out != 0);
    if (out)
    {
        SD1_CHECK_INT(strlen(out), 2);
        SD1_CHECK_INT((unsigned char)out[1], 13);
        free(out);
    }
    out = intro->LoadTextResource("group9empty");
    SD1_CHECK(out != 0);
    if (out)
    {
        SD1_CHECK_INT(strlen(out), 0);
        free(out);
    }
    delete intro;
    DeleteFileA("RESOURCE\\TEXTS\\English\\group9tabs");
    DeleteFileA("RESOURCE\\TEXTS\\English\\group9pair");
    DeleteFileA("RESOURCE\\TEXTS\\English\\group9cr");
    DeleteFileA("RESOURCE\\TEXTS\\English\\group9empty");
    Group9IntroLeaveWorkDir(savedDir);
}

SD1_TEST(group9_intro_load_record_clamps_line_text)
{
    char savedDir[MAX_PATH];
    Group9IntroCreateWorkDir(savedDir);
    Group9IntroWriteFile("RESOURCE\\TEXTS\\English\\group9longline", "line", 4);
    Sd1IdfRecord records[1];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 2;
    records[0].names[0] = "name";
    records[0].values[0] = "intro";
    records[0].names[1] = "text";
    records[0].values[1] = "group9longline";
    SD1_CHECK_INT(Sd1WriteIdfFile("resource\\worlds\\INTRODUCTION.idf", records, 1), 1);

    Group9IntroApi api;
    Group9IntroFontApi2D api2d;
    api.m_api2d = &api2d;
    g_surfaceCount = 0;
    RegisterApi2D(&api2d);
    INTRODUCTION *intro = new INTRODUCTION;
    intro->m_api = &api;
    intro->m_api2d = &api2d;
    intro->m_font = 0;
    CEdit *textBox = (CEdit *)calloc(1, sizeof(CEdit));
    textBox->m_enabled = 0;
    textBox->m_lineCount = 1;
    static char longLine[5000];
    memset(longLine, 'L', sizeof(longLine) - 1);
    longLine[sizeof(longLine) - 1] = 0;
    textBox->m_lines[0].start = longLine;
    textBox->m_lines[0].count = 4000;
    intro->m_textBox = textBox;
    intro->LoadRecord("intro");
    SD1_CHECK(textBox != 0);
    SD1_CHECK_INT(intro->m_lineIds[0], 0);
    free(textBox);
    delete intro;
    DeleteFileA("resource\\worlds\\INTRODUCTION.idf");
    DeleteFileA("RESOURCE\\TEXTS\\English\\group9longline");
    Group9IntroLeaveWorkDir(savedDir);
}

SD1_TEST(group9_intro_init_and_destructor_survive_missing_services)
{
    char savedDir[MAX_PATH];
    Group9IntroCreateWorkDir(savedDir);
    Group9IntroApi api;
    Group9IntroFontApi2D api2d;
    Group9IntroService service;
    SOUND_API sound;
    g_api2dGlobal = 0;
    g_surfaceCount = 0;
    INTRODUCTION *intro = new INTRODUCTION;
    SD1_CHECK_INT(intro->Init(&api), 0);
    delete intro;

    api.m_service = 0;
    api.m_api2d = 0;
    intro = new INTRODUCTION;
    SD1_CHECK_INT(intro->Init(&api), 0);
    delete intro;

    api.m_service = &service;
    api.m_api2d = &api2d;
    api.m_sound = &sound;
    intro = new INTRODUCTION;
    SD1_CHECK_INT(intro->Init(&api), 0);
    SD1_CHECK_INT(intro->m_textBox == 0, 1);
    delete intro;
    Group9IntroLeaveWorkDir(savedDir);
}

SD1_TEST(group9_intro_process_message_clamps_record_name)
{
    INTRODUCTION *intro = new INTRODUCTION;
    unsigned char buffer[sizeof(MESSAGE_EDIT) + 500];
    memset(buffer, 0, sizeof(buffer));
    MESSAGE_EDIT *message = (MESSAGE_EDIT *)buffer;
    message->head.type = MSG_ENGINE_SET_DATA;
    message->head.id = sizeof(MESSAGE_HEAD) + sizeof(dword) + 500;
    message->length = 500;
    memset(message->text, 'B', 500);
    intro->m_delta = 0x12345678;
    SD1_CHECK_INT(intro->ProcessMessage(buffer), 1);
    SD1_CHECK_INT(strlen(intro->m_recordName), INTRODUCTION_RECORD_NAME_CAPACITY - 1);
    SD1_CHECK_INT(intro->m_recordName[INTRODUCTION_RECORD_NAME_CAPACITY - 1], 0);
    SD1_CHECK_INT(intro->m_delta, 0x12345678);

    memset(buffer, 0, sizeof(buffer));
    message->head.type = MSG_ENGINE_SET_DATA;
    message->head.id = sizeof(MESSAGE_HEAD) + sizeof(dword) + 4;
    message->length = 200;
    memset(message->text, 'C', 500);
    SD1_CHECK_INT(intro->ProcessMessage(buffer), 1);
    SD1_CHECK_INT(strlen(intro->m_recordName), 4);
    SD1_CHECK_STR(intro->m_recordName, "CCCC");
    delete intro;
}

#ifndef GROUP9_INTRO_NEW
SD1_TEST(group9_intro_surface_cache_is_bounded)
{
    Group9IntroFontApi2D api2d;
    RegisterApi2D(&api2d);
    RECT rect = {0, 0, 10, 10};
    g_surfaceCount = UI_SURFACE_CAPACITY;
    dword result = CreateManagedSurface(&rect);
    SD1_CHECK_INT((int)result, -1);
    SD1_CHECK_INT(g_surfaceCount, UI_SURFACE_CAPACITY);

    g_surfaceCount = 0;
    g_api2dGlobal = &api2d;
    result = CreateManagedSurface(&rect);
    SD1_CHECK_INT((int)result, 0);
    SD1_CHECK_INT(g_surfaceCount, 1);

    char prefix[220];
    char name[220];
    memset(prefix, 'P', sizeof(prefix) - 1);
    prefix[sizeof(prefix) - 1] = 0;
    memset(name, 'N', sizeof(name) - 1);
    name[sizeof(name) - 1] = 0;
    g_surfaceCount = 0;
    g_cacheTag = 0;
    int image = LoadCachedImage(name, prefix);
    SD1_CHECK(image > 0);
    SD1_CHECK_INT(strlen(g_cacheNames[0]), UI_SURFACE_PATH_CAPACITY - 1);
    SD1_CHECK_INT(g_cacheNames[0][UI_SURFACE_PATH_CAPACITY - 1], 0);

    g_surfaceCount = UI_SURFACE_CAPACITY;
    image = LoadCachedImage("short", "p");
    SD1_CHECK_INT(image, -1234);
    g_surfaceCount = 0;
}
#endif

SD1_TEST(group9_intro_blit_rejects_invalid_surfaces_with_zero)
{
    Group9IntroFontApi2D api2d;
    RegisterApi2D(&api2d);
    RECT rect = {0, 0, 10, 10};
    SD1_CHECK_INT(BlitSurface(-3, 1, &rect, 0, 0, 0), 0);
    SD1_CHECK_INT(BlitRect(-3, 1, &rect, 0, 0, 0), 0);
#ifndef GROUP9_INTRO_NEW
    SD1_CHECK_INT(BlitImage((dword)-3, 1, &rect, 0, 0, 0), 0);
#endif
    SD1_CHECK_INT(BlitSurface(0, 1, &rect, 0, 0, 0), 42);
}

SD1_TEST(group9_intro_font_glyphs_and_capacity_are_bounded)
{
    Group9IntroApi api;
    Group9IntroFontApi2D api2d;
    api.m_api2d = &api2d;
    g_api2dGlobal = &api2d;
    FONT *font = new FONT(&api, &api2d);
    font->m_api2d = &api2d;
    font->m_tail.m_fontCount = 0;
    font->m_scale = 1.0f;
    font->m_fonts[0].unk_D08 = 0x12345678;
    for (int spillCode = FONT_GLYPH_COUNT; spillCode < FONT_CHAR_COUNT; ++spillCode)
        font->SetGlyphWidth(0, spillCode, 0x7BADu);
    int fontId = font->GetFont((char *)"Group9Face", 10);
    SD1_CHECK_INT(fontId, 0);
    SD1_CHECK_INT(font->m_fonts[0].unk_D08, 0x12345678);
    SD1_CHECK_INT(font->m_tail.m_fontCount, 1);
    int expectedWidth = 0;
    for (int code = FONT_GLYPH_COUNT; code < FONT_CHAR_COUNT; ++code)
    {
        unsigned int glyphWidth = font->GetGlyphWidth(fontId, code);
        SD1_CHECK(glyphWidth > 0);
        SD1_CHECK(glyphWidth != 0x7BADu);
        expectedWidth += (int)glyphWidth;
    }
    int spillWidth = -1;
    int spillHeight = -1;
    font->MeasureFont(fontId, "\xFB\xFC\xFD\xFE\xFF", &spillWidth, &spillHeight);
    SD1_CHECK_INT(spillWidth, expectedWidth >> 1);
    SD1_CHECK_INT(spillHeight, 10);
    SD1_CHECK_INT(font->MeasureFont(-1, "text", 0, 0), 0);
    int width = -1;
    int height = -1;
    font->MeasureFont(-1, "text", &width, &height);
    SD1_CHECK_INT(width, 0);
    SD1_CHECK_INT(height, 0);

    for (int i = 0; i < FONT_CAPACITY; ++i)
    {
        font->m_fonts[i].height = 0;
        font->m_fonts[i].faceName[0] = 0;
    }
    font->m_tail.m_fontCount = FONT_CAPACITY;
    SD1_CHECK_INT(font->GetFont((char *)"OverflowFace", 10), INVALID_FONT);
    font->m_tail.m_fontCount = 0;
    delete font;
}
