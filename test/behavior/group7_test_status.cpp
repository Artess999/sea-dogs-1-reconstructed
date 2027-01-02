#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS/STATUS.h"
#include "STATUS/s_goods.h"

extern LOCALIZED_PATH *g_path;

static void createStatusTempFile(const char *path, const void *data, int size)
{
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    SD1_CHECK(file != INVALID_HANDLE_VALUE);
    if (file == INVALID_HANDLE_VALUE)
        return;
    DWORD written = 0;
    if (size > 0)
        WriteFile(file, data, (DWORD)size, &written, 0);
    CloseHandle(file);
}

static void buildStatusTempPath(char *out, const char *name)
{
    char directory[MAX_PATH];
    GetTempPathA(sizeof(directory), directory);
    sprintf(out, "%sgroup7_status_%s", directory, name);
}

SD1_TEST(status_parse_rect_uses_rect_center_for_missing_tokens)
{
    float oldX = g_scaleXBase;
    float oldY = g_scaleYBase;
    g_scaleXBase = 1.0f;
    g_scaleYBase = 1.0f;
    RECT rect = {0, 0, 200, 100};
    int x = -1;
    int y = -1;
    STATUS_ParseRect("plain", &rect, &x, &y);
    SD1_CHECK_INT(x, 100);
    SD1_CHECK_INT(y, 50);
    STATUS_ParseRect("xo:40,yo:20", &rect, &x, &y);
    SD1_CHECK_INT(x, -60);
    SD1_CHECK_INT(y, -30);
    STATUS_ParseRect("xo:,yo:", &rect, &x, &y);
    SD1_CHECK_INT(x, -100);
    SD1_CHECK_INT(y, -50);
    g_scaleXBase = oldX;
    g_scaleYBase = oldY;
}

SD1_TEST(status_create_label_handles_missing_and_malformed_markers)
{
    char fullPath[MAX_PATH];
    buildStatusTempPath(fullPath, "label.ini");
    DeleteFileA(fullPath);
    WritePrivateProfileStringA("Test", "plain", "dx:5\",dy:7\"", fullPath);
    WritePrivateProfileStringA("Test", "malformed", "xo:bad,yo:worse,dx:5\",dy:7\"", fullPath);

    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    char *slash = strrchr(fullPath, '\\');
    *slash = 0;
    SetCurrentDirectoryA(fullPath);
    char fileName[64];
    strcpy(fileName, slash + 1);

    LOCALIZED_PATH path(fileName, g_emptyPathDir, "ENGLISH");
    LOCALIZED_PATH *oldPath = g_path;
    FONT *oldFont = g_uiFont;
    g_path = &path;
    g_uiFont = (FONT *)calloc(1, sizeof(FONT));
    float oldX = g_scaleXBase;
    float oldY = g_scaleYBase;
    g_scaleXBase = 1.0f;
    g_scaleYBase = 1.0f;

    STATUS_LABEL_DESC desc;
    SD1_CHECK_INT(STATUS_CreateLabel("Test", "plain", -1, &desc, 10, 20, 1, 0), 1);
    SD1_CHECK_INT(desc.m_x, 10);
    SD1_CHECK_INT(desc.m_y, 20);
    SD1_CHECK_INT((int)desc.m_rect.right, 15);
    SD1_CHECK_INT((int)desc.m_rect.bottom, 27);

    STATUS_LABEL_DESC malformed;
    SD1_CHECK_INT(STATUS_CreateLabel("Test", "malformed", -1, &malformed, 30, 40, 1, 0), 1);
    SD1_CHECK_INT(malformed.m_x, 30);
    SD1_CHECK_INT(malformed.m_y, 40);

    g_scaleXBase = oldX;
    g_scaleYBase = oldY;
    free(g_uiFont);
    g_uiFont = oldFont;
    g_path = oldPath;
    SetCurrentDirectoryA(originalDirectory);
    DeleteFileA(fullPath);
}

SD1_TEST(status_parse_int_or_default_handles_invalid_text)
{
    SD1_CHECK_INT(ParseStatusIntOrDefault("42", 0), 42);
    SD1_CHECK_INT(ParseStatusIntOrDefault("not-a-number", 7), 7);
    SD1_CHECK_INT(ParseStatusIntOrDefault(0, 9), 9);
}

SD1_TEST(status_goods_constructor_initializes_sample_sprite)
{
    CSGoods goods;
    SD1_CHECK_INT(goods.m_sampleSpriteId, -1);
}

SD1_TEST(status_init_null_api_returns_failure)
{
    STATUS status;
    SD1_CHECK_INT(status.Init(0), 0);
}

SD1_TEST(status_idf_open_failure_releases_handle_and_arrays)
{
    char path[MAX_PATH];
    buildStatusTempPath(path, "bad.idf");
    byte header[12];
    memset(header, 0, sizeof(header));
    *(dword *)&header[4] = 0x3FFFFFFFu;
    createStatusTempFile(path, header, sizeof(header));

    IDF idf;
    SD1_CHECK_INT(idf.Open(path), 0);
    SD1_CHECK(idf.m_hFile == 0);
    SD1_CHECK(idf.m_offsets == 0);
    SD1_CHECK(idf.m_keys == 0);
    DeleteFileA(path);

    buildStatusTempPath(path, "missing.idf");
    DeleteFileA(path);
    IDF missing;
    SD1_CHECK_INT(missing.Open(path), 0);
    SD1_CHECK(missing.m_hFile == 0);
}
