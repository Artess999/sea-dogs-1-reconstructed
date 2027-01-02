#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "fake_api2d.h"
#include "engine_config.h"
#include "INTRODUCTION/INTRODUCTION.h"

class IntroApi : public FakeVapi
{
public:
    ENGINE_CONFIG m_config;

    IntroApi()
    {
        memset(&m_config, 0, sizeof(m_config));
        strcpy(m_config.language, "English");
    }

    virtual void *GetGameConfig()
    {
        return &m_config;
    }
};

class IntroCountingApi2D : public FakeApi2D
{
public:
    IntroCountingApi2D()
    {
        m_loadSpriteCount = 0;
        m_getSpriteRectCount = 0;
        m_drawSpriteBlendCount = 0;
    }

    virtual dword LoadSprite(const char *name)
    {
        ++m_loadSpriteCount;
        return FakeApi2D::LoadSprite(name);
    }

    virtual dword GetSpriteRect(dword surface, RECT *rect)
    {
        ++m_getSpriteRectCount;
        return FakeApi2D::GetSpriteRect(surface, rect);
    }

    virtual dword DrawSpriteBlend(dword a, dword b, dword c, RECT *d, RECT *e, dword f)
    {
        ++m_drawSpriteBlendCount;
        return FakeApi2D::DrawSpriteBlend(a, b, c, d, e, f);
    }

    int m_loadSpriteCount;
    int m_getSpriteRectCount;
    int m_drawSpriteBlendCount;
};

static int HashRecordName(const char *name)
{
    int hash = 0;
    int i = 0;
    while (name[i])
    {
        hash += name[i];
        hash += hash << i;
        ++i;
    }
    return hash;
}

static int WriteIntroIdf(const char *path, const char *name, const char *textName)
{
    FILE *stream = fopen(path, "wb");
    if (!stream)
        return 0;
    dword header0 = 0;
    dword header2 = 0;
    int recordCount = 1;
    fwrite(&header0, sizeof(header0), 1, stream);
    fwrite(&recordCount, sizeof(recordCount), 1, stream);
    fwrite(&header2, sizeof(header2), 1, stream);
    dword fieldCount = 2;
    fwrite(&fieldCount, sizeof(fieldCount), 1, stream);
    IDF_FIELD nameField;
    memset(&nameField, 0, sizeof(nameField));
    nameField.id = (dword)HashRecordName(name);
    strcpy(nameField.name, "name");
    strcpy(nameField.value, name);
    fwrite(&nameField, sizeof(nameField), 1, stream);
    IDF_FIELD textField;
    memset(&textField, 0, sizeof(textField));
    textField.id = 2;
    strcpy(textField.name, "text");
    strcpy(textField.value, textName);
    fwrite(&textField, sizeof(textField), 1, stream);
    fclose(stream);
    return 1;
}

static int WriteIntroText(const char *path, const char *text)
{
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return 0;
    DWORD written = 0;
    BOOL ok = WriteFile(file, text, (DWORD)strlen(text), &written, 0);
    CloseHandle(file);
    return ok;
}

SD1_TEST(group8_intro_load_record_bounds_line_copy_and_missing_image)
{
    char savedDir[MAX_PATH];
    GetCurrentDirectoryA(MAX_PATH, savedDir);
    const char *workDir = "sd1_source\\BUILD\\behavior\\group8_intro_work";
    CreateDirectoryA(workDir, 0);
    SetCurrentDirectoryA(workDir);
    CreateDirectoryA("resource", 0);
    CreateDirectoryA("resource\\worlds", 0);
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\TEXTS", 0);
    CreateDirectoryA("RESOURCE\\TEXTS\\English", 0);
    const char *recordName = "group8intro";
    SD1_CHECK_INT(WriteIntroIdf("resource\\worlds\\INTRODUCTION.idf", recordName, "group8body"), 1);
    SD1_CHECK_INT(WriteIntroText("RESOURCE\\TEXTS\\English\\group8body", "short body"), 1);

    IntroApi introApi;
    FakeVapi fontApi;
    IntroCountingApi2D api2d;
    RegisterApi2D(&api2d);
    FONT *font = (FONT *)calloc(1, sizeof(FONT));
    font->m_api = &fontApi;
    font->m_api2d = &api2d;
    font->m_scale = 1.0f;
    font->m_tail.m_fontCount = 0;

    CEdit *textBox = (CEdit *)calloc(1, sizeof(CEdit));
    char longLine[3000];
    memset(longLine, 'A', sizeof(longLine) - 1);
    longLine[sizeof(longLine) - 1] = 0;
    textBox->m_lineCount = 1;
    textBox->m_lines[0].start = longLine;
    textBox->m_lines[0].count = 2000;
    textBox->m_lineHeight = 10;
    textBox->m_enabled = 0;
    strcpy(textBox->m_fontName, "x");
    textBox->m_fontSize = 0;

    INTRODUCTION *intro = (INTRODUCTION *)calloc(1, sizeof(INTRODUCTION));
    intro->m_api = &introApi;
    intro->m_api2d = &api2d;
    intro->m_font = font;
    intro->m_textBox = textBox;
    intro->m_surfaceA = -1;
    intro->m_surfaceB = -1;
    volatile int guardBefore = 0x11223344;
    intro->LoadRecord(recordName);
    SD1_CHECK_INT(guardBefore, 0x11223344);
    SD1_CHECK(intro->m_textBuffer != 0);
    SD1_CHECK(textBox->m_lineCount >= 0);
    SD1_CHECK_INT(api2d.m_loadSpriteCount, 0);
    SD1_CHECK_INT(api2d.m_getSpriteRectCount, 0);
    SD1_CHECK_INT(api2d.m_drawSpriteBlendCount, 0);
    free(intro->m_textBuffer);
    intro->m_textBuffer = 0;
    free(textBox);
    free(font);
    DeleteFileA("resource\\worlds\\INTRODUCTION.idf");
    DeleteFileA("RESOURCE\\TEXTS\\English\\group8body");
    RemoveDirectoryA("RESOURCE\\TEXTS\\English");
    RemoveDirectoryA("RESOURCE\\TEXTS");
    RemoveDirectoryA("RESOURCE");
    RemoveDirectoryA("resource\\worlds");
    RemoveDirectoryA("resource");
    SetCurrentDirectoryA(savedDir);
    RemoveDirectoryA(workDir);
}
