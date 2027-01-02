#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "group3_mocks.h"
#include "fake_api2d.h"
#include "idf_test_writer.h"
#include "WSPOPUP.h"

static int g_allocFailOnCall = -1;

void *operator new(size_t size)
{
    if (g_allocFailOnCall >= 0)
    {
        if (g_allocFailOnCall == 0)
        {
            g_allocFailOnCall = -1;
            return 0;
        }
        --g_allocFailOnCall;
    }
    return malloc(size ? size : 1);
}

void *operator new[](size_t size)
{
    return operator new(size);
}

void operator delete(void *pointer)
{
    free(pointer);
}

void operator delete[](void *pointer)
{
    free(pointer);
}

class CountingApi2D : public FakeApi2D
{
public:
    CountingApi2D();
    virtual dword CreateSprite(RECT *rect);
    virtual HDC GetSpriteDC(dword surface);
    virtual void ReleaseSpriteDC(dword surface, HDC hdc);
    virtual dword ReleaseSprite(dword surface);

    int m_createCount;
    int m_releaseDcCount;
    int m_releaseCount;
};

CountingApi2D::CountingApi2D()
{
    m_createCount = 0;
    m_releaseDcCount = 0;
    m_releaseCount = 0;
}

dword CountingApi2D::CreateSprite(RECT *rect)
{
    ++m_createCount;
    return 3;
}

HDC CountingApi2D::GetSpriteDC(dword surface)
{
    return 0;
}

void CountingApi2D::ReleaseSpriteDC(dword surface, HDC hdc)
{
    ++m_releaseDcCount;
}

dword CountingApi2D::ReleaseSprite(dword surface)
{
    ++m_releaseCount;
    return 0;
}

static Group3Service g_service;
static Group3Vapi g_api;
static CountingApi2D g_api2d;

static int ComputeRecordHash(const char *name)
{
    int hashValue = 0;
    int charIndex = 0;
    while (name[charIndex])
    {
        hashValue += name[charIndex];
        hashValue += hashValue << charIndex;
        ++charIndex;
    }
    return hashValue;
}

static int writeSingleFieldIdf(const char *path, const char *recordName, const char *fieldName, const char *fieldValue)
{
    FILE *stream = fopen(path, "wb");
    if (!stream)
        return 0;
    dword header0 = 0;
    int recordCount = 1;
    dword header2 = 0;
    fwrite(&header0, sizeof(header0), 1, stream);
    fwrite(&recordCount, sizeof(recordCount), 1, stream);
    fwrite(&header2, sizeof(header2), 1, stream);
    dword fieldCount = 1;
    fwrite(&fieldCount, sizeof(fieldCount), 1, stream);
    IDF_FIELD field;
    memset(&field, 0, sizeof(field));
    field.id = (dword)ComputeRecordHash(recordName);
    strncpy(field.name, fieldName, sizeof(field.name) - 1);
    strncpy(field.value, fieldValue, sizeof(field.value) - 1);
    fwrite(&field, sizeof(field), 1, stream);
    fclose(stream);
    return 1;
}

static void setupInputs()
{
    g_api.m_services[1] = &g_api2d;
    g_api.m_services[2] = &g_service;
    g_api.m_camera = 0;
    g_api.m_screen[0] = 1024;
    g_api.m_screen[1] = 768;
    g_api.ResetMessages();
    g_service.m_texture = 1000;
    g_service.m_textureDescHook = 0;
    g_api2d.m_createCount = 0;
    g_api2d.m_releaseDcCount = 0;
    g_api2d.m_releaseCount = 0;
}

SD1_TEST(group3_wspopup_constructor_destructor_after_failed_init)
{
    setupInputs();
    WSPOPUP *popup = new WSPOPUP;
    SD1_CHECK(popup->m_fontObj == 0);
    SD1_CHECK_INT(popup->Init(0), 0);
    delete popup;

    g_api.m_services[1] = 0;
    popup = new WSPOPUP;
    SD1_CHECK_INT(popup->Init(&g_api), 0);
    delete popup;
}

SD1_TEST(group3_wspopup_font_constructor_and_destructor_are_safe)
{
    setupInputs();
    WSPOPUP_FONT *nullFont = new WSPOPUP_FONT(0, 0);
    SD1_CHECK(nullFont->m_api2d == 0);
    SD1_CHECK_INT(nullFont->m_count, 0);
    delete nullFont;

    g_api.m_services[1] = 0;
    WSPOPUP_FONT *missingService = new WSPOPUP_FONT(&g_api, 0);
    SD1_CHECK(missingService->m_api2d == 0);
    delete missingService;

    setupInputs();
    WSPOPUP_FONT *font = new WSPOPUP_FONT(&g_api, &g_api2d);
    SD1_CHECK(font->m_api2d == &g_api2d);
    SD1_CHECK_INT(g_api2d.m_createCount, 1);
    delete font;
    SD1_CHECK_INT(g_api2d.m_releaseDcCount, 1);
    SD1_CHECK_INT(g_api2d.m_releaseCount, 1);
}

SD1_TEST(group3_wspopup_font_field_is_preserved_from_idf)
{
    setupInputs();
    char tempPath[MAX_PATH];
    char workPath[MAX_PATH];
    char resourcePath[MAX_PATH];
    char worldsPath[MAX_PATH];
    char idfPath[MAX_PATH];
    char originalPath[MAX_PATH];
    GetTempPathA(sizeof(tempPath), tempPath);
    sprintf(workPath, "%ssd1_group3_wspopup_%lu", tempPath, (unsigned long)GetCurrentProcessId());
    sprintf(resourcePath, "%s\\resource", workPath);
    sprintf(worldsPath, "%s\\worlds", resourcePath);
    sprintf(idfPath, "%s\\wspopup.idf", worldsPath);
    CreateDirectoryA(workPath, 0);
    CreateDirectoryA(resourcePath, 0);
    CreateDirectoryA(worldsPath, 0);
    SD1_CHECK(writeSingleFieldIdf(idfPath, "rec", "font", "17,logbook_italic") != 0);
    GetCurrentDirectoryA(sizeof(originalPath), originalPath);
    SD1_CHECK(SetCurrentDirectoryA(workPath) != 0);

    WSPOPUP *popup = new WSPOPUP;
    popup->m_api = &g_api;
    popup->m_screenW = 800;
    popup->m_screenH = 600;
    unsigned char messageBuffer[512];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)messageBuffer;
    cursor->head.id = 0x21;
    cursor->head.type = MSG_ENGINE_SET_DATA;
    char *recordName = reinterpret_cast<char *>(&cursor->payload.word.firstWord) + 0x18;
    strcpy(recordName, "rec");
    SD1_CHECK_INT(popup->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_STR(popup->m_fontName, "logbook_italic");
    SD1_CHECK_INT(popup->m_fontHeight, 17);
    delete popup;

    SetCurrentDirectoryA(originalPath);
    DeleteFileA(idfPath);
    RemoveDirectoryA(worldsPath);
    RemoveDirectoryA(resourcePath);
    RemoveDirectoryA(workPath);
}

SD1_TEST(group3_wspopup_negative_item_length_is_clamped)
{
    setupInputs();
    WSPOPUP *popup = new WSPOPUP;
    popup->m_api = &g_api;
    unsigned char messageBuffer[128];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)messageBuffer;
    cursor->head.type = MSG_ENGINE_SET_PARAMETER;
    cursor->payload.word.firstWord = (dword)-4;
    popup->m_items[0][0] = 'Z';
    SD1_CHECK_INT(popup->ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(popup->m_count, 1);
    SD1_CHECK_INT(popup->m_items[0][0], 0);
    delete popup;
}

SD1_TEST(group3_wspopup_draw_and_init_resources_failure)
{
    setupInputs();
    WSPOPUP *popup = new WSPOPUP;
    popup->m_api = &g_api;
    popup->m_count = 1;
    popup->m_font = 0;
    g_api.m_camera = 0;
    popup->Draw();
    delete popup;

    setupInputs();
    WSPOPUP2 *popup2 = new WSPOPUP2;
    g_allocFailOnCall = 0;
    SD1_CHECK_INT(popup2->Init(&g_api), 0);
    delete popup2;
}

SD1_TEST(group3_wspopup_idf_open_and_record_bounds)
{
    IDF empty;
    empty.Close();
    SD1_CHECK_INT(empty.Open("group3_missing_file_zzz.idf"), 0);
    SD1_CHECK(empty.m_hFile == 0);
    empty.Close();

    char tempPath[MAX_PATH];
    char bigPath[MAX_PATH];
    char recordsPath[MAX_PATH];
    GetTempPathA(sizeof(tempPath), tempPath);
    sprintf(bigPath, "%ssd1_group3_big_%lu.idf", tempPath, (unsigned long)GetCurrentProcessId());
    sprintf(recordsPath, "%ssd1_group3_records_%lu.idf", tempPath, (unsigned long)GetCurrentProcessId());
    FILE *stream = fopen(bigPath, "wb");
    SD1_CHECK(stream != 0);
    if (stream)
    {
        dword header0 = 0;
        int recordCount = 0x3FFFFFFF;
        dword header2 = 0;
        fwrite(&header0, sizeof(header0), 1, stream);
        fwrite(&recordCount, sizeof(recordCount), 1, stream);
        fwrite(&header2, sizeof(header2), 1, stream);
        fclose(stream);
    }
    IDF broken;
    SD1_CHECK_INT(broken.Open(bigPath), 0);
    SD1_CHECK(broken.m_hFile == 0);
    SD1_CHECK(broken.m_offsets == 0);
    SD1_CHECK(broken.m_keys == 0);
    DeleteFileA(bigPath);

    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "key";
    records[0].values[0] = "value0";
    records[1].fieldCount = 1;
    records[1].names[0] = "key";
    records[1].values[0] = "value1";
    SD1_CHECK(Sd1WriteIdfFile(recordsPath, records, 2) != 0);
    IDF idf;
    SD1_CHECK_INT(idf.Open(recordsPath), 1);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_STR(idf.FindField(0, "key"), "value0");
    idf.Close();
    DeleteFileA(recordsPath);
}
