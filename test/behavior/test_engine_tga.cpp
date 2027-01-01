#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "ENGINE/g06_tga_save.h"

typedef BOOL (__stdcall *GetProcessHandleCountFn)(HANDLE, PDWORD);

static RECT g_spriteRect = {0, 0, 3, 2};
static dword g_spritePitch = 8;
static byte g_spritePixels[16];
static int g_screenFlipped = 0;
static int g_lockFails = 0;
static int g_unlockCount = 0;
static double g_contextStorage[16];
static ENGINE *g_context = (ENGINE *)g_contextStorage;
word g_screenSaveBuffer[ENGINE_SCREEN_SAVE_CAPACITY];

RECT *ENGINE::GetSpriteRect(RECT *outRect, int)
{
    *outRect = g_spriteRect;
    return outRect;
}

int ENGINE::GetSpriteLineSize(int)
{
    return (int)g_spritePitch;
}

void *ENGINE::SpriteLock(long)
{
    if (g_lockFails)
        return 0;
    return g_spritePixels;
}

int ENGINE::UnlockSprite(int, int)
{
    ++g_unlockCount;
    return 0;
}

int ENGINE::IsScreenFlipped()
{
    return g_screenFlipped;
}

static void initPixels()
{
    word words[8] = {0x1234, 0xABCD, 0xFFFF, 0xDEAD, 0x0000, 0x7FFF, 0x5555, 0xBEEF};
    memcpy(g_spritePixels, words, sizeof(words));
}

static void checkSavedScreen(int flipped, bool converted)
{
    initPixels();
    g_screenFlipped = flipped;
    g_lockFails = 0;
    g_unlockCount = 0;
    const char *path = "sd1_source\\BUILD\\behavior\\screen_tga.tga";
    remove(path);
    long result = SaveScreenToTga(g_context, 0, path);
    SD1_CHECK_INT(result, 0);
    SD1_CHECK_INT(g_unlockCount, 1);
    FILE *stream = fopen(path, "rb");
    SD1_CHECK(stream != 0);
    if (!stream)
        return;
    byte header[18];
    SD1_CHECK_INT(fread(header, sizeof(header), 1, stream), 1);
    word rowWords[6];
    SD1_CHECK_INT(fread(rowWords, sizeof(rowWords), 1, stream), 1);
    fclose(stream);
    remove(path);
    word raw[6] = {0x0000, 0x7FFF, 0x5555, 0x1234, 0xABCD, 0xFFFF};
    for (int i = 0; i < 6; ++i)
    {
        word expected = converted ? ConvertRgb565ToRgb555(raw[i]) : raw[i];
        SD1_CHECK_INT(rowWords[i], expected);
    }
}

SD1_TEST(save_screen_tga_copies_unflipped_screen)
{
    checkSavedScreen(0, false);
}

SD1_TEST(save_screen_tga_converts_flipped_screen)
{
    checkSavedScreen(1, true);
}

SD1_TEST(save_screen_tga_closes_file_on_lock_failure)
{
    initPixels();
    g_screenFlipped = 0;
    g_lockFails = 1;
    const char *path = "sd1_source\\BUILD\\behavior\\screen_tga_fail.tga";
    GetProcessHandleCountFn getHandleCount =
        (GetProcessHandleCountFn)GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount");
    DWORD before = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &before);
    for (int i = 0; i < 20; ++i)
    {
        long result = SaveScreenToTga(g_context, 0, path);
        SD1_CHECK_INT(result, -1);
    }
    DWORD after = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &after);
    if (getHandleCount)
        SD1_CHECK(after - before < 5);
    g_lockFails = 0;
    remove(path);
}

